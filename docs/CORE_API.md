# Cipher2600 core — C ABI v1

**Project version:** 0.1.0 · **Core ABI:** 1 · **Public header:** `core/include/Cipher2600/CAPI.h`

The core is a standalone C++17 library exposing a C-compatible entry point. It does not require the wxWidgets or SDL2 desktop frontend. The library supports an opaque emulator handle, in-memory cartridge loading, inputs, framebuffer access and signed 16-bit mono audio.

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
| `cipher2600_set_pal()` | Select PAL/NTSC television standard |
| `cipher2600_step_frame()` | Advance one frame and return executed CPU cycles; returns zero on paused/invalid/jammed handles |
| `cipher2600_framebuffer()` | Borrow a 160×192 `0xAARRGGBB` pixel pointer |
| `cipher2600_audio_pending()` / `cipher2600_read_audio()` | Drain 31,400-Hz mono signed-16 PCM |
| `cipher2600_cpu_jammed()` | Query a CPU jam condition |

**Ownership:** The framebuffer is borrowed; never free it. The pixel pointer remains valid for the lifetime of the handle, but pixel contents change as frames are stepped. Audio FIFO read operations drain samples. Each handle is **not thread-safe**: access a given handle from one owning host thread.

**Experimental extensions:** Supercharger firmware, tape PCM and multi-load APIs are exported but not authentic cassette-loading certifications. See the public C header for their exact contracts, parameter ranges and mapper IDs. The shared library SONAME is distinct from the emulator's marketing version **0.1.0**.
