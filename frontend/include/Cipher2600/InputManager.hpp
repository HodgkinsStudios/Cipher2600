#pragma once
#include "Cipher2600/ControllerConfig.hpp"
#include "Cipher2600/Hardware.hpp"
#include <SDL.h>
#include <array>
#include <set>
#include <vector>

namespace cipher2600 {
class InputManager {
public:
    InputManager();
    ~InputManager();
    InputManager(const InputManager&)=delete;
    InputManager& operator=(const InputManager&)=delete;
    bool ready() const noexcept { return ready_; }
    void refreshControllers();
    void syncPositions(const InputState& v) { for(int p=0;p<2;++p){drivingPosition_[p]=v.driving[p].position;drivingWasConnected_[p]=v.driving[p].connected;paddlesWereConnected_[p]=v.paddles[2*p].connected;paddlePosition_[2*p]=v.paddles[2*p].position;paddlePosition_[2*p+1]=v.paddles[2*p+1].position;} }
    void swapPorts() { std::swap(controllers_[0],controllers_[1]); std::swap(manual_[0],manual_[1]); }
    void cycleController(int port);
    bool assignInstance(int port,SDL_JoystickID id);
    bool mappedInstance(SDL_JoystickID id) const;
    bool isDeviceChange(const SDL_Event& event) const noexcept;
    void onKeyDown(int key);
    void onKeyUp(int key);
    void clearKeyboard() { held_.clear(); }
    int controllerCount() const noexcept;
    SDL_GameController* controllerForPort(int port) const noexcept;
    SDL_Joystick* joystickForPort(int port) const noexcept;
    bool isMappedController(int port) const noexcept;
    int portForInstance(SDL_JoystickID id) const noexcept;
    std::string portDescription(int port) const;
    bool isPressed(Slot slot, const ControllerConfig& mapping) const;
    // Call once for each emulated frame/step call, not for each host timer tick.
    InputState sample(const ControllerConfig& mapping);
private:
    struct Device {
        SDL_GameController* gamepad=nullptr;
        SDL_Joystick* joystick=nullptr; // Owned only when gamepad is null.
        SDL_JoystickID instance=-1;
    };
    static void closeDevice(Device& device);
    bool gamepadPressed(Slot slot,PadBinding binding) const;
    bool ready_=false;
    std::array<Device,2> controllers_{}; // non-owning port assignments
    std::vector<Device> devices_; // sole owners
    std::array<bool,2> manual_{};
    std::set<int> held_;
    std::array<uint8_t,2> drivingPosition_{};
    std::array<bool,2> drivingWasConnected_{};
    std::array<uint8_t,4> paddlePosition_{{128,128,128,128}};
    std::array<bool,2> paddlesWereConnected_{};
};
}
