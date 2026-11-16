#pragma once
#include "Cipher2600/ControllerConfig.hpp"
#include "Cipher2600/InputManager.hpp"
#include <array>
#include <wx/dialog.h>
#include <wx/button.h>
#include <wx/stattext.h>
#include <wx/notebook.h>
#include <wx/scrolwin.h>
class wxSizer;
namespace cipher2600 {
class ControllerDialog final : public wxDialog {
public:
    ControllerDialog(wxWindow* parent,ControllerConfig& config,InputManager& inputs);
    void handleControllerEvent(const SDL_Event& event);
    void updateDeviceStatus();
private:
    wxScrolledWindow* createPage(wxNotebook* notebook,bool pad);
    void addGroup(wxWindow* parent,wxSizer* container,const wxString& title,int first,int last,bool pad);
    void beginCapture(int index,bool pad);
    void onKey(wxKeyEvent& event);
    void updateButtons();
    void finishCapture();
    ControllerConfig& config_;
    ControllerConfig savedConfig_;
    InputManager& inputs_;
    wxStaticText* status_=nullptr;
    std::array<wxButton*,kSlotCount> keyButtons_{};
    std::array<wxButton*,kSlotCount> padButtons_{};
    int capturing_=-1;
    bool capturingPad_=false;
};
}
