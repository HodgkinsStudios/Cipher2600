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
    for(auto& d:devices_) closeDevice(d);
    if(ready_) SDL_QuitSubSystem(SDL_INIT_GAMECONTROLLER | SDL_INIT_JOYSTICK | SDL_INIT_EVENTS);
}
void InputManager::refreshControllers() {
    if(!ready_) return;
    std::array<SDL_JoystickID,2> previous{{controllers_[0].instance,controllers_[1].instance}};
    for(auto& d:devices_) closeDevice(d);
    devices_.clear();controllers_={};
    for(int i=0;i<SDL_NumJoysticks();++i){
        Device d;
        if(SDL_IsGameController(i)){d.gamepad=SDL_GameControllerOpen(i);if(d.gamepad)d.joystick=SDL_GameControllerGetJoystick(d.gamepad);}
        else d.joystick=SDL_JoystickOpen(i);
        if(!d.joystick){closeDevice(d);continue;}
        d.instance=SDL_JoystickInstanceID(d.joystick);
        if(d.instance<0){closeDevice(d);continue;}devices_.push_back(d);
    }
    // Preserve explicitly selected keyboard ports and assigned instance IDs on hotplug.
    for(int p=0;p<2;++p)if(previous[p]>=0)for(auto d:devices_)if(d.instance==previous[p])controllers_[p]=d;
    for(int p=0;p<2;++p)if(!controllers_[p].joystick&&!manual_[p])for(auto d:devices_)if(d.instance!=controllers_[1-p].instance){controllers_[p]=d;break;}
}
bool InputManager::assignInstance(int p,SDL_JoystickID id){
    if(p<0||p>1)return false;
    if(id<0){controllers_[p]={};manual_[p]=true;return true;}
    for(auto d:devices_)if(d.instance==id){if(controllers_[1-p].instance==id)controllers_[1-p]=controllers_[p];controllers_[p]=d;manual_[p]=true;return true;}
    return false;
}
bool InputManager::mappedInstance(SDL_JoystickID id) const {for(auto d:devices_)if(d.instance==id)return d.gamepad!=nullptr;return false;}
void InputManager::cycleController(int p){
    if(p<0||p>1)return;
    std::vector<SDL_JoystickID> choices{-1};for(auto d:devices_)if(d.instance!=controllers_[1-p].instance)choices.push_back(d.instance);
    size_t i=0;for(size_t n=0;n<choices.size();++n)if(choices[n]==controllers_[p].instance)i=n;
    assignInstance(p,choices[(i+1)%choices.size()]);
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
std::string InputManager::portDescription(int port) const {
    auto* j=joystickForPort(port);const char* name=j?SDL_JoystickName(j):nullptr;
    return name?name:"Keyboard";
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
        if(i>=slotIndex(Slot::P1Pin5) && i<=slotIndex(Slot::P2Pin9)) {
            const bool pin5=(i-slotIndex(Slot::P1Pin5))%2==0;
            const int expected=pin5?SDL_CONTROLLER_BUTTON_B:SDL_CONTROLLER_BUTTON_X;
            const int rawButton=pin5?1:2;
            if(binding.code==expected && SDL_JoystickNumButtons(j)>rawButton)
                return SDL_JoystickGetButton(j,rawButton)!=0;
        }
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
    const int port=input_rules::portForSlot(i);
    if(!mapping.connected[port] && (i<10 || (i>=13&&i<41)))return false;
    const bool key=mapping.keyboard[i]!=0 && held_.count(mapping.keyboard[i])>0;
    return mapping.exclusive && joystickForPort(port) && (i<10 || (i>=13&&i<41)) ? gamepadPressed(slot,mapping.gamepad[i]) : input_rules::combineKeyboardAndPad(key,gamepadPressed(slot,mapping.gamepad[i]));
}
InputState InputManager::sample(const ControllerConfig& mapping) {
    InputState state;
    for(int p=0;p<2;++p) {
        if(!mapping.connected[p]) {drivingWasConnected_[p]=paddlesWereConnected_[p]=false;continue;}
        const int base=p*5;
        state.ports[p].up=isPressed(static_cast<Slot>(base),mapping);
        state.ports[p].down=isPressed(static_cast<Slot>(base+1),mapping);
        state.ports[p].left=isPressed(static_cast<Slot>(base+2),mapping);
        state.ports[p].right=isPressed(static_cast<Slot>(base+3),mapping);
        state.ports[p].fire=isPressed(static_cast<Slot>(base+4),mapping);
        auto& wheel=state.driving[p];
        auto& keypad=state.keypads[p];
        keypad.connected=mapping.keypadEnabled[p];
        if(keypad.connected) {
            const int first=slotIndex(Slot::P1Key1)+12*p;
            for(int key=0;key<12;++key)if(isPressed(static_cast<Slot>(first+key),mapping))
                keypad.keys|=static_cast<uint16_t>(1u<<key);
            state.ports[p]={};
        }
        const bool paddles=mapping.paddlesEnabled[p]&&!keypad.connected&&!mapping.drivingEnabled[p];
        wheel.connected=mapping.drivingEnabled[p]&&!keypad.connected;
        if(wheel.connected){
            if(!drivingWasConnected_[p])drivingPosition_[p]=0;
            const auto& joy=state.ports[p];
            // One adjacent detent per emulated frame; opposing directions cancel.
            // Never skip a Gray-code state during catch-up.
            if(joy.left!=joy.right)drivingPosition_[p]=static_cast<uint8_t>((drivingPosition_[p]+(joy.right?1u:15u))&15u);
            wheel.position=drivingPosition_[p];wheel.fire=joy.fire;
            state.ports[p]={};
        }
        drivingWasConnected_[p]=wheel.connected;
        if(paddles) {
            const auto joy=state.ports[p];
            if(!paddlesWereConnected_[p]) paddlePosition_[2*p]=paddlePosition_[2*p+1]=128;
            paddlePosition_[2*p]=static_cast<uint8_t>(input_rules::paddlePosition(paddlePosition_[2*p],joy.left,joy.right));
            paddlePosition_[2*p+1]=static_cast<uint8_t>(input_rules::paddlePosition(paddlePosition_[2*p+1],joy.up,joy.down));
            state.paddles[2*p]={true,paddlePosition_[2*p],joy.fire};
            state.paddles[2*p+1]={true,paddlePosition_[2*p+1],isPressed(static_cast<Slot>(slotIndex(Slot::P1Pin5)+2*p),mapping)};
            state.ports[p]={};
        }
        paddlesWereConnected_[p]=paddles;
        auto& booster=state.boosters[p];
        booster.connected=mapping.boosterEnabled[p]&&!wheel.connected&&!keypad.connected&&!paddles;
        if(booster.connected) {
            const int first=slotIndex(Slot::P1Pin5)+2*p;
            booster.trigger=isPressed(static_cast<Slot>(first),mapping);
            booster.thumb=isPressed(static_cast<Slot>(first+1),mapping);
        }
    }
    state.console.select=isPressed(Slot::Select,mapping);
    state.console.reset=isPressed(Slot::Reset,mapping);
    return state;
}
}
