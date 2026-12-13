# CP002 — Cipher2600 v0.3.0 frontend overhaul

Date: 2026-12-13, America/Toronto. Parent: CP001 original source baseline. The proposed eight stages were consolidated into CP001 (original) and CP002 (implementation and verification). No GitHub changes.

## Implementation
- Adapted the actual CipherNES DesktopStyle theme definitions, optional Cairo glyph texture cache, text casing and software-rendering fallback; preserves Linux SDL2 runtime and GTK3 native chooser.
- Compact six-menu navigation, F4 keyboard menu access, recent ROMs, contextual disabled commands, selected/check indicators, light/dark/system appearance, optional status bar and persistent dimensions.
- Seven preferences sections; mapper/TV restart confirmation; port tabs, staged controller types/connection and remaps, current shortcut screen; themed About, cheats, text and notifications. Existing F10 recording remains intact.
- Shared home-directory data path for host and input config. Existing state/flash/movie formats retained, one-time legacy absolute XDG migration copies missing regular files without deleting source or overwriting destination. AVI originals stay in Videos; optional external copy preserves legacy output feature. Explicit preview/debug paths are caller-specified diagnostic outputs, not normal emulator storage.
- Version 0.3.0, updated manual/README, previous release notes kept, C ABI v1 and shared-library SONAME 3 retained. Code::Blocks workspace still delegates to Make/CMake; IDE itself unavailable.

## Measured verification
- Baseline Release CMake build and CTest: 37/37 PASS.
- v0.3 Release CMake build and CTest: 38/38 PASS, including desktop integration with save/load, rewind, AVI, PNG, TAS, fullscreen; expanded navigation, staged bindings, cancellation and appearance actions; new migration/theme/views test.
- Core source tree compared byte-for-byte identical to original. See `verification/CORE_SHA256SUMS.txt`.
- 841 cartridge payload hashes independently recalculated and match historical register. 842 nested archives examined; Kid Vid tape archive is not a ROM. 840 cartridge loads and one existing rejected dump. 120-step core comparison identical for all 841 cartridge entries. No startup status reclassification. Historical startup compatibility remains 839/839 eligible, 828 automatic + 11 configured.
- Xvfb/X11 capture run passed for two explicit themes, minimum 900×650 windows, idle, preferences, mapper page, controller tabs, About and shortcuts. Screenshots in `assets/screenshots` are actual application output.

## Remaining verification and limitations
- Not a full gameplay or hardware accuracy certification; real gamepads, audio hardware, optical light-gun calibration, physical paddle/driving/keypad peripherals, real GTK chooser interaction and high-DPI desktop behavior require user hardware. No real Kid Vid cassette playback or Supercharger hardware validation was performed in this UI pass.
- Manual user visual acceptance is still needed. The visual redesign follows the reference style but is not pixel-identical to all NES screens; Atari-specific controls intentionally differ. F4 was selected instead of F10 to avoid conflicting with existing recording shortcut. Legacy AVI external location is now an export copy rather than original output location. Code::Blocks IDE not installed; its Make/CMake delegation preserved and CMake tested. No release publication attempted.
