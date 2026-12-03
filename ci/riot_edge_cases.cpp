#include "Cipher2600/Hardware.hpp"
#include <iostream>
#include <stdexcept>
using namespace cipher2600;
namespace {
unsigned checks=0;
void check(bool b,const char* message){++checks;if(!b)throw std::runtime_error(message);}
void timers(){
 Riot6532 r;const unsigned divisors[]={1,8,64,1024};
 for(unsigned i=0;i<4;++i){const auto d=divisors[i];for(unsigned v=0;v<256;++v){
   r.reset();r.writeIo(0x294+i,v);check(r.timerValue()==v,"timer load");
   if(v){r.tick(1);check(r.timerValue()==v-1,"first decrement");r.tick((v-1)*d);check(r.timerValue()==0&&!(r.readIo(0x285)&128),"zero without underflow");r.tick(d);}else r.tick(1);
   check(r.timerValue()==255&&(r.readIo(0x285)&128),"timer wrap");
   check(r.readIo(0x284)==255&&(r.readIo(0x285)&128),"same-cycle read preserves wrap flag");
   r.tick(1);check(r.timerValue()==254,"fast tick");r.readIo(0x286);check(!(r.readIo(0x287)&128),"non-wrap read clears timer flag");
   if(d>1){r.tick(d-2);check(r.timerValue()==254,"prescaler phase survives flag clear");}r.tick(1);check(r.timerValue()==253,"returns to programmed divider");
 }
 // A write coincident with either the first or a later wrap preserves D7.
 for(unsigned wraps:{1u,2u,3u}){r.reset();r.writeIo(0x294+i,0);r.tick(1+(wraps-1)*256);r.writeIo(0x29c+i,12);check(r.timerValue()==12&&(r.readIo(0x285)&128),"same-cycle timer reload preserves flag");r.tick(1);check(r.timerValue()==11,"reload fast decrement");r.tick(1);check(r.timerValue()==10,"reload remains in fast mode");r.writeIo(0x294+i,12);check(!(r.readIo(0x285)&128),"non-wrap reload clears flag");}
 }
}
void edges(){
 Riot6532 r;r.reset();InputState in{};r.setInput(in);r.tick(2);in.ports[0].right=true;r.setInput(in);r.tick(1);check(!(r.readIo(0x285)&64),"PA7 synchronizer first cycle");r.tick(1);check((r.readIo(0x285)&64)!=0,"PA7 falling edge");check(!(r.readIo(0x285)&64),"INSTAT clears PA7 flag");
 r.writeIo(0x285,0);in.ports[0].right=false;r.setInput(in);r.tick(2);r.readIo(0x284);check(r.readIo(0x285)&64,"INTIM preserves PA7 rising-edge latch");
 r.writeIo(0x284,0);r.writeIo(0x280,0);r.writeIo(0x281,128);r.tick(2);check(r.readIo(0x285)&64,"PA7 output transition");
 r.writeIo(0x280,128);r.tick(2);check(!(r.readIo(0x285)&64),"wrong edge ignored");
}
void regional(){Core c;c.initialize();InputState in{};in.console.color=true;c.setInput(in);for(auto tv:{Tia::Television::NTSC,Tia::Television::PAL,Tia::Television::SECAM}){c.setTelevision(tv);c.reset();check(bool(c.bus().read(0x282)&8)==(tv!=Tia::Television::SECAM),"SECAM hardwired B/W input");}c.setTelevision(Tia::Television::NTSC);check(c.bus().read(0x282)&8,"switching back to NTSC restores color setting");}
}
int main(){try{timers();edges();regional();std::cout<<"PASS: "<<checks<<" RIOT edge/interval assertions\n";return 0;}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<" checks: "<<e.what()<<'\n';return 1;}}
