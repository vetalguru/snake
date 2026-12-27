#!/usr/bin/env bash
# Makes Snake-<version>-x86_64.msi in the current directory: an installer for Windows with the game and Qt.
#
# Run it in an MSYS2 shell with cmake, ninja, a compiler and Qt 6. Needs WiX Toolset 3 as well.
set -euo pipefail
source="$(cd "$(dirname "$0")/.." && pwd)"
prefix="${MINGW_PREFIX:?run this script in an MSYS2 shell}"
work="$(mktemp -d)"
trap 'rm -rf "$work"' EXIT
files="$work/files"

cmake -S "$source" -B "$work/build" -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_BINDIR=.
cmake --build "$work/build"
cmake --install "$work/build" --prefix "$files" --strip

# Qt loads the plugins at run time, so no program names them.
mkdir "$files/platforms" "$files/styles"
cp "$prefix/share/qt6/plugins/platforms/qwindows.dll" "$files/platforms"
cp "$prefix"/share/qt6/plugins/styles/*.dll "$files/styles"

# Libraries need other libraries, so repeat until there is nothing to add. What is not in MSYS2 is a part of Windows.
added=1
while [ "$added" -eq 1 ]; do
    added=0
    while read -r library; do
        if [ -f "$prefix/bin/$library" ] && [ ! -f "$files/$library" ]; then
            cp "$prefix/bin/$library" "$files"
            added=1
        fi
    done < <(find "$files" \( -name '*.exe' -o -name '*.dll' \) -exec objdump -p {} + |
        sed -n 's/^.*DLL Name: *//p' | tr -d '\r' | sort -u)
done

for library in "$files"/*.dll; do
    pacman -Qqo "$prefix/bin/$(basename "$library")"
done | sort -u | while read -r package; do
    name="${package#"$MINGW_PACKAGE_PREFIX"-}"
    mkdir -p "$files/licenses/$name"
    if [ -d "$prefix/share/licenses/$name" ]; then
        cp -R "$prefix/share/licenses/$name/." "$files/licenses/$name"
    elif [ "$name" = icu ]; then
        # This package has it in another place.
        cp "$prefix"/share/icu/*/LICENSE "$files/licenses/icu"
    else
        echo "$package has no license files" >&2
        exit 1
    fi
done

# The installer takes the files from the folder made above, not from "cmake --install".
output="$work/output"
MSYS2_ARG_CONV_EXCL='*' cpack -G WIX --config "$(cygpath -m "$work/build/CPackConfig.cmake")" \
    -B "$(cygpath -m "$output")" -D CPACK_INSTALL_CMAKE_PROJECTS= \
    -D "CPACK_INSTALLED_DIRECTORIES=$(cygpath -m "$files");." || {
    cat "$output"/_CPack_Packages/*/WIX/wix.log >&2
    exit 1
}
cp "$output"/Snake-*.msi .
