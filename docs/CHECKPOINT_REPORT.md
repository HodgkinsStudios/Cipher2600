# CP003 — Cipher2600 v0.3.0 release preparation

Parent: verified CP002 archive SHA-256 `e495888601027864f486bfcce7fea43f393eba00f3baa81bb4c51ae4972fa321`. December 13, 2026, America/Toronto.

## Changes and evidence
- No core or frontend runtime source changes. Core manifest verified; fresh shared-library binary identical to CP002. Preserved all ROM records and historical 839/839 startup rating.
- Strengthened two assertion-based input tests in Release CMake targets; both independently compiled and passed with assertions enabled. Clean Release build 38/38 and Debug core-only 35/35. After the test-only CMake adjustment the complete Release suite again passed 38/38; build.ninja confirms -UNDEBUG on both targets.
- Installed executable and shared library resolved correctly; X11 integration smoke passed (244 steps), generated files in requested home directory. AVI parsed with ffprobe.
- README status corrected, release notes, manual, compatibility, legal and release instructions updated. Added repository ignores, export exclusions and manual read-only Actions verification/source packaging workflow. No remote operations. Prior CP002 report preserved in verification directory.
- Separate public source archive excludes the two private handoff documents. No ROMs, firmware, generated media, binaries or build folders included.

A redundant new corpus run was stopped before completion because the fresh core binary matched CP002 exactly; CP002’s completed comparison remains the authoritative corpus evidence.

## Limits
Actual controllers, audio output, optical calibration, authentic cassette data, high-DPI and real GTK chooser interaction remain unverified. Code::Blocks IDE and Ubuntu GitHub runner were unavailable; local builds ran on Debian 13. No full game-play certification. See release preparation and measured logs.
