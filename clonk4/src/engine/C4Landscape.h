/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Handles landscape and sky */

/* 4.07: the landscape is mostly global. Only the material counting part of
   Planet's C4Landscape is an object (Game.Landscape at Game+0x4060 =
   0x450a00: Default/ScenarioInit/Execute/ExecuteScan are __thiscall). All
   other landscape functions are __cdecl and work on globals (Width, Height,
   Surface, QBAPointer ... between 0x4837b0 and 0x483878, and the surface at
   0x494304). They are static members here, so the 4.07 names stay and calls
   read as Planet's (C4Landscape::GetPix or Game.Landscape.GetPix).

   4.07 has no Map surface, Mode, MapZoom member, Gravity or Open flags in
   the landscape: the Open flags are read from (and ScanSideOpen writes
   into) Game.C4S.Landscape, gravity is the global GravAccel (C4Movement.h).
   The pixel encoding is Planet's: GBM (128) and up are materials, 3 colors
   per material, IFT (64) marks "in front of tunnel", sky colors 104..123. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

const BYTE GBM = 128,
           GBM_ColNum = 64,
           IFT = GBM_ColNum;

const BYTE CSkyDef1=104,CSkyDef2=123; // 4.07: ClearPix clamps sky pixels to 0x68..0x7b

// 4.07: sizeof 0xb4 (Game+0x4060; the next member, Game.TextureMap, is at +0x4114)
class C4Landscape
  {
  public:
    DWORD MatCount[C4MaxMaterial];       // +0x00
    BOOL MatCountValid;                  // +0x54
    int ScanX,ScanSpeed;                 // +0x58, +0x5c
    int ScanMatCount[C4MaxMaterial];     // +0x60
  public:
    // Globals (static members; 1998 addresses)
    static int Width;                    // 4.07: 0x48380c (GBackWdt)
    static int Height;                   // 4.07: 0x4837b0 (GBackHgt)
    static SURFACE Surface;              // 4.07: 0x494304
    static BYTE *QBAPointer;             // 4.07: 0x483874 locked Surface while LockQBA
    static int QBAPitch;                 // 4.07: 0x48386c
    // 4.07: counted globally (Planet counts per digging object)
    static int DigMatCount[C4MaxMaterial];   // 4.07: 0x4837b8
    static int BlastMatCount[C4MaxMaterial]; // 4.07: 0x483818
  public:
    // 4.07: 0x41bc10
    void Default();
    // 4.07: 0x41bc40
    void ScenarioInit();
    // 4.07: 0x41bc80
    void Execute();
    // 4.07: 0x41bca0
    void ClearScanMatCount();
    // 4.07: 0x41be90
    // Writes Game.C4S.Landscape.LeftOpen/RightOpen (Planet: Landscape.LeftOpen/RightOpen).
    static void ScanSideOpen();
  protected:
    // 4.07: 0x41bcb0
    void ExecuteScan();

  public:
    // 4.07: 0x412800
    // Landscape.bmp from the scenario or CreateMap; Width/Height from the map
    // size times C4S.Landscape.MapZoom (at least 640x480, Width&~7); Sky.Init.
    static BOOL Init();
    // 4.07: 0x4129a0
    static BOOL LockQBA();
    // 4.07: 0x4129d0
    static void UnLockQBA();
    // 4.07: 0x412a00
    static BYTE GetPix(int x, int y);
    // 4.07: 0x412ae0
    // Also adds the pixel to the landscape update region (UpdateLandscapePix).
    static BOOL SetPix(int x, int y, BYTE npix);
    // 4.07: 0x412b70
    static BOOL CheckInstability(int tx, int ty);
    // 4.07: 0x412c00
    static void CheckInstabilityRange(int tx, int ty);
    // 4.07: 0x412c40
    static void ClearPix(int tx, int ty); // 4.07? Planet returns BOOL; the result is SetPix's and unused
    // 4.07: 0x412d10
    static int DigFreePix(int tx, int ty);
    // 4.07: 0x412da0
    static int ShakeFreePix(int tx, int ty);
    // 4.07: 0x412e50
    static int BlastFreePix(int tx, int ty, int grade);
    // 4.07: 0x412fc0
    // 4.07 only (Planet: C4Object::DigOutMaterialCast): creates Dig2Object for
    // every material whose DigMatCount reached Dig2ObjectRatio.
    static void DigMaterial2Objects(int tx, int ty, BOOL fRequest);
    // 4.07: 0x413070
    static void DigFree(int tx, int ty, int rad, BOOL fRequest=FALSE);
    // 4.07: 0x413130
    static void ShakeFree(int tx, int ty, int rad);
    // 4.07: 0x4131b0
    static void DigFreeRect(int tx, int ty, int wdt, int hgt, BOOL fRequest); // fRequest: Planet's dig request (Action.Data); passed, but 4.07 never reads it
    // 4.07: 0x413210
    static void DigFreeMat(int tx, int ty, int wdt, int hgt, int mat);
    // 4.07: 0x413440
    static void BlastFree(int tx, int ty, int rad, int grade);
    // 4.07: 0x413570
    // Also adds the rect to the landscape update region (UpdateLandscapeRect).
    static void DrawMaterialRect(int mat, int tx, int ty, int wdt, int hgt);
    // 4.07: 0x413820
    static void RaiseTerrain(int tx, int ty, int wdt);
    // 4.07: 0x413930
    static int AreaSolidCount(int x, int y, int wdt, int hgt);
    // 4.07: 0x413a00
    static void FindMatTop(int mat, int &x, int &y);
    // 4.07: 0x413c30
    static int ExtractMaterial(int fx, int fy);
    // 4.07: 0x413cd0
    static BOOL InsertMaterial(int mat, int tx, int ty);
    // 4.07: 0x414060
    static BOOL FindMatPath(int &fx, int &fy, int ydir, int mdens, int mslide);
    // 4.07: 0x414380
    static BOOL FindMatSlide(int &fx, int &fy, int ydir, int mdens, int mslide);
    // 4.07: 0x4146b0
    static BOOL Incinerate(int x, int y);
  protected:
    // Map to landscape. 4.07 always zooms the whole map (no segments or
    // clipping as in Planet) and draws on the global DDrawX target surface.
    // 4.07: 0x411d80
    // Uses rand() (Planet: ChunkyRandom).
    static void DrawChunk(int tx, int ty, int wdt, int hgt, BYTE mcol, BYTE top_rough, BYTE side_rough);
    // 4.07: 0x411f70
    static void DrawSmoothOChunk(int tx, int ty, int wdt, int hgt, BYTE mcol, BYTE flip);
    // 4.07: 0x412050
    static void ChunkOZoom(SURFACE sfcMap, SURFACE sfcLandscape, int iTexture, int iMaterial);
    // 4.07: 0x4123a0
    // dwpTextureUsage is DWORD[128].
    static BOOL GetTexUsage(SURFACE sfcMap, DWORD *dwpTextureUsage);
    // 4.07: 0x412440
    static BOOL TexOZoom(SURFACE sfcMap, SURFACE sfcLandscape, DWORD *dwpTextureUsage, C4TextureMap &rTextureMap);
    // 4.07: 0x412590
    // Tiles Sky.Surface over the whole landscape surface.
    static void SkyToLandscape();
    // 4.07: 0x4125c0
    static BOOL MapToLandscape(SURFACE sfcMap, C4TextureMap &rTextureMap);
    // 4.07: 0x412620
    // C4S.Landscape.GetMapSize, CreateSurface, C4MapCreator::Create.
    static SURFACE CreateMap(C4TextureMap &rTextureMap);
  };

// 4.07: 0x4137d0
// Also inlined at most call sites (with the material count check:
// (col&0x3f) > Game.Material.Num*3-1 gives MNone).
int PixCol2Mat(BYTE pixc);

/* 4.07: the landscape update region. The viewports redraw only the parts of
   the landscape that changed; SetPix and DrawMaterialRect report changes
   through these into the global C4UpdateList at 0x48b5b8 (C4Viewport.h). */

// 4.07: 0x419750
void UpdateLandscapeRect(int tx, int ty, int wdt, int hgt);
// 4.07: 0x419790
void UpdateLandscapePix(int tx, int ty);

/* Some global landscape functions */

// 4.07: 0x425120
BOOL AboveSemiSolid(int &rx, int &ry);
// 4.07: 0x4252b0
BOOL AboveSolid(int &rx, int &ry);
// 4.07: 0x425510
BOOL SemiAboveSolid(int &rx, int &ry);
// 4.07: 0x425770
BOOL FindLiquidHeight(int cx, int &ry, int hgt);
// 4.07: 0x425940
BOOL FindSolidGround(int &rx, int &ry, int width);
// 4.07: 0x425a50
BOOL FindSurfaceLiquid(int &rx, int &ry, int width, int height);
// 4.07: 0x425ce0
BOOL FindLiquid(int &rx, int &ry, int width, int height);
// 4.07: 0x425dc0
BOOL FindLevelGround(int &rx, int &ry, int width, int hrange);
// 4.07: 0x426010
BOOL FindConSiteSpot(int &rx, int &ry, int wdt, int hgt, DWORD category, int hrange=-1);
// 4.07: 0x426380
// ForLine with the static PathFreePix callback (0x4262f0, not split out by Ghidra).
BOOL PathFree(int x1, int y1, int x2, int y2, int *ix=NULL, int *iy=NULL);
