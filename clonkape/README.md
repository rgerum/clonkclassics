# Clonk A.P.E. (1995), reconstructed for modern systems

**Clonk A.P.E.** ("Advanced Players Edition") is the May 1995 MS-DOS game by
Matthes Bender, RedWolf Design. It sits between Clonk 1.0 and Clonk 2 Debakel.
RedWolf released it as freeware in 2001, but unlike the other Clonk Classics
its **source code was never published**. This repository rebuilds that source
from the freeware `CLONK.EXE` and runs it on current macOS, Linux and Windows
with SDL2.

![A random round](docs/battle.png) ![The session menu](docs/session.png)

## How the source was reconstructed

The executable still has its Turbo Debugger symbol table, so every function
and global variable has its original name and parameter types. The menus
and intro sit in Borland overlays, which the tooling in `re/` extracts. Ghidra
decompiled the rest, and the code was rewritten by hand from the decompiled
and disassembled output into C++ in the style of the published Clonk 1 and
Clonk 2 sources. Struct field names and the names of non-public helpers are
guesses. `re/README.md` explains the process.

* `original/`: the freeware release, byte for byte (the first commit).
* `re/`: decompiler tooling, plus its output per original source module.
* `src/clonk.cpp`, `src/intro.cpp`, `src/clonk_bs.cpp`: the reconstructed
  CLONK.CPP (menus), INTRO.CPP and CLONK_BS.CPP (the battle sequence).
  Deliberate changes are marked `Port:`.
* `src/dl/`: SDL2 replacement for RedWolf's DOS libraries (VGA mode X,
  mouse, SVI dialogs and help, AGC pictures, Sound Blaster), taken from the
  Clonk 2 Debakel port and extended.

## Building

You need CMake 3.16+, a C++17 compiler and SDL2.

```sh
brew install cmake sdl2              # macOS
sudo apt install cmake g++ libsdl2-dev  # Debian / Ubuntu

cmake -S . -B build
cmake --build build
./build/clonkape
```

The build copies the game data from `original/` next to the executable.

## Playing

Two players share the keyboard. Each controls a captain and a crew of
clonks; get rid of the other captain. Press each key once; don't hold it.

| Command | Left player | Right player |
|---|:-:|:-:|
| Captain left / stop / right | Y X C | 1 2 3 |
| Crew left / gather / right | A S D | 4 5 6 |
| Jump / throw / dig | Q W E | 7 8 9 |

The letter keys follow their physical position (QWERTZ in the original), so
a US keyboard uses Z X C. F1 is help, F5/F6 change the speed, and F11 or
Alt+Enter toggles full screen. The keys can be changed in Options.

The freeware release asked for the password `SAVEAWIPF-APE` to unlock the
extra features. The port starts registered. `./build/clonkape --shareware`
plays the shareware behaviour instead.

Settings and the player log (`CLONK.CFG`, `CLONK.LOG`, same file format as
the DOS version) are in `~/Library/Application Support/RedWolf Design/ClonkAPE/`
(macOS), `~/.local/share/RedWolf Design/ClonkAPE/` (Linux) or
`%APPDATA%\RedWolf Design\ClonkAPE\` (Windows).

## Testing

`CLONKAPE_TEST_SCRIPT` feeds scripted input and takes screenshots, and works
headless with `SDL_VIDEODRIVER=dummy` (see `src/dl/vga.cpp`).

## License

The Clonk source code that RedWolf Design published is under the ISC license
(Copyright (c) 2001-2014 RedWolf Design GmbH). The `src/dl` layer derives from
it. The game data in `original/` is freeware by RedWolf Design and may only be
passed on unchanged. 'Clonk' is a registered trademark of Matthes Bender.
