#!/usr/bin/env bash
# Cipher2600 v0.1.0: full developer build (active regression tests included).
# For an emulator-only build without tests/static library, use build_emulator.sh.
set -euo pipefail
root="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)"
mode="${1:-}"
if [[ -n "$mode" && "$mode" != "--core-only" ]]; then
  echo "Usage: $0 [--core-only]" >&2
  exit 2
fi

if [[ "$mode" == "--core-only" ]]; then
  build_dir="$root/build/core"
  cmake -S "$root" -B "$build_dir" -DCMAKE_BUILD_TYPE=Release \
    -DCIPHER2600_BUILD_FRONTEND=OFF -DCIPHER2600_BUILD_STATIC_CORE=ON -DBUILD_TESTING=ON
  cmake --build "$build_dir" --parallel "${CIPHER2600_JOBS:-2}"
  echo "Core, static core and regression tests: $build_dir"
else
  if ! command -v wx-config >/dev/null 2>&1 || ! command -v sdl2-config >/dev/null 2>&1; then
    echo 'Install dependencies: sudo apt install build-essential cmake libwxgtk3.2-dev libsdl2-dev libarchive-dev' >&2
    exit 1
  fi
  build_dir="$root/build/frontend"
  cmake -S "$root" -B "$build_dir" -DCMAKE_BUILD_TYPE=Release \
    -DCIPHER2600_BUILD_FRONTEND=ON -DCIPHER2600_BUILD_STATIC_CORE=ON -DBUILD_TESTING=ON
  cmake --build "$build_dir" --parallel "${CIPHER2600_JOBS:-2}"
  echo "Full developer build, including regression tests: $build_dir"
  echo "Run: $build_dir/Cipher2600"
fi
printf 'Run regressions: ctest --test-dir "%s" --output-on-failure\n' "$build_dir"
