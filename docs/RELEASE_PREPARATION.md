# Cipher2600 — v0.3.0 release preparation

[Documentation index](README.md) · [Project README](../README.md)

**Release type:** experimental alpha, Linux source-only. Proposed Git tag `v0.3.0`. The owner authorized publication on December 13, 2026. The release workflow verifies both configurations before publishing an experimental prerelease.

## Verification gates

- Fresh Release desktop build, 38 automated tests; Debug core-only build, 35 automated tests. The two assertion-based input tests are explicitly built with assertions enabled in Release. Python 3 is necessary for the complete test inventory.
- Verify the core hashes in `verification/CORE_SHA256SUMS.txt`; historical CP020 startup statuses remain unchanged. The CP002 ROM comparison records remain applicable because the core source and freshly built shared-library binary match CP002.
- Install into a disposable prefix and run an SDL/X11 integration smoke; check no missing shared libraries. Do not ship ROMs, firmware, copyrighted audio tapes, generated user data, binaries or local build directories.
- Hardware-dependent tests and Ubuntu runner verification are not certified by local Debian virtual-display testing. See the manual and verification evidence.

## Publication procedure (only after owner authorization)

1. Review the clean public source candidate and update the remote main branch without replacing unrelated repository history. Exclude `docs/GOOGLE_DRIVE_RULE.md` and `docs/CONTINUATION_PROMPT.txt` (private checkpoint handoff files).
2. Push the verified source to main; the **Verify and package Cipher2600** workflow runs for VERSION or workflow changes, or can be manually dispatched. It verifies both build modes and expected test counts, then creates the source archive and SHA-256 manifest.
3. The publish job requires both successful verification and packaging, main branch and `VERSION` = `0.3.0`. It creates `v0.3.0` at the workflow commit, using the first section of `RELEASE_NOTES.md` and attaching the source ZIP and checksums. It refuses to replace an existing release or tag.
4. Verify the published tag, release metadata and archive checksums. The prior local preparation pass did not publish; publication status must be verified on GitHub.

The original source-available copyright and third-party MIT notices remain unchanged. A binary distribution is a separate task requiring dependency licence review.
