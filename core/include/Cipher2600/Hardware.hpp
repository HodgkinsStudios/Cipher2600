#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include "Cipher2600/CAPI.h"

namespace cipher2600 {
constexpr int kVideoWidth=160, kVideoHeight=192;
struct JoystickState { bool up=false, down=false, left=false, right=false, fire=false; };
struct ConsoleState { bool select=false, reset=false, color=true, p0Expert=false, p1Expert=false; };
struct PaddleState { bool connected=false; uint8_t position=128; bool fire=false; };
struct InputState {
    std::array<JoystickState,2> ports{};
    ConsoleState console{};
    std::array<PaddleState,4> paddles{}; // INPT0..INPT3, two per controller connector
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
    enum class Television {NTSC,PAL};
    void setTelevision(Television standard) noexcept {television_=standard;}
    Television television() const noexcept{return television_;}
    unsigned linesPerFrame() const noexcept{return television_==Television::PAL?312u:262u;}
    // Mono 31.4 kHz signed PCM, produced entirely within the portable core.
    static constexpr unsigned kAudioSampleRate=31400;
    std::vector<int16_t> takeAudio() noexcept {std::vector<int16_t> out;out.swap(audioSamples_);return out;}
    const std::vector<int16_t>& pendingAudio() const noexcept{return audioSamples_;}
    uint8_t graphicsRegister(unsigned player) const noexcept{return player<2?registers_[0x1b+player]:0;}

    void reset() noexcept;
    uint8_t readRegister(uint16_t address) const noexcept;
    void writeRegister(uint16_t address,uint8_t value) noexcept;
    void clock(unsigned colorClocks) noexcept;
    void setInput(const InputState& input) noexcept {input_=input;}
    void setDpcMusicSample(uint8_t level,bool enabled) noexcept {dpcMusicSample_=level;dpcMusicEnabled_=enabled;}
    const std::array<uint32_t,kVideoWidth*kVideoHeight>& framebuffer() const noexcept{return framebuffer_;}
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
    std::array<uint32_t,128> referencePalette_{};
    bool referencePaletteEnabled_=false;
    std::array<uint32_t,kVideoWidth*kVideoHeight> framebuffer_{};
    InputState input_{};
    uint16_t scanline_=0,hclock_=0;
    // The visible window follows the game's VBLANK release, not a fixed
    // count of scanlines since the VSYNC edge. Defaults retain stand-alone
    // TIA test behavior until software drives a frame.
    uint16_t visibleStartLine_=40;
    bool awaitVisibleStart_=false;
    uint64_t frames_=0,elapsedColorClocks_=0;
    bool wsync_=false,frameEvent_=false,frameClearPending_=false,fireLatch_[2]={true,true};
    uint32_t paddleChargeClocks_=50000; // color clocks since paddle capacitor dump release
    bool hmoveBlankLine_=false; // approximate HMOVE left-edge suppression
    int objectX_[5]={0,0,0,0,0}; // P0, P1, M0, M1, ball
    Television television_=Television::NTSC;
    uint8_t oldGraphics_[2]={0,0},oldBall_=0;
    struct AudioChannel {uint8_t control=0,frequency=0,volume=0;unsigned divider=1,phase31=0,phase3=0;bool output=true;uint16_t poly4=0xf,poly5=0x1f,poly9=0x1ff;};
    std::array<AudioChannel,2> audio_{};
    uint8_t dpcMusicSample_=0;
    bool dpcMusicEnabled_=false;
    unsigned audioClock_=0,audioSampleClock_=0;
    int16_t currentAudioMix_=0; // chip DAC level, sampled at constant host PCM rate
    std::vector<int16_t> audioSamples_;
    void clockAudio() noexcept;
    void emitAudioSample() noexcept;
    uint16_t collision_[8]{};
    uint32_t palette(uint8_t value) const noexcept;
    void drawPixel(unsigned x,unsigned y) noexcept;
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
private:
    std::array<uint8_t,128> ram_{};
    InputState input_{};
    uint8_t swcha_=0xff,swacnt_=0,swchb_=0x0b,swbcnt_=0,timer_=0,interrupt_=0;
    unsigned divider_=1,countdown_=1;
    bool underflow_=false,running_=false,wrappedThisCycle_=false;
    bool pa7PositiveEdge_=false,pa7Sync1_=true,pa7Previous_=true;
    bool samplePA7() const noexcept;
};

class CIPHER2600_API Cartridge {
public:
    enum class Mapper {None,M2K,M4K,F8,F6,F4,FE,E0,ThreeF,FA,F8SC,F6SC,F4SC,Unknown,E7,F0,ThreeE,CV,UA,Mapper0840,EF,EFSC,DPC,Supercharger,FA2};
    bool load(const std::vector<uint8_t>& bytes,Mapper forced=Mapper::None,std::string* error=nullptr);
    bool present() const noexcept {return !rom_.empty();}
    uint8_t read(uint16_t address) noexcept;
    void write(uint16_t address,uint8_t value) noexcept;
    void observeWrite(uint16_t address,uint8_t value) noexcept;
    void observeBusAddress(uint16_t address) noexcept;
    void observeRead(uint16_t address) noexcept;
    void afterAccess(uint16_t address,uint8_t busValue) noexcept;
    void eject() noexcept;
    void reset() noexcept;
    Mapper mapper() const noexcept{return mapper_;}
    unsigned bank() const noexcept{return bank_;}
    // DPC fetchers 5..7 use an independent oscillator, not CPU reads.
    void tickCpu(unsigned cycles) noexcept;
    uint8_t dpcMusicAmplitude() const noexcept;
    bool dpcMusicEnabled() const noexcept {return mapper_==Mapper::DPC &&
        (dpcMusic_[0]||dpcMusic_[1]||dpcMusic_[2]);}
    // Supercharger cassette payloads: decoding and 6KiB RAM mapping.  The
    // optional load request is a loader service, not a tape waveform model.
    bool selectSuperchargerLoad(unsigned loadNumber) noexcept;
    // Caller-supplied 2048-byte firmware, never distributed with emulator.
    // When present, power-on vectors are read from ROM rather than from the
    // cassette-header fast-start override. Tape demodulation remains separate.
    bool setSuperchargerFirmware(const uint8_t* bytes,size_t size) noexcept;
    bool superchargerFirmwareInstalled() const noexcept{return scFirmwareInstalled_;}
    // Optional signed PCM cassette signal. Requires externally supplied BIOS.
    // BIOS reads waveform sign via cartridge hotspot $1FF9 in real CPU time.
    bool setSuperchargerTapePCM(const int16_t* samples,size_t count,unsigned sampleRate) noexcept;
    void setPal(bool pal) noexcept {scPal_=pal;}
    unsigned superchargerLoadCount() const noexcept{return mapper_==Mapper::Supercharger?static_cast<unsigned>(rom_.size()/8448):0;}
    size_t size() const noexcept{return rom_.size();}
private:
    std::vector<uint8_t> rom_;
    std::array<uint8_t,32768> cartridgeRam_{};
    Mapper mapper_=Mapper::None;
    unsigned bank_=0;
    std::array<unsigned,3> e0Banks_{{4,5,6}};
    unsigned e7RamBank_=0;
    // DPC display data fetchers; oscillator/music output is still approximate.
    std::array<uint8_t,8> dpcTop_{},dpcBottom_{},dpcFlag_{};
    std::array<uint16_t,8> dpcCounter_{};
    std::array<bool,3> dpcMusic_{};
    uint8_t dpcRandom_=1;
    void dpcAdvanceRandom() noexcept;
    bool fePending_=false;
    uint64_t dpcOscPhase_=0;
    std::array<uint8_t,2048> scFirmware_{};
    bool scFirmwareInstalled_=false;
    bool scAuthenticTapeMode_=false,scTapeStarted_=false,scPal_=false;
    unsigned scTapeRate_=0;
    uint64_t scTapeStartCycle_=0,scCpuCycles_=0;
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
    void initialize() noexcept;
    bool loadRom(const std::vector<uint8_t>& data,Cartridge::Mapper mapper=Cartridge::Mapper::None,std::string* error=nullptr);
    void reset() noexcept;
    bool selectSuperchargerLoad(unsigned number) noexcept {return cartridge_.selectSuperchargerLoad(number);}
    bool setSuperchargerFirmware(const uint8_t* bytes,size_t length) noexcept {
        if(!cartridge_.setSuperchargerFirmware(bytes,length))return false;
        if(cartridge_.mapper()==Cartridge::Mapper::Supercharger)reset();
        return true;
    }
    bool setSuperchargerTapePCM(const int16_t* samples,size_t count,unsigned sampleRate) noexcept {
        if(!cartridge_.setSuperchargerTapePCM(samples,count,sampleRate))return false;
        reset();
        return true;
    }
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
    MemoryBus& bus() noexcept{return bus_;}
    unsigned stepInstruction() noexcept;
    // Executes one 262-line NTSC-sized budget (or until TIA vertical-frame boundary).
    // Returns actual elapsed CPU cycles; zero when not running.
    unsigned stepFrame() noexcept;
    void setTelevision(Tia::Television system) noexcept {tia_.setTelevision(system);cartridge_.setPal(system==Tia::Television::PAL);}
    Tia::Television television() const noexcept{return tia_.television();}
    void setReferencePalette(const std::array<uint32_t,128>& colors) noexcept {tia_.setReferencePalette(colors);}
    void clearReferencePalette() noexcept {tia_.clearReferencePalette();}
private:
    Cpu6507 cpu_; Tia tia_; Riot6532 riot_; Cartridge cartridge_; MemoryBus bus_;
    InputState input_{}; State state_=State::Stopped;
};
} // namespace cipher2600
