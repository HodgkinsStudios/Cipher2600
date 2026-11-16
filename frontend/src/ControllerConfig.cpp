#include "Cipher2600/ControllerConfig.hpp"
#include <SDL.h>
#include <wx/accel.h>
#include <wx/fileconf.h>
#include <wx/filename.h>
#include <wx/stdpaths.h>
#include <wx/defs.h>
namespace cipher2600 {
namespace {
constexpr const char* ids[kSlotCount] = {"P1Up", "P1Down", "P1Left", "P1Right", "P1Fire", "P2Up", "P2Down", "P2Left", "P2Right", "P2Fire", "Select", "Reset", "Pause"};
constexpr const char* names[kSlotCount] = {"Up", "Down", "Left", "Right", "Fire", "Up", "Down", "Left", "Right", "Fire", "Select", "Reset", "Pause"};
PadBinding button(int code) { return {PadBinding::Kind::Button, code, 0}; }
}
ControllerConfig::ControllerConfig() { setDefaults(); }
const char* ControllerConfig::keyId(Slot slot) { return ids[slotIndex(slot)]; }
wxString ControllerConfig::label(Slot slot) { return wxString::FromUTF8(names[slotIndex(slot)]); }
void ControllerConfig::setDefaults() {
    keyboard = { 'W','S','A','D',WXK_SPACE, WXK_UP,WXK_DOWN,WXK_LEFT,WXK_RIGHT,WXK_RETURN, WXK_F1,WXK_F2,WXK_F3 };
    // Second controller defaults apply to P2 if two pads are connected.
    gamepad = { button(SDL_CONTROLLER_BUTTON_DPAD_UP),button(SDL_CONTROLLER_BUTTON_DPAD_DOWN),
      button(SDL_CONTROLLER_BUTTON_DPAD_LEFT),button(SDL_CONTROLLER_BUTTON_DPAD_RIGHT),button(SDL_CONTROLLER_BUTTON_A),
      button(SDL_CONTROLLER_BUTTON_DPAD_UP),button(SDL_CONTROLLER_BUTTON_DPAD_DOWN),
      button(SDL_CONTROLLER_BUTTON_DPAD_LEFT),button(SDL_CONTROLLER_BUTTON_DPAD_RIGHT),button(SDL_CONTROLLER_BUTTON_A),
      button(SDL_CONTROLLER_BUTTON_BACK),button(SDL_CONTROLLER_BUTTON_START),button(SDL_CONTROLLER_BUTTON_Y) };
}
wxString ControllerConfig::savePath() {
    wxFileName directory(wxStandardPaths::Get().GetUserConfigDir(), wxEmptyString);
    directory.AppendDir("HodgkinsStudios"); directory.AppendDir("Cipher2600");
    return directory.GetFullPath() + wxFILE_SEP_PATH + "controller.ini";
}
bool ControllerConfig::load() {
    setDefaults();
    if (!wxFileExists(savePath())) return false;
    wxFileConfig config("Cipher2600", "HodgkinsStudios", savePath(), wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    for (int i=0; i<kSlotCount; ++i) {
        const wxString key = wxString::FromUTF8(ids[i]);
        long n;
        if (config.Read("/Keyboard/" + key, &n) && n >= 0 && n <= 65535) keyboard[i] = static_cast<int>(n);
        int kind = static_cast<int>(gamepad[i].kind), code = gamepad[i].code, sign = gamepad[i].sign;
        if (config.Read("/Gamepad/"+key+"Kind", &n) && n >= 0 && n <= 5) kind = static_cast<int>(n);
        if (config.Read("/Gamepad/"+key+"Code", &n) && n >= 0 && n < 256) code = static_cast<int>(n);
        if (config.Read("/Gamepad/"+key+"Sign", &n) && n >= -1 && n <= 15) sign = static_cast<int>(n);
        gamepad[i] = {static_cast<PadBinding::Kind>(kind),code,sign};
    }
    return true;
}
bool ControllerConfig::save() const {
    wxFileName path(savePath());
    if (!path.Mkdir(wxS_DIR_DEFAULT, wxPATH_MKDIR_FULL)) return false;
    wxFileConfig config("Cipher2600", "HodgkinsStudios", path.GetFullPath(), wxEmptyString, wxCONFIG_USE_LOCAL_FILE);
    for (int i=0;i<kSlotCount;++i) {
        wxString key=wxString::FromUTF8(ids[i]);
        config.Write("/Keyboard/"+key,static_cast<long>(keyboard[i]));
        config.Write("/Gamepad/"+key+"Kind",static_cast<long>(gamepad[i].kind));
        config.Write("/Gamepad/"+key+"Code",static_cast<long>(gamepad[i].code));
        config.Write("/Gamepad/"+key+"Sign",static_cast<long>(gamepad[i].sign));
    }
    return config.Flush();
}
wxString ControllerConfig::keyName(int key) {
    if (key == 0) return "Unassigned";
    if (key >= 'A' && key <= 'Z') return wxString::Format("%c", key);
    if (key >= '0' && key <= '9') return wxString::Format("%c", key);
    switch(key) {
    case WXK_SPACE: return "Space";
    case WXK_RETURN: return "Enter";
    case WXK_UP: return "Up";
    case WXK_DOWN: return "Down";
    case WXK_LEFT: return "Left";
    case WXK_RIGHT: return "Right";
    case WXK_ESCAPE: return "Escape";
    case WXK_TAB: return "Tab";
    case WXK_BACK: return "Backspace";
    default: break;
    }
    if (key >= WXK_F1 && key <= WXK_F12) return wxString::Format("F%d", key-WXK_F1+1);
    return wxString::Format("Key %d",key);
}
wxString ControllerConfig::padName(PadBinding value) {
    if(value.kind == PadBinding::Kind::None) return "Unassigned";
    if(value.kind == PadBinding::Kind::Button) {
        auto name=SDL_GameControllerGetStringForButton(static_cast<SDL_GameControllerButton>(value.code));
        return name ? wxString::FromUTF8(name) : wxString::Format("Button %d",value.code);
    }
    if(value.kind == PadBinding::Kind::RawButton) return wxString::Format("Joystick button %d",value.code);
    if(value.kind == PadBinding::Kind::RawAxis) return wxString::Format("Joystick axis %d %s",value.code,value.sign>0?"+":"-");
    if(value.kind == PadBinding::Kind::Hat) return wxString::Format("Joystick hat %d / mask %d",value.code,value.sign);
    auto name=SDL_GameControllerGetStringForAxis(static_cast<SDL_GameControllerAxis>(value.code));
    return wxString::Format("%s %s",name ? wxString::FromUTF8(name) : "Axis",value.sign>=0 ? "+" : "-");
}
} // namespace cipher2600
