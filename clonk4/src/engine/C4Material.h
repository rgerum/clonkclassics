/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Material definitions used by the landscape */

/* 4.07: each *.c4m in Material.c4g is a binary dump of C4MaterialCore
   (0x278 bytes, core version 0.5). Planet's text cores keep exactly this
   field list. */

#pragma once

#include <C4Prototypes.h>
#include <C4Id.h>

class C4MaterialCore
  {
  public:
    int32_t Ver1,Ver2;
    char Name[C4M_MaxName+1];
    int32_t Color[C4M_ColsPerMat*3];
    int32_t MapChunkType;
    int32_t Density;
    int32_t Friction;
    int32_t DigFree;
    int32_t BlastFree;
    C4ID Dig2Object;
    int32_t Dig2ObjectRatio;
    int32_t Dig2ObjectOnRequestOnly;
    C4ID Blast2Object;
    int32_t Blast2ObjectRatio;
    int32_t Blast2PXSRatio;
    int32_t Instable;
    int32_t MaxAirSpeed;
    int32_t MaxSlide;
    int32_t WindDrift;
    int32_t Inflammable;
    int32_t Incindiary;
    int32_t Extinguisher;
		int32_t Corrosive;
		int32_t Corrode;
    int32_t Soil;
    char szBlastShiftTo[C4M_MaxName+1];
    char szInMatConvert[C4M_MaxName+1];
    char szInMatConvertTo[C4M_MaxName+1];
    int32_t BelowTempConvert;
    char szBelowTempConvertTo[C4M_MaxName+1];
    int32_t AboveTempConvert;
    char szAboveTempConvertTo[C4M_MaxName+1];
		int32_t ColorAnimation;
		int32_t TempConvStrength;
		int32_t fbuf[98];
	public:
		// Port: loads the core from a memory copy of a *.c4m file, with the
		// checks of C4MaterialMap::Load (0x41e360)
		BOOL LoadFromBuffer(const BYTE *bpBuf, size_t iSize);
		BOOL Valid();
  };

CHECK_OFFSET(C4MaterialCore, Ver1,                    0x000);
CHECK_OFFSET(C4MaterialCore, Ver2,                    0x004);
CHECK_OFFSET(C4MaterialCore, Name,                    0x008);
CHECK_OFFSET(C4MaterialCore, Color,                   0x018);
CHECK_OFFSET(C4MaterialCore, MapChunkType,            0x03c);
CHECK_OFFSET(C4MaterialCore, Density,                 0x040);
CHECK_OFFSET(C4MaterialCore, Friction,                0x044);
CHECK_OFFSET(C4MaterialCore, DigFree,                 0x048);
CHECK_OFFSET(C4MaterialCore, BlastFree,               0x04c);
CHECK_OFFSET(C4MaterialCore, Dig2Object,              0x050);
CHECK_OFFSET(C4MaterialCore, Dig2ObjectRatio,         0x054);
CHECK_OFFSET(C4MaterialCore, Dig2ObjectOnRequestOnly, 0x058);
CHECK_OFFSET(C4MaterialCore, Blast2Object,            0x05c);
CHECK_OFFSET(C4MaterialCore, Blast2ObjectRatio,       0x060);
CHECK_OFFSET(C4MaterialCore, Blast2PXSRatio,          0x064);
CHECK_OFFSET(C4MaterialCore, Instable,                0x068);
CHECK_OFFSET(C4MaterialCore, MaxAirSpeed,             0x06c);
CHECK_OFFSET(C4MaterialCore, MaxSlide,                0x070);
CHECK_OFFSET(C4MaterialCore, WindDrift,               0x074);
CHECK_OFFSET(C4MaterialCore, Inflammable,             0x078);
CHECK_OFFSET(C4MaterialCore, Incindiary,              0x07c);
CHECK_OFFSET(C4MaterialCore, Extinguisher,            0x080);
CHECK_OFFSET(C4MaterialCore, Corrosive,               0x084);
CHECK_OFFSET(C4MaterialCore, Corrode,                 0x088);
CHECK_OFFSET(C4MaterialCore, Soil,                    0x08c);
CHECK_OFFSET(C4MaterialCore, szBlastShiftTo,          0x090);
CHECK_OFFSET(C4MaterialCore, szInMatConvert,          0x0a0);
CHECK_OFFSET(C4MaterialCore, szInMatConvertTo,        0x0b0);
CHECK_OFFSET(C4MaterialCore, BelowTempConvert,        0x0c0);
CHECK_OFFSET(C4MaterialCore, szBelowTempConvertTo,    0x0c4);
CHECK_OFFSET(C4MaterialCore, AboveTempConvert,        0x0d4);
CHECK_OFFSET(C4MaterialCore, szAboveTempConvertTo,    0x0d8);
CHECK_OFFSET(C4MaterialCore, ColorAnimation,          0x0e8);
CHECK_OFFSET(C4MaterialCore, TempConvStrength,        0x0ec);
CHECK_OFFSET(C4MaterialCore, fbuf,                    0x0f0);
CHECK_SIZE(C4MaterialCore, 0x278);

class C4Material: public C4MaterialCore
  {
  public:
    C4Material(); // 4.07: 0x41e2e0
  public:
    int32_t BlastShiftTo;    // Cross-mapped material values
    int32_t InMatConvert;    // mapped by C4MaterialMap::Load()
    int32_t InMatConvertTo;
    int32_t BelowTempConvertTo;
    int32_t AboveTempConvertTo;
  };

// C4Material is a runtime class (C4MaterialMap::Map stride 0x28c); its
// 1998 offsets are checked because the decompile indexes it. (A derived
// class with members is not "standard layout"; offsetof still works.)
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif
CHECK_OFFSET(C4Material, BlastShiftTo,       0x278);
CHECK_OFFSET(C4Material, InMatConvert,       0x27c);
CHECK_OFFSET(C4Material, InMatConvertTo,     0x280);
CHECK_OFFSET(C4Material, BelowTempConvertTo, 0x284);
CHECK_OFFSET(C4Material, AboveTempConvertTo, 0x288);
CHECK_SIZE(C4Material, 0x28c);
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

// 4.07: sizeof 0x8 (Game+0xbe4 = 0x44d584: Num at 0x44d584, Map at 0x44d588)
class C4MaterialMap
  {
  public:
    int Num;          // +0x0
    C4Material *Map;  // +0x4 new C4Material[Num], stride 0x28c
  public:
    // 4.07: 0x41e310
    // The same (folded) code also serves as C4TextureMap::Default; the Game
    // ctor calls it for Game.Material and Game.TextureMap.
    void Default();
    // 4.07: 0x41e330
    void Clear();
    // 4.07: 0x41e360
    // Reads every *.c4m as a binary C4MaterialCore (0x278 bytes, version
    // 0.5), then CrossMapMaterials. Returns the number of materials, 0 on
    // failure (4.07? the return value).
    int Load(C4Group &hGroup);
    // 4.07: 0x41e4a0
    int Get(const char *szMaterial); // SEqualNoCase on Name, MNone if not found
  protected:
    // 4.07: 0x41e500
    void CrossMapMaterials();
  };

const int C4M_Flat    = 0,
          C4M_TopFlat = 1,
          C4M_Smooth  = 2,
          C4M_Rough   = 3,

          // Material Density Levels

          C4M_Solid     = 50,
          C4M_SemiSolid = 25,
          C4M_Liquid    = 25;

const int MNone = -1;

// Material indices looked up by name in C4Game::EnumerateMaterials (0x4126c0).
// Initialized data in the 1998 image (-1 until the materials are loaded).
extern int MVehic,   // 4.07: 0x445f94 "Vehicle"
           MTunnel,  // 4.07: 0x445f98 "Tunnel"
           MWater,   // 4.07: 0x445f9c "Water"
           MSnow,    // 4.07: 0x445fa0 "Snow"
           MEarth,   // 4.07: 0x445fa4 "Earth"
           MGranite, // 4.07: 0x445fa8 "Granite"
           MSand;    // 4.07: 0x445fac "Sand" (4.07? set but never read)

// Not out of line in 4.07: the decompile inlines Planet's MatValid, MatDensity
// and Mat2PixCol everywhere as
//   MatValid(m):   (m>=0) && (m<=Game.Material.Num-1)
//   Mat2PixCol(m): MatValid(m) ? m*C4M_ColsPerMat+GBM : 0  (C4Landscape.h)
//   MatDensity(m): MatValid(m) ? Game.Material.Map[m].Density : 0
// They need C4Game, so they are left to the implementation (C4Wrappers style).
