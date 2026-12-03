#pragma once
// Cipher2600 frontend wall-clock cycle scheduler | Created by Jacob Hodgkins
// Portable C++17; no wxWidgets or SDL dependencies.
#include <chrono>
#include <cstdint>
namespace cipher2600 {
class FramePacer {
public:
    using Clock=std::chrono::steady_clock;
    using TimePoint=Clock::time_point;
    void reset() noexcept {armed_=false;remainder_=0;}
    bool ready(TimePoint now,bool pal) noexcept {
        if(!armed_ || pal!=pal_){next_=now;armed_=true;pal_=pal;remainder_=0;}
        return now>=next_;
    }
    // Charge actual emulated CPU cycles including WSYNC, not nominal frames.
    void advance(unsigned cycles) noexcept {
        if(!armed_)return;
        const uint64_t hz=pal_?3546895:3579545;
        const uint64_t ns=uint64_t(cycles)*3000000000ull+remainder_;
        next_+=std::chrono::nanoseconds(ns/hz);
        remainder_=ns%hz;
    }
    // Bound catch-up work per UI event; discard excessive host backlog.
    void discardBacklog(TimePoint now) noexcept {
        if(armed_ && next_+std::chrono::milliseconds(50)<now){next_=now;remainder_=0;}
    }
private:
    bool armed_=false,pal_=false;
    TimePoint next_{};
    uint64_t remainder_=0;
};
} // namespace cipher2600
