#include "Cipher2600/Hardware.hpp"
#include <iostream>
#include <stdexcept>
using namespace cipher2600;
unsigned checks=0;
void check(bool v,const char* msg){++checks;if(!v)throw std::runtime_error(msg);}
int main(){try{
 for(auto tv:{Tia::Television::NTSC,Tia::Television::PAL,Tia::Television::SECAM}){
  Tia t;t.setTelevision(tv);t.reset();
  const unsigned duration=tv==Tia::Television::NTSC?156:static_cast<unsigned>((uint64_t(156)*3546895+1789772)/3579545);
  for(unsigned mask=0;mask<16;++mask){
   InputState in;for(unsigned p=0;p<2;++p){in.boosters[p]={true,bool(mask&(2u<<(2*p))),bool(mask&(1u<<(2*p)))};in.ports[p].fire=bool(mask&(1u<<p));}
   t.setInput(in);t.writeRegister(1,0x80);t.clock(1000);for(unsigned i=0;i<4;++i)check(!t.readRegister(8+i),"held dump");
   t.writeRegister(1,0);t.clock(duration-1);for(unsigned i=0;i<4;++i)check(!t.readRegister(8+i),"before nominal threshold");
   t.clock(1);for(unsigned i=0;i<4;++i)check(bool(t.readRegister(8+i))==bool(mask&(1u<<i)),"independent analog buttons");
   for(unsigned p=0;p<2;++p)check(bool(t.readRegister(12+p))!=in.ports[p].fire,"digital fire passthrough");
   in.boosters[0]={true,false,false};in.boosters[1]={true,false,false};t.setInput(in);t.clock(1000);for(unsigned i=0;i<4;++i)check(bool(t.readRegister(8+i))==bool(mask&(1u<<i)),"open circuit retains charge");
   t.writeRegister(1,0x80);t.writeRegister(1,0);t.clock(1000);for(unsigned i=0;i<4;++i)check(!t.readRegister(8+i),"release and dump clear");
  }
 }
 Core c;c.initialize();auto& b=c.bus();InputState in;in.boosters[0]={true,true,false};in.ports[0].left=true;in.ports[0].fire=true;in.paddles[0]={true,0,true};in.paddles[2]={true,0,false};c.setInput(in);
 b.write(1,0x80);b.write(1,0);b.beginInstruction();b.finishInstruction(500);
 check(!(b.read(8)&0x80)&&(b.read(9)&0x80)&&(b.read(10)&0x80),"paddle isolation and other port coexistence");
 check((b.read(0x280)&0xf0)==0xb0&&!(b.read(12)&0x80),"RIOT direction and base fire");
 in.driving[0]={true,0,false};c.setInput(in);b.write(1,0x80);b.write(1,0);b.beginInstruction();b.finishInstruction(500);check(!(b.read(9)&0x80),"driving takes precedence");
 in.driving[0]={};in.keypads[0]={true,1};c.setInput(in);b.write(0x281,0xf0);b.write(0x280,0xef);b.write(1,0x80);b.write(1,0);b.beginInstruction();b.finishInstruction(500);check(!(b.read(8)&0x80)&&(b.read(9)&0x80),"keypad takes precedence");
 in={};in.boosters[1]={true,true,true};c.setInput(in);uint8_t levels[]={1,0};check(c.mountKidVidTape(levels,nullptr,2,100),"mount kid vid");b.write(1,0x80);b.write(1,0);b.beginInstruction();b.finishInstruction(500);check(!(b.read(10)&0x80)&&!(b.read(11)&0x80),"mounted Kid Vid isolates booster");c.ejectKidVidTape();b.beginInstruction();b.finishInstruction(500);check((b.read(10)&0x80)&&(b.read(11)&0x80),"eject restores requested grip");
 auto h=cipher2600_create();check(h&&cipher2600_set_booster(h,0,3)&&cipher2600_set_booster(h,1,-1),"C API valid");check(!cipher2600_set_booster(h,2,0)&&!cipher2600_set_booster(h,0,4)&&!cipher2600_set_booster(h,0,-2)&&!cipher2600_set_booster(nullptr,0,0),"C API invalid");cipher2600_destroy(h);
 std::cout<<"PASS "<<checks<<" Booster Grip assertions\n";
 }catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
