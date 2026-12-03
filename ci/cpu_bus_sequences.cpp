#include "Cipher2600/Hardware.hpp"
#include <algorithm>
#include <initializer_list>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace cipher2600;
namespace {
unsigned assertions=0;
void check(bool ok,const char* message){++assertions;if(!ok)throw std::runtime_error(message);}
struct Event {uint16_t address; bool read; int value=-1;};
struct Machine {
 Core core;
 std::vector<uint8_t> image=std::vector<uint8_t>(4096,0xea);
 Machine(){core.initialize();}
 void program(unsigned offset,std::initializer_list<uint8_t> data){std::copy(data.begin(),data.end(),image.begin()+offset);}
 void load(uint16_t pc=0xf000){image[0xffc]=static_cast<uint8_t>(pc);image[0xffd]=static_cast<uint8_t>(pc>>8);check(core.loadRom(image,Cartridge::Mapper::M4K),"ROM load");}
 void step(){core.stepInstruction();}
 void trace(const char* name,std::initializer_list<Event> expected){
   auto& bus=core.bus();bus.enableTrace(true);const auto cycles=core.stepInstruction();const auto& actual=bus.trace();
   if(actual.size()!=expected.size()||cycles!=expected.size()){std::cerr<<name<<": expected "<<expected.size()<<" got "<<actual.size()<<" cycles="<<cycles<<'\n';throw std::runtime_error(name);}++assertions;
   unsigned i=0;for(const auto& e:expected){const auto& a=actual[i++];if(a.address!=(e.address&0x1fff)||a.read!=e.read||(e.value>=0&&a.value!=e.value)){std::cerr<<name<<" cycle "<<i<<" expected "<<std::hex<<e.address<<" got "<<a.address<<" data="<<int(a.value)<<std::dec<<'\n';throw std::runtime_error(name);}++assertions;}
   bus.enableTrace(false);
 }
};
void indexAndRmw(){
 Machine m;m.program(0,{0xa2,0x01,0xbd,0xff,0xf1,0x9d,0xfe,0x00,0xfe,0xfe,0x00,0xb5,0xff});m.program(0x200,{0x63});m.load();m.step();
 m.trace("indexed read crosses page",{{0xf002,1},{0xf003,1},{0xf004,1},{0xf100,1},{0xf200,1,0x63}});
 check(m.core.cpu().a()==0x63,"indexed loaded value");
 m.trace("indexed store always reads",{{0xf005,1},{0xf006,1},{0xf007,1},{0x00ff,1},{0x00ff,0,0x63}});
 m.trace("indexed RMW old and new writes",{{0xf008,1},{0xf009,1},{0xf00a,1},{0x00ff,1},{0x00ff,1,0x63},{0x00ff,0,0x63},{0x00ff,0,0x64}});
 m.trace("zero-page indexed wraps",{{0xf00b,1},{0xf00c,1},{0xff,1},{0,1}});
}
void branches(){
 Machine m;m.program(0x0fc,{0xd0,0x04});m.program(0x102,{0xf0,0x10,0xd0,0xfc});m.load(0xf0fc);
 m.trace("taken branch forward page",{{0xf0fc,1},{0xf0fd,1},{0xf0fe,1},{0xf002,1}});check(m.core.cpu().programCounter()==0xf102,"forward branch target");
 m.trace("untaken branch",{{0xf102,1},{0xf103,1}});
 m.trace("taken branch same page",{{0xf104,1},{0xf105,1},{0xf106,1}});check(m.core.cpu().programCounter()==0xf102,"backward branch target");
}
void indirect(){
 Machine m;m.program(0,{0xa0,0x03,0xb1,0x80,0x91,0x80,0x6c,0xff,0xf2});m.program(0x201,{0x00});m.program(0x302,{0x42});m.program(0x2ff,{0x20});m.program(0x200,{0xf4});m.program(0x300,{0xff});m.load();m.core.bus().write(0x80,0xff);m.core.bus().write(0x81,0xf2);m.step();
 m.trace("indirect Y crossing",{{0xf002,1},{0xf003,1},{0x80,1,0xff},{0x81,1,0xf2},{0xf202,1},{0xf302,1,0x42}});
 m.trace("indirect Y store",{{0xf004,1},{0xf005,1},{0x80,1},{0x81,1},{0xf202,1},{0xf302,0,0x42}});
 m.trace("NMOS indirect JMP wraps within page",{{0xf006,1},{0xf007,1},{0xf008,1},{0xf2ff,1,0x20},{0xf200,1,0xf4}});check(m.core.cpu().programCounter()==0xf420,"indirect JMP target");
}
void stack(){
 Machine m;m.program(0,{0x20,0x10,0xf0,0x00,0xea,0xea});m.program(0x10,{0x60});m.program(0x20,{0x40});m.image[0xffe]=0x20;m.image[0xfff]=0xf0;m.load();
 m.trace("JSR bus order",{{0xf000,1},{0xf001,1},{0x1fd,1},{0x1fd,0,0xf0},{0x1fc,0,0x02},{0xf002,1}});check(m.core.cpu().programCounter()==0xf010,"JSR target");
 m.trace("RTS bus order",{{0xf010,1},{0xf011,1},{0x1fb,1},{0x1fc,1,0x02},{0x1fd,1,0xf0},{0xf002,1}});check(m.core.cpu().programCounter()==0xf003,"RTS return address");
 m.trace("BRK signature and vector",{{0xf003,1},{0xf004,1},{0x1fd,0,0xf0},{0x1fc,0,0x05},{0x1fb,0,0x34},{0xfffe,1,0x20},{0xffff,1,0xf0}});
 m.trace("RTI bus order",{{0xf020,1},{0xf021,1},{0x1fa,1},{0x1fb,1,0x34},{0x1fc,1,0x05},{0x1fd,1,0xf0}});check(m.core.cpu().programCounter()==0xf005&&m.core.cpu().status()==0x24,"RTI state restore");
}
void partialBus(){
 Machine m;m.load();auto& b=m.core.bus();for(unsigned v=0;v<256;++v){b.write(0x80,static_cast<uint8_t>(v));check(b.read(0x0e)==v,"undriven TIA register bus");b.write(0x80,static_cast<uint8_t>(v));check(b.read(0x0c)==(v|0x80),"INPT4 drives only bit seven");b.write(0x80,static_cast<uint8_t>(v));check(b.read(0x06)==(v&0x7f),"CXBLPF drives only bit seven");b.write(0x80,static_cast<uint8_t>(v));check(b.read(0x07)==(v&0x3f),"CXPPMM drives only two bits");}
}
}
int main(){try{indexAndRmw();branches();indirect();stack();partialBus();std::cout<<"PASS: "<<assertions<<" bus ordering and partial data-bus checks\n";return 0;}catch(const std::exception& e){std::cerr<<"FAIL after "<<assertions<<" checks: "<<e.what()<<'\n';return 1;}}
