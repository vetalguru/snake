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

Every [release](https://github.com/vetalguru/snake/releases) has an AppImage for 64-bit x86 Linux: one file with Qt
inside, nothing to install. It needs glibc 2.36 or later (Debian 12, Ubuntu 22.10, Fedora 37 and newer).

```sh
chmod +x Snake-*-x86_64.AppImage
./Snake-*-x86_64.AppImage
```

## Build

Needs CMake 3.16, a compiler with C++17, and Qt 6 or Qt 5.

```sh
sudo apt install cmake g++ qt6-base-dev    # Debian and Ubuntu
cmake -S . -B build
cmake --build build
build/Snake
```

`sudo cmake --install build` installs the game for all users. CI builds and tests it on Ubuntu 24.04 with Qt 6.4 and
Qt 5.15.

## Development

The rules are in `src/game.cpp` and know nothing about Qt. `SnakeWidget` draws the game and passes the keyboard and the
timer to it.

```sh
cmake -S . -B build -DSNAKE_BUILD_TESTS=ON    # needs GoogleTest
cmake --build build
ctest --test-dir build --output-on-failure    # needs no screen
tools/lint.sh build                           # configure with -DCMAKE_CXX_COMPILER=clang++ for this
```

`tools/build-appimage.sh` makes the AppImage, and `tools/test-appimage.sh` plays it on a virtual screen. When a release
is published, the "AppImage" workflow builds the file and attaches it to the release.

## License

[MIT](LICENSE). The AppImage also contains Qt and other libraries under licenses of their own, Qt under the
[LGPL v3](https://www.gnu.org/licenses/lgpl-3.0.html). Their texts are inside, in `usr/share/doc`.
