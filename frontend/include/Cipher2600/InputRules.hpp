// Cipher2600 v0.1 - device-independent controller input rules
// Created by Jacob Hodgkins
#pragma once
namespace cipher2600 {
namespace input_rules {
constexpr int kAxisThreshold = 16000;
constexpr bool axisPressed(int value,int sign) noexcept {
    return sign != 0 && value * sign > kAxisThreshold;
}
constexpr bool combineKeyboardAndPad(bool keyboard,bool pad) noexcept {
    // Keyboard remains active even while a pad is connected or hot plugged.
    return keyboard || pad;
}
constexpr bool validHatMask(int mask) noexcept {
    return mask > 0 && mask <= 15;
}
constexpr bool hatPressed(int state,int mask) noexcept {
    return validHatMask(mask) && (state & mask) == mask;
}
// Host accessibility mapping, not a measured physical paddle speed.
constexpr int paddlePosition(int position,bool decrease,bool increase) noexcept {
    const int next=position+((increase?1:0)-(decrease?1:0))*3;
    return next<0?0:next>255?255:next;
}
constexpr bool isPlayerTwoSlot(int slot) noexcept { return (slot >= 5 && slot < 10) || slot == 15 || slot == 16 || (slot >= 29 && slot < 41); }
constexpr int portForSlot(int slot) noexcept { return isPlayerTwoSlot(slot) ? 1 : 0; }
}
}
