#pragma once
#include <array>
#include <string>
#include <wx/string.h>
namespace cipher2600 {

enum class Slot : int {
    P1Up, P1Down, P1Left, P1Right, P1Fire,
    P2Up, P2Down, P2Left, P2Right, P2Fire,
    Select, Reset, Pause, Count
};
constexpr int kSlotCount = static_cast<int>(Slot::Count);
constexpr int slotIndex(Slot s) { return static_cast<int>(s); }
struct PadBinding {
    enum class Kind : int { None = 0, Button = 1, Axis = 2, RawButton = 3, RawAxis = 4, Hat = 5 };
    Kind kind = Kind::None;
    int code = 0;
    int sign = 0;
};

class ControllerConfig {
public:
    ControllerConfig();
    void setDefaults();
    bool load(); // malformed or missing values fall back to defaults
    bool save() const;
    std::array<int, kSlotCount> keyboard{};
    std::array<PadBinding, kSlotCount> gamepad{};
    static wxString label(Slot slot);
    static wxString keyName(int key);
    static wxString padName(PadBinding binding);
    static const char* keyId(Slot slot);
    static wxString savePath();
};
}
