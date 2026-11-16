<p align="center">
  <img src="assets/branding/Cipher2600_Badge.png" alt="Cipher2600 — HodgkinsStudios Atari 2600 emulator logo" width="460">
</p>

<h1 align="center">Cipher2600</h1>
<p align="center"><strong>Atari 2600 emulation, built in C++17 for Linux.</strong></p>
<p align="center">
  <strong>v0.1.0 · Experimental Alpha</strong> · Ubuntu / Code::Blocks · Standalone C ABI v1
</p>
<p align="center">
  <a href="#quick-start">Quick start</a> ·
  <a href="#features">Features</a> ·
  <a href="#controls">Controls</a> ·
  <a href="#project-status">Status</a> ·
  <a href="#documentation">Documentation</a>
</p>

---

**Cipher2600** is a HodgkinsStudios Atari 2600 / VCS emulator with a separate C++17 emulation core and a small native wxWidgets/SDL2 desktop application. The v0.1 branch intentionally preserves the *original minimal frontend*: load a ROM, reset, quit, and configure controllers. It does not include the experimental menus and tools from other frontend branches.

> [!IMPORTANT]
> **v0.1.0 is a source-oriented experimental alpha, not a hardware-accuracy-certified release.** The core builds and targeted regression tests have passed, but native GUI compilation, physical controller/audio testing and broad gameplay compatibility remain unverified in the current release-preparation environment. A ROM reaching a few frames does **not** establish that it is playable.

## Features

- **Core architecture:** Atari 6507 CPU, RIOT 6532 RAM/timers/I/O, preliminary TIA graphics/audio, and cartridge bank switching.
- **Native desktop interface:** wxWidgets window, SDL2 input/audio and nearest-neighbour 4:3 letterboxed video (160 × 192 core framebuffer).
- **Controls:** two joystick ports, configurable keyboard/gamepad mappings, Xbox-style D-pad and analog-stick input, raw USB joystick fallback and controller hot-plug code paths.
- **ROM loading:** `.a26`, `.bin`, `.rom`, `.2600`, and ZIP archives; optional 7z support with libarchive.
- **Core integration:** build the reusable `libCipher2600_Core` shared/static library and consume its **C ABI v1** without the GUI.
- **Build workflow:** CMake, Code::Blocks workspace, separate emulator-only and full developer build scripts, and GitHub Actions CI definitions.

## Quick start

### Requirements

Ubuntu 24.04 or a compatible Linux distribution, GCC/Clang with C++17, CMake 3.16+, wxWidgets 3.x and SDL2. Install libarchive if you want 7z ROM support.

```bash
sudo apt update
sudo apt install build-essential cmake libwxgtk3.2-dev libsdl2-dev libarchive-dev
```

### Build and run the desktop emulator

From the repository's root directory:

```bash
./scripts/build_emulator.sh
./build/emulator/Cipher2600
```

The emulator-only script builds the application and required shared core, **without** regression binaries or the optional static library. For a full developer build:

```bash
./scripts/build_ubuntu.sh
ctest --test-dir build/frontend --output-on-failure
./build/frontend/Cipher2600
```

To build just the core, with regression tests but without wxWidgets/SDL2:

```bash
./scripts/build_ubuntu.sh --core-only
ctest --test-dir build/core --output-on-failure
```

Code::Blocks users can open `codeblocks/Cipher2600.workspace`. See [Building and installation](docs/BUILDING.md) for CMake switches, installation, and troubleshooting.

## Using Cipher2600

From the native application select **File → Load 2600 ROM…** and choose your legally obtained ROM image. The original frontend offers only these menus:

| File | Config |
|---|---|
| Load 2600 ROM… | Controller… |
| Reset | |
| Quit | |

There is deliberately **no** save-state, rewind, fast-forward, recording, TAS, cheat or extended speed menu in this branch.

### Controls

| Action | Player 1 | Player 2 |
|---|---|---|
| Joystick | W / A / S / D | Arrow keys |
| Fire | Space | Enter |

**F1:** console Select · **F2:** console Reset · **F3:** pause/resume.

Open **Config → Controller…** to remap buttons and directions. The dialog offers **Save**, **Reset** (restore defaults) and **Return** (discard unsaved changes). Keyboard and SDL2 gamepads can coexist; hardware device behaviour has not been certified on all controllers. See the [User guide](docs/USER_GUIDE.md).

## Project status

| Subsystem | v0.1 status |
|---|---|
| 6507 CPU / RIOT | Implemented; deeper timing/edge-case tests outstanding |
| TIA video and colours | Partial; beam/object timing and palette accuracy need work |
| TIA audio | PCM generation functional in a synthetic test; waveform accuracy unverified |
| Bank switching | Several cartridge families implemented; per-mapper compatibility unverified |
| DPC / Supercharger | Experimental |
| Keyboard / controller | Targeted automated logic checks pass; physical testing outstanding |
| Linux core | Shared/static builds; **3/3** targeted regressions passed in the CP06 preparation pass |
| Linux desktop GUI | Source present; native build and interactive validation outstanding |
| macOS / Windows | Not verified |

The preceding CP05 audit reported **840/842** entries progressing for six frames in a user-supplied ROM archive; its two exceptions were unsupported input formats/sizes. **This is not a gameplay pass rate.** See the [System completeness and accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) for methods, evidence, and limitations.

## Project layout

```text
Cipher2600/
├── assets/               Brand badge and application icon PNGs
├── core/                 Emulation source, public C/C++ headers and C API
├── frontend/             Original wxWidgets/SDL2 desktop interface
├── ci/                   Focused, ROM-free regression and synthetic tests
├── codeblocks/           Code::Blocks workspace and projects
├── scripts/              Emulator-only and developer build helpers
├── packaging/linux/      Optional desktop launcher definition
├── docs/                 User, build, API, accuracy, release and legal docs
├── .github/              CI, issue templates and pull-request template
└── CMakeLists.txt        Root build definition
```

## Documentation

| Document | Purpose |
|---|---|
| [User guide](docs/USER_GUIDE.md) | Load games, controls and expected behaviour |
| [Building and installation](docs/BUILDING.md) | Dependencies, CMake, Code::Blocks, desktop launcher |
| [Core API](docs/CORE_API.md) | Embed the C ABI v1 in another program |
| [Compatibility and limitations](docs/COMPATIBILITY.md) | Scope of emulator support and caveats |
| [Completeness and accuracy audit](docs/SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) | Subsystem-by-subsystem evidence and remaining work |
| [v0.1.0 release notes](docs/RELEASE_NOTES.md) | Release features, verification and known issues |
| [Publishing checklist](docs/PUBLISHING.md) | Steps for tagging and publishing the GitHub source release |
| [Legal information](docs/LEGAL.md) | Copyright, trademarks, game content and dependencies |
| [Contributing](CONTRIBUTING.md) | Issue and pull-request guidelines |

## Copyright and project independence

**© 2026 Jacob Hodgkins · HodgkinsStudios.** No open-source licence has been selected; this repository is **source-available, not licensed for general reuse or redistribution**. See [COPYRIGHT.md](COPYRIGHT.md) and [Legal information](docs/LEGAL.md). No commercial ROMs, firmware images or copyrighted game assets are included.

Cipher2600 is an **independent, unofficial** project and is not affiliated with or endorsed by Atari. The console illustration and Atari references in its artwork identify the platform being emulated, not sponsorship.
