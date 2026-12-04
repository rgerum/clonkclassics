/* Port: the in-memory DirectDraw that replaces <DDraw.h> and GDI for the
   4.07 DDrawX functions (StdDDraw.cpp, StdFont.cpp, C4Facet.cpp,
   C4SurfaceFile.cpp) and the SDL back end (SdlVideo.cpp).

   A DirectDraw surface becomes an 8-bit paletted buffer in memory. The
   few COM methods 4.07 calls on surfaces, clippers and palettes become
   free functions with the DirectDraw semantics the engine relies on:
   - Blt clips to the clipper attached to the target; without a clipper a
     target rectangle outside the surface fails (DDERR_INVALIDRECT) and
     nothing is drawn. Source rectangles must lie inside the source.
   - BltFast never clips and fails on a target with a clipper.
   - DDBLT_KEYSRC skips the pixels equal to the source's colour key.
   - Flip swaps the pixel buffers of the primary and its back buffer.
   The surfaces live entirely in memory, so 4.07's lost-surface handling
   (SfcCall) never triggers. Everything runs on the main thread.

   The primary is shown by a video back end (SdlVideo.cpp) that registers
   itself in DDrawVideo. Without one (tools, tests) the surfaces still
   work, they are just not shown. */

#pragma once

#include <Platform.h>
#include <StdWindows.h>
#include <StdDDraw.h>

// DirectDraw result codes (MAKE_DDHRESULT) and flags 4.07 uses
#define DD_OK                  0
#define DDERR_INVALIDOBJECT    ((HRESULT)0x88760082)
#define DDERR_INVALIDRECT      ((HRESULT)0x88760096)
#define DDERR_NOCOLORKEY       ((HRESULT)0x887600D7)
#define DDERR_SURFACELOST      ((HRESULT)0x887601C2)
#define DDERR_WASSTILLDRAWING  ((HRESULT)0x8876021C)
#define DDERR_BLTFASTCANTCLIP  ((HRESULT)0x8876023E)
#define DDERR_OUTOFMEMORY      ((HRESULT)0x8007000E)

#define DDBLT_COLORFILL        0x00000400
#define DDBLT_KEYSRC           0x00008000
#define DDBLTFAST_NOCOLORKEY   0x00000000
#define DDBLTFAST_SRCCOLORKEY  0x00000001

// IDirectDrawClipper with a one-rectangle clip list (right/bottom exclusive)
struct IDirectDrawClipper
  {
  BOOL fClipList;
  RECT ClipRect;
  };

// IDirectDrawPalette: PALETTEENTRY peRed, peGreen, peBlue, peFlags
struct IDirectDrawPalette
  {
  BYTE Entries[256][4];
  };

// IDirectDraw (no state)
struct IDirectDraw
  {
  int iDisplayWdt, iDisplayHgt;
  };

// IDirectDrawSurface
struct StdSurface
  {
  int Wdt, Hgt, Pitch;
  BYTE *Bits;                       // Pitch*Hgt bytes, top-down
  BOOL fColorKey;                   // DDCKEY_SRCBLT set
  BYTE ColorKey;
  IDirectDrawClipper *Clipper;      // attached clipper (not owned)
  IDirectDrawPalette *Palette;      // attached palette (primary only)
  StdSurface *BackBuffer;           // flip chain: the primary's attached back buffer
  BOOL fPrimary;
  int LockCount;
  };

//------------------------------ Surface methods ------------------------------

// IDirectDraw::CreateSurface for an offscreen 8-bit surface. Port: works
// without lpDirectDraw too (tools and tests load bitmaps headless).
HRESULT DDCreateSurface(int iWdt, int iHgt, SURFACE *lpSurface);
// IDirectDraw::CreateSurface for the primary with one attached back buffer
HRESULT DDCreatePrimary(int iWdt, int iHgt, SURFACE *lpPrimary);
// IDirectDrawSurface::Release (also releases an attached back buffer)
void DDSurfaceRelease(SURFACE sfcSurface);
HRESULT DDSurfaceGetAttachedSurface(SURFACE sfcSurface, SURFACE *lpBack);
HRESULT DDSurfaceSetColorKey(SURFACE sfcSurface, BYTE byKey);
HRESULT DDSurfaceSetClipper(SURFACE sfcSurface, IDirectDrawClipper *pClipper);
HRESULT DDSurfaceSetPalette(SURFACE sfcSurface, IDirectDrawPalette *pPalette);
HRESULT DDSurfaceGetSurfaceDesc(SURFACE sfcSurface, int *piWdt, int *piHgt);
HRESULT DDSurfaceLock(SURFACE sfcSurface, BYTE **ppBits, int *piPitch, int *piWdt, int *piHgt);
HRESULT DDSurfaceUnlock(SURFACE sfcSurface);
// Blt: lpDestRect/lpSrcRect NULL = whole surface. DDBLT_COLORFILL fills
// with byFillColor (no source).
HRESULT DDSurfaceBlt(SURFACE sfcTarget, const RECT *lpDestRect,
                     SURFACE sfcSource, const RECT *lpSrcRect,
                     DWORD dwFlags, BYTE byFillColor=0);
HRESULT DDSurfaceBltFast(SURFACE sfcTarget, int tx, int ty,
                         SURFACE sfcSource, const RECT *lpSrcRect, DWORD dwTrans);
HRESULT DDSurfaceFlip(SURFACE sfcPrimary);
HRESULT DDSurfaceRestore(SURFACE sfcSurface);

// IDirectDrawClipper/IDirectDrawPalette
HRESULT DDCreateClipper(IDirectDrawClipper **lpClipper);
HRESULT DDClipperSetClipRect(IDirectDrawClipper *pClipper, const RECT *pRect);
void DDClipperRelease(IDirectDrawClipper *pClipper);
HRESULT DDCreatePalette(const BYTE *pEntries, IDirectDrawPalette **lpPalette);
HRESULT DDPaletteSetEntries(IDirectDrawPalette *pPalette, int iFirst, int iCount, const BYTE *pEntries);
HRESULT DDPaletteGetEntries(IDirectDrawPalette *pPalette, int iFirst, int iCount, BYTE *pEntries);
void DDPaletteRelease(IDirectDrawPalette *pPalette);

//------------------------------- Video back end ------------------------------

struct StdDDrawVideo
  {
  // SetDisplayMode: the logical resolution of the window
  BOOL (*SetDisplayMode)(int iWdt, int iHgt);
  // The primary changed (fFlip: by Flip, show it now; otherwise it may wait)
  void (*PrimaryChanged)(SURFACE sfcPrimary, BOOL fFlip);
  // DirectDraw released
  void (*Close)();
  };

extern StdDDrawVideo *DDrawVideo; // set by SdlVideo.cpp

//------------------------------------ GDI ------------------------------------

// The font (StdFont.cpp): a bitmap font for the GDI text functions.
// GetTextExtentPoint32
BOOL FontTextExtent(HFONT hFont, const char *szText, int iLen, LONG *lpWdt, LONG *lpHgt);
// ExtTextOut(ETO_CLIPPED) at the cell's top left; iBkCol -1 = TRANSPARENT
void FontTextOut(HFONT hFont, SURFACE sfcTarget, int iX, int iY, const RECT *pClip,
                 const char *szText, int iLen, BYTE byFCol, int iBkCol);
// DeleteObject on a font
void DeleteFont(HFONT hFont);
// Port: the glyph table for the frontend's GDI (src/frontend/afx), which
// draws the same font on 32-bit surfaces. FALSE if byChar has no glyph.
// *piWdt is the ink width (the advance is *piWdt+1); *ppRows points to
// the FontCellHgt (13) rows of the unscaled cell, bit x = ink in column x.
BOOL FontGetGlyph(BYTE byChar, int *piWdt, const WORD **ppRows);

// A device independent bitmap (C4Group::SubReadDDB; CreateDIBitmap),
// kept as the 8-bit bottom-up DIB with its colour table.
struct HBITMAP__
  {
  int Wdt, Hgt, Pitch;
  BYTE *Bits;
  RGBQUAD Colors[256];
  };
