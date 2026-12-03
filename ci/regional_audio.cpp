#include "Cipher2600/Hardware.hpp"
#include "Cipher2600/CAPI.h"
#include "Cipher2600/FramePacer.hpp"
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <chrono>
#include <set>
using namespace cipher2600;
namespace {
unsigned checks=0;
void check(bool b,const char* m){++checks;if(!b)throw std::runtime_error(m);}
void regions(){
 Tia t;t.setTelevision(Tia::Television::SECAM);
 const uint32_t colors[8]={0xff000000,0xff0000ff,0xffff0000,0xffff00ff,0xff00ff00,0xff00ffff,0xffffff00,0xffffffff};
 for(unsigned hue=0;hue<16;++hue)for(unsigned l=0;l<8;++l){t.reset();t.writeRegister(9,(hue<<4)|(l<<1)|1);t.clock(40*228+69);check(t.framebuffer()[0]==colors[l],"SECAM luminance decode");}
 for(auto tv:{Tia::Television::NTSC,Tia::Television::PAL,Tia::Television::SECAM}){
  t.setTelevision(tv);t.reset();bool pal=tv!=Tia::Television::NTSC;
  check(t.linesPerFrame()==(pal?312:262),"nominal lines");
  unsigned hz=pal?3546895:3579545; t.clock(hz/10);check(t.pendingAudio().size()==uint64_t(hz/10)*31400/hz,"regional PCM timing");
 }
 auto h=cipher2600_create();check(h!=nullptr,"C API create");check(cipher2600_set_television(h,2)==1,"C API SECAM");check(cipher2600_set_television(h,3)==0,"C API rejects invalid standard");cipher2600_destroy(h);
}
void colorDecoding(){
 Tia t;
 for(auto tv:{Tia::Television::NTSC,Tia::Television::PAL}){
  t.setTelevision(tv);std::array<uint32_t,128> colors{};
  for(unsigned hue=0;hue<16;++hue)for(unsigned lum=0;lum<8;++lum){
   t.reset();const unsigned code=(hue<<4)|(lum<<1);t.writeRegister(9,code);t.clock(40*228+69);auto even=t.framebuffer()[0];
   t.writeRegister(9,code|1);t.clock(1);check(even==t.framebuffer()[1],"color bit zero ignored");colors[hue*8+lum]=even;
  }
  std::set<uint32_t> unique(colors.begin(),colors.end());
  check(unique.size()==(tv==Tia::Television::PAL?104u:128u),"distinct regional color codes");
  check(colors[0]==0xff000000u,"black reference level");
  for(unsigned lum=0;lum<8;++lum){auto gray=colors[lum];check(((gray>>16)&255)==((gray>>8)&255)&&((gray>>8)&255)==(gray&255),"achromatic hue zero");if(lum)check(gray>colors[lum-1],"monotonic luminance");if(tv==Tia::Television::PAL)for(auto hue:{1u,14u,15u})check(colors[hue*8+lum]==gray,"PAL grayscale alias");}
  auto red=[](uint32_t c){return (c>>16)&255;};auto green=[](uint32_t c){return (c>>8)&255;};auto blue=[](uint32_t c){return c&255;};
  if(tv==Tia::Television::PAL){auto c=colors[5*8+2];check(green(c)>red(c)&&green(c)>blue(c),"PAL hue five is green");c=colors[13*8+2];check(blue(c)>green(c)&&blue(c)>red(c),"PAL hue D is blue");c=colors[6*8+2];check(red(c)>green(c)&&red(c)>blue(c),"PAL hue six is red");}
  else {auto c=colors[8*8];check(blue(c)>100&&blue(c)>red(c)&&blue(c)>green(c),"NTSC dark blue retains chroma");}
 }
}
void videoCapture(){
 Tia t;t.setTelevision(Tia::Television::PAL);t.reset();
 check(t.videoHeight()==228,"initial PAL presentation height");
 t.writeRegister(0x01,2);t.writeRegister(0,2);t.clock(3*228);t.writeRegister(0,0);
 t.clock(37*228);t.writeRegister(9,0x4e);t.writeRegister(1,0);t.clock(240*228);
 t.writeRegister(1,2);t.clock(20*228);t.writeRegister(0,2);t.clock(3*228);t.writeRegister(0,0);
 check(t.videoHeight()==240,"software-selected 240-line PAL frame");
 const auto color=t.extendedFramebuffer()[0];check(color!=0xff000000u,"completed frame color");
 check(t.extendedFramebuffer()[239*kVideoWidth+159]==color,"PAL last row retained");
 check(t.framebuffer().size()==160*192&&t.framebuffer().back()==color,"legacy crop intact");
 t.clock(37*228);t.writeRegister(9,0x8e);t.writeRegister(1,0);t.clock(200*228);
 check(t.videoHeight()==240&&t.extendedFramebuffer()[0]==color,"completed frame stable during next render");
 t.writeRegister(0,2);t.clock(3*228);t.writeRegister(0,0);
 check(t.videoHeight()==200&&t.extendedFramebuffer()[0]!=color,"next software height published");
 t.clock(500*228);t.writeRegister(0,2);t.writeRegister(0,0);
 check(t.videoHeight()<=kMaxVideoHeight,"runaway frame bounded");
 auto h=cipher2600_create();check(h!=nullptr,"C API frame handle");
 check(cipher2600_framebuffer(h)!=nullptr&&cipher2600_framebuffer_extended(h)!=nullptr,"C API both frame buffers");
 check(cipher2600_video_height(h)==192&&cipher2600_completed_frames(h)==0,"C API initial frame state");
 check(cipher2600_video_height(nullptr)==0&&cipher2600_completed_frames(nullptr)==0&&cipher2600_framebuffer_extended(nullptr)==nullptr,"C API null handle");
 cipher2600_destroy(h);
}
void dpc(){
 Cartridge c;std::vector<uint8_t> rom(10240,0);rom[10239]=0xa5;rom[10238]=0x5a;
 check(c.load(rom,Cartridge::Mapper::DPC),"DPC image");
 c.write(0x1070,0);check(c.read(0x1000)==3,"DPC RNG reset seed");c.read(0x1100);c.write(0x1100,0);check(c.read(0x1000)==30,"DPC RNG advances on ROM read/write");
 c.write(0x1050,0);c.write(0x1058,0);check(c.read(0x1008)==0xa5,"DPC fetch counter zero");c.write(0x1050,1);c.write(0x1058,0);check(c.read(0x1008)==0x5a&&c.read(0x1008)==0xa5,"DPC decrement");
 c.write(0x1045,6);c.write(0x104d,2);c.write(0x105d,0x10);c.write(0x1055,0);
 c.tickCpu(65);check(c.dpcMusicAmplitude()==4,"DPC music counter above bottom");c.tickCpu(260);check(c.dpcMusicAmplitude()==0,"DPC music counter below bottom");
 Tia t;t.reset();Riot6532 riot;MemoryBus b(t,riot,c);b.beginInstruction();b.read(0x1004);b.finishInstruction(1);t.clock(228*2);check(std::all_of(t.pendingAudio().begin(),t.pendingAudio().end(),[](auto v){return v==0;}),"DPC must not be mixed directly");
}
void audio(){Tia t;t.reset();t.clock(113);t.writeRegister(0x19,4);t.clock(1);check(t.pendingAudio().size()==1&&t.pendingAudio()[0]==3800,"first DAC sample");t.clock(113);t.writeRegister(0x19,0);t.clock(2);check(t.pendingAudio().back()==0,"AUDV changes immediately");}
void pacing(){using namespace std::chrono;FramePacer p;FramePacer::TimePoint start{};check(p.ready(start,false),"initial due");p.advance(1000);const auto n=nanoseconds(3000000000000ull/3579545);check(!p.ready(start+n-nanoseconds(1),false)&&p.ready(start+n,false),"NTSC actual cycles");p.advance(2000);const auto total=nanoseconds(9000000000000ull/3579545);check(!p.ready(start+total-nanoseconds(1),false)&&p.ready(start+total,false),"fractional accumulator");check(p.ready(start,true),"regional rearm");p.advance(1000);check(!p.ready(start+nanoseconds(3000000000000ull/3546895-1),true),"PAL clock");p.discardBacklog(start+seconds(1));check(p.ready(start+seconds(1),true),"excess backlog discarded");}
}
int main(){try{regions();colorDecoding();videoCapture();dpc();audio();pacing();std::cout<<"PASS: "<<checks<<" regional/audio/pacing checks\n";return 0;}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<" checks: "<<e.what()<<'\n';return 1;}}
