#!/usr/bin/env bash
# Cipher2600 v0.1.0: desktop emulator + required shared core ONLY.
# No CI tests, synthetic probes, or optional static-core library are built.
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
build_dir="${CIPHER2600_EMULATOR_BUILD_DIR:-$root/build/emulator}"

for tool in cmake c++ wx-config sdl2-config; do
  if ! command -v "$tool" >/dev/null 2>&1; then
    printf 'Required build tool not found: %s\n' "$tool" >&2
    printf 'Ubuntu dependencies: sudo apt install build-essential cmake libwxgtk3.2-dev libsdl2-dev libarchive-dev\n' >&2
    exit 1
  fi
done

cmake -S "$root" -B "$build_dir" \
  -DCMAKE_BUILD_TYPE=Release \
  -DCIPHER2600_BUILD_FRONTEND=ON \
  -DCIPHER2600_BUILD_STATIC_CORE=OFF \
  -DBUILD_TESTING=OFF
cmake --build "$build_dir" --target Cipher2600 --parallel "${CIPHER2600_JOBS:-2}"
printf 'Emulator: %s/Cipher2600\nCore shared library: %s/libCipher2600_Core.so\n' "$build_dir" "$build_dir"
