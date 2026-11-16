#include "Cipher2600/Hardware.hpp"
#include <algorithm>
#include <array>
#include <cmath>
namespace cipher2600 {
namespace {
// Independent HSV-based approximation of a calibrated 2600 palette.
// Atari hues are NOT linear in numeric value. The old implementation
// multiplied very dark base RGB values, washing out most software colors.
// A 128-entry external Stella/hardware RGB palette can still override this.
std::array<uint32_t,128> approximatePalette(bool pal) {
    static constexpr double hueAngle[16]={0,57,34,19,3,330,295,269,249,231,213,194,169,137,104,73};
    std::array<uint32_t,128> colors{};
    for(int hue=0;hue<16;++hue)for(int level=0;level<8;++level) {
        const double luminance=hue==0?(level==0?0.0:0.16+0.115*level):(0.09+0.112*level);
        const double saturation=hue==0?0.0:(pal?0.60:0.76);
        const double angle=hueAngle[hue]/60.0;
        const double c=(1.0-std::fabs(2.0*luminance-1.0))*saturation;
        const double x=c*(1-std::fabs(std::fmod(angle,2.0)-1.0));
        const double m=luminance-c/2.0;
        double r=0,g=0,b=0;
        int sector=static_cast<int>(angle);
        switch(sector) {
            case 0:r=c;g=x;break;
            case 1:r=x;g=c;break;
            case 2:g=c;b=x;break;
            case 3:g=x;b=c;break;
            case 4:r=x;b=c;break;
            default:r=c;b=x;break;
        }
        auto quant=[](double v)->uint32_t {return static_cast<uint32_t>(std::clamp(std::lround(v*255.0),0L,255L));};
        colors[hue*8+level]=(quant(r+m)<<16)|(quant(g+m)<<8)|quant(b+m);
    }
    return colors;
}
}
void Tia::reset() noexcept {
 registers_.fill(0);framebuffer_.fill(0xff000000u);input_={};
 scanline_=hclock_=0;visibleStartLine_=40;awaitVisibleStart_=false;paddleChargeClocks_=50000;frames_=0;elapsedColorClocks_=0;wsync_=frameEvent_=frameClearPending_=false;hmoveBlankLine_=false;
 oldGraphics_[0]=oldGraphics_[1]=oldBall_=0;
 audio_={};audioClock_=audioSampleClock_=0;currentAudioMix_=0;dpcMusicEnabled_=false;dpcMusicSample_=0;audioSamples_.clear();
 fireLatch_[0]=fireLatch_[1]=true;
 std::fill(std::begin(objectX_),std::end(objectX_),0);
 std::fill(std::begin(collision_),std::end(collision_),0);
}
uint32_t Tia::palette(uint8_t v) const noexcept {
    const unsigned index=(v&0xfe)>>1;
    if(referencePaletteEnabled_)return 0xff000000u | (referencePalette_[index]&0x00ffffffu);
    static const auto ntsc=approximatePalette(false);
    static const auto pal=approximatePalette(true);
    const auto& table=television_==Television::PAL?pal:ntsc;
    return 0xff000000u | table[index];
}
uint8_t Tia::readRegister(uint16_t a) const noexcept {
 switch(a&0x0f) {
 case 0:case 1:case 2:case 3:case 4:case 5:case 6:case 7:return static_cast<uint8_t>(collision_[a&7]&0xc0);
 case 8:case 9:case 10:case 11: {
    const auto& paddle=input_.paddles[(a&15)-8];
    if(registers_[1]&0x80)return 0; // VBLANK D7 grounds the RC capacitors
    if(!paddle.connected)return 0x80; // floating high without attached paddle
    // Bounded analog approximation: calibrated RC charging is future work.
    // Position 0 charges quickly; position 255 takes ~190 scanlines.
    const uint32_t threshold=32u+static_cast<uint32_t>(paddle.position)*170u;
    return paddleChargeClocks_>=threshold?0x80:0;
 }
 case 12:case 13:{int port=(a&15)-12;return ((registers_[1]&0x40)?fireLatch_[port]:!input_.ports[port].fire)?0x80:0;}
 default:return 0;
 }
}
void Tia::writeRegister(uint16_t addr,uint8_t val) noexcept {
 unsigned r=addr&0x3f;
 if(r>0x2c)return;
 // TIA GRP writes capture the OTHER player's previous graphic; GRP1 also
 // captures ENABL, enabling two-scanline sprite kernels via VDEL registers.
 if(r==0x1b)oldGraphics_[1]=registers_[0x1c];
 if(r==0x1c){oldGraphics_[0]=registers_[0x1b];oldBall_=registers_[0x1f];}
 bool oldSync=(registers_[0]&2)!=0;
 const bool wasBlank=(registers_[1]&2)!=0;
 registers_[r]=val;
 if(r>=0x15 && r<=0x1a){
     const unsigned channel=(r-0x15)&1;
     if(r<=0x16)audio_[channel].control=val&15;
     else if(r<=0x18)audio_[channel].frequency=val&31;
     else audio_[channel].volume=val&15;
     if(audio_[channel].control==0 || audio_[channel].control==11)
        audio_[channel].output=true;
 }
 if(r==0x01 && (val&0x80))paddleChargeClocks_=0;
 // Games choose their own vertical blank duration. Latch the first visible
 // scanline when VBLANK is released; preserve the horizontal beam phase.
 if(r==0x01 && wasBlank && !(val&2) && awaitVisibleStart_) {
    visibleStartLine_=static_cast<uint16_t>(scanline_+(hclock_?1:0));
    awaitVisibleStart_=false;
 }
 if(r==0x02)wsync_=true;
 // RSYNC resets the horizontal counter (strobe, regardless of written byte).
 if(r==0x03){hclock_=0;hmoveBlankLine_=false;}
 if(r==0x00 && oldSync && !(val&2)) {
    // CPU software marks a new frame by releasing VSYNC.
    frameEvent_=true;
    scanline_=0; ++frames_;
    visibleStartLine_=40;awaitVisibleStart_=true;
    // VSYNC is vertical only; never warp the horizontal beam position.
    frameClearPending_=true;
 }
 if(r>=0x10&&r<=0x14){
    // RESP0/RESP1/RESM0/RESM1/RESBL: coarse beam-relative placement.
    objectX_[r-0x10]=static_cast<int>((hclock_+5+160-68)%160);
    if((r==0x10 || r==0x11) && (registers_[0x28+(r-0x10)]&2))
       objectX_[2+(r-0x10)]=(objectX_[r-0x10]+4)%160;
 }
 if(r==0x2a) { // HMOVE signed upper nibble
    if(hclock_<68)hmoveBlankLine_=true;
    for(int i=0;i<5;++i) {
      static constexpr unsigned motion[5]={0x20,0x21,0x22,0x23,0x24};
      int n=static_cast<int8_t>(registers_[motion[i]])>>4;
      objectX_[i]=(objectX_[i]-n+160)%160;
    }
    for(int i=0;i<2;++i)if(registers_[0x28+i]&2)
        objectX_[i+2]=(objectX_[i]+4)%160;
 }
 if(r==0x2b) for(unsigned i=0;i<5;++i) registers_[0x20+i]=0;
 if((r==0x28 || r==0x29) && (val&2))
    objectX_[2+(r-0x28)]=(objectX_[r-0x28]+4)%160;
 // If a player moves while its missile is locked, track the center. These
 // coarse positions remain approximate, but locked missiles cannot draw.
 if(r==0x2c)std::fill(std::begin(collision_),std::end(collision_),0);
 if(r==1 && !(val&0x40)) {
     fireLatch_[0]=!input_.ports[0].fire;fireLatch_[1]=!input_.ports[1].fire;
 }
}
void Tia::drawPixel(unsigned x,unsigned y) noexcept {
 if(x>=160||y>=192)return;
 if((registers_[0]&2)||(registers_[1]&2)) {framebuffer_[y*160+x]=0xff000000u;return;}
 unsigned half=x/80,playBit=(x/4)%20;
 if(half && (registers_[0x0a]&1))playBit=19-playBit;
 bool pf=false;
 if(playBit<4)pf=(registers_[0x0d]>>(4+playBit))&1;
 else if(playBit<12)pf=(registers_[0x0e]>>(11-playBit))&1;
 else pf=(registers_[0x0f]>>(playBit-12))&1;
 // The NUSIZ copy intervals are 16/32/64 TIA pixels. These are
 // geometric approximations of the hardware start decoders; reset mid-line
 // and HMOVE blanking effects still need clock-domain verification.
 auto copyCount=[&](unsigned nusiz)->int {
    static constexpr int count[8]={1,2,2,3,2,1,3,1};return count[nusiz&7];
 };
 auto copyStart=[&](unsigned nusiz,int copy)->int {
    static constexpr int offsets[8][3]={{0,0,0},{0,16,0},{0,32,0},{0,16,32},
                                        {0,64,0},{0,0,0},{0,32,64},{0,0,0}};
    return offsets[nusiz&7][copy];
 };
 auto player=[&](int idx)->bool {
    uint8_t nu=registers_[4+idx]&7;
    uint8_t grp=(registers_[0x25+idx]&1)?oldGraphics_[idx]:registers_[0x1b+idx];
    int width=nu==5?2:(nu==7?4:1);
    for(int copy=0;copy<copyCount(nu);++copy){
       int origin=(objectX_[idx]+copyStart(nu,copy))%160;
       int rel=(static_cast<int>(x)-origin+160)%160;
       if(rel>=8*width)continue;
       int bit=rel/width;
       if(registers_[0x0b+idx]&8)bit=7-bit;
       if(grp&(1u<<(7-bit)))return true;
    }
    return false;
 };
 auto missile=[&](int idx)->bool {
    int port=idx-2;
    if(!(registers_[0x1d+port]&2))return false;
    if(registers_[0x28+port]&2)return false; // RESMP disables missile output
    uint8_t nu=registers_[4+port]&7;
    unsigned width=1u<<((registers_[4+port]>>4)&3);
    int pos=(registers_[0x28+port]&2)?(objectX_[port]+4)%160:objectX_[idx];
    for(int copy=0;copy<copyCount(nu);++copy){
       int origin=(pos+copyStart(nu,copy))%160;
       if((static_cast<int>(x)-origin+160)%160<static_cast<int>(width))return true;
    }
    return false;
 };
 bool p0=player(0),p1=player(1),m0=missile(2),m1=missile(3);
 int ballW=1<<((registers_[0x0a]>>4)&3);
 bool bl=((registers_[0x27]&1)?oldBall_:registers_[0x1f])&2;
 bl=bl&&((static_cast<int>(x)-objectX_[4]+160)%160)<ballW;
 // Collision latch pairs (approximate, not all hardware timing effects).
 auto latch=[&](int reg,uint8_t bit,bool cond){if(cond)collision_[reg]|=bit;};
 latch(0,0x80,m0&&p1);latch(0,0x40,m0&&p0);
 latch(1,0x80,m1&&p0);latch(1,0x40,m1&&p1);
 latch(2,0x80,p0&&pf);latch(2,0x40,p0&&bl);
 latch(3,0x80,p1&&pf);latch(3,0x40,p1&&bl);
 latch(4,0x80,m0&&pf);latch(4,0x40,m0&&bl);
 latch(5,0x80,m1&&pf);latch(5,0x40,m1&&bl);
 latch(6,0x80,bl&&pf);
 latch(7,0x80,p0&&p1);latch(7,0x40,m0&&m1);
 // PFP (CTRLPF bit 2) moves the playfield and ball IN FRONT of
 // players/missiles. SCORE changes only the playfield half colors; the ball
 // keeps COLUPF in both halves. P0 has priority over P1 at an overlap.
 const uint8_t pfColor=(registers_[0x0a]&2)?registers_[6+half]:registers_[8];
 uint8_t color=registers_[9];
 if(registers_[0x0a]&4){
   if(pf)color=pfColor;
   else if(bl)color=registers_[8];
   else if(p0||m0)color=registers_[6];
   else if(p1||m1)color=registers_[7];
 } else {
   if(p0||m0)color=registers_[6];
   else if(p1||m1)color=registers_[7];
   else if(pf)color=pfColor;
   else if(bl)color=registers_[8];
 }
 framebuffer_[y*160+x]=(hmoveBlankLine_ && x<8)?0xff000000u:palette(color);
}
void Tia::clockAudio() noexcept {
 // This is the digital chip clock (color clock / 114), independent of the
 // fixed-rate 31,400 Hz PCM host buffer. PAL has a DIFFERENT color-clock
 // frequency and therefore a different waveform clock. No PAL pitch boost.
 if(++audioClock_!=114)return;
 audioClock_=0;
 int mixed=0;
 for(auto& a:audio_){
    const unsigned control=a.control;
    if(control==0 || control==11) a.output=true; // constant-high DAC
    else if(--a.divider==0){
        unsigned period=static_cast<unsigned>(a.frequency)+1;
        // C,D,E are clocked at /3; F uses poly5 transitions to /3.
        if(control>=12 && control<=14)period*=3;
        a.divider=period;
        const bool previous5=(a.poly5&1)!=0;
        const auto tap5=((a.poly5>>0)^(a.poly5>>2))&1;
        a.poly5=static_cast<uint16_t>((a.poly5>>1)|(tap5<<4));
        const bool bit5=(a.poly5&1)!=0;
        a.phase31=(a.phase31+1)%31;
        const bool div31=a.phase31==1 || a.phase31==19;
        const bool gate=((control&2)==0) ||
                        (((control&1)==0) && div31) ||
                        (((control&1)!=0) && bit5) ||
                        (control==15 && bit5!=previous5);
        if(gate){
           if(control==15){
               if(bit5!=previous5 && ++a.phase3==3){a.phase3=0;a.output=!a.output;}
           } else if((control&4) || control==10){
               a.output=!a.output;
           } else if(control==8){
               const unsigned tap=((a.poly9>>0)^(a.poly9>>4))&1;
               a.poly9=static_cast<uint16_t>((a.poly9>>1)|(tap<<8));
               a.output=(a.poly9&1)!=0;
           } else if(control&8){
               if(control&2)a.output=false;
               else a.output=bit5;
           } else {
               const unsigned tap=((a.poly4>>0)^(a.poly4>>1))&1;
               a.poly4=static_cast<uint16_t>((a.poly4>>1)|(tap<<3));
               a.output=(a.poly4&1)!=0;
           }
        }
    }
    mixed+=(a.output?1:-1)*static_cast<int>(a.volume)*950;
 }
 if(dpcMusicEnabled_) {
    // Reserve DAC headroom for two full-volume TIA channels. Earlier DPC
    // gain saturated 16-bit output whenever both TIA voices were loud.
    mixed+=(static_cast<int>(dpcMusicSample_)*2-15)*220;
 }
 currentAudioMix_=static_cast<int16_t>(std::clamp(mixed,-32768,32767));
}
void Tia::emitAudioSample() noexcept {
 // Bresenham-like rational sampling keeps the public PCM rate CONSTANT in
 // both television standards, avoiding the earlier PAL pitch/speed error.
 // Exact nominal color-clock frequencies: 3.579545 MHz and 3.546895 MHz.
 constexpr unsigned ntscHz=3579545, palHz=3546895;
 const unsigned hz=television_==Television::PAL?palHz:ntscHz;
 audioSampleClock_+=kAudioSampleRate;
 if(audioSampleClock_<hz)return;
 audioSampleClock_-=hz;
 // Prevent unbounded buffers in unattended ROM test sweeps.
 if(audioSamples_.size()>=16000)
    audioSamples_.erase(audioSamples_.begin(),audioSamples_.begin()+8000);
 audioSamples_.push_back(currentAudioMix_);
}
void Tia::clock(unsigned n) noexcept {
 while(n--) {
    ++elapsedColorClocks_;
    clockAudio();
    emitAudioSample();
    if(!(registers_[1]&0x80) && paddleChargeClocks_<50000)++paddleChargeClocks_;
    // Placeholder NTSC crop: 40 pre-render scanlines, 192 active.
    if(hclock_>=68 && scanline_>=visibleStartLine_ &&
       scanline_<static_cast<unsigned>(visibleStartLine_)+kVideoHeight) {
        if(frameClearPending_) {
            // A VSYNC falling edge reports the PREVIOUS frame to the frontend.
            // Clear only when the next visible frame begins, not before that
            // frame can possibly have any pixels.
            framebuffer_.fill(0xff000000u);
            frameClearPending_=false;
        }
        drawPixel(hclock_-68,scanline_-visibleStartLine_);
    }
    if(++hclock_==228) {
        hclock_=0;hmoveBlankLine_=false;
        if(++scanline_>=linesPerFrame()){scanline_=0;++frames_;frameEvent_=true;}
    }
    if(input_.ports[0].fire)fireLatch_[0]=false;
    if(input_.ports[1].fire)fireLatch_[1]=false;
 }
}
} // namespace cipher2600
