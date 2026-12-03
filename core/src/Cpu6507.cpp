#include "Cipher2600/Hardware.hpp"
#include <array>
#include <cstdint>
namespace cipher2600 {
namespace {
enum class Mode:uint8_t {Imp,Acc,Imm,Zp,Zpx,Zpy,Abs,Abx,Aby,Ind,Izx,Izy,Rel};
enum class Op:uint8_t {ILL,BRK,ORA,ASL,PHP,BPL,CLC,JSR,AND,BIT,ROL,PLP,BMI,SEC,RTI,EOR,LSR,PHA,JMP,BVC,CLI,RTS,ADC,ROR,PLA,BVS,SEI,STA,STY,STX,DEY,TXA,BCC,TYA,TXS,LDY,LDA,LDX,TAY,TAX,BCS,CLV,TSX,CPY,CMP,DEC,INY,DEX,BNE,CLD,CPX,SBC,INC,INX,NOP,BEQ,SED,
    LAX,SAX,DCP,ISC,SLO,RLA,SRE,RRA,ANC,ALR,ARR,AXS,STP,ANE,LXA,LAS,AHX,TAS,SHY,SHX};
struct Info {Op op;Mode mode;uint8_t cycles;bool page=false;};
using O=Op;using M=Mode;
constexpr Info I(O o,M m,unsigned c,bool p=false){return {o,m,static_cast<uint8_t>(c),p};}
// Opcode matrix: official MOS 6502 instructions and stable unofficial opcodes.
// Unstable opcodes use a documented deterministic NMOS approximation.
constexpr std::array<Info,256> kOps = {{
// 0x00
 I(O::BRK,M::Imp,7), I(O::ORA,M::Izx,6), I(O::STP,M::Imp,1), I(O::SLO,M::Izx,8),I(O::NOP,M::Zp,3),I(O::ORA,M::Zp,3),I(O::ASL,M::Zp,5),I(O::SLO,M::Zp,5),I(O::PHP,M::Imp,3),I(O::ORA,M::Imm,2),I(O::ASL,M::Acc,2),I(O::ANC,M::Imm,2),I(O::NOP,M::Abs,4),I(O::ORA,M::Abs,4),I(O::ASL,M::Abs,6),I(O::SLO,M::Abs,6),
// 0x10
 I(O::BPL,M::Rel,2),I(O::ORA,M::Izy,5,true),I(O::STP,M::Imp,1),I(O::SLO,M::Izy,8),I(O::NOP,M::Zpx,4),I(O::ORA,M::Zpx,4),I(O::ASL,M::Zpx,6),I(O::SLO,M::Zpx,6),I(O::CLC,M::Imp,2),I(O::ORA,M::Aby,4,true),I(O::NOP,M::Imp,2),I(O::SLO,M::Aby,7),I(O::NOP,M::Abx,4,true),I(O::ORA,M::Abx,4,true),I(O::ASL,M::Abx,7),I(O::SLO,M::Abx,7),
// 0x20
 I(O::JSR,M::Abs,6),I(O::AND,M::Izx,6),I(O::STP,M::Imp,1),I(O::RLA,M::Izx,8),I(O::BIT,M::Zp,3),I(O::AND,M::Zp,3),I(O::ROL,M::Zp,5),I(O::RLA,M::Zp,5),I(O::PLP,M::Imp,4),I(O::AND,M::Imm,2),I(O::ROL,M::Acc,2),I(O::ANC,M::Imm,2),I(O::BIT,M::Abs,4),I(O::AND,M::Abs,4),I(O::ROL,M::Abs,6),I(O::RLA,M::Abs,6),
// 0x30
 I(O::BMI,M::Rel,2),I(O::AND,M::Izy,5,true),I(O::STP,M::Imp,1),I(O::RLA,M::Izy,8),I(O::NOP,M::Zpx,4),I(O::AND,M::Zpx,4),I(O::ROL,M::Zpx,6),I(O::RLA,M::Zpx,6),I(O::SEC,M::Imp,2),I(O::AND,M::Aby,4,true),I(O::NOP,M::Imp,2),I(O::RLA,M::Aby,7),I(O::NOP,M::Abx,4,true),I(O::AND,M::Abx,4,true),I(O::ROL,M::Abx,7),I(O::RLA,M::Abx,7),
// 0x40
 I(O::RTI,M::Imp,6),I(O::EOR,M::Izx,6),I(O::STP,M::Imp,1),I(O::SRE,M::Izx,8),I(O::NOP,M::Zp,3),I(O::EOR,M::Zp,3),I(O::LSR,M::Zp,5),I(O::SRE,M::Zp,5),I(O::PHA,M::Imp,3),I(O::EOR,M::Imm,2),I(O::LSR,M::Acc,2),I(O::ALR,M::Imm,2),I(O::JMP,M::Abs,3),I(O::EOR,M::Abs,4),I(O::LSR,M::Abs,6),I(O::SRE,M::Abs,6),
// 0x50
 I(O::BVC,M::Rel,2),I(O::EOR,M::Izy,5,true),I(O::STP,M::Imp,1),I(O::SRE,M::Izy,8),I(O::NOP,M::Zpx,4),I(O::EOR,M::Zpx,4),I(O::LSR,M::Zpx,6),I(O::SRE,M::Zpx,6),I(O::CLI,M::Imp,2),I(O::EOR,M::Aby,4,true),I(O::NOP,M::Imp,2),I(O::SRE,M::Aby,7),I(O::NOP,M::Abx,4,true),I(O::EOR,M::Abx,4,true),I(O::LSR,M::Abx,7),I(O::SRE,M::Abx,7),
// 0x60
 I(O::RTS,M::Imp,6),I(O::ADC,M::Izx,6),I(O::STP,M::Imp,1),I(O::RRA,M::Izx,8),I(O::NOP,M::Zp,3),I(O::ADC,M::Zp,3),I(O::ROR,M::Zp,5),I(O::RRA,M::Zp,5),I(O::PLA,M::Imp,4),I(O::ADC,M::Imm,2),I(O::ROR,M::Acc,2),I(O::ARR,M::Imm,2),I(O::JMP,M::Ind,5),I(O::ADC,M::Abs,4),I(O::ROR,M::Abs,6),I(O::RRA,M::Abs,6),
// 0x70
 I(O::BVS,M::Rel,2),I(O::ADC,M::Izy,5,true),I(O::STP,M::Imp,1),I(O::RRA,M::Izy,8),I(O::NOP,M::Zpx,4),I(O::ADC,M::Zpx,4),I(O::ROR,M::Zpx,6),I(O::RRA,M::Zpx,6),I(O::SEI,M::Imp,2),I(O::ADC,M::Aby,4,true),I(O::NOP,M::Imp,2),I(O::RRA,M::Aby,7),I(O::NOP,M::Abx,4,true),I(O::ADC,M::Abx,4,true),I(O::ROR,M::Abx,7),I(O::RRA,M::Abx,7),
// 0x80
 I(O::NOP,M::Imm,2),I(O::STA,M::Izx,6),I(O::NOP,M::Imm,2),I(O::SAX,M::Izx,6),I(O::STY,M::Zp,3),I(O::STA,M::Zp,3),I(O::STX,M::Zp,3),I(O::SAX,M::Zp,3),I(O::DEY,M::Imp,2),I(O::NOP,M::Imm,2),I(O::TXA,M::Imp,2),I(O::ANE,M::Imm,2),I(O::STY,M::Abs,4),I(O::STA,M::Abs,4),I(O::STX,M::Abs,4),I(O::SAX,M::Abs,4),
// 0x90
 I(O::BCC,M::Rel,2),I(O::STA,M::Izy,6),I(O::STP,M::Imp,1),I(O::AHX,M::Izy,6),I(O::STY,M::Zpx,4),I(O::STA,M::Zpx,4),I(O::STX,M::Zpy,4),I(O::SAX,M::Zpy,4),I(O::TYA,M::Imp,2),I(O::STA,M::Aby,5),I(O::TXS,M::Imp,2),I(O::TAS,M::Aby,5),I(O::SHY,M::Abx,5),I(O::STA,M::Abx,5),I(O::SHX,M::Aby,5),I(O::AHX,M::Aby,5),
// 0xA0
 I(O::LDY,M::Imm,2),I(O::LDA,M::Izx,6),I(O::LDX,M::Imm,2),I(O::LAX,M::Izx,6),I(O::LDY,M::Zp,3),I(O::LDA,M::Zp,3),I(O::LDX,M::Zp,3),I(O::LAX,M::Zp,3),I(O::TAY,M::Imp,2),I(O::LDA,M::Imm,2),I(O::TAX,M::Imp,2),I(O::LXA,M::Imm,2),I(O::LDY,M::Abs,4),I(O::LDA,M::Abs,4),I(O::LDX,M::Abs,4),I(O::LAX,M::Abs,4),
// 0xB0
 I(O::BCS,M::Rel,2),I(O::LDA,M::Izy,5,true),I(O::STP,M::Imp,1),I(O::LAX,M::Izy,5,true),I(O::LDY,M::Zpx,4),I(O::LDA,M::Zpx,4),I(O::LDX,M::Zpy,4),I(O::LAX,M::Zpy,4),I(O::CLV,M::Imp,2),I(O::LDA,M::Aby,4,true),I(O::TSX,M::Imp,2),I(O::LAS,M::Aby,4,true),I(O::LDY,M::Abx,4,true),I(O::LDA,M::Abx,4,true),I(O::LDX,M::Aby,4,true),I(O::LAX,M::Aby,4,true),
// 0xC0
 I(O::CPY,M::Imm,2),I(O::CMP,M::Izx,6),I(O::NOP,M::Imm,2),I(O::DCP,M::Izx,8),I(O::CPY,M::Zp,3),I(O::CMP,M::Zp,3),I(O::DEC,M::Zp,5),I(O::DCP,M::Zp,5),I(O::INY,M::Imp,2),I(O::CMP,M::Imm,2),I(O::DEX,M::Imp,2),I(O::AXS,M::Imm,2),I(O::CPY,M::Abs,4),I(O::CMP,M::Abs,4),I(O::DEC,M::Abs,6),I(O::DCP,M::Abs,6),
// 0xD0
 I(O::BNE,M::Rel,2),I(O::CMP,M::Izy,5,true),I(O::STP,M::Imp,1),I(O::DCP,M::Izy,8),I(O::NOP,M::Zpx,4),I(O::CMP,M::Zpx,4),I(O::DEC,M::Zpx,6),I(O::DCP,M::Zpx,6),I(O::CLD,M::Imp,2),I(O::CMP,M::Aby,4,true),I(O::NOP,M::Imp,2),I(O::DCP,M::Aby,7),I(O::NOP,M::Abx,4,true),I(O::CMP,M::Abx,4,true),I(O::DEC,M::Abx,7),I(O::DCP,M::Abx,7),
// 0xE0
 I(O::CPX,M::Imm,2),I(O::SBC,M::Izx,6),I(O::NOP,M::Imm,2),I(O::ISC,M::Izx,8),I(O::CPX,M::Zp,3),I(O::SBC,M::Zp,3),I(O::INC,M::Zp,5),I(O::ISC,M::Zp,5),I(O::INX,M::Imp,2),I(O::SBC,M::Imm,2),I(O::NOP,M::Imp,2),I(O::SBC,M::Imm,2),I(O::CPX,M::Abs,4),I(O::SBC,M::Abs,4),I(O::INC,M::Abs,6),I(O::ISC,M::Abs,6),
// 0xF0
 I(O::BEQ,M::Rel,2),I(O::SBC,M::Izy,5,true),I(O::STP,M::Imp,1),I(O::ISC,M::Izy,8),I(O::NOP,M::Zpx,4),I(O::SBC,M::Zpx,4),I(O::INC,M::Zpx,6),I(O::ISC,M::Zpx,6),I(O::SED,M::Imp,2),I(O::SBC,M::Aby,4,true),I(O::NOP,M::Imp,2),I(O::ISC,M::Aby,7),I(O::NOP,M::Abx,4,true),I(O::SBC,M::Abx,4,true),I(O::INC,M::Abx,7),I(O::ISC,M::Abx,7)
}};
constexpr uint8_t C=1,Z=2,IFlag=4,D=8,B=16,U=32,V=64,N=128;
}
void Cpu6507::reset(MemoryBus& bus) noexcept {
 a_=x_=y_=0;sp_=0xfd;p_=IFlag|U;cycles_=0;jammed_=false;
 uint8_t lo=bus.read(0xfffc),hi=bus.read(0xfffd);pc_=static_cast<uint16_t>(lo|(hi<<8));
}
uint8_t Cpu6507::fetch(MemoryBus& b) noexcept {return b.read(pc_++);}
uint16_t Cpu6507::fetch16(MemoryBus& b) noexcept {uint8_t lo=fetch(b),hi=fetch(b);return static_cast<uint16_t>(lo|(hi<<8));}
void Cpu6507::push(MemoryBus& b,uint8_t v) noexcept {b.write(static_cast<uint16_t>(0x100|sp_--),v);}
uint8_t Cpu6507::pop(MemoryBus& b) noexcept {return b.read(static_cast<uint16_t>(0x100|++sp_));}
void Cpu6507::nz(uint8_t v) noexcept {p_=static_cast<uint8_t>((p_&~(N|Z))|(v==0?Z:0)|(v&N));}
void Cpu6507::adc(uint8_t v) noexcept {
 const unsigned carry=p_&C;const unsigned sum=a_+v+carry;
 const uint8_t bin=static_cast<uint8_t>(sum);
 p_=static_cast<uint8_t>((p_&~(V|C))|((~(a_^v)&(a_^bin)&0x80)?V:0));
 if(p_&D) { // NMOS: Z from binary sum; N/V after low digit correction.
   unsigned lo=(a_&15)+(v&15)+carry;
   unsigned hi=(a_>>4)+(v>>4);
   if(lo>9){lo+=6;++hi;}
   const unsigned intermediate=hi<<4;
   p_=static_cast<uint8_t>((p_&~(N|V|Z))|(intermediate&N)|(bin==0?Z:0)|
      ((~(a_^v)&(a_^intermediate)&0x80)?V:0));
   if(hi>9)hi+=6;
   if(hi>15)p_|=C;
   a_=static_cast<uint8_t>((hi<<4)|(lo&15));
 }else {if(sum>255)p_|=C;a_=bin;nz(a_);}
}
void Cpu6507::sbc(uint8_t v) noexcept {
 unsigned borrow=(p_&C)?0:1;int diff=static_cast<int>(a_)-static_cast<int>(v)-static_cast<int>(borrow);
 uint8_t bin=static_cast<uint8_t>(diff);
 p_=static_cast<uint8_t>((p_&~(V|C))|(((a_^bin)&(a_^v)&0x80)?V:0)|(diff>=0?C:0));
 nz(bin);
 if(p_&D) {
    int low=(a_&15)-(v&15)-static_cast<int>(borrow);
    int high=(a_>>4)-(v>>4);
    if(low<0){low-=6;--high;}
    if(high<0)high-=6;
    a_=static_cast<uint8_t>(((static_cast<unsigned>(high)&15u)<<4)|(low&15));
 }else a_=bin;
}
unsigned Cpu6507::step(MemoryBus& bus) noexcept {
 if(jammed_)return 0;
 uint8_t code=fetch(bus);Info desc=kOps[code];Op op=desc.op;
 unsigned ticks=desc.cycles;uint16_t addr=0;bool crossed=false;uint8_t immediate=0;
 // The 6507 exposes every CPU read/write on its bus. Previously counted-but-
 // skipped indexed and branch dummy accesses can trigger cartridge hotspots.
 uint16_t indexedDummyAddress=0;
 bool indexedMode=false;
 bool needsIndexedDummy=false;
 const bool isWriteOrRmw = op==O::STA||op==O::STX||op==O::STY||op==O::SAX||
     op==O::AHX||op==O::TAS||op==O::SHX||op==O::SHY||
     op==O::ASL||op==O::LSR||op==O::ROL||op==O::ROR||op==O::INC||op==O::DEC||
     op==O::DCP||op==O::ISC||op==O::SLO||op==O::RLA||op==O::SRE||op==O::RRA;

 auto zpWord=[&](uint8_t z)->uint16_t {uint8_t l=bus.read(z),h=bus.read(static_cast<uint8_t>(z+1));return static_cast<uint16_t>(l|(h<<8));};
 switch(desc.mode) {
 case M::Imm: immediate=fetch(bus);break;
 case M::Zp: addr=fetch(bus);break;
 case M::Zpx: {uint8_t base=fetch(bus);bus.read(base);addr=static_cast<uint8_t>(base+x_);break;}
 case M::Zpy: {uint8_t base=fetch(bus);bus.read(base);addr=static_cast<uint8_t>(base+y_);break;}
 case M::Abs: addr=op==O::JSR ? fetch(bus) : fetch16(bus);break;
 case M::Abx: {uint16_t base=fetch16(bus);addr=static_cast<uint16_t>(base+x_);crossed=((base^addr)&0xff00)!=0;
   indexedMode=true;indexedDummyAddress=static_cast<uint16_t>((base&0xff00)|(addr&0x00ff));break;}
 case M::Aby: {uint16_t base=fetch16(bus);addr=static_cast<uint16_t>(base+y_);crossed=((base^addr)&0xff00)!=0;
   indexedMode=true;indexedDummyAddress=static_cast<uint16_t>((base&0xff00)|(addr&0x00ff));break;}
 case M::Izx: {uint8_t base=fetch(bus);bus.read(base);addr=zpWord(static_cast<uint8_t>(base+x_));break;}
 case M::Izy: {uint16_t base=zpWord(fetch(bus));addr=static_cast<uint16_t>(base+y_);crossed=((base^addr)&0xff00)!=0;
   indexedMode=true;indexedDummyAddress=static_cast<uint16_t>((base&0xff00)|(addr&0x00ff));break;}
 case M::Ind: {uint16_t ptr=fetch16(bus);uint16_t hi=(ptr&0xff00)|((ptr+1)&0xff);
   // Enforce low-before-high reads: either read may activate a bank hotspot.
   uint8_t low=bus.read(ptr);uint8_t high=bus.read(hi);
   addr=static_cast<uint16_t>(low|(static_cast<uint16_t>(high)<<8));break;}
 case M::Rel: immediate=fetch(bus);break;
 default:break;
 }
 if(desc.page&&crossed)++ticks;
 needsIndexedDummy=indexedMode && (isWriteOrRmw || crossed);
 // Read the wrong-page or unindexed target BEFORE the actual effective
 // memory access; this is observable with bank-switching cartridges.
 if(needsIndexedDummy)bus.read(indexedDummyAddress);
 // Implied and accumulator instructions perform a discarded fetch of the
 // following opcode. BRK requires that read as its signature-byte fetch.
 if((desc.mode==M::Imp || desc.mode==M::Acc) && op!=O::STP)bus.read(pc_);

 auto read=[&]()->uint8_t {return desc.mode==M::Imm?immediate:bus.read(addr);};
 auto wr=[&](uint8_t val){if(desc.mode==M::Acc)a_=val;else bus.write(addr,val);};
 auto comp=[&](uint8_t reg,uint8_t val){unsigned v=static_cast<unsigned>(reg)-val;p_=static_cast<uint8_t>((p_&~C)|(reg>=val?C:0));nz(static_cast<uint8_t>(v));};
 auto branch=[&](bool taken){if(taken){uint16_t old=pc_;
     bus.read(old);pc_=static_cast<uint16_t>(pc_+static_cast<int8_t>(immediate));++ticks;
     if((old&0xff00)!=(pc_&0xff00)) {
       bus.read(static_cast<uint16_t>((old&0xff00)|(pc_&0x00ff)));++ticks;
     }
   }};
 switch(op) {
 case O::ORA:a_|=read();nz(a_);break;
 case O::AND:a_&=read();nz(a_);break;
 case O::EOR:a_^=read();nz(a_);break;
 case O::ADC:adc(read());break;
 case O::SBC:sbc(read());break;
 case O::LDA:a_=read();nz(a_);break;
 case O::LDX:x_=read();nz(x_);break;
 case O::LDY:y_=read();nz(y_);break;
 case O::STA:wr(a_);break;
 case O::STX:wr(x_);break;
 case O::STY:wr(y_);break;
 case O::TAX:x_=a_;nz(x_);break;
 case O::TAY:y_=a_;nz(y_);break;
 case O::TXA:a_=x_;nz(a_);break;
 case O::TYA:a_=y_;nz(a_);break;
 case O::TSX:x_=sp_;nz(x_);break;
 case O::TXS:sp_=x_;break;
 case O::INX:++x_;nz(x_);break;
 case O::INY:++y_;nz(y_);break;
 case O::DEX:--x_;nz(x_);break;
 case O::DEY:--y_;nz(y_);break;
 case O::CMP:comp(a_,read());break;
 case O::CPX:comp(x_,read());break;
 case O::CPY:comp(y_,read());break;
 case O::BIT:{uint8_t v=read();p_=static_cast<uint8_t>((p_&~(Z|V|N))|((a_&v)?0:Z)|(v&(N|V)));break;}
 case O::ASL:case O::LSR:case O::ROL:case O::ROR:case O::INC:case O::DEC:
 case O::DCP:case O::ISC:case O::SLO:case O::RLA:case O::SRE:case O::RRA: {
     uint8_t v=desc.mode==M::Acc?a_:read(),old=v;
     switch(op) {
     case O::ASL:case O::SLO:p_=static_cast<uint8_t>((p_&~C)|(v&0x80?C:0));v=static_cast<uint8_t>(v<<1);break;
     case O::LSR:case O::SRE:p_=static_cast<uint8_t>((p_&~C)|(v&1));v>>=1;break;
     case O::ROL:case O::RLA:{uint8_t c=p_&C;p_=static_cast<uint8_t>((p_&~C)|(v&0x80?C:0));v=static_cast<uint8_t>((v<<1)|c);break;}
     case O::ROR:case O::RRA:{uint8_t c=p_&C;p_=static_cast<uint8_t>((p_&~C)|(v&1));v=static_cast<uint8_t>((v>>1)|(c?0x80:0));break;}
     case O::INC:case O::ISC:++v;break;
     case O::DEC:case O::DCP:--v;break;
     default:break;
     }
     (void)old;
     // RMW writes old value followed by new value (observable cartridge/TIA side effects).
     if(desc.mode!=M::Acc)bus.write(addr,old);
     wr(v);
     switch(op) {
     case O::DCP:comp(a_,v);break;
     case O::ISC:sbc(v);break;
     case O::SLO:a_|=v;nz(a_);break;
     case O::RLA:a_&=v;nz(a_);break;
     case O::SRE:a_^=v;nz(a_);break;
     case O::RRA:adc(v);break;
     default:nz(v);break;
     }
     break;
 }
 case O::BPL:branch(!(p_&N));break;
 case O::BMI:branch(p_&N);break;
 case O::BVC:branch(!(p_&V));break;
 case O::BVS:branch(p_&V);break;
 case O::BCC:branch(!(p_&C));break;
 case O::BCS:branch(p_&C);break;
 case O::BNE:branch(!(p_&Z));break;
 case O::BEQ:branch(p_&Z);break;
 case O::JMP:pc_=addr;break;
 case O::JSR:{
     // JSR: opcode, target low, dummy stack read, push return high/low,
     // target high. This order preserves bank-switching side effects.
     bus.read(static_cast<uint16_t>(0x100|sp_));
     uint16_t ret=pc_;push(bus,static_cast<uint8_t>(ret>>8));push(bus,static_cast<uint8_t>(ret));
     pc_=static_cast<uint16_t>(addr | (static_cast<uint16_t>(fetch(bus))<<8));break;
 }
 case O::RTS:{bus.read(static_cast<uint16_t>(0x100|sp_));uint8_t lo=pop(bus),hi=pop(bus);pc_=static_cast<uint16_t>(lo|(hi<<8));bus.read(pc_);++pc_;break;}
 case O::BRK:{++pc_;push(bus,static_cast<uint8_t>(pc_>>8));push(bus,static_cast<uint8_t>(pc_));push(bus,p_|B|U);p_|=IFlag;uint8_t low=bus.read(0xfffe);uint8_t high=bus.read(0xffff);
     pc_=static_cast<uint16_t>(low|(static_cast<uint16_t>(high)<<8));break;}
 case O::RTI:{bus.read(static_cast<uint16_t>(0x100|sp_));p_=static_cast<uint8_t>((pop(bus)&~B)|U);uint8_t lo=pop(bus),hi=pop(bus);pc_=static_cast<uint16_t>(lo|(hi<<8));break;}
 case O::PHA:push(bus,a_);break;
 case O::PHP:push(bus,p_|B|U);break;
 case O::PLA:bus.read(static_cast<uint16_t>(0x100|sp_));a_=pop(bus);nz(a_);break;
 case O::PLP:bus.read(static_cast<uint16_t>(0x100|sp_));p_=static_cast<uint8_t>((pop(bus)&~B)|U);break;
 case O::CLC:p_&=~C;break;
 case O::SEC:p_|=C;break;
 case O::CLI:p_&=~IFlag;break;
 case O::SEI:p_|=IFlag;break;
 case O::CLD:p_&=~D;break;
 case O::SED:p_|=D;break;
 case O::CLV:p_&=~V;break;
 case O::LAX:a_=x_=read();nz(a_);break;
 case O::LAS:a_=x_=sp_=static_cast<uint8_t>(read()&sp_);nz(a_);break;
 // The magic constant is chip-dependent. $EE is a deterministic model,
 // not a claim that every physical 6507 exhibits this exact value.
 case O::ANE:a_=static_cast<uint8_t>((a_|0xee)&x_&immediate);nz(a_);break;
 case O::LXA:a_=x_=static_cast<uint8_t>((a_|0xee)&immediate);nz(a_);break;
 case O::AHX:case O::TAS:case O::SHY:case O::SHX:{
    if(op==O::TAS)sp_=static_cast<uint8_t>(a_&x_);
    uint8_t source=op==O::SHY?y_:op==O::SHX?x_:op==O::TAS?sp_:static_cast<uint8_t>(a_&x_);
    // The intermediate indexed dummy address retains the base high byte.
    uint8_t value=static_cast<uint8_t>(source&((indexedDummyAddress>>8)+1));
    if(crossed)addr=static_cast<uint16_t>((value<<8)|(addr&0xff));
    wr(value);break;
 }
 case O::SAX:wr(static_cast<uint8_t>(a_&x_));break;
 case O::ANC:a_&=read();nz(a_);p_=static_cast<uint8_t>((p_&~C)|(a_&0x80?C:0));break;
 case O::ALR:a_&=read();p_=static_cast<uint8_t>((p_&~C)|(a_&1));a_>>=1;nz(a_);break;
 case O::ARR:{
     const uint8_t masked=static_cast<uint8_t>(a_&read());
     a_=static_cast<uint8_t>((masked>>1)|((p_&C)?0x80:0));
     // NMOS decimal ARR sets N/Z/V from the rotated value, BEFORE the
     // decimal corrections; carry follows the high-digit correction.
     nz(a_);
     const bool overflow=((masked^a_)&0x40)!=0;
     bool carry=(a_&0x40)!=0;
     if(p_&D){
         if((masked&15)+(masked&1)>5)
             a_=static_cast<uint8_t>((a_&0xf0)|((a_+6)&15));
         carry=(masked&0xf0)+(masked&0x10)>0x50;
         if(carry)a_=static_cast<uint8_t>(a_+0x60);
     }
     p_=static_cast<uint8_t>((p_&~(C|V))|(carry?C:0)|(overflow?V:0));
     break;
 }
 case O::AXS:{uint8_t v=static_cast<uint8_t>(a_&x_);uint8_t rhs=read();x_=static_cast<uint8_t>(v-rhs);p_=static_cast<uint8_t>((p_&~C)|(v>=rhs?C:0));nz(x_);break;}
 case O::STP:jammed_=true;break;
 case O::NOP:
     // Memory-form unofficial NOPs still fetch their discarded operand.
     if(desc.mode!=M::Imp&&desc.mode!=M::Acc&&desc.mode!=M::Imm)bus.read(addr);
     break;
 case O::ILL:default:break;
 }
 cycles_+=ticks;return ticks;
}
} // namespace cipher2600
