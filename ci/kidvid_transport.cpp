#include "Cipher2600/Hardware.hpp"
#include <array>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace cipher2600;
namespace {unsigned checks=0;void check(bool b,const char* msg){++checks;if(!b)throw std::runtime_error(msg);}}
int main(){try{
  Riot6532 r;r.reset();auto& tape=r.kidVid();
  std::array<uint8_t,5> levels{1,0,1,0,1};std::array<int16_t,5> voice{1000,-2000,3000,-4000,5000};
  check(tape.mount(levels.data(),voice.data(),5,1000),"mount");check(!r.kidVidMotor(),"motor requires DDR");
  r.tick(5000);check(tape.position()==0,"stopped tape");check(r.readIo(0x280)&8,"initial pin high");
  std::array<int16_t,32768> pcm{};auto n=tape.readAudio(pcm.data(),pcm.size());check(n>0,"stopped audio clock");for(size_t i=0;i<n;++i)check(pcm[i]==0,"stopped silence");
  r.writeIo(0x280,0);r.writeIo(0x281,1);check(!r.kidVidMotor(),"motor low");r.writeIo(0x280,1);check(r.kidVidMotor(),"motor high");
  r.tick(1193);check(tape.position()==0,"before rational edge");r.tick(1);check(tape.position()==1,"first sample edge");check(!(r.readIo(0x280)&8),"pin4 low");
  r.writeIo(0x280,0);r.tick(10000);check(tape.position()==1,"stop retains position");check(!(r.readIo(0x280)&8),"stop retains pin level");
  r.writeIo(0x280,1);r.tick(1193);check(tape.position()==2,"resume fractional phase");check(r.readIo(0x280)&8,"pin4 high");
  n=tape.readAudio(pcm.data(),pcm.size());bool positive=false,negative=false;for(size_t i=0;i<n;++i){positive|=pcm[i]==1000;negative|=pcm[i]==-2000;}check(positive&&negative,"voice samples separate from TIA");
  InputState a{};a.ports[0].right=true;a.ports[1].right=true;r.setInput(a);check(!(r.readIo(0x280)&0x80),"left joystick intact");check(r.readIo(0x280)&8,"right joystick displaced");
  r.reset();check(!r.kidVidMotor()&&tape.position()==2,"console reset stops without rewind");check(tape.audioPending()==0,"reset clears voice FIFO");
  r.writeIo(0x281,1);r.writeIo(0x280,1);r.tick(5000);check(tape.atEnd()&&tape.position()==5&&tape.dataHigh(),"end of tape releases data");r.tick(1000);check(tape.position()==5,"no wrap at end");
  tape.rewind();check(tape.position()==0&&tape.audioPending()==0,"explicit rewind");
  r.setPalTiming(true);r.tick(1182);check(tape.position()==0,"PAL first edge before");r.tick(1);check(tape.position()==1,"PAL timing");
  uint8_t bad[]={1,2};check(!tape.mount(bad,nullptr,2,1000)&&tape.position()==1,"invalid mount transactional");check(!tape.mount(levels.data(),nullptr,5,0),"zero rate rejected");
  tape.eject();check(!tape.mounted()&&!r.kidVidMotor()&&tape.audioPending()==0,"eject");check(!(r.readIo(0x280)&8),"right joystick restored");
  // Exercise a real CPU bus program that starts the motor, samples pin 4,
  // and copies it to RIOT RAM while the tape progresses. No game fixture.
  Core c;c.initialize();std::vector<uint8_t> rom(4096,0xea);
  const uint8_t program[]={0xa9,0x01,0x8d,0x81,0x02,0x8d,0x80,0x02,0xad,0x80,0x02,0x85,0x80,0x4c,0x08,0xf0};
  std::copy(std::begin(program),std::end(program),rom.begin());rom[0xffc]=0;rom[0xffd]=0xf0;
  check(c.loadRom(rom),"synthetic CPU ROM");std::array<uint8_t,100> low{};check(c.mountKidVidTape(low.data(),nullptr,low.size(),1000),"core mount");
  for(int i=0;i<100;++i)c.stepInstruction();check(c.riot().kidVidMotor(),"CPU-driven motor");check(!(c.riot().readRam(0x80)&8),"CPU reads external data");
  check(c.loadRom(rom)&&!c.riot().kidVid().mounted(),"successful ROM load ejects tape");
  auto* h=cipher2600_create();check(h!=nullptr,"ABI create");check(cipher2600_kidvid_mount(h,levels.data(),voice.data(),5,1000),"ABI mount");check(!cipher2600_kidvid_motor(h)&&cipher2600_kidvid_position(h)==0,"ABI queries");cipher2600_kidvid_rewind(h);cipher2600_kidvid_eject(h);cipher2600_destroy(h);
  std::cout<<"PASS: "<<checks<<" Kid Vid transport assertions\n";return 0;
}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
