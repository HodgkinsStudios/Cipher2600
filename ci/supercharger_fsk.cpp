#include "Cipher2600/Hardware.hpp"
#include "Cipher2600/CAPI.h"
#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <vector>
using namespace cipher2600;
namespace { unsigned checks=0,failures=0;
void check(bool b,int line){++checks;if(!b){++failures;if(failures<12)std::cerr<<"FAIL line "<<line<<'\n';}}
#define CHECK(b) check((b),__LINE__)
std::vector<uint8_t> fixture(){
 std::vector<uint8_t> image(2*8448);
 for(unsigned l=0;l<2;++l){size_t base=l*8448; auto* h=image.data()+base+8192;h[0]=0x34;h[1]=0xf2;h[2]=0x0a;h[3]=3;h[5]=0;h[6]=37;h[7]=1;
 for(unsigned p=0;p<h[3];++p){h[16+p]=uint8_t(2+4*p);unsigned sum=h[16+p];for(unsigned i=0;i<256;++i){auto v=uint8_t((i*31+p*17+l*93)^0x5a);image[base+p*256+i]=v;sum+=v;}h[64+p]=uint8_t(0x55-sum);}
 unsigned sum=0;for(unsigned i=0;i<8;++i)sum+=h[i];h[4]=uint8_t(0x55-sum);
 }return image;
}
// Decode waveform from transitions, not the encoder's bit-writing loop.
std::vector<unsigned> periods(const std::vector<int16_t>& pcm){
 std::vector<unsigned> result;size_t i=0;while(i<pcm.size()&&pcm[i]==0)++i;CHECK(i==88200);while(i<pcm.size()){
  size_t a=i;while(i<pcm.size()&&pcm[i]>0)++i;size_t b=i;while(i<pcm.size()&&pcm[i]<0)++i;
  if(b==a||i==b){CHECK(false);break;}
  CHECK(b-a==i-b);result.push_back(unsigned(i-a));
 }return result;
}
std::array<uint8_t,2048> firmware(){std::array<uint8_t,2048> f;f.fill(0xea);
 // Original synthetic program: count falling edges of the tape comparator
 // on RIOT RAM $80. No cassette payload is injected into RAM by the host.
 constexpr uint8_t code[]={0xa9,0,0x85,0x80,0xad,0xf9,0xff,0x29,1,0xf0,0xf9,0xad,0xf9,0xff,0x29,1,0xd0,0xf9,0xe6,0x80,0x4c,4,0xf8};
 std::copy(std::begin(code),std::end(code),f.begin());f[2044]=0;f[2045]=0xf8;return f;}
}
int main(){
 auto image=fixture();Cartridge c;CHECK(c.load(image,Cartridge::Mapper::Supercharger));
 std::vector<int16_t> pcm;CHECK(!c.prepareSuperchargerTape(0));
 for(unsigned l=0;l<2;++l){CHECK(c.encodeSuperchargerTape(l,pcm));auto p=periods(pcm);CHECK(p.size()==90+2451+(8+3*258)*8+250);
 for(unsigned i=0;i<90;++i)CHECK(p[i]==102);
 size_t k=90;for(unsigned i=0;i<2450;++i)CHECK(p[k++]==(i%2?30:42));CHECK(p[k++]==30);
 std::vector<uint8_t> decoded;while(k+250<p.size()){uint8_t v=0;for(unsigned j=0;j<8;++j){unsigned n=p[k++];CHECK(n==42||n==30);v=uint8_t((v<<1)|(n==42));}decoded.push_back(v);}
 const auto* h=image.data()+l*8448+8192;CHECK(decoded.size()==8+3*258);
 for(unsigned j=0;j<8;++j)CHECK(decoded[j]==h[j]);
 for(unsigned page=0;page<3;++page){size_t o=8+page*258;CHECK(decoded[o]==h[16+page]);CHECK(decoded[o+1]==h[64+page]);unsigned sum=decoded[o]+decoded[o+1];for(unsigned j=0;j<256;++j){auto v=decoded[o+2+j];CHECK(v==image[l*8448+page*256+j]);sum+=v;}CHECK((sum&255)==0x55);}
 for(unsigned i=0;i<250;++i)CHECK(p[k++]==(i%2?30:42));
 }
 size_t before=pcm.size();CHECK(!c.encodeSuperchargerTape(2,pcm));CHECK(pcm.size()==before);
 auto corrupt=image;corrupt[0]^=1;CHECK(c.load(corrupt,Cartridge::Mapper::Supercharger));CHECK(!c.encodeSuperchargerTape(0,pcm));CHECK(c.encodeSuperchargerTape(1,pcm));
 // Verify actual 6507 execution using a synthetic firmware and the comparator.
 Core core;core.initialize();CHECK(core.loadRom(image,Cartridge::Mapper::Supercharger));CHECK(core.cpu().programCounter()==0xf234);auto f=firmware();CHECK(core.setSuperchargerFirmware(f.data(),f.size()));CHECK(core.cpu().programCounter()==0xf800);CHECK(core.bus().read(0xf080)==0);CHECK(core.bus().read(0xfff9)==1);
 CHECK(core.prepareSuperchargerTape(0));CHECK(!core.prepareSuperchargerTape(2));
 CHECK(!core.selectSuperchargerLoad(0));CHECK(core.cpu().programCounter()==0xf800);
 for(unsigned i=0;i<600000;++i)core.stepInstruction();CHECK(!core.cpu().jammed());CHECK(core.riot().readRam(0x80)!=0);
 const auto pc=core.cpu().programCounter();const auto count=core.riot().readRam(0x80);CHECK(core.prepareSuperchargerTape(1));CHECK(core.cpu().programCounter()==pc);CHECK(core.riot().readRam(0x80)==count);
 core.clearSuperchargerFirmware();CHECK(!core.cartridge().superchargerFirmwareInstalled());CHECK(core.cpu().programCounter()==0xf234);CHECK(core.bus().read(0xf080)==image[0x80]);CHECK(!core.prepareSuperchargerTape(0));
 std::cout<<checks<<" FSK/firmware assertions, "<<failures<<" failures\n";return failures?1:0;
}
