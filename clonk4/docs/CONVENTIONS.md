# Source conventions

The goal is source code that does what Clonk 4.07 did, function for
function, and builds with a modern compiler.

## Where code comes from

1. Look up the function in `names/Clonk.c4x.tsv` and read its decompile in
   `decomp/Clonk.c4x/functions/<addr>.c` (run `tools/decompile.sh -r` if
   `decomp/` is missing).
2. If Planet (`reference/planet465`) has the function, start from Planet's
   code, keeping its names, formatting and comments. Then change it until it
   matches the decompile: control flow, constants, fields, calls and
   strings. **The decompile wins whenever they disagree.**
3. If Planet has no such function, write it from the decompile in
   Planet's style.
4. Put the original address above every function:

       // 4.07: 0x403900
       BOOL C4Group::OpenRealGrpFile()

   If you are unsure about part of a reconstruction, say so in a
   `// 4.07?` comment. Don't guess silently.

## Port changes

Changes for modern systems are marked with `Port:` comments, as in the
Clonk 1–3 ports: the platform layer, 64-bit fixes, path separators. Keep
them minimal. Game logic is never "fixed", not even obvious bugs. Note
those with a `// 4.07 bug:` comment instead.

- Win32/DirectX code is replaced by `src/platform` (SDL2). The
  Standard-library functions keep their 4.07 names and signatures
  (`DDrawX`, `DInputX`, `DSoundX`, `Midi`) but are implemented with SDL.
- Registry settings go into a config file. The key names stay the same.
- Language resource strings (`LoadResStr(id)`) come from a table extracted
  from `C4xLngUS.dll`/`C4LngUS.dll`.
- `src/platform/Platform.h` replaces `<Windows.h>`. `DWORD` and `BOOL` are
  32 bit.

## Binary cores and on-disk structs

`C4DefCore.c4b`, `C4Scenario.c4b`, `C4Player.c4b`, ActMaps, group headers
and similar files are raw dumps of 1998 32-bit MSVC structs. Their
structs:

- use fixed-width types only (`int32_t`/`BOOL`/`DWORD`/`time32_t`/`char[]`),
  and no pointers, `long` or `time_t`;
- end with `CHECK_SIZE(T, size)`, and have `CHECK_OFFSET` for every field
  whose offset is known from the decompile;
- keep the original field order and padding (MSVC default alignment: 4
  for ints, 1 for chars).

Runtime classes (`C4Object`, `C4Game` ...) are free to have 64-bit
layouts. Their 1998 offsets are documented in `docs/structs/` and only
matter for reading the decompile.

## Files

- `src/standard/`: RedWolf's Standard library (Standard, StdFile,
  CStdFile, StdRegistry ...)
- `src/engine/`: the C4* engine, one `.h`/`.cpp` pair per Planet file name
  where the 4.07 code has a Planet counterpart
- `src/platform/`: the SDL2 replacement for DirectX/Win32
- `src/tools/`: command line tools; each `.cpp` becomes one executable
- `tests/`: checks that run against `original/` data
