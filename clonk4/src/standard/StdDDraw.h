/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A wrapper to DirectDraw */

/* 4.07: "DDrawX" is a set of free functions on globals, not Planet's
   CStdDDraw class (the TSV still names them CStdDDraw::). Text is drawn
   with GDI (ExtTextOut on the back surface's DC) in the font made by
   InitFont, not with a bitmap font. Two clippers exist: the DirectDraw
   clipper on the back surface (SetPrimaryClipper, for blits) and the
   software clip rectangle of the pixel primitives (SetDrawClipper); the
   viewport code always sets both.

   Port: the DirectDraw surface becomes an opaque 8-bit paletted surface
   that src/platform implements. Names and signatures stay as in 4.07. */

#pragma once

#include <Platform.h>
#include <StdWindows.h>

typedef struct StdSurface *SURFACE;

const int MaxResX = 1024, MaxResY = 768; // 4.07: Config.Graphics.Resolution 0..3 (320x200 to 1024x768)

const int ALeft=0,ACenter=1,ARight=2; // StringOut byForm

// Polygon edge (Allegro), 0x1c bytes; DrawPolygon keeps 20 of them in a
// static buffer and allocates more for larger polygons.
struct CPolyEdge
  {
  int top;          // +0x00
  int bottom;       // +0x04
  int x;            // +0x08 16.16 fixed
  int dx;           // +0x0c
  int w;            // +0x10
  CPolyEdge *prev;  // +0x14
  CPolyEdge *next;  // +0x18
  };

const int DDrawMaxStaticPolyEdges = 20; // invented name (DrawPolygon: iNum<0x15 uses the static buffer)

//------------------------------- Globals ---------------------------------------

// Port: the DirectDraw clip list (RGNDATA with one rect) is not needed.
extern RECT TextClipRect;                 // 4.07: 0x44aca0 ExtTextOut clip (SetTextClipper/NoTextClipper)
extern int ResX;                          // 4.07: 0x44acb0
extern int ResY;                          // 4.07: 0x44acb4
extern int SurfacesCreated;               // 4.07: 0x44acb8
extern int SurfacesDestroyed;             // 4.07: 0x44acbc
extern int SurfacesActive;                // 4.07: 0x44acc0
extern int SurfaceMemory;                 // 4.07: 0x44acc4 sum of wdt*hgt of live surfaces
extern LPDIRECTDRAW lpDirectDraw;         // 4.07: 0x44acc8
extern SURFACE lpDDSPrimary;              // 4.07: 0x44accc the DirectDraw primary (Clear, PageFlip)
extern SURFACE lpDDSBack;                 // 4.07: 0x44acd0 the attached back buffer (clipper, font DC)
extern LPDIRECTDRAWPALETTE lpPalette;     // 4.07: 0x44acd4
extern LPDIRECTDRAWCLIPPER lpClipper;     // 4.07: 0x44acd8
extern SURFACE lpPrimary;                 // 4.07: 0x44acdc copy of lpDDSPrimary for the engine (SfcCall restores it)
extern SURFACE lpBack;                    // 4.07: 0x44ace0 copy of lpDDSBack for the engine (text DC)
extern SURFACE lpTarget;                  // 4.07: 0x44ace4 current drawing target (lpPrimary or lpBack); name invented.
                                          //   TextOut/StringOut/DrawPolygon draw to it
extern HFONT hFont;                       // 4.07: 0x44ace8 (InitFont; deleted in DeInitDirectDraw)

extern int ClipX1;                        // 4.07: 0x4458cc software clip (SetDrawClipper; INT_MIN)
extern int ClipX2;                        // 4.07: 0x4458d0 (INT_MAX)
extern int ClipY1;                        // 4.07: 0x4458d4 (INT_MIN)
extern int ClipY2;                        // 4.07: 0x4458d8 (INT_MAX)
extern int TextLineHeight;                // 4.07: 0x4458dc cached height of "X" (-1 = not measured); name invented

extern int PatWdtMod;                     // 4.07: 0x44b350 PatWdt-1
extern int PatHgtMod;                     // 4.07: 0x44b35c PatHgt-1
extern int PatWdt;                        // 4.07: 0x44b364
extern CPolyEdge PolyEdgeBuffer[DDrawMaxStaticPolyEdges]; // 4.07: 0x44b368 (static in StdDDraw.cpp)
extern BYTE *Pattern;                     // 4.07: 0x44b598 (DefinePattern; power-of-2 sizes only)
extern BYTE *GLSBuffer;                   // 4.07: 0x44b59c (LockSurfaceGlobal)

//------------------------------- Functions -------------------------------------

// 4.07: 0x401060 (not inlined in 4.07)
void SetRect(RECT &rect, int left, int top, int right, int bottom);

// General
// 4.07: 0x401080 (TSV: CStdDDraw::Clear) 4.07? name invented after DeInitDirectInput; a free Clear() would
// collide with the members of the calling C4Engine::Clear
void DeInitDirectDraw();
// 4.07: 0x401120 (TSV: CStdDDraw::CreateDirectDraw) also sets the cooperative level (0x11) and the 8-bit display mode
// (the disassembly shows InitDirectDraw passing its three arguments)
BOOL CreateDirectDraw(HWND hWnd, int iResX, int iResY);
// 4.07: 0x4011a0 (TSV: CStdDDraw::CreatePrimarySurfaces) primary+back, palette and clipper
BOOL CreatePrimarySurfaces();
// 4.07: 0x401300 (TSV: CStdDDraw::Init) 4.07? name invented after InitDirectInput; fullscreen only
BOOL InitDirectDraw(HWND hWnd, int iResX, int iResY);
// 4.07: 0x401440 (TSV: CStdDDraw::InitFont) GDI font, size*16/10 scaled by ResY/480
BOOL InitFont(const char *szFontName, int iSize);
// 4.07: 0x4014d0 (TSV: CStdDDraw::SfcCall) 1 done, 0 retry, -1 failed
int SfcCall(HRESULT ddrval);
// 4.07: 0x401870 (TSV: CStdDDraw::PageFlip)
void PageFlip();

// Surfaces
// 4.07: 0x401510 (TSV: CStdDDraw::SurfaceSetColorKey)
BOOL SurfaceSetColorKey(SURFACE sfcSurface, BYTE byCol);
// 4.07: 0x401570 (TSV: CStdDDraw::CreateSurface) colour key 0; counts SurfacesCreated/Active/Memory
SURFACE CreateSurface(int iWdt, int iHgt);
// 4.07: 0x401630 (TSV: CStdDDraw::DestroySurface)
void DestroySurface(SURFACE sfcSurface);
// 4.07: 0x401690 (TSV: CStdDDraw::WipeSurface) colour fill 0
BOOL WipeSurface(SURFACE sfcSurface);
// 4.07: 0x401700 (TSV: CStdDDraw::DuplicateSurface)
SURFACE DuplicateSurface(SURFACE sfcSurface);
// 4.07: 0x4018b0 (TSV: CStdDDraw::LockSurface)
BYTE *LockSurface(SURFACE sfcSurface, int &lPitch, int *lpSfcWdt=NULL, int *lpSfcHgt=NULL);
// 4.07: 0x401950 (TSV: CStdDDraw::UnLockSurface)
void UnLockSurface(SURFACE sfcSurface);
// 4.07: 0x401960 (TSV: CStdDDraw::GetSurfaceSize)
BOOL GetSurfaceSize(SURFACE sfcSurface, int &iWdt, int &iHgt);
// 4.07: 0x407df0 locks into GLSBuffer unless it is already locked
BYTE *LockSurfaceGlobal(SURFACE sfcTarget);
// 4.07: 0x407e20
BOOL UnLockSurfaceGlobal(SURFACE sfcTarget);
// 4.07: 0x407f50 (TSV: CStdDDraw::SurfaceShiftColorRange)
void SurfaceShiftColorRange(SURFACE sfcSfc, int iRngLo, int iRngHi, int iShift);
// 4.07: 0x408000 (TSV: CStdDDraw::SurfaceShiftColor) = ShiftColorRange(0,255)
void SurfaceShiftColor(SURFACE sfcSfc, int iShift);
// 4.07: 0x408020 (TSV: CStdDDraw::SurfaceAllowColor)
void SurfaceAllowColor(SURFACE sfcSfc, BYTE iRngLo, BYTE iRngHi, BOOL fAllowZero=FALSE);

// Palette
// 4.07: 0x401770 (TSV: CStdDDraw::SetPrimaryPalette) 256 RGB triplets
BOOL SetPrimaryPalette(BYTE *pBuf);

// Clippers
// 4.07: 0x4017d0 (TSV: CStdDDraw::SetPrimaryClipper) DirectDraw clipper on the back surface; x2,y2 inclusive
BOOL SetPrimaryClipper(int iX1, int iY1, int iX2, int iY2);
// 4.07: 0x401860 (TSV: CStdDDraw::NoPrimaryClipper)
BOOL NoPrimaryClipper();
// 4.07: 0x407770 (TSV: CStdDDraw::SetPrimaryClipper) 4.07? name invented: same name and parameters as
// 0x4017d0 in the TSV; only stores ClipX1..ClipY2 for the pixel primitives
void SetDrawClipper(int iX1, int iY1, int iX2, int iY2);
// 4.07: 0x4077a0 (TSV: CStdDDraw::NoPrimaryClipper) 4.07? name invented, see SetDrawClipper
void NoDrawClipper();
// 4.07: 0x402280 (TSV: CStdDDraw::SetTextClipper)
void SetTextClipper(int iX, int iY, int iWdt, int iHgt);
// 4.07: 0x4022b0 (TSV: CStdDDraw::NoTextClipper) 0,0,ResX,ResY
void NoTextClipper();

// Blit
// 4.07: 0x4019d0 (TSV: CStdDDraw::BlitFast)
BOOL BlitFast(SURFACE sfcSource, int fx, int fy,
              SURFACE sfcTarget, int tx, int ty, int wdt, int hgt);
// 4.07: 0x401a60 (TSV: CStdDDraw::Blit)
BOOL Blit(SURFACE sfcSource, int fx, int fy, int fwdt, int fhgt,
          SURFACE sfcTarget, int tx, int ty, int twdt, int thgt,
          BOOL fSrcColKey=FALSE);
// 4.07: 0x401b20 (TSV: CStdDDraw::BlitRotate) iAngle in 1/100 degrees
BOOL BlitRotate(SURFACE sfcSource, int fx, int fy, int fwdt, int fhgt,
                SURFACE sfcTarget, int tx, int ty, int twdt, int thgt,
                int iAngle);
// 4.07: 0x401db0 (TSV: CStdDDraw::BlitSurface)
BOOL BlitSurface(SURFACE sfcSurface, SURFACE sfcTarget, int tx, int ty);
// 4.07: 0x401e70 (TSV: CStdDDraw::BlitSurfaceTile) no offset/colour key parameters in 4.07
BOOL BlitSurfaceTile(SURFACE sfcSurface, SURFACE sfcTarget, int iToX, int iToY, int iToWdt, int iToHgt);

// Text (GDI, up to '|'; '|' separates lines)
// 4.07: 0x402310 (TSV: CStdDDraw::TextExtent) one line. 4.07? the pointer parameters keep it apart
// from the multi-line TextExtent (0x408590); in 1998 they were LONG* against int*
BOOL TextExtent(const char *szString, LONG *lpWdt, LONG *lpHgt);
// 4.07: 0x4023a0 (TSV: CStdDDraw::StringOut) one line on sfcDest; iBCol -1 = transparent;
// byForm ALeft/ACenter/ARight; clipped to TextClipRect
BOOL StringOut(SURFACE sfcDest, const char *szText, int iTx, int iTy, int iFCol, int iBCol, BYTE byForm);
// 4.07: 0x408450 (TSV: CStdDDraw::TextHeight) cached line height; a non-zero argument only resets the cache
int TextHeight(const char *szText=NULL);
// 4.07: 0x408490 (TSV: CStdDDraw::StringOut) one line on lpTarget
BOOL StringOut(const char *szText, int iTx, int iTy, int iFCol, int iBCol, BYTE byForm);
// 4.07: 0x4084c0 (TSV: CStdDDraw::StringOutShadow) iShadowCol at +1,+1, then iFCol; name invented
void StringOutShadow(const char *szText, int iTx, int iTy, int iFCol, int iShadowCol, BYTE byForm);
// 4.07: 0x408510 (TSV: CStdDDraw::TextOut) all lines on lpTarget (shadowed: iBCol is the shadow colour)
void TextOut(const char *szText, int iTx, int iTy, int iFCol, int iBCol, BYTE byForm, BOOL fShadow);
// 4.07: 0x408590 (TSV: CStdDDraw::TextExtent) all lines: widest line, summed height
void TextExtent(const char *szText, int &rWdt, int &rHgt);

// Drawing (clipped to ClipX1..ClipY2)
// 4.07: 0x407660 (TSV: CStdDDraw::DefinePattern)
BOOL DefinePattern(SURFACE sfcSource);
// 4.07: 0x407750 (TSV: CStdDDraw::NoPattern)
void NoPattern();
// 4.07: 0x4077c0 (TSV: CStdDDraw::SetPixel)
BOOL SetPixel(SURFACE sfcDest, int tx, int ty, BYTE col);
// 4.07: 0x407870 (TSV: CStdDDraw::GetPixel)
BYTE GetPixel(SURFACE sfcSource, int fx, int fy);
// 4.07: 0x4078f0 (TSV: CStdDDraw::DrawBox) uses Pattern if defined; clipped to the surface only (not ClipX1..)
void DrawBox(SURFACE sfcDest, int iX1, int iY1, int iX2, int iY2, BYTE byCol);
// 4.07: 0x407ab0 (TSV: CStdDDraw::DrawHorizontalLine)
void DrawHorizontalLine(SURFACE sfcDest, int x1, int x2, int y, BYTE col);
// 4.07: 0x407c20 (TSV: CStdDDraw::DrawVerticalLine)
void DrawVerticalLine(SURFACE sfcDest, int x, int y1, int y2, BYTE col);
// 4.07: 0x407d80 (TSV: CStdDDraw::DrawFrame)
void DrawFrame(SURFACE sfcDest, int x1, int y1, int x2, int y2, BYTE col);
// 4.07: 0x407ef0 (TSV: CStdDDraw::DrawLine) ForLine with DLineSPix (0x407e50, not a separate function in the TSV)
BOOL DrawLine(SURFACE sfcTarget, int x1, int y1, int x2, int y2, BYTE byCol);
// 4.07: 0x4080f0 (TSV: CStdDDraw::DrawPolygon) on lpTarget; ipVtx holds iNum x,y pairs
void DrawPolygon(int iNum, int *ipVtx, BYTE byCol);

// Polygon helpers (static in StdDDraw.cpp)
// 4.07: 0x408300
void fill_edge_structure(CPolyEdge *edge, int *i1, int *i2);
// 4.07: 0x4083a0
CPolyEdge *add_edge(CPolyEdge *list, CPolyEdge *edge, int sort_by_x);
// 4.07: 0x408420
CPolyEdge *remove_edge(CPolyEdge *list, CPolyEdge *edge);

// The engine's handler for lost surfaces (C4GraphicsSystem.cpp, 0x4194f0); SfcCall calls it.
void OnSurfaceRestore();
