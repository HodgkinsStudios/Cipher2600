#include "Cipher2600/CAPI.h"
#include "Cipher2600/Hardware.hpp"
#include <algorithm>
#include <array>
#include <new>
#include <vector>
using cipher2600::Cartridge;
using cipher2600::Core;
using cipher2600::InputState;
using cipher2600::Tia;
struct Cipher2600_Handle {
    Core core;
    // Fixed-size circular FIFO: slow hosts cannot grow the queue indefinitely.
    std::array<int16_t,CIPHER2600_MAX_AUDIO_PENDING> audio{};
    size_t head=0,count=0;
    void clearAudio() noexcept {head=count=0;}
    void collectAudio() noexcept {
        auto fresh=core.tiaAudio();
        for(int16_t v:fresh){
            if(count==audio.size()){head=(head+1)%audio.size();--count;}
            audio[(head+count)%audio.size()]=v;++count;
        }
    }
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
    if(!h || !rom || n==0 || n>512*1024 || mapper<0 || mapper>static_cast<int>(Cartridge::Mapper::BFSC) || mapper==static_cast<int>(Cartridge::Mapper::Unknown))return 0;
    if(!h->core.loadRom(std::vector<uint8_t>(rom,rom+n),static_cast<Cartridge::Mapper>(mapper)))return 0;
    h->clearAudio();return 1;
}
int cipher2600_fa2_import_flash(Cipher2600_Handle* h,const uint8_t* data,size_t length){
 return h&&h->core.importFA2Flash(data,length)?1:0;
}
int cipher2600_fa2_export_flash(const Cipher2600_Handle* h,uint8_t* data,size_t length){
 return h&&h->core.cartridge().exportFA2Flash(data,length)?1:0;
}
int cipher2600_supercharger_load(Cipher2600_Handle* h,unsigned load_number){
 return (h && h->core.selectSuperchargerLoad(load_number))?1:0;
}
int cipher2600_supercharger_firmware(Cipher2600_Handle* h,const uint8_t* bytes,size_t size){
 if(!h||!h->core.setSuperchargerFirmware(bytes,size))return 0;
 if(h->core.cartridge().mapper()==Cartridge::Mapper::Supercharger)h->clearAudio();
 return 1;
}
int cipher2600_supercharger_tape_pcm(Cipher2600_Handle* h,const int16_t* pcm,size_t count,unsigned sampleRate){
 if(!h||!h->core.setSuperchargerTapePCM(pcm,count,sampleRate))return 0;
 h->clearAudio();return 1;
}
void cipher2600_supercharger_clear_firmware(Cipher2600_Handle* h){if(h){h->core.clearSuperchargerFirmware();h->clearAudio();}}
int cipher2600_supercharger_prepare_tape(Cipher2600_Handle* h,unsigned ordinal){return h&&h->core.prepareSuperchargerTape(ordinal)?1:0;}
int cipher2600_set_start_bank(Cipher2600_Handle* h,int bank){if(!h||!h->core.setCartridgeStartBank(bank))return 0;h->clearAudio();return 1;}
void cipher2600_reset(Cipher2600_Handle* h){if(h){h->core.reset();h->clearAudio();h->core.tiaAudio();}}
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
int cipher2600_set_driving(Cipher2600_Handle* h,unsigned port,int detent,int pressed){
 if(!h||port>=2||detent<-1||detent>15)return 0;
 InputState input=h->core.input();auto& d=input.driving[port];
 d.connected=detent>=0;d.position=static_cast<uint8_t>(detent>=0?detent:0);d.fire=pressed!=0;
 h->core.setInput(input);return 1;
}
int cipher2600_set_keypad(Cipher2600_Handle* h,unsigned port,int mask){
 if(!h||port>=2||mask<-1||mask>0xfff)return 0;
 auto input=h->core.input();input.keypads[port]={mask>=0,static_cast<uint16_t>(mask<0?0:mask)};
 h->core.setInput(input);return 1;
}
int cipher2600_set_booster(Cipher2600_Handle* h,unsigned port,int mask){
 if(!h||port>=2||mask<-1||mask>3)return 0;
 auto input=h->core.input();input.boosters[port]={mask>=0,mask>=0&&bool(mask&1),mask>=0&&bool(mask&2)};
 h->core.setInput(input);return 1;
}
int cipher2600_set_lightgun(Cipher2600_Handle* h,unsigned port,int connected,int x,int y,int trigger){
 if(!h||port>=2||(connected!=0&&connected!=1)||(trigger!=0&&trigger!=1))return 0;
 if(!((x==-1&&y==-1)||(x>=0&&x<cipher2600::kVideoWidth&&y>=0&&y<cipher2600::kMaxVideoHeight)))return 0;
 auto input=h->core.input();input.lightGuns[port]={};
 if(connected)input.lightGuns[port]={true,static_cast<int16_t>(x),static_cast<int16_t>(y),trigger!=0};
 h->core.setInput(input);return 1;
}
int cipher2600_kidvid_mount(Cipher2600_Handle* h,const uint8_t* levels,const int16_t* voice,size_t count,unsigned rate){return h&&h->core.mountKidVidTape(levels,voice,count,rate)?1:0;}
int cipher2600_kidvid_mount_wav(Cipher2600_Handle* h,const uint8_t* bytes,size_t length,unsigned channel,int16_t low,int16_t high,int invert){return h&&(invert==0||invert==1)&&h->core.mountKidVidWav(bytes,length,channel,low,high,invert!=0)?1:0;}
int cipher2600_kidvid_mount_edges(Cipher2600_Handle* h,const uint64_t* edges,size_t count,uint64_t duration,unsigned tickRate,int initialHigh,const int16_t* voice,size_t voiceCount,unsigned voiceRate){return h&&(initialHigh==0||initialHigh==1)&&h->core.mountKidVidEdges(edges,count,duration,tickRate,initialHigh!=0,voice,voiceCount,voiceRate)?1:0;}
void cipher2600_kidvid_set_play(Cipher2600_Handle* h,int enabled){if(h)h->core.setKidVidPlayEnabled(enabled!=0);}
int cipher2600_kidvid_play_enabled(const Cipher2600_Handle* h){return h&&h->core.riot().kidVid().mounted()&&h->core.riot().kidVid().playEnabled()?1:0;}
int cipher2600_kidvid_at_end(const Cipher2600_Handle* h){return h&&h->core.riot().kidVid().atEnd()?1:0;}
unsigned cipher2600_kidvid_tick_rate(const Cipher2600_Handle* h){return h?h->core.riot().kidVid().tickRate():0;}
void cipher2600_kidvid_eject(Cipher2600_Handle* h){if(h)h->core.ejectKidVidTape();}
void cipher2600_kidvid_rewind(Cipher2600_Handle* h){if(h)h->core.rewindKidVidTape();}
int cipher2600_kidvid_motor(const Cipher2600_Handle* h){return h&&h->core.riot().kidVidMotor()?1:0;}
size_t cipher2600_kidvid_position(const Cipher2600_Handle* h){return h?h->core.riot().kidVid().position():0;}
size_t cipher2600_kidvid_audio_pending(const Cipher2600_Handle* h){return h?h->core.riot().kidVid().audioPending():0;}
size_t cipher2600_kidvid_read_audio(Cipher2600_Handle* h,int16_t* dest,size_t capacity){return h?h->core.readKidVidAudio(dest,capacity):0;}
void cipher2600_set_pal(Cipher2600_Handle* h,int pal){if(h)h->core.setTelevision(pal?Tia::Television::PAL:Tia::Television::NTSC);}
int cipher2600_set_television(Cipher2600_Handle* h,int standard){
 if(!h||standard<0||standard>2)return 0;
 h->core.setTelevision(static_cast<Tia::Television>(standard));return 1;
}
uint32_t cipher2600_step_frame(Cipher2600_Handle* h){if(!h)return 0;const auto cycles=h->core.stepFrame();h->collectAudio();return cycles;}
const uint32_t* cipher2600_framebuffer(const Cipher2600_Handle* h){return h?h->core.tia().framebuffer().data():nullptr;}
const uint32_t* cipher2600_framebuffer_extended(const Cipher2600_Handle* h){return h?h->core.tia().extendedFramebuffer().data():nullptr;}
size_t cipher2600_copy_persistence_frame(const Cipher2600_Handle* h,uint32_t* output,size_t capacity,unsigned weight){return h?h->core.tia().copyPersistenceFrame(output,capacity,weight):0;}
unsigned cipher2600_video_height(const Cipher2600_Handle* h){return h?h->core.tia().videoHeight():0;}
uint64_t cipher2600_completed_frames(const Cipher2600_Handle* h){return h?h->core.tia().completedFrames():0;}
int cipher2600_cpu_jammed(const Cipher2600_Handle* h){return h&&h->core.cpu().jammed()?1:0;}
size_t cipher2600_audio_pending(const Cipher2600_Handle* h){return h?h->count:0;}
size_t cipher2600_read_audio(Cipher2600_Handle* h,int16_t* dest,size_t capacity){
 if(!h||!dest||capacity==0)return 0;
 const size_t count=std::min(capacity,h->count);
 for(size_t i=0;i<count;++i)dest[i]=h->audio[(h->head+i)%h->audio.size()];
 h->head=(h->head+count)%h->audio.size();h->count-=count;
 return count;
}
}
