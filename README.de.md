# TK-80-Emulator

[English](README.md)

TK-80 ist ein Qt-Desktop-Emulator für den NEC TK-80 Lerncomputer. Der Quellcode enthält eine grafische Frontplatte, Tastatur, Speicher- und I/O-Komponenten, Ton sowie ROM-Ressourcen. Für die CPU-Emulation verwendet das Projekt das separate [Z80](https://github.com/notwendig/z80)-Repository.

## Voraussetzungen

- CMake ab 3.21 und ein C++20-Compiler
- Qt ab 6.2 mit Widgets
- Entwicklungspakete für `libao`, `libsndfile` und `pkg-config`
- Ein installiertes Z80-CMake-Paket ab Version 1.2 oder ein lokaler Z80-Quellbaum

## Bauen und starten

```sh
git clone https://github.com/notwendig/z80.git
git clone https://github.com/notwendig/tk80.git
cmake -S tk80 -B tk80/build -DCMAKE_BUILD_TYPE=Release -DZ80_SOURCE_DIR="$PWD/z80"
cmake --build tk80/build
./tk80/build/TK-80
```

Wenn Z80 bereits als CMake-Paket installiert ist, kann `Z80_SOURCE_DIR` entfallen; gegebenenfalls ist `CMAKE_PREFIX_PATH` zu setzen. Zum Neubau der ROM-Abbilder aus Assemblerquellen `-DTK80_REBUILD_ROMS=ON` verwenden und `zmac` installieren. Der Standardbau verwendet die eingecheckten ROM-Ressourcen.

## Projektstand

Das Repository hat derzeit weder automatisierte Tests noch einen CI-Workflow. Der obige Build ist die verfügbare Grundprüfung; Bedienelemente und Ton müssen zusätzlich manuell geprüft werden. Im Repository liegt ein GPL-3.0-Lizenztext. Für mitgelieferte ROMs, Handbücher, Bilder und Audiodateien können andere Rechte gelten. Vor der Weitergabe eines Pakets ist deren Herkunft zu prüfen.
