/* Cipher2600 synthetic A/V CI validation.
 * Created by Jacob Hodgkins.
 * Generates a public-domain test program in memory: NO game ROMs.
 * Validates playfield geometry, independent TIA voice generation, summation,
 * and emits inspectable PPM/WAV/JSON artifacts.
 * Synthetic checks do not establish Stella/original-hardware accuracy.
 */
#include "Cipher2600/CAPI.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
namespace {
constexpr unsigned W=CIPHER2600_VIDEO_WIDTH,H=CIPHER2600_VIDEO_HEIGHT;
constexpr unsigned Rate=CIPHER2600_AUDIO_SAMPLE_RATE;
using Frame=std::array<uint32_t,W*H>;
struct Capture { Frame pixels{}; std::vector<int16_t> audio; unsigned cycles=0; };
void require(bool ok,const char* msg){if(!ok)throw std::runtime_error(msg);}
void le16(std::ofstream& f,uint16_t n){char b[2]={char(n),char(n>>8)};f.write(b,2);}
void le32(std::ofstream& f,uint32_t n){char b[4]={char(n),char(n>>8),char(n>>16),char(n>>24)};f.write(b,4);}
void wav(const std::filesystem::path& p,const std::vector<int16_t>& data){
 std::ofstream f(p,std::ios::binary);require(bool(f),"Cannot open WAV");
 f.write("RIFF",4);le32(f,uint32_t(36+data.size()*2));f.write("WAVEfmt ",8);
 le32(f,16);le16(f,1);le16(f,1);le32(f,Rate);le32(f,Rate*2);le16(f,2);le16(f,16);
 f.write("data",4);le32(f,uint32_t(data.size()*2));
 for (int16_t sample : data) { le16(f, uint16_t(sample)); }
 require(bool(f), "WAV write failed");
}
void ppm(const std::filesystem::path& p,const Frame& pixels){
 std::ofstream f(p,std::ios::binary);require(bool(f),"Cannot open PPM");
 f<<"P6\n"<<W<<" "<<H<<"\n255\n";
 for(uint32_t p:pixels){char b[3]={char(p>>16),char(p>>8),char(p)};f.write(b,3);}
 require(bool(f),"PPM write failed");
}
std::vector<uint8_t> rom(uint8_t v0,uint8_t v1){
 std::vector<uint8_t> r(4096,0xea);size_t offset=0;
 auto op=[&](uint8_t v){require(offset<0xffc,"Synthetic ROM too large");r[offset++]=v;};
 auto write=[&](uint8_t addr,uint8_t value){op(0xa9);op(value);op(0x85);op(addr);};
 op(0x78);op(0xd8);op(0xa2);op(0xff);op(0x9a); // SEI, CLD, LDX #FF, TXS
 write(0x00,0);write(0x01,0);               // VSYNC, VBLANK off
 write(0x09,0x46);write(0x08,0xc8);        // COLUBK, COLUPF
 write(0x0a,1);                            // reflected playfield
 write(0x0d,0xf0);write(0x0e,0xaa);write(0x0f,0x55);
 write(0x15,4);write(0x17,1);write(0x19,v0); // AUDC0, AUDF0, AUDV0
 write(0x16,4);write(0x18,9);write(0x1a,v1); // AUDC1, AUDF1, AUDV1
 uint16_t loop=uint16_t(0xf000+offset);
 op(0x4c);op(uint8_t(loop));op(uint8_t(loop>>8)); // JMP loop
 r[0xffc]=0;r[0xffd]=0xf0;r[0xffe]=0;r[0xfff]=0xf0;
 return r;
}
Capture run(uint8_t v0,uint8_t v1){
 auto image=rom(v0,v1);
 std::unique_ptr<Cipher2600_Handle,decltype(&cipher2600_destroy)> h(cipher2600_create(),cipher2600_destroy);
 require(bool(h),"Could not create core");
 require(cipher2600_abi_version()==1,"Unexpected core ABI");
 require(cipher2600_load_rom(h.get(),image.data(),image.size(),0)!=0,"Synthetic ROM rejected");
 cipher2600_set_pal(h.get(),0);
 for(int i=0;i<3;i++){require(cipher2600_step_frame(h.get())>0,"Warmup failed");require(!cipher2600_cpu_jammed(h.get()),"CPU jam on warmup");}
 size_t initial=cipher2600_audio_pending(h.get());std::vector<int16_t> discard(initial);
 if(initial)require(cipher2600_read_audio(h.get(),discard.data(),initial)==initial,"Warmup PCM drain failed");
 Capture c;
 for(int i=0;i<3;i++){unsigned cycles=cipher2600_step_frame(h.get());require(cycles>0,"Frame failed");c.cycles+=cycles;require(!cipher2600_cpu_jammed(h.get()),"CPU jam");}
 const uint32_t* pixels=cipher2600_framebuffer(h.get());require(pixels,"No framebuffer");
 std::copy_n(pixels,W*H,c.pixels.begin());
 size_t available=cipher2600_audio_pending(h.get());require(available>1000 && available<5000,"Wrong PCM sample count");
 c.audio.resize(available);
 require(cipher2600_read_audio(h.get(),c.audio.data(),available)==available,"PCM drain failed");
 require(cipher2600_audio_pending(h.get())==0,"PCM remains queued");
 return c;
}
bool field(unsigned x){
 unsigned bit=(x/4)%20;if(x>=80)bit=19-bit;
 if(bit<4)return ((0xf0>>(bit+4))&1)!=0;
 if(bit<12)return ((0xaa>>(11-bit))&1)!=0;
 return ((0x55>>(bit-12))&1)!=0;
}
struct Sound { double rms=0;int peak=0;unsigned transitions=0; };
Sound measure(const std::vector<int16_t>& a){
 Sound s;double power=0;for(size_t i=0;i<a.size();i++){
  int x=a[i];power+=double(x)*x;s.peak=std::max(s.peak,std::abs(x));
  if(i && a[i]!=a[i-1])++s.transitions;
 }s.rms=std::sqrt(power/a.size());return s;
}
}
int main(int argc,char** argv){
 try{
  std::filesystem::path dir=argc>1?argv[1]:"ci-artifacts";
  std::filesystem::create_directories(dir);
  auto silent=run(0,0),a=run(15,0),b=run(0,15),both=run(15,15);
  uint32_t pf=both.pixels[90*W],bg=both.pixels[90*W+20];
  require(pf!=bg,"Playfield and background indistinguishable");
  require((pf>>24)==255 && (bg>>24)==255,"Pixel alpha invalid");
  unsigned errors=0,checked=0;
  for(unsigned y=45;y<146;y++)for(unsigned x=0;x<W;x++){
   ++checked;if(both.pixels[y*W+x]!=(field(x)?pf:bg))++errors;
  }
  require(errors==0,"Mirrored PF0/PF1/PF2 geometry incorrect");
  require(a.cycles==b.cycles && b.cycles==both.cycles && both.cycles==silent.cycles,"Audio volumes altered CPU timing");
  require(a.audio.size()==b.audio.size() && b.audio.size()==both.audio.size() && both.audio.size()==silent.audio.size(),"PCM length changed with volume");
  Sound sm=measure(silent.audio),s0=measure(a.audio),s1=measure(b.audio),s2=measure(both.audio);
  require(sm.peak==0,"Muted PCM not silent");
  require(s0.rms>2000 && s0.transitions>20,"Channel 0 sound missing");
  require(s1.rms>2000 && s1.transitions>5,"Channel 1 sound missing");
  require(s2.rms>2000 && s2.transitions>20,"Mix sound missing");
  int difference=0;for(size_t i=0;i<both.audio.size();i++)
   difference=std::max(difference,std::abs(int(a.audio[i])+int(b.audio[i])-int(both.audio[i])));
  require(difference<=1,"Mixed PCM disagrees with channel sum");
  ppm(dir/"synthetic-playfield.ppm",both.pixels);
  wav(dir/"two-channel-tone.wav",both.audio);
  wav(dir/"audio-channel-0.wav",a.audio);
  wav(dir/"audio-channel-1.wav",b.audio);
  std::ofstream j(dir/"metrics.json");require(bool(j),"Could not write metrics");
  j<<"{\n\"verification\":\"synthetic only; NOT Stella or original-hardware accuracy\",\n"
   <<"\"frame_width\":"<<W<<",\"frame_height\":"<<H<<",\n"
   <<"\"checked_pixels\":"<<checked<<",\"geometry_mismatches\":"<<errors<<",\n"
   <<"\"background_argb\":"<<bg<<",\"playfield_argb\":"<<pf<<",\n"
   <<"\"sample_rate_hz\":"<<Rate<<",\"sample_count\":"<<both.audio.size()<<",\n"
   <<"\"channel0_rms\":"<<s0.rms<<",\"channel1_rms\":"<<s1.rms<<",\"mix_rms\":"<<s2.rms<<",\n"
   <<"\"channel0_transitions\":"<<s0.transitions<<",\"channel1_transitions\":"<<s1.transitions<<",\n"
   <<"\"peak\":"<<s2.peak<<",\"max_mixing_error\":"<<difference<<"\n}\n";
  require(bool(j),"Could not finish metrics");
  std::cout<<"PASS: "<<checked<<" playfield pixels, 0 mismatches; "<<both.audio.size()
           <<" samples at "<<Rate<<" Hz, channel RMS "<<s0.rms<<"/"<<s1.rms
           <<", mix "<<s2.rms<<", max additive error "<<difference<<"\n";
  std::cout<<"Synthetic A/V probe only: no commercial game or hardware-reference accuracy claims.\n";
  return 0;
 }catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<"\n";return 1;}
}
