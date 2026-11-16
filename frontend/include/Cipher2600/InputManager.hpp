#pragma once
#include "Cipher2600/ControllerConfig.hpp"
#include "Cipher2600/Hardware.hpp"
#include <SDL.h>
#include <array>
#include <set>
#include <wx/string.h>
namespace cipher2600 {
class InputManager {
public:
    InputManager();
    ~InputManager();
    InputManager(const InputManager&)=delete;
    InputManager& operator=(const InputManager&)=delete;
    bool ready() const noexcept { return ready_; }
    void refreshControllers();
    bool isDeviceChange(const SDL_Event& event) const noexcept;
    void onKeyDown(int key);
    void onKeyUp(int key);
    void clearKeyboard() { held_.clear(); }
    int controllerCount() const noexcept;
    SDL_GameController* controllerForPort(int port) const noexcept;
    SDL_Joystick* joystickForPort(int port) const noexcept;
    bool isMappedController(int port) const noexcept;
    int portForInstance(SDL_JoystickID id) const noexcept;
    wxString portDescription(int port) const;
    bool isPressed(Slot slot, const ControllerConfig& mapping) const;
    InputState sample(const ControllerConfig& mapping) const;
private:
    struct Device {
        SDL_GameController* gamepad=nullptr;
        SDL_Joystick* joystick=nullptr; // Owned only when gamepad is null.
        SDL_JoystickID instance=-1;
    };
    static void closeDevice(Device& device);
    bool gamepadPressed(Slot slot,PadBinding binding) const;
    bool ready_=false;
    std::array<Device,2> controllers_{};
    std::set<int> held_;
};
}
