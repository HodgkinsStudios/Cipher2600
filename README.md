<p align="center">
  <img src="assets/branding/Cipher2600_Badge.png" width="240" alt="Cipher2600 logo" />
</p>
<h1 align="center">Cipher2600</h1>
<p align="center"><strong>Atari 2600 and VCS emulation for Linux</strong><br />C++17 / SDL2</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/Cipher2600/releases/tag/v0.3.0"><img alt="Version v0.3.0 experimental alpha" src="https://img.shields.io/badge/version-v0.3.0%20alpha-2563eb?style=flat-square" /></a>
  <img alt="Linux x86-64" src="https://img.shields.io/badge/platform-Linux%20x86--64-475569?style=flat-square" />
  <img alt="C++17" src="https://img.shields.io/badge/language-C%2B%2B17-00599C?style=flat-square" />
  <a href="COMPATIBILITY.md"><img alt="Eligible startup compatibility 839 of 839" src="https://img.shields.io/badge/eligible%20startup-839%2F839-16803c?style=flat-square" /></a>
  <a href="COPYRIGHT.md"><img alt="Source-available, all rights reserved" src="https://img.shields.io/badge/license-Source--available-64748b?style=flat-square" /></a>
</p>
<p align="center">
  <a href="https://github.com/HodgkinsStudios/Cipher2600/releases/tag/v0.3.0"><strong>Download</strong></a> ·
  <a href="docs/MANUAL.md">User guide</a> ·
  <a href="#build-from-source">Build from source</a> ·
  <a href="docs/README.md">Documentation</a> ·
  <a href="RELEASE_NOTES.md">Release notes</a> ·
  <a href="#compatibility">Compatibility</a>
</p>

## Overview

Cipher2600 is an Atari 2600 and Video Computer System (VCS) emulator for Linux written in C++17 with an SDL2 desktop frontend. Its standalone core models the 6507 CPU, RIOT, TIA, cartridge hardware and regional timing.

| Eligible startup compatibility | Desktop regression tests | Core-only tests |
| :---: | :---: | :---: |
| **839 / 839 (100%)** | **38 / 38** | **35 / 35** |

Startup results are historical and include 11 configured passes; two documented bad dumps are excluded from the eligible denominator.

**Source version:** v0.3.0 (experimental alpha).

**Platform support:** Linux (available), Windows and macOS (coming soon).

## Release highlights — v0.3.0

- Updated desktop interface with System, Light and Dark themes, antialiased text and recent ROMs.
- Unified preferences, per-port controller configuration and persistent window dimensions.
- Centralized user data storage with non-destructive migration and optional external AVI exports.
- Retained the hardware core, C ABI v1, save states, rewind, TAS, cheats and peripheral support.
- Recorded 38 passing desktop tests and 35 passing core-only tests; prior cartridge regression outcomes remain unchanged.

[Release notes](RELEASE_NOTES.md) · [Verification evidence](docs/verification/README.md)

## Desktop experience

The SDL2 frontend supports configurable controllers, fullscreen modes, unified preferences, save states, rewind, screenshots, AVI recording and TAS movies. See the [user guide](docs/MANUAL.md) for configuration and controls.

## Compatibility

| Status | ROMs | Share of all ROMs |
|---|---:|---:|
| PASS | 828 | 98.45% |
| PASS_WITH_CONFIGURATION | 11 | 1.31% |
| FAIL | 0 | 0.00% |
| INCONCLUSIVE | 0 | 0.00% |
| EXCLUDED_BAD_DUMP | 2 | 0.24% |
| **Total** | **841** | **100.00%** |

| Startup metric | Result |
|---|---:|
| Eligible images, including configured passes | 839 / 839 (100.00%) |
| Automatic/default-mode startup (eligible images) | 828 / 839 (98.69%) |
| Entire collection, including excluded bad dumps | 839 / 841 (99.76%) |

The historical startup survey, dated December 2, 2026, covers 841 individual ROM images, including regional variants, revisions and prototypes. The collection is not exhaustive; additional releases, revisions and homebrew may remain untested. All compatibility percentages refer to this collection only. A PASS indicates a recognizable title, menu, initial game screen or intended diagnostic-equivalent output, not complete gameplay. Configured passes require an appropriate accessory, native game mode or explicit cartridge bank. The two excluded bad dumps remain in the full register; the separate Kid Vid audio-tape archive is not counted as a cartridge.

All cartridge payloads are identified by SHA-256 of their original uncompressed bytes. The v0.3 frontend update retained the historical startup verdicts. Subsequent regression comparisons establish unchanged behavior, not new visual startup classifications.

[Complete compatibility register and methodology](COMPATIBILITY.md) · [ROM regression evidence](docs/verification/README.md)

## Hardware accuracy

| Verification | Result |
|---|---:|
| Linux Release desktop CTest | 38 / 38 |
| Debug core-only CTest | 35 / 35 |
| v0.2 → v0.3 cartridge regression comparison | 841 / 841 unchanged |
| Installed SDL/X11 smoke | PASS |

The automated suites exercise CPU arithmetic and bus behavior, RIOT timers and I/O, TIA graphics and audio, cartridge banking, regional clocks, controller wiring and accessory behavior. Desktop integration covers ROM loading, input, replay-based state restoration, capture, fullscreen and preferences. The release verification confirmed that the shared core binary remained byte-identical to the previously verified build.

The cartridge comparison used 120-step regression outputs, including execution metrics, framebuffer and PCM hashes. It is evidence of unchanged behavior, not proof of hardware equivalence. These test totals overlap and are not a universal accuracy percentage.

The [accuracy documentation](docs/ACCURACY.md) explains the recorded test suites, diagnostic scope, reproduction procedures and supporting evidence. A comprehensive scored external diagnostic ROM register has not been established.

[Verification logs and methodology](docs/verification/README.md) · [Core API and diagnostics](docs/CORE_API.md)

## Getting started

Download the Linux x86-64 archive and its separate checksum from the [v0.3.0 prerelease](https://github.com/HodgkinsStudios/Cipher2600/releases/tag/v0.3.0). The compiled package targets Ubuntu 24.04; other distributions are not verified.

Install the runtime dependencies:

```bash
sudo apt update
sudo apt install libsdl2-2.0-0 libgtk-3-0t64 libcairo2 libarchive13t64 zlib1g
```

Verify the archive, extract it and run the emulator:

```bash
sha256sum -c Cipher2600-0.3.0-linux-x86_64.sha256
tar -xzf Cipher2600-0.3.0-linux-x86_64.tar.gz
cd Cipher2600-0.3.0-linux-x86_64
./bin/Cipher2600
```

Keep the bundled `bin/` and `lib/` directories together. Select **File → Open ROM…** or drag a legally obtained cartridge image into the window. No ROMs or firmware are bundled.

### Build from source

On Ubuntu 24.04, install the build dependencies (CMake 3.16+, GCC/Clang with C++17):

```bash
sudo apt install build-essential cmake libsdl2-2.0-0 libgtk-3-0t64 libcairo2 libarchive-dev zlib1g-dev python3
./scripts/build_emulator.sh
./build/emulator/Cipher2600
```

For a developer build and automated tests, run:

```bash
./scripts/build_ubuntu.sh
ctest --test-dir build/frontend --output-on-failure
./build/frontend/Cipher2600
```

For a standalone core build without desktop dependencies:

```bash
./scripts/build_ubuntu.sh --core-only
ctest --test-dir build/core --output-on-failure
```

Older distributions may use `libgtk-3-0` and `libarchive13` instead of the corresponding t64 runtime packages. Code::Blocks users can open `codeblocks/Cipher2600.workspace`. See the [manual](docs/MANUAL.md) for detailed instructions.

## Features

| Emulation | Desktop and peripherals |
|---|---|
| 6507 CPU, RIOT 6532 RAM/timers/I/O and TIA graphics/audio | Keyboard/gamepad remapping, hotplug and raw USB fallback |
| NTSC, PAL and SECAM; phosphor persistence | Windowed, aspect-preserving fullscreen and stretched fullscreen |
| Cartridge bank switching, including DPC and FA2 | Two ports; joystick, paddles, driving, keypad and Booster Grip |
| Supercharger decoded loads and optional owner-supplied firmware | Experimental mouse light gun and external Kid Vid captures |
| Automatic or explicit mapper and start bank; console color/difficulty switches | Five replay-based save slots, bounded rewind and TAS input movies |
| Raw .a26, .bin, .rom, .2600; single-cartridge ZIP and 7z archives | PNG screenshots, raw AVI with mono PCM and per-voice audio controls |
| Standalone shared/static core library with C ABI v1 | Pause, speed controls and opt-in per-ROM RIOT RAM cheats |

## Controls

| Action | Default |
| :--- | :--- |
| Joystick (Player 1 / Player 2) | Arrow keys / W A S D |
| Fire (Player 1 / Player 2) | Z / G |
| Booster Grip pins 5 and 9 (Player 1 / Player 2) | X C / H J |
| Open ROM | Ctrl+O |
| Console Select / Reset | F1 / F2 |
| Pause / menu navigation | F3 / F4 |
| Display mode cycle / fullscreen toggle | Esc / F11 |
| Save / load / next slot | F5 / F8 / F6 |
| Screenshot | F9 |
| Start / stop AVI | F10 / F12 |
| Rewind / fast-forward | Hold R / T |
| Configure keyboard or controller | Settings → Controller Configuration |

Controller configuration pauses emulation. Save applies changes, Reset Defaults restores mappings and Return discards unsaved changes.

See the [user guide](docs/MANUAL.md) for configuration, save file locations, recording and the complete menu reference.

## Known limitations

- Physical audio output, controllers, optical calibration and authentic cassette playback remain unverified. Berenstain Bears reaches a startup equivalent, but authentic Kid Vid tape-control data is still missing.
- Racer requires an explicit bank-zero override. The historical Supercharger startup results used decoded fast-start loads, not original firmware mode.
- Save states and TAS reconstruct bounded input journals from power-on; long sessions take longer to restore. Enabled cheats and certain external firmware or tape/media operations cannot be replayed. Rewind is bounded, silent and unavailable during AVI recording.
- Speed changes resample audio without pitch correction. AVI is uncompressed and subject to writer size and I/O limits.
- The desktop currently supports Linux; Windows and macOS ports are not yet verified. C++ core consumers should rebuild and relink against SONAME 3; C ABI v1 remains available.
- Commercial compatibility is startup-based, not full-game playability or complete hardware accuracy. No commercial ROMs, firmware or tape captures are included.

## Documentation

| Getting started | Technical reference |
|---|---|
| [User guide and build instructions](docs/MANUAL.md) | [Core API and diagnostics](docs/CORE_API.md) |
| [Release notes](RELEASE_NOTES.md) | [Compatibility register](COMPATIBILITY.md) |
| [Release preparation](docs/RELEASE_PREPARATION.md) | [Verification evidence](docs/verification/README.md) |
| [Legal information](docs/LEGAL.md) | [Hardware accuracy](docs/ACCURACY.md) |

The source tree contains `core/` for the reusable emulation library, `frontend/` for the SDL2 desktop, `ci/` for automated tests, `tools/` for optional diagnostics, `scripts/` for build helpers and `codeblocks/` for IDE projects.

See the [documentation index](docs/README.md) for additional technical references and historical records.

## Reporting issues

Please include the Cipher2600 version, Linux distribution, television region, cartridge mapper or override, controller configuration, ROM SHA-256, expected and observed behavior, and steps to reproduce. Search [existing issues](https://github.com/HodgkinsStudios/Cipher2600/issues) first. Do not attach copyrighted ROMs, firmware or tape recordings.

## Acknowledgements

Cipher2600 benefits from the Atari emulation and preservation community and the shared desktop components developed for the Cipher emulator family.

| Project | Contribution |
| :--- | :--- |
| [Stella](https://stella-emu.github.io/) | Independent Atari 2600 emulator consulted as a private reference during earlier development; no Stella code is distributed in this source tree. |
| [CipherNES](https://github.com/HodgkinsStudios/CipherNES) and [CipherSMS](https://github.com/HodgkinsStudios/CipherSMS) | Shared desktop UI primitives and native chooser components, with their original MIT notices retained. |
| SDL2, libarchive, GTK3, Cairo and zlib | Rendering, input, audio, archive loading, native file selection, text rendering and compression dependencies. |

See the [legal notices](docs/LEGAL.md) and [frontend MIT notice](docs/FRONTEND_MIT_LICENSE.txt) for attribution and dependency information.

## License

Copyright © 2026 Jacob Hodgkins (HodgkinsStudios). Original Cipher2600 code is source-available, with all rights reserved; no general open-source licence is granted. See [COPYRIGHT.md](COPYRIGHT.md). Reused CipherSMS/CipherNES components retain their [MIT notice](docs/FRONTEND_MIT_LICENSE.txt). Third-party dependencies remain subject to their own licences.

Atari and Atari 2600 are trademarks of their respective owners. Cipher2600 is an independent, unofficial project and is not affiliated with, sponsored by or endorsed by Atari.
