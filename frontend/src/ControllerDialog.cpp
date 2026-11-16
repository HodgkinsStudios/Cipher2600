#include "Cipher2600/ControllerDialog.hpp"
#include <wx/sizer.h>
#include <wx/msgdlg.h>
#include <wx/panel.h>
#include <wx/statbox.h>
#include <wx/statline.h>
namespace cipher2600 {
ControllerDialog::ControllerDialog(wxWindow* parent,ControllerConfig& config,InputManager& inputs)
    : wxDialog(parent,wxID_ANY,"Cipher2600 - Controller",wxDefaultPosition,wxSize(690,650),wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER),
      config_(config),savedConfig_(config),inputs_(inputs) {
    auto* layout=new wxBoxSizer(wxVERTICAL);
    status_=new wxStaticText(this,wxID_ANY,wxEmptyString);
    layout->Add(status_,0,wxEXPAND|wxLEFT|wxRIGHT|wxTOP,12);
    auto* hint=new wxStaticText(this,wxID_ANY,"Click a binding, then press a keyboard key or gamepad button / move an axis. Esc cancels.");
    hint->Wrap(620);
    layout->Add(hint,0,wxEXPAND|wxALL,12);
    auto* notebook=new wxNotebook(this,wxID_ANY);
    notebook->AddPage(createPage(notebook,false),"Keyboard");
    notebook->AddPage(createPage(notebook,true),"Gamepad");
    layout->Add(notebook,1,wxEXPAND|wxLEFT|wxRIGHT,12);
    auto* footer=new wxBoxSizer(wxHORIZONTAL);
    auto* reset=new wxButton(this,wxID_ANY,"Reset");
    auto* save=new wxButton(this,wxID_ANY,"Save");
    auto* back=new wxButton(this,wxID_ANY,"Return");
    footer->Add(reset,0,wxALL,6);
    footer->AddStretchSpacer(1);
    footer->Add(save,0,wxALL,6);
    footer->Add(back,0,wxALL,6);
    layout->Add(footer,0,wxEXPAND|wxALL,8);
    SetSizer(layout);
    Bind(wxEVT_CHAR_HOOK,&ControllerDialog::onKey,this);
    reset->Bind(wxEVT_BUTTON,[this](wxCommandEvent&) { finishCapture(); config_.setDefaults(); updateButtons(); });
    save->Bind(wxEVT_BUTTON,[this](wxCommandEvent&) {
        finishCapture();
        if(!config_.save()) wxMessageBox("Could not save controller.ini to the user config directory.","Cipher2600",wxOK|wxICON_ERROR,this);
        else { savedConfig_=config_; wxMessageBox("Controller bindings saved.","Cipher2600",wxOK|wxICON_INFORMATION,this); }
    });
    back->Bind(wxEVT_BUTTON,[this](wxCommandEvent&) { config_=savedConfig_; EndModal(wxID_OK); });
    Bind(wxEVT_CLOSE_WINDOW,[this](wxCloseEvent&) { config_=savedConfig_; EndModal(wxID_CANCEL); });
    updateDeviceStatus(); updateButtons();
}
wxScrolledWindow* ControllerDialog::createPage(wxNotebook* notebook,bool pad) {
    auto* page=new wxScrolledWindow(notebook,wxID_ANY,wxDefaultPosition,wxDefaultSize,wxVSCROLL);
    auto* layout=new wxBoxSizer(wxVERTICAL);
    addGroup(page,layout,"Player 1",0,5,pad);
    addGroup(page,layout,"Player 2",5,10,pad);
    addGroup(page,layout,"Console",10,kSlotCount,pad);
    page->SetSizer(layout); page->SetScrollRate(0,12);
    return page;
}
void ControllerDialog::addGroup(wxWindow* parent,wxSizer* container,const wxString& title,int first,int last,bool pad) {
    auto* section=new wxStaticBoxSizer(wxVERTICAL,parent,title);
    auto* grid=new wxFlexGridSizer(2,8,16);
    grid->AddGrowableCol(1,1);
    for(int i=first;i<last;++i) {
        grid->Add(new wxStaticText(parent,wxID_ANY,ControllerConfig::label(static_cast<Slot>(i))),0,wxALIGN_CENTER_VERTICAL|wxLEFT,6);
        auto* b=new wxButton(parent,wxID_ANY,"...",wxDefaultPosition,wxSize(240,-1));
        if(pad) padButtons_[i]=b; else keyButtons_[i]=b;
        b->Bind(wxEVT_BUTTON,[this,i,pad](wxCommandEvent&) { beginCapture(i,pad); });
        grid->Add(b,1,wxEXPAND);
    }
    section->Add(grid,0,wxEXPAND|wxALL,10);
    container->Add(section,0,wxEXPAND|wxLEFT|wxRIGHT|wxTOP,10);
}
void ControllerDialog::finishCapture() { capturing_=-1; updateButtons(); }
void ControllerDialog::beginCapture(int index,bool pad) {
    capturing_=index; capturingPad_=pad;
    updateButtons();
    auto* b=pad ? padButtons_[index] : keyButtons_[index];
    if(b) { b->SetLabel(pad ? "Press gamepad input..." : "Press a key..."); b->SetFocus(); }
}
void ControllerDialog::updateButtons() {
    for(int i=0;i<kSlotCount;++i) {
        if(keyButtons_[i]) keyButtons_[i]->SetLabel(ControllerConfig::keyName(config_.keyboard[i]));
        if(padButtons_[i]) padButtons_[i]->SetLabel(ControllerConfig::padName(config_.gamepad[i]));
    }
    if(capturing_>=0) {
        auto* b=capturingPad_ ? padButtons_[capturing_] : keyButtons_[capturing_];
        if(b) b->SetLabel(capturingPad_ ? "Press gamepad input..." : "Press a key...");
    }
}
void ControllerDialog::onKey(wxKeyEvent& event) {
    if(capturing_<0) { event.Skip(); return; }
    int key=event.GetKeyCode();
    if(key == WXK_ESCAPE) { finishCapture(); return; }
    if(capturingPad_) { event.Skip(); return; }
    if(key >= 'a' && key <= 'z') key -= ('a'-'A');
    if(key == WXK_SHIFT || key == WXK_CONTROL || key == WXK_ALT || key == WXK_NONE) return;
    config_.keyboard[capturing_]=key;
    finishCapture();
}
void ControllerDialog::handleControllerEvent(const SDL_Event& event) {
    if(capturing_<0 || !capturingPad_) return;
    PadBinding value;
    SDL_JoystickID id=-1;
    bool mappedEvent=false;
    switch(event.type) {
    case SDL_CONTROLLERBUTTONDOWN:
        id=event.cbutton.which; mappedEvent=true;
        value={PadBinding::Kind::Button,static_cast<int>(event.cbutton.button),0};break;
    case SDL_CONTROLLERAXISMOTION:
        if(event.caxis.value > -25000 && event.caxis.value < 25000) return;
        id=event.caxis.which; mappedEvent=true;
        value={PadBinding::Kind::Axis,static_cast<int>(event.caxis.axis),event.caxis.value>0 ? 1 : -1};break;
    case SDL_JOYBUTTONDOWN:
        id=event.jbutton.which;
        value={PadBinding::Kind::RawButton,static_cast<int>(event.jbutton.button),0};break;
    case SDL_JOYAXISMOTION:
        if(event.jaxis.value > -25000 && event.jaxis.value < 25000) return;
        id=event.jaxis.which;
        value={PadBinding::Kind::RawAxis,static_cast<int>(event.jaxis.axis),event.jaxis.value>0 ? 1 : -1};break;
    case SDL_JOYHATMOTION:
        if(event.jhat.value==SDL_HAT_CENTERED)return;
        id=event.jhat.which;
        value={PadBinding::Kind::Hat,static_cast<int>(event.jhat.hat),static_cast<int>(event.jhat.value)};break;
    default:return;
    }
    const int port=inputs_.portForInstance(id);
    // Mapped pads emit SDL gamecontroller AND joystick events; do not capture duplicates.
    if(port<0 || inputs_.isMappedController(port)!=mappedEvent) return;
    const int expected= (capturing_>=5 && capturing_<10) ? 1 : 0;
    if(port!=expected) return;
    config_.gamepad[capturing_]=value;
    finishCapture();
}
void ControllerDialog::updateDeviceStatus() {
    status_->SetLabel("Active inputs: " + inputs_.portDescription(0) + "  |  " + inputs_.portDescription(1));
}
} // namespace cipher2600
