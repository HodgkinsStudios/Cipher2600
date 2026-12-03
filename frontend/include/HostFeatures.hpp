#pragma once
#include "Cipher2600/Hardware.hpp"
#include <zlib.h>
#include <algorithm>
#include <array>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include <deque>
#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <archive.h>
#include <archive_entry.h>
namespace c2600ui {
namespace fs=std::filesystem;
using Bytes=std::vector<uint8_t>;
using namespace cipher2600;
inline Bytes read(const fs::path& p,size_t limit=64*1024*1024){std::error_code ec;auto n=fs::file_size(p,ec);if(ec||!n||n>limit)return {};Bytes b(size_t(n),0);std::ifstream f(p,std::ios::binary);if(!f.read(reinterpret_cast<char*>(b.data()),b.size()))return {};return b;}
inline bool atomicWrite(const fs::path& p,const Bytes& b){std::error_code ec;fs::create_directories(p.parent_path(),ec);if(ec)return false;std::string tmp=p.string()+".tmp-XXXXXX";int fd=mkstemp(tmp.data());if(fd<0)return false;FILE* f=fdopen(fd,"wb");bool ok=false;if(f){bool w=fwrite(b.data(),1,b.size(),f)==b.size(),fl=fflush(f)==0,cl=fclose(f)==0;ok=w&&fl&&cl;}else close(fd);if(ok){fs::rename(tmp,p,ec);ok=!ec;}if(!ok)fs::remove(tmp,ec);return ok;}
inline bool atomicText(const fs::path& p,const std::string& t){return atomicWrite(p,Bytes(t.begin(),t.end()));}
inline fs::path dataRoot(){const char* d=getenv("XDG_DATA_HOME"),*h=getenv("HOME");return (d&&*d?fs::path(d):h&&*h?fs::path(h)/".local/share":fs::path("."))/"HodgkinsStudios/Cipher2600";}
inline std::string lower(std::string t){for(char& c:t)c=char(std::tolower(static_cast<unsigned char>(c)));return t;}
inline std::string hex(unsigned v,int w){std::ostringstream o;o<<std::uppercase<<std::hex<<std::setfill('0')<<std::setw(w)<<v;return o.str();}
inline std::string safe(std::string t){for(char& c:t)if(!std::isalnum(static_cast<unsigned char>(c))&&c!='-'&&c!='_')c='_';if(t.size()>96)t.resize(96);return t.empty()?"2600":t;}
inline uint32_t checksum(const Bytes& b){return uint32_t(::crc32(0,b.data(),b.size()));}
inline bool rawExtension(const fs::path& p){auto e=lower(p.extension().string());return e==".a26"||e==".bin"||e==".rom"||e==".2600";}
inline bool loadRomFile(const fs::path& p,Bytes& data,std::string& member,std::string& error){
    constexpr size_t max=512*1024;data.clear();member=p.filename().string();auto e=lower(p.extension().string());
    if(rawExtension(p)){data=read(p,max);if(data.empty()){error="EMPTY, UNREADABLE OR OVERSIZED ROM";return false;}return true;}
    if(e!=".zip"&&e!=".7z"){error="UNSUPPORTED ROM EXTENSION";return false;}
    auto* a=archive_read_new();archive_read_support_filter_all(a);archive_read_support_format_zip(a);archive_read_support_format_7zip(a);
    bool ok=false;unsigned found=0;if(archive_read_open_filename(a,p.c_str(),10240)==ARCHIVE_OK){archive_entry* en=nullptr;int status;
      while((status=archive_read_next_header(a,&en))==ARCHIVE_OK){const char* name=archive_entry_pathname(en);if(!name||archive_entry_filetype(en)!=AE_IFREG||!rawExtension(name)){archive_read_data_skip(a);continue;}if(++found>1){error="ARCHIVE CONTAINS MULTIPLE ROMS";break;}if(archive_entry_size(en)>int64_t(max)||archive_entry_is_encrypted(en)>0){error="ROM TOO LARGE OR ENCRYPTED";break;}member=fs::path(name).filename().string();uint8_t buf[4096];la_ssize_t n;while((n=archive_read_data(a,buf,sizeof buf))>0){if(data.size()+size_t(n)>max){n=-1;break;}data.insert(data.end(),buf,buf+n);}if(n<0||data.empty()){error="INVALID ARCHIVE PAYLOAD";break;}}
      ok=status==ARCHIVE_EOF&&found==1&&!data.empty();}
    archive_read_free(a);if(!ok){data.clear();if(error.empty())error="ARCHIVE MUST CONTAIN ONE READABLE ROM";}return ok;
}
// Explicit wire format; no raw C++ object serialization or pointer addresses.
inline void put32(Bytes& b,uint32_t v){for(int i=0;i<4;++i)b.push_back(uint8_t(v>>(8*i)));}
inline uint32_t get32(const uint8_t* p){return uint32_t(p[0])|uint32_t(p[1])<<8|uint32_t(p[2])<<16|uint32_t(p[3])<<24;}
inline unsigned bits(bool a,bool b,bool c=false,bool d=false,bool e=false){return a|b<<1|c<<2|d<<3|e<<4;}
constexpr size_t inputSize=31,maxFrames=216000; // up to ~one hour at 60 Hz, replay may take time
using PackedInput=std::array<uint8_t,inputSize>;
inline PackedInput pack(const InputState& v){PackedInput b{};size_t i=0;for(auto j:v.ports)b[i++]=bits(j.up,j.down,j.left,j.right,j.fire);auto c=v.console;b[i++]=bits(c.select,c.reset,c.color,c.p0Expert,c.p1Expert);for(auto p:v.paddles){b[i++]=bits(p.connected,p.fire);b[i++]=p.position;}for(auto d:v.driving){b[i++]=bits(d.connected,d.fire);b[i++]=d.position;}for(auto k:v.keypads){b[i++]=k.connected;b[i++]=uint8_t(k.keys);b[i++]=uint8_t(k.keys>>8);}for(auto g:v.boosters)b[i++]=bits(g.connected,g.trigger,g.thumb);for(auto g:v.lightGuns){b[i++]=bits(g.connected,g.trigger);b[i++]=g.x<0?255:uint8_t(g.x);b[i++]=uint8_t(g.y<0?0xffff:g.y);b[i++]=uint8_t((g.y<0?0xffff:g.y)>>8);}return b;}
// 3+8+4+6+2+8 = 31 bytes; checked against explicit layout below.
inline bool unpack(const PackedInput& b,InputState& v){size_t i=0;auto flag=[](unsigned n,int bit){return bool(n&(1u<<bit));};v={};for(auto& j:v.ports){auto a=b[i++];if(a>31)return false;j={flag(a,0),flag(a,1),flag(a,2),flag(a,3),flag(a,4)};}auto a=b[i++];if(a>31)return false;v.console={flag(a,0),flag(a,1),flag(a,2),flag(a,3),flag(a,4)};for(auto& p:v.paddles){a=b[i++];if(a>3)return false;p={flag(a,0),b[i++],flag(a,1)};}for(auto& d:v.driving){a=b[i++];if(a>3||b[i]>15)return false;d={flag(a,0),b[i++],flag(a,1)};}for(auto& k:v.keypads){a=b[i++];unsigned l=b[i++],h=b[i++];if(a>1||h>15)return false;k={a!=0,uint16_t(l|(h<<8))};}for(auto& g:v.boosters){a=b[i++];if(a>7)return false;g={flag(a,0),flag(a,1),flag(a,2)};}for(auto& g:v.lightGuns){a=b[i++];unsigned x=b[i++],l=b[i++],h=b[i++],y=l|(h<<8);if(a>3||(x>=160&&x!=255)||(y>=312&&y!=65535))return false;g={flag(a,0),int16_t(x==255?-1:int(x)),int16_t(y==65535?-1:int(y)),flag(a,1)};}return i==b.size();}
struct Journal {uint32_t romCrc=0,romSize=0,region=0,mapper=0;int bank=-1;uint32_t start=0;std::array<uint8_t,256> flash{};std::vector<PackedInput> frames;Journal(){flash.fill(0xff);}};
inline Bytes encode(const Journal& j){Bytes b{'C','2','6','J','N','L','2',0};put32(b,j.romCrc);put32(b,j.romSize);put32(b,j.region);put32(b,j.mapper);put32(b,uint32_t(j.bank+1));put32(b,j.start);put32(b,j.frames.size());b.insert(b.end(),j.flash.begin(),j.flash.end());for(auto& f:j.frames)b.insert(b.end(),f.begin(),f.end());put32(b,checksum(b));return b;}
inline bool decode(const Bytes& b,Journal& j){if(b.size()<296||std::string(b.begin(),b.begin()+7)!="C26JNL2"||b[7]!=0)return false;auto count=get32(&b[32]);if(count>maxFrames||b.size()!=296+size_t(count)*inputSize)return false;if(get32(&b[b.size()-4])!=uint32_t(::crc32(0,b.data(),b.size()-4)))return false;Journal x;x.romCrc=get32(&b[8]);x.romSize=get32(&b[12]);x.region=get32(&b[16]);x.mapper=get32(&b[20]);auto bank=get32(&b[24]);x.start=get32(&b[28]);if(x.region>2||x.mapper>30||x.mapper==13||bank>64||x.start>count)return false;x.bank=int(bank)-1;std::copy_n(b.begin()+36,256,x.flash.begin());x.frames.resize(count);size_t i=292;for(auto& p:x.frames){std::copy_n(b.begin()+i,inputSize,p.begin());InputState v;if(!unpack(p,v))return false;i+=inputSize;}j=std::move(x);return true;}
inline std::unique_ptr<Core> startCore(const Bytes& rom,const Journal& j,std::string& error){if(j.romSize!=rom.size()||j.romCrc!=checksum(rom)){error="ROM MISMATCH";return {};}auto c=std::make_unique<Core>();c->initialize();c->setTelevision(static_cast<Tia::Television>(j.region));if(!c->loadRom(rom,static_cast<Cartridge::Mapper>(j.mapper),&error))return {};if(j.bank>=0&&!c->setCartridgeStartBank(j.bank)){error="INVALID START BANK";return {};}if(c->cartridge().mapper()==Cartridge::Mapper::FA2&&!c->importFA2Flash(j.flash.data(),j.flash.size())){error="FLASH IMPORT FAILED";return {};}return c;}
inline bool replay(Core& c,const Journal& j,size_t from,size_t to){if(from>to||to>j.frames.size())return false;for(size_t i=from;i<to;++i){InputState v;if(!unpack(j.frames[i],v))return false;c.setInput(v);if(!c.stepFrame()||c.cpu().jammed())return false;c.tiaAudio();}return true;}
struct RewindPoint{size_t index;std::unique_ptr<Core> core;};
class History {std::deque<RewindPoint> points;public:void clear(){points.clear();}void push(const Core& c,size_t i){if(!points.empty()&&i%8!=0)return;points.push_back({i,std::make_unique<Core>(c)});size_t cost=sizeof(Core)+c.cartridge().size()+64000;while(points.size()>1&&(i-points.front().index>600||points.size()*cost>64*1024*1024))points.pop_front();}std::unique_ptr<Core> rewind(const Journal& j,size_t target){if(points.empty()||target<points.front().index)return {};while(points.size()>1&&points.back().index>target)points.pop_back();auto c=std::make_unique<Core>(*points.back().core);if(!replay(*c,j,points.back().index,target))return {};return c;}};
inline bool parseCheat(std::string s,uint8_t& address,uint8_t& value){s.erase(std::remove_if(s.begin(),s.end(),[](char c){return c==' '||c==':'||c=='-';}),s.end());if(s.size()!=4||!std::all_of(s.begin(),s.end(),[](unsigned char c){return std::isxdigit(c);}))return false;unsigned n=std::stoul(s,nullptr,16);address=n>>8;value=n&255;return address>=0x80;}
}
