#include "Cipher2600/InputRules.hpp"
#include <cassert>
using namespace cipher2600::input_rules;
int main(){
    static_assert(combineKeyboardAndPad(true,false),"Keyboard must work even when pad is connected");
    static_assert(combineKeyboardAndPad(false,true),"Pad inputs must work");
    static_assert(!combineKeyboardAndPad(false,false),"Inactive controls must not fire");
    static_assert(axisPressed(-32768,-1),"Analog left and up");
    static_assert(axisPressed(32767,1),"Analog right and down");
    static_assert(!axisPressed(5000,1),"Stick deadzone");
    static_assert(!axisPressed(-5000,-1),"Stick deadzone negative");
    static_assert(!axisPressed(32767,0),"Unassigned axis must be inert");
    static_assert(hatPressed(1,1),"Hat up");
    static_assert(hatPressed(3,1),"Hat diagonals include up");
    static_assert(!hatPressed(1,2),"Unpressed hat right");
    static_assert(!hatPressed(0,0),"Centered hat stays inert");
    static_assert(portForSlot(0)==0 && portForSlot(4)==0 && portForSlot(5)==1 && portForSlot(9)==1 && portForSlot(10)==0 && portForSlot(20)==0, "Console and hotkeys bind to first pad");
    static_assert(portForSlot(13)==0 && portForSlot(14)==0 && portForSlot(15)==1 && portForSlot(16)==1);
    static_assert(portForSlot(17)==0 && portForSlot(28)==0 && portForSlot(29)==1 && portForSlot(40)==1);
    static_assert(paddlePosition(254,false,true)==255 && paddlePosition(1,true,false)==0 && paddlePosition(128,true,true)==128);
    assert(axisPressed(16001,1) && !axisPressed(16000,1));
}
