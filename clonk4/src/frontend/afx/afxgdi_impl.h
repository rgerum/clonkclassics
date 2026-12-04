/* Port: internals of the GDI, the common controls and the common dialogs (package B) */

/* Private to package B (docs/frontend/PACKAGES.md): the helpers that the
   GDI files (gdi.cpp, gdidraw.cpp, gditext.cpp), the image lists and the
   comctl window classes share. The rest of the frontend uses the Win32
   functions and the (B) parts of afxwnd_impl.h. */

#pragma once

#include "afxwnd_impl.h"
#include "afxcmn.h"
#include "afxdlgs.h"

#include <string>
#include <vector>

// Win32 error values the headers leave out
#ifndef CLR_INVALID
#define CLR_INVALID 0xFFFFFFFF
#endif
#ifndef GDI_ERROR
#define GDI_ERROR 0xFFFFFFFFL
#endif

//==================================================================================
// Coordinates and colours
//==================================================================================

// Device (logical, MM_TEXT) coordinates of a DC to its surface
inline int AfxDCToSfcX(HDC hDC, int x) { return x + hDC->ptOrigin.x + hDC->ptViewportOrg.x; }
inline int AfxDCToSfcY(HDC hDC, int y) { return y + hDC->ptOrigin.y + hDC->ptViewportOrg.y; }
RECT AfxDCToSfcRect(HDC hDC, const RECT &rc);
// A COLORREF as a pixel, PALETTEINDEX through the DC's palette
DWORD AfxDCColor(HDC hDC, COLORREF cr);
// The Win95 classic system colours
DWORD AfxSysPixel(int nIndex);
inline COLORREF AfxSysColor(int nIndex) { return AfxPixelToColor(AfxSysPixel(nIndex)); }

// Rectangle helpers
inline RECT AfxRect(int l, int t, int r, int b) { RECT rc = { l, t, r, b }; return rc; }
inline BOOL AfxRectIntersect(RECT &rc, const RECT &rcClip)
  {
  if (rc.left < rcClip.left) rc.left = rcClip.left;
  if (rc.top < rcClip.top) rc.top = rcClip.top;
  if (rc.right > rcClip.right) rc.right = rcClip.right;
  if (rc.bottom > rcClip.bottom) rc.bottom = rcClip.bottom;
  return rc.left < rc.right && rc.top < rc.bottom;
  }

//==================================================================================
// Surface drawing (surface coordinates, clipped to rcClip and the surface)
//==================================================================================

inline DWORD *AfxSfcPixel(AfxSurface *pSfc, int x, int y) { return pSfc->Pixels + (ptrdiff_t)y * pSfc->Pitch + x; }
void AfxSfcFill(AfxSurface *pSfc, RECT rc, const RECT &rcClip, DWORD dwPixel);
// R2_* raster operation with a pen pixel
void AfxSfcFillRop2(AfxSurface *pSfc, RECT rc, const RECT &rcClip, DWORD dwPixel, int iROP2);
// Copies a block; fTransparent skips pixels with AFX_PIXEL_TRANSPARENT set
void AfxSfcBlit(AfxSurface *pDst, int x, int y, const AfxSurface *pSrc, int sx, int sy, int w, int h,
                const RECT &rcClip, BOOL fTransparent);
// The clip rect of a DC intersected with the surface bounds
BOOL AfxDCClip(HDC hDC, RECT &rcClip);

//==================================================================================
// Objects
//==================================================================================

AfxPen *AfxPenFromHandle(HPEN hPen);       // the DC's pen, the black pen for NULL
AfxBrush *AfxBrushFromHandle(HBRUSH hBrush); // also COLOR_x+1 values
AfxFont *AfxFontFromHandle(HFONT hFont);   // the default GUI font for NULL
AfxPalette *AfxPaletteFromHandle(HPALETTE hPal);
BOOL AfxIsDC(HDC hDC);
BOOL AfxRgnPtIn(HRGN hRgn, int x, int y);
int AfxRgnBox(HRGN hRgn, LPRECT lpRect);
// Fills a rectangle in surface coordinates with a brush (patterns are
// aligned to the DC's device origin)
void AfxFillBrush(HDC hDC, RECT rcSfc, AfxBrush *pBrush);
// Icons
HICON AfxMakeStockIcon(UINT nId, BOOL fCursor);
HICON AfxCreateIcon(int cx, int cy, BOOL fCursor);
void AfxDrawIconSurface(HDC hDC, int x, int y, const AfxSurface *pImage, int cx, int cy);

// Packed DIB helpers
int AfxDIBColorCount(const BITMAPINFOHEADER *pbmih);
// Decodes a DIB to 32-bit top-down pixels (Wdt*Hgt); colour table entries
// are taken through the DC's palette for DIB_PAL_COLORS
BOOL AfxDecodeDIB(const BITMAPINFO *pbmi, const void *pBits, UINT iUsage, HDC hDC,
                  std::vector<DWORD> &rPixels, int &iWdt, int &iHgt);

//==================================================================================
// Text
//==================================================================================

// Draws a run of text in a font at the surface position of the cell's top
// left (no background), clipped
void AfxFontDraw(AfxSurface *pSfc, AfxFont *pFont, int x, int y, const char *szText, int iLen,
                 DWORD dwColor, const RECT &rcClip);
int AfxFontCharWidth(AfxFont *pFont, BYTE c); // the advance of a character
int AfxFontTextWidth(AfxFont *pFont, const char *szText, int iLen);

//==================================================================================
// Controls
//==================================================================================

// The font a control paints with (WM_SETFONT, else the default GUI font)
HFONT AfxCtrlFont(HWND hWnd);
// A notification with a plain NMHDR
inline LRESULT AfxNotifyCode(HWND hCtrl, UINT nCode) { NMHDR nm; return AfxSendNotify(hCtrl, nCode, &nm); }
// The control's id
inline UINT AfxCtrlID(HWND hWnd) { return (UINT)hWnd->nID; }
// Draws text with the '&' prefix in the DC's font and colour
void AfxDrawPrefixText(HDC hDC, int x, int y, const char *szText, BOOL fGrayed);
// The window classes (registered by AfxRegisterCommonControls)
LRESULT CALLBACK AfxTabCtrlProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK AfxListViewProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK AfxHeaderProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK AfxTreeViewProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK AfxUpDownProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK AfxHotKeyProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK AfxRichEditProc(HWND, UINT, WPARAM, LPARAM);
// The name of a virtual key for the hot key control ("Ctrl + A")
CString AfxHotKeyName(WORD wVK, WORD wMods);

//==================================================================================
// Image lists
//==================================================================================

struct _IMAGELIST
  {
  int cx, cy;
  UINT flags;
  int cGrow;
  COLORREF crBk;                  // CLR_NONE: transparent
  std::vector<std::vector<DWORD> > Images; // cx*cy pixels; AFX_PIXEL_TRANSPARENT where the mask is set
  int iOverlay[16];               // SetOverlayImage
  HBITMAP hbmInfo[2];             // ImageList_GetImageInfo: the image strip and its mask
  };
// Draws image i of an image list at surface position x,y
void AfxImageListDraw(HIMAGELIST himl, int i, HDC hDC, int x, int y, UINT fStyle);
