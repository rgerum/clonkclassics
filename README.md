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
