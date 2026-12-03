#include "Cipher2600/Hardware.hpp"
#include <array>
#include <iostream>
#include <stdexcept>
using namespace cipher2600;
namespace {
unsigned checks=0;
void require(bool ok,const char* msg){++checks;if(!ok)throw std::runtime_error(msg);}
// A synthetic two-frame kernel: output solid RGB values with exact palette,
// deliberately avoiding external ROMs or game-specific behavior.
void frame(Tia& t,uint8_t color,unsigned rows){
    t.writeRegister(1,2);t.clock(3*228);
    t.writeRegister(1,0);t.writeRegister(9,color);t.clock(rows*228);
    t.writeRegister(1,2);t.clock(228);t.writeRegister(0,2);t.clock(228);t.writeRegister(0,0);
}
}
int main(){try{
    Tia t;t.reset();std::array<uint32_t,128> palette{};palette[1]=0xff0000;palette[2]=0x0000ff;palette[3]=0x00ff00;t.setReferencePalette(palette);
    std::array<uint32_t,kVideoWidth*kMaxVideoHeight> output{};
    t.writeRegister(0,2);t.clock(228);t.writeRegister(0,0); // establish software frame
    frame(t,2,4); // first meaningful frame, different height from startup frame
    const auto n=t.videoHeight()*kVideoWidth;require(n>0,"frame height");
    require(t.copyPersistenceFrame(output.data(),output.size(),50)==n,"first frame length");
    for(unsigned i=0;i<n;++i)require(output[i]==t.extendedFramebuffer()[i],"first frame or height mismatch raw");
    frame(t,4,4);require(t.videoHeight()*kVideoWidth==n,"equal frame heights");
    require(t.copyPersistenceFrame(output.data(),output.size(),50)==n,"two-frame blend length");
    unsigned purple=0;
    for(unsigned i=0;i<n;++i){if(t.extendedFramebuffer()[i]==0xff0000ffu){require(output[i]==0xff800080u,"red blue blend");++purple;}}
    require(purple>0,"visible blended pixels");
    require(t.copyPersistenceFrame(output.data(),output.size(),0)==n,"raw weight");for(unsigned i=0;i<n;++i)require(output[i]==t.extendedFramebuffer()[i],"raw frame preserved");
    require(t.copyPersistenceFrame(output.data(),output.size(),100)==n,"previous weight");for(unsigned i=0;i<n;++i)if(t.extendedFramebuffer()[i]==0xff0000ffu)require(output[i]==0xffff0000u,"previous exact pixel");
    require(t.copyPersistenceFrame(output.data(),n-1,50)==0,"small buffer rejected");require(t.copyPersistenceFrame(nullptr,n,50)==0,"null rejected");require(t.copyPersistenceFrame(output.data(),n,101)==0,"invalid weight rejected");
    auto before=t.completedFrames();t.clock(228*10);require(t.completedFrames()==before,"no fabricated frame");
    frame(t,6,6);require(t.videoHeight()*kVideoWidth!=n,"different frame height");auto m=t.copyPersistenceFrame(output.data(),output.size(),50);for(unsigned i=0;i<m;++i)require(output[i]==t.extendedFramebuffer()[i],"height change disables blend");
    t.reset();m=t.copyPersistenceFrame(output.data(),output.size(),50);for(unsigned i=0;i<m;++i)require(output[i]==0xff000000u,"reset clears previous history");
    require(cipher2600_copy_persistence_frame(nullptr,output.data(),output.size(),50)==0,"C ABI null");auto* h=cipher2600_create();require(h!=nullptr,"C ABI create");require(cipher2600_copy_persistence_frame(h,output.data(),output.size(),50)==192*160,"C ABI buffer");cipher2600_destroy(h);
    std::cout<<"PASS: "<<checks<<" display persistence assertions\n";return 0;
}catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
