#pragma once
#include "sdl2_minimal.h"
// Additional stable SDL2 controller C ABI used by the tested input backend.
using SDL_GameControllerButton=int; using SDL_GameControllerAxis=int;
constexpr int SDL_CONTROLLER_BUTTON_MAX=21,SDL_CONTROLLER_AXIS_MAX=6,SDL_ENABLE=1;
extern "C" {
int SDL_InitSubSystem(Uint32);void SDL_QuitSubSystem(Uint32);
int SDL_GameControllerEventState(int);int SDL_JoystickEventState(int);
int SDL_NumJoysticks();int SDL_IsGameController(int);
SDL_GameController* SDL_GameControllerOpen(int);void SDL_GameControllerClose(SDL_GameController*);
SDL_Joystick* SDL_GameControllerGetJoystick(SDL_GameController*);SDL_Joystick* SDL_JoystickOpen(int);void SDL_JoystickClose(SDL_Joystick*);
SDL_JoystickID SDL_JoystickInstanceID(SDL_Joystick*);int SDL_JoystickGetAttached(SDL_Joystick*);
Uint8 SDL_GameControllerGetButton(SDL_GameController*,SDL_GameControllerButton);Sint16 SDL_GameControllerGetAxis(SDL_GameController*,SDL_GameControllerAxis);
int SDL_JoystickNumButtons(SDL_Joystick*);int SDL_JoystickNumAxes(SDL_Joystick*);int SDL_JoystickNumHats(SDL_Joystick*);
Uint8 SDL_JoystickGetButton(SDL_Joystick*,int);Sint16 SDL_JoystickGetAxis(SDL_Joystick*,int);Uint8 SDL_JoystickGetHat(SDL_Joystick*,int);const char* SDL_JoystickName(SDL_Joystick*);
}
