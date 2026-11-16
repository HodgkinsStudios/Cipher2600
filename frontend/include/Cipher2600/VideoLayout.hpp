// Cipher2600 native frontend video aspect ratio | Created by Jacob Hodgkins
#pragma once
#include <algorithm>
#include <cmath>
namespace cipher2600 {
struct VideoRect {int x=0,y=0,width=0,height=0;};
// Emulated NTSC/PAL framebuffer is 160x192, not square-pixel video.
// Letterbox a TV-safe 4:3 viewport; pixel data itself uses nearest-neighbor.
inline VideoRect fitAtariVideo(int canvasWidth,int canvasHeight) noexcept {
    if(canvasWidth<=0||canvasHeight<=0)return {};
    int w=canvasWidth, h=static_cast<int>(std::lround(w*3.0/4.0));
    if(h>canvasHeight){h=canvasHeight;w=static_cast<int>(std::lround(h*4.0/3.0));}
    w=std::clamp(w,1,canvasWidth);h=std::clamp(h,1,canvasHeight);
    return {(canvasWidth-w)/2,(canvasHeight-h)/2,w,h};
}
}
