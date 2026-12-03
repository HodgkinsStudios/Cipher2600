#pragma once
// Internal RIFF reader shared by the accessory and its host capture tool.
// Integer PCM only; samples normalized to signed 16-bit using the most
// significant bits. No resampling, channel synthesis or codec guesses.
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace cipher2600::detail {
struct PcmWave {
    const uint8_t* data=nullptr;
    size_t frames=0;
    unsigned rate=0,channels=0,bits=0,align=0;
    int16_t sample(size_t frame,unsigned channel) const noexcept {
        const auto* p=data+frame*align+channel*(bits/8);
        if(bits==8)return static_cast<int16_t>((int(*p)-128)*256);
        // PCM samples are little endian; for extensible validBits smaller
        // than the container, the valid sample is left-aligned per WAVE.
        p+=bits/8-2;
        const int v=int(p[0])|(int(p[1])<<8);
        return static_cast<int16_t>(v>=32768?v-65536:v);
    }
};
inline unsigned waveU16(const uint8_t* p) noexcept {return unsigned(p[0])|(unsigned(p[1])<<8);}
inline uint32_t waveU32(const uint8_t* p) noexcept {return uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24);}
inline bool parsePcmWave(const uint8_t* bytes,size_t length,unsigned channels,size_t maxFrames,PcmWave& result) noexcept {
    if(!bytes||length<12||std::memcmp(bytes,"RIFF",4)||std::memcmp(bytes+8,"WAVE",4)||uint64_t(waveU32(bytes+4))+8!=length)return false;
    const uint8_t* fmt=nullptr;const uint8_t* data=nullptr;
    size_t fmtSize=0,dataSize=0;
    for(size_t pos=12;pos<length;){
        if(length-pos<8)return false;
        const auto* tag=bytes+pos;const size_t n=waveU32(tag+4);pos+=8;
        if(n>length-pos)return false;
        if(!std::memcmp(tag,"fmt ",4)){
            if(fmt)return false;
            fmt=bytes+pos;fmtSize=n;
        }else if(!std::memcmp(tag,"data",4)){
            if(data)return false;
            data=bytes+pos;dataSize=n;
        }
        pos+=n;
        if(n&1){if(pos==length)return false;++pos;}
    }
    if(!fmt||fmtSize<16||!data||waveU16(fmt+2)!=channels||(channels!=1&&channels!=2))return false;
    const unsigned format=waveU16(fmt),bits=waveU16(fmt+14),rate=waveU32(fmt+4);
    if(!rate||rate>192000||(bits!=8&&bits!=16&&bits!=24&&bits!=32))return false;
    const unsigned align=channels*(bits/8);
    if(waveU16(fmt+12)!=align||waveU32(fmt+8)!=rate*align||dataSize%align)return false;
    if(format==0xfffe){
        // WAVE_FORMAT_EXTENSIBLE, PCM subtype {00000001-0000-0010-8000-00aa00389b71}.
        static constexpr uint8_t pcmGuid[16]={1,0,0,0,0,0,0x10,0,0x80,0,0,0xaa,0,0x38,0x9b,0x71};
        if(fmtSize<40||waveU16(fmt+16)<22||size_t(waveU16(fmt+16))>fmtSize-18||std::memcmp(fmt+24,pcmGuid,16))return false;
        const unsigned validBits=waveU16(fmt+18);
        if(!validBits||validBits>bits)return false;
        // Physical channel assignments are never remapped implicitly. A
        // nonzero channel mask must describe exactly the recorded channels.
        uint32_t mask=waveU32(fmt+20);unsigned count=0;
        for(uint32_t m=mask;m;m&=m-1)++count;
        if(mask&&count!=channels)return false;
    }else if(format!=1)return false;
    const size_t frames=dataSize/align;
    if(!frames||frames>maxFrames)return false;
    result={data,frames,rate,channels,bits,align};return true;
}
}
