#include "Cipher2600/Hardware.hpp"
#include "Cipher2600/detail/PcmWave.hpp"
#include <algorithm>
#include <cstring>
namespace {
// Signature-based *probable* cartridge mapper identification; do not treat
// this as a game-compatibility or electrical-accuracy certification.
using Bytes=std::vector<uint8_t>;
bool occurs(const Bytes& b,std::initializer_list<uint8_t> sig,unsigned minimum=1) {
    const auto n=sig.size();unsigned matches=0;
    if(n==0 || b.size()<n)return false;
    for(size_t i=0;i+n<=b.size();++i)
        if(std::equal(sig.begin(),sig.end(),b.begin()+static_cast<std::ptrdiff_t>(i)))
            if(++matches>=minimum)return true;
    return false;
}
bool scPattern(const Bytes& b) {
    if(b.size()%4096 || b.size()<8192)return false;
    for(size_t bank=0;bank<b.size();bank+=4096)
        if(!std::equal(b.begin()+bank,b.begin()+bank+128,b.begin()+bank+128))return false;
    return true;
}
unsigned hotspotSignatures(const Bytes& b,unsigned first,unsigned last) {
    std::array<bool,256> seen{}; unsigned count=0;
    for(size_t i=0;i+2<b.size();++i){const auto op=b[i],lo=b[i+1];
        if((op==0xad||op==0x8d||op==0x2c||op==0x0c) && (b[i+2]&31)==31 && lo>=first && lo<=last && !seen[lo]){seen[lo]=true;++count;}}
    return count;
}
bool e0Pattern(const Bytes& b) {
    return occurs(b,{0x8d,0xe0,0x1f}) || occurs(b,{0xad,0xe0,0x1f}) ||
           occurs(b,{0xad,0xe9,0xff}) || occurs(b,{0xad,0xed,0xff}) ||
           occurs(b,{0x8d,0xe9,0xff}) || occurs(b,{0x0c,0xe0,0x1f});
}
bool cvPattern(const Bytes& b) {
    // Indexed stores at the boundaries of the CV RAM write window.
    return occurs(b,{0x9d,0xff,0xf3})||occurs(b,{0x99,0x00,0xf4});
}
bool e7Pattern(const Bytes& b) {
    return occurs(b,{0xad,0xe2,0xff}) || occurs(b,{0xad,0xe5,0xff}) ||
           occurs(b,{0xad,0xe7,0x1f}) || occurs(b,{0x8d,0xe7,0x1f}) ||
           occurs(b,{0xad,0xe5,0x1f}) || occurs(b,{0x0c,0xe7,0x1f});
}
bool threeF(const Bytes& b){return occurs(b,{0x85,0x3f},2);}
bool threeE(const Bytes& b){return threeF(b)&&occurs(b,{0x85,0x3e});}
bool fePattern(const Bytes& b){return occurs(b,{0x20,0x00,0xd0,0xc6,0xc5}) ||
    occurs(b,{0x20,0xc3,0xf8,0xa5,0x82}) || occurs(b,{0xd0,0xfb,0x20,0x73,0xfe}) ||
    occurs(b,{0xd0,0xfb,0x20,0x68,0xfe}) || occurs(b,{0x20,0x00,0xf0,0x84,0xd6});}
bool uaPattern(const Bytes& b){return occurs(b,{0x8d,0x40,0x02})||occurs(b,{0xad,0x40,0x02});}
bool econoPattern(const Bytes& b){return occurs(b,{0xad,0x00,0x08},2)||occurs(b,{0xad,0x40,0x08},2)||occurs(b,{0x2c,0x00,0x08},2);}
bool footer(const Bytes& b,const char* tag){return b.size()>=8&&std::equal(b.end()-8,b.end()-4,tag);}
bool x07Pattern(const Bytes& b){
    // Distinctive 08nD bank-select reads. Require at least two different
    // selectors to reduce incidental byte-sequence false positives.
    unsigned banks=0;for(unsigned i=0;i<16;++i){uint8_t low=static_cast<uint8_t>((i<<4)|13);
       if(occurs(b,{0xad,low,0x08})||occurs(b,{0x0c,low,0x08}))++banks;}
    return banks>=2;
}
bool sbPattern(const Bytes& b){return occurs(b,{0xbd,0x00,0x08})||occurs(b,{0xb9,0x00,0x08});}
bool efPattern(const Bytes& b){return occurs(b,{0x0c,0xe0,0xff}) || occurs(b,{0xad,0xe0,0xff}) ||
    occurs(b,{0xad,0xe0,0x1f}) || (b.size()>=8 && std::equal(b.end()-8,b.end()-4,"EFEF"));}
}

namespace cipher2600 {
void Cartridge::dpcAdvanceRandom() noexcept {
    const unsigned x=((dpcRandom_>>7)^(dpcRandom_>>5)^(dpcRandom_>>4)^(dpcRandom_>>3))&1;
    dpcRandom_=static_cast<uint8_t>((dpcRandom_<<1)|(x^1));
}
void Cartridge::eject() noexcept {fa2Flash_.fill(0xff);fa2Snapshot_.fill(0);scTapePCM_.clear();scAuthenticTapeMode_=false;rom_.clear();mapper_=Mapper::None;bank_=0;startBank_=-1;e0Banks_={{4,5,6}};e7RamBank_=0;threeERamSelected_=false;threeERamBank_=0;cartridgeRam_.fill(0);dpcTop_.fill(0);dpcBottom_.fill(0);dpcFlag_.fill(0);dpcCounter_.fill(0);dpcMusic_.fill(false);dpcRandom_=1;dpcDrawPhase_=dpcDrawMove_=0;dpcDrawEnabled_=dpcDrawCarry_=false;fa2Active_=false;fa2Remaining_=0;fa2Command_=0;fePending_=false;dpcOscPhase_=0;scMemory_.fill(0);scHeader_.fill(0);scBank_={{2,3}};scWriteEnabled_=scPending_=scBootVector_=false;scHold_=0;scDistinctAccesses_=scArmedAt_=0;scLastAddress_=0;scLastAddressValid_=false;scTapePosition_=scTapePhase_=0;scTapeStarted_=false;if(mapper_==Mapper::Supercharger&&rom_.size()>=8448)selectSuperchargerLoad(rom_[8192+5]);}
void Cartridge::reset() noexcept {bank_=(mapper_==Mapper::F8||mapper_==Mapper::F8SC||mapper_==Mapper::DPC)?1:((mapper_==Mapper::F6||mapper_==Mapper::F6SC)?3:((mapper_==Mapper::F4||mapper_==Mapper::F4SC)?0:(mapper_==Mapper::FA?2:(mapper_==Mapper::FA2?static_cast<unsigned>(rom_.size()/4096-1):0))));if(mapper_==Mapper::DF||mapper_==Mapper::DFSC)bank_=15;
    if(mapper_==Mapper::BF||mapper_==Mapper::BFSC)bank_=1;
    if(mapper_==Mapper::SB)bank_=static_cast<unsigned>(rom_.size()/4096-1);
    if(startBank_>=0)bank_=static_cast<unsigned>(startBank_);
    e0Banks_={{4,5,6}};e7RamBank_=0;threeERamSelected_=false;threeERamBank_=0;cartridgeRam_.fill(0);dpcTop_.fill(0);dpcBottom_.fill(0);dpcFlag_.fill(0);dpcCounter_.fill(0);dpcMusic_.fill(false);dpcRandom_=1;dpcDrawPhase_=dpcDrawMove_=0;dpcDrawEnabled_=dpcDrawCarry_=false;fa2Active_=false;fa2Remaining_=0;fa2Command_=0;fePending_=false;dpcOscPhase_=0;scMemory_.fill(0);scHeader_.fill(0);scBank_={{2,3}};scWriteEnabled_=scPending_=scBootVector_=false;scHold_=0;scDistinctAccesses_=scArmedAt_=0;scLastAddress_=0;scLastAddressValid_=false;scTapePosition_=scTapePhase_=0;scTapeStarted_=false;
    if(mapper_==Mapper::Supercharger && rom_.size()>=8448){
        if(scFirmwareInstalled_)std::copy(scFirmware_.begin(),scFirmware_.end(),scMemory_.begin()+6144);
        selectSuperchargerLoad(rom_[8192+5]);
    }
}
bool Cartridge::setStartBank(int bank) noexcept {
    // Only whole-4KiB selectable banks; segmented boards have fixed vectors.
    switch(mapper_){
      case Mapper::F8:case Mapper::F8SC:case Mapper::F6:case Mapper::F6SC:
      case Mapper::F4:case Mapper::F4SC:case Mapper::FA:case Mapper::FA2:
      case Mapper::EF:case Mapper::EFSC:case Mapper::F0:case Mapper::DF:case Mapper::DFSC:
      case Mapper::BF:case Mapper::BFSC:case Mapper::SB:case Mapper::X07:case Mapper::UA:
      case Mapper::Mapper0840:case Mapper::FE:break;
      default:return false;
    }
    if(bank < -1 || (bank>=0 && static_cast<size_t>(bank)>=rom_.size()/4096))return false;
    startBank_=bank;return true;
}
bool Cartridge::load(const std::vector<uint8_t>& bytes,Mapper forced,std::string* error) {
    if(bytes.empty()||bytes.size()>512*1024) {if(error)*error="ROM size must be 1 to 524288 bytes";return false;}
    Mapper type=forced;
    if(type==Mapper::None) {
        switch(bytes.size()) {
        case 32:case 64:case 128:case 256:case 512:case 1024:type=Mapper::M2K;break;
        case 2048:type=cvPattern(bytes)?Mapper::CV:Mapper::M2K;break;
        case 4096:type=Mapper::M4K;break;
        case 8192:
            // Do not promote repeated 4K images: both halves are one ROM.
            if(std::equal(bytes.begin(),bytes.begin()+4096,bytes.begin()+4096))type=Mapper::M4K;
            else if(scPattern(bytes))type=Mapper::F8SC;
            else if((e7Pattern(bytes)&&occurs(bytes,{0xad,0xe8,0xff})) ||
                    (hotspotSignatures(bytes,0xe4,0xe7)>=3 && !hotspotSignatures(bytes,0xf8,0xf9) && !hotspotSignatures(bytes,0xf0,0xf7)))type=Mapper::E7;
            else if(e0Pattern(bytes)||(hotspotSignatures(bytes,0xe0,0xe7)>=2 && hotspotSignatures(bytes,0xf0,0xf7)>=2 && !hotspotSignatures(bytes,0xf8,0xf9)))type=Mapper::E0;
            else if(threeE(bytes))type=Mapper::ThreeE;
            else if(threeF(bytes))type=Mapper::ThreeF;
            else if(uaPattern(bytes))type=Mapper::UA;
            else if(fePattern(bytes))type=Mapper::FE;
            else if(econoPattern(bytes))type=Mapper::Mapper0840;
            else type=Mapper::F8;
            break;
        case 10240: case 10495: type=Mapper::DPC;break;
        case 8448:case 16896:case 25344:case 33792:case 42240:case 50688:case 59136:case 67584:
            type=Mapper::Supercharger;break;
        case 12288:type=e7Pattern(bytes)?Mapper::E7:Mapper::FA;break;
        case 24576:case 28672:case 29696:type=Mapper::FA2;break;
        case 16384:type=scPattern(bytes)?Mapper::F6SC:(e7Pattern(bytes)?Mapper::E7:(threeE(bytes)?Mapper::ThreeE:Mapper::F6));break;
        case 32768:type=scPattern(bytes)?Mapper::F4SC:(threeE(bytes)?Mapper::ThreeE:(threeF(bytes)?Mapper::ThreeF:Mapper::F4));break;
        case 65536:
            if(threeE(bytes))type=Mapper::ThreeE;
            else if(threeF(bytes))type=Mapper::ThreeF;
            else if(bytes.size()>=8 && std::equal(bytes.end()-8,bytes.end()-4,"EFSC"))type=Mapper::EFSC;
            else if(efPattern(bytes))type=scPattern(bytes)?Mapper::EFSC:Mapper::EF;
            else if(x07Pattern(bytes))type=Mapper::X07;
            else type=Mapper::F0;
            break;
        case 131072:
        case 262144:
            if(bytes.size()==131072&&footer(bytes,"DFDF"))type=Mapper::DF;
            else if(bytes.size()==131072&&footer(bytes,"DFSC"))type=Mapper::DFSC;
            else if(bytes.size()==262144&&footer(bytes,"BFBF"))type=Mapper::BF;
            else if(bytes.size()==262144&&footer(bytes,"BFSC"))type=Mapper::BFSC;
            else if(threeE(bytes))type=Mapper::ThreeE;
            else if(threeF(bytes))type=Mapper::ThreeF;
            else if(sbPattern(bytes))type=Mapper::SB;
            else {if(error)*error="Large ROM needs an explicit supported mapper";return false;}
            break;
        default:
            if(bytes.size()%8448==0)type=Mapper::Supercharger;else {
            if(error)*error="Unrecognized cartridge hardware or ROM size";
            return false;}
        }
    }
    bool valid=(type==Mapper::Supercharger&&bytes.size()%8448==0&&bytes.size()<=512*1024)||(type==Mapper::M2K&&bytes.size()>=32&&bytes.size()<=2048&&(bytes.size()&(bytes.size()-1))==0)||(type==Mapper::M4K&&(bytes.size()==4096||bytes.size()==8192))||
      ((type==Mapper::F8||type==Mapper::F8SC||type==Mapper::E0||type==Mapper::FE||type==Mapper::UA||type==Mapper::Mapper0840)&&bytes.size()==8192)||
      (type==Mapper::ThreeF && bytes.size()>=8192 && bytes.size()<=512*1024 && bytes.size()%2048==0)||
      (type==Mapper::CV&&bytes.size()==2048)||
      (type==Mapper::DPC&&(bytes.size()==10240||bytes.size()==10495))||
      (type==Mapper::FA&&bytes.size()==12288)||
      (type==Mapper::ThreeE && bytes.size()>=8192 && bytes.size()<=512*1024 && bytes.size()%2048==0)||
      (type==Mapper::FA2&&(bytes.size()==24576||bytes.size()==28672||bytes.size()==29696||bytes.size()==32768))||
      (type==Mapper::E7&&(bytes.size()==8192||bytes.size()==12288||bytes.size()==16384))||((type==Mapper::F6||type==Mapper::F6SC)&&bytes.size()==16384)||((type==Mapper::F4||type==Mapper::F4SC)&&bytes.size()==32768)||((type==Mapper::F0||type==Mapper::EF||type==Mapper::EFSC||type==Mapper::X07)&&bytes.size()==65536)||
      ((type==Mapper::DF||type==Mapper::DFSC)&&bytes.size()==131072)||
      ((type==Mapper::BF||type==Mapper::BFSC)&&bytes.size()==262144)||
      (type==Mapper::SB&&(bytes.size()==131072||bytes.size()==262144));
    if(!valid) {if(error)*error="Mapper and ROM length do not match";return false;}
    if(type==Mapper::Supercharger){
        // Each 8448-byte load consists of 8KiB data and a 256-byte header.
        // Require the specified header checksum, not merely divisibility by
        // 8448, to avoid treating random/corrupt data as a cartridge.
        for(size_t off=0;off<bytes.size();off+=8448){
            unsigned sum=0;
            for(size_t i=0;i<8;++i)sum+=bytes[off+8192+i];
            if((sum&255)!=0x55){
                if(error)*error="Invalid Supercharger cassette header checksum";
                return false;
            }
        }
    }
    // Never carry a previous cartridge's tape recording into a newly loaded image.
    scTapePCM_.clear();scAuthenticTapeMode_=false;
    // 29/32 KiB FA2 containers include a 1 KiB driver prefix and, in the
    // 32 KiB variant, a trailing padding region. Keep the 28 KiB 6507 ROM.
    if(type==Mapper::FA2&&bytes.size()>=29696)rom_.assign(bytes.begin()+1024,bytes.begin()+29696);
    else rom_=bytes;
    fa2Flash_.fill(0xff);fa2Snapshot_.fill(0);
    mapper_=type;startBank_=-1;reset();
    if(mapper_==Mapper::Supercharger && !selectSuperchargerLoad(static_cast<unsigned>(rom_[8192+5]))) {
        eject();if(error)*error="Supercharger cassette does not contain a usable first load";return false;
    }
    return true;
}
// A host-side television switch changes the oscillator prospectively.
// Keep the elapsed fractional phase of each independently timed device.
void Cartridge::setPal(bool pal) noexcept {
    if(scPal_==pal)return;
    const uint64_t oldHz=scPal_?3546895ull:3579545ull;
    const uint64_t newHz=pal?3546895ull:3579545ull;
    dpcOscPhase_=dpcOscPhase_*newHz/oldHz;
    scTapePhase_=scTapePhase_*newHz/oldHz;
    if(fa2Remaining_)fa2Remaining_=(fa2Remaining_*newHz+oldHz-1)/oldHz;
    scPal_=pal;
}
// Independent nominal 18.4 kHz oscillator in both TV standards.
void Cartridge::tickCpu(unsigned cycles) noexcept {
    if(mapper_==Mapper::Supercharger){
        if(scTapeStarted_&&scAuthenticTapeMode_&&scTapePosition_<scTapePCM_.size()){
            const uint64_t hz=scPal_?3546895ull:3579545ull;
            scTapePhase_+=uint64_t(cycles)*scTapeRate_*3ull;
            scTapePosition_+=std::min<uint64_t>(scTapePhase_/hz,scTapePCM_.size()-scTapePosition_);
            scTapePhase_%=hz;
        }
        return;
    }
    if(mapper_==Mapper::FA2){
        if(fa2Active_&&fa2Remaining_){
            if(cycles>=fa2Remaining_){
                fa2Remaining_=0;
                if(fa2Command_==1)std::copy(fa2Flash_.begin(),fa2Flash_.end(),cartridgeRam_.begin());
                else if(fa2Command_==2)fa2Flash_=fa2Snapshot_;
            }else fa2Remaining_-=cycles;
        }
        return;
    }
    if(mapper_!=Mapper::DPC)return;
    const uint64_t hz=scPal_?3546895ull:3579545ull;
    dpcOscPhase_+=static_cast<uint64_t>(cycles)*18400*3;
    unsigned clocks=static_cast<unsigned>(dpcOscPhase_/hz);
    dpcOscPhase_%=hz;
    if(!clocks)return;
    for(unsigned i=5;i<8;++i){
        if(!dpcMusic_[i-5])continue;
        const unsigned top=dpcTop_[i], old=dpcCounter_[i]&255;
        const unsigned lo=top?((old+top+1-(clocks%(top+1)))%(top+1)):0;
        if(lo<=dpcBottom_[i])dpcFlag_[i]=0;
        else if(lo<=dpcTop_[i])dpcFlag_[i]=0xff;
        dpcCounter_[i]=static_cast<uint16_t>((dpcCounter_[i]&0x700)|lo);
    }
}
uint8_t Cartridge::dpcMusicAmplitude() const noexcept {
    if(mapper_!=Mapper::DPC)return 0;
    unsigned bits=0;
    for(unsigned i=0;i<3;++i)if(dpcMusic_[i]&&dpcFlag_[i+5])bits|=1u<<i;
    static constexpr uint8_t amplitude[8]={0,4,5,9,6,10,11,15};
    return amplitude[bits];
}
bool Cartridge::setSuperchargerFirmware(const uint8_t* bytes,size_t n) noexcept {
    if(!bytes || n!=2048)return false;
    std::copy_n(bytes,2048,scFirmware_.begin());
    scFirmwareInstalled_=true;
    return true;
}
bool Cartridge::setSuperchargerTapePCM(const int16_t* samples,size_t count,unsigned sampleRate) noexcept {
    if(mapper_!=Mapper::Supercharger || !scFirmwareInstalled_ || !samples ||
       count==0 || count>32000000 || sampleRate<8000 || sampleRate>192000)
       return false;
    try { std::vector<int16_t> replacement(samples,samples+count); scTapePCM_.swap(replacement); }
    catch(...) {return false;}
    scTapeRate_=sampleRate;
    scTapeStarted_=false;scTapePosition_=scTapePhase_=0;
    scAuthenticTapeMode_=true;
    return true;
}
void Cartridge::clearSuperchargerFirmware() noexcept {
    scFirmwareInstalled_=false;scFirmware_.fill(0);
    scTapePCM_.clear();scAuthenticTapeMode_=scTapeStarted_=false;
    scTapeRate_=0;scTapePosition_=scTapePhase_=0;
}
bool Cartridge::encodeSuperchargerTape(unsigned ordinal,std::vector<int16_t>& output) const noexcept {
    // Cuttle Cart manual programmer section (original SC-compatible slow FSK).
    // One full cycle per bit, 2100/2940 Hz, fixed 50% duty cycle at 88200 Hz.
    if(mapper_!=Mapper::Supercharger||ordinal>=superchargerLoadCount())return false;
    const size_t off=static_cast<size_t>(ordinal)*8448;
    const uint8_t* h=rom_.data()+off+8192;
    const unsigned pages=h[3];
    if(pages==0||pages>24)return false;
    unsigned sum=0;for(unsigned j=0;j<8;++j)sum+=h[j];
    if((sum&255)!=0x55)return false;
    for(unsigned j=0;j<pages;++j){
        const unsigned desc=h[16+j];
        if((desc&0xe0)||(desc&3)==3)return false;
        sum=desc+h[64+j];for(unsigned k=0;k<256;++k)sum+=rom_[off+j*256+k];
        if((sum&255)!=0x55)return false;
    }
    try {
        std::vector<int16_t> pcm;
        pcm.reserve(200000+static_cast<size_t>(pages)*258*8*42);
        auto cycle=[&](unsigned half){pcm.insert(pcm.end(),half,12000);pcm.insert(pcm.end(),half,-12000);};
        auto bit=[&](bool v){cycle(v?21:15);};
        auto byte=[&](uint8_t v){for(int i=7;i>=0;--i)bit((v>>i)&1);};
        // The original loader must observe a quiet interval before recognizing
        // a new recording. One second of idle comparator signal precedes FSK.
        pcm.insert(pcm.end(),88200,0);
        // 90 cycles at ~865Hz: >100ms clearing signal. 1225 alternating
        // pairs make exactly one second of acquisition, then a second zero.
        for(unsigned j=0;j<90;++j)cycle(51);
        for(unsigned j=0;j<1225;++j){bit(true);bit(false);}
        bit(false);
        for(unsigned j=0;j<8;++j)byte(h[j]);
        for(unsigned j=0;j<pages;++j){
            byte(h[16+j]);byte(h[64+j]);
            for(unsigned k=0;k<256;++k)byte(rom_[off+j*256+k]);
        }
        for(unsigned j=0;j<125;++j){bit(true);bit(false);}
        output.swap(pcm);return true;
    }catch(...){return false;}
}
bool Cartridge::prepareSuperchargerTape(unsigned ordinal) noexcept {
    if(!scFirmwareInstalled_)return false;
    std::vector<int16_t> pcm;
    if(!encodeSuperchargerTape(ordinal,pcm))return false;
    scTapePCM_.swap(pcm);scTapeRate_=88200;
    scTapeStarted_=false;scAuthenticTapeMode_=true;scTapePosition_=scTapePhase_=0;
    return true;
}
void Cartridge::scBankConfiguration(uint8_t v) noexcept {
    static constexpr unsigned configs[8][2]={{2,3},{0,3},{2,0},{0,2},
                                             {2,3},{1,3},{2,1},{1,2}};
    unsigned mode=(v>>2)&7;
    scBank_={{configs[mode][0],configs[mode][1]}};
    scWriteEnabled_=(v&2)!=0;
    bank_=v&31;
}
bool Cartridge::selectSuperchargerLoad(unsigned requested) noexcept {
    if(mapper_!=Mapper::Supercharger)return false;
    size_t off=rom_.size();
    for(size_t j=0;j<rom_.size()/8448;++j){
        if(rom_[j*8448+8192+5]==requested){off=j*8448;break;}
    }
    if(off==rom_.size())return false;
    std::copy_n(rom_.begin()+static_cast<std::ptrdiff_t>(off+8192),256,scHeader_.begin());
    const unsigned pages=std::min<unsigned>(scHeader_[3],32);
    // Firmware must load its own RAM, even before a recording is mounted.
    // Only the explicitly selected no-firmware path preloads decoded pages.
    for(unsigned j=0; j<pages && !scFirmwareInstalled_; ++j){
        const unsigned desc=scHeader_[16+j],bank=desc&3,page=(desc>>2)&7;
        if(bank<3){
            std::copy_n(rom_.begin()+static_cast<std::ptrdiff_t>(off+j*256),256,
                        scMemory_.begin()+static_cast<std::ptrdiff_t>(bank*2048+page*256));
        }
    }
    scBankConfiguration(scHeader_[2]);
    // Firmware startup begins in RAM-bank 2 / ROM-bank 3. The cassette
    // control byte is applied later by the firmware's own $1FF8 access.
    if(scFirmwareInstalled_)scBankConfiguration(0);
    // Compatibility mode uses a synthetic reset vector. Firmware mode
    // maps the supplied, executable 2KiB ROM and uses its own reset vector.
    scBootVector_=!scFirmwareInstalled_;
    scPending_=false;
    return true;
}
void Cartridge::scAccess(uint16_t a,bool isRead,uint8_t value) noexcept {
    // The Supercharger write pulse is delayed by FIVE DISTINCT 6507 bus
    // addresses, not five CPU cycles and not five cartridge-only accesses.
    // Consecutive accesses to the same address count only once. All memory
    // regions contribute, including RIOT RAM and TIA registers.
    if(scPending_ && scDistinctAccesses_>scArmedAt_+5)scPending_=false;
    // A bank-control access wins over a simultaneous delayed RAM pulse.
    if(a==0x1ff8){scBankConfiguration(scHold_);scPending_=false;}
    else if((a&0xf00)==0 && (!scPending_||!scWriteEnabled_)){
        scHold_=static_cast<uint8_t>(a);scPending_=true;scArmedAt_=scDistinctAccesses_;
    } else if(scPending_&&scWriteEnabled_&&scDistinctAccesses_==scArmedAt_+5){
        const unsigned half=(a&0x800)?1:0, bank=scBank_[half];
        if(bank<3)scMemory_[bank*2048+(a&0x7ff)]=scHold_;
        scPending_=false;
    }
    (void)isRead;(void)value;
}
void Cartridge::hotspot(uint16_t a) noexcept {
    a&=0x1fff;
    if((mapper_==Mapper::F8||mapper_==Mapper::F8SC||mapper_==Mapper::DPC)&&a>=0x1ff8&&a<=0x1ff9) bank_=a-0x1ff8;
    if((mapper_==Mapper::F6||mapper_==Mapper::F6SC)&&a>=0x1ff6&&a<=0x1ff9) bank_=a-0x1ff6;
    if((mapper_==Mapper::F4||mapper_==Mapper::F4SC)&&a>=0x1ff4&&a<=0x1ffb) bank_=a-0x1ff4;
    if(mapper_==Mapper::E0) {
        if(a>=0x1fe0&&a<=0x1fe7)e0Banks_[0]=a-0x1fe0;
        if(a>=0x1fe8&&a<=0x1fef)e0Banks_[1]=a-0x1fe8;
        if(a>=0x1ff0&&a<=0x1ff7)e0Banks_[2]=a-0x1ff0;
    }
    if(mapper_==Mapper::E7) {
        // E7 decodes differently depending on installed ROM size. Keep
        // 7 as a distinct RAM selector, independent of physical ROM count.
        const unsigned n=static_cast<unsigned>(rom_.size()/2048);
        if(a==0x1fe7)bank_=7;
        else if(a>=0x1fe0&&a<=0x1fe6){
            unsigned select=a-0x1fe0;
            if(n==8)bank_=select;
            else if(n==6)bank_=select<2?select:select-2;
            else if(select>=4)bank_=select-4;
        }
        if(a>=0x1fe8&&a<=0x1feb)e7RamBank_=a-0x1fe8;
    }
    if(mapper_==Mapper::F0 && a==0x1ff0)bank_=(bank_+1)&15;
    if((mapper_==Mapper::EF||mapper_==Mapper::EFSC)&&a>=0x1fe0&&a<=0x1fef)bank_=a-0x1fe0;
    if((mapper_==Mapper::DF||mapper_==Mapper::DFSC)&&a>=0x1fc0&&a<0x1fe0)bank_=a-0x1fc0;
    if((mapper_==Mapper::BF||mapper_==Mapper::BFSC)&&a>=0x1f80&&a<0x1fc0)bank_=a-0x1f80;
    if(mapper_==Mapper::FA && a>=0x1ff8&&a<=0x1ffa)bank_=a-0x1ff8;
    if(mapper_==Mapper::FA2 && a>=0x1ff5 &&
       a<0x1ff5+rom_.size()/4096) bank_=static_cast<unsigned>(a-0x1ff5);

}
uint8_t Cartridge::dpcReadPort(unsigned off) noexcept {
    const unsigned i=off&7,fn=(off>>3)&7;
    if(fn==0){
        if(i<4)return dpcRandom_;
        // Patent US4644495: special reads 4/5 step the slope accumulator;
        // reads 6/7 sample it without stepping. MOVAMT occupies bits 7..4.
        if(i<6&&dpcDrawEnabled_){
            unsigned sum=unsigned(dpcDrawPhase_)+dpcTop_[4];
            dpcDrawPhase_=static_cast<uint8_t>(sum);dpcDrawCarry_=sum>255;
        }
        return static_cast<uint8_t>(dpcMusicAmplitude()|((dpcDrawEnabled_&&dpcDrawCarry_)?dpcDrawMove_:0));
    }
    if((dpcCounter_[i]&255)==dpcTop_[i])dpcFlag_[i]=0xff;
    else if((dpcCounter_[i]&255)==dpcBottom_[i])dpcFlag_[i]=0;
    uint8_t value=rom_[8192+2047-(dpcCounter_[i]&2047)];
    if(fn!=1)value&=dpcFlag_[i];
    // The data mux routes all eight bits, including the end bit on rotates.
    switch(fn){
        case 3:value=static_cast<uint8_t>((value<<4)|(value>>4));break;
        case 4:{uint8_t reversed=0;for(unsigned bit=0;bit<8;++bit)reversed|=((value>>bit)&1)<<(7-bit);value=reversed;break;}
        case 5:value=static_cast<uint8_t>((value>>1)|(value<<7));break;
        case 6:value=static_cast<uint8_t>((value<<1)|(value>>7));break;
        case 7:value=dpcFlag_[i];break;
    }
    if(i<5||!dpcMusic_[i-5])dpcCounter_[i]=(dpcCounter_[i]-1)&2047;
    return value;
}
void Cartridge::dpcWritePort(unsigned off,uint8_t value) noexcept {
    const unsigned i=off&7,fn=(off>>3)&7;
    switch(fn){
        case 0:dpcTop_[i]=value;dpcFlag_[i]=0;break;
        case 1:dpcBottom_[i]=value;break;
        case 2:dpcCounter_[i]=(dpcCounter_[i]&0x700)|((i>=5&&dpcMusic_[i-5])?dpcTop_[i]:value);
               if(i==4){dpcDrawPhase_=value;dpcDrawCarry_=false;}break;
        case 3:dpcCounter_[i]=((value&7u)<<8)|(dpcCounter_[i]&255);
               if(i>=5)dpcMusic_[i-5]=(value&0x10)!=0;
               if(i==4)dpcDrawEnabled_=(value&0x10)!=0;
               break;
        case 4:dpcDrawMove_=value&0xf0;break;
        case 6:dpcRandom_=1;break;
    }
}
bool Cartridge::importFA2Flash(const uint8_t* data,size_t length) noexcept {
    if(mapper_!=Mapper::FA2||rom_.size()!=28672||!data||length!=256||fa2Active_)return false;
    std::copy_n(data,256,fa2Flash_.begin());return true;
}
bool Cartridge::exportFA2Flash(uint8_t* data,size_t length) const noexcept {
    if(mapper_!=Mapper::FA2||rom_.size()!=28672||!data||length!=256)return false;
    std::copy(fa2Flash_.begin(),fa2Flash_.end(),data);return true;
}
uint8_t Cartridge::fa2Access() noexcept {
    const uint8_t bus=rom_[bank_*4096+0xff4];
    if(fa2Active_){
        if(fa2Remaining_)return bus|0x40;
        // The flash operation has completed in emulated time. A polling
        // access acknowledges completion and clears the command byte.
        fa2Active_=false;fa2Command_=0;cartridgeRam_[255]=0;
        return bus&0xbf;
    }
    fa2Command_=cartridgeRam_[255];
    if(fa2Command_!=1&&fa2Command_!=2)return bus&0xbf;
    const uint64_t colorHz=scPal_?3546895ull:3579545ull;
    const uint64_t us=fa2Command_==1?500:101000;
    // Nominal Harmony latency in emulated CPU cycles (not host wall time).
    fa2Remaining_=(colorHz*us+2999999)/3000000;
    fa2Active_=true;
    if(fa2Command_==2)std::copy_n(cartridgeRam_.begin(),256,fa2Snapshot_.begin());
    return bus|0x40;
}
uint8_t Cartridge::read(uint16_t a) noexcept {return read(a,0xff);}
uint8_t Cartridge::read(uint16_t a,uint8_t openBus) noexcept {
    if(rom_.empty())return 0xff;
    if(mapper_==Mapper::DPC)dpcAdvanceRandom();
    if(mapper_==Mapper::Supercharger){
        unsigned off=a&0xfff;
        if(scFirmwareInstalled_ && (a&0x1fff)==0x1ff9){
            // No mounted recording: the tape comparator remains idle, not
            // an unrelated byte from the mapped ROM or RAM.
            if(!scAuthenticTapeMode_||scTapePCM_.empty())return 1;
            scTapeStarted_=true;
            return scTapePosition_<scTapePCM_.size() ? (scTapePCM_[static_cast<size_t>(scTapePosition_)]>=0?1:0) : 1;
        }
        // Boot directly at the cassette's header start address.  This skips
        // the original SC tape/BIOS animation and is not a BIOS emulation.
        if(scBootVector_&&off>=0xffc){
            uint8_t v=(off&1)?scHeader_[1]:scHeader_[0];
            if(off==0xffd)scBootVector_=false;
            return v;
        }
        scAccess(a,true,0);
        return scMemory_[scBank_[(off>>11)&1]*2048+(off&0x7ff)];
    }
    hotspot(a); unsigned off=a&0xfff;
    if(mapper_==Mapper::FA2&&rom_.size()==28672&&off==0xff4)return fa2Access();
    // Cartridge connector does not carry R/W. Address-selected RAM write
    // windows also latch the undriven bus on CPU reads. Use the last bus
    // byte as a deterministic approximation to residual bus charge.
    if(mapper_==Mapper::FA || mapper_==Mapper::FA2){
        if(off<0x100)return cartridgeRam_[off]=openBus;
        if(off<0x200)return cartridgeRam_[off&0xff];
    }
    if(mapper_==Mapper::F8SC||mapper_==Mapper::F6SC||mapper_==Mapper::F4SC||mapper_==Mapper::EFSC||mapper_==Mapper::DFSC||mapper_==Mapper::BFSC){
        if(off<0x80)return cartridgeRam_[off]=openBus;
        if(off<0x100)return cartridgeRam_[off&0x7f];
    }
    if(mapper_==Mapper::E7) {
        if(off<0x800) {
            if(bank_==7 && off>=0x400)return cartridgeRam_[off&0x3ff];
            if(bank_==7)return cartridgeRam_[off]=openBus;
            return rom_[bank_*2048+off];
        }
        if(off<0x900)return cartridgeRam_[1024+e7RamBank_*256+(off&0xff)]=openBus;
        if(off<0xa00)return cartridgeRam_[1024+e7RamBank_*256+(off&0xff)];
        return rom_[rom_.size()-2048+off-0x800];
    }
    if(mapper_==Mapper::CV) {
        if(off<0x400)return cartridgeRam_[off];
        if(off<0x800)return cartridgeRam_[off&0x3ff]=openBus;
        return rom_[off-0x800];
    }
    if(mapper_==Mapper::ThreeE) {
        if(off>=0x800)return rom_[rom_.size()-2048+(off&0x7ff)];
        if(threeERamSelected_){
            auto& cell=cartridgeRam_[threeERamBank_*1024+(off&0x3ff)];
            return off<0x400 ? cell : (cell=openBus);
        }
        return rom_[(bank_%static_cast<unsigned>(rom_.size()/2048))*2048+(off&0x7ff)];
    }
    if(mapper_==Mapper::DPC&&off<0x80){
        if(off<0x40)return dpcReadPort(off);
        // The address-selected write window samples the bus even on a CPU read.
        dpcWritePort(off,openBus);return openBus;
    }
    if(mapper_==Mapper::M2K)return rom_[off&(rom_.size()-1)];
    if(mapper_==Mapper::M4K)return rom_[off];
    if(mapper_==Mapper::E0) {unsigned seg=off>>10;unsigned b=seg==3?7:e0Banks_[seg];return rom_[b*1024+(off&0x3ff)];}
    if(mapper_==Mapper::ThreeF) {unsigned b=off>=0x800?static_cast<unsigned>(rom_.size()/2048-1):bank_;return rom_[b*2048+(off&0x7ff)];}
    return rom_[bank_*4096+off];
}
void Cartridge::write(uint16_t a,uint8_t value) noexcept {
    if(mapper_==Mapper::DPC)dpcAdvanceRandom();
    if(mapper_==Mapper::Supercharger){scAccess(a,false,value);return;}
    hotspot(a);unsigned off=a&0xfff;
    if(mapper_==Mapper::DPC&&off<0x80){
        if(off<0x40)(void)dpcReadPort(off);else dpcWritePort(off,value);
        return;
    }
    if(mapper_==Mapper::FA2&&rom_.size()==28672&&off==0xff4){(void)fa2Access();return;}
    if(mapper_==Mapper::E7) {
        if(bank_==7 && off<0x400)cartridgeRam_[off]=value;
        if(off>=0x800 && off<0x900)cartridgeRam_[1024+e7RamBank_*256+(off&0xff)]=value;
    }
    if(mapper_==Mapper::CV && off>=0x400 && off<0x800)cartridgeRam_[off&0x3ff]=value;
    if(mapper_==Mapper::ThreeE && threeERamSelected_ && off>=0x400 && off<0x800)
        cartridgeRam_[threeERamBank_*1024+(off&0x3ff)]=value;
    if(mapper_==Mapper::FA&&off<=0xff)cartridgeRam_[off]=value;
    if(mapper_==Mapper::FA2&&off<=0xff)cartridgeRam_[off]=value;
    if((mapper_==Mapper::F8SC||mapper_==Mapper::F6SC||mapper_==Mapper::F4SC||mapper_==Mapper::EFSC||mapper_==Mapper::DFSC||mapper_==Mapper::BFSC)&&off<0x80)cartridgeRam_[off]=value;
}
void Cartridge::observeBusAddress(uint16_t address) noexcept {
    if(mapper_!=Mapper::Supercharger)return;
    address&=0x1fff;
    if(!scLastAddressValid_ || address!=scLastAddress_)++scDistinctAccesses_;
    if(scPending_ && scDistinctAccesses_>=scArmedAt_+5 && !(address&0x1000))scPending_=false;
    scLastAddress_=address;
    scLastAddressValid_=true;
}
void Cartridge::observeRead(uint16_t a) noexcept {
    a&=0x1fff;
    // Partial board address decoding: unconnected pins are don't-cares.
    if(mapper_==Mapper::UA){
        const unsigned selector=a&0x1260;
        if(selector==0x220)bank_=0;
        if(selector==0x240)bank_=1;
    } else if(mapper_==Mapper::Mapper0840){
        if((a&0x1800)==0x800)bank_=(a>>6)&1;
    } else if(mapper_==Mapper::SB){
        if((a&0x1800)==0x800)bank_=a&static_cast<unsigned>(rom_.size()/4096-1);
    } else if(mapper_==Mapper::X07){
        if((a&0x180f)==0x80d)bank_=(a>>4)&15;
        else if((a&0x1880)==0&&bank_>=14)bank_=14+((a>>6)&1);
    }
}
void Cartridge::observeWrite(uint16_t a,uint8_t value) noexcept {
    observeRead(a);
    if(mapper_==Mapper::ThreeE) {
        // Only exact $3E/$3F mirrors, not every address in the $00-$3F range.
        if((a&0xff)==0x3e){threeERamSelected_=true;threeERamBank_=value&31u;}
        if((a&0xff)==0x3f){threeERamSelected_=false;bank_=value%static_cast<unsigned>(rom_.size()/2048);}
    }
    if(mapper_==Mapper::ThreeF && (a&0x1fff)<=0x003f)bank_=value%static_cast<unsigned>(rom_.size()/2048);


}
// FE hardware arms on a read/write to $01FE.  The next bus access's DATA
// lines choose the bank, rather than the trigger address itself selecting it.
void Cartridge::afterAccess(uint16_t a,uint8_t busValue) noexcept {
    if(mapper_!=Mapper::FE)return;
    if(fePending_){bank_=((busValue>>5)^7u)&1u;fePending_=false;}
    else if((a&0x1fff)==0x01fe)fePending_=true;
}
void MemoryBus::accessClock(bool isRead) noexcept {
    pendingStall_=0;
    if(!timed_)return;
    // The NMOS 6507 RDY input halts on READ cycles, not on the preceding
    // write to WSYNC.  Charging the wait to the *next* read makes the
    // sequence of TIA register writes and bank-switch hotspot reads visible
    // at their actual relative beam positions.  WSYNC written during RMW
    // may therefore still allow the following write to take place.
    if(isRead && tia_.wsync()) {
        unsigned clocks=228u-tia_.colorClock();
        // The CPU is clocked at one third of the TIA frequency.  After RSYNC
        // it may not land exactly on the horizontal boundary; resume on the
        // first CPU clock at or after the crossing, without clock rewind.
        unsigned cycles=(clocks+2u)/3u;
        pendingStall_=cycles;
        riot_.tick(cycles);
        cartridge_.tickCpu(cycles);
        tia_.clock(cycles*3u);
        tia_.clearWsync();
    }
    riot_.tick(1);
    cartridge_.tickCpu(1);
    tia_.clock(3);
    ++accessCycles_;
}
void MemoryBus::recordTrace(uint16_t address,uint8_t value,bool read) noexcept {
    if(!tracing_)return;
    trace_.push_back({address,value,read,pendingStall_,tia_.scanline(),
                      tia_.colorClock(),tia_.elapsedColorClocks()});
}
void MemoryBus::finishInstruction(unsigned cycles) noexcept {
    timed_=false;
    // No cycle rewind: if an opcode emitted more reads/writes than its budget,
    // Use a non-negative runtime in this approximated timing model.
    if(cycles>accessCycles_) {riot_.tick(cycles-accessCycles_);cartridge_.tickCpu(cycles-accessCycles_);
      tia_.clock(3*(cycles-accessCycles_));}
}
uint8_t MemoryBus::read(uint16_t a) noexcept {
    accessClock(true);a&=0x1fff;
    cartridge_.observeBusAddress(a);
    if(!(a&0x1000))cartridge_.observeRead(a);
    uint8_t value=lastData_;
    if(a&0x1000)value=cartridge_.read(a,lastData_);
    else if((a&0x0080)==0){
        // Some TIA input/collision data lines float rather than drive a bit.
        unsigned reg=a&15;
        uint8_t mask=reg==6?0x80:(reg<=7?0xc0:(reg<=13?0x80:0x00));
        value=static_cast<uint8_t>((lastData_&~mask)|(tia_.readRegister(a)&mask));
    } else if((a&0x0200)==0)value=riot_.readRam(a);
    else value=riot_.readIo(a);
    lastData_=value;
    recordTrace(a,value,true);
    cartridge_.afterAccess(a,value);
    return value;
}
void MemoryBus::write(uint16_t a,uint8_t v) noexcept {
    accessClock(false);lastData_=v;a&=0x1fff;
    cartridge_.observeBusAddress(a);
    recordTrace(a,v,false);
    if(!(a&0x1000))cartridge_.observeWrite(a,v);
    if(a&0x1000){cartridge_.write(a,v);cartridge_.afterAccess(a,v);return;}
    if((a&0x0080)==0){
        tia_.writeRegister(a,v);
        // Timed writes take effect at the end of a CPU cycle. A WSYNC
        // strobe coincident with HBLANK is already satisfied by that edge.
        if(timed_ && (a&0x3f)==2 && tia_.colorClock()==0)tia_.clearWsync();
        cartridge_.afterAccess(a,v);return;
    }
    if((a&0x0200)==0){riot_.writeRam(a,v);cartridge_.afterAccess(a,v);return;}
    riot_.writeIo(a,v);
    tia_.setKeypadRows(riot_.portAPins());
    cartridge_.afterAccess(a,v);
}
// RIOT-6532: the timer's programmed prescaler is NOT destroyed on wrap.
// After underflow it runs at one CPU clock per tick while the TimerBit is
// latched. Reading INTIM clears that bit (except in the exact wrap cycle)
// and the programmed divider becomes active again.
bool KidVidTransport::mount(const uint8_t* levels,const int16_t* voice,size_t count,unsigned rate) noexcept {
    if(!levels||!count||count>kMaxSamples||!rate||rate>192000)return false;
    if(std::any_of(levels,levels+count,[](uint8_t value){return value>1;}))return false;
    try {
        std::vector<uint8_t> digital(levels,levels+count);
        std::vector<int16_t> audio;
        if(voice)audio.assign(voice,voice+count);
        levels_.swap(digital);voice_.swap(audio);std::vector<uint64_t>().swap(edges_);
        edgeMode_=false;duration_=count;rate_=rate;voiceRate_=rate;playEnabled_=true;rewind();return true;
    } catch(...) {return false;}
}
bool KidVidTransport::mountWav(const uint8_t* bytes,size_t length,unsigned dataChannel,
                                 int16_t low,int16_t high,bool invert) noexcept {
    // Explicit comparator parameters are in signed-16 normalized units;
    // original circuit thresholds must come from measurements.
    detail::PcmWave wav;
    if(dataChannel>1||low>=high||!detail::parsePcmWave(bytes,length,2,kMaxSamples,wav))return false;
    const auto count=wav.frames;
    const auto rate=wav.rate;
    try {
        std::vector<uint8_t> digital(count);
        std::vector<int16_t> voice(count);
        bool level=!invert; // initial released pin until first measured threshold crossing
        for(size_t i=0;i<count;++i){
            const int16_t v=wav.sample(i,dataChannel);
            if(v>=high)level=true;
            else if(v<=low)level=false;
            digital[i]=uint8_t(level!=invert);
            voice[i]=wav.sample(i,1-dataChannel);
        }
        // Commit only after complete parsing and allocation; preserve mounted
        // tape and transport state if a malformed capture is rejected.
        levels_.swap(digital);voice_.swap(voice);std::vector<uint64_t>().swap(edges_);
        edgeMode_=false;duration_=count;rate_=rate;voiceRate_=rate;playEnabled_=true;rewind();return true;
    } catch(...) {return false;}
}
bool KidVidTransport::mountEdges(const uint64_t* edges,size_t edgeCount,uint64_t duration,
                                   unsigned tickRate,bool initialHigh,const int16_t* voice,
                                   size_t voiceCount,unsigned voiceRate) noexcept {
    if(!duration||duration>SIZE_MAX||!tickRate||tickRate>kMaxEdgeRate||
       edgeCount>kMaxEdges||(edgeCount&&!edges)||voiceCount>kMaxSamples||
       (voiceCount&&(!voice||!voiceRate||voiceRate>192000))||
       (!voiceCount&&(voice||voiceRate)))return false;
    uint64_t last=0;
    for(size_t i=0;i<edgeCount;++i){if(edges[i]<=last||edges[i]>=duration)return false;last=edges[i];}
    try {
        std::vector<uint64_t> transitions;
        if(edgeCount)transitions.assign(edges,edges+edgeCount);
        std::vector<int16_t> audio;
        if(voiceCount)audio.assign(voice,voice+voiceCount);
        edges_.swap(transitions);voice_.swap(audio);std::vector<uint8_t>().swap(levels_);
        edgeMode_=true;duration_=static_cast<size_t>(duration);rate_=tickRate;
        voiceRate_=voiceRate;initialHigh_=initialHigh;playEnabled_=true;rewind();return true;
    }catch(...){return false;}
}
void KidVidTransport::eject() noexcept {
    std::vector<uint8_t>().swap(levels_);std::vector<int16_t>().swap(voice_);
    std::vector<uint64_t>().swap(edges_);rate_=voiceRate_=0;duration_=0;
    edgeMode_=false;initialHigh_=true;playEnabled_=true;rewind();
}
void KidVidTransport::rewind() noexcept {
    cursor_=edgeIndex_=voiceCursor_=0;tapePhase_=voicePhase_=0;clockHz_=0;
    edgeHigh_=initialHigh_;clearAudio();
}
void KidVidTransport::tick(bool motor,unsigned colorHz) noexcept {
    if(!mounted()||!colorHz)return;
    // Preserve the elapsed fraction of a capture tick when the emulated
    // television clock changes. No tape movement occurs while stopped.
    if(clockHz_&&clockHz_!=colorHz){
        tapePhase_=tapePhase_*colorHz/clockHz_;
        voicePhase_=voicePhase_*colorHz/clockHz_;
        audioPhase_=audioPhase_*colorHz/clockHz_;
    }
    clockHz_=colorHz;
    motor=motor&&playEnabled_;
    if(motor&&!atEnd()){
        tapePhase_+=3ull*rate_;
        const uint64_t delta=tapePhase_/colorHz;
        tapePhase_%=colorHz;
        cursor_+=static_cast<size_t>(std::min<uint64_t>(delta,duration_-cursor_));
        if(edgeMode_){
            while(edgeIndex_<edges_.size()&&edges_[edgeIndex_]<=cursor_){edgeHigh_=!edgeHigh_;++edgeIndex_;}
            if(voiceCursor_<voice_.size()){
                voicePhase_+=3ull*voiceRate_;
                const uint64_t voiceDelta=voicePhase_/colorHz;
                voicePhase_%=colorHz;
                voiceCursor_+=static_cast<size_t>(std::min<uint64_t>(voiceDelta,voice_.size()-voiceCursor_));
            }
        }
    }
    // Original accessory has a separate speaker. Time-synchronous voice
    // resampling is independent of capture resolution and console CPU rate.
    const size_t voicePosition=edgeMode_?voiceCursor_:cursor_;
    audioPhase_+=3ull*Tia::kAudioSampleRate;
    while(audioPhase_>=colorHz){
        audioPhase_-=colorHz;
        const int16_t value=motor&&!atEnd()&&voicePosition<voice_.size()?voice_[voicePosition]:0;
        if(audioCount_==audio_.size()){audioHead_=(audioHead_+1)%audio_.size();--audioCount_;}
        audio_[(audioHead_+audioCount_)%audio_.size()]=value;++audioCount_;
    }
}
size_t KidVidTransport::readAudio(int16_t* output,size_t capacity) noexcept {
    if(!output)return 0;
    const auto count=std::min(capacity,audioCount_);
    for(size_t i=0;i<count;++i)output[i]=audio_[(audioHead_+i)%audio_.size()];
    audioHead_=(audioHead_+count)%audio_.size();audioCount_-=count;return count;
}
void Riot6532::reset() noexcept {
    kidVid_.clearAudio();ram_.fill(0);swcha_=0xff;swacnt_=0;swchb_=0x0b;swbcnt_=0;
    // Power-on RIOT timer runs even before software initializes TIMxT.
    // Its silicon power-on value is undefined; use a deterministic zero
    // with the native 1024-clock default phase instead of never running.
    timer_=0;interrupt_=0;divider_=1024;countdown_=1024;
    underflow_=wrappedThisCycle_=false;running_=true;
    pa7PositiveEdge_=false;pa7Sync1_=pa7Previous_=true;
}
bool Riot6532::samplePA7() const noexcept {
    return (!(swacnt_&0x80)||(swcha_&0x80))&&!input_.ports[0].right&&
        !(input_.paddles[0].connected&&input_.paddles[0].fire);
}
void Riot6532::tick(unsigned count) noexcept {
    while(count--) {
        if(kidVid_.mounted())kidVid_.tick(kidVidMotor(),palTiming_?3546895u:3579545u);
        // PA7 passes through two synchronizer stages. A detected edge latches
        // INSTAT bit 6 until INSTAT (not INTIM) is read.
        const bool settled=pa7Sync1_;
        pa7Sync1_=samplePA7();
        if(settled!=pa7Previous_ && settled==pa7PositiveEdge_)interrupt_|=0x40;
        pa7Previous_=settled;
        wrappedThisCycle_=false;
        if(!running_)continue;
        // On TIMxT write the first decrement occurs one CPU cycle later,
        // then every prescaled interval. The divider phase continues during
        // the fast post-underflow period, matching M6532's subtimer model.
        const bool prescaleEdge=(--countdown_==0);
        if(prescaleEdge)countdown_=divider_;
        if(interrupt_&0x80){
            --timer_;wrappedThisCycle_=timer_==0xff;
        } else if(prescaleEdge) {
            if(timer_==0) {
                timer_=0xff;underflow_=true;wrappedThisCycle_=true;
                interrupt_|=0x80;
            } else --timer_;
        }
    }
}
uint8_t Riot6532::portAPins() const noexcept {
        uint8_t v=0xff;
        for(int p=0;p<2;++p) {int shift=p==0?4:0;
            // SWCHA is active LOW: P0 D7/right D6/left D5/down D4/up;
            // P1 D3/right D2/left D1/down D0/up.
            if(input_.ports[p].right)v&=static_cast<uint8_t>(~(8u<<shift));
            if(input_.ports[p].left)v&=static_cast<uint8_t>(~(4u<<shift));
            if(input_.ports[p].down)v&=static_cast<uint8_t>(~(2u<<shift));
            if(input_.ports[p].up)v&=static_cast<uint8_t>(~(1u<<shift));
        }
        static constexpr uint8_t paddleBits[4]={0x80,0x40,0x08,0x04};
        for(unsigned i=0;i<4;++i)
            if(input_.paddles[i].connected && input_.paddles[i].fire)
                v=static_cast<uint8_t>(v&~paddleBits[i]);
        // The right port is occupied by Kid Vid. Its pin 4 drives SWCHA D3;
        // the remaining external pins are released, including motor pin 1.
        if(kidVid_.mounted())v=static_cast<uint8_t>((v|0x0f)&(kidVid_.dataHigh()?0xff:0xf7));
        // Port A pins are wired to controller signals. An externally grounded
        // line reads low even if a configured output is driving high.
        return static_cast<uint8_t>((swcha_|static_cast<uint8_t>(~swacnt_))&v);

}
uint8_t Riot6532::readIo(uint16_t a) noexcept {
    switch(a&0x7) {
    case 0:return portAPins();
    case 1:return swacnt_;
    case 2:{uint8_t val=0xff;if(input_.console.reset)val&=~1u;if(input_.console.select)val&=~2u;
        if(secam_||!input_.console.color)val&=~8u;
        if(!input_.console.p0Expert)val&=~0x40u;
        if(!input_.console.p1Expert)val&=~0x80u;
        return (val&static_cast<uint8_t>(~swbcnt_))|(swchb_&swbcnt_);}
    case 3:return swbcnt_;
    case 4:case 6: {
        if(!wrappedThisCycle_){
            interrupt_&=static_cast<uint8_t>(~0x80u);
            underflow_=false; // phase was already running throughout fast mode
        }
        return timer_;
    }
    case 5:case 7:{uint8_t result=interrupt_;interrupt_&=static_cast<uint8_t>(~0x40u);return result;}
    default:return 0xff;
    }
}
void Riot6532::writeIo(uint16_t a,uint8_t v) noexcept {
    // A4 selects timer writes; A2 selects timer/edge register bank; A0
    // chooses PA7 edge polarity on edge-register writes.
    unsigned r=a&0x1f;
    if(r&0x04){
        if(r&0x10){
            timer_=v;static constexpr unsigned intervals[4]={1,8,64,1024};
            divider_=intervals[r&3];countdown_=1;
            // The underflow latch has priority if the timer is reloaded on
            // the same clock as a zero-to-FF transition. Subsequent clocks
            // continue in fast mode until a non-wrap timer read/write.
            if(!wrappedThisCycle_)interrupt_&=static_cast<uint8_t>(~0x80u);
            underflow_=(interrupt_&0x80)!=0;running_=true;
        } else pa7PositiveEdge_=(r&1u)!=0;
        return;
    }
    switch(r&3) {
        case 0:swcha_=v;break;
        case 1:swacnt_=v;break;
        case 2:swchb_=v;break;
        case 3:swbcnt_=v;break;
    }
}
Core::Core():bus_(tia_,riot_,cartridge_){}
Core::Core(const Core& o):cpu_(o.cpu_),tia_(o.tia_),riot_(o.riot_),cartridge_(o.cartridge_),bus_(tia_,riot_,cartridge_,o.bus_),input_(o.input_),state_(o.state_){}
void Core::superchargerHandoff() noexcept {
    if(cartridge_.mapper()!=Cartridge::Mapper::Supercharger || cartridge_.superchargerFirmwareInstalled())return;
    const auto entry=cartridge_.superchargerEntry();
    const auto control=cartridge_.superchargerControl();
    // Decoded cassette compatibility mode: reproduce documented loader handoff,
    // not firmware execution. Deterministic accumulator seed for reproducibility.
    for(unsigned a=4;a<=0x2c;++a)tia_.writeRegister(a,0);
    for(unsigned a=0x81;a<=0x9d;++a)riot_.writeRam(a,0);
    riot_.writeRam(0x80,control);
    constexpr uint8_t stub[]={0xcd,0xf8,0xff,0x4c};
    for(unsigned i=0;i<4;++i)riot_.writeRam(0xfa+i,stub[i]);
    riot_.writeRam(0xfe,entry&255);riot_.writeRam(0xff,entry>>8);
    cpu_.pc_=entry;cpu_.a_=static_cast<uint8_t>(entry^(entry>>8)^control);
    cpu_.x_=cpu_.sp_=0xff;cpu_.y_=0;cpu_.p_=0x26;
    cartridge_.completeSuperchargerHandoff();
}
void Core::initialize() noexcept {riot_.kidVid().eject();tia_.reset();riot_.reset();bus_.resetLatch();cartridge_.eject();input_={};setInput(input_);state_=State::Ready;cpu_.reset(bus_);}
bool Core::loadRom(const std::vector<uint8_t>& data,Cartridge::Mapper mapper,std::string* error) {
    if(!cartridge_.load(data,mapper,error))return false;
    riot_.kidVid().eject();tia_.reset();riot_.reset();bus_.resetLatch();cpu_.reset(bus_);superchargerHandoff();setInput(input_);state_=State::Running;return true;
}
void Core::reset() noexcept {if(state_==State::Stopped)return;tia_.reset();riot_.reset();bus_.resetLatch();cartridge_.reset();cpu_.reset(bus_);superchargerHandoff();setInput(input_);}
void Core::shutdown() noexcept {riot_.kidVid().eject();cartridge_.eject();state_=State::Stopped;}
void Core::pause() noexcept {if(state_==State::Running||state_==State::Ready)state_=State::Paused;}
void Core::resume() noexcept {if(state_==State::Paused)state_=cartridge_.present()?State::Running:State::Ready;}
void Core::setInput(const InputState& v) noexcept {
    input_=v;
    InputState pins=input_;
    // A driving controller occupies the complete connector. Its 16 detents
    // repeat a two-bit Gray code on DE-9 pins 1/2 (up/down), with pin 6 fire.
    for(unsigned port=0;port<2;++port){
        const auto& wheel=input_.driving[port];
        if(!wheel.connected)continue;
        static constexpr uint8_t grounded[4]={0,1,3,2};
        const auto mask=grounded[wheel.position&3u];
        auto& joy=pins.ports[port];joy={};
        joy.up=(mask&1u)!=0;joy.down=(mask&2u)!=0;joy.fire=wheel.fire;
        pins.paddles[2*port].connected=false;
        pins.paddles[2*port+1].connected=false;
    }
    for(unsigned port=0;port<2;++port)if(input_.keypads[port].connected){
        pins.ports[port]={};pins.paddles[2*port].connected=false; pins.paddles[2*port+1].connected=false;
    }
    for(unsigned port=0;port<2;++port){
        if(input_.driving[port].connected||input_.keypads[port].connected)pins.boosters[port]={};
        if(pins.boosters[port].connected){
            pins.paddles[2*port].connected=pins.paddles[2*port+1].connected=false;
        }
    }
    // Explicit light gun connection owns the complete port. The XG-1
    // trigger is grounded when released; pressing it releases pin 1 high.
    for(unsigned port=0;port<2;++port)if(input_.lightGuns[port].connected){
        pins.ports[port]={};pins.ports[port].up=!input_.lightGuns[port].trigger;
        pins.keypads[port]={};pins.driving[port]={};pins.boosters[port]={};
        pins.paddles[2*port]={};pins.paddles[2*port+1]={};
    }
    if(riot_.kidVid().mounted()){
        pins.lightGuns[1]={};pins.ports[1]={};pins.keypads[1]={};pins.driving[1]={};pins.boosters[1]={};
        pins.paddles[2].connected=pins.paddles[3].connected=false;
    }
    riot_.setInput(pins);tia_.setInput(pins,riot_.portAPins());
}
unsigned Core::stepInstruction() noexcept {
    if(state_!=State::Running||cpu_.jammed())return 0;
    if(cartridge_.superchargerFastEntry(cpu_.programCounter()) && cartridge_.selectSuperchargerLoad(riot_.readRam(0xfa)))superchargerHandoff();
    const uint64_t startClock=tia_.elapsedColorClocks();
    bus_.beginInstruction();
    const unsigned nominal=cpu_.step(bus_);
    bus_.finishInstruction(nominal);
    // A nonrepresentative opcode can currently issue more bus accesses than
    // its nominal table cycle count. Always charge the *actual* color clocks
    // advanced, so frame pacing never drifts from the devices' clock domain.
    // An opcode-by-opcode NMOS bus-cycle audit remains a separate task.
    return static_cast<unsigned>((tia_.elapsedColorClocks()-startClock)/3);
}
unsigned Core::stepFrame() noexcept {
    if(state_!=State::Running)return 0;
    // Visible-region-only raster with a timebox to avoid hangs on malformed ROMs.
    const unsigned frameCycles=76*tia_.linesPerFrame()*(tia_.completedFrames()?2u:1u);
    unsigned consumed=0;
    while(consumed<frameCycles&&!cpu_.jammed()) {
        unsigned n=stepInstruction();if(!n)break;consumed+=n;
        if(tia_.takeFrameEvent())break;
    }
    return consumed;
}
} // namespace cipher2600
