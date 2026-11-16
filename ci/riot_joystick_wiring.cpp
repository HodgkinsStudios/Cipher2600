// Cipher2600 CP03: exact active-low RIOT SWCHA wiring, both Atari joystick ports.
// Created by Jacob Hodgkins. Synthetic hardware test; no game ROMs required.
#include "Cipher2600/Hardware.hpp"
#include <array>
#include <cstdint>
#include <iostream>
#include <stdexcept>
using namespace cipher2600;

static void expect(bool condition, const char* label) {
    if (!condition) throw std::runtime_error(label);
}

int main() {
  try {
    Riot6532 riot;
    riot.reset();
    expect(riot.readIo(0x280)==0xff,"SWCHA idle must be 0xFF");
    struct Row {int port; int direction; uint8_t expected;};
    constexpr std::array<Row,8> pins{{
        {0,0,0xef}, // P0 UP, D4
        {0,1,0xdf}, // P0 DOWN, D5
        {0,2,0xbf}, // P0 LEFT, D6
        {0,3,0x7f}, // P0 RIGHT, D7
        {1,0,0xfe}, // P1 UP, D0
        {1,1,0xfd}, // P1 DOWN, D1
        {1,2,0xfb}, // P1 LEFT, D2
        {1,3,0xf7}  // P1 RIGHT, D3
    }};
    for (const auto& pin : pins) {
        InputState state{};
        auto& joy=state.ports[pin.port];
        switch(pin.direction) {
            case 0:joy.up=true;break;
            case 1:joy.down=true;break;
            case 2:joy.left=true;break;
            case 3:joy.right=true;break;
        }
        riot.setInput(state);
        const auto actual=riot.readIo(0x280);
        if (actual!=pin.expected) {
            std::cerr<<"Port "<<pin.port+1<<" dir "<<pin.direction
                     <<" actual 0x"<<std::hex<<int(actual)
                     <<" expected 0x"<<int(pin.expected)<<std::dec<<'\n';
            throw std::runtime_error("SWCHA direction wired to wrong bit");
        }
    }
    // Diagonals must lower both corresponding bits without changing others.
    InputState both{};
    both.ports[0].up=true;
    both.ports[0].right=true;
    both.ports[1].down=true;
    both.ports[1].left=true;
    riot.setInput(both);
    expect(riot.readIo(0x280)==0x69,"Two-port diagonal combination incorrect");
    riot.setInput({});
    expect(riot.readIo(0x280)==0xff,"Released buttons must restore SWCHA high");

    // Even with Port A outputs driven high, a grounded switch reads low.
    riot.writeIo(0x281,0xff); // SWACNT: all Port A pins outputs
    riot.writeIo(0x280,0xff); // SWCHA output latch: all high
    InputState right{};right.ports[0].right=true;
    riot.setInput(right);
    expect(riot.readIo(0x280)==0x7f,"Grounded P0 right must override output high");
    riot.writeIo(0x281,0); // return Port A to inputs
    riot.setInput({});

    // PA7 edge detection shares the P0 RIGHT pin. UP must not trigger PA7.
    riot.reset();
    riot.writeIo(0x284,0); // PA7 falling-edge detection
    riot.tick(4);
    InputState up{};up.ports[0].up=true;
    riot.setInput(up);
    riot.tick(4);
    expect((riot.readIo(0x285)&0x40)==0,"P0 UP incorrectly caused PA7 falling edge");
    riot.setInput(right);
    riot.tick(4);
    expect((riot.readIo(0x285)&0x40)!=0,"P0 RIGHT did not trigger PA7 falling edge");
    expect((riot.readIo(0x285)&0x40)==0,"PA7 interrupt did not clear on read");

    // Standard joystick fire buttons are TIA INPT4/5, not RIOT SWCHA.
    Tia tia;tia.reset();
    InputState fire{};
    fire.ports[0].fire=true;
    fire.ports[1].fire=true;
    riot.setInput(fire);
    tia.setInput(fire);
    expect(riot.readIo(0x280)==0xff,"Joystick fire must not change SWCHA");
    expect((tia.readRegister(0x0c)&0x80)==0,"P0 fire not detected on INPT4");
    expect((tia.readRegister(0x0d)&0x80)==0,"P1 fire not detected on INPT5");
    std::cout<<"PASS: all 8 SWCHA directions, diagonals, DDR, PA7/right edge, TIA fire\n";
    return 0;
  }catch(const std::exception& e){std::cerr<<"FAIL: "<<e.what()<<'\n';return 1;}
}
