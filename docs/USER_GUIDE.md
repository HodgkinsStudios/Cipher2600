# User guide

## Launch and load a game

Run `Cipher2600` from the build or install directory. Initially the window is black. Use **File → Load 2600 ROM** to select a raw Atari 2600 ROM or a supported ZIP/7z archive. `.7z` requires libarchive support at build time. ROMs are supplied by the user.

A game may not start correctly even if the image loads; cartridge bank selection and TIA timing are not fully accurate in v0.1.

## Keyboard controls

| Action | Default |
|---|---|
| Player 1 movement | W / A / S / D |
| Player 1 fire | Space |
| Player 2 movement | Arrow keys |
| Player 2 fire | Enter |
| Console SELECT | F1 |
| Console RESET | F2 |
| Pause / resume | F3 |

Console RESET is also available under **File → Reset**. These are the defaults from the supplied source; remapping is available in the controller dialog.

## Controllers

Open **Config → Controller**. The window pauses emulation and displays keyboard and gamepad assignments for both Atari ports and console controls. Select a binding and press a key, gamepad button, gamepad axis, or raw USB joystick input.

- **Reset** restores the default mapping in memory.
- **Save** writes current bindings to the user's config directory.
- **Return** closes the dialog, discards unsaved mapping edits, and resumes the previous emulation state.

SDL2-compatible gamepads and generic raw USB joysticks are detected at launch and when connected or disconnected. Standard gamepads support D-pad or left analog-stick movement by default; unmapped joysticks use hats or the first two axes. Keyboard and gamepad controls work simultaneously for each port.

## Display and sound

The framebuffer is 160 × 192 and is displayed with 4:3 letterboxing and nearest-neighbor scaling. Rendering and analog audio accuracy are experimental. The app attempts to negotiate the host audio format through SDL2; it can run without an audio device.

## Known issues

Video edge artifacts, sprite position/timing errors, incorrect colors or sound, black frames during startup, and incompatible cartridges are still possible. Consult [Compatibility](COMPATIBILITY.md) before filing a report.
