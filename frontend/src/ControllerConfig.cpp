#include "Cipher2600/ControllerConfig.hpp"
#include "SDL.h"
#include <filesystem>
#include <fstream>
#include <cstdlib>
#include <sstream>
namespace cipher2600 { namespace {
constexpr const char* ids[kSlotCount] = {"P1Up", "P1Down", "P1Left", "P1Right", "P1Fire", "P2Up", "P2Down", "P2Left", "P2Right", "P2Fire", "Select", "Reset", "Pause", "P1Pin5", "P1Pin9", "P2Pin5", "P2Pin9", "P1Key1", "P1Key2", "P1Key3", "P1Key4", "P1Key5", "P1Key6", "P1Key7", "P1Key8", "P1Key9", "P1KeyStar", "P1Key0", "P1KeyHash", "P2Key1", "P2Key2", "P2Key3", "P2Key4", "P2Key5", "P2Key6", "P2Key7", "P2Key8", "P2Key9", "P2KeyStar", "P2Key0", "P2KeyHash", "SaveState", "LoadState", "NextSlot", "Screenshot", "Record", "StopRecord", "Rewind", "FastForward"};
constexpr const char* names[kSlotCount] = {"Up", "Down", "Left", "Right", "Fire", "Up", "Down", "Left", "Right", "Fire", "Select", "Reset", "Pause", "Port 1 pin 5", "Port 1 pin 9", "Port 2 pin 5", "Port 2 pin 9", "Port 1 keypad 1", "Port 1 keypad 2", "Port 1 keypad 3", "Port 1 keypad 4", "Port 1 keypad 5", "Port 1 keypad 6", "Port 1 keypad 7", "Port 1 keypad 8", "Port 1 keypad 9", "Port 1 keypad *", "Port 1 keypad 0", "Port 1 keypad #", "Port 2 keypad 1", "Port 2 keypad 2", "Port 2 keypad 3", "Port 2 keypad 4", "Port 2 keypad 5", "Port 2 keypad 6", "Port 2 keypad 7", "Port 2 keypad 8", "Port 2 keypad 9", "Port 2 keypad *", "Port 2 keypad 0", "Port 2 keypad #", "Save state", "Load state", "Next slot", "Screenshot", "Record", "Stop record", "Rewind", "Fast forward"};

PadBinding button(int v){return {PadBinding::Kind::Button,v,0};}
int special(int sc){return 1000+sc;}
}
ControllerConfig::ControllerConfig(){setDefaults();}
const char* ControllerConfig::keyId(Slot s){return ids[slotIndex(s)];}
std::string ControllerConfig::label(Slot s){return names[slotIndex(s)];}
void ControllerConfig::setDefaults(){
 connected={true,true};boosterEnabled.fill(false);drivingEnabled.fill(false);paddlesEnabled.fill(false);keypadEnabled.fill(false);exclusive=true;
 keyboard={special(82),special(81),special(80),special(79),'Z','W','S','A','D','G',special(58),special(59),special(60),'X','C','H','J','1','2','3','4','5','6','7','8','9','V','0','B',special(89),special(90),special(91),special(92),special(93),special(94),special(95),special(96),special(97),special(85),special(98),special(99),special(62),special(65),special(63),special(66),special(67),special(69),'R','T'};
 gamepad={button(11),button(12),button(13),button(14),button(0),button(11),button(12),button(13),button(14),button(0),button(4),button(6),button(3),button(1),button(2),button(1),button(2)};
}
std::string ControllerConfig::savePath(){const char* d=getenv("XDG_DATA_HOME"),*h=getenv("HOME");return ((d&&*d?std::filesystem::path(d):h?std::filesystem::path(h)/".local/share":std::filesystem::path("."))/"HodgkinsStudios/Cipher2600/config/controller-v2.ini").string();}
bool ControllerConfig::load(){setDefaults();std::ifstream f(savePath());std::string tag;while(f>>tag){int i,k,a,b,c;if(tag=="bind"&&f>>i>>k>>a>>b>>c){if(i>=0&&i<kSlotCount&&k>=0&&k<1512&&a>=0&&a<=5&&b>=0&&b<256&&c>=-1&&c<=15){keyboard[i]=k;gamepad[i]={static_cast<PadBinding::Kind>(a),b,c};}}else if(tag=="port"&&f>>i>>k>>a){if(i>=0&&i<2){connected[i]=k!=0;boosterEnabled[i]=a==1;drivingEnabled[i]=a==2;paddlesEnabled[i]=a==3;keypadEnabled[i]=a==4;}}else{std::string line;std::getline(f,line);}}return !f.bad();}
bool ControllerConfig::save()const{std::filesystem::path p(savePath());std::error_code e;std::filesystem::create_directories(p.parent_path(),e);if(e)return false;auto tmp=p;tmp+=".tmp";std::ofstream f(tmp);for(int i=0;i<kSlotCount;++i)f<<"bind "<<i<<' '<<keyboard[i]<<' '<<int(gamepad[i].kind)<<' '<<gamepad[i].code<<' '<<gamepad[i].sign<<'\n';for(int p=0;p<2;++p)f<<"port "<<p<<' '<<connected[p]<<' '<<(keypadEnabled[p]?4:drivingEnabled[p]?2:paddlesEnabled[p]?3:boosterEnabled[p]?1:0)<<'\n';f.close();if(!f)return false;std::filesystem::rename(tmp,p,e);return !e;}
std::string ControllerConfig::keyName(int k){if(!k)return "UNASSIGNED";if(k<128)return std::string(1,char(k));if(k>=1058&&k<=1069)return "F"+std::to_string(k-1057);switch(k){case 1082:return "UP";case 1081:return "DOWN";case 1080:return "LEFT";case 1079:return "RIGHT";case 1040:return "ENTER";case 1044:return "SPACE";default:return "KEY "+std::to_string(k-1000);}}
std::string ControllerConfig::padName(PadBinding b){if(b.kind==PadBinding::Kind::None)return "UNASSIGNED";const char* kinds[]={"","PAD","AXIS","JOY BTN","JOY AXIS","HAT"};return std::string(kinds[int(b.kind)])+" "+std::to_string(b.code)+(b.sign?" / "+std::to_string(b.sign):"");}
}
