#include "Cipher2600/Hardware.hpp"
#include <array>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace cipher2600;
namespace {
unsigned checks=0;
void check(bool b,const char* msg){++checks;if(!b)throw std::runtime_error(msg);}
using Bytes=std::vector<uint8_t>;
void le16(Bytes& b,unsigned v){b.push_back(uint8_t(v));b.push_back(uint8_t(v>>8));}
void le32(Bytes& b,unsigned v){le16(b,v);le16(b,v>>16);}
void four(Bytes& b,const char* s){b.insert(b.end(),s,s+4);}
void set32(Bytes& b,size_t p,unsigned v){for(unsigned i=0;i<4;++i)b[p+i]=uint8_t(v>>(8*i));}
Bytes capture(unsigned bits=16,unsigned channels=2,bool dataFirst=true){
    Bytes b;four(b,"RIFF");le32(b,0);four(b,"WAVE");
    // Odd-size unknown chunk, with mandatory pad, must be skipped.
    four(b,"JUNK");le32(b,1);b.push_back(0xaa);b.push_back(0);
    four(b,"fmt ");le32(b,16);le16(b,1);le16(b,channels);le32(b,1000);
    le32(b,1000*channels*bits/8);le16(b,channels*bits/8);le16(b,bits);
    four(b,"data");le32(b,6*channels*bits/8);
    const std::array<int,6> data{0,-8192,-256,8192,256,-8192};
    const std::array<int,6> voice{2048,-4096,6144,-8192,10240,-12288};
    for(size_t i=0;i<data.size();++i){
        auto add=[&](int v){if(bits==8)b.push_back(uint8_t(v/256+128));else le16(b,unsigned(v));};
        add(dataFirst?data[i]:voice[i]);if(channels==2)add(dataFirst?voice[i]:data[i]);
    }
    set32(b,4,unsigned(b.size()-8));return b;
}
}
int main(){try{
    Riot6532 r;r.reset();auto& t=r.kidVid();auto wav=capture();
    check(t.mountWav(wav.data(),wav.size(),0,-1024,1024,false),"stereo PCM16 import");
    check(t.dataHigh()&&t.position()==0,"released initial level inside hysteresis band");
    r.writeIo(0x281,1);r.writeIo(0x280,1);
    const std::array<bool,6> expected{true,false,false,true,true,false};
    for(size_t i=1;i<expected.size();++i){
        r.tick(1194);check(t.position()==i,"capture timeline");
        check(bool(r.readIo(0x280)&8)==expected[i],"hysteresis through actual RIOT pin");
    }
    std::array<int16_t,1024> out{};const auto n=t.readAudio(out.data(),out.size());
    bool positive=false,negative=false;for(size_t i=0;i<n;++i){positive|=out[i]==2048;negative|=out[i]==-4096;}
    check(positive&&negative,"voice track kept separate");
    auto mono=capture(8,1);check(!t.mountWav(mono.data(),mono.size(),0,-1024,1024,false),"mono rejected");
    auto truncated=wav;truncated.pop_back();check(!t.mountWav(truncated.data(),truncated.size(),0,-1024,1024,false),"truncated RIFF rejected");
    auto broken=wav;set32(broken,50,0xffffffffu);check(!t.mountWav(broken.data(),broken.size(),0,-1024,1024,false),"oversized data chunk rejected");
    check(!t.mountWav(wav.data(),wav.size(),2,-1024,1024,false),"invalid channel rejected");
    check(!t.mountWav(wav.data(),wav.size(),0,1024,1024,false),"invalid hysteresis rejected");
    check(t.position()==5&&!t.dataHigh(),"failed import preserves transport and pin");
    auto reverse=capture(8,2,false);check(t.mountWav(reverse.data(),reverse.size(),1,-1024,1024,true),"PCM8 swapped channel and inverted polarity");
    check(t.dataHigh(),"initial released pin under inversion");r.tick(1194);check(t.dataHigh(),"negative becomes high");r.tick(2388);check(!t.dataHigh(),"positive becomes low");
    auto* h=cipher2600_create();check(h!=nullptr,"C ABI handle");
    check(cipher2600_kidvid_mount_wav(h,wav.data(),wav.size(),0,-1024,1024,0)==1,"C ABI mount WAV");
    check(cipher2600_kidvid_mount_wav(h,wav.data(),wav.size(),0,-1024,1024,2)==0,"C ABI polarity validation");
    cipher2600_kidvid_eject(h);cipher2600_destroy(h);
    std::cout<<"PASS: "<<checks<<" stereo capture assertions\n";return 0;
}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
