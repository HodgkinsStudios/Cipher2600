#include "Cipher2600/Hardware.hpp"
#include "Cipher2600/CAPI.h"
#include <iostream>
#include <stdexcept>
#include <vector>
#include <array>
#include <algorithm>
using namespace cipher2600;
namespace {
unsigned checks=0;
void check(bool ok,const char* msg){++checks;if(!ok)throw std::runtime_error(msg);}
uint8_t expected(unsigned fn,uint8_t v,bool mask){
 if(fn==1)return v;
 if(!mask)return 0;
 if(fn==2)return v;
 if(fn==7)return 255;
 unsigned out=0;
 for(unsigned src=0;src<8;++src){unsigned dest=fn==3?(src+4)%8:fn==4?7-src:fn==5?(src+7)%8:(src+1)%8;out|=((v>>src)&1)<<dest;}
 return out;
}
void dpc(){Cartridge c;std::vector<uint8_t> rom(10240,0xea);
 for(unsigned n=0;n<2048;++n)rom[8192+2047-n]=uint8_t(n);
 check(c.load(rom,Cartridge::Mapper::DPC),"DPC load");
 for(unsigned i=0;i<8;++i)for(unsigned v=0;v<256;++v)for(unsigned fn=1;fn<8;++fn)for(unsigned mask=0;mask<2;++mask){
   c.write(0x1040+i,uint8_t(v+(mask?0:1)));c.write(0x1048+i,uint8_t(v-(mask?1:0)));
   c.write(0x1058+i,3);c.write(0x1050+i,v);
   check(c.read(0x1000+8*fn+i)==expected(fn,uint8_t(v),mask),"all DPC data transformations and flags");
   check(c.read(0x1008+i)==uint8_t(v-1),"all DPC data reads decrement exactly once");
 }
 c.write(0x1058,3);c.write(0x1050,0x21);c.read(0x1000);check(c.read(0x1008)==0x21,"special RNG read not fetcher clock");
 check(c.read(0x1050,0x44)==0x44&&c.read(0x1008)==0x44,"read from address-selected write port");
 c.write(0x1008,0);check(c.read(0x1008)==0x42,"write to address-selected read port");
 c.write(0x1044,128);c.write(0x1054,0);c.write(0x105c,0x10);c.write(0x1067,0xa7);
 for(unsigned i=0;i<256;++i){unsigned expect=i&1?0xa0:0;check(c.read(0x1004+(i&1))==expect,"draw line carry with add");check(c.read(0x1006)==expect&&c.read(0x1007)==expect,"draw line without add");}
 c.write(0x105c,0);check(c.read(0x1004)==0,"draw line disabled");
}
std::vector<uint8_t> image(unsigned n,unsigned prefix=0,unsigned extra=0){std::vector<uint8_t> v(prefix+4096*n+extra,0xee);for(unsigned b=0;b<n;++b)std::fill_n(v.begin()+prefix+b*4096,4096,0x10+b);return v;}
void flash(){Cartridge c;std::array<uint8_t,256> flash{},saved{},pattern{};
 for(unsigned i=0;i<256;++i)pattern[i]=uint8_t(i*17+3);
 for(unsigned size:{24576u,28672u,29696u,32768u}){
   unsigned n=size==24576?6:7,pre=size>=29696?1024:0;
   auto rom=image(n,pre,size-pre-4096*n);
   check(c.load(rom,Cartridge::Mapper::FA2),"FA2 container length");check(c.size()==n*4096,"FA2 normalized data");
   for(unsigned b=0;b<n;++b){check(c.read(0x1ff5+b)==0x10+b,"FA2 hotspot bank");check(c.read(0x1200)==0x10+b,"FA2 mapped content");}
   if(n==6){check(!c.exportFA2Flash(flash.data(),256)&&c.read(0x1ff4)==0x15,"six bank version has no flash port");continue;}
   check(c.exportFA2Flash(flash.data(),256)&&std::all_of(flash.begin(),flash.end(),[](auto v){return v==255;}),"flash starts erased");
   check(!c.importFA2Flash(pattern.data(),255)&&!c.exportFA2Flash(nullptr,256),"invalid buffers");
   check(c.importFA2Flash(pattern.data(),256),"host import");
   for(bool pal:{false,true}){
      c.setPal(pal);uint64_t hz=pal?3546895ull:3579545ull;unsigned rd=(hz*500+2999999)/3000000,wr=(hz*101000+2999999)/3000000;
      c.write(0x10ff,1);check(c.read(0x1ff4)==0x56,"busy read preserves ROM other bits");check(!c.importFA2Flash(pattern.data(),256),"cannot import during operation");
      c.tickCpu(rd-1);check(c.read(0x1ff4)==0x56,"read busy until exact emulated cycle");c.tickCpu(1);check(c.read(0x1ff4)==0x16,"read completion");
      for(unsigned i=0;i<255;++i)check(c.read(0x1100+i)==pattern[i],"flash to volatile RAM");check(c.read(0x11ff)==0,"command acknowledged");
      for(unsigned i=0;i<255;++i)c.write(0x1000+i,uint8_t(i*3+7));c.write(0x10ff,2);c.write(0x1ff4,0);
      c.write(0x1000,0xf0);c.tickCpu(wr-1);check(c.read(0x1ff4)==0x56,"write busy until exact emulated cycle");check(c.exportFA2Flash(saved.data(),256)&&saved==pattern,"pending write has not committed");
      c.tickCpu(1);check(c.read(0x1ff4)==0x16&&c.read(0x11ff)==0,"write complete");check(c.exportFA2Flash(saved.data(),256),"host export");
      for(unsigned i=0;i<255;++i)check(saved[i]==uint8_t(i*3+7),"snapshot captured on command");check(saved[255]==2,"stored command byte");
      c.reset();check(c.exportFA2Flash(flash.data(),256)&&flash==saved,"reset preserves nonvolatile data");
      check(c.importFA2Flash(pattern.data(),256),"restore pattern for next standard");
   }
   c.write(0x10ff,2);c.read(0x1ff4);c.tickCpu(1);c.reset();check(c.exportFA2Flash(flash.data(),256)&&flash==pattern,"reset cancels incomplete write");
 }
 check(c.load(image(7,1024)),"unique padded FA2 size autodetect");check(c.mapper()==Cartridge::Mapper::FA2,"29 KiB mapper");
 auto rom=image(7);auto* h=cipher2600_create();check(h&&cipher2600_load_rom(h,rom.data(),rom.size(),CIPHER2600_MAPPER_FA2),"C API FA2 load");
 check(cipher2600_fa2_import_flash(h,pattern.data(),256)&&cipher2600_fa2_export_flash(h,flash.data(),256)&&flash==pattern,"C API flash round trip");
 cipher2600_reset(h);check(cipher2600_fa2_export_flash(h,flash.data(),256)&&flash==pattern,"C API reset preservation");
 check(cipher2600_load_rom(h,rom.data(),rom.size(),CIPHER2600_MAPPER_FA2)&&cipher2600_fa2_export_flash(h,flash.data(),256)&&flash!=pattern,"new ROM clears flash");cipher2600_destroy(h);
}
}
int main(){try{dpc();flash();std::cout<<"PASS: "<<checks<<" DPC/FA2 assertions\n";}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
