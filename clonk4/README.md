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

This builds the frontend (`clonk4`, 1998's `Clonk4.exe`), the engine
(`clonk4-engine`, 1998's `Clonk.c4x`, which the frontend starts) and two
tools: `c4group` (list, extract or modify group files) and `c4dump` (print
any binary core, such as `C4DefCore.c4b` or `C4Scenario.c4b`). The original
game data is copied next to the programs. On Windows the frontend is
`clonk4-frontend.exe`: file names there ignore case, and `clonk4.exe` would
replace the original `Clonk4.exe`, whose resources the frontend loads. The frontend is reconstructed in
`src/frontend` on a small MFC replacement (`src/frontend/afx`, see
`docs/frontend/PORT.md` and `docs/frontend/AFX.md`). See
`docs/CONVENTIONS.md` for how the code is reconstructed, and
`docs/formats.md` for the file formats.

## Running

Start the game with the frontend, as in 1998:

    cd build
    ./clonk4

It shows the player roster (select the participants), the round
selection (open a book, pick a round, Start) and the round options; Start
hides the frontend and runs the engine with the 4.07 command line, then
shows the round evaluation. The menu has the Options (graphics, sound,
keys, game pad, language, mode), registration and About. The freeware
registration (`Freeware.txt`) is "Freeware Player" / 3212739588.
`CLONK4FE_SCALE=2` doubles the window.

The engine also runs on its own, started as the frontend starts it: a
scenario, one to four players, and optionally `/Record:<file>` or
`/Replay`. Paths are relative to the data directory and may use `\` as in
1998.

    ./clonk4-engine 'Missions.c4f\Frontier.c4s' Joki.c4p
    ./clonk4-engine 'Easy.c4f\Melee.c4s' Joki.c4p Twonky.c4p
    ./clonk4-engine 'Demos.c4f\Settle.c4s' /Replay

The first keyboard set (US, as the frontend sets it up on the first run;
the engine alone uses QWERTZ): Z/C walk left/right, X stop/down, S
jump/up, D dig, A throw, Q/W/E cursor, V player menu. Esc asks to abort
the round (Y). The frontend and the engine share one configuration,
`Clonk4.ini` in `CLONK4_CONFIG_DIR` (or the user's SDL preference
directory), with 1998's registry keys; `CLONK4_LOG_STDOUT=1` also logs the
engine to stdout. The frontend logs the engine's command line and exit
code to stdout.

### What the frontend port does differently

The frontend is 4.07's, function by function, including its quirks
(such as the doubled quote on the edited round's command line, or the
promotion dialog that replaces the player's comment). Port decisions,
marked `Port:` in the code:

- One SDL window: the main dialog is the window, and every other dialog,
  property sheet, message box, menu and drop-down list is drawn inside it
  as a Win95-style window. The window is hidden while the engine runs.
- The engine is started as a child process (`posix_spawn`) and inherits
  the environment; the frontend waits for it as 1998 did.
- No WinHelp: Help, Contents, the intro's Welcome and the context help show
  nothing (the request is logged to stderr).
- MIDI and the click sound use the engine's SDL audio. The registry is
  `Clonk4.ini`; the shell file types are not registered; the
  one-instance mutex is a lock file.
- Resources (dialogs, bitmaps, strings) are read at run time from the
  original `C4LngUS.dll` and `Clonk4.exe` (German).
- Closing the window or Cmd+Q is the dialog's Cancel, as the close box:
  the participants are saved. The process exits with 0 (4.07 returned a
  meaningless value). While a modal dialog is up, closing brings it to
  the front.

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

The frontend has its own harness, `CLONK4FE_TEST_SCRIPT` (commands in
`src/frontend/afx/testharness.cpp`: `click:X,Y`, `dblclick`, `rclick`,
`key:NAME` with `ctrl+`/`alt+`/`shift+`, `text:STRING`, `wait:Nms`,
`shot:FILE.bmp`, `dump` for the window tree, `close`, `quit`). Without
`CLONK4_CONFIG_DIR` a script run uses a fresh temporary configuration;
`CLONK4FE_CONFIG=FILE` presets `Clonk4.ini`.

    tests/test_frontend.sh build        # the main screens, options, About
    tests/test_frontend_flow.sh build   # roster, rounds, engine, evaluation

`test_frontend_flow.sh` plays the main flows with the engine: players
(participation, a new player, delete), the round selection, a round that
ends at the first game over check, the round evaluation with the rank
name and promotion dialogs and the updated player files, a round the
engine refuses (the error dialog), the round options in Pro mode with
Start and Save, and the demos. Its test players and rounds are made in
`build/fe-flow`, its screenshots go to `build/shots/fe-flow`.

## Getting started with the decompile

    brew install ghidra openjdk@21
    tools/decompile.sh                     # ~3 min, writes decomp/
    tools/c4group.py original/Objects.c4g  # list a group file
