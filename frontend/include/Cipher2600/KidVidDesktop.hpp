#pragma once
#include "Cipher2600/Hardware.hpp"
#include "KidVidCaptureFiles.hpp"
#include <algorithm>
#include <cstdint>
#include <sstream>
#include <vector>
namespace cipher2600::desktop {
// Presentation only. Keep TV audio unchanged unless accessory voice is present.
// The two core sample clocks can differ by a sample at a host frame boundary;
// pair samples within the same emulated step and do not accumulate host lag.
inline void mixVoice(std::vector<int16_t>& tv,const int16_t* voice,size_t count) noexcept {
    if(!voice)return;
    for(size_t i=0;i<std::min(tv.size(),count);++i)
        tv[i]=static_cast<int16_t>(std::clamp(int(tv[i])+int(voice[i])/2,-32768,32767));
}
// A complete measured pin-4 trace, optionally with a separate mono voice WAV.
// Parse both before committing, so malformed files never replace a mounted tape.
inline bool mountEdgeCapture(Core& core,const std::vector<uint8_t>& trace,
                             const std::vector<uint8_t>& voice,std::string& error) {
    if(trace.empty()){error="empty edge capture";return false;}
    try {
        std::istringstream stream(std::string(trace.begin(),trace.end()));
        capture::Edges edges;capture::Voice pcm;
        if(!capture::readEdges(stream,edges,error))return false;
        if(!voice.empty()&&!capture::readMonoPcm(voice,pcm,error))return false;
        if(!core.mountKidVidEdges(edges.toggles.data(),edges.toggles.size(),edges.duration,edges.rate,
                                   edges.initialHigh,pcm.samples.empty()?nullptr:pcm.samples.data(),
                                   pcm.samples.size(),pcm.rate)){
            error="capture rejected by transport";return false;
        }
        error.clear();return true;
    } catch(...) {error="capture parsing or allocation failed";return false;}
}
}
