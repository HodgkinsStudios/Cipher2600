# Cipher2600 v0.1.0 — Experimental Alpha

**Release type:** source alpha; published as a regular GitHub release (not marked as a prerelease)  
**Platform target:** Ubuntu Linux (C++17, wxWidgets, SDL2, Code::Blocks)  
**Source lineage:** CP04 original-frontend restoration → CP05 cleanup/audit → CP06 GitHub preparation  
**Status:** **not a certified playable-game, accuracy or native binary release**

Cipher2600 v0.1.0 introduces the project's standalone Atari 2600 emulation core and original minimal desktop frontend in a public-facing source package. The emphasis is a readable, buildable development foundation with explicit limitations rather than a compatibility claim.

## Included

- Atari 6507 CPU, RIOT 6532, TIA graphics/audio and cartridge-mapper implementations in a standalone C++17 core.
- Opaque-handle **C ABI v1** with in-memory ROM loading, framebuffer access, inputs and audio sampling.
- Original wxWidgets **File → Load 2600 ROM / Reset / Quit** and **Config → Controller** interface.
- Keyboard and SDL2 gamepad handling, hotplug-related input paths and restored joystick direction wiring.
- Raw cartridge file loading, ZIP and optional libarchive-based 7z support.
- CMake, Code::Blocks workspace, separate developer and emulator-only build scripts.
- GitHub README, project badge/icon assets, issue templates, CI workflow and reference documentation.

The experimental CipherNES-style extras (save states, rewind, TAS, recording, fast-forward and expanded speed menus) are **not part of this branch**.

## Verification summary

| Evidence | Outcome | Scope |
|---|---|---|
| CP06 source build | Shared/static Linux core: **PASS** | C++17 core only |
| CP06 automated CTest | **3/3 PASS** | RIOT/SWCHA and controller logic regression tests |
| CP06 synthetic TIA probe | PASS | 16,160 synthetic pixels and 1,572 PCM samples, **not** a hardware comparison |
| CP05 six-frame ROM startup survey | **840/842 advanced** | Mixed private ROM/prototype entries; **not game-playability evidence** |
| CP06 C ABI and core install smoke | **PASS** | C11 consumer linked; core staged via CMake install |
| Native wxWidgets/SDL2 GUI build and real-device use | **NOT VERIFIED** | Required before advertising an Ubuntu binary |
| Hardware-cycle/video/audio conformity | **NOT VERIFIED** | Accuracy development continues after v0.1 |

The CP05 ROM survey's two exceptions were a tape-content size limit and a nonstandard 8,195-byte image. The test data and commercial ROMs are **not** included in the distribution. Full methods, limitations and subsystem findings are in [System Completeness & Accuracy Audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md).

## Known limitations

- TIA beam/object/colour and audio timing remain approximate; some games will display incorrect graphics or sound.
- CPU bus phases and RIOT timer edge cases have not received comprehensive hardware-trace conformance testing.
- Cartridge-mapper autodetection, DPC and Supercharger support are experimental.
- Physical keyboards, controllers, audio and GUI file dialogs have not been end-to-end verified in the preparation environment.
- Windows and macOS builds are not certified.

## Distributing responsibly

This package includes no ROMs, cassette firmware or commercial game assets. No open-source licence has been selected; **do not call this an open-source release** until the owner decides on terms. The project is not affiliated with Atari. See [Legal information](LEGAL.md) and the [publishing checklist](PUBLISHING.md).

**GitHub release classification:** `v0.1.0` — normal published release (no prerelease flag), as requested by the project owner. **Software maturity remains experimental alpha**, and this does not certify game compatibility, hardware accuracy, or production readiness.
