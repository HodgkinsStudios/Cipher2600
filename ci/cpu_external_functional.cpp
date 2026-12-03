// Optional independent Klaus Dormann NMOS 6502 functional test.
// The external test binary is not distributed with Cipher2600. This target
// links the real CPU implementation, replacing only the 13-bit console bus
// with the 64-KiB flat memory required by the external test program.
#include "Cipher2600/Hardware.hpp"
#include <array>
#include <fstream>
#include <iostream>
#include <iomanip>
using namespace cipher2600;
namespace { std::array<uint8_t,65536> memory{}; uint64_t busCycles=0; }
namespace cipher2600 {
uint8_t MemoryBus::read(uint16_t address) noexcept {++busCycles;return memory[address];}
void MemoryBus::write(uint16_t address,uint8_t value) noexcept {++busCycles;memory[address]=value;}
}
int main(int argc,char** argv) {
 if(argc!=2){std::cerr<<"Usage: Cipher2600_CpuFunctional external-6502_functional_test.bin\n";return 2;}
 std::ifstream in(argv[1],std::ios::binary);
 if(!in.read(reinterpret_cast<char*>(memory.data()),memory.size())||in.peek()!=std::char_traits<char>::eof()){
   std::cerr<<"Expected a 65536-byte functional test image\n";return 2;
 }
 memory[0xfffc]=0;memory[0xfffd]=4;
 Tia t;Riot6532 r;Cartridge ca;MemoryBus bus(t,r,ca);Cpu6507 cpu;cpu.reset(bus);busCycles=0;
 constexpr uint64_t limit=100000000;
 for(uint64_t i=1;i<=limit;++i){
   const auto pc=cpu.programCounter();const unsigned ticks=cpu.step(bus);
   if(cpu.programCounter()==pc||!ticks||cpu.jammed()){
     const bool pass=pc==0x3469&&cpu.programCounter()==pc&&!cpu.jammed();
     std::cout<<(pass?"PASS":"FAIL")<<" PC=$"<<std::hex<<pc<<" A=$"<<unsigned(cpu.a())<<" X=$"<<unsigned(cpu.x())<<" Y=$"<<unsigned(cpu.y())<<" P=$"<<unsigned(cpu.status())<<std::dec<<" instructions="<<i<<" cycles="<<cpu.executedCycles()<<" bus_accesses="<<busCycles<<'\n';
     return pass&&busCycles==cpu.executedCycles()?0:1;
   }
 }
 std::cerr<<"Instruction budget exhausted at PC=$"<<std::hex<<cpu.programCounter()<<'\n';return 1;
}
