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

// Round settings and results handed to BattleSequence(). 66 bytes in the
// 16 bit original (the name pointers were 4 byte far pointers). DBSA
// (menus, 2729:4b4c) and BSA (battle sequence, 2729:3788). The comments give
// the offset in the original.
typedef struct {
  BYTE mode;            // +00 game mode, index into ModeName (1..4)
  BYTE aborted;         // +01 set when the round was aborted from SeqOptions
  int  round;           // +02 round number
  int  playtime;        // +04 playing time in seconds (result)
  char *pn1, *pn2;      // +06 +0a player names
  BYTE col1, col2;      // +0e +0f player colors
  int  cstr1, cstr2;    // +10 +12 captain strength, >0 while alive (result)
  int  clonks1, clonks2;// +14 +16 crew size
  int  gain1, gain2;    // +18 +1a clonks bought and wipfs rescued (result)
  int  sh1, sh2;        // +1c +1e castle heights (result)
  int  rain;            // +20 rainfall 0..20000
  int  lightning;       // +22 lightning 0..8
  int  comet;           // +24 comet 0..8
  int  trees;           // +26
  int  rocks;           // +28 rocks in the ground
  int  gold;            // +2a gold in the ground (Gold Mine counts it down)
  int  flint;           // +2c flint stones
  int  zapnests;        // +2e zap nests 0..10
  int  zupnests;        // +30 zup nests 0..10
  int  loam;            // +32
  int  w34;             // +34 unused
  int  monsters;        // +36 monsters 0..5 (live count during the round)
  int  wipfs;           // +38 wipfs (live count during the round)
  BYTE winter;          // +3a snow instead of rain
  BYTE cavewipfs;       // +3b wipfs buried in caves
  BYTE cat1, cat2;      // +3c +3d catapult type (2 = fast)
  BYTE car1, car2;      // +3e +3f lorry
  BYTE castle1, castle2;// +40 +41 castle
} BSSTATUS;

// Preferences (DBSP, 2729:4b8e). 10 bytes in the original.
typedef struct {
  int  exprad;        // +00 Explosion rds 5..25
  int  wipfjump;      // +02 Wipf jump prb 4..50
  int  bridgelen;     // +04 Bridge length 5..20
  BYTE smoke;         // +06 smoke on/off
  BYTE caploadind;    // +07 Captain-Load indicator flag
  int  speed;         // +08 Game Speed 1..10
} PREFTYPE;

// Configuration (Conf, 2729:4d8e), saved as CLONK.CFG. 63 bytes.
#pragma pack(push,1) // Port: keep the CLONK.CFG layout of the DOS version
typedef struct {
  BYTE id[3];         // +00 'C','F','G'
  char kcom[20];      // +03 key commands, 10 per player: captain left/stop/
                      //     right, crew left/stop/right, jump, throw, dig, retreat
  BYTE sfxa;          // +17 sound: 0 off, 1 CT-VOICE, 2 timer (DSP)
  WORD sprt, sirq;    // +18 +1a SoundBlaster base port and IRQ
  char sbpath[31];    // +1c SoundBlaster directory (for DRV\CT-VOICE.DRV)
  WORD regd1, regd2;  // +3b +3d registration code 0x5562 0x8596
} CNFGTYPE;
#pragma pack(pop)
static_assert(sizeof(CNFGTYPE)==63,"CLONK.CFG layout");

//------------------------ Shared global variables ---------------------------

// Defined in CLONK.CPP, used by CLONK_BS.CPP.
extern CNFGTYPE Conf;
extern PREFTYPE DBSP;
extern char OSTR[500];
extern BYTE CPGE;
extern const char *KCDef[10];   // names of the key commands
extern const char *ModeName[5]; // "Tutorial" "Melee" "Gold Mine" "Monsterkill" "Wipf rescue"

//-------------------------- Battle sequence API -----------------------------

// Defined in CLONK_BS.CPP.
BYTE InitBS(void);
void DeInitBS(void);
BYTE BattleSequence(BSSTATUS &bsa);
int  random(int num);

// Defined in CLONK.CPP, used by the battle sequence.
int  Difficulty(BSSTATUS &bsa); // level of difficulty in percent
void SetPreferences(void);
