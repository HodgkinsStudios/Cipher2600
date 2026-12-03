#include "Cipher2600/Hardware.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace cipher2600;
namespace {
unsigned checks=0;
void ck(bool v,const char* m){++checks;if(!v)throw std::runtime_error(m);}
constexpr unsigned ntsc=3579545,pal=3546895;
unsigned hz(bool p){return p?pal:ntsc;}
void tia(){
 Tia t;t.reset();long double expected=0;uint64_t samples=0;
 for(unsigned i=0;i<400;++i){bool p=i%3!=0; t.setTelevision(p?(i%2?Tia::Television::PAL:Tia::Television::SECAM):Tia::Television::NTSC);
  const unsigned n=113+(i*7919)%7111; t.clock(n);samples+=t.takeAudio().size();expected+=static_cast<long double>(n)*31400/hz(p);
  ck(samples==static_cast<uint64_t>(expected),"regional TIA sample phase");
 }
}
std::vector<uint8_t> scImage(){std::vector<uint8_t> r(8448);auto* h=r.data()+8192;h[0]=0;h[1]=0xf0;h[3]=1;h[4]=0x64;h[64]=0x55;return r;}
void cassette(){
 Cartridge c;ck(c.load(scImage(),Cartridge::Mapper::Supercharger),"cassette fixture");std::array<uint8_t,2048> fw{};ck(c.setSuperchargerFirmware(fw.data(),fw.size()),"firmware fixture");c.reset();
 std::vector<int16_t> pcm(192000);for(size_t i=0;i<pcm.size();++i)pcm[i]=(i%2)?-1:1;
 for(unsigned rate:{8000u,44100u,88200u,192000u}){
  c.setPal(false);ck(c.setSuperchargerTapePCM(pcm.data(),pcm.size(),rate),"mount external PCM");c.tickCpu(1234567);ck(c.read(0x1ff9)==1,"unstarted tape stays at origin");
  long double expected=0;
  for(unsigned i=0;i<1000;++i){bool p=(i%4)>=2; c.setPal(p);
   const unsigned n=1+(i*73)%1400; c.tickCpu(n);expected+=static_cast<long double>(n)*3*rate/hz(p);
   const auto idx=static_cast<uint64_t>(expected);const auto want=idx>=pcm.size()?1:(idx%2?0:1);
   ck(c.read(0x1ff9)==want,"cassette position across region changes");
   c.setPal(!p);ck(c.read(0x1ff9)==want,"no cassette jump on zero-time region switch");c.setPal(p);
  }
  c.tickCpu(0xffffffffu);ck(c.read(0x1ff9)==1,"large batch clamps at EOF");c.setPal(true);ck(c.read(0x1ff9)==1,"EOF remains idle after switching");
 }
}
void dpc(){
 Cartridge c;std::vector<uint8_t> r(10240);for(unsigned i=0;i<2048;++i)r[10239-i]=uint8_t(i);ck(c.load(r,Cartridge::Mapper::DPC),"DPC fixture");
 c.write(0x1045,255);c.write(0x105d,0x10);c.write(0x1055,0);
 long double expected=0;
 for(unsigned i=0;i<1000;++i){bool p=i%3!=0;c.setPal(p);const unsigned n=1+(i*113)%1021;c.tickCpu(n);expected+=static_cast<long double>(n)*3*18400/hz(p);
  ck(c.read(0x100d)==uint8_t(255-static_cast<uint64_t>(expected)),"DPC free-running oscillator phase");
 }
}
void flash(){
 Cartridge c;std::vector<uint8_t> r(28672,0);ck(c.load(r,Cartridge::Mapper::FA2),"FA2 fixture");c.write(0x10ff,2);c.read(0x1ff4);
 auto n=(uint64_t(ntsc)*101000+2999999)/3000000;c.tickCpu(1234);c.setPal(true);n=((n-1234)*pal+ntsc-1)/ntsc;
 c.tickCpu(static_cast<unsigned>(n-1));ck(c.read(0x1ff4)&0x40,"flash still busy before converted deadline");c.tickCpu(1);ck(!(c.read(0x1ff4)&0x40),"flash completes at converted deadline");
}
}
int main(){try{tia();cassette();dpc();flash();std::cout<<"PASS "<<checks<<" live regional clock continuity assertions\n";return 0;}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
