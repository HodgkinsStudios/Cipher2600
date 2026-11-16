// CP02 input-device tests compile the actual InputManager against a simulated
// SDL2 layer. No USB hardware, wxWidgets or SDL2 development packages needed.
#include "Cipher2600/InputManager.hpp"
#include <cassert>
#include <array>
using namespace cipher2600;
namespace {
struct Sim {
    SDL_Joystick j{0};
    SDL_GameController c{0};
    bool present=false,mapped=false;
    std::array<int16_t,6> axes{};
    std::array<uint8_t,24> buttons{};
    uint8_t hat=0;
} devices[3];
int deviceCount=0;
void setup(int count) {
    deviceCount=count;
    for(int i=0;i<3;++i){devices[i]=Sim{}; devices[i].present=i<count;devices[i].mapped=true; devices[i].j.index=i;devices[i].c.index=i;}
}
}
int SDL_InitSubSystem(unsigned){return 0;}
void SDL_QuitSubSystem(unsigned){}
int SDL_GameControllerEventState(int){return 1;}
int SDL_JoystickEventState(int){return 1;}
int SDL_NumJoysticks(){return deviceCount;}
int SDL_IsGameController(int i){return i>=0 && i<deviceCount && devices[i].mapped;}
SDL_GameController* SDL_GameControllerOpen(int i){return SDL_IsGameController(i)?&devices[i].c:nullptr;}
void SDL_GameControllerClose(SDL_GameController*){}
SDL_Joystick* SDL_GameControllerGetJoystick(SDL_GameController* c){return &devices[c->index].j;}
SDL_Joystick* SDL_JoystickOpen(int i){return i>=0&&i<deviceCount ? &devices[i].j:nullptr;}
void SDL_JoystickClose(SDL_Joystick*){}
SDL_JoystickID SDL_JoystickInstanceID(SDL_Joystick* j){return 100+j->index;}
int SDL_JoystickGetAttached(SDL_Joystick* j){return devices[j->index].present;}
int SDL_GameControllerGetButton(SDL_GameController* c,SDL_GameControllerButton b){return devices[c->index].buttons.at(b);}
Sint16 SDL_GameControllerGetAxis(SDL_GameController* c,SDL_GameControllerAxis a){return devices[c->index].axes.at(a);}
int SDL_JoystickNumButtons(SDL_Joystick*){return 24;}
int SDL_JoystickNumAxes(SDL_Joystick*){return 6;}
int SDL_JoystickNumHats(SDL_Joystick*){return 1;}
Uint8 SDL_JoystickGetButton(SDL_Joystick* j,int b){return devices[j->index].buttons.at(b);}
Sint16 SDL_JoystickGetAxis(SDL_Joystick* j,int a){return devices[j->index].axes.at(a);}
Uint8 SDL_JoystickGetHat(SDL_Joystick* j,int){return devices[j->index].hat;}
const char* SDL_JoystickName(SDL_Joystick*){return "Mock controller";}
namespace cipher2600 {
// Avoid bringing wxConfig (or any GUI code) into these pure input tests.
ControllerConfig::ControllerConfig(){setDefaults();}
void ControllerConfig::setDefaults(){
    keyboard.fill(0);gamepad.fill({});
    keyboard[slotIndex(Slot::P1Up)]='W';
    keyboard[slotIndex(Slot::P1Fire)]=' ';
    for(int p=0;p<2;++p) {
        const int n=p*5;
        gamepad[n+0]={PadBinding::Kind::Button,SDL_CONTROLLER_BUTTON_DPAD_UP,0};
        gamepad[n+1]={PadBinding::Kind::Button,SDL_CONTROLLER_BUTTON_DPAD_DOWN,0};
        gamepad[n+2]={PadBinding::Kind::Button,SDL_CONTROLLER_BUTTON_DPAD_LEFT,0};
        gamepad[n+3]={PadBinding::Kind::Button,SDL_CONTROLLER_BUTTON_DPAD_RIGHT,0};
        gamepad[n+4]={PadBinding::Kind::Button,SDL_CONTROLLER_BUTTON_A,0};
    }
}
}
int main(){
    setup(2);
    ControllerConfig map;
    InputManager input;
    assert(input.ready() && input.controllerCount()==2);
    assert(input.portForInstance(100)==0 && input.portForInstance(101)==1);
    assert(input.portForInstance(666)==-1);
    // The keyboard does not go dead when a gamepad is connected.
    input.onKeyDown('w');
    assert(input.isPressed(Slot::P1Up,map));
    input.onKeyUp('w');
    assert(!input.isPressed(Slot::P1Up,map));
    devices[0].buttons[SDL_CONTROLLER_BUTTON_DPAD_UP]=1;
    assert(input.sample(map).ports[0].up);
    devices[0].buttons[SDL_CONTROLLER_BUTTON_DPAD_UP]=0;
    // Each D-pad direction must appear as that SAME semantic direction.
    const int buttonForDir[4]={SDL_CONTROLLER_BUTTON_DPAD_UP,SDL_CONTROLLER_BUTTON_DPAD_DOWN,
        SDL_CONTROLLER_BUTTON_DPAD_LEFT,SDL_CONTROLLER_BUTTON_DPAD_RIGHT};
    for(int d=0;d<4;++d) {
        devices[0].buttons[buttonForDir[d]]=1;
        auto s=input.sample(map).ports[0];
        const bool pressed[4]={s.up,s.down,s.left,s.right};
        for(int other=0;other<4;++other)assert(pressed[other]==(d==other));
        devices[0].buttons[buttonForDir[d]]=0;
    }
    // Standard pad stick: horizontal is LEFTX and vertical is LEFTY.
    const int axisForDir[4]={SDL_CONTROLLER_AXIS_LEFTY,SDL_CONTROLLER_AXIS_LEFTY,
        SDL_CONTROLLER_AXIS_LEFTX,SDL_CONTROLLER_AXIS_LEFTX};
    const int signForDir[4]={-1,1,-1,1};
    for(int d=0;d<4;++d) {
        devices[0].axes[axisForDir[d]]=static_cast<int16_t>(signForDir[d]*25000);
        auto s=input.sample(map).ports[0];
        const bool pressed[4]={s.up,s.down,s.left,s.right};
        for(int other=0;other<4;++other)assert(pressed[other]==(d==other));
        devices[0].axes[axisForDir[d]]=0;
    }
    devices[0].axes[SDL_CONTROLLER_AXIS_LEFTY]=-24576;
    assert(input.sample(map).ports[0].up); // Xbox-style analog stick fallback.
    devices[0].axes[SDL_CONTROLLER_AXIS_LEFTY]=-4000;
    assert(!input.sample(map).ports[0].up); // Deadzone.
    devices[1].buttons[SDL_CONTROLLER_BUTTON_A]=1;
    assert(input.sample(map).ports[1].fire && !input.sample(map).ports[0].fire);
    devices[1].buttons[SDL_CONTROLLER_BUTTON_A]=0;
    // Raw USB joystick not registered as an SDL GameController.
    devices[0].mapped=false;devices[1].mapped=false;
    input.refreshControllers();
    assert(input.controllerCount()==2 && !input.isMappedController(0));
    devices[0].hat=SDL_HAT_UP|SDL_HAT_LEFT;
    assert(input.sample(map).ports[0].up && input.sample(map).ports[0].left);
    devices[0].hat=0;
    const int rawAxes[4]={1,1,0,0};
    const int rawSigns[4]={-1,1,-1,1};
    for(int d=0;d<4;++d) {
        devices[0].axes[rawAxes[d]]=static_cast<int16_t>(rawSigns[d]*25000);
        auto s=input.sample(map).ports[0];
        const bool pressed[4]={s.up,s.down,s.left,s.right};
        for(int other=0;other<4;++other)assert(pressed[other]==(d==other));
        devices[0].axes[rawAxes[d]]=0;
    }
    devices[0].axes[1]=-25000;
    assert(input.sample(map).ports[0].up);
    devices[0].axes[1]=0;
    devices[0].buttons[0]=1;
    assert(input.sample(map).ports[0].fire);
    devices[0].buttons[0]=0;
    map.gamepad[slotIndex(Slot::P1Fire)]={PadBinding::Kind::RawButton,5,0};
    devices[0].buttons[5]=1;
    assert(input.sample(map).ports[0].fire);
    devices[0].buttons[5]=0;
    map.gamepad[slotIndex(Slot::P1Up)]={PadBinding::Kind::RawAxis,1,-1};
    devices[0].axes[1]=-20000;
    assert(input.sample(map).ports[0].up);
    devices[0].axes[1]=0;
    map.gamepad[slotIndex(Slot::P1Up)]={PadBinding::Kind::Hat,0,SDL_HAT_UP};
    devices[0].hat=SDL_HAT_UP;
    assert(input.sample(map).ports[0].up);
    devices[0].hat=0;
    devices[0].present=false;devices[1].present=false;
    assert(input.controllerCount()==0); // Hot-unplug check: never poll dangling pad.
    input.onKeyDown('w');
    assert(input.sample(map).ports[0].up);
}
