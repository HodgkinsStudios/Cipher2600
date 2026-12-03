<p align="center">
  <img src="assets/branding/Cipher2600_Badge.png" alt="Cipher2600 — HodgkinsStudios Atari 2600 emulator logo" width="460">
</p>

<h1 align="center">Cipher2600</h1>
<p align="center"><strong>Atari 2600 emulation, built in C++17 for Linux.</strong></p>
<p align="center">
  <strong>v0.2.0 · Frontend Update (Experimental Alpha)</strong> · Ubuntu / Code::Blocks · Standalone C ABI v1
</p>
<p align="center">
  <a href="#quick-start">Quick start</a> ·
  <a href="#features">Features</a> ·
  <a href="#controls">Controls</a> ·
  <a href="#project-status">Status</a> ·
  <a href="#documentation">Documentation</a>
</p>

---

**Cipher2600** is a HodgkinsStudios Atari 2600 / VCS emulator with a standalone C++17 core and a completely redesigned native SDL2 desktop inspired by CipherSMS. Version 0.2 replaces the original wxWidgets frontend with a consistent dark pixel-font interface, native file selection, remapping, fullscreen, save slots, rewind, recording, TAS and Atari-specific hardware controls.

> [!IMPORTANT]
> **v0.2.0 is an experimental source release, not hardware-accuracy certified.** The CP020 core survey reached startup equivalents on all 839 eligible images (828 automatic, 11 configured; 2 bad dumps excluded). This is not a full-playability guarantee. See [compatibility](COMPATIBILITY.md) for the complete name/hash/status table. Real controller, audio-device and optical calibration remain outstanding.

## Features

- **Core architecture:** 6507 CPU, RIOT 6532 RAM/timers/I/O, TIA graphics/audio, regional clocks and cartridge bank switching, including DPC, FA2 and Supercharger support.
- **Native desktop:** SDL2 custom rendering, CipherSMS-style dark menus and panels, GTK3 runtime file chooser, drag-and-drop, 4:3 windowed/fullscreen and stretched fullscreen.
- **Input:** two configurable controller ports, keyboard/gamepad selection, raw USB fallback, remapping and hotplug; joystick, paddles, driving, keypad, Booster Grip and experimental mouse light gun.
- **System tools:** five replay-based save slots, pause, reset, 25/50/100% speed and temporary 150% fast-forward; bounded rewind and input-movie recording/replay.
- **Capture and audio:** raw PNG screenshots, uncompressed AVI video with mono PCM, configurable output folder, recording timer/toast, mute and individual TIA/Kid Vid voice controls.
- **Atari hardware:** NTSC/PAL/SECAM, automatic or explicit cartridge mapping and start bank, phosphor persistence, color and difficulty switches; optional original Supercharger firmware and experimental external Kid Vid captures.
- **Cheats:** explicitly enabled RIOT RAM byte codes, saved per ROM. SMS-only Game Genie formats are not applicable.
- **ROM loading:** `.a26`, `.bin`, `.rom`, `.2600`, ZIP and 7z with exactly one supported cartridge payload.
- **Core integration:** reusable `libCipher2600_Core` shared/static library with C ABI v1; C++17, CMake and Code::Blocks.

## Quick start

### Requirements

Ubuntu 24.04 or a compatible Linux distribution, GCC/Clang with C++17 and CMake 3.16+. SDL2 and GTK3 runtime libraries, libarchive and zlib development packages are required for the desktop; wxWidgets is no longer used. Python 3 enables the integration tests.

```bash
sudo apt update
sudo apt install build-essential cmake libsdl2-2.0-0 libgtk-3-0 libarchive-dev zlib1g-dev python3
```

### Build and run the desktop emulator

From the repository root:

```bash
./scripts/build_emulator.sh
./build/emulator/Cipher2600
```

For a developer build with tests:

```bash
./scripts/build_ubuntu.sh
ctest --test-dir build/frontend --output-on-failure
./build/frontend/Cipher2600
```

To build just the core, without desktop dependencies:

```bash
./scripts/build_ubuntu.sh --core-only
ctest --test-dir build/core --output-on-failure
```

Code::Blocks users can open `codeblocks/Cipher2600.workspace`. See [Manual](docs/MANUAL.md) for detailed configuration, build and usage information.

## Using Cipher2600

Select **File → Load Rom…** or drop a legally obtained ROM into the window. Use the following menu groups:

| Menu | Options |
|---|---|
| File | Load ROM, reset, quit |
| Input | Port connection, controller type, swap physical controllers |
| Configure | Controller input, Atari 2600 hardware, display modes, speed |
| System | Pause, save/load, five slots, console switches, Supercharger, Kid Vid |
| Record | AVI record/stop, PNG screenshot, recording toast/timer, output directory |
| Audio | Mute, TIA channels 1 and 2, Kid Vid voice |
| TAS | Record/replay input movies, stop, reset before recording |
| Cheats | Configure RIOT RAM codes, enable/disable |
| Help | About |

### Controls

| Action | Player 1 | Player 2 |
|---|---|---|
| Joystick | Arrow keys | W / A / S / D |
| Fire | Z | G |
| Booster Grip pins 5 / 9 | X / C | H / J |

**F1:** Select · **F2:** console Reset · **F3:** pause · **Esc:** cycle display modes · **F11:** toggle fullscreen · **Ctrl+O:** load ROM. **F5/F8:** save/load · **F6:** next slot · **F9:** screenshot · **F10/F12:** start/stop AVI · **R/T (hold):** rewind/fast-forward.

Open **Configure → Controller Input** to change bindings. The controller configuration pauses emulation; Save applies changes, Reset Defaults restores mappings, Return discards unsaved changes. See [Manual](docs/MANUAL.md) for peripheral settings and limitations.

## Project status

| Subsystem | v0.2 status |
|---|---|
| 6507 / RIOT / TIA | Existing portable emulation preserved; targeted timing/edge tests |
| Cartridge and accessory hardware | Existing mapper/peripheral support; calibration and original cassette playback limitations |
| Startup survey | CP020: 839/839 eligible, 2 excluded; startup only |
| SDL2 desktop | Native Linux Release build; 37/37 tests passed; physical device testing outstanding |
| Save states / TAS | Checked input-journal replay; same ROM required; session length and media restrictions |
| Linux core | Shared/static builds; Debug core 35/35; C ABI v1, relink C++ consumers (SONAME 3) |
| macOS / Windows | Not verified; desktop currently Linux-only |

## Project layout

```text
Cipher2600/
├── assets/                Brand badge and application icon PNGs
├── core/                  Emulation source and public C/C++ API
├── frontend/              New SDL2 desktop interface
├── ci/                    Active ROM-free regression and integration tests
├── codeblocks/            Code::Blocks workspace and projects
├── scripts/               Emulator-only and developer build helpers
├── tools/                 Optional hardware diagnostics
├── docs/                  Manual, core API and legal notices
├── COMPATIBILITY.md       Complete CP020 ROM startup survey
├── RELEASE_NOTES.md       v0.2.0 release details
└── CMakeLists.txt         Root build definition
```

## Documentation

| Document | Purpose |
|---|---|
| [Manual](docs/MANUAL.md) | Build, configuration, controls and limitations |
| [Core API](docs/CORE_API.md) | Standalone core, C ABI and diagnostics |
| [Compatibility](COMPATIBILITY.md) | Full ROM names, hashes and startup statuses |
| [Release notes](RELEASE_NOTES.md) | v0.2.0 changes and verification |
| [Legal information](docs/LEGAL.md) | Copyright, trademarks and dependencies |

## Copyright and project independence

**© 2026 Jacob Hodgkins · HodgkinsStudios.** Original Cipher2600 code is source-available, not licensed for general reuse or redistribution. The reused CipherSMS/CipherNES frontend components retain their [MIT notice](docs/FRONTEND_MIT_LICENSE.txt). See [COPYRIGHT.md](COPYRIGHT.md) and [Legal information](docs/LEGAL.md). No commercial ROMs, firmware or game assets are distributed.

Cipher2600 is an **independent, unofficial** project and is not affiliated with or endorsed by Atari. Console illustrations and Atari references identify the system being emulated, not sponsorship.
