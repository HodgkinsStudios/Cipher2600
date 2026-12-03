#include "Cipher2600/Hardware.hpp"
#include <iostream>
#include <algorithm>
#include <stdexcept>
using namespace cipher2600;
namespace {
unsigned checks=0;
void check(bool b,const char* m){++checks;if(!b)throw std::runtime_error(m);}
std::vector<uint8_t> banked(unsigned count,unsigned size){std::vector<uint8_t> r(count*size);for(unsigned i=0;i<count;++i)std::fill_n(r.begin()+i*size,size,static_cast<uint8_t>(0x10+i));return r;}
void e7(){Cartridge c;
 for(unsigned count:{4u,6u,8u}){
  auto rom=banked(count,2048);check(c.load(rom,Cartridge::Mapper::E7),"E7 size");check(c.read(0x1a00)==0x10+count-1,"E7 fixed ROM bank");
  for(unsigned sel=0;sel<7;++sel){unsigned expected=count==8?sel:count==6?(sel<2?sel:sel-2):(sel<4?0:sel-4);c.read(0x1fe0+sel);check(c.read(0x1000)==0x10+expected,"E7 ROM select");check(c.read(0x1a00)==0x10+count-1,"E7 upper remains fixed");}
  c.write(0x1fe7,0);c.write(0x1000,0xab);c.write(0x13ff,0xcd);check(c.read(0x1400)==0xab&&c.read(0x17ff)==0xcd,"E7 1KiB RAM");
  for(unsigned bank=0;bank<4;++bank){c.write(0x1fe8+bank,0);c.write(0x1800,bank+42);c.write(0x18ff,bank+88);}
  for(unsigned bank=0;bank<4;++bank){c.read(0x1fe8+bank);check(c.read(0x1900)==bank+42&&c.read(0x19ff)==bank+88,"E7 banked RAM");}
  c.write(0x1fe6,0);check(c.read(0x1000)==0x10+count-2,"E7 restore ROM");c.read(0x1fe7);check(c.read(0x1400)==0xab,"E7 retains RAM across switches");
 }
 auto e=banked(6,2048);e[32]=0xad;e[33]=0xe5;e[34]=0xff;check(c.load(e)&&c.mapper()==Cartridge::Mapper::E7,"12 KiB E7 detection");
 auto fa=banked(3,4096);check(c.load(fa)&&c.mapper()==Cartridge::Mapper::FA,"12 KiB FA detection");c.write(0x1000,0x83);check(c.read(0x1100)==0x83,"FA RAM");for(unsigned i=0;i<3;++i){c.read(0x1ff8+i);check(c.read(0x1200)==0x10+i,"FA banking");}
}
void startup(){
 Cartridge c;
 auto e=banked(4,2048);e[0]=0xea;for(unsigned i=0;i<3;++i){e[300+i*3]=0xad;e[301+i*3]=0xe4+i;e[302+i*3]=0xff;}
 check(c.load(e)&&c.mapper()==Cartridge::Mapper::E7,"8K E7 distinct mirrored selectors");
 auto p=banked(8,1024);p[0]=0xea;const uint8_t signatures[]={0xad,0xe1,0xff,0x2c,0xe3,0x3f,0xad,0xf2,0xff,0x8d,0xf3,0x7f};std::copy_n(signatures,12,p.begin()+300);
 check(c.load(p)&&c.mapper()==Cartridge::Mapper::E0,"E0 multiple segment selectors");
 p[500]=0xad;p[501]=0xf8;p[502]=0xff;check(c.load(p)&&c.mapper()==Cartridge::Mapper::F8,"ambiguous E0 remains F8");
 for(auto m:{Cartridge::Mapper::F4,Cartridge::Mapper::F4SC,Cartridge::Mapper::F8}){
   const unsigned n=m==Cartridge::Mapper::F8?2:8;auto rom=banked(n,4096);
   check(c.load(rom,m),"startup mapper load");check(c.bank()==(n==8?0:1),"mapper startup default");
   for(unsigned i=0;i<n;++i){check(c.setStartBank(i),"set valid bank");c.reset();check(c.bank()==i&&c.read(0x1200)==0x10+i,"startup bank persists across reset");}
   check(!c.setStartBank(n)&&!c.setStartBank(-2),"invalid override rejected");check(c.setStartBank(-1),"clear override");c.reset();check(c.bank()==(n==8?0:1),"restore startup default");
 }
 auto r=banked(2,4096);r[0xffc]=0x00;r[0xffd]=0xf2;r[0x1ffc]=0x10;r[0x1ffd]=0xf2;
 Core core;core.initialize();check(core.loadRom(r,Cartridge::Mapper::F8),"core startup test");check(core.cpu().programCounter()==0xf210,"default vector");check(core.setCartridgeStartBank(0)&&core.cpu().programCounter()==0xf200,"override vector");core.reset();check(core.cpu().programCounter()==0xf200,"reset preserves vector override");check(core.loadRom(r,Cartridge::Mapper::F8)&&core.cpu().programCounter()==0xf210,"new ROM clears override");
 auto h=cipher2600_create();check(cipher2600_load_rom(h,r.data(),r.size(),3)==1,"C ABI F8 load");check(cipher2600_set_start_bank(h,0)==1&&cipher2600_set_start_bank(h,2)==0&&cipher2600_set_start_bank(h,-1)==1,"C ABI override validation");cipher2600_destroy(h);
}

void cvSmall(){Cartridge c;std::vector<uint8_t> r(2048,0xea);r[10]=0x99;r[11]=0;r[12]=0xf4;check(c.load(r)&&c.mapper()==Cartridge::Mapper::CV,"CV autodetect");c.write(0x1400,0x51);c.write(0x17ff,0x79);check(c.read(0x1000)==0x51&&c.read(0x13ff)==0x79&&c.read(0x1800)==0xea,"CV RAM and ROM");for(unsigned n=32;n<=2048;n*=2){std::vector<uint8_t> s(n);for(unsigned i=0;i<n;++i)s[i]=i%251;check(c.load(s)&&c.mapper()==Cartridge::Mapper::M2K,"small power-of-two ROM");for(unsigned off=0;off<4096;++off)check(c.read(0x1000+off)==s[off%n],"small ROM address mirroring");}check(!c.load(std::vector<uint8_t>(33)),"reject non-power-of-two ROM");}
void writePorts(){
 Tia t;Riot6532 r;Cartridge c;MemoryBus b(t,r,c);
 struct Layout{Cartridge::Mapper mapper;unsigned size;uint16_t write,read;};
 for(const auto& m: {Layout{Cartridge::Mapper::F8SC,8192,0x1025,0x10a5},
     Layout{Cartridge::Mapper::F6SC,16384,0x1025,0x10a5},Layout{Cartridge::Mapper::F4SC,32768,0x1025,0x10a5},
     Layout{Cartridge::Mapper::EFSC,65536,0x1025,0x10a5},Layout{Cartridge::Mapper::FA,12288,0x10a5,0x11a5},
     Layout{Cartridge::Mapper::FA2,24576,0x10a5,0x11a5},Layout{Cartridge::Mapper::CV,2048,0x1525,0x1125},
     Layout{Cartridge::Mapper::ThreeE,8192,0x1525,0x1125},Layout{Cartridge::Mapper::E7,16384,0x1025,0x1425}}){
   check(c.load(std::vector<uint8_t>(m.size,0xea),m.mapper),"write-port layout");
   if(m.mapper==Cartridge::Mapper::ThreeE)b.write(0x3e,5);
   if(m.mapper==Cartridge::Mapper::E7)b.write(0x1fe7,0);
   for(unsigned v=0;v<256;++v){b.write(m.write,static_cast<uint8_t>(~v));check(b.read(m.read)==static_cast<uint8_t>(~v),"RAM prior value");
     b.write(0x80,static_cast<uint8_t>(v));check(b.read(m.write)==v,"open bus read from write port");check(b.read(m.read)==v,"unwanted write side effect");}
 }
 check(c.load(banked(8,2048),Cartridge::Mapper::E7),"E7 banked port");
 for(unsigned i=0;i<4;++i){b.write(0x1fe8+i,0);b.write(0x80,0x61+i);check(b.read(0x1825)==0x61+i,"E7 banked open bus");}
 for(unsigned i=0;i<4;++i){b.write(0x1fe8+i,0);check(b.read(0x1925)==0x61+i,"E7 isolated bank write");}
 auto fe=banked(2,4096);fe[0]=0xea;const uint8_t signature[]={0x20,0x00,0xf0,0x84,0xd6};std::copy_n(signature,5,fe.begin()+500);
 check(c.load(fe)&&c.mapper()==Cartridge::Mapper::FE,"FE documented detection signature");
}
void expandedBoards(){
 Cartridge c;
 struct Board {Cartridge::Mapper type;unsigned count,hotspot,start;const char* tag;bool ram;};
 for(auto m:{Board{Cartridge::Mapper::DF,32,0x1fc0,15,"DFDF",false},Board{Cartridge::Mapper::DFSC,32,0x1fc0,15,"DFSC",true},Board{Cartridge::Mapper::BF,64,0x1f80,1,"BFBF",false},Board{Cartridge::Mapper::BFSC,64,0x1f80,1,"BFSC",true}}){
   auto image=banked(m.count,4096);std::copy_n(m.tag,4,image.end()-8);check(c.load(image)&&c.mapper()==m.type,"large mapper tag");check(c.bank()==m.start,"large mapper startup");
   for(unsigned i=0;i<m.count;++i){check(c.read(m.hotspot+i)==0x10+i,"large mapper read hotspot returns selected bank");check(c.read(0x1200)==0x10+i,"large bank content");c.write(m.hotspot+(m.count-i-1),0);check(c.read(0x1200)==0x10+m.count-i-1,"large mapper write hotspot");}
   if(m.ram){c.write(0x1022,0xa5);c.read(m.hotspot+2);check(c.read(0x10a2)==0xa5,"SC RAM persists across banks");c.read(0x1022,0x5a);check(c.read(0x10a2)==0x5a,"SC open-bus write");}
   check(!c.load(std::vector<uint8_t>(4096),m.type),"reject invalid large mapper size");
 }
 for(unsigned banks:{32u,64u}){auto image=banked(banks,4096);image[400]=0xbd;image[401]=0;image[402]=8;check(c.load(image)&&c.mapper()==Cartridge::Mapper::SB,"SB detection");check(c.bank()==banks-1,"SB last start bank");for(unsigned a=0x800;a<0x1000;++a){c.observeRead(a);check(c.read(0x1200)==0x10+(a&(banks-1)),"SB mirrored read hotspot");c.observeWrite(a,0);check(c.bank()==(a&(banks-1)),"SB mirrored write hotspot");}}
 auto image=banked(16,4096);image[602]=0xad;image[603]=0x0d;image[604]=8;image[605]=0xad;image[606]=0x1d;image[607]=8;check(c.load(image)&&c.mapper()==Cartridge::Mapper::X07,"X07 detection");
 for(unsigned mirror=0;mirror<8;++mirror)for(unsigned bank=0;bank<16;++bank){unsigned a=0x80d+(mirror<<8)+(bank<<4);c.observeRead(a);check(c.read(0x1200)==0x10+bank,"X07 bank select mirror");c.observeWrite(a,0);check(c.bank()==bank,"X07 write selector");}
 c.observeRead(0x8ed);c.observeRead(0x40);check(c.bank()==15,"X07 special high bank");c.observeWrite(0x0,0);check(c.bank()==14,"X07 special low bank");c.observeRead(0x80);check(c.bank()==14,"X07 excluded pin");c.observeRead(0x82d);c.observeRead(0x40);check(c.bank()==2,"X07 normal bank unaffected");
 for(auto m:{Cartridge::Mapper::UA,Cartridge::Mapper::Mapper0840}){check(c.load(banked(2,4096),m),"mirrored board");for(unsigned a=0;a<0x1000;++a){unsigned old=c.bank();c.observeRead(a);unsigned expect=old;if(m==Cartridge::Mapper::UA){if((a&0x260)==0x220)expect=0;else if((a&0x260)==0x240)expect=1;}else if(a>=0x800)expect=(a>>6)&1;check(c.bank()==expect,"board mirrored read decode");c.observeWrite(a,0);check(c.bank()==expect,"board mirrored write decode");}}
 auto h=cipher2600_create();check(h!=nullptr,"C ABI handle");auto bf=banked(64,4096);check(cipher2600_load_rom(h,bf.data(),bf.size(),CIPHER2600_MAPPER_BFSC)==1,"additive BFSC C mapper ID");check(cipher2600_load_rom(h,bf.data(),bf.size(),31)==0,"invalid new mapper ID");cipher2600_destroy(h);
}
void other(){Cartridge c;for(auto m:{Cartridge::Mapper::F8,Cartridge::Mapper::F6,Cartridge::Mapper::F4,Cartridge::Mapper::EF,Cartridge::Mapper::F0}){unsigned n=m==Cartridge::Mapper::F8?2:m==Cartridge::Mapper::F6?4:m==Cartridge::Mapper::F4?8:16;check(c.load(banked(n,4096),m),"standard banked ROM");if(m==Cartridge::Mapper::F0){for(unsigned i=0;i<32;++i){c.read(0x1ff0);check(c.read(0x1200)==0x10+((i+1)&15),"F0 increment/wrap");}}else {unsigned base=m==Cartridge::Mapper::EF?0x1fe0:m==Cartridge::Mapper::F4?0x1ff4:0x1ffa-n;for(unsigned i=0;i<n;++i){c.read(base+i);check(c.read(0x1200)==0x10+i,"read bank select");c.write(base+(n-i-1),0);check(c.read(0x1200)==0x10+n-i-1,"write bank select");}}}
 auto r=banked(2,4096);check(c.load(r,Cartridge::Mapper::FE),"FE load");c.afterAccess(0x1fe,0);c.afterAccess(0x80,0xd0);check(c.read(0x1200)==0x11,"FE delayed D5 bank");c.afterAccess(0x1fe,0);c.afterAccess(0x80,0xf0);check(c.read(0x1200)==0x10,"FE delayed D5 bank back");
}
}
int main(){try{e7();startup();cvSmall();other();writePorts();expandedBoards();std::cout<<"PASS: "<<checks<<" cartridge assertions\n";return 0;}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<" checks: "<<e.what()<<'\n';return 1;}}
