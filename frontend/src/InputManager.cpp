#include "Cipher2600/InputManager.hpp"
#include "Cipher2600/InputRules.hpp"
namespace cipher2600 {
InputManager::InputManager() {
    if(SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER | SDL_INIT_JOYSTICK | SDL_INIT_EVENTS) == 0) {
        ready_=true;
        SDL_GameControllerEventState(SDL_ENABLE);
        SDL_JoystickEventState(SDL_ENABLE);
        refreshControllers();
    }
}
void InputManager::closeDevice(Device& d) {
    if(d.gamepad) SDL_GameControllerClose(d.gamepad);
    else if(d.joystick) SDL_JoystickClose(d.joystick);
    d={};
}
InputManager::~InputManager() {
    for(auto& d:controllers_) closeDevice(d);
    if(ready_) SDL_QuitSubSystem(SDL_INIT_GAMECONTROLLER | SDL_INIT_JOYSTICK | SDL_INIT_EVENTS);
}
void InputManager::refreshControllers() {
    if(!ready_) return;
    // Enumerate in SDL order. Mapped Xbox/PlayStation/Steam controllers and
    // ordinary, unmapped USB joysticks both occupy Atari ports.
    for(auto& d:controllers_) closeDevice(d);
    int next=0;
    for(int i=0; i<SDL_NumJoysticks() && next<2; ++i) {
        Device device;
        if(SDL_IsGameController(i)) {
            device.gamepad=SDL_GameControllerOpen(i);
            if(device.gamepad) device.joystick=SDL_GameControllerGetJoystick(device.gamepad);
        } else device.joystick=SDL_JoystickOpen(i);
        if(!device.joystick) { closeDevice(device); continue; }
        device.instance=SDL_JoystickInstanceID(device.joystick);
        if(device.instance<0) { closeDevice(device); continue; }
        controllers_[next++]=device;
    }
}
bool InputManager::isDeviceChange(const SDL_Event& event) const noexcept {
    return event.type==SDL_CONTROLLERDEVICEADDED || event.type==SDL_CONTROLLERDEVICEREMOVED ||
           event.type==SDL_CONTROLLERDEVICEREMAPPED || event.type==SDL_JOYDEVICEADDED ||
           event.type==SDL_JOYDEVICEREMOVED;
}
void InputManager::onKeyDown(int key) {
    if(key>='a'&&key<='z') key-='a'-'A';
    held_.insert(key);
}
void InputManager::onKeyUp(int key) {
    if(key>='a'&&key<='z') key-='a'-'A';
    held_.erase(key);
}
int InputManager::controllerCount() const noexcept {
    int n=0; for(int p=0;p<2;++p) if(joystickForPort(p)) ++n;
    return n;
}
SDL_Joystick* InputManager::joystickForPort(int port) const noexcept {
    if(port<0 || port>=2) return nullptr;
    auto* j=controllers_[port].joystick;
    return j && SDL_JoystickGetAttached(j) ? j : nullptr;
}
SDL_GameController* InputManager::controllerForPort(int port) const noexcept {
    if(!joystickForPort(port)) return nullptr;
    return controllers_[port].gamepad;
}
bool InputManager::isMappedController(int port) const noexcept {
    return controllerForPort(port)!=nullptr;
}
int InputManager::portForInstance(SDL_JoystickID id) const noexcept {
    for(int p=0;p<2;++p) if(joystickForPort(p)&&controllers_[p].instance==id) return p;
    return -1;
}
wxString InputManager::portDescription(int port) const {
    auto* j=joystickForPort(port);
    if(!j) return wxString::Format("Port %d: Keyboard (no pad)",port+1);
    const char* name=SDL_JoystickName(j);
    return wxString::Format("Port %d: %s [%s]",port+1,
       wxString::FromUTF8(name ? name : "Controller"),
       isMappedController(port) ? "Gamepad" : "Joystick");
}
bool InputManager::gamepadPressed(Slot slot,PadBinding binding) const {
    const int i=slotIndex(slot);
    const int port=input_rules::portForSlot(i);
    auto* j=joystickForPort(port);
    if(!j) return false;
    auto* c=controllerForPort(port);
    if(c) {
        switch(binding.kind) {
        case PadBinding::Kind::Button: {
            if(binding.code<0 || binding.code>=SDL_CONTROLLER_BUTTON_MAX) return false;
            if(SDL_GameControllerGetButton(c,static_cast<SDL_GameControllerButton>(binding.code))) return true;
            // The standard D-pad defaults also support the analog left stick.
            // This fallback applies ONLY when that directional default is used;
            // custom button mappings don't unexpectedly trigger from sticks.
            if(i<10 && binding.code==SDL_CONTROLLER_BUTTON_DPAD_UP && i%5==0)
                return input_rules::axisPressed(SDL_GameControllerGetAxis(c,SDL_CONTROLLER_AXIS_LEFTY),-1);
            if(i<10 && binding.code==SDL_CONTROLLER_BUTTON_DPAD_DOWN && i%5==1)
                return input_rules::axisPressed(SDL_GameControllerGetAxis(c,SDL_CONTROLLER_AXIS_LEFTY),1);
            if(i<10 && binding.code==SDL_CONTROLLER_BUTTON_DPAD_LEFT && i%5==2)
                return input_rules::axisPressed(SDL_GameControllerGetAxis(c,SDL_CONTROLLER_AXIS_LEFTX),-1);
            if(i<10 && binding.code==SDL_CONTROLLER_BUTTON_DPAD_RIGHT && i%5==3)
                return input_rules::axisPressed(SDL_GameControllerGetAxis(c,SDL_CONTROLLER_AXIS_LEFTX),1);
            return false;
        }
        case PadBinding::Kind::Axis:
            return binding.code>=0 && binding.code<SDL_CONTROLLER_AXIS_MAX &&
                input_rules::axisPressed(SDL_GameControllerGetAxis(c,static_cast<SDL_GameControllerAxis>(binding.code)),binding.sign);
        // Raw joystick bindings cannot be interpreted as standardized pad controls.
        default:return false;
        }
    }
    // SDL cannot translate this joystick into a standard GameController. Make
    // the default D-pad mappings work with a regular hat or X/Y analog axes.
    if(binding.kind==PadBinding::Kind::Button) {
        const int expectedDpad=i%5==0?SDL_CONTROLLER_BUTTON_DPAD_UP:i%5==1?SDL_CONTROLLER_BUTTON_DPAD_DOWN:
            i%5==2?SDL_CONTROLLER_BUTTON_DPAD_LEFT:SDL_CONTROLLER_BUTTON_DPAD_RIGHT;
        if(i<10 && i%5<4 && binding.code==expectedDpad && SDL_JoystickNumAxes(j)>=2) {
            const int axis=(i%5<2)?1:0;
            const int sign=(i%5==0||i%5==2)?-1:1;
            if(input_rules::axisPressed(SDL_JoystickGetAxis(j,axis),sign))return true;
        }
        if(i<10 && i%5<4 && binding.code==expectedDpad && SDL_JoystickNumHats(j)>0) {
            const int mask=i%5==0?SDL_HAT_UP:i%5==1?SDL_HAT_DOWN:i%5==2?SDL_HAT_LEFT:SDL_HAT_RIGHT;
            if(input_rules::hatPressed(SDL_JoystickGetHat(j,0),mask)) return true;
        }
        if(i<10 && i%5==4 && binding.code==SDL_CONTROLLER_BUTTON_A && SDL_JoystickNumButtons(j)>0)
            return SDL_JoystickGetButton(j,0)!=0;
        // Common raw joystick back/start buttons; user can override by capture.
        if(i==10 && binding.code==SDL_CONTROLLER_BUTTON_BACK && SDL_JoystickNumButtons(j)>6)
            return SDL_JoystickGetButton(j,6)!=0;
        if(i==11 && binding.code==SDL_CONTROLLER_BUTTON_START && SDL_JoystickNumButtons(j)>7)
            return SDL_JoystickGetButton(j,7)!=0;
    }
    switch(binding.kind) {
        case PadBinding::Kind::RawButton:
            return binding.code>=0 && binding.code<SDL_JoystickNumButtons(j) && SDL_JoystickGetButton(j,binding.code)!=0;
        case PadBinding::Kind::RawAxis:
            return binding.code>=0 && binding.code<SDL_JoystickNumAxes(j) &&
                input_rules::axisPressed(SDL_JoystickGetAxis(j,binding.code),binding.sign);
        case PadBinding::Kind::Hat:
            return binding.code>=0 && binding.code<SDL_JoystickNumHats(j) &&
                input_rules::hatPressed(SDL_JoystickGetHat(j,binding.code),binding.sign);
        default:return false;
    }
}
bool InputManager::isPressed(Slot slot,const ControllerConfig& mapping) const {
    const int i=slotIndex(slot);
    if(i<0 || i>=kSlotCount) return false;
    const bool key=mapping.keyboard[i]!=0 && held_.count(mapping.keyboard[i])>0;
    return input_rules::combineKeyboardAndPad(key,gamepadPressed(slot,mapping.gamepad[i]));
}
InputState InputManager::sample(const ControllerConfig& mapping) const {
    InputState state;
    for(int p=0;p<2;++p) {
        const int base=p*5;
        state.ports[p].up=isPressed(static_cast<Slot>(base),mapping);
        state.ports[p].down=isPressed(static_cast<Slot>(base+1),mapping);
        state.ports[p].left=isPressed(static_cast<Slot>(base+2),mapping);
        state.ports[p].right=isPressed(static_cast<Slot>(base+3),mapping);
        state.ports[p].fire=isPressed(static_cast<Slot>(base+4),mapping);
    }
    state.console.select=isPressed(Slot::Select,mapping);
    state.console.reset=isPressed(Slot::Reset,mapping);
    return state;
}
}
