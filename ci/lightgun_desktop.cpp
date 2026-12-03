#include "Cipher2600/LightGunDesktop.hpp"
#include <iostream>
#include <stdexcept>
using namespace cipher2600;
using namespace cipher2600::desktop;
namespace {unsigned checks=0;void ck(bool b,const char* m){++checks;if(!b)throw std::runtime_error(m);}}
int main(){try{
 for(int w:{1,2,160,640,960,1920})for(int h:{1,2,192,480,576,1080})for(unsigned raster:{1,192,198,228,312}){
  auto r=fitAtariVideo(w,h);
  auto a=mouseLightGun(w,h,r.x,r.y,raster,true,true);ck(a.connected&&a.trigger&&a.x==0&&a.y==0,"top left maps to first raster pixel");
  auto b=mouseLightGun(w,h,r.x+r.width-1,r.y+r.height-1,raster,true,false);ck(b.connected&&!b.trigger&&b.x==int(int64_t(r.width-1)*160/r.width)&&b.y==int(int64_t(r.height-1)*raster/r.height),"bottom right maps within raster");
  auto c=mouseLightGun(w,h,r.x+r.width/2,r.y+r.height/2,raster,true,true);ck(c.x>=0&&c.x<160&&c.y>=0&&c.y<int(raster),"center within raster");
  auto d=mouseLightGun(w,h,-1,0,raster,true,true);ck(d.connected&&!d.trigger&&d.x==-1&&d.y==-1,"outside canvas no trigger");
  auto e=mouseLightGun(w,h,r.x,r.y,raster,false,true);ck(e.connected&&!e.trigger&&e.x==-1&&e.y==-1,"inactive no trigger");
  if(r.x>0){auto f=mouseLightGun(w,h,r.x-1,r.y,raster,true,true);ck(f.connected&&f.trigger&&f.x==-1&&f.y==-1,"letterbox trigger offscreen");}
  if(r.y>0){auto f=mouseLightGun(w,h,r.x,r.y-1,raster,true,true);ck(f.connected&&f.trigger&&f.x==-1&&f.y==-1,"pillarbox trigger offscreen");}
 }
 for(int port=0;port<2;++port){InputState input;input.console.reset=true;for(int i=0;i<2;++i){input.ports[i].fire=true;input.paddles[i*2].connected=true;input.keypads[i].connected=true;input.boosters[i].connected=true;input.driving[i].connected=true;}
 applyMouseGun(input,port,mouseLightGun(960,576,480,288,198,true,true));ck(input.lightGuns[port].connected&&input.lightGuns[port].trigger,"selected port gun");ck(!input.ports[port].fire&&!input.paddles[port*2].connected&&!input.keypads[port].connected&&!input.boosters[port].connected&&!input.driving[port].connected,"same port conflict removed");int other=1-port;ck(!input.lightGuns[other].connected&&input.ports[other].fire&&input.paddles[other*2].connected&&input.keypads[other].connected&&input.boosters[other].connected&&input.driving[other].connected,"other port preserved");ck(input.console.reset,"console input preserved");
 }
 auto a=mouseLightGun(960,576,480,288,313,true,true);ck(a.trigger&&a.x==-1&&a.y==-1,"invalid raster offscreen");a=mouseLightGun(0,0,0,0,192,true,true);ck(!a.trigger&&a.x==-1&&a.y==-1,"empty canvas inactive");
 std::cout<<"PASS "<<checks<<" desktop light gun mapping assertions\n";return 0;
 }catch(const std::exception& e){std::cerr<<"FAIL after "<<checks<<": "<<e.what()<<'\n';return 1;}}
