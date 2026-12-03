#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include "Cipher2600/CAPI.h"

namespace cipher2600 {
constexpr int kVideoWidth=160, kVideoHeight=192, kMaxVideoHeight=312;
struct JoystickState { bool up=false, down=false, left=false, right=false, fire=false; };
struct ConsoleState { bool select=false, reset=false, color=true, p0Expert=false, p1Expert=false; };
struct PaddleState { bool connected=false; uint8_t position=128; bool fire=false; };
struct DrivingState { bool connected=false; uint8_t position=0; bool fire=false; };
struct KeypadState { bool connected=false; uint16_t keys=0; }; // row-major 12-bit matrix
struct BoosterGripState { bool connected=false, trigger=false, thumb=false; };
// XG-1: active-high trigger on pin 1; active-low optical output on pin 6.
// Aim in software-visible raster coordinates; (-1,-1) means off-screen.
struct LightGunState { bool connected=false; int16_t x=-1,y=-1; bool trigger=false; };
struct InputState {
    std::array<JoystickState,2> ports{};
    ConsoleState console{};
    std::array<PaddleState,4> paddles{}; // INPT0..INPT3, two per controller connector
    std::array<DrivingState,2> driving{}; // one rotary encoder per connector
    std::array<KeypadState,2> keypads{}; // keyboard, touch pad, kid controller
    std::array<BoosterGripState,2> boosters{}; // DE-9 pins 5 (front), 9 (top)
    std::array<LightGunState,2> lightGuns{};
};
class MemoryBus;

// Atari 6507: NMOS 6502 instruction set, 13 externally driven address pins.
// Implements NMOS 6502-compatible opcodes and stable unofficial groups; timing is evolving.
class CIPHER2600_API Cpu6507 {
public:
    void reset(MemoryBus& bus) noexcept;
    unsigned step(MemoryBus& bus) noexcept;
    uint16_t programCounter() const noexcept {return pc_;}
    uint64_t executedCycles() const noexcept {return cycles_;}
    uint8_t a() const noexcept{return a_;} uint8_t x() const noexcept{return x_;}
    uint8_t y() const noexcept{return y_;} uint8_t sp() const noexcept{return sp_;}
    uint8_t status() const noexcept{return p_;}
    bool jammed() const noexcept{return jammed_;}
private:
    friend class Core;
    uint16_t pc_=0;
    uint8_t a_=0,x_=0,y_=0,sp_=0xfd,p_=0x24;
    uint64_t cycles_=0;
    bool jammed_=false;
    uint8_t fetch(MemoryBus&) noexcept;
    uint16_t fetch16(MemoryBus&) noexcept;
    void push(MemoryBus&,uint8_t) noexcept;
    uint8_t pop(MemoryBus&) noexcept;
    void nz(uint8_t) noexcept;
    void adc(uint8_t) noexcept;
    void sbc(uint8_t) noexcept;
};

class CIPHER2600_API Tia {
public:
    enum class Television {NTSC,PAL,SECAM};
    void setAudioMask(unsigned mask) noexcept {audioMask_=mask&3u;updateAudioMix();}
    unsigned audioMask()const noexcept{return audioMask_;}
    void setTelevision(Television standard) noexcept {
        // Host region switches must not reinterpret the already accumulated
        // fraction of a PCM sample using the new oscillator frequency.
        const unsigned oldHz=television_==Television::NTSC?3579545u:3546895u;
        const unsigned newHz=standard==Television::NTSC?3579545u:3546895u;
        if(oldHz!=newHz)audioSampleClock_=static_cast<unsigned>(uint64_t(audioSampleClock_)*newHz/oldHz);
        television_=standard;
    }
    Television television() const noexcept{return television_;}
    unsigned linesPerFrame() const noexcept{return television_==Television::NTSC?262u:312u;}
    // Mono 31.4 kHz signed PCM, produced entirely within the portable core.
    static constexpr unsigned kAudioSampleRate=31400;
    std::vector<int16_t> takeAudio() noexcept {std::vector<int16_t> out;out.swap(audioSamples_);return out;}
    const std::vector<int16_t>& pendingAudio() const noexcept{return audioSamples_;}
    bool audioOutput(unsigned channel) const noexcept{return channel<2 && (audio_[channel].pulse&8)!=0;}
    uint8_t graphicsRegister(unsigned player) const noexcept{return player<2?registers_[0x1b+player]:0;}

    void reset() noexcept;
    uint8_t readRegister(uint16_t address) const noexcept;
    void writeRegister(uint16_t address,uint8_t value) noexcept;
    void clock(unsigned colorClocks) noexcept;
    void setInput(const InputState& input) noexcept;
    void setKeypadRows(uint8_t rows) noexcept;
    void setInput(const InputState& input,uint8_t rows) noexcept;
    // Retained for source compatibility: DPC has no direct audio connection.
    void setDpcMusicSample(uint8_t,bool) noexcept {}
    const std::array<uint32_t,kVideoWidth*kVideoHeight>& framebuffer() const noexcept{return framebuffer_;}
    // Extended presentation captures software-visible rows, including PAL
    // frames taller than the fixed legacy 192-row C ABI. Published on VSYNC.
    const std::array<uint32_t,kVideoWidth*kMaxVideoHeight>& extendedFramebuffer() const noexcept{return completedVideo_;}
    unsigned videoHeight() const noexcept{return completedVideoHeight_;}
    // Presentation-only blend of the last two software-completed frames.
    // Raw video and collision/timing behavior are unchanged. Weight 0..100
    // is the percentage of the previous frame; invalid capacity returns 0.
    size_t copyPersistenceFrame(uint32_t* output,size_t capacity,unsigned weight) const noexcept;
    uint16_t scanline() const noexcept{return scanline_;}
    uint16_t colorClock() const noexcept{return hclock_;}
    uint64_t completedFrames() const noexcept{return frames_;}
    uint64_t elapsedColorClocks() const noexcept{return elapsedColorClocks_;}
    // Optional user-supplied 128-color RGB lookup; useful when comparing
    // screenshots against Stella with the identical external palette file.
    void setReferencePalette(const std::array<uint32_t,128>& rgb) noexcept {referencePalette_=rgb;referencePaletteEnabled_=true;}
    void clearReferencePalette() noexcept {referencePaletteEnabled_=false;}
    bool hasReferencePalette() const noexcept{return referencePaletteEnabled_;}
    bool wsync() const noexcept{return wsync_;}
    void clearWsync() noexcept {wsync_=false;}
    bool takeFrameEvent() noexcept {bool event=frameEvent_;frameEvent_=false;return event;}
private:
    std::array<uint8_t,64> registers_{};
    // Short color-clock pipeline for the TIA's delayed write strobes.
    struct PendingWrite {uint8_t reg=0,value=0;};
    struct WriteSlot {std::array<PendingWrite,64> writes{}; unsigned count=0;};
    std::array<WriteSlot,3> writePipeline_{};
    unsigned pendingWrites_=0;
    bool videoBlank_=false;
    void queueWrite(unsigned reg,uint8_t value,unsigned delay) noexcept;
    void applyWrite(unsigned reg,uint8_t value) noexcept;
    void applyVideoBlank(bool blank) noexcept;
    void clockWrites() noexcept;
    std::array<uint32_t,128> referencePalette_{};
    bool referencePaletteEnabled_=false;
    std::array<uint32_t,kVideoWidth*kVideoHeight> framebuffer_{};
    std::array<uint32_t,kVideoWidth*kMaxVideoHeight> workingVideo_{},completedVideo_{};
    std::array<uint32_t,kVideoWidth*kMaxVideoHeight> previousVideo_{};
    unsigned visibleRows_=0,completedVideoHeight_=kVideoHeight,previousVideoHeight_=0;
    InputState input_{};
    uint16_t scanline_=0,hclock_=0;
    bool rsyncTail_=false;
    int rsyncDelta_=0; // preserve physical beam position through the three-clock reset tail
    unsigned beamClock() const noexcept {return rsyncTail_?static_cast<unsigned>(static_cast<int>(hclock_)-rsyncDelta_):hclock_;}
    // The visible window follows the game's VBLANK release, not a fixed
    // count of scanlines since the VSYNC edge. Defaults retain stand-alone
    // TIA test behavior until software drives a frame.
    uint16_t visibleStartLine_=40;
    bool awaitVisibleStart_=false;
    uint64_t frames_=0,elapsedColorClocks_=0;
    bool wsync_=false,frameEvent_=false,frameClearPending_=false,fireLatch_[2]={true,true};
    // Independent normalized capacitor charge, preserving history when pots move.
    static constexpr uint64_t kChargeFull=1ull<<48;
    std::array<uint64_t,4> paddleCharge_{};
    uint8_t keypadRows_=0xff;
    bool analogConnected_=false,keypadConnected_=false,lightGunConnected_=false;
    std::array<uint64_t,2> opticalLowUntil_{};
    void observeLight(unsigned x,unsigned y,uint8_t color) noexcept;
    bool keypadColumnLow(unsigned port,unsigned column) const noexcept;
    bool fireHigh(unsigned port) const noexcept;
    void refreshFireLatch() noexcept;
    void advanceAnalog(unsigned clocks) noexcept;
    bool hmoveBlankLine_=false;
    unsigned hmoveTrigger_=0,hmoveStep_=0,hmoveMask_=0;
    void clockMotion() noexcept;
    bool playfieldPixel_=false,playfieldReflected_=false;
    void centerMissile(unsigned player) noexcept;
    struct VideoObject {
        unsigned phase=0; // 160-clock horizontal position counter
        unsigned bit=8,subclock=0; // player serializer, independent of reset counter
        unsigned age=8; // missile/ball pulse counter
        int pendingPlayer=-1; // decoded copy waiting for its first visible clock
        unsigned pendingCopy=0;
        int pendingPulse=-1; // missile/ball decode-to-output pipeline
    };
    std::array<VideoObject,5> objects_{}; // P0, P1, M0, M1, ball
    bool clockObject(unsigned i) noexcept;
    Television television_=Television::NTSC;
    uint8_t oldGraphics_[2]={0,0},oldBall_=0;
    struct AudioChannel {
        uint8_t control=0,frequency=0,volume=0;
        uint8_t divider=0,noise=31,pulse=15; // C0..C4 and C5..C8
        bool dividerMatch=false,noiseFeedback=false,pulseFeedback=false,pulseClock=false;
        void prepare() noexcept;
        void advance() noexcept;
    };
    std::array<AudioChannel,2> audio_{};
    unsigned audioSampleClock_=0;
    unsigned audioMask_=3; // host output mask, never alters channel clocks
    int16_t currentAudioMix_=0; // chip DAC level, sampled at constant host PCM rate
    std::vector<int16_t> audioSamples_;
    void updateAudioMix() noexcept;
    void clockAudio() noexcept;
    void emitAudioSample() noexcept;
    uint16_t collision_[8]{};
    uint32_t palette(uint8_t value) const noexcept;
    void drawPixel(unsigned x,unsigned y) noexcept;
};

// Kid Vid connector transport for externally decoded digital tape captures.
// No title recognition, prerecorded game scripts or synthesized tape bits.
// Digital and optional voice samples share a timeline at the supplied rate.
class CIPHER2600_API KidVidTransport {
public:
    static constexpr size_t kMaxSamples=32u*1024u*1024u;
    static constexpr size_t kMaxEdges=4u*1024u*1024u;
    static constexpr unsigned kMaxEdgeRate=10000000u;
    bool mount(const uint8_t* levels,const int16_t* voice,size_t count,unsigned rate) noexcept;
    // Experimental capture front-end: integer stereo PCM8/16/24/32 (including
    // PCM extensible WAV), with explicit data channel,
    // Schmitt thresholds and polarity. No synthesized control data.
    bool mountWav(const uint8_t* bytes,size_t length,unsigned dataChannel,
                  int16_t low,int16_t high,bool invert) noexcept;
    // Replay timestamped pin-4 transitions from an external logic capture.
    // Timestamps are in independent capture ticks, strictly increasing and
    // inside (0,duration). Initial level is explicit; optional voice uses its
    // own sample rate, with the same tape origin and motor-controlled timeline.
    bool mountEdges(const uint64_t* edges,size_t edgeCount,uint64_t duration,
                    unsigned tickRate,bool initialHigh,const int16_t* voice,
                    size_t voiceCount,unsigned voiceRate) noexcept;
    void eject() noexcept;
    void rewind() noexcept;
    void setPlayEnabled(bool enabled) noexcept {playEnabled_=enabled;}
    bool playEnabled() const noexcept {return playEnabled_;}
    unsigned tickRate() const noexcept {return rate_;}
    void clearAudio() noexcept {audioHead_=audioCount_=0;audioPhase_=0;}
    bool mounted() const noexcept{return duration_!=0;}
    bool dataHigh() const noexcept{return !mounted()||atEnd()||(edgeMode_?edgeHigh_:levels_[cursor_]!=0);}
    bool atEnd() const noexcept{return mounted()&&cursor_>=duration_;}
    size_t position() const noexcept{return cursor_;}
    void tick(bool motor,unsigned colorHz) noexcept;
    size_t readAudio(int16_t* output,size_t capacity) noexcept;
    size_t audioPending() const noexcept{return audioCount_;}
private:
    std::vector<uint8_t> levels_;
    std::vector<int16_t> voice_;
    std::vector<uint64_t> edges_;
    unsigned rate_=0,voiceRate_=0,clockHz_=0;
    size_t cursor_=0,duration_=0,edgeIndex_=0,voiceCursor_=0;
    bool edgeMode_=false,initialHigh_=true,edgeHigh_=true,playEnabled_=true;
    uint64_t tapePhase_=0,audioPhase_=0,voicePhase_=0;
    std::array<int16_t,CIPHER2600_MAX_AUDIO_PENDING> audio_{};
    size_t audioHead_=0,audioCount_=0;
};

class CIPHER2600_API Riot6532 {
public:
    void reset() noexcept;
    uint8_t readRam(uint16_t a) const noexcept{return ram_[a&0x7f];}
    void writeRam(uint16_t a,uint8_t v) noexcept {ram_[a&0x7f]=v;}
    uint8_t readIo(uint16_t address) noexcept;
    void writeIo(uint16_t address,uint8_t value) noexcept;
    void tick(unsigned cycles) noexcept;
    void setInput(const InputState& input) noexcept {input_=input;}
    uint8_t timerValue() const noexcept{return timer_;}
    uint8_t portAPins() const noexcept;
    void setSecam(bool secam) noexcept {secam_=secam;}
    void setPalTiming(bool pal) noexcept {palTiming_=pal;}
    KidVidTransport& kidVid() noexcept{return kidVid_;}
    const KidVidTransport& kidVid() const noexcept{return kidVid_;}
    // Right connector pin 1 (SWCHA D0) is the cassette motor control.
    bool kidVidMotor() const noexcept{return kidVid_.mounted()&&(swacnt_&swcha_&1)!=0;}

private:
    std::array<uint8_t,128> ram_{};
    InputState input_{};
    uint8_t swcha_=0xff,swacnt_=0,swchb_=0x0b,swbcnt_=0,timer_=0,interrupt_=0;
    unsigned divider_=1,countdown_=1;
    bool underflow_=false,running_=false,wrappedThisCycle_=false;
    bool pa7PositiveEdge_=false,pa7Sync1_=true,pa7Previous_=true,secam_=false;
    bool samplePA7() const noexcept;
    bool palTiming_=false;
    KidVidTransport kidVid_{};
};

class CIPHER2600_API Cartridge {
public:
    enum class Mapper {None,M2K,M4K,F8,F6,F4,FE,E0,ThreeF,FA,F8SC,F6SC,F4SC,Unknown,E7,F0,ThreeE,CV,UA,Mapper0840,EF,EFSC,DPC,Supercharger,FA2,X07,SB,DF,DFSC,BF,BFSC};
    bool load(const std::vector<uint8_t>& bytes,Mapper forced=Mapper::None,std::string* error=nullptr);
    bool present() const noexcept {return !rom_.empty();}
    uint8_t read(uint16_t address) noexcept;
    uint8_t read(uint16_t address,uint8_t openBus) noexcept;
    void write(uint16_t address,uint8_t value) noexcept;
    void observeWrite(uint16_t address,uint8_t value) noexcept;
    void observeBusAddress(uint16_t address) noexcept;
    void observeRead(uint16_t address) noexcept;
    void afterAccess(uint16_t address,uint8_t busValue) noexcept;
    void eject() noexcept;
    void reset() noexcept;
    Mapper mapper() const noexcept{return mapper_;}
    unsigned bank() const noexcept{return bank_;}
    bool setStartBank(int bank) noexcept;
    // DPC fetchers 5..7 use an independent oscillator, not CPU reads.
    void tickCpu(unsigned cycles) noexcept;
    uint8_t dpcMusicAmplitude() const noexcept;
    bool dpcMusicEnabled() const noexcept {return mapper_==Mapper::DPC &&
        (dpcMusic_[0]||dpcMusic_[1]||dpcMusic_[2]);}
    // Supercharger cassette payloads: decoding and 6KiB RAM mapping.  The
    // optional load request is a loader service, not a tape waveform model.
    bool selectSuperchargerLoad(unsigned loadNumber) noexcept;
    uint16_t superchargerEntry() const noexcept {return static_cast<uint16_t>(scHeader_[0]|(scHeader_[1]<<8));}
    uint8_t superchargerControl() const noexcept {return scHeader_[2];}
    void completeSuperchargerHandoff() noexcept {scBootVector_=false;}
    bool superchargerFastEntry(uint16_t pc) const noexcept {return mapper_==Mapper::Supercharger && !scFirmwareInstalled_ && scBank_[1]==3 && (pc&0x1fff)==0x1800;}
    // Caller-supplied 2048-byte firmware, never distributed with emulator.
    // When present, power-on vectors are read from ROM rather than from the
    // cassette-header fast-start override. Tape demodulation remains separate.
    bool setSuperchargerFirmware(const uint8_t* bytes,size_t size) noexcept;
    void clearSuperchargerFirmware() noexcept;
    // Encode a physical load ordinal, preserving original page order and checksums.
    // Output is 88200 Hz signed mono PCM. Does not change cartridge state.
    bool encodeSuperchargerTape(unsigned ordinal,std::vector<int16_t>& pcm) const noexcept;
    bool prepareSuperchargerTape(unsigned ordinal) noexcept;
    bool superchargerFirmwareInstalled() const noexcept{return scFirmwareInstalled_;}
    // Optional signed PCM cassette signal. Requires externally supplied BIOS.
    // BIOS reads waveform sign via cartridge hotspot $1FF9 in real CPU time.
    bool setSuperchargerTapePCM(const int16_t* samples,size_t count,unsigned sampleRate) noexcept;
    void setPal(bool pal) noexcept;
    unsigned superchargerLoadCount() const noexcept{return mapper_==Mapper::Supercharger?static_cast<unsigned>(rom_.size()/8448):0;}
    size_t size() const noexcept{return rom_.size();}
    // Host-managed FA2 flash image, isolated from the volatile RAM port.
    bool importFA2Flash(const uint8_t* data,size_t length) noexcept;
    bool exportFA2Flash(uint8_t* data,size_t length) const noexcept;
private:
    std::vector<uint8_t> rom_;
    std::array<uint8_t,32768> cartridgeRam_{};
    Mapper mapper_=Mapper::None;
    unsigned bank_=0;
    int startBank_=-1;
    std::array<unsigned,3> e0Banks_{{4,5,6}};
    unsigned e7RamBank_=0;
    // DPC display data fetchers; oscillator/music output is still approximate.
    std::array<uint8_t,8> dpcTop_{},dpcBottom_{},dpcFlag_{};
    std::array<uint16_t,8> dpcCounter_{};
    std::array<bool,3> dpcMusic_{};
    uint8_t dpcRandom_=1;
    uint8_t dpcDrawPhase_=0,dpcDrawMove_=0;
    bool dpcDrawEnabled_=false,dpcDrawCarry_=false;
    uint8_t dpcReadPort(unsigned off) noexcept;
    void dpcWritePort(unsigned off,uint8_t value) noexcept;
    std::array<uint8_t,256> fa2Flash_{},fa2Snapshot_{};
    uint64_t fa2Remaining_=0;
    uint8_t fa2Command_=0;
    bool fa2Active_=false;
    uint8_t fa2Access() noexcept;
    void dpcAdvanceRandom() noexcept;
    bool fePending_=false;
    uint64_t dpcOscPhase_=0;
    std::array<uint8_t,2048> scFirmware_{};
    bool scFirmwareInstalled_=false;
    bool scAuthenticTapeMode_=false,scTapeStarted_=false,scPal_=false;
    unsigned scTapeRate_=0;
    uint64_t scTapePosition_=0,scTapePhase_=0;
    std::vector<int16_t> scTapePCM_{};
    std::array<uint8_t,8192> scMemory_{}; // 3*2KiB RAM + 2KiB bootstrap ROM
    std::array<unsigned,2> scBank_{{2,3}};
    std::array<uint8_t,256> scHeader_{};
    bool scWriteEnabled_=false,scPending_=false,scBootVector_=false;
    uint8_t scHold_=0;
    uint64_t scDistinctAccesses_=0,scArmedAt_=0;
    uint16_t scLastAddress_=0;
    bool scLastAddressValid_=false;
    void scBankConfiguration(uint8_t value) noexcept;
    void scAccess(uint16_t address,bool isRead,uint8_t value) noexcept;

    bool threeERamSelected_=false;
    unsigned threeERamBank_=0;
    void hotspot(uint16_t address) noexcept;
};

struct BusTraceEvent {
    uint16_t address=0;
    uint8_t value=0;
    bool read=false;
    unsigned stalledCpuCycles=0;
    uint16_t beamLine=0, beamClock=0;
    uint64_t elapsedColorClocks=0;
};

class CIPHER2600_API MemoryBus {
public:
    MemoryBus(Tia& tia,Riot6532& riot,Cartridge& cartridge):tia_(tia),riot_(riot),cartridge_(cartridge){}
    MemoryBus(Tia& tia,Riot6532& riot,Cartridge& cartridge,const MemoryBus& from):tia_(tia),riot_(riot),cartridge_(cartridge),timed_(from.timed_),accessCycles_(from.accessCycles_),lastData_(from.lastData_),tracing_(from.tracing_),pendingStall_(from.pendingStall_),trace_(from.trace_){}
    uint8_t read(uint16_t address) noexcept;
    void write(uint16_t address,uint8_t value) noexcept;
private:
    Tia& tia_;Riot6532& riot_;Cartridge& cartridge_;
    bool timed_=false;
    unsigned accessCycles_=0;
    uint8_t lastData_=0xff; // 6507 data-bus latch for partly driven TIA reads
    bool tracing_=false;
    unsigned pendingStall_=0;
    std::vector<BusTraceEvent> trace_{};
    void recordTrace(uint16_t address,uint8_t value,bool read) noexcept;
    void accessClock(bool isRead) noexcept;
public:
    void beginInstruction() noexcept {timed_=true;accessCycles_=0;}
    void finishInstruction(unsigned cycles) noexcept;
    void resetLatch() noexcept {lastData_=0xff;}
    uint8_t dataBus() const noexcept {return lastData_;}
    void enableTrace(bool on) {tracing_=on;trace_.clear();}
    const std::vector<BusTraceEvent>& trace() const noexcept{return trace_;}
    void clearTrace() noexcept {trace_.clear();}
};

class CIPHER2600_API Core {
public:
    enum class State {Stopped,Ready,Running,Paused};
    Core();
    Core(const Core&); // independent checkpoint for host rewind; bus references rebound
    Core& operator=(const Core&)=delete;
    void setAudioMask(unsigned mask) noexcept {tia_.setAudioMask(mask);}
    // Host cheat writes target physical RAM without CPU bus/mapper side effects.
    bool writeRiotRam(uint16_t address,uint8_t value) noexcept {if(address<0x80||address>0xff)return false;riot_.writeRam(address,value);return true;}
    void initialize() noexcept;
    bool loadRom(const std::vector<uint8_t>& data,Cartridge::Mapper mapper=Cartridge::Mapper::None,std::string* error=nullptr);
    void reset() noexcept;
    bool setCartridgeStartBank(int bank) noexcept {if(!cartridge_.setStartBank(bank))return false;reset();return true;}
    bool selectSuperchargerLoad(unsigned number) noexcept {
        // Direct decoded-load selection is a compatibility-mode operation.
        // An installed firmware must request and read its own cassette data.
        return !cartridge_.superchargerFirmwareInstalled() && cartridge_.selectSuperchargerLoad(number);
    }
    bool setSuperchargerFirmware(const uint8_t* bytes,size_t length) noexcept {
        if(!cartridge_.setSuperchargerFirmware(bytes,length))return false;
        if(cartridge_.mapper()==Cartridge::Mapper::Supercharger)reset();
        return true;
    }
    void clearSuperchargerFirmware() noexcept {
        cartridge_.clearSuperchargerFirmware();
        if(cartridge_.mapper()==Cartridge::Mapper::Supercharger)reset();
    }
    bool prepareSuperchargerTape(unsigned ordinal) noexcept {
        // Replacing a tape must not reset the CPU or erase the previous load's RAM.
        return cartridge_.prepareSuperchargerTape(ordinal);
    }
    bool setSuperchargerTapePCM(const int16_t* samples,size_t count,unsigned sampleRate) noexcept {
        if(!cartridge_.setSuperchargerTapePCM(samples,count,sampleRate))return false;
        reset();
        return true;
    }
    bool mountKidVidTape(const uint8_t* levels,const int16_t* voice,size_t count,unsigned rate) noexcept {
        if(!riot_.kidVid().mount(levels,voice,count,rate))return false;
        setInput(input_);return true;
    }
    bool mountKidVidWav(const uint8_t* bytes,size_t length,unsigned dataChannel,
                         int16_t low,int16_t high,bool invert=false) noexcept {
        if(!riot_.kidVid().mountWav(bytes,length,dataChannel,low,high,invert))return false;
        setInput(input_);return true;
    }
    bool mountKidVidEdges(const uint64_t* edges,size_t edgeCount,uint64_t duration,
                          unsigned tickRate,bool initialHigh,const int16_t* voice,
                          size_t voiceCount,unsigned voiceRate) noexcept {
        if(!riot_.kidVid().mountEdges(edges,edgeCount,duration,tickRate,initialHigh,voice,voiceCount,voiceRate))return false;
        setInput(input_);return true;
    }
    void setKidVidPlayEnabled(bool enabled) noexcept {riot_.kidVid().setPlayEnabled(enabled);}
    void ejectKidVidTape() noexcept {riot_.kidVid().eject();setInput(input_);}
    void rewindKidVidTape() noexcept {riot_.kidVid().rewind();}
    size_t readKidVidAudio(int16_t* dest,size_t capacity) noexcept {return riot_.kidVid().readAudio(dest,capacity);}
    void shutdown() noexcept;
    void pause() noexcept;
    void resume() noexcept;
    void setInput(const InputState& input) noexcept;
    const InputState& input() const noexcept{return input_;}
    State state() const noexcept{return state_;}
    const Tia& tia() const noexcept{return tia_;}
    std::vector<int16_t> tiaAudio() noexcept{return tia_.takeAudio();}
    const Riot6532& riot() const noexcept{return riot_;}
    const Cpu6507& cpu() const noexcept{return cpu_;}
    const Cartridge& cartridge() const noexcept{return cartridge_;}
    bool importFA2Flash(const uint8_t* data,size_t length) noexcept{return cartridge_.importFA2Flash(data,length);}
    MemoryBus& bus() noexcept{return bus_;}
    unsigned stepInstruction() noexcept;
    // Executes until software VSYNC or a bounded watchdog budget.
    // Returns actual elapsed CPU cycles; zero when not running.
    unsigned stepFrame() noexcept;
    void setTelevision(Tia::Television system) noexcept {tia_.setTelevision(system);riot_.setSecam(system==Tia::Television::SECAM);riot_.setPalTiming(system!=Tia::Television::NTSC);cartridge_.setPal(system!=Tia::Television::NTSC);}
    Tia::Television television() const noexcept{return tia_.television();}
    void setReferencePalette(const std::array<uint32_t,128>& colors) noexcept {tia_.setReferencePalette(colors);}
    void clearReferencePalette() noexcept {tia_.clearReferencePalette();}
private:
    void superchargerHandoff() noexcept;
    Cpu6507 cpu_; Tia tia_; Riot6532 riot_; Cartridge cartridge_; MemoryBus bus_;
    InputState input_{}; State state_=State::Stopped;
};
} // namespace cipher2600
