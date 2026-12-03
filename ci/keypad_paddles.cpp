#include "Cipher2600/Hardware.hpp"
#include <iostream>
#include <stdexcept>
using namespace cipher2600;
namespace {
unsigned checks=0;
void check(bool v,const char* m){++checks;if(!v)throw std::runtime_error(m);}
void keypad(){
 Core c;c.initialize();auto& b=c.bus();
 for(unsigned port=0;port<2;++port)for(unsigned key=0;key<12;++key){
   InputState in;in.keypads[port]={true,static_cast<uint16_t>(1u<<key)};
   in.ports[port]={true,true,true,true,true};in.paddles[2*port]={true,0,true};c.setInput(in);
   unsigned shift=port?0:4;b.write(0x281,0xf<<shift);
   for(unsigned row=0;row<4;++row){
     b.write(0x280,static_cast<uint8_t>(0xff^(1u<<(shift+row))));
     // Step clocks directly through bus instructions; the core is Ready with no ROM.
     b.beginInstruction();b.finishInstruction(500);
     check((b.read(0x280)&(0xf<<shift))==((0xf^(1u<<row))<<shift),"row outputs and joystick isolation");
     for(unsigned col=0;col<3;++col){unsigned reg=col==2?12+port:8+2*port+col;
       check((b.read(reg)&0x80)==((key==3*row+col)?0:0x80),"key matrix row/column");}
   }
   b.write(0x281,0);b.beginInstruction();b.finishInstruction(500);
   check((b.read(12+port)&0x80)!=0,"input rows are high");
 }
 InputState in;in.keypads[0]={true,0x805};in.keypads[1]={true,2};c.setInput(in);
 b.write(0x281,0xff);b.write(0x280,0xee);b.beginInstruction();b.finishInstruction(500);
 check(!(b.read(8)&0x80)&&!(b.read(12)&0x80)&&!(b.read(11)&0x80),"two independent keypads and simultaneous keys");
 b.write(1,0x40);b.write(0x280,0xff);check(!(b.read(12)&0x80),"keypad fire latch");b.write(1,0);check(b.read(12)&0x80,"clear keypad latch");
 auto h=cipher2600_create();check(h&&cipher2600_set_keypad(h,0,0xfff)&&cipher2600_set_keypad(h,1,-1),"C API valid keypads");check(!cipher2600_set_keypad(h,2,0)&&!cipher2600_set_keypad(h,0,4096)&&!cipher2600_set_keypad(h,1,-2),"C API reject invalid input");cipher2600_destroy(h);
}
void paddles(){
 for(auto tv:{Tia::Television::NTSC,Tia::Television::PAL,Tia::Television::SECAM}){
   Tia t;t.setTelevision(tv);t.reset();InputState in;
   for(unsigned pos=0;pos<256;++pos){
     for(unsigned i=0;i<4;++i)in.paddles[i]={true,static_cast<uint8_t>(pos),false};t.setInput(in);t.writeRegister(1,0x80);t.clock(100);t.writeRegister(1,0);
     unsigned duration=156+(pos*86484+127)/255;
     if(tv!=Tia::Television::NTSC)duration=(uint64_t(duration)*3546895+1789772)/3579545;
     t.clock(duration-1);for(unsigned i=0;i<4;++i)check(!t.readRegister(8+i),"capacitor below nominal threshold");
     t.clock(1);for(unsigned i=0;i<4;++i)check(t.readRegister(8+i)==0x80,"capacitor reaches threshold");
   }
   t.setInput({});t.writeRegister(1,0x80);t.writeRegister(1,0);t.clock(228000);for(unsigned i=0;i<4;++i)check(!t.readRegister(8+i),"disconnected cap cannot charge");
   in.paddles[0]={true,255,false};in.paddles[1]={true,0,false};t.setInput(in);t.clock(1000);check(!t.readRegister(8)&&t.readRegister(9)==0x80,"independent capacitors");
   in.paddles[0].position=0;t.setInput(in);check(!t.readRegister(8),"pot movement does not teleport voltage");t.clock(156);check(t.readRegister(8)==0x80,"charge at new rate");
 }
}
}
int main(){try{keypad();paddles();std::cout<<"PASS "<<checks<<" keypad/paddle checks\n";}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
