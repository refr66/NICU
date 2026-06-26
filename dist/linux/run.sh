#!/bin/bash
# NICU 重症监护系统 — Linux 自包含发行版
# 依赖: Qt 5.15+ (系统安装)

DIR="$(dirname "$(readlink -f "$0")")"
export LD_LIBRARY_PATH="$DIR/lib:$LD_LIBRARY_PATH"
exec "$DIR/NICU" "$@"
