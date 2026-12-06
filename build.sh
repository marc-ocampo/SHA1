#!/usr/bin/env sh
set -eu

ROOT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
BUILD_DIR="$ROOT_DIR/build-release"

if [ ! -f "$ROOT_DIR/ext/googletest/CMakeLists.txt" ]; then
  printf '%s\n' "GoogleTest is missing. Run 'sh ./download-ext' first." >&2
  exit 1
fi

cmake -S "$ROOT_DIR" -B "$BUILD_DIR" -DCMAKE_BUILD_TYPE=Release
cmake --build "$BUILD_DIR" --parallel
