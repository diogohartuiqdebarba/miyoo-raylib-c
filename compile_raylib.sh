#!/bin/bash

cd raylib/src

make clean

make PLATFORM=PLATFORM_EMBEDDED_SDL \
     RAYLIB_LIBTYPE=STATIC \
     SDL_INCLUDE_PATH="../../miyoomini-toolchain/arm-linux-gnueabihf/libc/usr/include/SDL2" \
     SDL_LIBRARY_PATH="../../engine/raylib/miyoo/miyoo_lib" \
     CC="../../miyoomini-toolchain/bin/arm-linux-gnueabihf-gcc" \
     AR="../../miyoomini-toolchain/bin/arm-linux-gnueabihf-ar" \
     OPTFLAGS="-O3 -marm -ffast-math -march=armv7-a -mtune=cortex-a7 -mfpu=neon-vfpv4 -mfloat-abi=hard" \
     CUSTOM_CFLAGS="-DSDL_MAJOR_VERSION=2 -DMA_NO_ALSA -DMA_ENABLE_OSS -DSUPPORT_BUSY_WAIT_LOOP"

rm ../../engine/raylib/miyoo/lib/libraylib.a
cp libraylib.a ../../engine/raylib/miyoo/lib/libraylib.a
