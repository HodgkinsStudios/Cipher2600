#include "Cipher2600/Hardware.hpp"
#include "Cipher2600/detail/PcmWave.hpp"
#include "KidVidCaptureFiles.hpp"
#include <array>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace cipher2600;
namespace {
using Bytes=std::vector<uint8_t>;
unsigned checks=0;
void check(bool v,const char* m){++checks;if(!v)throw std::runtime_error(m);}
void w16(Bytes& b,unsigned v){b.push_back(uint8_t(v));b.push_back(uint8_t(v>>8));}
void w32(Bytes& b,uint32_t v){w16(b,v);w16(b,v>>16);}
void tag(Bytes& b,const char* s){b.insert(b.end(),s,s+4);}
void set32(Bytes& b,size_t p,uint32_t n){for(unsigned i=0;i<4;++i)b[p+i]=uint8_t(n>>(8*i));}
constexpr std::array<int16_t,6> data{0,-8192,-256,8192,256,-8192};
constexpr std::array<int16_t,6> voice{-32768,-4096,6144,-8192,10240,32767};
Bytes make(unsigned bits,unsigned channels,bool extended,bool swapped=false,bool dataFirst=false){
 Bytes b;tag(b,"RIFF");w32(b,0);tag(b,"WAVE");
 auto format=[&](){tag(b,"fmt ");w32(b,extended?40:16);w16(b,extended?0xfffe:1);w16(b,channels);w32(b,1000);w32(b,1000*channels*bits/8);w16(b,channels*bits/8);w16(b,bits);
  if(extended){w16(b,22);w16(b,bits==32?24:bits);w32(b,channels==2?3:4);w32(b,1);w16(b,0);w16(b,0x10);b.insert(b.end(),{0x80,0,0,0xaa,0,0x38,0x9b,0x71});}
 };
 auto samples=[&](){tag(b,"data");w32(b,6*channels*bits/8);
  auto add=[&](int16_t value){if(bits==8){b.push_back(uint8_t((int(value)+32768)/256));return;}uint32_t v=uint32_t(uint16_t(value))<<(bits-16);for(unsigned i=0;i<bits/8;++i)b.push_back(uint8_t(v>>(8*i)));};
  for(size_t i=0;i<data.size();++i){if(channels==1)add(voice[i]);else {add(swapped?voice[i]:data[i]);add(swapped?data[i]:voice[i]);}}
 };
 if(dataFirst){samples();format();}else{format();samples();}
 set32(b,4,uint32_t(b.size()-8));return b;
}
int16_t quantize(int16_t v,unsigned bits){return bits==8?int16_t((int(v)+32768)/256*256-32768):v;}
}
int main(){try{
 for(unsigned bits:{8u,16u,24u,32u})for(bool extended:{false,true})for(bool swapped:{false,true})for(bool dataFirst:{false,true}){
  auto wav=make(bits,2,extended,swapped,dataFirst);detail::PcmWave parsed;
  check(detail::parsePcmWave(wav.data(),wav.size(),2,100,parsed),"all integer PCM layouts accepted");
  check(parsed.frames==6&&parsed.rate==1000&&parsed.bits==bits&&parsed.channels==2,"layout fields");
  for(size_t i=0;i<6;++i){check(parsed.sample(i,swapped)==quantize(data[i],bits),"data channel signed sample");check(parsed.sample(i,!swapped)==quantize(voice[i],bits),"voice channel signed sample");}
  Riot6532 riot;riot.reset();auto& tape=riot.kidVid();check(tape.mountWav(wav.data(),wav.size(),swapped,-1024,1024,false),"mount accepted");
  riot.writeIo(0x281,1);riot.writeIo(0x280,1);
  constexpr std::array<bool,6> levels{true,false,false,true,true,false};
  for(size_t i=0;i<6;++i){if(i)riot.tick(1194);check(tape.position()==i,"position");check(bool(riot.readIo(0x280)&8)==levels[i],"RIOT data threshold");}
  std::array<int16_t,256> a{};const auto n=tape.readAudio(a.data(),a.size());bool neg=false,pos=false;for(size_t i=0;i<n;++i){neg|=a[i]==quantize(-32768,bits);pos|=a[i]==quantize(6144,bits);}check(neg&&pos,"voice preserved");
  // Rejected replacement leaves current tape position/level intact.
  wav.pop_back();check(!tape.mountWav(wav.data(),wav.size(),swapped,-1024,1024,false),"truncated recording");check(tape.position()==5&&!tape.dataHigh(),"transactional failure");
  capture::Voice mono;std::string err;auto mw=make(bits,1,extended,false,dataFirst);check(capture::readMonoPcm(mw,mono,err)&&mono.rate==1000&&mono.samples.size()==6,"separate mono PCM");
  for(size_t i=0;i<6;++i)check(mono.samples[i]==quantize(voice[i],bits),"mono normalized sample");
 }
 auto valid=make(24,2,true);detail::PcmWave p;check(detail::parsePcmWave(valid.data(),valid.size(),2,6,p),"valid extensible");
 for(auto mutate:{0,1,2,3,4,5,6}){
  auto b=valid;switch(mutate){
   case 0:b[44]=3;break; // IEEE float subtype GUID
   case 1:b[38]=25;break; // valid bits exceed container
   case 2:b[36]=21;break; // short extension
   case 3:b[36]=23;break; // extension longer than fmt
   case 4:b[40]=1;break; // stereo mask lists only one channel
   case 5:b[32]=5;break; // incorrect block alignment
   case 6:b[28]=0;break; // incorrect byte rate
  }
  check(!detail::parsePcmWave(b.data(),b.size(),2,6,p),"invalid format rejected");check(p.data==valid.data()+68&&p.frames==6,"parser transactional");
 }
 check(!detail::parsePcmWave(valid.data(),valid.size(),1,6,p),"stereo rejected in mono mode");check(!detail::parsePcmWave(valid.data(),valid.size(),2,5,p),"frame cap");
 auto dup=valid;dup.insert(dup.end(),valid.begin()+12,valid.begin()+60);set32(dup,4,dup.size()-8);check(!detail::parsePcmWave(dup.data(),dup.size(),2,6,p),"duplicate fmt");
 auto* h=cipher2600_create();check(h&&cipher2600_kidvid_mount_wav(h,valid.data(),valid.size(),0,-1024,1024,0),"existing C ABI mounts extended PCM");cipher2600_destroy(h);
 std::cout<<"PASS "<<checks<<" integer PCM capture assertions\n";return 0;
}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
