# Cipher2600 — Verification evidence

[Documentation index](../README.md) · [Hardware accuracy](../ACCURACY.md)

The historical verification collection contains 842 nested 7z archives: 841 cartridge payloads plus the Kid Vid audio-tape archive (not a cartridge). Each cartridge payload SHA-256 matches the corresponding entry in the historical CP020 compatibility register. Both separately linked core builds were exercised using `tools/ui_regression_probe.cpp` with 120 neutral-input step calls per loadable cartridge, or until jam/stop; regional filename detection and automatic mapper. No cartridge output files are bundled. Comparison of the sorted TSVs is byte-for-byte identical: 840 loaded, 1 existing rejected bad dump, 1 non-cartridge archive error, zero changed outcomes. Each TSV contains: archive name, member name, bytes, CRC32, region (0 NTSC/1 PAL/2 SECAM), mapper, calls, total cycles, VSYNC count, video height, final framebuffer FNV hash, jam flag, PC, PCM sample count, PCM FNV hash and a trace FNV hash of cycles/VSYNC/PC. Error rows end in an error description. This is a regression comparison, not a new title-screen visual survey. No private ROMs or media are included.

Build/test output is provided for both versions. The v0.3 tests include real SDL dummy-driver rendering/audio and an expanded desktop action smoke, plus theme, min-size screens, migration and settings persistence. A separate Xvfb X11 rendering pass completed in both explicit themes.

## CP003 release verification

Fresh Debian 13/GCC 14.2 Release desktop build and Debug core-only build completed (38/38 and 35/35). The fresh Release shared-library SHA-256 is identical to CP002 (`d9a624f856afa5e40cc71ce6b2035fb5933739a006258e63a2c61ed79bcce3dd`). The CP002 core ROM comparison therefore remains relevant; it is not a fresh CP003 visual survey. The assertion-based input tests were independently compiled with `-O3 -DNDEBUG -UNDEBUG` and passed. Installed X11 smoke passed (244 steps); the recorded AVI was independently parsed as raw 160×215 video and mono 31,400 Hz PCM. Local workflow YAML parsed successfully, but GitHub runner execution is pending owner approval. See the CP003 logs and release preparation document.

The final Release CMake rebuild included `-UNDEBUG` on both input targets and passed 38/38. A redundant full corpus rerun was stopped before completion; the verified identical shared-library binary and prior CP002 comparison are the release regression evidence.
