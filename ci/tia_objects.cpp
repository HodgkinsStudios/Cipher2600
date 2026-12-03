#include "Cipher2600/Hardware.hpp"
#include <array>
#include <iostream>
#include <stdexcept>
using namespace cipher2600;
namespace {
unsigned count=0;
void check(bool ok,const char* msg){++count;if(!ok)throw std::runtime_error(msg);}
bool lit(const Tia& t,unsigned x,unsigned y=0){return t.framebuffer()[y*160+x]!=0xff000000u;}
void init(Tia& t){t.reset();t.writeRegister(6,0x4e);t.writeRegister(7,0x8e);t.writeRegister(8,0xce);t.clock(40*228);}
constexpr unsigned copies[8]={1,3,5,7,9,1,13,1}; // bit 0,1,2,3 -> starts 0,16,32,64
constexpr unsigned offsets[4]={0,16,32,64};
void players(){Tia t;
 for(unsigned p=0;p<2;++p)for(unsigned n=0;n<8;++n)for(unsigned reflect=0;reflect<2;++reflect){
  init(t);t.writeRegister(4+p,n);t.writeRegister(0x0b+p,reflect?8:0);t.writeRegister(0x1b+p,0xa6);t.writeRegister(0x10+p,0);t.clock(228);
  unsigned width=n==5?2:n==7?4:1;
  for(unsigned x=0;x<160;++x){bool expect=false;for(unsigned i=0;i<4;++i){unsigned start=3+(width>1?1:0)+offsets[i];if((copies[n]&(1<<i))&&x>=start&&x<start+8*width){unsigned bit=(x-start)/width;expect|=(0xa6>>(reflect?bit:7-bit))&1;}}check(lit(t,x)==expect,"player copies and serial bits");}
 }
}
void missiles(){Tia t;
 for(unsigned p=0;p<2;++p)for(unsigned n=0;n<8;++n)for(unsigned w=0;w<4;++w){
  init(t);t.writeRegister(4+p,n|(w<<4));t.writeRegister(0x1d+p,2);t.writeRegister(0x12+p,0);t.clock(228);
  for(unsigned x=0;x<160;++x){bool expect=false;for(unsigned i=0;i<4;++i){unsigned start=2+offsets[i];expect|=(copies[n]&(1<<i))&&x>=start&&x<start+(1u<<w);}check(lit(t,x)==expect,"missile copies and width");}
 }
 for(unsigned w=0;w<4;++w){init(t);t.writeRegister(0x0a,w<<4);t.writeRegister(0x1f,2);t.writeRegister(0x14,0);t.clock(228);for(unsigned x=0;x<160;++x)check(lit(t,x)==(x>=2&&x<2+(1u<<w)),"ball width");}
}
void resets(){Tia t;
 // Existing copy is not restarted by a position reset during serialization.
 init(t);t.writeRegister(0x1b,0xff);t.writeRegister(4,7);t.clock(68+6);t.writeRegister(0x10,0);t.clock(228-74);for(unsigned x=0;x<160;++x)check(lit(t,x)==(x<32),"RESP preserves active serializer");
 // A visible reset does not initiate a primary copy; its later duplicate
 // start decodes remain functional, and next scanline primary returns.
 init(t);t.writeRegister(4,1);t.writeRegister(0x1b,0x80);t.clock(68+90);t.writeRegister(0x10,0);t.clock(228-158+228);
 check(!lit(t,95)&&lit(t,111),"visible RESP suppresses immediate primary only");check(lit(t,95,1)&&lit(t,111,1),"next line start decodes");
 init(t);t.writeRegister(0x1d,2);t.writeRegister(4,1);t.clock(68+90);t.writeRegister(0x12,0);t.clock(70+228);check(!lit(t,94)&&lit(t,110)&&lit(t,94,1),"RESM visible suppresses primary");
 init(t);t.writeRegister(0x1f,2);t.clock(68+90);t.writeRegister(0x14,0);t.clock(70);check(lit(t,94),"RESBL visible starts ball");
 // A stretched copy that crosses the line edge keeps serial state.
 init(t);t.writeRegister(0x1b,0xff);t.writeRegister(4,7);t.clock(68+145);t.writeRegister(0x10,0);t.clock(15+228); // first primary at next line x151
 t.clock(228);for(unsigned x=0;x<160;++x)check(lit(t,x,2)==(x<23||x>=151),"serializer crosses horizontal blank");
 // A NUSIZ size change acts on the active bit counter, rather than re-indexing the graphic.
 init(t);t.writeRegister(0x1b,0x80);t.writeRegister(4,7);t.clock(68+2);t.writeRegister(4,0);t.clock(158);check(lit(t,0)&&lit(t,1)&&lit(t,2)&&!lit(t,3),"mid-copy size clock preserves bit index");
 // Serializer must progress in VBLANK even though the output is black.
 init(t);t.writeRegister(0x1b,0xff);t.writeRegister(1,2);t.clock(68+5);t.writeRegister(1,0);t.clock(155);check(!lit(t,4)&&!lit(t,5)&&lit(t,6)&&lit(t,7)&&!lit(t,8),"VBLANK masks but does not freeze serializer");
}
void motion(){Tia t;
 // Place each object well away from the edges, exercise every motion code.
 for(unsigned i=0;i<5;++i)for(unsigned n=0;n<16;++n){
  init(t);
  unsigned latency=i<2?5:4;
  if(i<2)t.writeRegister(0x1b+i,0x80);else if(i<4)t.writeRegister(0x1d+i-2,2);else t.writeRegister(0x1f,2);
  t.clock(68+50-latency);t.writeRegister(0x10+i,0);t.clock(160-50+latency+228); // visible row 2, start of blank
  t.writeRegister(0x20+i,n<<4);t.writeRegister(0x2a,0);t.clock(228);
  int expected=50-(n<8?int(n):int(n)-16);
  for(unsigned x=0;x<160;++x)check(lit(t,x,2)==(x==unsigned(expected)),"HMOVE full signed range all five objects");
  t.clock(228);for(unsigned x=0;x<160;++x)check(lit(t,x,3)==(x==unsigned(expected)),"HMOVE displacement persists");
 }
 // HMOVE without motion values still blanks eight clocks but preserves net position.
 init(t);t.writeRegister(9,0xce);t.writeRegister(0x2a,0);t.clock(228);t.clock(228);
 for(unsigned x=0;x<160;++x){check(lit(t,x)==(x>=8),"HMOVE extended HBLANK");check(lit(t,x,1),"HMOVE blank not carried into next line");}
 // HMCLR during the comparator sequence must change the remaining pulse count.
 init(t);t.writeRegister(0x1b,0x80);t.clock(68+45);t.writeRegister(0x10,0);t.clock(115+228);
 t.writeRegister(0x20,0x70);t.writeRegister(0x2a,0);t.clock(20);t.writeRegister(0x2b,0);t.clock(208);
 check(lit(t,50,2)&&!lit(t,43,2),"HMCLR during motion comparator sequence");
 // A strobe near the end of the previous line produces no current-line comb.
 init(t);t.writeRegister(9,0xce);t.clock(225);t.writeRegister(0x2a,0);t.clock(3+228);
 check(lit(t,0)&&!lit(t,0,1)&&lit(t,8,1),"late SEC crosses line boundary");
}

}
int main(){try{players();missiles();resets();motion();std::cout<<"PASS: "<<count<<" object serializer assertions\n";}catch(const std::exception& e){std::cerr<<"FAIL after "<<count<<": "<<e.what()<<'\n';return 1;}}
