#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR=build

echo "[CONFIGURE]"
cmake -S . -B "$BUILD_DIR"

echo "[BUILD]"
cmake --build "$BUILD_DIR" -j

echo "[RUNNING TESTS]"
cd "$BUILD_DIR"
ctest --output-on-failure
cd -