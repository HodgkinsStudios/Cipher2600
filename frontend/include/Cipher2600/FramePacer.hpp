#pragma once
// Cipher2600 frontend wall-clock frame scheduler | Created by Jacob Hodgkins
// Portable C++17; no wxWidgets or SDL dependencies.
#include <chrono>
namespace cipher2600 {
class FramePacer {
public:
    using Clock=std::chrono::steady_clock;
    using TimePoint=Clock::time_point;
    void reset() noexcept {armed_=false;}
    // One nominal emulated frame per 16.683ms NTSC or 20ms PAL.
    // Limit bursts after stalls to avoid seconds of UI lockup/audio backlog.
    unsigned due(TimePoint now,bool pal,unsigned maxCatchup=3) noexcept {
        const auto period=std::chrono::nanoseconds(pal?20000000:16683333);
        if(!armed_ || pal!=pal_){next_=now;armed_=true;pal_=pal;}
        if(maxCatchup==0)return 0;
        unsigned count=0;
        while(count<maxCatchup && now>=next_){++count;next_+=period;}
        if(now>=next_)next_=now+period;
        return count;
    }
private:
    bool armed_=false,pal_=false;
    TimePoint next_{};
};
} // namespace cipher2600
