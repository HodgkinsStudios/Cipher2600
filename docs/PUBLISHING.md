# GitHub publishing guide — Cipher2600 v0.1.0

This source tree is **prepared for GitHub** but not pushed or tagged by this preparation pass. The authoritative file package should be reviewed before any public action. Preserve the CP04 → CP05 → CP06 lineage; do not merge the separate CP05 bus-accuracy or CP14/v0.2 branches into this release without a deliberate development decision.

## Release prerequisites

- [ ] **Licensing decision:** The owner must select and publish explicit code reuse terms, or intentionally release the repository under [all-rights-reserved source visibility](../COPYRIGHT.md). Do not invent an open-source licence or imply fork/redistribution permissions.
- [ ] **Native desktop build:** On Ubuntu, run `./scripts/build_emulator.sh`; verify the executable and shared core can be launched from the intended install/package location.
- [ ] **Manual usage:** Load a legally obtained test ROM; verify video/audio, reset, controller dialog, key remaps, real USB gamepad/hotplug and frame pacing.
- [ ] **Check other platforms before claiming support:** macOS and Windows have not been validated for this release.
- [ ] **README and docs:** Keep limitations prominent. The 840/842 six-frame progression survey is not a game-compatibility claim.
- [ ] **Assets/legal:** Confirm branding and trademark use; never commit commercial ROMs, third-party proprietary material, or private research datasets.
- [ ] **CI:** Confirm all GitHub Actions jobs pass on the target branch. CI's GUI startup smoke check does not replace manual interactive testing.

## Suggested GitHub repository settings

**Name:** `Cipher2600`  
**Description:** `Experimental C++17 Atari 2600 emulator for Linux with a standalone core and minimal wxWidgets/SDL2 frontend.`  
**Topics:** `atari-2600`, `emulator`, `cpp17`, `linux`, `wxwidgets`, `sdl2`, `retrocomputing`  
**Default branch:** `main`

Enable Issues and, if desired, Discussions. Repo-specific GitHub Actions badges and release URLs should be added only after the real repository URL is known; do not include guessed owner or repository links.

## Publish the source to a new repository

Create an **empty** repository in your GitHub account, without adding a separate README or licence. From the extracted project root:

```bash
git init
git branch -M main
git add .
git status --short
git commit -m "Prepare Cipher2600 v0.1.0 experimental alpha"
git remote add origin <YOUR_GITHUB_REPOSITORY_URL>
git push -u origin main
```

Review `git status --short` **before committing** to ensure `build/`, ROMs and private checkpoint files are absent. If the repository already exists, inspect its history and use a normal branch/PR instead of force-pushing or replacing its contents.

## Publish v0.1.0 as a normal GitHub release

```bash
git tag -a v0.1.0 -m "Cipher2600 v0.1.0 experimental alpha"
git push origin v0.1.0
```

On GitHub choose **Releases → Draft a new release**, select `v0.1.0`, use **Cipher2600 v0.1.0 — Experimental Alpha** as the title and adapt [RELEASE_NOTES.md](RELEASE_NOTES.md). Leave **Pre-release** unchecked as requested by the project owner. The software must still be described as an **experimental alpha**, not a fully validated or production-stable emulator. Attach **source** archives only unless native packaged binaries have been independently built and tested. GitHub automatically provides source ZIP/TAR downloads from tags.

## Handoff / checkpoint provenance

The full GitHub-preparation checkpoint is separately backed up to the Cipher2600 Google Drive root with SHA-256, test logs and handoff. Drive checkpoint content is **not** part of the public repository. Each future development pass gets a new timestamped folder, with individual archive pieces ≤50 MB and documented reassembly if splitting is needed.
