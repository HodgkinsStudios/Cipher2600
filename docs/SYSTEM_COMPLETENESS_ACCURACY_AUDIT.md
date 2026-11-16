# Cipher2600 — System Completeness & Accuracy Audit

**HodgkinsStudios · Atari 2600 / VCS emulator**  
**Project version:** 0.1.0 · **Checkpoint:** CP05 (release-preparation review of authoritative CP04)  
**Audit date:** 15 November 2026 · **Target:** C++17, Ubuntu Linux, Code::Blocks, wxWidgets/SDL2  
**Assessment:** Experimental alpha; **not hardware-accuracy-certified or ready for an unrestricted compatibility claim**

---

> **CP06 publication addendum (15 November 2026):** This is the source-backed **CP05 completeness audit**, retained as historical evidence rather than rewritten as a new hardware certification. CP06 added GitHub-facing documentation, branding and optional Linux desktop-install assets; the existing core and frontend hardware implementation remains unchanged. A fresh core build and the three focused CTest regressions passed at CP06, as did the synthetic A/V probe and a small C11 consumer of the C ABI. The core-only CMake install was staged successfully. The full wxWidgets/SDL2 executable is still **unverified** here. No new mapper-playability or hardware waveform coverage is implied.

## Executive summary

Cipher2600 has a substantial functional emulation foundation: a standalone 6507/RIOT/TIA/cartridge core, a C ABI, an original minimal desktop frontend, joystick/gamepad mapping, and a CMake/Code::Blocks build. Its most consequential gaps are in **clock-accurate TIA rendering, audio waveform fidelity, CPU/bus timing, RIOT edge cases, cartridge-specific behavior, and end-to-end GUI verification**. A ROM reaching six frames is a useful startup signal, but it is **not proof of title compatibility**.

**v0.1 release position:** Suitable for a clearly labeled **experimental source alpha** following owner review. **Do not advertise a verified Ubuntu desktop executable or a game-playability percentage:** GUI compile/interactive testing could not be completed in this audit environment. No core hardware logic was modified in this cleanup/audit pass.

### Evidence summary

| Assessment | Fresh CP05 result | Interpretation |
|---|---|---|
| GNU C++17 shared core | **PASS** | Built on Linux x86_64, GCC 14.2.0 |
| GNU C++17 static core | **PASS** | Built on Linux x86_64 |
| Existing controller/RIOT CTest suite | **3/3 PASS** | Regression-level, not system-wide accuracy |
| CTest with UndefinedBehaviorSanitizer | **3/3 PASS** | No UBSan failures in this limited exercised set |
| Synthetic video geometry | **PASS** | 16,160 playfield pixels, 0 mismatches against the synthetic program's expected pattern |
| Synthetic audio generation/mix | **PASS** | 31,400 Hz, 1,572 samples, max two-channel mix deviation 0 |
| User-supplied ROM archive: six-frame startup probe | **840/842 progressed** | Six frames each, not independent gameplay/video/audio certification |
| Native wxWidgets/SDL2 frontend | **NOT VERIFIED** | Development headers/tools unavailable; executable not compiled or interactively launched |
| Hardware/Stella synchronized reference tests | **NOT PERFORMED** | No objective frame-by-frame/audio-waveform error rates obtained |
| Windows/macOS | **NOT VERIFIED** | No platform builds or runtime checks |

**ROM sweep exceptions:** one `Kid Vid Voice Module` audio-tapes archive contained an item beyond the 512 KiB ROM-input limit; one `Pursuit of the Pink Panther` prototype image was 8,195 bytes and rejected by the mapper/size validator. These are **not demonstrated runtime crashes**. The sweep consumed a private, user-provided No-Intro Atari 2600 archive with 842 nested 7z entries. The checkpoint **does not contain any ROMs, cassette recordings, or game assets**. The 840 progressing entries include demos, prototypes, and revisions; they are not 840 individually certified commercial games. No scoring or comparative speed claims are derived from the 10.33-second batch execution time.

## System-by-system completeness matrix

**Status legend:** *Functional* means an implemented code path with at least limited evidence; *Partial* means known approximations/omissions; *Unverified* means the code exists but independent evidence is insufficient. No percentages are assigned, because independent hardware-validation coverage is incomplete.

| Subsystem | Implemented capabilities observed in CP04 source | Status | Accuracy / completeness limitations |
|---|---|---|---|
| **6507 / NMOS 6502** | Opcode dispatch table; documented and many unofficial instructions; decimal ADC/SBC; page crossing, branches, indexed dummy reads, RMW double writes, BRK/stack logic | **Functional, timing partial** | No independent 256-opcode pass matrix, decimal/illegal-opcode conformance suite or cycle-by-cycle bus-trace comparison. Some instructions may perform a different number/order of effective bus accesses than genuine hardware. |
| **Memory and bus** | 13-bit external address decoding, TIA/RIOT/cart routing, per-access timing, WSYNC stalls on CPU reads, trace infrastructure | **Partial** | CPU/TIA synchronization is an evolving approximation; access-count corrections occur after instructions and are not proof of correct bus phase/timing. |
| **RIOT 6532** | 128-byte RAM; joystick/console switch I/O and direction registers; TIM1T/TIM8T/TIM64T/T1024T style timing; PA7 edge handling | **Functional, partial** | SWCHA/controller regressions pass. Timer wrap, prescaler, PA7 edge and electrical behavior need a broader known-good hardware trace suite. |
| **TIA beam and video** | 160×192 ARGB framebuffer; NTSC/PAL frame-line settings; VSYNC/VBLANK/WSYNC/RSYNC; PF0/PF1/PF2; players, missiles and ball; basic NUSIZ, reflection, HMOVE/HMCLR, priority, collision latches | **Partial — highest accuracy risk** | Sprite/reset positioning, HMOVE blank/timing, NUSIZ copy timing, collision timing/edges, scanline/frame boundaries and mid-line register writes are not clock-domain certified. The source explicitly labels some computations geometric approximations and uses a fallback visible-area crop. |
| **TIA colors** | Approximate NTSC/PAL palettes plus optional caller-supplied 128-color reference palette | **Partial** | Default HSV-generated colors are not measured NTSC/PAL signal-decoder output; reference palette comparison was not run here. |
| **TIA audio** | Two AUDC/AUDF/AUDV channels, polynomial/noise/dividers, mono signed-16 PCM at 31.4 kHz; frontend SDL conversion to host audio | **Partial** | Synthetic PCM generation works; no chip-waveform/oscilloscope or actual sound-device comparison, mixing/pitch/distortion timing validation, or PAL/NTSC tone-reference suite. |
| **Cartridge hardware** | Size/signature autodetection and bankswitch implementations for traditional ROM/RAM families; DPC and Supercharger paths | **Functional coverage, hardware partial** | Unusual boards and coprocessors unimplemented; autodetection can choose a wrong mapper. Hotspot side effects, bank/RAM behavior and persistence need mapper-specific test suites. |
| **DPC hardware and music** | Data fetchers, random register and music-sample contribution | **Experimental** | Independent oscillator/music timing and audio levels not reference-verified; potential duplicate DPC mixer contribution in `Tia::clockAudio` should be reviewed before making fidelity claims. |
| **Supercharger** | Cassette headers, multiload servicing, 6 KiB RAM mapping, optional externally supplied firmware/PCM tape input | **Experimental** | Fast-start assistance is not authentic cassette loading. Full BIOS-mediated playback/demodulation and tape timing are unverified. No firmware bundled. |
| **Controls** | Two joystick ports, console switches, keyboard alongside SDL controllers, Xbox D-pad/stick and raw joysticks, hotplug, remapping | **Functional, physical hardware unverified** | Three synthetic/logic regressions pass; physical USB/Xbox devices and simultaneous gameplay input were not tested on a desktop here. Paddle charge is a bounded approximation. |
| **Frontend** | Original File → Load 2600 ROM / Reset / Quit; Config → Controller; wxWidgets display, SDL audio, frame pacer | **Source-present, unverified binary** | Cannot claim a successful GUI compile/launch, native ROM dialog, audiovisual playback, or regular-speed operation without a wxWidgets/SDL2-enabled runtime. |
| **ROM containers** | Raw `.a26`, `.bin`, `.rom`, `.2600`; wxWidgets ZIP; optional libarchive 7z | **Source-present, partially verified** | Archive/GUI file picker untested here; core ROM loading was exercised via memory C ABI. Unusual cartridge sizes/formats require explicit support. |
| **Public core API** | Stable-looking C ABI v1 with opaque handle, ROM load, video/audio, inputs and experimental tape functions | **Functional, compatibility unverified** | API has no independent ABI-stability or consumer integration suite; SONAME 2 is not the application version 0.1.0. |
| **Distribution/portability** | CMake, Makefile, Code::Blocks; optional static library; modular shared core | **Linux core verified only** | Ubuntu native desktop, install relocatability, Windows and macOS remain unverified. |

### Mapper coverage (implemented code paths, not certified game support)

The `Cartridge::Mapper` enumeration and load/bank-switch paths include **2K, 4K, F8, F6, F4, FE, E0, 3F, 3E, E7, F0, FA, FA2, F8SC, F6SC, F4SC, EF, EFSC, CV, UA, 0840, DPC and Supercharger**. These are **23 nontrivial named mapping selections** (excluding `None` and `Unknown`). Presence in the enum and successful basic loading **must not** be interpreted as a 23/23 mapper hardware-validation pass. Supercharger, DPC, cartridge RAM and auto-detection need dedicated validation.

## Highest-priority findings

| Priority | Finding | Evidence / recommended verification |
|---|---|---|
| **P0 — release gate** | Native GUI build and real-device behavior unverified | Install wxWidgets/SDL2 development packages on Ubuntu; build `./scripts/build_emulator.sh`; launch and test ROM picker, reset, quit, controller dialog, keyboard, hotplug, audio, FPS and window behavior. |
| **P1 — accuracy** | TIA beam/object timing and rendering are approximate | Compare clock-aligned test patterns, HMOVE/RESP/NUSIZ/GRP/VDEL/collision cases, VSYNC/VBLANK edge placement and scanline output with known-good independent traces. Source: `core/src/Tia.cpp`. |
| **P1 — accuracy** | CPU and RIOT timing are not systematically proven | Run 6502 opcode/decimal/unofficial-opcode tests, per-cycle bus-trace comparisons, WSYNC RDY tests, RIOT prescaler and PA7 edge tests. Source: `core/src/Cpu6507.cpp`, `core/src/Hardware.cpp`. |
| **P1 — audio** | Chip waveform fidelity has not been measured | Capture AUDC 0–15, all AUDF dividers, both channels and PAL/NTSC; align reference waveforms. Review the repeated DPC mix expression in `Tia::clockAudio`. |
| **P1 — cartridge** | Bankswitch/mapper autodetect not certified | Mapper-specific hotspot, RAM, DPC and Supercharger tests using legal standalone public test images or independently authored tests. |
| **P2 — input** | Paddle analog timing and physical controls need validation | RC charge/discharge/paddle paddle-button tests; gamepad device change and simultaneous players on actual host devices. |
| **P2 — packaging** | Source alpha is not equivalent to a binary release | Confirm loader support with installed libarchive, run from a clean install prefix, check `libCipher2600_Core.so` runpath and third-party licensing. |

**Out-of-scope by design, not bugs:** the restored CP04 frontend deliberately has no speed submenu, save states, rewind, fast-forward, TAS, cheat interface, fullscreen menu, recording or screenshot feature set. Their absence must not be used as an accuracy/completeness failure for this v0.1 branch.

## Audit methodology and reproduction

1. **Authoritative source:** [CP04 full-source archive in the CP04 Google Drive folder](https://drive.google.com/drive/folders/1MYNi-74pk7PUGfWulFJ5elRRg-fHeOkN), SHA-256 `6e58f4c0350cb8367738ce6b81c3e88534f15715842ef93cb8311ab66224cb13`, 72,614 bytes. CP05 contains no core-hardware or frontend behavioral changes.
2. **Fresh Linux core test:** `./scripts/build_ubuntu.sh --core-only` and `ctest --test-dir build/core --output-on-failure` — 3/3 PASS; shared/static core built. Also built the tests against GCC UndefinedBehaviorSanitizer — 3/3 PASS.
3. **Synthetic A/V:** compiled `ci/audio_video_probe.cpp` against the shared core and ran it in a private verification folder. Its own checker validated playfield geometry, constant sample rate, channel outputs and mixing. **No hardware waveform comparison.**
4. **User-supplied ROM sweep:** loaded each of the 842 nested archive entries into memory (without persisting or redistributing ROM files), requested six frames, checked nonzero frame-cycle returns and CPU jam state. 840 progressed; two format/size exceptions described above. No automated visual correctness, sound fidelity, controller/gameplay or title-completion criteria were evaluated.
5. **Static source inspection:** reviewed `core/src/{Cpu6507,Hardware,Tia,CAPI}.cpp`, public headers, the original `frontend/src` UI/input/ROM loader code, CMake targets, build helpers and CP04 historical notes. Results here are engineering assessments, not independently measured accuracy.
6. **Missing test environment:** no `wx-config`, `sdl2-config`, wxWidgets development headers or SDL2 development headers were available here. Source review cannot substitute for a full frontend build or actual launch. No emulator hardware source fixes were attempted during release preparation.

## Required acceptance criteria before claiming a verified v0.1 desktop release

- [ ] Native Ubuntu GUI compiled with wxWidgets/SDL2 and launched successfully.
- [ ] Gameplay, video, real host audio and frame pacing examined interactively on a legal ROM/test ROM.
- [ ] Controller dialog, Save/Reset/Return behavior, two-player keyboard/gamepad coexistence and device hotplug tested on physical hardware.
- [ ] At least one legal, deterministic TIA/CPU/RIOT reference test suite evaluated and results published accurately.
- [ ] Cartridge mapper selection and ZIP/7z loading validated through the actual native file dialog.
- [ ] Licensing/redistribution terms and packaged shared-library dependencies reviewed by the project owner.

## Source provenance and cleanup policy

This review continues **CP04 only** (original frontend restored), not the unrelated CP14/v0.2 line. Retained original menu structure, original speed/pacer behavior, all input and SWCHA direction corrections, the C API, emulator hardware sources and Code::Blocks projects. Removed only stale CP04-only handoff/test-report narratives from the distributable source after preserving their substantive results in this audit and a separately archived CP05 continuation handoff. No historical source branches were merged, no commercial assets included, and no GitHub repository or release was modified.

**Assessment owner:** HodgkinsStudios · **Release label recommended:** *Cipher2600 0.1.0 — Experimental Alpha (Source Candidate)*.
