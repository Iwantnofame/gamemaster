#!/bin/bash
set -e

CC=arm-linux-gnueabihf-gcc

CFLAGS="
-O0
-g3
-fPIC
-Wall
-Wextra
-Iinclude
-mcpu=cortex-a7
-mfpu=neon-vfpv4
-mfloat-abi=hard
"

SRC="
src/frontend/libretro.c
src/core/audio_filter.c
src/core/gmaster_bus.c
src/core/sed1520.c
src/core/upd78c11.c
src/core/upd78c11_ops.c
src/core/upd78c11_tbl.c
"

$CC \
$CFLAGS \
-shared \
-o gmaster_libretro.so \
$SRC \
-lm

echo
echo "Build complete:"
file gmaster_libretro.so
echo
readelf -A gmaster_libretro.so | head -20
