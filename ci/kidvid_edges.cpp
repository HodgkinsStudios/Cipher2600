#include "Cipher2600/Hardware.hpp"
#include <array>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace cipher2600;
namespace {unsigned checks=0;void check(bool b,const char* msg){++checks;if(!b)throw std::runtime_error(msg);}}
int main(){try{
    Riot6532 r;r.reset();auto& t=r.kidVid();
    const std::array<uint64_t,5> edges{10,20,21,1000,2000};
    const std::array<int16_t,3> voice{1000,-2000,3000};
    check(t.mountEdges(edges.data(),edges.size(),3000,1000000,true,voice.data(),voice.size(),1000),"edge capture with independent voice clock");
    check(t.mounted()&&t.tickRate()==1000000&&t.playEnabled(),"capture queries");
    r.tick(100);check(t.position()==0&&t.dataHigh(),"motor initially off");
    r.writeIo(0x281,1);r.writeIo(0x280,1);
    for(unsigned c=1;c<=500;++c){
        r.tick(1);uint64_t expected=c*3000000ull/3579545ull;
        check(t.position()==expected,"capture tick precision");
        bool high=true;for(auto edge:edges)if(edge<=expected)high=!high;
        check(t.dataHigh()==high&&bool(r.readIo(0x280)&8)==high,"pin 4 transition at original timestamp");
    }
    const auto stopped=t.position();t.setPlayEnabled(false);r.tick(10000);
    check(r.kidVidMotor()&&t.position()==stopped,"physical STOP independent of console motor command");
    t.clearAudio();r.tick(1000);std::array<int16_t,32768> audio{};auto n=t.readAudio(audio.data(),audio.size());
    check(n>0,"audio clock while stopped");for(size_t i=0;i<n;++i)check(audio[i]==0,"stopped silence");
    t.setPlayEnabled(true);
    r.tick(694);check(t.position()==1000,"resume retains exact fractional position");check(t.dataHigh(),"fourth edge");
    r.tick(1194);check(t.position()==2001,"independent audio and edge clocks");check(!t.dataHigh(),"fifth edge");
    n=t.readAudio(audio.data(),audio.size());bool a=false,b=false,c=false;
    for(size_t i=0;i<n;++i){a|=audio[i]==1000;b|=audio[i]==-2000;c|=audio[i]==3000;}
    check(a&&b&&c,"all voice samples replayed in order of tape time");
    r.tick(2000);check(t.atEnd()&&t.position()==3000&&t.dataHigh(),"end releases line, no wrap");
    t.rewind();check(!t.atEnd()&&t.position()==0&&t.dataHigh(),"rewind restores original initial level");
    r.tick(1);r.setPalTiming(true);r.tick(1);check(t.position()==1,"TV rate change preserves tape fractional time");
    r.reset();auto pos=t.position();r.tick(500);check(t.position()==pos&&!r.kidVidMotor(),"console reset retains physical capture");
    const uint64_t duplicate[]={1,1};check(!t.mountEdges(duplicate,2,100,1000,true,nullptr,0,0),"duplicate timestamps rejected");
    const uint64_t invalid[]={0,100};check(!t.mountEdges(invalid,2,100,1000,true,nullptr,0,0),"zero timestamp rejected");
    const uint64_t endpoint[]={100};check(!t.mountEdges(endpoint,1,100,1000,true,nullptr,0,0),"endpoint rejected");
    check(!t.mountEdges(nullptr,1,100,1000,true,nullptr,0,0),"missing transitions rejected");
    check(!t.mountEdges(nullptr,0,100,10000001,true,nullptr,0,0),"capture rate bounded");
    check(!t.mountEdges(nullptr,0,100,1000,true,voice.data(),voice.size(),0),"missing voice rate rejected");
    check(t.position()==pos&&t.tickRate()==1000000,"invalid mounts preserve old capture");
    check(t.mountEdges(nullptr,0,20,10000000,false,nullptr,0,0),"constant logic capture valid");
    check(!t.dataHigh(),"explicit initially low");r.writeIo(0x281,1);r.writeIo(0x280,1);r.tick(3);
    check(t.atEnd()&&t.dataHigh(),"high rate multi-tick advance and end");
    const uint8_t levels[]={0,1};check(t.mount(levels,nullptr,2,1000)&&!t.dataHigh(),"legacy sample mount replaces edge capture");
    r.tick(1183);check(t.position()==1&&t.dataHigh(),"legacy sample path unchanged");
    auto* h=cipher2600_create();check(h!=nullptr,"C ABI create");
    check(cipher2600_kidvid_mount_edges(h,edges.data(),edges.size(),3000,1000000,1,voice.data(),voice.size(),1000)==1,"C ABI mount");
    check(cipher2600_kidvid_tick_rate(h)==1000000&&cipher2600_kidvid_play_enabled(h)&&!cipher2600_kidvid_at_end(h),"C ABI queries");
    cipher2600_kidvid_set_play(h,0);check(!cipher2600_kidvid_play_enabled(h),"C ABI stop");
    cipher2600_kidvid_eject(h);check(!cipher2600_kidvid_tick_rate(h)&&!cipher2600_kidvid_play_enabled(h),"C ABI eject");cipher2600_destroy(h);
    std::cout<<"PASS: "<<checks<<" timestamped edge capture assertions\n";return 0;
}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
