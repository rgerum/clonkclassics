# Reconstruction notes

## The release

| File | What it is |
|---|---|
| `Clonk4.exe` | Frontend: an MFC dialog application (players, scenarios, options, registration). Starts the engine. |
| `Clonk.c4x` | Engine: a Win32 PE that uses DirectDraw, DirectInput, DirectSound and AVIFile. Started as `Clonk.c4x "<scenario>" [/Record:..] [/Replay]`. |
| `C4LngUS.dll`, `C4xLngUS.dll` | Language resources (strings, frontend bitmaps) for the frontend and the engine |
| `*.c4g` | System groups: Graphics, Material, Music, Objects, Sound |
| `*.c4f` | Scenario folders (Demos, Easy, Maps, Missions, Tutorial, Worlds) |
| `*.c4p` | Player files |

Both binaries were built with MSVC (the image base is 0x400000) and have no
debug symbols.

## Engine (`Clonk.c4x`)

Ghidra finds 1230 functions:

- about 897 functions (~170 KB) are game code, plus the "Standard" helper library (DDrawX, DInputX, Midi, CStdFile)
- about 100 functions (~28 KB) at 0x42ee00–0x436000 are zlib 1.0.4, which the port replaces with the system zlib
- about 233 functions (~45 KB) above 0x436000 are the MSVC C runtime, which needs no reconstruction

The engine is the direct ancestor of the Planet engine. Functions match
Planet's almost line by line where both versions have them. For example,
`C4Group::OpenRealGrpFile` (0x403900) and `C4Game::InitGame` (0x40fb40) do
the same steps in the same order. Most log text is hardcoded in German, even
in the US release.

Only ~90 functions contain string literals that identify them directly,
because most text lives in the language DLLs. The other functions must be
named by following the call graph out from these anchors, and by recognizing
constants (struct sizes, C4IDs such as 'CLNK', action names).

### Data formats

- **Groups** use the same format as Planet: a gzip stream, a 204-byte header
  scrambled with `MemScramble` (XOR 237, then swap bytes 0 and 2 in each
  group of three), and 316-byte entry records. The header ID is
  "RedWolf Design GrpFolder", version 1.1. Child groups are stored
  uncompressed inside their parent. `tools/c4group.py` reads every data file
  in the release.
- **Cores are binary**, where Planet uses text: `C4DefCore.c4b` (1908
  bytes), `ActMap.c4b`, `C4Scenario.c4b` (13568 bytes) and `C4Player.c4b`
  are raw struct dumps. Their exact layouts have to come from the decompile.
  Planet's text-based cores give the field names, and the field order
  probably matches too.
- **Scripts** (`C4Script.c`) are an early form of C4Script: the bodies are
  plain labels (`Hurt:`), with no `func`/braces and no operators
  (`Not(Random(5))`). The 4.07 interpreter has to be reconstructed from the
  decompile; Planet's C4Script differs too much to serve as a template.
- Graphics are 8-bit BMPs and the music is MIDI.

## Frontend (`Clonk4.exe`)

Ghidra finds 3630 functions, most of them statically linked MFC. Planet's
frontend source was never released either, so the frontend's own logic
(registry config, player and scenario browsers, registration check, starting
the engine) has to be read from the decompile alone. It is a separate,
smaller project from the engine.

## Plan

1. **Tooling**: Ghidra export, Planet matching, group extraction. *(done)*
2. **Name the engine** *(done: all 893 game functions in `names/Clonk.c4x.tsv`, layouts in `docs/structs/`)*: propagate names from the string anchors through the
   call graph, recover class layouts (`C4Object`, `C4Def`, `C4Game`,
   `C4Landscape` ...) from field offsets, and apply them back in Ghidra so
   the decompile reads better.
3. **Reconstruct the engine, one module at a time** *(done: all 897 functions, about 31,000 lines)*, in this order: group,
   files, cores, definitions, materials, landscape, objects, actions,
   commands, script, players, viewports, game loop. Start each function from
   the Planet version, then edit it until it matches the 4.07 decompile.
   Mark each function with its original address (`// 4.07: 0x403900`).
   Reconstruct the Standard library (DDrawX, DInputX, DSound, Midi) as an
   SDL2 back end instead.
4. **Make it run** *(done: all 32 scenarios play and all 4 demos replay to their original end frames; `tests/test_scenarios.sh`)*: start `clonk4-engine <scenario> <players>` (named `clonk4` until the frontend took that name) straight from the
   command line, the way the frontend started `Clonk.c4x`.
5. **Frontend**: rebuild the menus in SDL, faithful in function and look,
   using the decompiled `Clonk4.exe` and the frontend bitmaps from
   `C4LngUS.dll`.
