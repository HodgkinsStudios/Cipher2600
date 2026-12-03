#pragma once
#include <array>
#include <string>

namespace cipher2600 {

enum class Slot : int {
    P1Up, P1Down, P1Left, P1Right, P1Fire,
    P2Up, P2Down, P2Left, P2Right, P2Fire,
    Select, Reset, Pause, P1Pin5, P1Pin9, P2Pin5, P2Pin9,
    P1Key1, P1Key2, P1Key3, P1Key4, P1Key5, P1Key6, P1Key7, P1Key8, P1Key9, P1KeyStar, P1Key0, P1KeyHash,
    P2Key1, P2Key2, P2Key3, P2Key4, P2Key5, P2Key6, P2Key7, P2Key8, P2Key9, P2KeyStar, P2Key0, P2KeyHash, SaveState, LoadState, NextSlot, Screenshot, Record, StopRecord, Rewind, FastForward, Count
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
    std::array<bool, 2> connected{{true,true}};
    bool exclusive=false; // Desktop selects pad priority; legacy mock default retains coexistence.
    std::array<bool, 2> boosterEnabled{};
    std::array<bool, 2> drivingEnabled{};
    std::array<bool, 2> paddlesEnabled{};
    std::array<bool, 2> keypadEnabled{};
    std::array<int, kSlotCount> keyboard{};
    std::array<PadBinding, kSlotCount> gamepad{};
    static std::string label(Slot slot);
    static std::string keyName(int key);
    static std::string padName(PadBinding binding);
    static const char* keyId(Slot slot);
    static std::string savePath();
};
}
