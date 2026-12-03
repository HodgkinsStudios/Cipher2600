#include "Cipher2600/Hardware.hpp"
#include <algorithm>
#include <array>
#include <cmath>
namespace cipher2600 {
namespace {
// Nominal RGB approximation of the TIA's different NTSC and PAL hue
// encodings. The hue order and PAL gray aliases follow published color
// charts; amplitudes and luminance interpolation are not a calibrated
// composite-video decoder. The caller can install a measured RGB table.
std::array<uint32_t,128> approximatePalette(bool pal) {
    static constexpr double ntscHue[16]={0,60,24,12,0,315,276,250,240,222,210,160,120,98,65,35};
    static constexpr double palHue[16]={0,0,41,76,28,132,349,180,309,208,287,223,267,240,0,0};
    // Chroma still has substantial amplitude at luminance zero; treating
    // the hue as a near-black HSL color made dark blue objects disappear.
    static constexpr double ntscBase[16]={0,.28,.44,.52,.53,.47,.47,.52,.53,.49,.36,.24,.24,.22,.19,.28};
    static constexpr double palBase[16]={0,0,.50,.36,.44,.39,.44,.36,.44,.44,.44,.44,.50,.53,0,0};
    std::array<uint32_t,128> colors{};
    auto quant=[](double v)->uint32_t{return static_cast<uint32_t>(std::clamp(std::lround(v*255.0),0L,255L));};
    for(unsigned hue=0;hue<16;++hue)for(unsigned level=0;level<8;++level){
        const double t=level/7.0;
        const bool gray=hue==0||(pal&&(hue==1||hue>=14));
        if(gray){const uint32_t g=quant(.925*std::pow(t,pal?.91:.78));colors[hue*8+level]=(g<<16)|(g<<8)|g;continue;}
        const double angle=(pal?palHue[hue]:ntscHue[hue])/60.;
        const double x=1-std::fabs(std::fmod(angle,2.)-1.);
        double r=0,g=0,b=0;
        switch(static_cast<int>(angle)){
        case 0:r=1;g=x;break;case 1:r=x;g=1;break;case 2:g=1;b=x;break;
        case 3:g=x;b=1;break;case 4:r=x;b=1;break;default:r=1;b=x;break;
        }
        const double base=(pal?palBase[hue]:ntscBase[hue]);
        const double peak=base+(0.985-base)*std::pow(t,.83);
        const double floor=.69*t;
        const auto ch=[&](double value){return quant(floor+(peak-floor)*value);};
        colors[hue*8+level]=(ch(r)<<16)|(ch(g)<<8)|ch(b);
    }
    return colors;
}
}
void Tia::reset() noexcept {
 registers_.fill(0);for(auto& slot:writePipeline_)slot.count=0;pendingWrites_=0;videoBlank_=false;framebuffer_.fill(0xff000000u);input_={};
 workingVideo_.fill(0xff000000u);completedVideo_.fill(0xff000000u);
 previousVideoHeight_=0;visibleRows_=0;completedVideoHeight_=television_==Television::NTSC?kVideoHeight:228;
 scanline_=hclock_=0;rsyncTail_=false;rsyncDelta_=0;visibleStartLine_=40;awaitVisibleStart_=false;paddleCharge_.fill(0);keypadRows_=0xff;analogConnected_=keypadConnected_=lightGunConnected_=false;opticalLowUntil_.fill(0);frames_=0;elapsedColorClocks_=0;wsync_=frameEvent_=frameClearPending_=false;hmoveBlankLine_=false;hmoveTrigger_=hmoveStep_=hmoveMask_=0;playfieldPixel_=playfieldReflected_=false;
 oldGraphics_[0]=oldGraphics_[1]=oldBall_=0;
 audio_={};audioSampleClock_=0;currentAudioMix_=0;audioSamples_.clear();
 fireLatch_[0]=fireLatch_[1]=true;
 objects_={};
 for(unsigned p=0;p<2;++p)objects_[p].pendingPlayer=0;
 for(unsigned i=2;i<5;++i)objects_[i].pendingPulse=0;
 std::fill(std::begin(collision_),std::end(collision_),0);
}
size_t Tia::copyPersistenceFrame(uint32_t* output,size_t capacity,unsigned weight) const noexcept {
    const size_t count=static_cast<size_t>(completedVideoHeight_)*kVideoWidth;
    if(!output||capacity<count||weight>100)return 0;
    if(!weight||!previousVideoHeight_||previousVideoHeight_!=completedVideoHeight_){
        std::copy_n(completedVideo_.begin(),count,output);return count;
    }
    for(size_t i=0;i<count;++i){
        const uint32_t current=completedVideo_[i],previous=previousVideo_[i];
        if(current==previous){output[i]=current;continue;}
        uint32_t pixel=0xff000000u;
        for(unsigned shift=0;shift<24;shift+=8){
            const unsigned a=(current>>shift)&255u,b=(previous>>shift)&255u;
            pixel|=((a*(100-weight)+b*weight+50)/100)<<shift;
        }
        output[i]=pixel;
    }
    return count;
}
uint32_t Tia::palette(uint8_t v) const noexcept {
    const unsigned index=(v&0xfe)>>1;
    if(referencePaletteEnabled_)return 0xff000000u | (referencePalette_[index]&0x00ffffffu);
    if(television_==Television::SECAM){
        // SECAM maps the three luminance bits directly to B,R,G.
        static constexpr uint32_t colors[8]={0x000000,0x0000ff,0xff0000,0xff00ff,0x00ff00,0x00ffff,0xffff00,0xffffff};
        return 0xff000000u | colors[index&7];
    }
    static const auto ntsc=approximatePalette(false);
    static const auto pal=approximatePalette(true);
    const auto& table=television_==Television::PAL?pal:ntsc;
    return 0xff000000u | table[index];
}
uint8_t Tia::readRegister(uint16_t a) const noexcept {
 switch(a&0x0f) {
 case 0:case 1:case 2:case 3:case 4:case 5:case 6:case 7:return static_cast<uint8_t>(collision_[a&7]&0xc0);
 case 8:case 9:case 10:case 11: {
    const unsigned i=(a&15)-8;
    return paddleCharge_[i]>=kChargeFull?0x80:0;
 }
 case 12:case 13:{unsigned port=(a&15)-12;return ((registers_[1]&0x40)?fireLatch_[port]:fireHigh(port))?0x80:0;}
 default:return 0;
 }
}
bool Tia::keypadColumnLow(unsigned port,unsigned column) const noexcept {
    const auto& keypad=input_.keypads[port];
    if(!keypad.connected)return false;
    const unsigned shift=port==0?4:0;
    // A pressed switch connects one of four active-low RIOT row pins to a column.
    for(unsigned row=0;row<4;++row)
        if(!(keypadRows_&(1u<<(shift+row)))&&(keypad.keys&(1u<<(3*row+column))))return true;
    return false;
}
bool Tia::fireHigh(unsigned port) const noexcept {
    if(input_.lightGuns[port].connected)return elapsedColorClocks_>=opticalLowUntil_[port];
    return input_.keypads[port].connected?!keypadColumnLow(port,2):!input_.ports[port].fire;
}
void Tia::refreshFireLatch() noexcept {
    for(unsigned port=0;port<2;++port)
        if(!(registers_[1]&0x40))fireLatch_[port]=true;
        else if(!fireHigh(port))fireLatch_[port]=false;
}
void Tia::setInput(const InputState& input) noexcept {
    setInput(input,keypadRows_);
}
void Tia::setInput(const InputState& input,uint8_t rows) noexcept {
    for(unsigned p=0;p<2;++p)if(!input.lightGuns[p].connected||!input_.lightGuns[p].connected)opticalLowUntil_[p]=0;
    input_=input;keypadRows_=rows;
    lightGunConnected_=input_.lightGuns[0].connected||input_.lightGuns[1].connected;
    keypadConnected_=input_.keypads[0].connected||input_.keypads[1].connected;
    analogConnected_=keypadConnected_||input_.boosters[0].connected||input_.boosters[1].connected||std::any_of(input_.paddles.begin(),input_.paddles.end(),[](const auto& p){return p.connected;});
    refreshFireLatch();
    for(unsigned i=0;i<4;++i)if(input_.keypads[i/2].connected&&keypadColumnLow(i/2,i%2))paddleCharge_[i]=0;
}
void Tia::setKeypadRows(uint8_t rows) noexcept {
    keypadRows_=rows;if(!keypadConnected_)return;refreshFireLatch();
    for(unsigned i=0;i<4;++i)if(input_.keypads[i/2].connected&&keypadColumnLow(i/2,i%2))paddleCharge_[i]=0;
}
void Tia::advanceAnalog(unsigned clocks) noexcept {
    if(!analogConnected_ || (registers_[1]&0x80))return; // capacitors are held at ground
    for(unsigned i=0;i<4;++i){
        if(paddleCharge_[i]>=kChargeFull)continue;
        unsigned duration=0;
        if(input_.keypads[i/2].connected){
            if(keypadColumnLow(i/2,i%2)){paddleCharge_[i]=0;continue;}
            duration=410; // nominal 4.7 kOhm column pull-up, not a measured board threshold
        } else if(input_.boosters[i/2].connected){
            // Pin 9 (even INPT) is the thumb button, pin 5 (odd) the front trigger.
            // Press connects +5V via the console series resistor; release is open.
            // Reuse the existing nominal zero-pot RC threshold, not instant logic.
            const auto& grip=input_.boosters[i/2];
            if(i%2?grip.trigger:grip.thumb)duration=156;
        } else if(input_.paddles[i].connected){
            // 1 MOhm pot + 1.8 kOhm series resistor; nominal max 380 NTSC lines.
            duration=156u+(static_cast<unsigned>(input_.paddles[i].position)*86484u+127u)/255u;
        }
        if(!duration)continue; // an open input cannot charge a dumped capacitor
        if(television_!=Television::NTSC)duration=static_cast<unsigned>((uint64_t(duration)*3546895+1789772)/3579545);
        const uint64_t rate=(kChargeFull+duration-1)/duration;
        paddleCharge_[i]=std::min(kChargeFull,paddleCharge_[i]+rate*std::min(clocks,duration));
    }
}
void Tia::centerMissile(unsigned player) noexcept {
    const unsigned size=registers_[4+player]&7;
    // Center relative to the first copy of a normal/double/quad player.
    const int center=size==5?8:size==7?16:4;
    objects_[player+2].phase=(objects_[player].phase+160-center)%160;
}
void Tia::queueWrite(unsigned reg,uint8_t val,unsigned delay) noexcept {
 auto& slot=writePipeline_[(elapsedColorClocks_+delay)%writePipeline_.size()];
 // The CPU can issue at most one write per three clocks. For direct host
 // register setup, coalesce a repeated strobe only if the same slot is full.
 if(slot.count==slot.writes.size()){
    for(unsigned i=slot.count;i>0;--i)if(slot.writes[i-1].reg==reg){slot.writes[i-1].value=val;return;}
    return;
 }
 slot.writes[slot.count++]={static_cast<uint8_t>(reg),val};++pendingWrites_;
}
void Tia::clockWrites() noexcept {
 if(!pendingWrites_)return;
 auto& slot=writePipeline_[elapsedColorClocks_%writePipeline_.size()];
 for(unsigned i=0;i<slot.count;++i){const auto w=slot.writes[i];if(w.reg==1)applyVideoBlank((w.value&2)!=0);else applyWrite(w.reg,w.value);}
 pendingWrites_-=slot.count;slot.count=0;
}
void Tia::applyVideoBlank(bool blank) noexcept {
 if(videoBlank_ && !blank && awaitVisibleStart_){visibleStartLine_=scanline_;awaitVisibleStart_=false;}
 videoBlank_=blank;
}
void Tia::writeRegister(uint16_t addr,uint8_t val) noexcept {
 const unsigned r=addr&0x3f;
 if(r>0x2c)return;
 // The VBLANK input latch and capacitor dump act directly; the video
 // blanking gate has its own one-clock propagation delay.
 if(r==1){registers_[1]=val;if(val&0x80)paddleCharge_.fill(0);refreshFireLatch();queueWrite(r,val,1);return;}
 if((r>=0x0d&&r<=0x0f)||(r>=0x20&&r<=0x24)||r==0x2b){queueWrite(r,val,2);return;}
 if(r==0x0b||r==0x0c||(r>=0x1b&&r<=0x1f)){queueWrite(r,val,1);return;}
 applyWrite(r,val);
}
namespace {
bool copyEnabled(unsigned offset,unsigned nu) noexcept {
    return offset==0||(offset==16&&(nu==1||nu==3))||
           (offset==32&&(nu==2||nu==3||nu==6))||(offset==64&&(nu==4||nu==6));
}
}
void Tia::applyWrite(unsigned r,uint8_t val) noexcept {
 if(r==4||r==5){
    // The copy decode circuit uses live NUSIZ inputs. A change directly
    // after decode can select or suppress a copy before its output gate.
    // Once the initial decode interval has passed the current copy survives.
    const unsigned p=r-4,oldMode=registers_[r]&7,newMode=val&7;
    auto& o=objects_[p];
    const bool oldWide=oldMode==5||oldMode==7,newWide=newMode==5||newMode==7;
    if(oldMode!=newMode){
        const unsigned lastCopy=(o.phase+5)%160;
        if(o.pendingPlayer<0&&o.bit>=8&&copyEnabled(lastCopy,newMode)&&!copyEnabled(lastCopy,oldMode)){
            o.pendingCopy=lastCopy;o.pendingPlayer=newWide?6:5;
        } else if(o.pendingPlayer>=static_cast<int>(oldWide?5:4)&&!copyEnabled(o.pendingCopy,newMode)){
            o.pendingPlayer=-1;
        } else if(o.pendingPlayer>=static_cast<int>(oldWide?4:3)&&oldWide!=newWide){
            o.pendingPlayer+=newWide?1:-1;
        }
    }
 }
 // TIA GRP writes capture the OTHER player's previous graphic; GRP1 also
 // captures ENABL, enabling two-scanline sprite kernels via VDEL registers.
 if(r==0x1b)oldGraphics_[1]=registers_[0x1c];
 if(r==0x1c){oldGraphics_[0]=registers_[0x1b];oldBall_=registers_[0x1f];}
 bool oldSync=(registers_[0]&2)!=0;
 registers_[r]=val;
 if(r>=0x15 && r<=0x1a){
     const unsigned channel=(r-0x15)&1;
     if(r<=0x16)audio_[channel].control=val&15;
     else if(r<=0x18)audio_[channel].frequency=val&31;
     else audio_[channel].volume=val&15;
     // AUDV changes the DAC immediately, not at the next divider tick.
     updateAudioMix();
 }
 if(r==0x02)wsync_=true;
 // RSYNC forces the horizontal counter into its final three clocks. The
 // old beam position survives through that short tail; no phantom pixels
 // are drawn at the right edge and WSYNC releases at the next line wrap.
 if(r==0x03){
    const unsigned oldBeam=beamClock();
    const unsigned x=oldBeam>68?std::min(oldBeam-68,160u):0;
    if(scanline_>=visibleStartLine_&&scanline_-visibleStartLine_<kMaxVideoHeight){
        const unsigned y=scanline_-visibleStartLine_;
        std::fill_n(workingVideo_.begin()+y*kVideoWidth+x,kVideoWidth-x,0xff000000u);
        if(y<kVideoHeight)std::fill_n(framebuffer_.begin()+y*kVideoWidth+x,kVideoWidth-x,0xff000000u);
    }
    rsyncDelta_=225-static_cast<int>(oldBeam);rsyncTail_=true;hclock_=225;
 }
 if(r==0x00 && oldSync && !(val&2)) {
    // CPU software marks a new frame by releasing VSYNC.
    frameEvent_=true;
    // Keep exactly one preceding raw completed frame. No recursive blend,
    // and never use an unfinished raster or a timebox as a frame boundary.
    previousVideoHeight_=frames_?completedVideoHeight_:0;
    if(previousVideoHeight_)std::copy_n(completedVideo_.begin(),previousVideoHeight_*kVideoWidth,previousVideo_.begin());
    if(visibleRows_){
        completedVideoHeight_=visibleRows_;
        std::copy_n(workingVideo_.begin(),visibleRows_*kVideoWidth,completedVideo_.begin());
    } else {
        completedVideoHeight_=television_==Television::NTSC?kVideoHeight:228;
        completedVideo_.fill(0xff000000u);
    }
    visibleRows_=0;
    scanline_=0; ++frames_;
    visibleStartLine_=40;awaitVisibleStart_=true;
    // VSYNC is vertical only; never warp the horizontal beam position.
    frameClearPending_=true;
 }
 if(r>=0x10&&r<=0x14){
    // RESP0/RESP1/RESM0/RESM1/RESBL: coarse beam-relative placement.
    const unsigned i=r-0x10;
    // Ordinary HBLANK resets land at the left-edge reset decode, not at
    // a beam-relative wrapped coordinate. Visible resets have a pipeline delay.
    const unsigned size=i<2?(registers_[4+i]&7):0;
    const bool wide=size==5||size==7;
    const unsigned latency=i<2?5:4;
    auto& o=objects_[i];
    const bool blank=beamClock()<(hmoveBlankLine_?76:68);
    const bool lateBlank=blank&&beamClock()>=73;
    const unsigned resetPhase=blank?(i<2?3:2)+(lateBlank?1:0):latency;
    o.phase=160-resetPhase;
    if(i<2){
        // RESP resets the position counter, not the copy decoder. If a copy
        // has already decoded but not reached its output gate, retime that
        // pending copy to the new counter. In blank, retain the existing
        // nominal left-edge startup decode approximation.
        if(blank||o.pendingPlayer>=0){if(blank)o.pendingCopy=0;o.pendingPlayer=static_cast<int>(resetPhase)+(wide?1:0);o.bit=8;}
    } else {
        // Ball RESBL triggers the pulse latch itself. RESM only resets
        // the counter, but can retime an already-decoded missile pulse.
        // The in-progress width-dependent reset cases remain approximate.
        if(i==4||blank||o.pendingPulse>=0)o.pendingPulse=static_cast<int>(resetPhase);
    }
    if(i<2 && (registers_[0x28+i]&2))centerMissile(i);
 }
 if(r==0x2a) {
    // The SEC latch receives HMOVE six color clocks after the bus strobe.
    // The following motion clocks are decoded from the horizontal counter.
    hmoveTrigger_=7; // current clock counts as the first countdown tick
 }
 if(r==0x2b) for(unsigned i=0;i<5;++i) registers_[0x20+i]=0;
 if((r==0x28 || r==0x29) && (val&2))
    centerMissile(r-0x28);
 if((r==4||r==5)&&(registers_[0x28+(r-4)]&2))centerMissile(r-4);
 // Missile lock remains a counter-phase approximation; locked missiles cannot draw.
 if(r==0x2c)std::fill(std::begin(collision_),std::end(collision_),0);
}
void Tia::clockMotion() noexcept {
    if(hmoveTrigger_&&!--hmoveTrigger_){
        if(beamClock()<68)hmoveBlankLine_=true;
        hmoveStep_=0;hmoveMask_=31;
    }
    if(!hmoveMask_||(hclock_&3))return;
    // The comparator stops each object's extra clock independently. Motion
    // registers are sampled here rather than snapshotted at HMOVE strobe.
    const bool blank=beamClock()<(hmoveBlankLine_?76:68);
    for(unsigned i=0;i<5;++i)if(hmoveMask_&(1u<<i)){
        const unsigned target=(registers_[0x20+i]>>4)^8;
        if(hmoveStep_==target)hmoveMask_&=~(1u<<i);
        else if(blank)clockObject(i); // consume a position AND serialization clock
    }
    // Active-display extra-clock race behavior is revision dependent and
    // remains unmodeled; don't invent an instantaneous coordinate shift.
    if(++hmoveStep_==16)hmoveMask_=0;
    for(unsigned p=0;p<2;++p)if(registers_[0x28+p]&2)centerMissile(p);
}
bool Tia::clockObject(unsigned i) noexcept {
    auto& o=objects_[i];
    const unsigned port=i&1;
    const unsigned nu=registers_[4+port]&7;
    const unsigned phase=o.phase;
    if(++o.phase==160)o.phase=0;
    if(i<2){
        // The copy decoder fires six clocks before the first normal-width
        // output. Keep that event latched even if RESP changes the counter
        // in between decode and visible serialization.
        if(o.pendingPlayer>=0){
            if(o.pendingPlayer==0){o.bit=0;o.subclock=0;o.pendingPlayer=-1;}
            else --o.pendingPlayer;
        }
        bool out=false;
        const unsigned width=nu==5?2:nu==7?4:1;
        if(o.bit<8){
            const unsigned bit=(registers_[0x0b+i]&8)?o.bit:7-o.bit;
            const uint8_t grp=(registers_[0x25+i]&1)?oldGraphics_[i]:registers_[0x1b+i];
            out=(grp>>bit)&1;
            if(++o.subclock>=width){o.subclock=0;++o.bit;}
        }
        const unsigned copy=(phase+6)%160;
        if(copyEnabled(copy,nu)){
            o.pendingPlayer=width==1?5:6;
            o.pendingCopy=copy;
            o.bit=8;
        }
        return out;
    }
    if(o.pendingPulse>=0){
        if(o.pendingPulse==0){o.age=0;o.pendingPulse=-1;}
        else --o.pendingPulse;
    }
    const unsigned nextCopy=(phase+5)%160;
    const bool decode=i==4?nextCopy==0:copyEnabled(nextCopy,nu)&&!(registers_[0x28+port]&2);
    if(decode)o.pendingPulse=4;
    const unsigned width=1u<<((registers_[i==4?0x0a:4+port]>>4)&3);
    const bool active=o.age<width;
    if(o.age<8)++o.age;
    if(i==4)return active&&(((registers_[0x27]&1)?oldBall_:registers_[0x1f])&2);
    return active&&(registers_[0x1d+port]&2)&&!(registers_[0x28+port]&2);
}
void Tia::observeLight(unsigned x,unsigned y,uint8_t color) noexcept {
    // Nominal, explicitly uncalibrated optical model: a small aperture and
    // finite comparator pulse. The beam must actually emit sufficient light;
    // this never inspects game memory, target objects or past framebuffers.
    // Use console color codes, not the user's presentation palette.
    const unsigned lum=(color>>1)&7;
    static constexpr unsigned secamLuma[8]={0,29,77,106,150,179,227,255};
    if(television_==Television::SECAM ? secamLuma[lum]<128 : lum<4)return;
    for(unsigned port=0;port<2;++port){
        const auto& gun=input_.lightGuns[port];
        if(!gun.connected||gun.x<0||gun.x>=kVideoWidth||gun.y<0||gun.y>=kMaxVideoHeight)continue;
        const int dx=int(x)-gun.x,dy=int(y)-gun.y;
        if(dx < -6 || dx > 6 || dy < -4 || dy > 4)continue;
        opticalLowUntil_[port]=elapsedColorClocks_+24;
        if(registers_[1]&0x40)fireLatch_[port]=false;
    }
}
void Tia::drawPixel(unsigned x,unsigned y) noexcept {
 if(x>=160)return;
 const bool visible=y<kMaxVideoHeight;
 auto storePixel=[&](uint32_t color){
    if(!visible)return;
    workingVideo_[y*kVideoWidth+x]=color;
    if(y<kVideoHeight)framebuffer_[y*kVideoWidth+x]=color;
 };
 unsigned half=x/80;
 // The playfield serial output updates once per four color clocks;
 // changing PFx partway through a four-clock cell cannot truncate it.
 if(x==0||x==79)playfieldReflected_=(registers_[0x0a]&1)!=0;
 if((x&3)==0){
    unsigned playBit=(x/4)%20;
    if(half && playfieldReflected_)playBit=19-playBit;
    if(playBit<4)playfieldPixel_=(registers_[0x0d]>>(4+playBit))&1;
    else if(playBit<12)playfieldPixel_=(registers_[0x0e]>>(11-playBit))&1;
    else playfieldPixel_=(registers_[0x0f]>>(playBit-12))&1;
 }
 // Position and serial counters run even when vertical blank masks output.
 if(hmoveBlankLine_&&x<8){storePixel(0xff000000u);return;}
 const bool p0=clockObject(0),p1=clockObject(1),m0=clockObject(2),m1=clockObject(3),bl=clockObject(4);
 if((registers_[0]&2)||videoBlank_) {storePixel(0xff000000u);return;}
 if(visible)visibleRows_=std::max(visibleRows_,y+1);
 const bool pf=playfieldPixel_;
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
 if(!visible)return; // collisions are independent of presentation crop
 // PFP (CTRLPF bit 2) moves the playfield and ball IN FRONT of
 // players/missiles. SCORE changes only the playfield half colors; the ball
 // keeps COLUPF in both halves. P0 has priority over P1 at an overlap.
 const bool score=(registers_[0x0a]&6)==2;
 const uint8_t pfColor=score?registers_[6+half]:registers_[8];
 uint8_t color=registers_[9];
 if(registers_[0x0a]&4){
   if(bl)color=registers_[8];
   else if(pf)color=pfColor;
   else if(p0||m0)color=registers_[6];
   else if(p1||m1)color=registers_[7];
 } else if(score){
   // SCORE routes PF through the player colors. On the left it shares
   // P0/M0 priority; on the right it shares P1/M1 priority. In either
   // half it masks the ball and a lower-priority opposing player.
   if(p0||m0)color=registers_[6];
   else if(pf)color=pfColor;
   else if(p1||m1)color=registers_[7];
   else if(bl)color=registers_[8];
 } else {
   if(p0||m0)color=registers_[6];
   else if(p1||m1)color=registers_[7];
   else if(pf||bl)color=registers_[8];
 }
 if(lightGunConnected_)observeLight(x,y,color);
 storePixel(palette(color));
}
// Derived from the TIA's documented C0..C8 feedback network; two portions
// of a single shift chain are retained even across changes of AUDC. See
// docs/LOCAL_ACCURACY_CONTINUATION.md for schematic-analysis references.
void Tia::AudioChannel::prepare() noexcept {
    dividerMatch=divider==frequency;
    const unsigned low=control&3,high=control>>2;
    const bool n4=(noise&16)!=0,p3=(pulse&8)!=0;
    noiseFeedback=control==0 || (n4!=(low?(noise&4)!=0:p3)) ||
                  (noise==0&&(low||pulse==0));
    pulseClock=low<2 || (low==2&&(noise==8||noise==24)) || (low==3&&n4);
    switch(high){
    case 0:pulseFeedback=control==0 || ((pulse&4)!=0)!=p3 || pulse==0;break;
    case 1:pulseFeedback=(pulse&1)==0;break;
    case 2:pulseFeedback=n4;break;
    default:pulseFeedback=(pulse&4)==0||(pulse&7)==5;break;
    }
}
void Tia::AudioChannel::advance() noexcept {
    // AUDF is a five-bit equality comparator, not a reload countdown.
    // A write below the current count waits for the modulo-32 wrap.
    if(!dividerMatch){divider=(divider+1)&31;return;}
    divider=0;
    noise=static_cast<uint8_t>(((noise<<1)&31)|noiseFeedback);
    if(pulseClock)pulse=static_cast<uint8_t>(((pulse<<1)&15)|pulseFeedback);
}
void Tia::clockAudio() noexcept {
    // Two decoded clocks per horizontal line, spaced 112/116 color clocks.
    // Sample comparator and feedback before the output phase. RSYNC now
    // also rephases the sound clock. This models digital phase sampling,
    // not the individual NMOS gate propagation delays.
    if(hclock_==9||hclock_==81){for(auto& a:audio_)a.prepare();}
    else if(hclock_==37||hclock_==149){for(auto& a:audio_)a.advance();updateAudioMix();}
}
void Tia::updateAudioMix() noexcept {
 // Only the TIA's two DACs are connected to the console audio output.
 // DPC music is read by the CPU and played through AUDV, not mixed here.
 int mixed=0;
 for(unsigned i=0;i<2;++i)if(audioMask_&(1u<<i)){const auto& a=audio_[i];mixed+=((a.pulse&8)?1:-1)*static_cast<int>(a.volume)*950;}
 currentAudioMix_=static_cast<int16_t>(std::clamp(mixed,-32768,32767));
}
void Tia::emitAudioSample() noexcept {
 // Bresenham-like rational sampling keeps the public PCM rate CONSTANT in
 // both television standards, avoiding the earlier PAL pitch/speed error.
 // Exact nominal color-clock frequencies: 3.579545 MHz and 3.546895 MHz.
 constexpr unsigned ntscHz=3579545, palHz=3546895;
 const unsigned hz=television_==Television::NTSC?ntscHz:palHz;
 audioSampleClock_+=kAudioSampleRate;
 if(audioSampleClock_<hz)return;
 audioSampleClock_-=hz;
 // Prevent unbounded buffers in unattended ROM test sweeps.
 if(audioSamples_.size()>=16000)
    audioSamples_.erase(audioSamples_.begin(),audioSamples_.begin()+8000);
 audioSamples_.push_back(currentAudioMix_);
}
void Tia::clock(unsigned n) noexcept {
 advanceAnalog(n);
 while(n--) {
    clockWrites();
    ++elapsedColorClocks_;
    clockAudio();
    clockMotion();
    emitAudioSample();
    // Capture the software-visible region independently of the legacy crop.
    const unsigned beam=beamClock();
    if(beam>=68 && beam<228) {
        const bool visible=scanline_>=visibleStartLine_ && scanline_<static_cast<unsigned>(visibleStartLine_)+kMaxVideoHeight;
        if(visible && frameClearPending_) {
            // A VSYNC falling edge reports the PREVIOUS frame to the frontend.
            // Clear only when the next visible frame begins, not before that
            // frame can possibly have any pixels.
            framebuffer_.fill(0xff000000u);workingVideo_.fill(0xff000000u);
            frameClearPending_=false;
        }
        drawPixel(beam-68,visible?scanline_-visibleStartLine_:kMaxVideoHeight);
    }
    if(++hclock_==228) {
        hclock_=0;rsyncTail_=false;rsyncDelta_=0;hmoveBlankLine_=false;wsync_=false;
        // Vertical timing belongs to the software, not a nominal TV standard.
        if(scanline_!=0xffff)++scanline_;
    }
 }
}
} // namespace cipher2600
