#include "Cipher2600/Hardware.hpp"
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace cipher2600;
namespace {
unsigned checks=0;
void check(bool condition,const char* msg){++checks;if(!condition)throw std::runtime_error(msg);}
void inputs(){
    Riot6532 r;r.reset();InputState in{};
    for(unsigned a=0;a<4;++a){in.console.p0Expert=a&1;in.console.p1Expert=a&2;r.setInput(in);check((r.readIo(0x282)&0xc0)==(a<<6),"SWCHB difficulty polarity");}
    r.setInput({});r.tick(4);in={};in.paddles[0].connected=true;in.paddles[0].fire=true;r.setInput(in);r.tick(4);check((r.readIo(0x285)&0x40)!=0,"PA7 paddle edge");
    Tia t;t.reset();for(unsigned p=0;p<2;++p){
        t.writeRegister(1,0);in={};in.ports[p].fire=true;t.setInput(in);t.clock(1);check(t.readRegister(12+p)==0,"unlatched press");
        in.ports[p].fire=false;t.setInput(in);t.clock(1);t.writeRegister(1,0x40);check(t.readRegister(12+p)==0x80,"stale latch");
        in.ports[p].fire=true;t.setInput(in);t.clock(1);in.ports[p].fire=false;t.setInput(in);t.clock(1);check(t.readRegister(12+p)==0,"latched pulse");
        t.writeRegister(1,0);check(t.readRegister(12+p)==0x80,"latch reset");
        in.ports[p].fire=true;t.setInput(in);t.writeRegister(1,0x40);check(t.readRegister(12+p)==0,"enable while pressed");
    }
}
void timing(){
    Tia t;t.reset();t.clock(228*300);check(t.completedFrames()==0&&!t.takeFrameEvent()&&t.scanline()==300,"nominal NTSC must not force sync");
    t.writeRegister(0,2);t.clock(228*3+12);t.writeRegister(0,0);check(t.completedFrames()==1&&t.takeFrameEvent()&&t.scanline()==0&&t.colorClock()==12,"software VSYNC preserves horizontal phase");
    t.clock(228*400);check(t.completedFrames()==1&&t.scanline()==400,"long frame not truncated");
    t.reset();t.clock(225);t.writeRegister(2,0);check(t.wsync(),"WSYNC asserted");t.clock(3);check(!t.wsync(),"WSYNC edge release");
    Riot6532 r;Cartridge ca;MemoryBus b(t,r,ca);
    for(unsigned start=0;start<228;start+=3){t.reset();r.reset();t.clock(start);b.enableTrace(true);b.beginInstruction();b.write(2,0);b.finishInstruction(1);b.beginInstruction();b.read(0x1000);b.finishInstruction(1);
      const unsigned expected=(228-(start+3)) / 3;
      check(b.trace().back().stalledCpuCycles==expected,"WSYNC bus phase");check(t.colorClock()==3,"WSYNC next read beam phase");
    }
    t.reset();t.writeRegister(2,0);b.enableTrace(true);b.beginInstruction();b.write(0x80,0x42);b.read(0x80);b.finishInstruction(2);check(b.trace()[0].stalledCpuCycles==0&&b.trace()[1].stalledCpuCycles==75,"RDY only stalls reads");
}
void video(){
    Tia t;t.reset();t.writeRegister(0x1b,0xff);t.writeRegister(0x1c,0xff);t.clock(228);check(t.readRegister(7)&0x80,"collision outside crop");
    t.writeRegister(0x2c,0);check(!(t.readRegister(7)&0x80),"CXCLR");t.writeRegister(1,2);t.clock(228);check(!(t.readRegister(7)&0x80),"VBLANK suppresses collision");
    t.reset();t.writeRegister(8,0x2e);t.writeRegister(0x0d,0x10);t.clock(40*228+69);t.writeRegister(0x0d,0);t.clock(7);auto& fb=t.framebuffer();check(fb[0]!=fb[4],"PF foreground/background");for(int x=1;x<4;++x)check(fb[x]==fb[0],"PF four-clock output latch");
    t.reset();t.writeRegister(6,0x4e);t.writeRegister(0x1b,0x80);t.clock(40*228+12);t.writeRegister(0x10,0);t.clock(216);check(fb[3]!=fb[2]&&fb[3]!=fb[4],"player HBLANK reset decode");
    t.reset();t.writeRegister(6,0x4e);t.writeRegister(0x1d,2);t.clock(40*228+25);t.writeRegister(0x12,0);t.clock(203);check(fb[2]!=fb[1]&&fb[2]!=fb[3],"missile HBLANK reset decode");
    t.reset();t.writeRegister(6,0x4e);t.writeRegister(7,0x8e);t.writeRegister(8,0xce);t.writeRegister(0x0d,0xf0);t.writeRegister(0x0a,6);t.clock(41*228);const auto priorityColor=fb[0];t.reset();t.writeRegister(8,0xce);t.writeRegister(0x0d,0xf0);t.writeRegister(0x0a,4);t.clock(41*228);check(priorityColor==fb[0],"PFP overrides score color");
}
void cartridge(){
    Cartridge c;std::vector<uint8_t> rom(10240,0);std::fill(rom.begin(),rom.begin()+4096,0x12);std::fill(rom.begin()+4096,rom.begin()+8192,0x34);
    check(c.load(rom,Cartridge::Mapper::DPC),"DPC load");check(c.bank()==1&&c.read(0x1100)==0x34,"DPC power bank");c.read(0x1ff8);check(c.bank()==0&&c.read(0x1100)==0x12,"DPC read hotspot");c.write(0x1ff9,0);check(c.bank()==1&&c.read(0x1100)==0x34,"DPC write hotspot");
}
}
int main(){try{inputs();timing();video();cartridge();std::cout<<"PASS: "<<checks<<" targeted hardware assertions\n";return 0;}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<" checks: "<<e.what()<<'\n';return 1;}}
