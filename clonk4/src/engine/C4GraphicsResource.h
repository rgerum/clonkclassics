/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Loads all standard graphics from Graphics.c4g */

/* 4.07: no C4GraphicsResource object. Init and Clear are cdecl on the
   globals below and kept as static members (see C4GraphicsSystem.h).
   Graphics.c4g is opened into Game.GraphicsFile (the third C4Group of
   C4Game, Game+0x35028 = 0x4819c8) and stays open until Clear.
   Facet names follow Planet's C4GraphicsResource where the graphic
   matches; the rest are named after their use (4.07?). The landscape and
   sky surfaces (0x494304, 0x494308) sit in the same block but belong to
   C4Landscape.h/C4Sky.h; Clear destroys them too. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>
#include <C4Facet.h>

const int C4MaxEffectType = 3; // Blast, Smoke, Bubble

// 768 bytes of C4.pal (6-bit values <<2 after loading); colors 128+ are the
// material colors (ColorAnimation), 0x68..0x7b the sky
extern BYTE GamePalette[3*256];      // 4.07: 0x493398

// Resource.bmp
extern C4Facet fctConstruction;      // 4.07: 0x493338 (0,0,40,40) menu symbol 1
extern C4Facet fctResource0x493350;  // 4.07: 0x493350 (0,110,17,15) 4.07?: set, never read
extern C4Facet fctOptions;           // 4.07: 0x493368 (152,110,20,20) bridge options and menu symbol phases 4.07?
extern C4Facet fctMagic;             // 4.07: 0x493380 (230,0,25,34)
extern C4Facet fctArrow;             // 4.07: 0x493d88 (80,0,17,25) buy/sell/activate/take arrows, 4 phases 4.07?
extern C4Facet fctScore;             // 4.07: 0x493da0 (281,0,39,18)
extern C4Facet fctFlag;              // 4.07: 0x493db8 (84,40,24,20) phase = player color
extern C4Facet fctSelectMark;        // 4.07: 0x493de8 (16,40,16,20)
extern C4Facet fctCursor;            // 4.07: 0x493e30 (32,40,9,13)
extern C4Facet fctConSign;           // 4.07: 0x493e48 (0,50,16,16)
extern C4Facet fctCaptain;           // 4.07: 0x493ea0 (33,54,12,10)
extern C4Facet fctEnergy;            // 4.07: 0x4941e8 (68,41,11,17)
extern C4Facet fctWealth;            // 4.07: 0x494218 (180,40,24,20)
extern C4Facet fctStatusGraphic;     // 4.07: 0x494230 (0,70,250,40) drawn onto fctStatus
extern C4Facet fctSurrender;         // 4.07: 0x494278 (120,125,30,20)
extern C4Facet fctBridge;            // 4.07: 0x494290 (40,0,40,40) menu symbol 2
extern C4Facet fctResource0x4942a8;  // 4.07: 0x4942a8 (0,120,40,40) 4.07?: set, never read
extern C4Facet fctHome;              // 4.07: 0x4942c0 (0,125,30,20) phase = color; hostility phases 1/4 4.07?
extern C4Facet fctInside;            // 4.07: 0x4942d8 (50,40,17,20) contained-in symbol
extern C4Facet fctMain;              // 4.07: 0x4942f0 (160,0,35,25) main menu, 2 phases
// Control.bmp
extern C4Facet fctKeyboard;          // 4.07: 0x493320 (0,0,80,36) phase = keyboard set
extern C4Facet fctGamepad;           // 4.07: 0x494200 (0,156,80,36) phase = gamepad
extern C4Facet fctKey;               // 4.07: 0x4941d0 (0,92,64,64) key background, phase = pressed
extern C4Facet fctCommand;           // 4.07: 0x494248 (0,60,32,32) phase = control
// Whole bitmaps
extern C4Facet fctWood;              // 4.07: 0x493dd0 Wood.bmp, panel background tile
extern C4Facet fctPlank;             // 4.07: 0x493e00 Plank.bmp
extern C4Facet fctRank;              // 4.07: 0x493e18 Ranks.bmp, 16x16
extern C4Facet fctEffect[C4MaxEffectType]; // 4.07: 0x493e60 Blast.bmp (40), Smoke.bmp (32), Bubble.bmp (1)
extern C4Facet fctFire;              // 4.07: 0x494260 Fire.bmp (48)

extern SURFACE sfcResource;          // 4.07: 0x494310
extern SURFACE sfcControl;           // 4.07: 0x494314
extern SURFACE sfcBlast;             // 4.07: 0x494318
extern SURFACE sfcSmoke;             // 4.07: 0x49431c
extern SURFACE sfcBubble;            // 4.07: 0x494320
extern SURFACE sfcFire;              // 4.07: 0x494324
extern SURFACE sfcWood;              // 4.07: 0x494328
extern SURFACE sfcPlank;             // 4.07: 0x49432c
extern SURFACE sfcRanks;             // 4.07: 0x494330
extern int RankCount;                // 4.07: 0x494334 phases in fctRank (24)

// Loads szName (default extension bmp) from hGroup; sets *pFacet to the
// surface, iWdt x iHgt (the whole surface if either is negative)
// 4.07: 0x419b90
SURFACE LoadGraphicsFacet(C4Group &hGroup, const char *szName, C4Facet *pFacet, int iWdt, int iHgt);

class C4GraphicsResource
  {
  public:
    // 4.07: 0x419c40
    static BOOL Init();
    // 4.07: 0x41a0e0
    static void Clear();
  };
