#include "Cipher2600/Hardware.hpp"
#include <iostream>
#include <stdexcept>
using namespace cipher2600;
namespace {
unsigned checks=0;
void ck(bool v,const char* m){++checks;if(!v)throw std::runtime_error(m);}
void raster(Tia::Television tv){
 Tia t,plain;t.setTelevision(tv);plain.setTelevision(tv);t.reset();plain.reset();
 InputState in;in.lightGuns[0]={true,80,0,false};in.lightGuns[1]={true,120,0,true};t.setInput(in);
 t.writeRegister(9,0x0e);plain.writeRegister(9,0x0e);
 auto clock=[&](unsigned n){t.clock(n);plain.clock(n);};
 clock(40*228+68+74);ck(t.readRegister(12)==0x80,"no detection before optical aperture");ck(t.readRegister(13)==0x80,"other port high");
 clock(1);ck(t.readRegister(12)==0,"bright beam detection without trigger");ck(t.readRegister(13)==0x80,"independent optics");
 clock(12+23);ck(t.readRegister(12)==0,"finite pulse still active");clock(1);ck(t.readRegister(12)==0x80,"pulse expires");
 clock(3);ck(t.readRegister(13)==0x80,"second aperture not reached yet");clock(1);ck(t.readRegister(13)==0,"second optical sensor");
 t.writeRegister(1,0x40);ck(t.readRegister(13)==0,"enable latch while photo active");plain.writeRegister(1,0x40);clock(114);ck(t.readRegister(13)==0,"latch retains pulse");
 t.writeRegister(1,0);plain.writeRegister(1,0);ck(t.readRegister(13)==0x80,"release latch after expiry");
 ck(t.framebuffer()==plain.framebuffer(),"gun does not alter framebuffer");ck(t.takeAudio()==plain.takeAudio(),"gun does not alter PCM");
 t.reset();in.lightGuns[1]={};t.setInput(in);t.writeRegister(9,0);t.writeRegister(1,0x40);t.clock(45*228);ck(t.readRegister(12)==0x80,"dark raster never detects");
 t.reset();t.setInput(in);t.writeRegister(9,0x0e);t.writeRegister(1,0x42);t.clock(45*228);ck(t.readRegister(12)==0x80,"VBLANK masks sensor");
 t.reset();t.setInput(in);t.writeRegister(9,0x0e);t.writeRegister(0,2);t.writeRegister(1,0x40);t.clock(45*228);ck(t.readRegister(12)==0x80,"VSYNC masks sensor");
 t.reset();in.lightGuns[0]={true,-1,-1,true};t.setInput(in);t.writeRegister(9,0x0e);t.writeRegister(1,0x40);t.clock(45*228);ck(t.readRegister(12)==0x80,"offscreen never detects");
 t.reset();in.lightGuns[0]={true,80,0,false};t.setInput(in);std::array<uint32_t,128> black{};t.setReferencePalette(black);t.writeRegister(9,0x0e);t.writeRegister(1,0x40);t.clock(40*228+68+75);ck(t.readRegister(12)==0,"independent from presentation palette");
 t.writeRegister(1,0);in.lightGuns[0]={};t.setInput(in);ck(t.readRegister(12)==0x80,"disconnect clears sensor");
}
void connector(){Core c;c.initialize();auto& b=c.bus();InputState in;in.lightGuns[0]={true,80,0,false};in.lightGuns[1]={true,-1,-1,true};in.ports[0].fire=true;in.paddles[0]={true,0,true};in.boosters[0]={true,true,true};in.keypads[0]={true,4095};in.driving[0]={true,3,true};c.setInput(in);
 ck(b.read(0x280)==0xef,"trigger released grounds pin 1 only; right trigger high");ck((b.read(12)&0x80)!=0,"optical pin not joystick fire");in.lightGuns[0].trigger=true;in.lightGuns[1].trigger=false;c.setInput(in);ck(b.read(0x280)==0xfe,"both triggers independently active high");
 b.write(1,0x80);b.write(1,0);b.beginInstruction();b.finishInstruction(500);ck(!(b.read(8)&0x80)&&!(b.read(9)&0x80),"gun excludes analog accessories");
 uint8_t levels[]={1,0};ck(c.mountKidVidTape(levels,nullptr,2,100),"Kid Vid mount");ck(b.read(0x280)==0xff,"mounted Kid Vid takes precedence");c.ejectKidVidTape();ck(b.read(0x280)==0xfe,"restores requested gun on eject");
 auto h=cipher2600_create();ck(h&&cipher2600_set_lightgun(h,0,1,159,311,1)&&cipher2600_set_lightgun(h,1,1,-1,-1,0)&&cipher2600_set_lightgun(h,0,0,-1,-1,0),"C API valid calls");
 ck(!cipher2600_set_lightgun(h,2,1,0,0,0)&&!cipher2600_set_lightgun(h,0,2,0,0,0)&&!cipher2600_set_lightgun(h,0,1,160,0,0)&&!cipher2600_set_lightgun(h,0,1,0,312,0)&&!cipher2600_set_lightgun(h,0,1,-1,0,0)&&!cipher2600_set_lightgun(h,0,1,0,0,2)&&!cipher2600_set_lightgun(nullptr,0,1,0,0,0),"C API rejects invalid inputs");cipher2600_destroy(h);
}
}
int main(){try{for(auto tv:{Tia::Television::NTSC,Tia::Television::PAL,Tia::Television::SECAM})raster(tv);connector();std::cout<<"PASS "<<checks<<" optical light gun assertions\n";return 0;}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
