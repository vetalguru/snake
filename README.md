# Snake

[![CI](https://github.com/vetalguru/snake/actions/workflows/ci.yml/badge.svg)](https://github.com/vetalguru/snake/actions/workflows/ci.yml)

The classic Snake game, written in C++ with Qt Widgets.

![The snake on its way to an apple](res/screenshot.png)

Eat the apples: each one makes the snake one segment longer. The game is over when the snake bumps into the edge of the
field or into itself. Fill the whole field to win.

| Key | Action |
| --- | --- |
| Arrows | turn |
| Enter | start |
| Space | pause and go on |
| Esc | stop |
| Ctrl+Q | exit |

The game pauses by itself when another window comes to the front.

## Download

Every [release](https://github.com/vetalguru/snake/releases) has these files, all for 64-bit x86:

| File | System | How to start |
| --- | --- | --- |
| `Snake-*.msi` | Windows 10 and 11 | open it, then find Snake in the start menu |
| `snake_*.deb` | Ubuntu 22.04, Debian 12 and newer | `sudo apt install ./snake_*_amd64.deb`, then find Snake in the menu |
| `Snake-*.AppImage` | other Linux with glibc 2.36 or later | `chmod +x Snake-*.AppImage`, then `./Snake-*.AppImage` |

The MSI has no digital signature, so Windows may warn about an unknown publisher: choose "More info" and "Run anyway".

To remove the game, use "Installed apps" in the settings of Windows or `sudo apt remove snake`. The AppImage installs
nothing: just delete it.

## Build

Needs CMake 3.16, a compiler with C++17, and Qt 6 or Qt 5.

```sh
sudo apt install cmake g++ qt6-base-dev    # Debian and Ubuntu
cmake -S . -B build
cmake --build build
build/Snake
```

`sudo cmake --install build` installs the game for all users. CI builds and tests it on Ubuntu 24.04 with Qt 6.4 and
Qt 5.15, and on Windows with Qt 6 from [MSYS2](https://www.msys2.org).

## Development

The rules are in `src/game.cpp` and know nothing about Qt. `SnakeWidget` draws the game and passes the keyboard and the
timer to it.

```sh
cmake -S . -B build -DSNAKE_BUILD_TESTS=ON    # needs GoogleTest
cmake --build build
ctest --test-dir build --output-on-failure    # needs no screen
tools/lint.sh build                           # configure with -DCMAKE_CXX_COMPILER=clang++ for this
```

| File | How to make it | How to test it |
| --- | --- | --- |
| AppImage | `tools/build-appimage.sh` | `tools/test-game.sh` plays it on a virtual screen |
| deb | `cpack -G DEB` in the build directory | `tools/test-deb.sh` installs it, plays the game and removes it |
| MSI | `tools/build-msi.sh` in MSYS2, needs WiX Toolset 3 | `tools/test-msi.ps1` does the same on Windows |

When a release is published, the "Packages" workflow builds and tests the three files and attaches them to the release.
The tag must be the version from `CMakeLists.txt` with a "v" in front.

## License

[MIT](LICENSE). The AppImage and the MSI also contain Qt and other libraries under licenses of their own, Qt under
the [LGPL v3](https://www.gnu.org/licenses/lgpl-3.0.html). Their texts are inside, in `usr/share/doc` and `licenses`.
