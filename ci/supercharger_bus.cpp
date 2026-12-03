#include "Cipher2600/Hardware.hpp"
#include <algorithm>
#include <vector>
#include <array>
#include <iostream>
using namespace cipher2600;
namespace {unsigned checks=0,failures=0;
void check(bool ok,int line){++checks;if(!ok){++failures;std::cerr<<"FAIL line "<<line<<'\n';}}
#define CHECK(x) check((x),__LINE__)
std::vector<uint8_t> cassette(){
 std::vector<uint8_t> b(2*8448);
 for(unsigned load=0;load<2;++load){
  const unsigned base=load*8448,h=base+8192;
  b[h]=0x34;b[h+1]=0xf2;b[h+2]=0x0a;b[h+3]=24;b[h+5]=load+1;
  for(unsigned page=0;page<24;++page){
   const unsigned bank=page/8,p=page%8;
   const uint8_t value=static_cast<uint8_t>(0x20+bank*0x10+p+load*0x40);
   std::fill_n(b.begin()+base+page*256,256,value);
   b[h+16+page]=static_cast<uint8_t>(p*4+bank);
   b[h+64+page]=static_cast<uint8_t>(0x55-b[h+16+page]);
  }
  unsigned sum=0;for(unsigned i=0;i<8;++i)sum+=b[h+i];b[h+4]=static_cast<uint8_t>(0x55-sum);
 }return b;
}
}
int main(){
 Tia t;Riot6532 r;Cartridge cart;MemoryBus bus(t,r,cart);
 auto b=cassette();CHECK(cart.load(b,Cartridge::Mapper::Supercharger));
 CHECK(bus.read(0xfffc)==0x34);CHECK(bus.read(0xfffd)==0xf2);
 auto configure=[&](unsigned v){for(unsigned j=0;j<6;++j)bus.read(0x80+j);bus.read(0xf000+v);bus.read(0xfff8);};
 constexpr unsigned banks[8][2]={{2,3},{0,3},{2,0},{0,2},{2,3},{1,3},{2,1},{1,2}};
 for(unsigned load=0;load<2;++load){
  CHECK(cart.selectSuperchargerLoad(load+1));CHECK(!cart.selectSuperchargerLoad(99));
  for(unsigned mode=0;mode<8;++mode){configure(mode*4);
   for(unsigned half=0;half<2;++half)for(unsigned page=0;page<8;++page){
    const auto bank=banks[mode][half];unsigned addr=0xf000+half*2048+page*256+0x80;
    CHECK(bus.read(addr)==(bank==3?0:0x20+bank*0x10+page+load*0x40));
   }
  }
 }
 // Delayed write must count DISTINCT addresses across console and cart.
 configure(0x0a);bus.read(0xf0a5);bus.read(0x80);bus.read(0x80);bus.read(0x81);bus.read(0x82);bus.read(0x83);
 CHECK(bus.read(0xf345)==0xa5);CHECK(bus.read(0xf345)==0xa5);
 // Control strobe at fifth address must not write the old mapped RAM bank.
 configure(0x0a);const auto before=bus.read(0xfff8); // reconfig; re-establish known state below
 (void)before;configure(0x0a);bus.read(0xf00c);for(unsigned j=0;j<4;++j)bus.read(0x80+j);bus.read(0xfff8);
 // Now lower bank 0, upper bank 2; bank 0's $7f8 must remain original.
 CHECK(bus.read(0xf7f8)==0x67);
 // An expired write arm cannot fire at sixth distinct address.
 configure(0x0a);bus.read(0xf0aa);for(unsigned j=0;j<5;++j)bus.read(0x80+j);CHECK(bus.read(0xf456)==0x84);
 // A pending write expiring on a non-cartridge address cannot swallow a new latch.
 configure(0x0a);bus.read(0xf0aa);for(unsigned j=0;j<5;++j)bus.read(0x80+j);bus.read(0xf0bc);for(unsigned j=0;j<4;++j)bus.read(0x80+j);CHECK(bus.read(0xf456)==0xbc);
 // Decoded loader first/next-load state and preservation of non-cleared RAM.
 {
  Core core;core.initialize();auto image=cassette();
  // First load executes actual CPU instructions to request the second load.
  const unsigned pos=18*256+0x34;
  constexpr uint8_t request[]={0xa9,2,0x85,0xfa,0xad,0x00,0xf0,0xad,0xf8,0xff,0x4c,0x00,0xf8};
  std::copy_n(request,sizeof(request),image.begin()+pos);
  image[8448+pos]=0xa9;image[8448+pos+1]=0x77; // distinct second-load entry
  CHECK(core.loadRom(image,Cartridge::Mapper::Supercharger));
  CHECK(core.cpu().programCounter()==0xf234&&core.cpu().sp()==0xff&&core.cpu().x()==0xff&&core.cpu().y()==0);
  CHECK(core.riot().readRam(0x80)==0x0a&&core.riot().readRam(0xfa)==0xcd&&core.riot().readRam(0xfe)==0x34&&core.riot().readRam(0xff)==0xf2);
  core.bus().write(0x81,0x42);core.bus().write(0xa0,0x66);
  for(unsigned i=0;i<5;++i)core.stepInstruction();
  CHECK(core.cpu().programCounter()==0xf800&&core.riot().readRam(0xfa)==2);
  core.stepInstruction(); // decoded second load then LDA #$77
  CHECK(core.cpu().programCounter()==0xf236&&core.cpu().a()==0x77);
  CHECK(core.riot().readRam(0x81)==0&&core.riot().readRam(0xa0)==0x66&&core.riot().readRam(0xfa)==0xcd);
  core.reset();CHECK(core.cpu().programCounter()==0xf234&&core.riot().readRam(0xfa)==0xcd);
 }
 // Malformed header rejects before changing the installed image.
 auto bad=b;bad[8192+4]^=1;CHECK(!cart.load(bad,Cartridge::Mapper::Supercharger));CHECK(cart.mapper()==Cartridge::Mapper::Supercharger);
 // Real supplied firmware must start with ROM selected and writes disabled,
 // regardless of cassette control byte. Synthetic ROM contains no copyrighted firmware.
 std::array<uint8_t,2048> firmware{};firmware.fill(0xea);firmware[2044]=0;firmware[2045]=0xf8;
 CHECK(cart.setSuperchargerFirmware(firmware.data(),firmware.size()));cart.reset();
 CHECK(bus.read(0xfffc)==0);CHECK(bus.read(0xfffd)==0xf8);CHECK(bus.read(0xf900)==0xea);
 bus.read(0xf0a5);for(unsigned j=0;j<4;++j)bus.read(0x80+j);CHECK(bus.read(0xf345)==0);
 // Tape comparator is clocked from emulated CPU cycles, not wall time.
 const int16_t pcm[]={-100,100,-100,100};CHECK(cart.setSuperchargerTapePCM(pcm,4,8000));cart.reset();
 CHECK(bus.read(0xfff9)==0);cart.tickCpu(150);CHECK(bus.read(0xfff9)==1);cart.tickCpu(150);CHECK(bus.read(0xfff9)==0);cart.tickCpu(150);CHECK(bus.read(0xfff9)==1);
 std::cout<<checks<<" Supercharger assertions, "<<failures<<" failures\n";return failures?1:0;
}
