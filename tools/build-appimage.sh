#!/usr/bin/env bash
# Makes Snake-<version>-x86_64.AppImage in the current directory: the game with Qt in one file.
# It runs on systems with the same or a newer glibc, so build it on an old one.
#
# Needs cmake, a compiler, curl, file, Qt 6 and its qmake6.
set -euo pipefail
source="$(cd "$(dirname "$0")/.." && pwd)"
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT

github=https://github.com
download() { # <sha256> <file name> <address>
    curl -sSfL --retry 3 -o "$work/$2" "$3"
    echo "$1  $work/$2" | sha256sum --check --quiet
    chmod +x "$work/$2"
}
download c20cd71e3a4e3b80c3483cef793cda3f4e990aca14014d23c544ca3ce1270b4d linuxdeploy-x86_64.AppImage \
    "$github/linuxdeploy/linuxdeploy/releases/download/1-alpha-20251107-1/linuxdeploy-x86_64.AppImage"
download 15106be885c1c48a021198e7e1e9a48ce9d02a86dd0a1848f00bdbf3c1c92724 linuxdeploy-plugin-qt-x86_64.AppImage \
    "$github/linuxdeploy/linuxdeploy-plugin-qt/releases/download/1-alpha-20250213-1/linuxdeploy-plugin-qt-x86_64.AppImage"
download 2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d runtime-x86_64 \
    "$github/AppImage/type2-runtime/releases/download/20251108/runtime-x86_64"

cmake -S "$source" -B "$work/build" -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr
cmake --build "$work/build" -j "$(nproc)"
DESTDIR="$work/AppDir" cmake --install "$work/build"
version="$(sed -n 's/^CMAKE_PROJECT_VERSION:STATIC=//p' "$work/build/CMakeCache.txt")"

# The tools are AppImages too. Without this they need FUSE, which containers do not have.
export APPIMAGE_EXTRACT_AND_RUN=1
export ARCH=x86_64
QMAKE="$(command -v qmake6)"
export QMAKE
export LDAI_RUNTIME_FILE="$work/runtime-x86_64" LDAI_OUTPUT="Snake-$version-x86_64.AppImage"
"$work/linuxdeploy-x86_64.AppImage" --appdir "$work/AppDir" --plugin qt --output appimage
