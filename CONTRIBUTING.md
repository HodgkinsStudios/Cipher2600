# Contributing to Cipher2600

Cipher2600 v0.1.0 is an **experimental, source-available alpha**. Your hardware-accuracy observations, small reproducible test programs and carefully scoped bug reports are welcome.

## Filing an issue

Use the GitHub issue templates for **bugs** or **game compatibility reports**. Include:

- Release/checkpoint, OS, compiler, wxWidgets and SDL2 versions, and build commands.
- Reproduction steps, expected result, actual result, and logs or screenshots you are permitted to share.
- For cartridge issues: region, reported mapper, and (when legally shareable) a cryptographic hash instead of the copyrighted ROM itself.
- Whether the issue reproduces with the original CP04-style minimal frontend or only with an experimental build.

## Source changes and pull requests

Discuss large architecture, license or accuracy design changes before starting. Preserve the standalone C++17 core and the original two-menu frontend for this release branch. Keep PRs small, describe the hardware reason for each behavioural change, and provide an independently reproducible regression test where feasible.

Run the core suite before submitting changes:

```bash
./scripts/build_ubuntu.sh --core-only
ctest --test-dir build/core --output-on-failure
```

If modifying the frontend, also build and manually validate it on a system with wxWidgets and SDL2 installed. **Do not copy code or proprietary test ROMs from Stella or any other emulator** without explicit rights and licensing review.

## Copyright and permission

The repository has not yet been assigned an open-source licence. Viewing code on GitHub does not grant broad modification or redistribution rights. Please obtain maintainer agreement on contribution terms before proposing substantial code contributions; see [Copyright](COPYRIGHT.md) and [Legal](docs/LEGAL.md).
