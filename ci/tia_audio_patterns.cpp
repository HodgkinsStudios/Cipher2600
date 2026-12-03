#include "Cipher2600/Hardware.hpp"
#include <algorithm>
#include <array>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace cipher2600;
namespace {
unsigned checks=0;
void check(bool b,const char* msg){++checks;if(!b)throw std::runtime_error(msg);}
void pulse(Tia& t){unsigned h=t.colorClock();t.clock(h<38?38-h:h<150?150-h:228-h+38);}
void patterns(){
 // Published steady-state lengths in units of divided audio clock pulses.
 constexpr unsigned periods[16]={1,15,465,465,2,2,31,31,511,31,31,1,6,6,93,93};
 for(unsigned mode=0;mode<16;++mode){
   Tia t;t.reset();t.writeRegister(1,2);t.writeRegister(0x15,mode);t.writeRegister(0x16,mode);
   for(unsigned i=0;i<600;++i)pulse(t);
   std::vector<bool> pattern;unsigned expected=periods[mode];
   for(unsigned i=0;i<expected*3;++i){pulse(t);pattern.push_back(t.audioOutput(0));check(t.audioOutput(0)==t.audioOutput(1),"equal channels");}
   for(unsigned i=expected;i<pattern.size();++i)check(pattern[i]==pattern[i%expected],"published waveform period");
   for(unsigned p=1;p<expected;++p){if(expected%p)continue;
      bool equal=true;for(unsigned i=p;i<expected;++i)if(pattern[i]!=pattern[i%p]){equal=false;break;}
      check(!equal,"no smaller period");}
   unsigned ones=std::count(pattern.begin(),pattern.begin()+expected,true);
   if(mode==0||mode==11)check(ones==expected,"constant high");
   else if(mode==1)check(ones==8,"poly4 balance");
   else if(mode==8)check(ones==256,"poly9 balance");
   else if(mode==4||mode==5||mode==12||mode==13)check(ones*2==expected,"square duty");
 }
}
void divider(){
 for(unsigned f=0;f<32;++f){Tia t;t.reset();t.writeRegister(0x15,4);t.writeRegister(0x16,4);t.writeRegister(0x17,f);t.writeRegister(0x18,31-f);
   // mode 4 has an initial three shift stages before steady toggling.
   for(unsigned i=0;i<128;++i)pulse(t);
   bool a=t.audioOutput(0),b=t.audioOutput(1);unsigned lastA=0,lastB=0,edgesA=0,edgesB=0;
   for(unsigned i=1;i<=256;++i){pulse(t);
      if(t.audioOutput(0)!=a){if(lastA)check(i-lastA==f+1,"AUDF channel 0 spacing");lastA=i;a=!a;++edgesA;}
      if(t.audioOutput(1)!=b){if(lastB)check(i-lastB==32-f,"AUDF channel 1 spacing");lastB=i;b=!b;++edgesB;}}
   check(edgesA>=256/(f+1)&&edgesB>=256/(32-f),"divider produces expected edges");
 }
 // Change AUDF while counting beyond the new compare value. The next match
 // is after wrap, rather than immediately loading a short period.
 Tia t;t.reset();t.writeRegister(0x15,4);t.writeRegister(0x17,0);
 for(unsigned i=0;i<8;++i)pulse(t);
 t.writeRegister(0x17,31);for(unsigned i=0;i<20;++i)pulse(t);
 t.writeRegister(0x17,5);bool before=t.audioOutput(0);
 for(unsigned i=0;i<17;++i){pulse(t);check(t.audioOutput(0)==before,"wait for divider wrap");}
 pulse(t);check(t.audioOutput(0)!=before,"wrap compare on 18th pulse");
}
void phases(){
 Tia t;t.reset();t.writeRegister(0x15,4);for(unsigned i=0;i<6;++i)pulse(t);
 bool level=t.audioOutput(0);unsigned h=t.colorClock();unsigned distance=h==38?112:116;
 t.clock(distance-1);check(t.audioOutput(0)==level,"no early edge");t.clock(1);check(t.audioOutput(0)!=level,"horizontal decoded audio edge");
 level=t.audioOutput(0);t.writeRegister(3,0);t.clock(40);check(t.audioOutput(0)==level,"RSYNC rephases audio");t.clock(1);check(t.audioOutput(0)!=level,"first audio edge after RSYNC");
 // AUDF after comparator sample does not affect pending update.
 level=t.audioOutput(0);t.clock(44);t.writeRegister(0x17,31);t.clock(68);check(t.audioOutput(0)!=level,"latched divider match survives write");
}
}
int main(){try{patterns();divider();phases();std::cout<<"PASS "<<checks<<" audio waveform/clock checks\n";}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
