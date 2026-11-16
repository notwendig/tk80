# TK-80 emulator

[Deutsch](README.de.md)

TK-80 is a Qt desktop emulator for the NEC TK-80 training computer. The source includes a graphical front panel, keyboard, memory and I/O components, sound, and ROM resources. It uses the separate [Z80](https://github.com/notwendig/z80) project for CPU emulation.

## Requirements

- CMake 3.21 or newer and a C++20 compiler
- Qt 6.2 or newer with Widgets
- Development packages for `libao`, `libsndfile`, and `pkg-config`
- An installed Z80 CMake package (version 1.2 or newer), or a local Z80 source tree

## Build and run

```sh
git clone https://github.com/notwendig/z80.git
git clone https://github.com/notwendig/tk80.git
cmake -S tk80 -B tk80/build -DCMAKE_BUILD_TYPE=Release -DZ80_SOURCE_DIR="$PWD/z80"
cmake --build tk80/build
./tk80/build/TK-80
```

If Z80 is installed as a CMake package, omit `Z80_SOURCE_DIR` and set `CMAKE_PREFIX_PATH` as needed. To rebuild ROM images from their assembly sources, configure with `-DTK80_REBUILD_ROMS=ON` and install `zmac`. The default build uses the tracked ROM resources.

## Project status

The repository currently has no automated test suite or CI workflow. The build command above is the available smoke check; the graphical controls and audio still need manual verification. The repository includes a GPL-3.0 license text, but bundled ROMs, manuals, images, and audio may have separate rights. Check their provenance before redistributing a package.
