#!/usr/bin/env bash
set -euo pipefail

# Configuration
NDK_VERSION="${NDK_VERSION:-r27d}"
API_LEVEL="${API_LEVEL:-29}"
OUT_NAME="${OUT_NAME:-librzmod.so}"
SRC_FILE="${SRC_FILE:-rzmod.cpp}"
BUILD_DIR="build"

# Locate Android NDK
if [ -z "${ANDROID_NDK_HOME:-}" ]; then
  if [ -d "$HOME/android-ndk-${NDK_VERSION}" ]; then
    ANDROID_NDK_HOME="$HOME/android-ndk-${NDK_VERSION}"
  elif [ -d "/opt/android-ndk-${NDK_VERSION}" ]; then
    ANDROID_NDK_HOME="/opt/android-ndk-${NDK_VERSION}"
  else
    echo "ANDROID_NDK_HOME not set. Downloading Android NDK ${NDK_VERSION}..."
    mkdir -p "$HOME"
    curl -fSL "https://dl.google.com/android/repository/android-ndk-${NDK_VERSION}-linux.zip" -o "/tmp/ndk.zip"
    unzip -q "/tmp/ndk.zip" -d "$HOME"
    rm -f "/tmp/ndk.zip"
    ANDROID_NDK_HOME="$HOME/android-ndk-${NDK_VERSION}"
  fi
fi

TOOLCHAIN="$ANDROID_NDK_HOME/toolchains/llvm/prebuilt/linux-x86_64"
CXX="$TOOLCHAIN/bin/aarch64-linux-android${API_LEVEL}-clang++"

if [ ! -x "$CXX" ]; then
  echo "Error: Compiler not found at $CXX"
  exit 1
fi

mkdir -p "$BUILD_DIR"

echo "Building ${BUILD_DIR}/${OUT_NAME} for arm64-v8a (API ${API_LEVEL})..."
"$CXX" -std=c++17 -O2 -shared -fPIC \
  "$SRC_FILE" \
  -o "${BUILD_DIR}/${OUT_NAME}" \
  -llog -landroid -ldl -lm -pthread

echo "Done! Output: ${BUILD_DIR}/${OUT_NAME}"
