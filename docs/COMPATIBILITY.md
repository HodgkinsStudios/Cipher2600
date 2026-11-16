# Compatibility and known limitations

**Cipher2600 v0.1.0 · Experimental alpha · Updated for GitHub preparation (15 November 2026)**

Cipher2600 emulates a useful subset of Atari 2600 hardware but is **not an accuracy-certified emulator**. The 6507/RIOT/TIA core, controllers and cartridge handling are implemented to varying degrees; compatibility with a particular cartridge, region or peripheral has **not** been established solely because a ROM image can be loaded.

## What has actually been tested

- **CP06:** Linux shared/static core builds; **3/3** focused RIOT/controller CTest regressions passed.
- **CP05:** Independent synthetic framebuffer/audio probes passed; a private mixed-format archive survey advanced **840/842** entries for **six frames**, with two file-format/size exceptions.
- **Not verified:** Fully compiled/running native wxWidgets/SDL2 GUI, real controller hotplug/audio/video, per-game playability, cycle-level TIA/RIOT/CPU accuracy and Windows/macOS builds.

**Do not convert 840/842 into a compatibility percentage.** The archive included demos/prototypes/revisions, and progression did not check correct graphics, audio, gameplay, menus, crashes after six frames, or game completion.

## Main limitations

| Area | Current limitation |
|---|---|
| 6507 CPU and bus | No exhaustive official/unofficial opcode and cycle-by-cycle bus-trace conformance suite |
| RIOT 6532 | Timer prescalers and PA7 edge/electrical cases not broadly validated |
| TIA video | Timing, HMOVE, sprite/playfield/collision positioning and palette fidelity incomplete |
| TIA audio | Synthesised PCM is functional, but original chip waveform accuracy not established |
| Bank switching | Traditional mapper code paths exist; automatic mapper selection and obscure boards need tests |
| DPC / Supercharger | Experimental rather than fully authenticated hardware/tape emulation |
| Paddles | Analog timing and all hardware control arrangements are not certified |
| Desktop | Native GUI and device interactions require target-host validation |

**Out of scope by design:** the restored original v0.1 frontend has no save-state, rewind, TAS, recording or extended-speed features. Their absence is intentional and is not a regression in the emulation core.

The detailed [System Completeness and Accuracy Audit](SYSTEM_COMPLETENESS_ACCURACY_AUDIT.md) records subsystem capabilities, testing methodology and recommended next investigations. ROMs, firmware, proprietary game files and reference emulators are not bundled.
