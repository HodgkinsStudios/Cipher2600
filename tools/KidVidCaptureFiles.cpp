#include "KidVidCaptureFiles.hpp"
#include "Cipher2600/Hardware.hpp"
#include "Cipher2600/detail/PcmWave.hpp"
#include <charconv>
#include <cstring>
#include <fstream>
#include <limits>
#include <string_view>
#include <utility>
namespace cipher2600::capture {
namespace {
bool fail(std::string& error,const char* message){error=message;return false;}
bool number(std::string_view v,uint64_t& n){
    if(v.empty())return false;
    const auto r=std::from_chars(v.data(),v.data()+v.size(),n);
    return r.ec==std::errc()&&r.ptr==v.data()+v.size();
}
// Limit line storage even for an untrusted, arbitrarily long trace row.
bool line(std::istream& in,std::string& text){
    text.clear();char c;
    while(in.get(c)){
        if(c=='\n'){if(!text.empty()&&text.back()=='\r')text.pop_back();return true;}
        if(text.size()==128){in.setstate(std::ios::failbit);return false;}
        text.push_back(c);
    }
    if(in.eof()&&!in.bad()&&!text.empty()){if(text.back()=='\r')text.pop_back();return true;}
    return false;
}
}
bool readEdges(std::istream& in,Edges& result,std::string& error){
    Edges e;std::string s;uint64_t n=0;
    if(!line(in,s)||s!="C2600-KIDVID-EDGES 1")return fail(error,"invalid edge format/version");
    const auto field=[&](std::string_view name,uint64_t& out){return line(in,s)&&s.compare(0,name.size(),name)==0&&number(std::string_view(s).substr(name.size()),out);};
    if(!field("tick_rate=",n)||!n||n>KidVidTransport::kMaxEdgeRate)return fail(error,"invalid tick_rate");
    e.rate=static_cast<unsigned>(n);
    if(!field("duration_ticks=",e.duration)||!e.duration||e.duration>std::numeric_limits<size_t>::max())return fail(error,"invalid duration_ticks");
    if(!field("initial_high=",n)||n>1)return fail(error,"invalid initial_high");
    e.initialHigh=n!=0;
    if(!line(in,s)||s!="edges:")return fail(error,"missing edges marker");
    uint64_t last=0;
    while(line(in,s)){
        if(!number(s,n)||n<=last||n>=e.duration)return fail(error,"edge must be strictly increasing and inside recording duration");
        if(e.toggles.size()==KidVidTransport::kMaxEdges)return fail(error,"too many edges");
        e.toggles.push_back(n);last=n;
    }
    if(!in.eof()||in.bad())return fail(error,"edge stream read failure or oversized line");
    result=std::move(e);error.clear();return true;
}
bool readInputs(std::istream& in,unsigned calls,std::vector<InputEvent>& result,std::string& error){
    std::string s;std::vector<InputEvent> events;
    if(!line(in,s)||s!="C2600-INPUTS 1")return fail(error,"invalid inputs version");
    while(line(in,s)){
        const auto tab=s.find('\t');uint64_t call=0,mask=0;
        if(tab==std::string::npos||!number(std::string_view(s).substr(0,tab),call)||!number(std::string_view(s).substr(tab+1),mask)||call>=calls||mask>32767||(!events.empty()&&call<=events.back().call))return fail(error,"invalid or unsorted input event");
        events.push_back({static_cast<unsigned>(call),static_cast<uint16_t>(mask)});
    }
    if(!in.eof()||in.bad())return fail(error,"input event stream read failure");
    result=std::move(events);error.clear();return true;
}
bool readMonoPcm(const std::vector<uint8_t>& b,Voice& result,std::string& error){
    detail::PcmWave wav;
    if(!detail::parsePcmWave(b.data(),b.size(),1,KidVidTransport::kMaxSamples,wav))
        return fail(error,"voice must be complete mono integer PCM8/16/24/32 WAV");
    Voice v;v.rate=wav.rate;v.samples.resize(wav.frames);
    for(size_t i=0;i<wav.frames;++i)v.samples[i]=wav.sample(i,0);
    result=std::move(v);error.clear();return true;
}
bool readFile(const std::string& path,size_t limit,std::vector<uint8_t>& result,std::string& error){
    std::ifstream in(path,std::ios::binary|std::ios::ate);if(!in)return fail(error,"cannot open input file");
    const auto n=in.tellg();if(n<=0||uint64_t(n)>limit)return fail(error,"input size outside supported range");
    std::vector<uint8_t> b(static_cast<size_t>(n));in.seekg(0);if(!in.read(reinterpret_cast<char*>(b.data()),n)||in.peek()!=std::char_traits<char>::eof()||in.bad())return fail(error,"input changed or read failed");
    result=std::move(b);error.clear();return true;
}
}
