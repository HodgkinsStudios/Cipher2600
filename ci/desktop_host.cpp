#include "HostFeatures.hpp"
#include <cassert>
#include <iostream>
#undef NDEBUG
// Use explicit checks, active in release builds.
#define CHECK(x) do{if(!(x)){std::cerr<<__LINE__<<": "<<#x<<'\n';return 1;}}while(0)
using namespace c2600ui;
int main(){
    Bytes rom(4096,0xea);const uint8_t code[]={0x78,0xd8,0xa2,0xff,0x9a,0xa9,8,0x85,0x19,0xad,0x80,0x02,0x85,9,0xa9,2,0x85,0,0x85,2,0x85,2,0x85,2,0xa9,0,0x85,0,0xa2,0xff,0x85,2,0xca,0xd0,0xfb,0x4c,9,0xf0};std::copy(std::begin(code),std::end(code),rom.begin());for(size_t i=4090;i<4096;i+=2){rom[i]=0;rom[i+1]=0xf0;}
    Journal j;CHECK(std::all_of(j.flash.begin(),j.flash.end(),[](auto v){return v==255;}));j.romCrc=checksum(rom);j.romSize=rom.size();
    std::string error;auto c=startCore(rom,j,error);CHECK(c);History hist;hist.push(*c,0);
    for(int i=0;i<32;++i){InputState v;v.ports[0].right=i%2;v.console.color=i%3;v.paddles[3]={true,uint8_t(i),true};v.driving[0]={false,uint8_t(i%16),false};v.keypads[1]={false,uint16_t(1u<<(i%12))};v.boosters[1]={true,true,false};v.lightGuns[1]={false,159,311,true};auto b=pack(v);InputState unpacked;CHECK(unpack(b,unpacked));CHECK(pack(unpacked)==b);j.frames.push_back(b);c->setInput(v);CHECK(c->stepFrame());c->tiaAudio();hist.push(*c,j.frames.size());}
    Journal k;auto encoded=encode(j);CHECK(decode(encoded,k));CHECK(encode(k)==encoded);auto bad=encoded;bad.back()^=1;CHECK(!decode(bad,k));bad.pop_back();CHECK(!decode(bad,k));auto wrong=rom;wrong[1]^=1;CHECK(!startCore(wrong,j,error));
    auto restored=startCore(rom,k,error);CHECK(restored&&replay(*restored,k,0,k.frames.size()));CHECK(restored->cpu().executedCycles()==c->cpu().executedCycles());CHECK(restored->tia().extendedFramebuffer()==c->tia().extendedFramebuffer());
    auto branch=hist.rewind(j,21);auto oracle=startCore(rom,j,error);CHECK(branch&&oracle&&replay(*oracle,j,0,21));CHECK(branch->cpu().executedCycles()==oracle->cpu().executedCycles());CHECK(branch->tia().extendedFramebuffer()==oracle->tia().extendedFramebuffer());
    auto copy=std::make_unique<Core>(*c);const auto before=c->riot().readRam(0x80);CHECK(copy->writeRiotRam(0x80,uint8_t(before^255)));CHECK(!copy->writeRiotRam(0x7f,0));CHECK(c->riot().readRam(0x80)==before);CHECK(copy->riot().readRam(0x80)==uint8_t(before^255));
    CHECK(copy->stepFrame()&&c->stepFrame());CHECK(copy->tiaAudio()==c->tiaAudio());copy->setAudioMask(0);CHECK(copy->stepFrame()&&c->stepFrame());auto muted=copy->tiaAudio(),normal=c->tiaAudio();CHECK(!muted.empty()&&muted.size()==normal.size());CHECK(std::all_of(muted.begin(),muted.end(),[](auto x){return x==0;}));CHECK(std::any_of(normal.begin(),normal.end(),[](auto x){return x!=0;}));
    uint8_t a,v;CHECK(parseCheat("80:FF",a,v)&&a==128&&v==255);CHECK(!parseCheat("7F:FF",a,v));CHECK(!parseCheat("80:ZZ",a,v));
    std::cout<<"PASS: state format, deterministic replay, copy independence, rewind, RAM-only cheats, audio mask and erased FA2 defaults\n";
}
