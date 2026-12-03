#include "Cipher2600/Hardware.hpp"
#include <iostream>
#include <stdexcept>
using namespace cipher2600;
unsigned checks=0;
void check(bool ok,const char* msg){++checks;if(!ok)throw std::runtime_error(msg);}
int main(){try{
 Core c;c.initialize();std::vector<uint8_t> rom(4096,0xea);rom[4092]=0;rom[4093]=0xf0;check(c.loadRom(rom),"ROM load");
 constexpr unsigned high[4]={3,2,0,1};
 for(unsigned p=0;p<2;++p)for(unsigned detent=0;detent<16;++detent)for(unsigned fire=0;fire<2;++fire){
   InputState in{};in.driving[p]={true,static_cast<uint8_t>(detent),fire!=0};
   in.ports[p]={true,true,true,true,true};in.paddles[2*p]={true,128,true};in.paddles[2*p+1]={true,128,true};
   c.setInput(in);auto expected=static_cast<uint8_t>(0xffu&~((3u^high[detent&3])<<(p?0:4)));
   check(c.bus().read(0x280)==expected,"Gray encoder / isolation");
   check((c.bus().read(0xc+p)&0x80)==(fire?0:0x80),"driving trigger");
   check((c.bus().read(0xc+(p^1))&0x80)==0x80,"other port trigger");
   c.reset();check(c.bus().read(0x280)==expected,"driving retained over reset");
   in.driving[p].connected=false;c.setInput(in);
   check(c.bus().read(0x280)==(p?0xf0:0x0f),"restore joystick and paddles");
 }
 InputState both{};both.driving[0]={true,1,true};both.driving[1]={true,3,false};c.setInput(both);
 check(c.bus().read(0x280)==0xed,"independent two-player encoder states");
 c.initialize();check(c.bus().read(0x280)==0xff,"initialize disconnects controllers");
 auto h=cipher2600_create();check(h!=nullptr,"C ABI handle");check(cipher2600_set_driving(h,0,15,1)==1,"C ABI valid wheel");check(cipher2600_set_driving(h,1,-1,0)==1,"C ABI disconnect");check(!cipher2600_set_driving(h,2,0,0),"C ABI port bounds");check(!cipher2600_set_driving(h,0,16,0),"C ABI detent bounds");check(!cipher2600_set_driving(h,0,-2,0),"C ABI negative bounds");check(!cipher2600_set_driving(nullptr,0,0,0),"C ABI null");cipher2600_destroy(h);
 std::cout<<"PASS: "<<checks<<" driving controller assertions\n";return 0;
 }catch(const std::exception&e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}}
