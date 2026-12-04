# Reverse engineering notes

No source code of Clonk A.P.E. was ever released. The code in `src/` was
reconstructed from `original/CLONK.EXE` (Borland C++ 3.x, large model,
1995). This directory holds the tooling and its output.

## What is in CLONK.EXE

* A normal MZ image with 12 resident code segments, one per source module,
  and DGROUP at 2729 (segments as Ghidra numbers them, load base 1000).
* Borland VROOMM overlays (`FBOV` block after the image). The overlay
  stubs at 2716 (INTRO.CPP) and 271b (CLONK.CPP, the menus) hold `INT 3Fh`
  entries. In the overlay code, the segment word of a far call is an index
  * 8 into `__SEGTABLE__`, which the fixup list after each overlay patches.
  `ghidra/prep.py` extracts both overlays relocated for load base 1000 and
  maps them to the made-up segments 3200 (INTRO) and 3300 (CLONK).
* A Turbo Debugger symbol table (`FB52`, version 3.10) at the end of the
  file, with all public names: 754 functions and global variables with
  their addresses, mangled C++ signatures, and the module list. There are
  no local variables, line numbers or type records.

Modules (segment: file):

| Segment | Module | Notes |
|---|---|---|
| 1000 | Borland RTL, `..\ASM\VGA4PGE.ASM` | C runtime, mode X routines (SPixA, GPixA, BMove…) |
| 14c2 | VGA4PGE.C | |
| 14cd | CT-VOICE.CPP | Sound Blaster CT-VOICE.DRV interface |
| 151c | AGCLOAD.CPP | `LoadAGC2PageOld` |
| 154b | DSP-DTSS.CPP | timer-driven DSP sound |
| 1584 | CLONK_BS.CPP | the battle sequence (the game itself) |
| 1d32 | ..\LIBRARY\STANDARD.CPP | |
| 1da8 | STDVGA.CPP | |
| 1e7a | ..\LIBRARY\SVI.CPP | dialogs, file selector, help system |
| 2331 | ..\LIBRARY\SPRITE.CPP | |
| 2422 | floating point emulator | |
| 3200 (ovl 2716) | INTRO.CPP | |
| 3300 (ovl 271b) | CLONK.CPP | menus, players, scores, options, `main` |

## Running the tooling

Needs Ghidra (`brew install ghidra`, uses openjdk@25).

```sh
OUT=$(mktemp -d)
python3 re/ghidra/symbols.py original/CLONK.EXE > $OUT/symbols.txt
python3 re/ghidra/prep.py original/CLONK.EXE $OUT
python3 re/ghidra/demangle.py $OUT/ghidra_syms.txt > $OUT/syms2.txt
JAVA_HOME=/opt/homebrew/opt/openjdk@25/libexec/openjdk.jdk/Contents/Home \
  $(brew --prefix ghidra)/libexec/support/analyzeHeadless $OUT/proj ape \
  -import original/CLONK.EXE -scriptPath re/ghidra \
  -preScript ApplyPre.java $OUT -postScript ExportAll.java $OUT -postScript ExportAsm.java $OUT
python3 re/ghidra/split.py $OUT re/modules
```

`out/` has the full output, `modules/` the same split per source module
(`*.c` decompiled, `*.asm` disassembled). The decompiler output has known
artifacts: `random()` shows as taking a `long*`, switch tables in the
overlay are not followed, and arguments of far calls are sometimes lost.
Check the `.asm` when in doubt.
