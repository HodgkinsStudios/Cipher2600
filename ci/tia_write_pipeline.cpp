#include "Cipher2600/Hardware.hpp"
#include <iostream>
#include <stdexcept>
using namespace cipher2600;
namespace {
unsigned checks=0;
void require(bool ok,const char* what){++checks;if(!ok)throw std::runtime_error(what);}
bool lit(const Tia& t,unsigned x,unsigned y=0){return t.framebuffer()[y*160+x]!=0xff000000u;}
void init(Tia& t){t.reset();t.writeRegister(6,0x4e);t.writeRegister(7,0x4e);t.writeRegister(8,0x4e);t.clock(40*228);}
void playfield(){Tia t;
 // Exercise writes on every phase of a four-clock cell on both halves.
 for(unsigned half=0;half<2;++half)for(unsigned reg=0;reg<3;++reg)for(unsigned phase=0;phase<4;++phase){
  init(t);unsigned start=half*80+(reg==0?0:reg==1?16:48);unsigned addr=0x0d+reg;
  t.clock(68+start+phase);t.writeRegister(addr,0xff);t.clock(160-start-phase);
  unsigned end=start+(reg==0?16:32);
  unsigned first=start+((phase+2+3)/4)*4;
  for(unsigned x=start;x<end;++x)require(lit(t,x)==(x>=first),"PF delayed to next cell boundary");
 }
 // A write close to the horizontal wrap cannot be lost or applied early.
 init(t);t.clock(227);t.writeRegister(0x0d,0xf0);t.clock(1+228);require(lit(t,0,1)&&lit(t,15,1)&&!lit(t,16,1),"PF across line boundary");
}
void graphics(){Tia t;
 for(unsigned p=0;p<2;++p){
  init(t);t.clock(68+2);t.writeRegister(0x1b+p,0xff);t.clock(158);
  for(unsigned x=0;x<8;++x)require(lit(t,x)==(x>=3),"GRP one-clock visibility");
  init(t);t.writeRegister(0x1b+p,0x80);t.clock(68+2);t.writeRegister(0x0b+p,8);t.clock(158);
  for(unsigned x=0;x<8;++x)require(lit(t,x)==(x==0||x==7),"REFP delayed change of live pattern");
 }
 // The opposite player's delayed latch is sampled when GRP propagates.
 init(t);t.writeRegister(0x25,1);t.writeRegister(0x1b,0xff);t.clock(4);t.writeRegister(0x1c,0);t.clock(4);t.writeRegister(0x1b,0);t.clock(220);
 for(unsigned x=0;x<8;++x)require(lit(t,x),"GRP1 latches P0 old graphics");
 // A reset cancels all uncommitted writes, even at clock wrap.
 init(t);t.writeRegister(0x1b,0xff);t.writeRegister(0x0d,0xff);t.reset();t.writeRegister(6,0x4e);t.writeRegister(8,0x4e);t.clock(41*228);for(unsigned x=0;x<160;++x)require(!lit(t,x),"reset clears delayed writes");
}
void pendingDecode(){Tia t;
 // Position the player at x=60 next scanline, then reset during its
 // already-latched decode at x=56. The pending output moves to x=61.
 for(unsigned p=0;p<2;++p){
  init(t);t.writeRegister(0x1b+p,0xff);t.clock(68+55);t.writeRegister(0x10+p,0);t.clock(105+228);
  t.clock(68+56);t.writeRegister(0x10+p,0);t.clock(104);
  for(unsigned x=0;x<160;++x)require(lit(t,x,2)==(x>=61&&x<69),"RESP retains predecoded copy");
  // Reset well before decode: no immediate primary copy, normal next line.
  init(t);t.writeRegister(0x1b+p,0xff);t.clock(68+55);t.writeRegister(0x10+p,0);t.clock(105+228);t.clock(68+40);t.writeRegister(0x10+p,0);t.clock(120+228);
  for(unsigned x=0;x<160;++x){require(!lit(t,x,2),"RESP before decode no synthetic copy");require(lit(t,x,3)==(x>=45&&x<53),"next-line copy after reset");}
 }
}
void copyModeWrites(){Tia t;
 // Primary output at x=3; copy +16 would begin x=19. Its decode
 // occurs at x=13. A NUSIZ write just after x=13 gates the pending copy.
 for(unsigned p=0;p<2;++p){
  init(t);t.writeRegister(0x1b+p,0xff);t.writeRegister(0x10+p,0);t.writeRegister(4+p,1);t.clock(68+14);t.writeRegister(4+p,0);t.clock(146);
  for(unsigned x=0;x<160;++x)require(lit(t,x)==(x>=3&&x<11),"NUSIZ cancels early secondary decode");
  init(t);t.writeRegister(0x1b+p,0xff);t.writeRegister(0x10+p,0);t.clock(68+14);t.writeRegister(4+p,1);t.clock(146);
  for(unsigned x=0;x<160;++x)require(lit(t,x)==((x>=3&&x<11)||(x>=19&&x<27)),"NUSIZ enables previous-clock secondary decode");
  init(t);t.writeRegister(0x1b+p,0xff);t.writeRegister(0x10+p,0);t.writeRegister(4+p,1);t.clock(68+17);t.writeRegister(4+p,0);t.clock(143);
  for(unsigned x=0;x<160;++x)require(lit(t,x)==((x>=3&&x<11)||(x>=19&&x<27)),"NUSIZ preserves matured pending decode");
 }
}
void pulseDecode(){Tia t;
 for(unsigned i=2;i<5;++i){
  init(t);t.writeRegister(i==4?0x1f:0x1d+i-2,2);t.clock(68+56);t.writeRegister(0x10+i,0);t.clock(104+228);
  // Retiming a pending decode at x=56 (one clock after decode x=55)
  // must not erase the upcoming pulse. RESBL also triggers independently.
  t.clock(68+56);t.writeRegister(0x10+i,0);t.clock(104);
  for(unsigned x=0;x<160;++x)require(lit(t,x,2)==(x==60),"RESM/RESBL retains pending pulse");
 }
}
void priorityMatrix(){Tia t;std::array<uint32_t,128> palette{};for(unsigned i=0;i<128;++i)palette[i]=i;
 t.setReferencePalette(palette);
 // Six sources: P0 M0 P1 M1 PF BL. Test every combination against
 // the three hardware priority networks on both playfield halves.
 for(unsigned half=0;half<2;++half)for(unsigned mode=0;mode<4;++mode)for(unsigned mask=0;mask<64;++mask){
  t.reset();t.writeRegister(6,0x20);t.writeRegister(7,0x40);t.writeRegister(8,0x60);t.writeRegister(9,0x80);t.writeRegister(0x0a,mode<<1);
  if(mask&16){t.writeRegister(0x0d,0xff);t.writeRegister(0x0e,0xff);t.writeRegister(0x0f,0xff);}
  if(mask&1)t.writeRegister(0x1b,0xff);if(mask&2)t.writeRegister(0x1d,2);
  if(mask&4)t.writeRegister(0x1c,0xff);if(mask&8)t.writeRegister(0x1e,2);if(mask&32)t.writeRegister(0x1f,2);
  t.clock(40*228);
  unsigned x=0,y=0;
  if(half){x=90;y=1;t.clock(68+85);t.writeRegister(0x10,0);t.writeRegister(0x11,0);t.clock(1);t.writeRegister(0x12,0);t.writeRegister(0x13,0);t.writeRegister(0x14,0);t.clock(74+228);}
  else t.clock(228);
  const bool p0=mask&3,p1=mask&12,pf=mask&16,bl=mask&32;
  unsigned expected=64;
  if(mode>=2){if(pf||bl)expected=48;else if(p0)expected=16;else if(p1)expected=32;}
  else if(mode==1){if(p0)expected=16;else if(pf)expected=half?32:16;else if(p1)expected=32;else if(bl)expected=48;}
  else {if(p0)expected=16;else if(p1)expected=32;else if(pf||bl)expected=48;}
  require(t.framebuffer()[y*160+x]==(0xff000000u|expected),"CTRLPF overlap priority matrix");
 }
}
void motionPhase(){Tia t;
 // Compare the ordinary HBLANK motion window with the six-clock strobe
 // propagation and the quarter-rate hardware motion clock. The visible
 // position depends on how many pulses fit in the extended blank window.
 for(unsigned h=0;h<62;++h)for(unsigned code=0;code<16;++code){
  init(t);t.writeRegister(0x1b,0x80);t.clock(68+45);t.writeRegister(0x10,0);t.clock(115+228);
  t.writeRegister(0x20,code<<4);t.clock(h);t.writeRegister(0x2a,0);t.clock(228-h);
  unsigned first=(h+6+3)&~3u,available=(76-first+3)/4;
  const unsigned pulses=std::min(code^8,available),expected=50+8-pulses;
  for(unsigned x=0;x<160;++x)require(lit(t,x,2)==(x==expected),"HMOVE six-clock SEC and quarter-rate pulses");
 }
}
void horizontalReset(){Tia t;
 for(unsigned h=0;h<228;++h){
  init(t);t.writeRegister(9,0x4e);t.clock(h);const auto line=t.scanline();auto time=t.elapsedColorClocks();
  t.writeRegister(3,0xff);require(t.colorClock()==225&&t.scanline()==line,"RSYNC enters three-clock tail");
  t.writeRegister(2,0);t.clock(2);require(t.colorClock()==227&&t.wsync()&&t.scanline()==line,"RSYNC keeps WSYNC through tail");
  t.clock(1);require(t.colorClock()==0&&!t.wsync()&&t.scanline()==line+1&&t.elapsedColorClocks()==time+3,"RSYNC wraps after exactly three clocks");
  const unsigned end=h>=68?std::min(160u,h-68+3):0;
  for(unsigned x=std::min(160u,std::max(end,3u));x<160;++x)require(!lit(t,x),"RSYNC does not paint phantom right-edge pixels");
 }
}
}
int main(){try{playfield();graphics();pendingDecode();copyModeWrites();pulseDecode();priorityMatrix();motionPhase();horizontalReset();std::cout<<"PASS: "<<checks<<" color-clock pipeline assertions\n";}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
