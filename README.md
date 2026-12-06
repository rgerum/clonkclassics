# Clonk Classics

The early Clonk games by Matthes Bender / RedWolf Design, made to build and
run on current macOS, Linux and Windows with SDL2.

![The window icons of Clonk 1, 2, A.P.E., 3 and 4](docs/icons.png)

| Folder | Game | Source |
| --- | --- | --- |
| [clonk1](clonk1) | Clonk 1.0 (1994) | the published source release |
| [clonk2](clonk2) | Clonk 2 Debakel (1994) | the published source release |
| [clonkape](clonkape) | Clonk A.P.E. (1995) | decompiled from the freeware `CLONK.EXE`; no source was ever published |
| [clonk3](clonk3) | Clonk 3.5 Radikal (1997) | the published source release |
| [clonk4](clonk4) | Clonk 4.07 (1998) | decompiled from the freeware release, guided by the Clonk Planet 4.65 source |

Each game is a project of its own, with its own README, build and notes.
Each one's history starts with the original release as it was published,
unchanged in its `original/` folder, so `git log -- <folder>` shows every
change made for the port.

## Downloads

Ready-built games are on the [releases page](../../releases): the
"nightly" pre-release is rebuilt every night from `main` for the games that
changed. Each zip holds one game
for one system; unpack it and start the program inside.

| Game | Program to start |
| --- | --- |
| Clonk 1 | `clonk` (`clonk-setup` for the settings) |
| Clonk 2 Debakel | `debakel` (`debakel-setup`, `szenedit` for the scenario editor) |
| Clonk A.P.E. | `clonkape` |
| Clonk 3 | `clonk3` |
| Clonk 4 | `clonk4` (on Windows `clonk4-frontend.exe`, since `Clonk4.exe` is the original one it loads its dialogs from) |

* **macOS** (11 or newer, Apple Silicon and Intel): the programs are not
  notarized, so macOS blocks them at first. Right-click the program, choose
  Open and confirm, or run `xattr -dr com.apple.quarantine <folder>` once.
* **Linux** (x86-64, glibc 2.35 or newer): needs SDL2 from the system,
  for example `sudo apt install libsdl2-2.0-0`.
* **Windows** (64 bit): everything is included.

## Building

You need CMake, a C++17 compiler and SDL2 (and zlib for Clonk 4):

```sh
brew install cmake ninja sdl2                               # macOS
sudo apt install cmake ninja-build g++ libsdl2-dev zlib1g-dev  # Debian / Ubuntu
```

On Windows, use the MSYS2 UCRT64 shell with the `mingw-w64-ucrt-x86_64-`
packages `gcc cmake ninja SDL2 zlib`.

Then build a game from its folder, for example:

```sh
cmake -S clonk3 -B build/clonk3 -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build/clonk3
```

The game data is copied next to the executables, so they run from the build
folder. See each game's README for how to play and its command line options.

The window icons are made in the style of the Clonk 4 icon from each game's
own title lettering; they are in [tools/icons](tools/icons).
