// Headless, explicit-input startup evidence recorder. Never assigns PASS/FAIL.
#include "Cipher2600/Hardware.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string_view>
#include <vector>
using namespace cipher2600;
namespace {
namespace fs=std::filesystem;
long long number(std::string_view v,long long low,long long high){
    long long n=0;const auto r=std::from_chars(v.data(),v.data()+v.size(),n);
    if(v.empty()||r.ec!=std::errc()||r.ptr!=v.data()+v.size()||n<low||n>high)throw std::runtime_error("invalid number: "+std::string(v));
    return n;
}
std::vector<uint8_t> file(const fs::path& p,size_t limit){
    std::ifstream f(p,std::ios::binary|std::ios::ate);if(!f)throw std::runtime_error("cannot read "+p.string());
    auto n=f.tellg();if(n<=0||uint64_t(n)>limit)throw std::runtime_error("input size out of range: "+p.string());
    std::vector<uint8_t> b(static_cast<size_t>(n));f.seekg(0);
    if(!f.read(reinterpret_cast<char*>(b.data()),n)||f.peek()!=std::char_traits<char>::eof()||f.bad())throw std::runtime_error("read failed: "+p.string());return b;
}
std::map<unsigned,InputState> schedule(const std::vector<uint8_t>& bytes,unsigned calls){
    std::istringstream in(std::string(bytes.begin(),bytes.end()));std::string line;
    if(!std::getline(in,line))throw std::runtime_error("empty input schedule");
    if(!line.empty()&&line.back()=='\r')line.pop_back();
    const bool v3=line=="C2600-STARTUP-INPUTS 3";
    const bool v2=v3||line=="C2600-STARTUP-INPUTS 2";
    if(!v2&&line!="C2600-STARTUP-INPUTS 1")throw std::runtime_error("invalid input schedule version");
    std::map<unsigned,InputState> states;
    while(std::getline(in,line)){
        if(line.size()>256)throw std::runtime_error("oversized input row");
        std::istringstream row(line);std::array<std::string,18> a{};for(unsigned i=0;i<(v3?18u:v2?12u:10u);++i)if(!(row>>a[i]))throw std::runtime_error("incomplete input row");std::string extra;if(row>>extra)throw std::runtime_error("extra input field");
        unsigned call=number(a[0],0,calls-1);if(!states.empty()&&call<=states.rbegin()->first)throw std::runtime_error("input calls must strictly increase");
        auto mask=number(a[1],0,32767);InputState s;
        for(unsigned i=0;i<2;++i){auto& j=s.ports[i];j.up=(mask>>(5*i))&1;j.down=(mask>>(5*i+1))&1;j.left=(mask>>(5*i+2))&1;j.right=(mask>>(5*i+3))&1;j.fire=(mask>>(5*i+4))&1;}
        s.console.select=(mask>>10)&1;s.console.reset=(mask>>11)&1;s.console.color=(mask>>12)&1;s.console.p0Expert=(mask>>13)&1;s.console.p1Expert=(mask>>14)&1;
        for(unsigned i=0;i<4;++i){auto v=number(a[2+i],-1,511);if(v>=0)s.paddles[i]={true,uint8_t(v&255),bool(v&256)};}
        for(unsigned i=0;i<2;++i){auto v=number(a[6+i],-1,31);if(v>=0)s.driving[i]={true,uint8_t(v&15),bool(v&16)};}
        if(v2)for(unsigned i=0;i<2;++i){auto v=number(a[10+i],-1,3);if(v>=0)s.boosters[i]={true,bool(v&1),bool(v&2)};}
        if(v3)for(unsigned i=0;i<2;++i){
            auto x=number(a[12+3*i],-2,159),y=number(a[13+3*i],-2,311),trigger=number(a[14+3*i],0,1);
            if((x<0||y<0)&&x!=y)throw std::runtime_error("invalid light gun aim");
            if(x==-2){if(trigger)throw std::runtime_error("disconnected light gun trigger");}
            else s.lightGuns[i]={true,static_cast<int16_t>(x),static_cast<int16_t>(y),trigger!=0};
        }
        for(unsigned i=0;i<2;++i){auto v=number(a[8+i],-1,4095);if(v>=0)s.keypads[i]={true,uint16_t(v)};
            const auto& j=s.ports[i];const bool joy=j.up||j.down||j.left||j.right||j.fire;
            const bool paddle=s.paddles[2*i].connected||s.paddles[2*i+1].connected;
            if(unsigned(joy||s.boosters[i].connected)+unsigned(paddle)+unsigned(s.driving[i].connected)+unsigned(s.keypads[i].connected)+unsigned(s.lightGuns[i].connected)>1)throw std::runtime_error("conflicting controller types on port");}
        states.emplace(call,s);
    }
    if(in.bad())throw std::runtime_error("input schedule read failed");return states;
}
void ppm(const fs::path& path,const uint32_t* p,unsigned h){
    std::ofstream o(path,std::ios::binary);o<<"P6\n160 "<<h<<"\n255\n";
    for(size_t i=0;i<160u*h;++i){o.put(char(p[i]>>16));o.put(char(p[i]>>8));o.put(char(p[i]));}o.close();if(!o)throw std::runtime_error("frame output failed");
}
void u16(std::ostream& o,uint16_t v){o.put(char(v));o.put(char(v>>8));}
void u32(std::ostream& o,uint32_t v){u16(o,uint16_t(v));u16(o,uint16_t(v>>16));}
void wavHeader(std::ostream& o,uint32_t n){o.seekp(0);o.write("RIFF",4);u32(o,36+n*2);o.write("WAVEfmt ",8);u32(o,16);u16(o,1);u16(o,1);u32(o,Tia::kAudioSampleRate);u32(o,2*Tia::kAudioSampleRate);u16(o,2);u16(o,16);o.write("data",4);u32(o,n*2);}
void usage(){std::cerr<<"Usage: Cipher2600_StartupProbe ROM NTSC|PAL|SECAM CALLS NEW_OUTPUT_DIR [--inputs FILE] [--capture CALL (repeatable)] [--mapper N] [--bank N] [--blend 0..100] [--audio 0|1] [--firmware FILE --tape ORDINAL]\n";}
}
int main(int argc,char** argv){try{
    if(argc<5){usage();return 2;}std::string region=argv[2];Tia::Television tv;
    if(region=="NTSC")tv=Tia::Television::NTSC;else if(region=="PAL")tv=Tia::Television::PAL;else if(region=="SECAM")tv=Tia::Television::SECAM;else throw std::runtime_error("invalid TV standard");
    unsigned calls=number(argv[3],1,36000);fs::path output=argv[4],inputPath,firmware;int bank=-1,mapper=0,blend=-1,tape=-1;bool audio=false;
    std::set<unsigned> captures;std::set<std::string> seen;
    for(int i=5;i<argc;i+=2){if(i+1>=argc)throw std::runtime_error("missing option argument");std::string opt=argv[i];const char* arg=argv[i+1];
        if(opt=="--capture"){if(!captures.insert(number(arg,0,calls-1)).second)throw std::runtime_error("duplicate capture call");continue;}
        if(!seen.insert(opt).second)throw std::runtime_error("duplicate option");
        if(opt=="--inputs")inputPath=arg;else if(opt=="--mapper")mapper=number(arg,0,30);else if(opt=="--bank")bank=number(arg,0,255);else if(opt=="--blend")blend=number(arg,0,100);else if(opt=="--audio")audio=number(arg,0,1);else if(opt=="--firmware")firmware=arg;else if(opt=="--tape")tape=number(arg,0,65535);else throw std::runtime_error("unknown option: "+opt);}
    if(firmware.empty()!=(tape<0))throw std::runtime_error("firmware and tape options must be supplied together");
    if(captures.empty())captures.insert(calls-1);
    if(captures.size()>256)throw std::runtime_error("too many captures");
    const auto inputBytes=inputPath.empty()?std::vector<uint8_t>{}:file(inputPath,1024*1024);
    auto states=inputPath.empty()?std::map<unsigned,InputState>{}:schedule(inputBytes,calls);
    auto rom=file(argv[1],8u*1024*1024);Core c;c.initialize();c.setTelevision(tv);std::string why;
    if(!c.loadRom(rom,Cartridge::Mapper(mapper),&why))throw std::runtime_error("ROM load failed: "+why);
    if(bank>=0&&!c.setCartridgeStartBank(bank))throw std::runtime_error("invalid start bank");
    if(!firmware.empty()){
        if(c.cartridge().mapper()!=Cartridge::Mapper::Supercharger)throw std::runtime_error("firmware requires Supercharger cartridge");
        auto fw=file(firmware,2048);if(fw.size()!=2048||!c.setSuperchargerFirmware(fw.data(),fw.size())||!c.prepareSuperchargerTape(unsigned(tape)))throw std::runtime_error("invalid Supercharger firmware or tape");}
    // Single new directory; refusal to overwrite anything, including ROMs or captures.
    if(!fs::create_directory(output))throw std::runtime_error("output directory already exists or cannot be created");
    std::ofstream trace(output/"trace.tsv"),config(output/"config.tsv");if(!trace||!config)throw std::runtime_error("cannot open evidence files");
    config<<"key\tvalue\nregion\t"<<region<<"\nmapper\t"<<int(c.cartridge().mapper())<<"\nstart_bank_override\t"<<bank<<"\nrequested_mapper\t"<<mapper<<"\nrequested_calls\t"<<calls<<"\nfirmware_mode\t"<<!firmware.empty()<<"\ntape_ordinal\t"<<tape<<"\nblend_weight\t"<<blend<<"\naudio_export\t"<<audio<<"\ncapture_calls\t";
    bool first=true;for(auto call:captures){if(!first)config<<',';config<<call;first=false;}config<<'\n';config.close();if(!config)throw std::runtime_error("configuration output failed");
    if(!inputPath.empty()){std::ofstream recorded(output/"inputs.txt",std::ios::binary);recorded.write(reinterpret_cast<const char*>(inputBytes.data()),static_cast<std::streamsize>(inputBytes.size()));recorded.close();if(!recorded)throw std::runtime_error("input evidence write failed");}
    std::ofstream wav;uint32_t total=0;if(audio){wav.open(output/"audio.wav",std::ios::binary);if(!wav)throw std::runtime_error("audio output open failed");wavHeader(wav,0);}
    trace<<"call\tcycles\tvsync\theight\tpc\tjam\taudio_samples\taudio_nonzero\taudio_peak\tframe_hash\tframe_colors\n";
    bool jam=false,stopped=false;unsigned done=0;InputState input;c.setInput(input);
    for(unsigned i=0;i<calls;++i){auto it=states.find(i);if(it!=states.end()){input=it->second;c.setInput(input);}
        unsigned cycles=c.stepFrame();auto pcm=c.tiaAudio();unsigned peak=0;size_t nz=0;for(int16_t v:pcm){peak=std::max(peak,unsigned(v<0?-int(v):int(v)));nz+=v!=0;if(audio)u16(wav,uint16_t(v));}
        if(audio){if(pcm.size()>(UINT32_MAX-36)/2-total)throw std::runtime_error("audio WAV too large");total+=uint32_t(pcm.size());if(!wav)throw std::runtime_error("audio write failed");}
        auto height=c.tia().videoHeight();jam=c.cpu().jammed();trace<<i<<'\t'<<cycles<<'\t'<<c.tia().completedFrames()<<'\t'<<height<<'\t'<<std::hex<<c.cpu().programCounter()<<std::dec<<'\t'<<jam<<'\t'<<pcm.size()<<'\t'<<nz<<'\t'<<peak<<'\t';
        if(captures.count(i)&&c.tia().completedFrames()){
            const auto& frame=c.tia().extendedFramebuffer();std::set<uint32_t> colors;uint64_t hash=14695981039346656037ull;
            for(size_t j=0;j<160u*height;++j){colors.insert(frame[j]);hash^=frame[j];hash*=1099511628211ull;}
            trace<<hash<<'\t'<<colors.size();auto prefix="call-"+std::to_string(i);ppm(output/(prefix+"-raw.ppm"),frame.data(),height);
            if(blend>=0){std::array<uint32_t,kVideoWidth*kMaxVideoHeight> buf{};if(c.tia().copyPersistenceFrame(buf.data(),buf.size(),unsigned(blend))!=160u*height)throw std::runtime_error("persistence copy failed");ppm(output/(prefix+"-blend.ppm"),buf.data(),height);}
        }else trace<<'-'<<'\t'<<'-';trace<<'\n';if(!trace)throw std::runtime_error("trace write failed");++done;stopped=!cycles;if(jam||stopped)break;
    }
    if(audio){wavHeader(wav,total);wav.close();if(!wav)throw std::runtime_error("audio finalization failed");}trace.close();if(!trace)throw std::runtime_error("trace finalization failed");
    std::cout<<"Recorded "<<done<<" calls, "<<c.tia().completedFrames()<<" VSYNC; manual evidence review required.\n";return jam||stopped||done!=calls?3:0;
}catch(const std::exception& e){std::cerr<<"Startup probe: "<<e.what()<<'\n';return 2;}}
