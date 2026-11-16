#include "Cipher2600/CAPI.h"
#include "Cipher2600/Hardware.hpp"
#include <algorithm>
#include <new>
#include <vector>
using cipher2600::Cartridge;
using cipher2600::Core;
using cipher2600::InputState;
using cipher2600::Tia;
struct Cipher2600_Handle {
    Core core;
    std::vector<int16_t> queuedAudio;
};
extern "C" {
uint32_t cipher2600_abi_version(void) {return CIPHER2600_ABI_VERSION;}
Cipher2600_Handle* cipher2600_create(void) {
    auto* h=new(std::nothrow) Cipher2600_Handle;
    if(h)h->core.initialize();
    return h;
}
void cipher2600_destroy(Cipher2600_Handle* h) {delete h;}
int cipher2600_load_rom(Cipher2600_Handle* h,const uint8_t* rom,size_t n,int mapper) {
    if(!h || !rom || n==0 || n>512*1024 || mapper<0 || mapper>static_cast<int>(Cartridge::Mapper::FA2) || mapper==static_cast<int>(Cartridge::Mapper::Unknown))return 0;
    h->queuedAudio.clear();
    return h->core.loadRom(std::vector<uint8_t>(rom,rom+n),static_cast<Cartridge::Mapper>(mapper))?1:0;
}
int cipher2600_supercharger_load(Cipher2600_Handle* h,unsigned load_number){
 return (h && h->core.selectSuperchargerLoad(load_number))?1:0;
}
int cipher2600_supercharger_firmware(Cipher2600_Handle* h,const uint8_t* bytes,size_t size){
 return (h && h->core.setSuperchargerFirmware(bytes,size))?1:0;
}
int cipher2600_supercharger_tape_pcm(Cipher2600_Handle* h,const int16_t* pcm,size_t count,unsigned sampleRate){
 return (h && h->core.setSuperchargerTapePCM(pcm,count,sampleRate))?1:0;
}
void cipher2600_reset(Cipher2600_Handle* h){if(h){h->core.reset();h->queuedAudio.clear();h->core.tiaAudio();}}
void cipher2600_set_paused(Cipher2600_Handle* h,int paused){if(!h)return;if(paused)h->core.pause();else h->core.resume();}
void cipher2600_set_inputs(Cipher2600_Handle* h,const Cipher2600_Inputs* v){
 if(!h||!v)return;
 InputState input=h->core.input();
 for(int i=0;i<2;++i){auto& p=input.ports[i];p.up=v->up[i]!=0;p.down=v->down[i]!=0;
   p.left=v->left[i]!=0;p.right=v->right[i]!=0;p.fire=v->fire[i]!=0;}
 input.console.select=v->select!=0;input.console.reset=v->reset!=0;input.console.color=v->color!=0;
 input.console.p0Expert=v->p0_expert!=0;input.console.p1Expert=v->p1_expert!=0;
 h->core.setInput(input);
}
void cipher2600_set_paddles(Cipher2600_Handle* h,const uint8_t* positions,const uint8_t* buttons){
 if(!h)return;
 InputState input=h->core.input();
 for(unsigned i=0;i<4;++i){
    input.paddles[i].connected=positions!=nullptr;
    input.paddles[i].position=positions?positions[i]:128;
    input.paddles[i].fire=buttons?buttons[i]!=0:false;
 }
 h->core.setInput(input);
}
void cipher2600_set_pal(Cipher2600_Handle* h,int pal){if(h)h->core.setTelevision(pal?Tia::Television::PAL:Tia::Television::NTSC);}
uint32_t cipher2600_step_frame(Cipher2600_Handle* h){return h?h->core.stepFrame():0;}
const uint32_t* cipher2600_framebuffer(const Cipher2600_Handle* h){return h?h->core.tia().framebuffer().data():nullptr;}
int cipher2600_cpu_jammed(const Cipher2600_Handle* h){return h&&h->core.cpu().jammed()?1:0;}
size_t cipher2600_audio_pending(const Cipher2600_Handle* h){return h?h->queuedAudio.size()+h->core.tia().pendingAudio().size():0;}
size_t cipher2600_read_audio(Cipher2600_Handle* h,int16_t* dest,size_t capacity){
 if(!h||!dest||capacity==0)return 0;
 auto fresh=h->core.tiaAudio();
 h->queuedAudio.insert(h->queuedAudio.end(),fresh.begin(),fresh.end());
 size_t count=std::min(capacity,h->queuedAudio.size());
 std::copy_n(h->queuedAudio.begin(),count,dest);
 h->queuedAudio.erase(h->queuedAudio.begin(),h->queuedAudio.begin()+static_cast<std::ptrdiff_t>(count));
 return count;
}
}
