#include "Cipher2600/Hardware.hpp"
#include <iostream>
#include <vector>
using namespace cipher2600;
int main(){
 Tia t;Riot6532 riot;Cartridge cart;MemoryBus bus(t,riot,cart);Cpu6507 cpu;
 std::vector<uint8_t> rom(4096,0xea);rom[4092]=0;rom[4093]=0xf0;
 rom[2]=0xa5;rom[3]=0x80;rom[4]=0x6b;
 unsigned cases=0,failures=0;
 for(unsigned d=0;d<2;++d)for(unsigned carry=0;carry<2;++carry){
   rom[0]=d?0xf8:0xd8;rom[1]=carry?0x38:0x18;
   for(unsigned operand=0;operand<256;++operand){
      rom[5]=static_cast<uint8_t>(operand);if(!cart.load(rom,Cartridge::Mapper::M4K))return 2;
      for(unsigned accumulator=0;accumulator<256;++accumulator){
         bus.write(0x80,static_cast<uint8_t>(accumulator));cpu.reset(bus);
         for(unsigned i=0;i<4;++i)cpu.step(bus);
         unsigned intermediate=accumulator&operand;
         unsigned rotated=(intermediate+256*carry)/2;
         unsigned expected=rotated;
         bool n=rotated>=128,z=rotated==0,v=((rotated/64)%2)!=((rotated/32)%2),c=(rotated&64)!=0;
         if(d){
            const unsigned low=intermediate%16,high=intermediate/16;
            if(low+low%2>=6)expected=(expected/16)*16+(expected+6)%16;
            c=high+high%2>=6;
            if(c)expected=(expected+96)%256;
         }
         unsigned flags=(n?128:0)|(v?64:0)|(z?2:0)|(c?1:0);
         ++cases;if(cpu.a()!=expected||(cpu.status()&0xc3)!=flags){++failures;if(failures<=5)std::cerr<<"ARR mismatch "<<d<<' '<<carry<<' '<<accumulator<<' '<<operand<<'\n';}
      }
   }
 }
 std::cout<<"ARR cases="<<cases<<" failed="<<failures<<'\n';return failures?1:0;
}
