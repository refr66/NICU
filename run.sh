#!/bin/bash
# Run NICU 重症监护系统 (shadow build)
# Build: cd build && qmake ../NICU.pro && make

SCRIPT_DIR="$(dirname "$(readlink -f "$0")")"
BUILD_DIR="$SCRIPT_DIR/build"
export LD_LIBRARY_PATH="$HOME/.local/lib:$LD_LIBRARY_PATH"
cd "$BUILD_DIR" && exec ./NICU "$@"
