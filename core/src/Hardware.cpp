#include "Cipher2600/Hardware.hpp"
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
bool e0Pattern(const Bytes& b) {
    return occurs(b,{0x8d,0xe0,0x1f}) || occurs(b,{0xad,0xe0,0x1f}) ||
           occurs(b,{0xad,0xe9,0xff}) || occurs(b,{0xad,0xed,0xff}) ||
           occurs(b,{0x8d,0xe9,0xff}) || occurs(b,{0x0c,0xe0,0x1f});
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
    occurs(b,{0xd0,0xfb,0x20,0x68,0xfe});}
bool uaPattern(const Bytes& b){return occurs(b,{0x8d,0x40,0x02})||occurs(b,{0xad,0x40,0x02});}
bool econoPattern(const Bytes& b){return occurs(b,{0xad,0x00,0x08},2)||occurs(b,{0xad,0x40,0x08},2)||occurs(b,{0x2c,0x00,0x08},2);}
bool efPattern(const Bytes& b){return occurs(b,{0x0c,0xe0,0xff}) || occurs(b,{0xad,0xe0,0xff}) ||
    occurs(b,{0xad,0xe0,0x1f}) || (b.size()>=8 && std::equal(b.end()-8,b.end()-4,"EFEF"));}
}

namespace cipher2600 {
void Cartridge::dpcAdvanceRandom() noexcept {
    const unsigned x=((dpcRandom_>>7)^(dpcRandom_>>5)^(dpcRandom_>>4)^(dpcRandom_>>3))&1;
    dpcRandom_=static_cast<uint8_t>((dpcRandom_<<1)|(x^1));
}
void Cartridge::eject() noexcept {scTapePCM_.clear();scAuthenticTapeMode_=false;rom_.clear();mapper_=Mapper::None;bank_=0;e0Banks_={{4,5,6}};e7RamBank_=0;threeERamSelected_=false;threeERamBank_=0;cartridgeRam_.fill(0);dpcTop_.fill(0);dpcBottom_.fill(0);dpcFlag_.fill(0);dpcCounter_.fill(0);dpcMusic_.fill(false);dpcRandom_=1;fePending_=false;dpcOscPhase_=0;scMemory_.fill(0);scHeader_.fill(0);scBank_={{2,3}};scWriteEnabled_=scPending_=scBootVector_=false;scHold_=0;scDistinctAccesses_=scArmedAt_=0;scLastAddress_=0;scLastAddressValid_=false;scCpuCycles_=0;scTapeStarted_=false;scTapeStartCycle_=0;if(mapper_==Mapper::Supercharger&&rom_.size()>=8448)selectSuperchargerLoad(rom_[8192+5]);}
void Cartridge::reset() noexcept {bank_=(mapper_==Mapper::F8||mapper_==Mapper::F8SC||mapper_==Mapper::DPC)?1:((mapper_==Mapper::F6||mapper_==Mapper::F6SC)?3:((mapper_==Mapper::F4||mapper_==Mapper::F4SC)?7:(mapper_==Mapper::FA?2:(mapper_==Mapper::FA2?static_cast<unsigned>(rom_.size()/4096-1):0))));e0Banks_={{4,5,6}};e7RamBank_=0;threeERamSelected_=false;threeERamBank_=0;cartridgeRam_.fill(0);dpcTop_.fill(0);dpcBottom_.fill(0);dpcFlag_.fill(0);dpcCounter_.fill(0);dpcMusic_.fill(false);dpcRandom_=1;fePending_=false;dpcOscPhase_=0;scMemory_.fill(0);scHeader_.fill(0);scBank_={{2,3}};scWriteEnabled_=scPending_=scBootVector_=false;scHold_=0;scDistinctAccesses_=scArmedAt_=0;scLastAddress_=0;scLastAddressValid_=false;scCpuCycles_=0;scTapeStarted_=false;scTapeStartCycle_=0;
    if(mapper_==Mapper::Supercharger && rom_.size()>=8448){
        if(scFirmwareInstalled_)std::copy(scFirmware_.begin(),scFirmware_.end(),scMemory_.begin()+6144);
        selectSuperchargerLoad(rom_[8192+5]);
    }
}
bool Cartridge::load(const std::vector<uint8_t>& bytes,Mapper forced,std::string* error) {
    if(bytes.empty()||bytes.size()>512*1024) {if(error)*error="ROM size must be 1 to 524288 bytes";return false;}
    Mapper type=forced;
    if(type==Mapper::None) {
        switch(bytes.size()) {
        case 2048:type=Mapper::M2K;break;
        case 4096:type=Mapper::M4K;break;
        case 8192:
            // Do not promote repeated 4K images: both halves are one ROM.
            if(std::equal(bytes.begin(),bytes.begin()+4096,bytes.begin()+4096))type=Mapper::M4K;
            else if(scPattern(bytes))type=Mapper::F8SC;
            else if(e0Pattern(bytes))type=Mapper::E0;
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
        case 12288:type=Mapper::FA;break;
        case 24576:case 28672:type=Mapper::FA2;break;
        case 16384:type=scPattern(bytes)?Mapper::F6SC:(e7Pattern(bytes)?Mapper::E7:(threeE(bytes)?Mapper::ThreeE:Mapper::F6));break;
        case 32768:type=scPattern(bytes)?Mapper::F4SC:(threeE(bytes)?Mapper::ThreeE:(threeF(bytes)?Mapper::ThreeF:Mapper::F4));break;
        case 65536:
            if(threeE(bytes))type=Mapper::ThreeE;
            else if(threeF(bytes))type=Mapper::ThreeF;
            else if(bytes.size()>=8 && std::equal(bytes.end()-8,bytes.end()-4,"EFSC"))type=Mapper::EFSC;
            else if(efPattern(bytes))type=scPattern(bytes)?Mapper::EFSC:Mapper::EF;
            else type=Mapper::F0;
            break;
        default:
            if(bytes.size()%8448==0)type=Mapper::Supercharger;else {
            if(error)*error="Unrecognized cartridge hardware or ROM size";
            return false;}
        }
    }
    bool valid=(type==Mapper::Supercharger&&bytes.size()%8448==0&&bytes.size()<=512*1024)||(type==Mapper::M2K&&bytes.size()==2048)||(type==Mapper::M4K&&(bytes.size()==4096||bytes.size()==8192))||
      ((type==Mapper::F8||type==Mapper::F8SC||type==Mapper::E0||type==Mapper::FE||type==Mapper::UA||type==Mapper::Mapper0840)&&bytes.size()==8192)||
      (type==Mapper::ThreeF && bytes.size()>=8192 && bytes.size()<=512*1024 && bytes.size()%2048==0)||
      (type==Mapper::CV&&bytes.size()==2048)||
      (type==Mapper::DPC&&(bytes.size()==10240||bytes.size()==10495))||
      (type==Mapper::FA&&bytes.size()==12288)||
      (type==Mapper::ThreeE && bytes.size()>=8192 && bytes.size()<=512*1024 && bytes.size()%2048==0)||
      (type==Mapper::FA2&&(bytes.size()==24576||bytes.size()==28672))||
      ((type==Mapper::F6||type==Mapper::F6SC||type==Mapper::E7)&&bytes.size()==16384)||((type==Mapper::F4||type==Mapper::F4SC)&&bytes.size()==32768)||((type==Mapper::F0||type==Mapper::EF||type==Mapper::EFSC)&&bytes.size()==65536);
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
    rom_=bytes;mapper_=type;reset();
    if(mapper_==Mapper::Supercharger && !selectSuperchargerLoad(static_cast<unsigned>(rom_[8192+5]))) {
        eject();if(error)*error="Supercharger cassette does not contain a usable first load";return false;
    }
    return true;
}
// Advance DPC fetcher OSC based on elapsed 6507 clocks.  NTSC 18.4kHz
// nominal oscillator, integer phase; PAL pitch retiming remains future work.
void Cartridge::tickCpu(unsigned cycles) noexcept {
    if(mapper_==Mapper::Supercharger){scCpuCycles_+=cycles;return;}
    if(mapper_!=Mapper::DPC)return;
    dpcOscPhase_+=static_cast<uint64_t>(cycles)*18400;
    unsigned clocks=static_cast<unsigned>(dpcOscPhase_/1193192u);
    dpcOscPhase_%=1193192u;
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
    scTapePCM_.assign(samples,samples+count);
    scTapeRate_=sampleRate;
    scTapeStarted_=false;
    scAuthenticTapeMode_=true;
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
    // Raw PCM + real firmware must load the RAM themselves. Fast-start mode
    // still decodes the header directly for compatibility with .bin dumps.
    for(unsigned j=0; j<pages && !scAuthenticTapeMode_; ++j){
        const unsigned desc=scHeader_[16+j],bank=desc&3,page=(desc>>2)&7;
        if(bank<3){
            std::copy_n(rom_.begin()+static_cast<std::ptrdiff_t>(off+j*256),256,
                        scMemory_.begin()+static_cast<std::ptrdiff_t>(bank*2048+page*256));
        }
    }
    scBankConfiguration(scHeader_[2]);
    // Firmware startup begins in RAM-bank 2 / ROM-bank 3. The cassette
    // control byte is applied later by the firmware's own $1FF8 access.
    if(scFirmwareInstalled_)scBank_={{2,3}};
    // Compatibility mode uses a synthetic reset vector. Firmware mode
    // maps the supplied, executable 2KiB ROM and uses its own reset vector.
    scBootVector_=!scFirmwareInstalled_;
    return true;
}
void Cartridge::scAccess(uint16_t a,bool isRead,uint8_t value) noexcept {
    // The Supercharger write pulse is delayed by FIVE DISTINCT 6507 bus
    // addresses, not five CPU cycles and not five cartridge-only accesses.
    // Consecutive accesses to the same address count only once. All memory
    // regions contribute, including RIOT RAM and TIA registers.
    if(scPending_ && scDistinctAccesses_>scArmedAt_+5)scPending_=false;
    if(scPending_&&scWriteEnabled_&&scDistinctAccesses_==scArmedAt_+5){
        const unsigned half=(a&0x800)?1:0, bank=scBank_[half];
        if(bank<3)scMemory_[bank*2048+(a&0x7ff)]=scHold_;
        scPending_=false;
    }
    if(a==0x1ff8){scBankConfiguration(scHold_);scPending_=false;}
    else if((a&0xf00)==0 && (!scPending_||!scWriteEnabled_)){
        scHold_=static_cast<uint8_t>(a);scPending_=true;scArmedAt_=scDistinctAccesses_;
    }
    (void)isRead;(void)value;
}
void Cartridge::hotspot(uint16_t a) noexcept {
    a&=0x1fff;
    if((mapper_==Mapper::F8||mapper_==Mapper::F8SC)&&a>=0x1ff8&&a<=0x1ff9) bank_=a-0x1ff8;
    if((mapper_==Mapper::F6||mapper_==Mapper::F6SC)&&a>=0x1ff6&&a<=0x1ff9) bank_=a-0x1ff6;
    if((mapper_==Mapper::F4||mapper_==Mapper::F4SC)&&a>=0x1ff4&&a<=0x1ffb) bank_=a-0x1ff4;
    if(mapper_==Mapper::E0) {
        if(a>=0x1fe0&&a<=0x1fe7)e0Banks_[0]=a-0x1fe0;
        if(a>=0x1fe8&&a<=0x1fef)e0Banks_[1]=a-0x1fe8;
        if(a>=0x1ff0&&a<=0x1ff7)e0Banks_[2]=a-0x1ff0;
    }
    if(mapper_==Mapper::E7) {
        if(a>=0x1fe0&&a<=0x1fe7)bank_=a-0x1fe0;
        if(a>=0x1fe8&&a<=0x1feb)e7RamBank_=a-0x1fe8;
    }
    if(mapper_==Mapper::F0 && a==0x1ff0)bank_=(bank_+1)&15;
    if((mapper_==Mapper::EF||mapper_==Mapper::EFSC)&&a>=0x1fe0&&a<=0x1fef)bank_=a-0x1fe0;
    if(mapper_==Mapper::FA && a>=0x1ff8&&a<=0x1ffa)bank_=a-0x1ff8;
    if(mapper_==Mapper::FA2 && a>=0x1ff5 &&
       a<0x1ff5+rom_.size()/4096) bank_=static_cast<unsigned>(a-0x1ff5);

    // These hotspots are outside the cartridge's 4K window. They are
    // observed on both read and write cycles, before the normal bus decode.
    if(mapper_==Mapper::UA){if(a==0x0220)bank_=0; else if(a==0x0240)bank_=1;}
    if(mapper_==Mapper::Mapper0840){if(a==0x0800)bank_=0; else if(a==0x0840)bank_=1;}
}
uint8_t Cartridge::read(uint16_t a) noexcept {
    if(rom_.empty())return 0xff;
    if(mapper_==Mapper::Supercharger){
        unsigned off=a&0xfff;
        if(scAuthenticTapeMode_ && (a&0x1fff)==0x1ff9){
            if(!scTapeStarted_){scTapeStarted_=true;scTapeStartCycle_=scCpuCycles_;}
            const uint64_t hz=scPal_?3546895ull:3579545ull;
            const uint64_t idx=(scCpuCycles_-scTapeStartCycle_)*scTapeRate_*3ull/hz;
            return idx<scTapePCM_.size() ? (scTapePCM_[static_cast<size_t>(idx)]>=0?1:0) : 1;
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
    if(mapper_==Mapper::FA && off>=0x100&&off<=0x1ff)return cartridgeRam_[off&0xff];
    if(mapper_==Mapper::FA2 && off>=0x100 && off<0x200)return cartridgeRam_[off&0xff];
    if((mapper_==Mapper::F8SC||mapper_==Mapper::F6SC||mapper_==Mapper::F4SC||mapper_==Mapper::EFSC)&&off>=0x80&&off<=0xff)return cartridgeRam_[off&0x7f];
    if(mapper_==Mapper::E7) {
        if(off<0x800) {
            if(bank_==7 && off>=0x400)return cartridgeRam_[off&0x3ff];
            if(bank_==7)return 0xff; // E7 RAM lower 1KiB is write-only
            return rom_[bank_*2048+off];
        }
        if(off<0x900)return 0xff; // 256-byte RAM write window
        if(off<0xa00)return cartridgeRam_[1024+e7RamBank_*256+(off&0xff)];
        return rom_[7*2048+off-0x800];
    }
    if(mapper_==Mapper::CV) {
        if(off<0x400)return cartridgeRam_[off];
        if(off<0x800)return 0xff; // write-only RAM port
        return rom_[off-0x800];
    }
    if(mapper_==Mapper::ThreeE) {
        if(off>=0x800)return rom_[rom_.size()-2048+(off&0x7ff)];
        if(threeERamSelected_)return off<0x400 ? cartridgeRam_[threeERamBank_*1024+(off&0x3ff)] : 0xff;
        return rom_[(bank_%static_cast<unsigned>(rom_.size()/2048))*2048+(off&0x7ff)];
    }
    if(mapper_==Mapper::DPC && off<0x40){
        dpcAdvanceRandom();
        const unsigned i=off&7, function=(off>>3)&7;
        if((dpcCounter_[i]&0xff)==dpcTop_[i])dpcFlag_[i]=0xff;
        else if((dpcCounter_[i]&0xff)==dpcBottom_[i])dpcFlag_[i]=0;
        uint8_t value=0;
        if(function==0)value=i<4?dpcRandom_:dpcMusicAmplitude();
        else if(function==1)value=rom_[8192+(2047-(dpcCounter_[i]&2047))];
        else if(function==2)value=rom_[8192+(2047-(dpcCounter_[i]&2047))]&dpcFlag_[i];
        else if(function==7)value=dpcFlag_[i];
        if(i<5 || !dpcMusic_[i-5])dpcCounter_[i]=(dpcCounter_[i]-1)&2047;
        return value;
    }
    if(mapper_==Mapper::M2K)return rom_[off&0x7ff];
    if(mapper_==Mapper::M4K)return rom_[off];
    if(mapper_==Mapper::E0) {unsigned seg=off>>10;unsigned b=seg==3?7:e0Banks_[seg];return rom_[b*1024+(off&0x3ff)];}
    if(mapper_==Mapper::ThreeF) {unsigned b=off>=0x800?static_cast<unsigned>(rom_.size()/2048-1):bank_;return rom_[b*2048+(off&0x7ff)];}
    return rom_[bank_*4096+off];
}
void Cartridge::write(uint16_t a,uint8_t value) noexcept {
    if(mapper_==Mapper::Supercharger){scAccess(a,false,value);return;}
    hotspot(a);unsigned off=a&0xfff;
    if(mapper_==Mapper::DPC && off>=0x40 && off<0x80){
        dpcAdvanceRandom();
        const unsigned i=off&7,function=(off>>3)&7;
        if(function==0){dpcTop_[i]=value;dpcFlag_[i]=0;}
        else if(function==1)dpcBottom_[i]=value;
        else if(function==2)dpcCounter_[i]=(dpcCounter_[i]&0x700)|
            ((i>=5&&dpcMusic_[i-5])?dpcTop_[i]:value);
        else if(function==3){dpcCounter_[i]=((value&7u)<<8)|(dpcCounter_[i]&0xff);if(i>=5)dpcMusic_[i-5]=(value&0x10)!=0;}
        else if(function==6)dpcRandom_=1;
        return;
    }
    if(mapper_==Mapper::E7) {
        if(bank_==7 && off<0x400)cartridgeRam_[off]=value;
        if(off>=0x800 && off<0x900)cartridgeRam_[1024+e7RamBank_*256+(off&0xff)]=value;
    }
    if(mapper_==Mapper::CV && off>=0x400 && off<0x800)cartridgeRam_[off&0x3ff]=value;
    if(mapper_==Mapper::ThreeE && threeERamSelected_ && off>=0x400 && off<0x800)
        cartridgeRam_[threeERamBank_*1024+(off&0x3ff)]=value;
    if(mapper_==Mapper::FA&&off<=0xff)cartridgeRam_[off]=value;
    if(mapper_==Mapper::FA2&&off<=0xff)cartridgeRam_[off]=value;
    if((mapper_==Mapper::F8SC||mapper_==Mapper::F6SC||mapper_==Mapper::F4SC||mapper_==Mapper::EFSC)&&off<0x80)cartridgeRam_[off]=value;
}
void Cartridge::observeBusAddress(uint16_t address) noexcept {
    if(mapper_!=Mapper::Supercharger)return;
    address&=0x1fff;
    if(!scLastAddressValid_ || address!=scLastAddress_)++scDistinctAccesses_;
    scLastAddress_=address;
    scLastAddressValid_=true;
}
void Cartridge::observeRead(uint16_t a) noexcept {

    // These hotspots are outside the cartridge's 4K window. They are
    // observed on both read and write cycles, before the normal bus decode.
    if(mapper_==Mapper::UA){if(a==0x0220)bank_=0; else if(a==0x0240)bank_=1;}
    if(mapper_==Mapper::Mapper0840){if(a==0x0800)bank_=0; else if(a==0x0840)bank_=1;}
}
void Cartridge::observeWrite(uint16_t a,uint8_t value) noexcept {
    if(mapper_==Mapper::UA){if((a&0x1fff)==0x0220)bank_=0; else if((a&0x1fff)==0x0240)bank_=1;}
    if(mapper_==Mapper::Mapper0840){if((a&0x1fff)==0x0800)bank_=0; else if((a&0x1fff)==0x0840)bank_=1;}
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
        tia_.setDpcMusicSample(cartridge_.dpcMusicAmplitude(),cartridge_.dpcMusicEnabled());
        tia_.clock(cycles*3u);
        tia_.clearWsync();
    }
    riot_.tick(1);
    cartridge_.tickCpu(1);
    tia_.setDpcMusicSample(cartridge_.dpcMusicAmplitude(),cartridge_.dpcMusicEnabled());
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
      tia_.setDpcMusicSample(cartridge_.dpcMusicAmplitude(),cartridge_.dpcMusicEnabled());
      tia_.clock(3*(cycles-accessCycles_));}
}
uint8_t MemoryBus::read(uint16_t a) noexcept {
    accessClock(true);a&=0x1fff;
    cartridge_.observeBusAddress(a);
    if(!(a&0x1000))cartridge_.observeRead(a);
    uint8_t value=lastData_;
    if(a&0x1000)value=cartridge_.read(a);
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
    if((a&0x0080)==0){tia_.writeRegister(a,v);cartridge_.afterAccess(a,v);return;}
    if((a&0x0200)==0){riot_.writeRam(a,v);cartridge_.afterAccess(a,v);return;}
    riot_.writeIo(a,v);
    cartridge_.afterAccess(a,v);
}
// RIOT-6532: the timer's programmed prescaler is NOT destroyed on wrap.
// After underflow it runs at one CPU clock per tick while the TimerBit is
// latched. Reading INTIM clears that bit (except in the exact wrap cycle)
// and the programmed divider becomes active again.
void Riot6532::reset() noexcept {
    ram_.fill(0);swcha_=0xff;swacnt_=0;swchb_=0x0b;swbcnt_=0;
    // Power-on RIOT timer runs even before software initializes TIMxT.
    // Its silicon power-on value is undefined; use a deterministic zero
    // with the native 1024-clock default phase instead of never running.
    timer_=0;interrupt_=0;divider_=1024;countdown_=1024;
    underflow_=wrappedThisCycle_=false;running_=true;
    pa7PositiveEdge_=false;pa7Sync1_=pa7Previous_=true;
}
bool Riot6532::samplePA7() const noexcept {
    // PA7 edge detector must observe the physical pin. SWACNT output-high
    // cannot override an externally grounded joystick line (SWCHA reads
    // already model that electrical wired-AND behavior).
    const bool drivenHigh=(swacnt_ & 0x80)==0 || (swcha_ & 0x80)!=0;
    return drivenHigh && !input_.ports[0].right; // PA7 = right on player 1.
}
void Riot6532::tick(unsigned count) noexcept {
    while(count--) {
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
uint8_t Riot6532::readIo(uint16_t a) noexcept {
    switch(a&0x7) {
    case 0: {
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
        // Port A pins are wired to controller signals. An externally grounded
        // line reads low even if a configured output is driving high.
        return static_cast<uint8_t>((swcha_|static_cast<uint8_t>(~swacnt_))&v);
    }
    case 1:return swacnt_;
    case 2:{uint8_t val=0xff;if(input_.console.reset)val&=~1u;if(input_.console.select)val&=~2u;
        if(!input_.console.color)val&=~8u;
        if(input_.console.p0Expert)val&=~0x40u;
        if(input_.console.p1Expert)val&=~0x80u;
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
            underflow_=wrappedThisCycle_=false;
            interrupt_&=static_cast<uint8_t>(~0x80u);running_=true;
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
void Core::initialize() noexcept {tia_.reset();riot_.reset();bus_.resetLatch();cartridge_.eject();input_={};state_=State::Ready;cpu_.reset(bus_);}
bool Core::loadRom(const std::vector<uint8_t>& data,Cartridge::Mapper mapper,std::string* error) {
    if(!cartridge_.load(data,mapper,error))return false;
    tia_.reset();riot_.reset();bus_.resetLatch();cpu_.reset(bus_);setInput(input_);state_=State::Running;return true;
}
void Core::reset() noexcept {if(state_==State::Stopped)return;tia_.reset();riot_.reset();bus_.resetLatch();cartridge_.reset();cpu_.reset(bus_);setInput(input_);}
void Core::shutdown() noexcept {cartridge_.eject();state_=State::Stopped;}
void Core::pause() noexcept {if(state_==State::Running||state_==State::Ready)state_=State::Paused;}
void Core::resume() noexcept {if(state_==State::Paused)state_=cartridge_.present()?State::Running:State::Ready;}
void Core::setInput(const InputState& v) noexcept {input_=v;tia_.setInput(input_);riot_.setInput(input_);}
unsigned Core::stepInstruction() noexcept {
    if(state_!=State::Running||cpu_.jammed())return 0;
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
    const unsigned frameCycles=76*tia_.linesPerFrame();
    unsigned consumed=0;
    while(consumed<frameCycles&&!cpu_.jammed()) {
        unsigned n=stepInstruction();if(!n)break;consumed+=n;
        if(tia_.takeFrameEvent() && consumed>76*20)break;
    }
    return consumed;
}
} // namespace cipher2600
