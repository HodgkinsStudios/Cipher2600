# Cipher2600 — v0.3.0 release notes

[Documentation index](docs/README.md) · [Project README](README.md)

- System/Light/Dark appearance, Cairo antialiased text with bounded cache and software fallback.
- Six menus, recent ROMs, contextual menu availability, F4 keyboard menu navigation, optional status bar and shortcut reference.
- Seven preferences categories, restart confirmation for mapper/television changes, per-port controller tabs, persistent window dimensions.
- Centralized home-directory storage and non-destructive one-time XDG migration. Local AVI originals plus optional external exports.
- Retains existing Atari core, C ABI v1, SONAME 3, save/movie formats, recording, cheats, rewind and peripherals.

## Verification and availability

- Fresh Linux Release desktop build and 38/38 tests; fresh Debug core-only build, 35/35. Release input assertions now remain enabled. Installed SDL/X11 smoke passed, including state/TAS replay, recording and fullscreen.
- CP002 comparison: all 841 cartridge outcomes identical; historical startup survey: 839/839 eligible, 2 excluded. The freshly built core binary matches CP002 byte-for-byte. This is startup/regression evidence, not complete gameplay certification.
- Experimental Linux alpha. See the current [GitHub release](https://github.com/HodgkinsStudios/Cipher2600/releases/tag/v0.3.0) for available downloads. Physical peripherals, audio output, optical calibration and authentic cassette playback remain unverified.

See [verification evidence](docs/verification/README.md), [manual](docs/MANUAL.md) and [release preparation](docs/RELEASE_PREPARATION.md). Earlier release notes are preserved below.

---

# Cipher2600 v0.2.0 — Frontend Update

**HodgkinsStudios · Experimental Alpha · Linux source release**

## Highlights

The original wxWidgets desktop has been replaced with a custom SDL2 desktop adapted from the supplied CipherSMS frontend. Dark menus, pixel typography, native GTK3 file/folder chooser, gamepad capture and three display modes now follow the same family design. No wxWidgets development dependency remains.

- Five replay-based save slots and bounded rewind, 25/50/100% speed and hold-to-150% fast-forward.
- PNG screenshots, uncompressed AVI with 31.4 kHz mono PCM, recording toast/timer and configurable video folder.
- TAS input recording, replay and optional restart; Atari RIOT RAM cheat editor; TIA channel and Kid Vid voice controls.
- Native two-port input settings and hotplug, including keyboard, mapped/raw gamepad, Booster Grip, paddle, driving, keypad and experimental optical mouse input.
- NTSC/PAL/SECAM, mapper and bank override, phosphor persistence, console switches, Supercharger firmware/decoded loads and external Kid Vid capture support retained.
- Core remains standalone, C ABI v1; new independent core-copy, output mask and RIOT RAM host bridges only. C++ layout/SONAME changed to 3; rebuild and relink C++ clients.

## Verification

| Check | Result |
|---|---|
| Release native Linux desktop and core CTest | 37/37 PASS |
| Debug core-only CTest | 35/35 PASS |
| CP020 versus v0.2 default core regression | 841/841 identical, including video/PCM hashes and execution metrics |
| Desktop integration | Synthetic ZIP loading, state restoration, independent rewind, PNG/AVI, TAS replay, three fullscreen modes; passed with SDL dummy video/audio and separate Xvfb smoke |
| CP020 historical startup compatibility | 828 PASS + 11 configured, 2 bad dumps excluded, 839/839 eligible; not a full gameplay certification |

No ROM-specific fixes or ROM alterations. No new bad-dump exclusions. See [COMPATIBILITY.md](COMPATIBILITY.md) for the complete historical survey and [manual](docs/MANUAL.md) for details.

## Important limitations

- States and TAS use bounded input journals, reconstructed from power-on, not arbitrary instant memory dumps. Long sessions take longer to restore and are capped at 216,000 calls. External original firmware or Kid Vid/tape operations and enabled cheats are not replayable; reset with supported media and cheats off. Rewind is silent, is disabled while recording AVI, and retains at most 600 calls within the estimated snapshot budget.
- Speed changes resample audio without pitch correction. AVI is uncompressed and limited by writer size and I/O. Physical sound output, controllers, optical calibration, original Kid Vid capture playback, and Windows/macOS desktop are unverified.
- New SDL mapping defaults and configuration files do not automatically migrate old wxWidgets bindings. Back up old data. Automatic region is based on filenames and can be overridden. Game-specific cheat formats from SMS do not apply.
- The 100% result is title/initial-screen/diagnostic-equivalent startup compatibility for eligible supplied ROM images; not 100% gameplay compatibility. Berenstain Bears authentic tape control data remains missing.

## Build

```sh
sudo apt install build-essential cmake libsdl2-2.0-0 libgtk-3-0 libarchive-dev zlib1g-dev python3
./scripts/build_emulator.sh
./build/emulator/Cipher2600
```

Source-only package. No ROM, firmware, capture, executable, release automation or private test result bundles in the project. MIT notices for reused desktop components are retained; original Cipher2600 source remains source-available.
