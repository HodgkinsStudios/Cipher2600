#pragma once
#include "Cipher2600/ControllerConfig.hpp"
#include "Cipher2600/InputManager.hpp"
#include "Cipher2600/Hardware.hpp"
#include "Cipher2600/FramePacer.hpp"
#include <wx/frame.h>
#include <wx/timer.h>
#include <wx/panel.h>
#include <SDL.h>
namespace cipher2600 {
class ControllerDialog;
class MainFrame final : public wxFrame {
public:
    MainFrame();
    ~MainFrame() override;
private:
    void onLoad(wxCommandEvent& event);
    void onReset(wxCommandEvent& event);
    void onQuit(wxCommandEvent& event);
    void onController(wxCommandEvent& event);
    void onTick(wxTimerEvent& event);
    void onKeyDown(wxKeyEvent& event);
    void onKeyUp(wxKeyEvent& event);
    void onLoseFocus(wxFocusEvent& event);
    Core core_;
    ControllerConfig config_;
    InputManager inputs_;
    wxPanel* screen_=nullptr;
    wxTimer timer_;
    FramePacer pacer_;
    ControllerDialog* dialog_=nullptr; // nonowning, valid only during ShowModal
    wxString selectedRom_;
    bool pauseHeld_=false;
    SDL_AudioDeviceID audioDevice_=0;
    SDL_AudioStream* audioStream_=nullptr;
    bool audioInitialized_=false;
};
}
