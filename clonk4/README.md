# Clonk 4.07 reconstruction

Clonk 4 (RedWolf Design, 1998) was released as freeware, but its source code
was never published. The source releases on clonk.de begin with its successor,
Clonk Planet 4.65. This repository rebuilds C++ source for Clonk 4.07 by
decompiling the original executables. It uses the Planet source, and the
Clonk 3 source in ../clonk3, to name functions, structures and fields. The
goal is a historically faithful 4.07 that compiles and runs on modern systems
(SDL2, 64-bit, macOS/Linux/Windows).

## Layout

- `original/`: the unchanged freeware release (`clonk407us.zip`): binaries and game data
- `reference/planet465/`: the unchanged Clonk Planet 4.65 engine source (`cp465src.zip`), used as reference only
- `tools/decompile.sh`: runs Ghidra headless and writes per-function C to `decomp/` (not committed)
- `tools/match_planet.py`: maps decompiled functions to Planet functions through shared string literals
- `tools/c4group.py`: lists or extracts the game's group files (`.c4g/.c4f/.c4s/.c4d/.c4p`)
- `docs/RECONSTRUCTION.md`: findings about the binaries, and the plan

## Getting started

    brew install ghidra openjdk@21
    tools/decompile.sh                     # ~3 min, writes decomp/
    tools/c4group.py original/Objects.c4g  # list a group file
