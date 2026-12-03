#pragma once
#include "Cipher2600/Hardware.hpp"
#include "Cipher2600/VideoLayout.hpp"
namespace cipher2600::desktop {
// Host coordinates are client-area pixels, using the exact same rectangle as
// VideoScreen::onPaint. Letterbox clicks are offscreen trigger pulls; clicks
// outside the canvas or while inactive never send a pressed trigger.
inline LightGunState mouseLightGun(int canvasW,int canvasH,int mouseX,int mouseY,
                                    unsigned rasterHeight,bool active,bool pressed) noexcept {
    LightGunState gun;gun.connected=true;
    if(!active||canvasW<=0||canvasH<=0||mouseX<0||mouseY<0||mouseX>=canvasW||mouseY>=canvasH)return gun;
    gun.trigger=pressed;
    if(!rasterHeight||rasterHeight>kMaxVideoHeight)return gun;
    const auto r=fitAtariVideo(canvasW,canvasH);
    if(r.width<=0||r.height<=0||mouseX<r.x||mouseY<r.y||mouseX-r.x>=r.width||mouseY-r.y>=r.height)return gun;
    gun.x=static_cast<int16_t>(int64_t(mouseX-r.x)*kVideoWidth/r.width);
    gun.y=static_cast<int16_t>(int64_t(mouseY-r.y)*rasterHeight/r.height);
    return gun;
}
inline void applyMouseGun(InputState& input,int port,const LightGunState& gun) noexcept {
    if(port<0||port>1)return;
    input.lightGuns[port]=gun;
    if(!gun.connected)return;
    input.ports[port]={};input.paddles[2*port]={};input.paddles[2*port+1]={};
    input.driving[port]={};input.keypads[port]={};input.boosters[port]={};
}
}
