# Building and installing Cipher2600 v0.1.0

**Primary platform:** Ubuntu Linux / C++17 / Code::Blocks. Cipher2600 uses a reusable core library and a separate wxWidgets/SDL2 desktop frontend. Commercial ROMs and firmware are **never** distributed with the project.

> [!NOTE]
> The Linux shared/static core is verified by automated tests. The complete native frontend still requires compilation and real-device testing on a machine with the proper development dependencies. The scripts below describe the intended build workflow, not a claim that every system configuration has been certified.

## Dependencies

Install the compiler, CMake, wxWidgets 3.x, SDL2 and (optionally) libarchive:

```bash
sudo apt update
sudo apt install build-essential cmake libwxgtk3.2-dev libsdl2-dev libarchive-dev
```

CMake **3.16+** is required. The shared core builds on its own without wxWidgets or SDL2. Without libarchive, `.7z` ROM files cannot be opened through the frontend; ZIP loading uses wxWidgets support.

To check the desktop development tools:

```bash
wx-config --version
sdl2-config --version
cmake --version
```

## Emulator-only build (end users)

From the project root (if your archive extractor removed the shell scripts’ executable bit, first run `chmod +x scripts/*.sh`):

```bash
./scripts/build_emulator.sh
./build/emulator/Cipher2600
```

This script generates only **Cipher2600** and the necessary shared library **libCipher2600_Core.so**, disables regression executables and the optional static core, and writes results under `build/emulator/`.

Optional script configuration: `CIPHER2600_EMULATOR_BUILD_DIR` sets the build directory; `CIPHER2600_JOBS` sets parallel compilation jobs.

## Full developer build

```bash
./scripts/build_ubuntu.sh
ctest --test-dir build/frontend --output-on-failure
./build/frontend/Cipher2600
```

The developer build includes the frontend, shared/static core and three focused CTest regressions. The independent synthetic A/V probe in `ci/audio_video_probe.cpp` is built only when explicitly requested by CI or the developer.

### Core-only build and tests

```bash
./scripts/build_ubuntu.sh --core-only
ctest --test-dir build/core --output-on-failure
```

Core-only mode does **not** need wxWidgets or SDL2 and is useful for accuracy development and CI.

## Direct CMake commands

```bash
cmake -S . -B build/manual -DCMAKE_BUILD_TYPE=Release \
  -DCIPHER2600_BUILD_FRONTEND=ON \
  -DCIPHER2600_BUILD_STATIC_CORE=OFF \
  -DBUILD_TESTING=OFF
cmake --build build/manual --target Cipher2600 --parallel 2
./build/manual/Cipher2600
```

To compile only the library, use `-DCIPHER2600_BUILD_FRONTEND=OFF`. Set `BUILD_TESTING=ON` to include the regressions and `CIPHER2600_BUILD_STATIC_CORE=ON` to also produce the static core library.

## Optional Linux desktop install

Once the native executable has been built and tested:

```bash
cmake --install build/manual --prefix "$HOME/.local"
```

The install includes the executable, core library, API headers, desktop-entry file and PNG icons in the standard Linux user prefix. The launcher appears as **Cipher2600** on desktop environments that scan local XDG desktop entries. In some distributions you may need to refresh desktop caches or log out/in. Verify the installed executable can resolve `libCipher2600_Core.so` in your actual prefix; no runtime packaging was independently certified by this source preparation pass.

The README badge is at `assets/branding/Cipher2600_Badge.png`. Installer icons (128/256/512 PNG) are under `assets/icons/`. Desktop icons are installed only when `CIPHER2600_BUILD_FRONTEND=ON` and the target is Linux/Unix (not macOS).

## Code::Blocks

Open `codeblocks/Cipher2600.workspace`. The **Core** and **Frontend** projects delegate to root build targets. To build only the production emulator rather than developer targets, use `./scripts/build_emulator.sh` in a terminal.

## Troubleshooting

| Problem | Check |
|---|---|
| `wx-config` not found | Install wxWidgets development package (`libwxgtk3.2-dev` on Ubuntu 24.04) |
| `sdl2-config` not found | Install `libsdl2-dev` |
| Build cannot find libarchive | 7z support is optional; install `libarchive-dev` if desired |
| `libCipher2600_Core.so` missing at runtime | Verify build/install layout and executable RPATH, or test `ldd` on the executable |
| Emulator starts but loads no game | Select a supported legal cartridge image and check size/mapper limitations |
| Controller/audio problem | Check SDL2 device availability and [user guide](USER_GUIDE.md); physical-device verification remains pending |

Windows and macOS builds have **not** been validated for this release, despite the C++17/CMake architecture.
