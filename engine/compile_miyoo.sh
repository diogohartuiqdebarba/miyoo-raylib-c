#!/bin/bash

TOOLCHAIN_PATH="../miyoomini-toolchain" 

CC="${TOOLCHAIN_PATH}/bin/arm-linux-gnueabihf-gcc"
AR="${TOOLCHAIN_PATH}/bin/arm-linux-gnueabihf-ar"
STRIP="${TOOLCHAIN_PATH}/bin/arm-linux-gnueabihf-strip"

LIB_NAME="mylib"

if [ ! -f "$CC" ]; then
    echo "Error: ARM compiler not found in $CC"
    echo "Check the TOOLCHAIN_PATH variable in the script."
    exit 1
fi

DEBUG=0
GAME_DIR="example"
LIB_MODE=0

for arg in "$@"; do
    if [ "$arg" = "lib" ]; then
        LIB_MODE=1
    elif [ "$arg" = "debug" ]; then
        DEBUG=1
    elif [ -n "$arg" ]; then
        if [ "$arg" != "debug" ] && [ "$arg" != "lib" ]; then
            GAME_DIR="$arg"
        fi
    fi
done

BUILD_DIR_BASE="build/${GAME_DIR}/miyoo"
LIB_DIR_BASE="build/lib/miyoo" 

mkdir -p "${BUILD_DIR_BASE}"
if [ $LIB_MODE -eq 1 ]; then
    mkdir -p "${LIB_DIR_BASE}/include"
fi

RAYLIB_INCLUDE="raylib/miyoo/include" 
RAYLIB_LIB="raylib/miyoo/lib/libraylib.a"

if [ ! -f "$RAYLIB_LIB" ]; then
    echo "Error: Raylib SDL (Software) library not found in $RAYLIB_LIB"
    echo "Check that Raylib was compiled with PLATFORM_EMBEDDED_SDL."
    exit 1
fi

TOOLCHAIN_SYSROOT_LIB_PATH="raylib/miyoo/miyoo_lib"
TOOLCHAIN_SYSROOT_INCLUDE_PATH="${TOOLCHAIN_PATH}/arm-linux-gnueabihf/libc/usr/include"

COMMON_CFLAGS="-DMIYOO -D_POSIX_C_SOURCE=200809L -I${RAYLIB_INCLUDE} -I${TOOLCHAIN_SYSROOT_INCLUDE_PATH}/SDL2 -DPLATFORM_EMBEDDED_SDL -marm -ffast-math -march=armv7-a -mtune=cortex-a7 -mfpu=neon-vfpv4 -mfloat-abi=hard -Wno-missing-braces -fno-strict-aliasing -std=c99"
COMMON_LDFLAGS="-L${RAYLIB_LIB} -L${TOOLCHAIN_SYSROOT_LIB_PATH} ${RAYLIB_LIB} -lSDL2 -lGLESv2 -lEGL -lm -lpthread -ldl -lrt"

build_library() {
    echo "Building Engine as library for SDL (Software)..."
    ENGINE_SOURCES=$(find src -name "*.c")
    OBJECT_FILES_DIR="${BUILD_DIR_BASE}/obj_lib" 
    mkdir -p "${OBJECT_FILES_DIR}"

    if [ $DEBUG -eq 1 ]; then
        compile_lib_debug "$ENGINE_SOURCES" "$OBJECT_FILES_DIR"
    else
        compile_lib_release "$ENGINE_SOURCES" "$OBJECT_FILES_DIR"
    fi
    echo "Cleaning up library object files..."
    rm -rf "${OBJECT_FILES_DIR}"
}

compile_lib_debug() {
    local sources="$1"
    local obj_dir="$2"
    echo "Compiling static library object files in DEBUG mode (SDL)..."
    for src_file in $sources; do
        obj_file="${obj_dir}/$(basename ${src_file%.c}.o)"
        ${CC} -c $src_file ${COMMON_CFLAGS} -g -DDEBUG -o $obj_file
    done
    echo "Creating static library in DEBUG mode (SDL)..."
    ${AR} rcs ${LIB_DIR_BASE}/${LIB_NAME}-debug.a ${obj_dir}/*.o
    echo "Compiling shared library in DEBUG mode (SDL)..."
    ${CC} -shared -o ${LIB_DIR_BASE}/${LIB_NAME}-debug.so ${obj_dir}/*.o ${COMMON_CFLAGS} ${COMMON_LDFLAGS} -g -DDEBUG -fPIC
}

compile_lib_release() {
    local sources="$1"
    local obj_dir="$2"
    echo "Compiling static library object files in RELEASE mode (SDL)..."
    for src_file in $sources; do
        obj_file="${obj_dir}/$(basename ${src_file%.c}.o)"
        ${CC} -c $src_file ${COMMON_CFLAGS} -O2 -DNDEBUG -o $obj_file
    done
    echo "Creating static library in RELEASE mode (SDL)..."
    ${AR} rcs ${LIB_DIR_BASE}/${LIB_NAME}.a ${obj_dir}/*.o
    echo "Compiling shared library in RELEASE mode (SDL)..."
    ${CC} -shared -o ${LIB_DIR_BASE}/${LIB_NAME}.so ${obj_dir}/*.o ${COMMON_CFLAGS} ${COMMON_LDFLAGS} -O2 -DNDEBUG -fPIC
    echo "Stripping release shared library..."
    ${STRIP} ${LIB_DIR_BASE}/${LIB_NAME}.so
}

build_game() {
    SOURCES=$(find src -name "*.c")
    GAME_SOURCES=$(find games/${GAME_DIR} -name "*.c")
    if [ $DEBUG -eq 1 ]; then
        compile_game_debug "$SOURCES" "$GAME_SOURCES"
    else
        compile_game_release "$SOURCES" "$GAME_SOURCES"
    fi
}

compile_game_debug() {
    local engine_src="$1"
    local game_src="$2"
    echo "Compiling game in DEBUG mode (SDL)..."
    echo "Executing command:"
    echo "${CC} -o ${BUILD_DIR_BASE}/${GAME_DIR} $game_src $engine_src ${COMMON_CFLAGS} ${COMMON_LDFLAGS} -g -DDEBUG"
    echo "-------------------------"
    ${CC} -o ${BUILD_DIR_BASE}/${GAME_DIR} $game_src $engine_src ${COMMON_CFLAGS} ${COMMON_LDFLAGS} -g -DDEBUG
}

compile_game_release() {
    local engine_src="$1"
    local game_src="$2"
    echo "Compiling game in RELEASE mode (SDL SW)..."
    echo "Executing command:"
    echo "${CC} -o ${BUILD_DIR_BASE}/${GAME_DIR} $game_src $engine_src ${COMMON_CFLAGS} ${COMMON_LDFLAGS} -O3 -DNDEBUG"
    echo "-------------------------"
    ${CC} -o ${BUILD_DIR_BASE}/${GAME_DIR} $game_src $engine_src ${COMMON_CFLAGS} ${COMMON_LDFLAGS} -O3 -DNDEBUG
    echo "Stripping release executable..."
    ${STRIP} ${BUILD_DIR_BASE}/${GAME_DIR}
}


if [ $LIB_MODE -eq 1 ]; then
    build_library
else
    build_game
fi

echo "Compilation complete. Output in ${BUILD_DIR_BASE}"
