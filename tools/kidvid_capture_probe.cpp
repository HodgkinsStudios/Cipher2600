#include "KidVidCaptureFiles.hpp"
#include "Cipher2600/CAPI.h"
#include <array>
#include <charconv>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string_view>
#include <vector>
using namespace cipher2600::capture;
namespace {
long long integer(const char* s,long long low,long long high){std::string_view v(s);long long n=0;auto r=std::from_chars(v.data(),v.data()+v.size(),n);if(r.ec!=std::errc()||r.ptr!=v.data()+v.size()||n<low||n>high)throw std::runtime_error("invalid numeric option");return n;}
void write16(std::ostream& o,uint16_t n){o.put(char(n));o.put(char(n>>8));}
void write32(std::ostream& o,uint32_t n){write16(o,uint16_t(n));write16(o,uint16_t(n>>16));}
void wavHeader(std::ostream& o,uint32_t samples){o.seekp(0);o.write("RIFF",4);write32(o,36+samples*2);o.write("WAVEfmt ",8);write32(o,16);write16(o,1);write16(o,1);write32(o,CIPHER2600_AUDIO_SAMPLE_RATE);write32(o,CIPHER2600_AUDIO_SAMPLE_RATE*2);write16(o,2);write16(o,16);o.write("data",4);write32(o,samples*2);}
void ppm(Cipher2600_Handle* h,const std::string& path){if(!cipher2600_completed_frames(h))throw std::runtime_error("no completed frame to export");std::ofstream o(path,std::ios::binary);auto height=cipher2600_video_height(h);auto* pix=cipher2600_framebuffer_extended(h);o<<"P6\n160 "<<height<<"\n255\n";for(size_t i=0;i<160u*height;++i){o.put(char(pix[i]>>16));o.put(char(pix[i]>>8));o.put(char(pix[i]));}o.close();if(!o)throw std::runtime_error("frame output failed");}
void usage(){std::cerr<<"Usage:\n  Cipher2600_KidVidProbe edge ROM TRACE VOICE.wav|- FRAMES TV [options]\n  Cipher2600_KidVidProbe stereo ROM WAV DATA_CHANNEL LOW HIGH INVERT FRAMES TV [options]\nTV: NTSC, PAL, SECAM. Options: --frame out.ppm --voice out.wav --stop-at FRAME --play-at FRAME --bank N --mapper N --inputs INPUTS.tsv\nFrames and control events are zero-based step-call indices, not elapsed VSYNC. Input data must be authentic to verify a tape.\n";}
}
int main(int argc,char** argv){try{
    if(argc<2){usage();return 2;}const std::string mode=argv[1];const bool edge=mode=="edge";if((!edge&&mode!="stereo")||argc<(edge?7:10)){usage();return 2;}
    const int frameArg=edge?5:8, tvArg=frameArg+1;unsigned frames=integer(argv[frameArg],1,36000);std::string tv=argv[tvArg];int region=tv=="NTSC"?0:tv=="PAL"?1:tv=="SECAM"?2:-1;if(region<0)throw std::runtime_error("unknown TV standard");
    std::string frameOut,voiceOut,inputPath;int stop=-1,play=-1,bank=-1,mapper=0;for(int i=tvArg+1;i<argc;i+=2){if(i+1>=argc)throw std::runtime_error("missing option value");std::string opt=argv[i];if(opt=="--frame")frameOut=argv[i+1];else if(opt=="--voice")voiceOut=argv[i+1];else if(opt=="--stop-at")stop=integer(argv[i+1],0,frames-1);else if(opt=="--play-at")play=integer(argv[i+1],0,frames-1);else if(opt=="--inputs")inputPath=argv[i+1];else if(opt=="--bank")bank=integer(argv[i+1],0,255);else if(opt=="--mapper")mapper=integer(argv[i+1],0,30);else throw std::runtime_error("unknown option");}
    // Require new outputs: never truncate any existing ROM/capture or evidence.
    namespace fs=std::filesystem;
    for(const auto* path:{&frameOut,&voiceOut})if(!path->empty()&&fs::exists(fs::symlink_status(*path)))throw std::runtime_error("output already exists; choose a new path");
    if(!frameOut.empty()&&!voiceOut.empty()&&fs::weakly_canonical(frameOut)==fs::weakly_canonical(voiceOut))throw std::runtime_error("output paths must differ");
    std::string err;std::vector<InputEvent> events;if(!inputPath.empty()){std::ifstream in(inputPath);if(!in||!readInputs(in,frames,events,err))throw std::runtime_error("inputs: "+err);}
    std::vector<uint8_t> rom;if(!readFile(argv[2],8u*1024*1024,rom,err))throw std::runtime_error("ROM: "+err);
    using Handle=std::unique_ptr<Cipher2600_Handle,decltype(&cipher2600_destroy)>;Handle h(cipher2600_create(),cipher2600_destroy);if(!h||!cipher2600_set_television(h.get(),region)||!cipher2600_load_rom(h.get(),rom.data(),rom.size(),mapper))throw std::runtime_error("ROM initialization failed");if(bank>=0&&!cipher2600_set_start_bank(h.get(),bank))throw std::runtime_error("invalid start bank for cartridge");
    if(edge){Edges e;std::ifstream in(argv[3]);if(!in||!readEdges(in,e,err))throw std::runtime_error("edge capture: "+err);Voice voice;std::vector<uint8_t> b;if(std::string(argv[4])!="-"&&(!readFile(argv[4],129u*1024*1024,b,err)||!readMonoPcm(b,voice,err)))throw std::runtime_error("voice: "+err);
        if(!cipher2600_kidvid_mount_edges(h.get(),e.toggles.empty()?nullptr:e.toggles.data(),e.toggles.size(),e.duration,e.rate,e.initialHigh,voice.samples.empty()?nullptr:voice.samples.data(),voice.samples.size(),voice.rate))throw std::runtime_error("edge mount rejected");
    }else{std::vector<uint8_t> b;if(!readFile(argv[3],257u*1024*1024,b,err))throw std::runtime_error("stereo: "+err);if(!cipher2600_kidvid_mount_wav(h.get(),b.data(),b.size(),integer(argv[4],0,1),integer(argv[5],-32768,32767),integer(argv[6],-32768,32767),integer(argv[7],0,1)))throw std::runtime_error("stereo capture rejected");}
    std::ofstream wav;uint32_t total=0;if(!voiceOut.empty()){wav.open(voiceOut,std::ios::binary);if(!wav)throw std::runtime_error("cannot open voice output");wavHeader(wav,0);}
    std::array<int16_t,CIPHER2600_MAX_AUDIO_PENDING> audio{};std::cout<<"call\tcycles\tvsync\ttape_ticks\ttick_rate\tmotor_request\tplay\tend\tvoice_samples\tnonzero_voice\tjam\n";
    bool jam=false;size_t next=0;Cipher2600_Inputs input{};input.color=1;cipher2600_set_inputs(h.get(),&input);
    for(unsigned f=0;f<frames;++f){if(next<events.size()&&events[next].call==f){const auto m=events[next++].mask;for(unsigned p=0;p<2;++p){input.up[p]=(m>>(5*p))&1;input.down[p]=(m>>(5*p+1))&1;input.left[p]=(m>>(5*p+2))&1;input.right[p]=(m>>(5*p+3))&1;input.fire[p]=(m>>(5*p+4))&1;}input.select=(m>>10)&1;input.reset=(m>>11)&1;input.color=(m>>12)&1;input.p0_expert=(m>>13)&1;input.p1_expert=(m>>14)&1;cipher2600_set_inputs(h.get(),&input);}if(int(f)==stop)cipher2600_kidvid_set_play(h.get(),0);if(int(f)==play)cipher2600_kidvid_set_play(h.get(),1);auto cycles=cipher2600_step_frame(h.get());auto n=cipher2600_kidvid_read_audio(h.get(),audio.data(),audio.size());size_t nonzero=0;for(size_t i=0;i<n;++i){nonzero+=audio[i]!=0;if(wav.is_open())write16(wav,static_cast<uint16_t>(audio[i]));}if(wav.is_open()){if(n>(UINT32_MAX-36)/2-total)throw std::runtime_error("voice WAV size overflow");total+=static_cast<uint32_t>(n);if(!wav)throw std::runtime_error("voice output failed");}cipher2600_read_audio(h.get(),audio.data(),audio.size());jam=cipher2600_cpu_jammed(h.get())!=0;
        std::cout<<f<<'\t'<<cycles<<'\t'<<cipher2600_completed_frames(h.get())<<'\t'<<cipher2600_kidvid_position(h.get())<<'\t'<<cipher2600_kidvid_tick_rate(h.get())<<'\t'<<cipher2600_kidvid_motor(h.get())<<'\t'<<cipher2600_kidvid_play_enabled(h.get())<<'\t'<<cipher2600_kidvid_at_end(h.get())<<'\t'<<n<<'\t'<<nonzero<<'\t'<<jam<<'\n';if(!std::cout)throw std::runtime_error("trace output failed");if(jam||!cycles)break;}
    if(wav.is_open()){wavHeader(wav,total);wav.close();if(!wav)throw std::runtime_error("voice output finalization failed");}if(!frameOut.empty())ppm(h.get(),frameOut);return jam?3:0;
}catch(const std::exception& e){std::cerr<<"Capture probe: "<<e.what()<<'\n';return 2;}}
