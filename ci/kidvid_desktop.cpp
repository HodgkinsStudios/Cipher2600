#include "Cipher2600/KidVidDesktop.hpp"
#include <iostream>
#include <stdexcept>
using namespace cipher2600;
unsigned checks=0;
void check(bool b,const char* why){++checks;if(!b)throw std::runtime_error(why);}
int main(){try{
  Core core;core.initialize();
  const std::string text="C2600-KIDVID-EDGES 1\ntick_rate=1000000\nduration_ticks=500\ninitial_high=0\nedges:\n10\n20\n";
  const std::vector<uint8_t> trace(text.begin(),text.end());std::string error;
  check(desktop::mountEdgeCapture(core,trace,{},error),"desktop mount measured trace");
  check(core.riot().kidVid().mounted()&&!core.riot().kidVid().dataHigh(),"capture state");
  check(!desktop::mountEdgeCapture(core,{1,2},{},error)&&!error.empty(),"bad text rejected");
  check(!desktop::mountEdgeCapture(core,trace,{1,2},error)&&!error.empty(),"bad voice rejected");
  check(core.riot().kidVid().mounted()&&!core.riot().kidVid().dataHigh(),"failed replacement preserves old capture");
  // PCM16 mono, 2 samples, 31400 Hz, correctly sized RIFF.
  const std::vector<uint8_t> wav={'R','I','F','F',40,0,0,0,'W','A','V','E','f','m','t',' ',16,0,0,0,1,0,1,0,0xa8,0x7a,0,0,0x50,0xf5,0,0,2,0,16,0,'d','a','t','a',4,0,0,0,0xff,0x7f,0,0x80};
  check(desktop::mountEdgeCapture(core,trace,wav,error),"valid voice and edges");
  core.setKidVidPlayEnabled(false);check(!core.riot().kidVid().playEnabled(),"stop");
  core.rewindKidVidTape();check(!core.riot().kidVid().playEnabled(),"rewind preserves stop");
  core.setKidVidPlayEnabled(true);check(core.riot().kidVid().playEnabled(),"play");
  core.ejectKidVidTape();check(!core.riot().kidVid().mounted(),"eject");
  std::vector<int16_t> tv{32000,-32000,1000,2000};int16_t voice[]={32000,-32000,2000};
  desktop::mixVoice(tv,voice,3);check(tv==std::vector<int16_t>({32767,-32768,2000,2000}),"saturating mix and short voice");
  const auto prior=tv;desktop::mixVoice(tv,nullptr,0);check(tv==prior,"unmounted TV audio unchanged");
  desktop::mixVoice(tv,voice,0);check(tv==prior,"empty voice unchanged");
  std::vector<int16_t> shortTV{0};desktop::mixVoice(shortTV,voice,3);check(shortTV[0]==16000&&shortTV.size()==1,"extra voice bounded to TV step");
  // CPU-driven RIOT motor plus real emulated frame/audio pipeline. Use only
  // synthetic capture data and a synthetic test cartridge; no game scripts.
  std::vector<uint8_t> rom(4096,0xea);
  const uint8_t program[]={0x78,0xd8,0xa2,0xff,0x9a,0xa9,0x01,0x8d,0x81,0x02,0x8d,0x80,0x02,0xa9,0x02,0x85,0x00,0x85,0x02,0x85,0x02,0x85,0x02,0xa9,0x00,0x85,0x00,0xa2,0xff,0x85,0x02,0xca,0xd0,0xfb,0x4c,0x0d,0xf0};
  std::copy(std::begin(program),std::end(program),rom.begin());
  rom[0xffc]=0;rom[0xffd]=0xf0;
  check(core.loadRom(rom),"synthetic CPU cartridge");
  const std::string longer="C2600-KIDVID-EDGES 1\ntick_rate=1000000\nduration_ticks=1000000\ninitial_high=1\nedges:\n100\n20000\n90000\n";
  auto capture=std::vector<uint8_t>(longer.begin(),longer.end());
  auto speech=wav; speech.resize(44+62800);
  const auto put32=[&](size_t offset,uint32_t value){for(unsigned j=0;j<4;++j)speech[offset+j]=static_cast<uint8_t>(value>>(8*j));};
  put32(4,static_cast<uint32_t>(speech.size()-8));put32(40,62800);
  for(size_t j=44;j<speech.size();j+=2){speech[j]=0xd2;speech[j+1]=4;}
  check(desktop::mountEdgeCapture(core,capture,speech,error),"long capture mounted through desktop helper");
  std::array<int16_t,CIPHER2600_MAX_AUDIO_PENDING> pcm{};
  for(unsigned frame=0;frame<6;++frame){
      if(frame==2)core.setKidVidPlayEnabled(false);
      if(frame==4)core.setKidVidPlayEnabled(true);
      const auto before=core.riot().kidVid().position();
      check(core.stepFrame()>0&&!core.cpu().jammed(),"synthetic frame advances");
      check(core.riot().kidVidMotor(),"CPU still requests motor");
      auto television=core.tiaAudio();const auto count=core.readKidVidAudio(pcm.data(),pcm.size());
      check(!television.empty()&&count>0,"both PCM streams present");
      check(television.size()+1>=count&&count+1>=television.size(),"step clock counts differ by at most one");
      const auto unchanged=television;
      desktop::mixVoice(television,pcm.data(),count);
      if(frame==2||frame==3){
          check(core.riot().kidVid().position()==before,"physical stop holds tape");
          check(television==unchanged,"stopped voice leaves TV PCM untouched");
      }else{
          check(core.riot().kidVid().position()>before,"playing advances tape");
          check(television!=unchanged,"voice reaches mixed PCM");
      }
  }
  std::cout<<"PASS: "<<checks<<" Kid Vid desktop mount/mix assertions\n";return 0;
 }catch(const std::exception&e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
