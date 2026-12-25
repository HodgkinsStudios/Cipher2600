# Cipher2600 — User and build manual

[Documentation index](README.md) · [Project README](../README.md)

The Linux SDL2 desktop supports System, Light and Dark themes, optional Cairo text rendering, unified preferences, per-port controller configuration and native GTK3 file selection. The Atari core remains independently buildable.

## Build from source

```sh
sudo apt install build-essential cmake libsdl2-2.0-0 libgtk-3-0t64 libcairo2 libarchive-dev zlib1g-dev python3
./scripts/build_emulator.sh
./build/emulator/Cipher2600
```

For older distributions, substitute `libgtk-3-0` if necessary.

Use `./scripts/build_ubuntu.sh` for the developer build and `ctest --test-dir build/frontend --output-on-failure` for tests. `--core-only` builds without desktop dependencies. CMake options: `CIPHER2600_BUILD_FRONTEND`, `CIPHER2600_BUILD_STATIC_CORE`, `BUILD_TESTING`; optional `CIPHER2600_BUILD_KIDVID_PROBE` and `CIPHER2600_BUILD_STARTUP_PROBE`. Code::Blocks workspace is in `codeblocks/`. `make frontend`, `make core`, `make emulator` and `make clean` are alternatives. `cmake --install build/frontend --prefix /desired/prefix` installs the executable, icons and libraries. Build and output directories are not source files.

## Desktop controls

File loads `.a26`, `.2600`, `.bin`, `.rom`, ZIP or 7z. Archives must contain exactly one readable supported ROM; payload limit 512 KiB. No console BIOS is required. GTK chooser operates in a separate helper process, and cancel leaves the current ROM unchanged. Ctrl+O and drag/drop load cartridges. Escape cycles windowed, 4:3 fullscreen, stretched fullscreen; F11 toggles fullscreen. The menu bar auto-hides during fullscreen gameplay. Move the pointer to the top to access it. F4 opens the menus; use the arrow keys and Enter to navigate, Escape to dismiss. Menus, modal panels, chooser and focus loss suspend stepping.

| Input | Default |
|---|---|
| Left joystick / fire | Arrows / Z |
| Right joystick / fire | WASD / G |
| Select / Reset / Pause | F1 / F2 / F3 |
| Save / Load / Next slot | F5 / F8 / F6 |
| Screenshot / Record / Stop | F9 / F10 / F12 |
| Rewind / Fast-forward | Hold R / T |
| Booster left / right pin 5, pin 9 | X,C / H,J |

Settings → Controller Configuration has tabs for Port 1, Port 2 and Emulator Shortcuts. Scroll for all keypad bindings. Click a key/pad cell and press the desired input. ESC cancels capture. Save persists changes, Return discards unsaved mappings, Reset Defaults restores defaults; Unassign clears the selected binding. The device button cycles available physical gamepads and keyboard. Physical pad takes priority for game controls when assigned; keyboard host shortcuts still work. Device selection is session-local, with automatic assignment on launch, and hotplug preserves available assignments. Old wxWidgets binding files are not automatically migrated.

Input ports can be disconnected or set to joystick, Booster Grip, driving, paddles, keypad or light gun. Driving uses left/right for detents and fire for acceleration. Paddles use left/right for first and up/down for second, fire and pin 5 binding for buttons. Left keypad uses 1–9, V (*), 0, B (#); right keypad uses numpad 1–9, numpad multiply, numpad 0 and decimal. These mappings are configurable. Light gun is mouse controlled (one port at a time); off-screen clicks in the letterbox are off-screen pulls. Optical thresholds and analog movement are approximate.

## Hardware and media

Settings → Preferences → Emulation (and Video) exposes NTSC, PAL, SECAM, automatic filename-based region selection, mapper override, startup bank (-1 automatic), phosphor persistence and console switches. Ordinary hardware profile changes restart a cartridge. Automatic region is a heuristic; override it if necessary. Racer prototype requires generic start bank 0. Console Select and Reset are momentary input; File → Reset restarts the emulator. Color and A/B difficulty are independent.

Supercharger supports decoded startup, explicit load ordinal and externally supplied original 2 KiB firmware; no firmware is distributed. Kid Vid can mount authentic stereo WAV (select data channel) or timestamped digital edge capture with voice WAV, set low/high comparator values and inversion, and play, stop, rewind or eject. Consult Core API for capture formats. Authentic Berenstain Bears control data remains missing. Do not treat a synthetic recording as verified gameplay.

## Host tools

- Five save slots store a checked input journal from cartridge startup, not a raw memory dump. Restoration replays from power-on using identical ROM bytes and initial FA2 flash. It may take appreciable time on long sessions. Current journal maximum is 216,000 step calls (~one hour at 60 Hz); reset renews the journal. Files use CRC-32 and size for ROM identity and checksum for corruption detection, not cryptographic authentication.
- Rewind uses independent core snapshots at eight-call intervals and replays intermediate input. Retention is up to 600 calls subject to an estimated 64 MiB snapshot budget. Hold R and release to branch and resume. Rewind is silent and disabled during AVI recording. After state restoration or recording, prior history is not guaranteed.
- TAS records all emulated input fields and the initial replay prefix; same ROM required, playback at nominal rate. Save/load and AVI are unavailable during TAS. Rewind can branch the recording. External original firmware, Kid Vid capture, explicit tape operations and enabled cheats invalidate ordinary input-only replay; reset after removing those conditions. No cross-emulator state/movie compatibility.
- Speed is 25/50/100%, with hold T for 150%; audio is resampled without pitch preservation. AVI and TAS operate at nominal rate. Settings → TIA / Kid Vid Audio controls overall playback, individual TIA channels and Kid Vid voice. Muting changes presentation, not oscillator evolution.
- PNG and AVI capture raw emulated pixels, not menus. AVI uses uncompressed video at nominal 50/60 fps and 31.4 kHz mono PCM; recording ends on height changes or size/I/O limit. The original is always saved in Videos; the optional export folder receives a copy after recording. PNG location remains fixed. Toast/timer options are host overlays.
- Cheats accept `80:FF` style RIOT RAM byte writes ($80–$FF), applied once per step when explicitly enabled. They do not write cartridge or mapper registers. Codes can be added, edited, toggled or removed and are saved per ROM, disabled on load. No SMS Game Genie or PAR syntax is claimed.

Data directory: `~/.local/share/HodgkinsStudios/Cipher2600`. If an absolute legacy XDG_DATA_HOME points elsewhere, missing regular files are copied once without overwriting existing files; the original remains untouched. Contains `config/controller-v2.ini`, `config/desktop.ini`, `Saves/` (FA2 flash), `SaveState/`, `Screenshots/`, `Videos/`, `TAS/`, and `Cheats/`. Filenames use sanitized cartridge name and payload CRC. Back up old configurations and save data before upgrades.

## Verification scope

CP020's full startup compatibility document remains a historical core survey, not a fresh full-playability or desktop-input test. Native SDL2 tests exercise rendering and audio queue via synthetic and virtual devices; physical controllers, audio output, light-gun calibration, original cassette data and cross-platform GUI remain unverified. The C ABI is still v1. v0.3 retains the v0.2 core source and SONAME 3.
