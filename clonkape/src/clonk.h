/* Clonk A.P.E. (Advanced Players Edition), RedWolf Design 1995 */

/* Reconstructed from the CLONK.EXE of the freeware release. No source of
   this version was ever published. Names of functions and global variables
   come from the debug symbol table left in the executable; struct field
   names are guesses. Code shared between the menus (CLONK.CPP) and the
   battle sequence (CLONK_BS.CPP) goes here. */

#pragma once

#include "dl/dl.h"

//------------------------------- Constants ----------------------------------

// TODO(reconstruct): fill in.

//--------------------------- Type Definitions -------------------------------

// Field names that are still unknown are named after their byte offset in
// the 16 bit original (b = BYTE, w = int). The comment gives the offset.

// Round settings handed to BattleSequence(). 66 bytes in the original.
// DBSA (menus, 2729:4b4c) and BSA (battle sequence, 2729:3788).
typedef struct {
  BYTE mode;          // +00 game mode, index into ModeName (1..4)
  BYTE b01;           // +01
  int  w02, w04;      // +02 +04
  int  w06, w08;      // +06 +08
  int  w0a, w0c;      // +0a +0c
  BYTE b0e, b0f;      // +0e +0f
  int  w10, w12;      // +10 +12
  int  w14, w16;      // +14 +16  per-player values, CRS dialog "0..20"
  int  w18, w1a;      // +18 +1a
  int  w1c, w1e;      // +1c +1e
  int  rain;          // +20 Rainfall 0..20000
  int  lightning;     // +22 Lightning 0..8
  int  comet;         // +24 Comet 0..8
  int  w26, w28;      // +26 +28
  int  w2a;           // +2a
  int  w2c;           // +2c
  int  zapnests;      // +2e Zap nests 0..10
  int  zupnests;      // +30 Zup nests 0..10
  int  w32, w34;      // +32 +34
  int  monsters;      // +36 Monsters 0..5
  int  w38;           // +38
  BYTE b3a, b3b;      // +3a +3b
  BYTE b3c, b3d;      // +3c +3d per-player pair
  BYTE b3e, b3f;      // +3e +3f per-player pair
  BYTE b40, b41;      // +40 +41 per-player pair
} BSSTATUS;

// Preferences (DBSP, 2729:4b8e). 10 bytes in the original.
typedef struct {
  int  exprad;        // +00 Explosion rds 5..25
  int  wipfjump;      // +02 Wipf jump prb 4..50
  int  bridgelen;     // +04 Bridge length 5..20
  BYTE b06;           // +06 flag (label at 2729:5603)
  BYTE caploadind;    // +07 Captain-Load indicator flag
  int  speed;         // +08 Game Speed 1..10
} PREFTYPE;

// Configuration (Conf, 2729:4d8e), saved as CLONK.CFG.
typedef struct {
  BYTE id[3];         // +00 'C','F','G'
  char kcom[20];      // +03 key commands, two players * 10 (Esc / '-' last)
  BYTE sfxa;          // +17 sound method
  WORD sirq, sprt;    // +18 +1a SoundBlaster IRQ and base port
  char sbpath[31];    // +1c SoundBlaster directory (AutodetectBlaster, 30 chars)
  int  w3b, w3d;      // +3b +3d
  // TODO(reconstruct): rest of the struct, check LoadConfig/SaveConfig.
} CNFGTYPE;

//------------------------ Shared global variables ---------------------------

// Defined in CLONK.CPP, used by CLONK_BS.CPP.
extern CNFGTYPE Conf;
extern PREFTYPE DBSP;
extern char OSTR[500];
extern BYTE CPGE;
// TODO(reconstruct): KCDef and ModeName types.

//-------------------------- Battle sequence API -----------------------------

// Defined in CLONK_BS.CPP.
BYTE InitBS(void);
void DeInitBS(void);
BYTE BattleSequence(BSSTATUS &bsa);
int  random(int num);
