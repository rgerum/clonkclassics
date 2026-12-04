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
- `names/Clonk.c4x.tsv`: names for every engine function, with confidence and evidence
- `src/`: the reconstructed source
- `tools/c4group.py`: lists or extracts the game's group files (`.c4g/.c4f/.c4s/.c4d/.c4p`)
- `docs/RECONSTRUCTION.md`: findings about the binaries, and the plan

## Building

    brew install cmake zlib sdl2
    cmake -S . -B build && cmake --build build -j8
    tests/test_group.sh && tests/test_cores.sh

This builds the engine (`clonk4-engine`, 1998's `Clonk.c4x`) and two
tools: `c4group` (list, extract or modify group files) and `c4dump` (print
any binary core, such as `C4DefCore.c4b` or `C4Scenario.c4b`). The original
game data is copied next to `clonk4-engine`. The frontend (`clonk4`,
1998's `Clonk4.exe`, which starts the engine) is being reconstructed in
`src/frontend` (see `docs/frontend/PORT.md` and `docs/frontend/PACKAGES.md`);
until its sources exist, only its header check (`clonk4fe-headers`) is
built. See `docs/CONVENTIONS.md` for how the code is
reconstructed, and `docs/formats.md` for the file formats.

## Running

The engine runs on its own, started as the 1998 frontend started it: a scenario, one to four players,
and optionally `/Record:<file>` or `/Replay`. Paths are relative to the
data directory and may use `\` as in 1998.

    cd build
    ./clonk4-engine 'Missions.c4f\Frontier.c4s' Joki.c4p
    ./clonk4-engine 'Easy.c4f\Melee.c4s' Joki.c4p Twonky.c4p
    ./clonk4-engine 'Demos.c4f\Settle.c4s' /Replay

The first keyboard set (QWERTZ, as in 1998): Y/C walk left/right, X
stop/down, S jump/up, D dig, A throw, Q/W/E cursor, `<` player menu. Esc
asks to abort the round (Y). The config goes to `CLONK4_CONFIG_DIR` (or
the user's SDL preference directory) as `Clonk4.ini`; `CLONK4_LOG_STDOUT=1`
also logs to stdout.

## Testing

`src/platform/SdlTest.cpp` is a headless test harness (Port, not 4.07):

    SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy CLONK4_CONFIG_DIR=$PWD/cfg \
    CLONK4_TEST_SCRIPT='wait:40;key:C;wait:60;shot:shots/a.bmp;quit' \
      ./clonk4-engine 'Missions.c4f\Frontier.c4s' Joki.c4p

Commands: `wait:N` (frames), `key:NAME`, `down:NAME`/`up:NAME` (held,
repeating), `click:X,Y`, `move:X,Y`, `shot:FILE.bmp`, `log:TEXT`, `quit`.
`CLONK4_MAX_FRAMES=N` ends the round after N frames (or at a game over
message), `CLONK4_FINAL_SHOT` saves the last picture. Frames run as fast as
possible while a script or frame limit is set (`CLONK4_FAST=0` for 28 ms).

    tests/test_scenarios.sh build 1000     # every scenario 1000 frames, and the demos
    cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug \
      -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined" \
      -DCMAKE_EXE_LINKER_FLAGS="-fsanitize=address,undefined"
    cmake --build build-asan -j8 && tests/test_scenarios.sh build-asan 1000

## Getting started with the decompile

    brew install ghidra openjdk@21
    tools/decompile.sh                     # ~3 min, writes decomp/
    tools/c4group.py original/Objects.c4g  # list a group file
