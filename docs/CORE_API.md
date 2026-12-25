# Cipher2600 — Core API — C ABI v1

[Documentation index](README.md) · [Project README](../README.md)

**Project version:** 0.3.0 · **Core ABI:** 1 · **Public header:** `core/include/Cipher2600/CAPI.h`

The core is a standalone C++17 library exposing a C-compatible entry point. It does not require the SDL2/GTK3 desktop frontend. The library supports an opaque emulator handle, in-memory cartridge loading, inputs, framebuffer access and signed 16-bit mono audio.

## Build the library

```bash
./scripts/build_ubuntu.sh --core-only
```

The developer configuration generates `build/core/libCipher2600_Core.so` and an optional static archive `build/core/libCipher2600_Core.a`. A separate emulator-only build is available via `scripts/build_emulator.sh`.

## Minimal consumer

```c
#include <stddef.h>
#include <stdint.h>
#include "Cipher2600/CAPI.h"

int main(void) {
    if (cipher2600_abi_version() != CIPHER2600_ABI_VERSION) return 1;

    Cipher2600_Handle *emu = cipher2600_create();
    if (!emu) return 2;

    /* Obtain the cartridge image legally, then load its bytes:
       cipher2600_load_rom(emu, bytes, byte_count, 0);
       cipher2600_step_frame(emu);
       const uint32_t *pixels = cipher2600_framebuffer(emu);
    */

    cipher2600_destroy(emu);
    return 0;
}
```

On Linux, for example, link to `-lCipher2600_Core` with your compiler and configure your runtime library search path appropriately. CMake installs export target files under `lib/cmake/Cipher2600` or the platform's `CMAKE_INSTALL_LIBDIR`, but this project **does not yet provide a complete `Cipher2600Config.cmake` package config**; do not assume `find_package(Cipher2600 CONFIG)` works without additional integration. The installed `Cipher2600CoreTargets.cmake` can be included by an advanced consumer if the installed location is known.

## Interface at a glance

| Function | Purpose |
|---|---|
| `cipher2600_abi_version()` | Returns the C ABI revision (currently `1`) |
| `cipher2600_create()` / `cipher2600_destroy()` | Own the emulator lifecycle |
| `cipher2600_load_rom()` | Load an image from memory; mapper `0` requests autodetection |
| `cipher2600_reset()` / `cipher2600_set_paused()` | Reset or pause the emulator |
| `cipher2600_set_inputs()` | Set two joystick ports and console switches |
| `cipher2600_set_paddles()` | Optional four-paddle analog positions and buttons |
| `cipher2600_set_keypad()` | Per-port 12-key row-major bit mask; -1 disconnects |
| `cipher2600_fa2_import_flash()` / `cipher2600_fa2_export_flash()` | Host-managed 256-byte FA2 flash image; completed writes retained across reset |
| `cipher2600_set_driving()` | Per-port 0–15 detent and fire; -1 disconnects; host supplies sequential detents |
| `cipher2600_set_pal()` / `cipher2600_set_television()` | Select NTSC (0), PAL (1), or SECAM (2); legacy PAL toggle retained |
| `cipher2600_step_frame()` | Advance until software VSYNC or a safety timebox; returns actual CPU cycles (zero when paused/invalid/already jammed) |
| `cipher2600_framebuffer()` | Borrow the legacy 160×192 `0xAARRGGBB` pixel pointer |
| `cipher2600_framebuffer_extended()` / `cipher2600_video_height()` | Last completed software-visible frame, 160 × 1–312 rows |
| `cipher2600_copy_persistence_frame()` | Optional previous/current frame blend into caller buffer; raw framebuffer untouched |
| `cipher2600_supercharger_firmware()` / `cipher2600_supercharger_clear_firmware()` | Install/remove user-supplied original 2048-byte accessory ROM; changes active cartridge startup mode |
| `cipher2600_supercharger_prepare_tape()` | Generate and mount selected physical decoded load (0-based) without resetting CPU |
| `cipher2600_kidvid_mount()` / `cipher2600_kidvid_eject()` | Experimental right-port decoded-control and voice transport |
| `cipher2600_kidvid_read_audio()` | Separate accessory voice FIFO, 31,400 Hz |
| `cipher2600_completed_frames()` | Genuine software VSYNC count, reset on ROM load or reset |
| `cipher2600_audio_pending()` / `cipher2600_read_audio()` | Drain 31,400-Hz mono signed-16 PCM |
| `cipher2600_cpu_jammed()` | Query a CPU jam condition |

**Ownership:** The framebuffer is borrowed; never free it. The pixel pointer remains valid for the lifetime of the handle, but pixel contents change as frames are stepped. The extended framebuffer is published at a VSYNC event, stays unchanged while the next frame is drawn, and is black with a nominal height before the first complete image. Query its height after each step. A watchdog return does not guarantee a new frame. The television-standard API does not reset the machine; reset after changing standards if starting a game anew. Audio FIFO read operations drain samples. The FIFO is bounded at `CIPHER2600_MAX_AUDIO_PENDING` (32,768 samples), and discards oldest data on overflow. A successful ROM load or reset clears queued audio. Drain after each step for normal operation. Each handle is **not thread-safe**: access a given handle from one owning host thread.

**Experimental extensions:** Original Supercharger firmware startup was verified for all 17 supplied images using generated FSK (not captured physical recordings). Synthetic two-load requests passed in both regional firmware revisions. Kid Vid requires external decoded digital-control data; no game-specific control sequences are bundled. See the public C header for their exact contracts, parameter ranges and mapper IDs. The shared library SONAME is distinct from the emulator's marketing version **0.3.0**.

**Cartridge additions:** X07 (25), SB (26), DF (27), DFSC (28), BF (29), BFSC (30); the earlier IDs are unchanged. The new boards have synthetic bank-selection tests but not original-hardware certification.

### CP006: experimental stereo Kid Vid capture input

`cipher2600_kidvid_mount_wav(handle, bytes, length, data_channel, low, high, invert)` accepts complete stereo RIFF PCM (8-bit unsigned or 16/24/32-bit signed integer, including PCM extensible WAV, 1–192000 Hz, up to 32 Mi frames). The selected channel is converted to digital levels with explicit signed-16-bit hysteresis thresholds (`low < high`); the other becomes separate voice PCM. Polarity may be inverted. The initial released input is held inside the hysteresis band until a threshold crossing. Channel selection and threshold calibration are caller-controlled; no game IDs, timing scripts or generated control packets are used. The existing decoded-level API is unchanged. Mono WAVs, invalid parameters, invalid chunks and unsupported encodings are rejected transactionally. This is a capture ingestion interface, not a validated analog Kid Vid circuit model or proof that any particular tape works.

### CP007: timestamped digital capture transport

`cipher2600_kidvid_mount_edges` accepts external, strictly increasing toggle timestamps (ticks strictly inside the recording duration), an explicit initial input level and tick rate, plus optional separately sampled signed-16-bit voice. It does not synthesize data. `cipher2600_kidvid_set_play` controls the physical PLAY latch independently from the RIOT motor request; `cipher2600_kidvid_play_enabled`, `cipher2600_kidvid_at_end`, and `cipher2600_kidvid_tick_rate` expose state. See CAPI.h for exact bounds. Successful mounts auto-arm PLAY to preserve older usage. Rewind resets position, not the externally chosen PLAY state. Voice and data share elapsed tape time, not a common sample rate. C++ consumers must rebuild; opaque C handles preserve the existing API.

### CP018: experimental light gun
`cipher2600_set_lightgun(handle, port, connected, x, y, trigger)` sets independent per-port XG-1 state, returning 1 for a valid call, 0 without changes for invalid arguments. `port=0/1`, connected and trigger=0/1, x=0..159 and y=0..311 or both -1 for off-screen. Connected light gun owns its port, with mounted Kid Vid still taking precedence on the right. Pin 1 reads active-high trigger, pin 6 active-low optical detector through TIA INPT4/5, including VBLANK's input latch. Nominal optical aperture, luminance threshold and pulse length are experimental; no game-specific logic, no framebuffer or presentation-palette dependence. Existing C input structures unchanged; rebuild C++ consumers against the enlarged InputState and Tia class layouts. The v0.3 desktop maps mouse coordinates through its current video rectangle.

---

# Headless Kid Vid capture probe

This optional diagnostic uses the existing C ABI to replay user-supplied measurements. It never generates game-specific packets and does not certify a title just because a frame appeared. No ROM, firmware, or recording is bundled. The physical comparator thresholds and original data track remain unverified; use authentic captures and a shared time origin.

## Build

```sh
cmake -S . -B build-probe -DCIPHER2600_BUILD_FRONTEND=OFF -DCIPHER2600_BUILD_KIDVID_PROBE=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-probe --target Cipher2600_KidVidProbe -j
```

The probe is also built when BUILD_TESTING is on. Its end-to-end test requires Python 3, and is skipped at CMake configuration if Python 3 is absent. The C++ parser regression does not require Python.

## Measured logic transitions plus synchronized voice

Convert the real logic analyzer capture to this explicit, integer-timestamp format (`C2600-KIDVID-EDGES 1`, exact header and keys, UTF-8 ASCII subset, LF or CRLF). A timestamp represents a toggle from the initial measured pin-4 level, not a fabricated packet. The example below is synthetic and is **not** a Kid Vid game recording:

```text
C2600-KIDVID-EDGES 1
tick_rate=1000000
duration_ticks=1000000
initial_high=1
edges:
100
20000
90000
```

`tick_rate` 1–10,000,000 Hz, `duration_ticks` positive, each edge strictly increasing and strictly within the recording duration. At most 4,194,304 transitions. Zero transitions means a constant measured level; no synthetic pulses are inserted. Voice must be mono PCM8/16/24/32 integer WAV (including PCM extensible), same time origin, 1–192,000 Hz, at most 33,554,432 samples. `-` means no voice. A mono archival voice recording is **not** a control track.

```sh
build-probe/Cipher2600_KidVidProbe edge game.a26 capture.txt voice.wav 600 NTSC --frame startup.ppm --voice played.wav > trace.tsv
```

## Two-channel audio capture

Select control channel 0 (left) or 1 (right); other channel is voice. Accepts stereo PCM8/16/24/32 integer WAV, including WAVE_FORMAT_EXTENSIBLE with PCM subtype. The top 16 bits of signed 24/32-bit samples become the existing signed-16 comparator and voice units; no automatic channel remapping, filtering or codec conversion. Non-PCM (including IEEE float) is rejected. Supply calibrated signed-16-bit low/high comparator thresholds and polarity 0 or 1; do not assume the example thresholds match the physical accessory.

```sh
build-probe/Cipher2600_KidVidProbe stereo game.a26 stereo.wav 0 -1000 1000 0 600 NTSC > trace.tsv
```

## Common options

- TV: NTSC, PAL, SECAM. 1–36,000 step calls, which may include watchdog timeboxes, not necessarily VSYNC frames.
- `--stop-at N --play-at M`: physical recorder events at zero-based call indices. Does not alter the game's electrical motor request. Mount arms PLAY by default.
- `--bank N`, `--mapper N`: explicit generic cartridge configuration, never selected by title.
- `--frame new.ppm`: final completed raw framebuffer, if one exists; `--voice new.wav`: separate voice samples in 31,400 Hz mono signed PCM16 WAV. Existing paths are rejected to avoid overwriting any inputs or prior evidence.
- `--inputs inputs.tsv`: optional full digital state changes at ascending zero-based call indices. The first line is `C2600-INPUTS 1`, then two decimal columns separated by one tab: call and a 15-bit state mask. Bits 0–4 left controller U/D/L/R/fire; 5–9 right controller U/D/L/R/fire; 10 select, 11 reset, 12 color, 13 left expert, 14 right expert. State persists until the next row; default color on, buttons released. This is generic external test input, not a built-in game script. This diagnostic does not yet accept paddle/keypad schedules (core already supports them).

Output columns: call, CPU cycles, actual completed VSYNC, tape ticks, capture tick rate, motor request, PLAY latch, end state, voice samples, nonzero voice samples, CPU jam. Exit 0 means the diagnostic executed without a detected jam (not a game PASS); exit 2 means configuration/I/O rejection; exit 3 means CPU jam. Review the actual title/gameplay, decoded data and voice separately. The native desktop remains unchanged; GUI dependencies are not available in this test environment.

CP016 desktop source now exposes the same external stereo/edge captures under Config → Kid Vid (experimental), with optional voice, PLAY/STOP, rewind, eject and status. The GUI uses the same trace/mono parser and core capture model as this probe. Headless CPU-driven tests exercise host mixing, but the native frontend has not been compiled or run here. These are capture replay interfaces, not authentic game data.

---

# Headless startup evidence recorder

`Cipher2600_StartupProbe` is a host-side diagnostic, not a game compatibility oracle. Build with CMake `-DCIPHER2600_BUILD_FRONTEND=OFF -DCIPHER2600_BUILD_STARTUP_PROBE=ON`; also built automatically when `BUILD_TESTING=ON`.

```sh
Cipher2600_StartupProbe private.a26 NTSC 736 new-output \
  --inputs inputs.txt --capture 599 --capture 667 --capture 735 --audio 1 --blend 50
```

A new output directory is required. Inputs and ROMs are never modified. No ROM/firmware bytes are copied into evidence. Region is NTSC, PAL or SECAM. Calls are 1–36000 step calls (not necessarily software VSYNC); capture indices are zero-based, unique, at most 256. Default capture is the final call. Optional `--mapper N` (0 auto), `--bank N` explicit start bank, `--firmware FILE --tape ORDINAL` selects original Supercharger mode after loading a Supercharger image. Original firmware must be separately supplied; the option is not a new original-firmware verification. No firmware means the existing decoded path. `--blend` 0–100 adds a separate presentation capture without replacing raw. `--audio 1` saves TIA audio; audio sample counts/nonzero/peak are recorded regardless. Kid Vid original data/voice playback uses the separate KidVidProbe, not this utility.

## Input file

Version line `C2600-STARTUP-INPUTS 1`. Then one row per change in increasing zero-based call order, ten whitespace-separated decimal fields: `call mask paddle0 paddle1 paddle2 paddle3 driving0 driving1 keypad0 keypad1`. Every row is a complete input state, retained until next row. Before first row neutral joystick and color mode. Mask bits 0–4 left joystick up/down/left/right/fire; bits 5–9 right joystick same order; 10 select, 11 reset, 12 color, 13 left expert, 14 right expert. Paddle -1 disconnected; 0–255 position, add 256 for fire. Driving -1 disconnected; 0–15 detent, add 16 for fire. Keypad -1 disconnected; 0–4095 row-major key mask. A port cannot contain competing controller types. Schedule maximum 1 MiB; malformed or ambiguous inputs rejected before output creation.

Example:

```text
C2600-STARTUP-INPUTS 1
0 4096 -1 -1 -1 -1 -1 -1 -1 -1
600 6144 -1 -1 -1 -1 -1 -1 -1 -1
608 4096 -1 -1 -1 -1 -1 -1 -1 -1
668 4112 -1 -1 -1 -1 -1 -1 -1 -1
676 4096 -1 -1 -1 -1 -1 -1 -1 -1
```

Example is neutral, reset pressed/released, fire pressed/released. Outputs `config.tsv`, `trace.tsv` per call, `inputs.txt` exact validated snapshot if supplied, `call-N-raw.ppm` on requested call if at least one software frame exists; optional `call-N-blend.ppm`, `audio.wav`. A frame may be repeated if no new VSYNC; inspect the VSYNC counter. Exit 0 means all requested calls completed, 2 invalid input/output/error, 3 jam or early stop. Exit 0, framebuffer hashes, audio and VSYNC are not startup compatibility verdicts. Review actual captures and known game behavior, test input/peripherals, record SHA-256 of private ROM separately in the compatibility register. Keep original ROMs and firmware out of source/evidence archives.

## Version 2: Booster Grip
Header `C2600-STARTUP-INPUTS 2` uses the same ten fields, followed by `booster0 booster1`: -1 disconnected, 0 connected/released, 1 pin 5, 2 pin 9, 3 both. A booster can coexist with the ordinary joystick mask, not paddles, keypad or driving on the same port. Physical button labels/observed game roles still need hardware confirmation. Version 1 remains unchanged.

## Version 3: experimental light gun
Header `C2600-STARTUP-INPUTS 3` uses the 12 version-2 fields, followed by `gun0_x gun0_y gun0_trigger gun1_x gun1_y gun1_trigger`. Each port uses `-2 -2 0` disconnected; `-1 -1 0/1` connected off-screen; otherwise x=0..159, y=0..311 in software-visible raster and trigger 0/1. No other controller on a gun's port. Both old versions remain unchanged. The optical model observes emitted beam color, not previous-frame pixels or a target coordinate in game RAM. Nominal aperture ±6 pixels, ±4 lines, pulse 24 color clocks, and brightness threshold are uncalibrated. Desktop mouse integration is available; physical calibration is unverified. For actual games use the left port as documented by Sentinel's manual.

## Hardware references

The former local accuracy report cited these hardware references; its historical test results are retained only in the prior checkpoint.

- [Atari VCS programming guide](https://www.atariage.com/2600/programming/2600_101/docs/stella.html) and [controller wiring notes](https://fileformats.org/code/firmware/a26/controllers/).
- [Andrew Towers, TIA Hardware Notes](https://retroisle.com/atari/vcs/Technical/Hardware/TIAnotes.php) and [TIA sound circuit analysis](https://github.com/jigo2600/jigo2600/blob/master/doc/TIA_Sound.md) — feedback/divider network referenced by `Tia.cpp` (formerly in LOCAL_ACCURACY_CONTINUATION.md).
- [DPC patent US4644495A](https://patents.google.com/patent/US4644495A/en), [FA2 reference](https://github.com/stella-emu/stella/blob/master/src/emucore/CartFA2.cxx) and [Supercharger cassette format](https://www.biglist.com/lists/stella/archives/199901/msg00062.html).

## v0.2 C++ host bridge

`Core(const Core&)` creates an independent copy with the memory bus rebound to the new components. Copy assignment is disabled. `setAudioMask(mask)` changes PCM channel presentation (bits 0/1); `writeRiotRam(address,value)` only accepts physical RIOT RAM addresses $80–$FF and has no CPU bus side effects. These are C++ additions for the desktop, not changes to C ABI v1. The shared library SONAME is 3; relink C++ consumers.
