/* Port: mini MFC for the Clonk 4 frontend: GDI drawing */

/* Port: lines, shapes, blits, DIB output and the USER drawing helpers
   (FillRect, DrawEdge, DrawFrameControl, DrawFocusRect, DrawIcon) on the
   32-bit surfaces of gdi.cpp, in the Windows 95 classic look. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <algorithm>
#include <cmath>

//==================================================================================
// System colours
//==================================================================================

// Windows 95 "Windows Standard", as 0x00RRGGBB
static const DWORD SysColors[COLOR_INFOBK + 1] = {
  0xC0C0C0, // COLOR_SCROLLBAR
  0x008080, // COLOR_BACKGROUND (teal desktop)
  0x000080, // COLOR_ACTIVECAPTION
  0x808080, // COLOR_INACTIVECAPTION
  0xC0C0C0, // COLOR_MENU
  0xFFFFFF, // COLOR_WINDOW
  0x000000, // COLOR_WINDOWFRAME
  0x000000, // COLOR_MENUTEXT
  0x000000, // COLOR_WINDOWTEXT
  0xFFFFFF, // COLOR_CAPTIONTEXT
  0xC0C0C0, // COLOR_ACTIVEBORDER
  0xC0C0C0, // COLOR_INACTIVEBORDER
  0x808080, // COLOR_APPWORKSPACE
  0x000080, // COLOR_HIGHLIGHT
  0xFFFFFF, // COLOR_HIGHLIGHTTEXT
  0xC0C0C0, // COLOR_BTNFACE
  0x808080, // COLOR_BTNSHADOW
  0x808080, // COLOR_GRAYTEXT
  0x000000, // COLOR_BTNTEXT
  0xC0C0C0, // COLOR_INACTIVECAPTIONTEXT
  0xFFFFFF, // COLOR_BTNHIGHLIGHT
  0x000000, // COLOR_3DDKSHADOW
  0xC0C0C0, // COLOR_3DLIGHT
  0x000000, // COLOR_INFOTEXT
  0xFFFFE1, // COLOR_INFOBK
  };

DWORD AfxSysPixel(int nIndex)
  {
  if (nIndex < 0 || nIndex > COLOR_INFOBK) return 0;
  return SysColors[nIndex];
  }

DWORD GetSysColor(int nIndex)
  {
  return AfxSysColor(nIndex);
  }

//==================================================================================
// Surface primitives
//==================================================================================

void AfxSfcFill(AfxSurface *pSfc, RECT rc, const RECT &rcClip, DWORD dwPixel)
  {
  if (!pSfc || !pSfc->Pixels) return;
  RECT rcSfc = AfxRect(0, 0, pSfc->Wdt, pSfc->Hgt);
  if (!AfxRectIntersect(rc, rcClip) || !AfxRectIntersect(rc, rcSfc)) return;
  for (int y = rc.top; y < rc.bottom; y++)
    std::fill_n(AfxSfcPixel(pSfc, rc.left, y), rc.right - rc.left, dwPixel);
  }

static inline DWORD Rop2(DWORD dwDst, DWORD dwPen, int iROP2)
  {
  switch (iROP2)
    {
    case R2_BLACK: return 0;
    case 2: return ~(dwDst | dwPen) & 0xffffff;    // R2_NOTMERGEPEN
    case 3: return dwDst & ~dwPen & 0xffffff;      // R2_MASKNOTPEN
    case 4: return ~dwPen & 0xffffff;              // R2_NOTCOPYPEN
    case 5: return dwPen & ~dwDst & 0xffffff;      // R2_MASKPENNOT
    case R2_NOT: return ~dwDst & 0xffffff;
    case R2_XORPEN: return (dwDst ^ dwPen) & 0xffffff;
    case 8: return ~(dwDst & dwPen) & 0xffffff;    // R2_NOTMASKPEN
    case 9: return dwDst & dwPen;                  // R2_MASKPEN
    case 10: return ~(dwDst ^ dwPen) & 0xffffff;   // R2_NOTXORPEN
    case R2_NOP: return dwDst;
    case 12: return (dwDst | ~dwPen) & 0xffffff;   // R2_MERGENOTPEN
    case R2_COPYPEN: return dwPen;
    case 14: return (dwPen | ~dwDst) & 0xffffff;   // R2_MERGEPENNOT
    case 15: return (dwDst | dwPen) & 0xffffff;    // R2_MERGEPEN
    case R2_WHITE: return 0xffffff;
    }
  return dwPen;
  }

void AfxSfcFillRop2(AfxSurface *pSfc, RECT rc, const RECT &rcClip, DWORD dwPixel, int iROP2)
  {
  if (iROP2 == R2_COPYPEN) { AfxSfcFill(pSfc, rc, rcClip, dwPixel); return; }
  if (!pSfc || !pSfc->Pixels) return;
  RECT rcSfc = AfxRect(0, 0, pSfc->Wdt, pSfc->Hgt);
  if (!AfxRectIntersect(rc, rcClip) || !AfxRectIntersect(rc, rcSfc)) return;
  for (int y = rc.top; y < rc.bottom; y++)
    {
    DWORD *p = AfxSfcPixel(pSfc, rc.left, y);
    for (int x = rc.left; x < rc.right; x++, p++) *p = Rop2(*p & 0xffffff, dwPixel, iROP2);
    }
  }

void AfxSfcBlit(AfxSurface *pDst, int x, int y, const AfxSurface *pSrc, int sx, int sy, int w, int h,
                const RECT &rcClip, BOOL fTransparent)
  {
  if (!pDst || !pSrc || !pDst->Pixels || !pSrc->Pixels) return;
  // Clip the source
  if (sx < 0) { x -= sx; w += sx; sx = 0; }
  if (sy < 0) { y -= sy; h += sy; sy = 0; }
  w = std::min(w, pSrc->Wdt - sx); h = std::min(h, pSrc->Hgt - sy);
  RECT rc = AfxRect(x, y, x + w, y + h), rcSfc = AfxRect(0, 0, pDst->Wdt, pDst->Hgt);
  if (!AfxRectIntersect(rc, rcClip) || !AfxRectIntersect(rc, rcSfc)) return;
  for (int ty = rc.top; ty < rc.bottom; ty++)
    {
    const DWORD *ps = pSrc->Pixels + (ptrdiff_t)(sy + ty - y) * pSrc->Pitch + sx + rc.left - x;
    DWORD *pd = AfxSfcPixel(pDst, rc.left, ty);
    int n = rc.right - rc.left;
    if (!fTransparent) memcpy(pd, ps, n * sizeof(DWORD));
    else for (int i = 0; i < n; i++) if (!(ps[i] & AFX_PIXEL_TRANSPARENT)) pd[i] = ps[i];
    }
  }

//==================================================================================
// Brushes
//==================================================================================

static const BYTE HatchPatterns[6][8] = {
  { 0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00, 0x00 }, // HS_HORIZONTAL
  { 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08 }, // HS_VERTICAL
  { 0x80, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01 }, // HS_FDIAGONAL
  { 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80 }, // HS_BDIAGONAL
  { 0x08, 0x08, 0x08, 0xff, 0x08, 0x08, 0x08, 0x08 }, // HS_CROSS
  { 0x81, 0x42, 0x24, 0x18, 0x18, 0x24, 0x42, 0x81 }, // HS_DIAGCROSS
  };

// The brush pixel at a surface position; FALSE where nothing is drawn
static BOOL BrushPixel(HDC hDC, AfxBrush *pBrush, int x, int y, DWORD &rPixel)
  {
  switch (pBrush->nStyle)
    {
    case BS_SOLID:
      rPixel = AfxDCColor(hDC, pBrush->crColor);
      return TRUE;
    case BS_HATCHED:
      {
      // Patterns are aligned to the device origin
      int px = (x - hDC->ptOrigin.x) & 7, py = (y - hDC->ptOrigin.y) & 7;
      int iHatch = std::max(0, std::min(pBrush->iHatch, 5));
      if (HatchPatterns[iHatch][py] & (0x80 >> px)) { rPixel = AfxDCColor(hDC, pBrush->crColor); return TRUE; }
      if (hDC->iBkMode == OPAQUE) { rPixel = AfxDCColor(hDC, hDC->crBk); return TRUE; }
      return FALSE;
      }
    case BS_PATTERN:
      {
      AfxSurface *pPat = pBrush->pPattern ? pBrush->pPattern->pSurface : NULL;
      if (!pPat || !pPat->Wdt || !pPat->Hgt) return FALSE;
      int px = (x - hDC->ptOrigin.x) % pPat->Wdt, py = (y - hDC->ptOrigin.y) % pPat->Hgt;
      if (px < 0) px += pPat->Wdt;
      if (py < 0) py += pPat->Hgt;
      rPixel = *AfxSfcPixel(pPat, px, py) & 0xffffff;
      return TRUE;
      }
    }
  return FALSE;
  }

void AfxFillBrush(HDC hDC, RECT rcSfc, AfxBrush *pBrush)
  {
  if (!pBrush || pBrush->nStyle == BS_NULL) return;
  RECT rcClip;
  if (!AfxDCClip(hDC, rcClip)) return;
  if (pBrush->nStyle == BS_SOLID) { AfxSfcFill(hDC->pSurface, rcSfc, rcClip, AfxDCColor(hDC, pBrush->crColor)); return; }
  if (!AfxRectIntersect(rcSfc, rcClip)) return;
  for (int y = rcSfc.top; y < rcSfc.bottom; y++)
    {
    DWORD *p = AfxSfcPixel(hDC->pSurface, rcSfc.left, y);
    for (int x = rcSfc.left; x < rcSfc.right; x++, p++)
      {
      DWORD dw;
      if (BrushPixel(hDC, pBrush, x, y, dw)) *p = dw;
      }
    }
  }

// Fills with the DC's brush and ROP2 (shapes)
static void FillShapeSpan(HDC hDC, AfxBrush *pBrush, int x1, int x2, int y, const RECT &rcClip)
  {
  if (!pBrush || pBrush->nStyle == BS_NULL || y < rcClip.top || y >= rcClip.bottom) return;
  x1 = std::max(x1, (int)rcClip.left); x2 = std::min(x2, (int)rcClip.right);
  DWORD *p = AfxSfcPixel(hDC->pSurface, x1, y);
  for (int x = x1; x < x2; x++, p++)
    {
    DWORD dw;
    if (BrushPixel(hDC, pBrush, x, y, dw)) *p = Rop2(*p & 0xffffff, dw, hDC->iROP2);
    }
  }

int FillRect(HDC hDC, const RECT *lprc, HBRUSH hbr)
  {
  if (!hDC || !lprc) return 0;
  AfxBrush *pBrush = AfxBrushFromHandle(hbr);
  if (!pBrush) return 0;
  AfxFillBrush(hDC, AfxDCToSfcRect(hDC, *lprc), pBrush);
  return 1;
  }

int FrameRect(HDC hDC, const RECT *lprc, HBRUSH hbr)
  {
  if (!hDC || !lprc || IsRectEmpty(lprc)) return 0;
  AfxBrush *pBrush = AfxBrushFromHandle(hbr);
  if (!pBrush) return 0;
  RECT rc = AfxDCToSfcRect(hDC, *lprc);
  AfxFillBrush(hDC, AfxRect(rc.left, rc.top, rc.right, rc.top + 1), pBrush);
  AfxFillBrush(hDC, AfxRect(rc.left, rc.bottom - 1, rc.right, rc.bottom), pBrush);
  AfxFillBrush(hDC, AfxRect(rc.left, rc.top + 1, rc.left + 1, rc.bottom - 1), pBrush);
  AfxFillBrush(hDC, AfxRect(rc.right - 1, rc.top + 1, rc.right, rc.bottom - 1), pBrush);
  return 1;
  }

BOOL InvertRect(HDC hDC, const RECT *lprc)
  {
  RECT rcClip;
  if (!lprc || !AfxDCClip(hDC, rcClip)) return FALSE;
  AfxSfcFillRop2(hDC->pSurface, AfxDCToSfcRect(hDC, *lprc), rcClip, 0, R2_NOT);
  return TRUE;
  }

BOOL DrawFocusRect(HDC hDC, const RECT *lprc)
  {
  // A dotted XOR frame (every other pixel inverted)
  RECT rcClip;
  if (!lprc || !AfxDCClip(hDC, rcClip)) return FALSE;
  RECT rc = AfxDCToSfcRect(hDC, *lprc);
  if (IsRectEmpty(&rc)) return TRUE;
  auto Dot = [&](int x, int y)
    {
    POINT pt = { x, y };
    if (((x + y) & 1) == 0 && PtInRect(&rcClip, pt)) *AfxSfcPixel(hDC->pSurface, x, y) ^= 0xffffff;
    };
  for (int x = rc.left; x < rc.right; x++) { Dot(x, rc.top); if (rc.bottom - 1 > rc.top) Dot(x, rc.bottom - 1); }
  for (int y = rc.top + 1; y < rc.bottom - 1; y++) { Dot(rc.left, y); if (rc.right - 1 > rc.left) Dot(rc.right - 1, y); }
  return TRUE;
  }

//==================================================================================
// Pixels and lines
//==================================================================================

COLORREF SetPixel(HDC hdc, int x, int y, COLORREF color)
  {
  RECT rcClip;
  if (!AfxDCClip(hdc, rcClip)) return CLR_INVALID;
  POINT pt = { AfxDCToSfcX(hdc, x), AfxDCToSfcY(hdc, y) };
  if (!PtInRect(&rcClip, pt)) return CLR_INVALID;
  DWORD dw = AfxDCColor(hdc, color);
  *AfxSfcPixel(hdc->pSurface, pt.x, pt.y) = dw;
  return AfxPixelToColor(dw);
  }

COLORREF GetPixel(HDC hdc, int x, int y)
  {
  RECT rcClip;
  if (!AfxDCClip(hdc, rcClip)) return CLR_INVALID;
  POINT pt = { AfxDCToSfcX(hdc, x), AfxDCToSfcY(hdc, y) };
  if (!PtInRect(&rcClip, pt)) return CLR_INVALID;
  return AfxPixelToColor(*AfxSfcPixel(hdc->pSurface, pt.x, pt.y) & 0xffffff);
  }

BOOL MoveToEx(HDC hdc, int x, int y, LPPOINT lppt)
  {
  if (!hdc) return FALSE;
  if (lppt) *lppt = hdc->ptPos;
  hdc->ptPos.x = x; hdc->ptPos.y = y;
  return TRUE;
  }

// A pen line from (x1,y1) to (x2,y2) in surface coordinates, without the end point
static void PenLine(HDC hDC, AfxPen *pPen, int x1, int y1, int x2, int y2, const RECT &rcClip)
  {
  if (pPen->iStyle == PS_NULL) return;
  DWORD dwPixel = AfxDCColor(hDC, pPen->crColor);
  int iWidth = pPen->iWidth, iOff = (iWidth - 1) / 2;
  // Dash patterns of the cosmetic styles (on/off pixel runs)
  static const int Dash[] = { 18, 6 }, Dot[] = { 3, 3 }, DashDot[] = { 9, 6, 3, 6 }, DashDotDot[] = { 9, 3, 3, 3, 3, 3 };
  const int *pPattern = NULL; int iPatLen = 0;
  if (iWidth == 1)
    switch (pPen->iStyle)
      {
      case PS_DASH: pPattern = Dash; iPatLen = 2; break;
      case PS_DOT: pPattern = Dot; iPatLen = 2; break;
      case PS_DASHDOT: pPattern = DashDot; iPatLen = 4; break;
      case PS_DASHDOTDOT: pPattern = DashDotDot; iPatLen = 6; break;
      }
  int iPatPos = 0, iPatIdx = 0;
  int dx = abs(x2 - x1), sx = x1 < x2 ? 1 : -1;
  int dy = -abs(y2 - y1), sy = y1 < y2 ? 1 : -1;
  int err = dx + dy, x = x1, y = y1;
  while (x != x2 || y != y2)
    {
    BOOL fOn = TRUE;
    if (pPattern)
      {
      fOn = !(iPatIdx & 1);
      if (++iPatPos >= pPattern[iPatIdx]) { iPatPos = 0; iPatIdx = (iPatIdx + 1) % iPatLen; }
      }
    if (fOn)
      {
      if (iWidth == 1)
        {
        POINT pt = { x, y };
        if (PtInRect(&rcClip, pt))
          {
          DWORD *p = AfxSfcPixel(hDC->pSurface, x, y);
          *p = Rop2(*p & 0xffffff, dwPixel, hDC->iROP2);
          }
        }
      else
        AfxSfcFillRop2(hDC->pSurface, AfxRect(x - iOff, y - iOff, x - iOff + iWidth, y - iOff + iWidth), rcClip, dwPixel, hDC->iROP2);
      }
    int e2 = 2 * err;
    if (e2 >= dy) { err += dy; x += sx; }
    if (e2 <= dx) { err += dx; y += sy; }
    }
  }

BOOL LineTo(HDC hdc, int x, int y)
  {
  if (!hdc) return FALSE;
  RECT rcClip;
  if (AfxDCClip(hdc, rcClip))
    PenLine(hdc, AfxPenFromHandle(hdc->hPen), AfxDCToSfcX(hdc, hdc->ptPos.x), AfxDCToSfcY(hdc, hdc->ptPos.y),
            AfxDCToSfcX(hdc, x), AfxDCToSfcY(hdc, y), rcClip);
  hdc->ptPos.x = x; hdc->ptPos.y = y;
  return TRUE;
  }

BOOL Polyline(HDC hdc, const POINT *apt, int cpt)
  {
  if (!hdc || !apt || cpt < 2) return FALSE;
  RECT rcClip;
  if (!AfxDCClip(hdc, rcClip)) return TRUE;
  AfxPen *pPen = AfxPenFromHandle(hdc->hPen);
  for (int i = 0; i + 1 < cpt; i++)
    PenLine(hdc, pPen, AfxDCToSfcX(hdc, apt[i].x), AfxDCToSfcY(hdc, apt[i].y),
            AfxDCToSfcX(hdc, apt[i + 1].x), AfxDCToSfcY(hdc, apt[i + 1].y), rcClip);
  return TRUE;
  }

//==================================================================================
// Shapes
//==================================================================================

BOOL Rectangle(HDC hdc, int left, int top, int right, int bottom)
  {
  if (!hdc) return FALSE;
  RECT rcClip;
  if (!AfxDCClip(hdc, rcClip)) return TRUE;
  RECT rc = AfxDCToSfcRect(hdc, AfxRect(std::min(left, right), std::min(top, bottom), std::max(left, right), std::max(top, bottom)));
  AfxPen *pPen = AfxPenFromHandle(hdc->hPen);
  AfxBrush *pBrush = AfxBrushFromHandle(hdc->hBrush);
  if (pPen->iStyle == PS_NULL)
    {
    // Without a pen the rectangle is one pixel smaller
    for (int y = rc.top; y < rc.bottom - 1; y++) FillShapeSpan(hdc, pBrush, rc.left, rc.right - 1, y, rcClip);
    return TRUE;
    }
  int w = pPen->iWidth;
  for (int y = rc.top + w; y < rc.bottom - w; y++) FillShapeSpan(hdc, pBrush, rc.left + w, rc.right - w, y, rcClip);
  DWORD dwPen = AfxDCColor(hdc, pPen->crColor);
  if (pPen->iStyle == PS_SOLID || pPen->iStyle == PS_INSIDEFRAME || w > 1)
    {
    AfxSfcFillRop2(hdc->pSurface, AfxRect(rc.left, rc.top, rc.right, rc.top + w), rcClip, dwPen, hdc->iROP2);
    AfxSfcFillRop2(hdc->pSurface, AfxRect(rc.left, rc.bottom - w, rc.right, rc.bottom), rcClip, dwPen, hdc->iROP2);
    AfxSfcFillRop2(hdc->pSurface, AfxRect(rc.left, rc.top + w, rc.left + w, rc.bottom - w), rcClip, dwPen, hdc->iROP2);
    AfxSfcFillRop2(hdc->pSurface, AfxRect(rc.right - w, rc.top + w, rc.right, rc.bottom - w), rcClip, dwPen, hdc->iROP2);
    }
  else
    {
    PenLine(hdc, pPen, rc.left, rc.top, rc.right - 1, rc.top, rcClip);
    PenLine(hdc, pPen, rc.right - 1, rc.top, rc.right - 1, rc.bottom - 1, rcClip);
    PenLine(hdc, pPen, rc.right - 1, rc.bottom - 1, rc.left, rc.bottom - 1, rcClip);
    PenLine(hdc, pPen, rc.left, rc.bottom - 1, rc.left, rc.top, rcClip);
    }
  return TRUE;
  }

// Scan lines of an ellipse in the box (surface coordinates): for each row
// the inside span [x1,x2)
static void EllipseSpans(const RECT &rc, std::vector<std::pair<int,int> > &Spans)
  {
  int w = rc.right - rc.left, h = rc.bottom - rc.top;
  Spans.assign(std::max(h, 0), std::make_pair(0, 0));
  if (w <= 0 || h <= 0) return;
  double a = w / 2.0, b = h / 2.0, cx = rc.left + a;
  for (int j = 0; j < h; j++)
    {
    double yy = (j + 0.5 - b) / b;
    double t = 1.0 - yy * yy;
    if (t < 0) t = 0;
    double hw = a * sqrt(t);
    Spans[j] = std::make_pair((int)lround(cx - hw), (int)lround(cx + hw));
    }
  }

BOOL Ellipse(HDC hdc, int left, int top, int right, int bottom)
  {
  if (!hdc) return FALSE;
  RECT rcClip;
  if (!AfxDCClip(hdc, rcClip)) return TRUE;
  RECT rc = AfxDCToSfcRect(hdc, AfxRect(std::min(left, right), std::min(top, bottom), std::max(left, right), std::max(top, bottom)));
  AfxPen *pPen = AfxPenFromHandle(hdc->hPen);
  AfxBrush *pBrush = AfxBrushFromHandle(hdc->hBrush);
  std::vector<std::pair<int,int> > Outer, Inner;
  EllipseSpans(rc, Outer);
  int w = (pPen->iStyle == PS_NULL) ? 0 : pPen->iWidth;
  RECT rcIn = rc; InflateRect(&rcIn, -w, -w);
  EllipseSpans(rcIn, Inner);
  for (int j = 0; j < (int)Outer.size(); j++)
    {
    int y = rc.top + j, ji = y - rcIn.top;
    BOOL fInner = ji >= 0 && ji < (int)Inner.size() && Inner[ji].first < Inner[ji].second;
    if (fInner) FillShapeSpan(hdc, pBrush, Inner[ji].first, Inner[ji].second, y, rcClip);
    if (!w) continue;
    DWORD dwPen = AfxDCColor(hdc, pPen->crColor);
    if (fInner)
      {
      AfxSfcFillRop2(hdc->pSurface, AfxRect(Outer[j].first, y, Inner[ji].first, y + 1), rcClip, dwPen, hdc->iROP2);
      AfxSfcFillRop2(hdc->pSurface, AfxRect(Inner[ji].second, y, Outer[j].second, y + 1), rcClip, dwPen, hdc->iROP2);
      }
    else
      AfxSfcFillRop2(hdc->pSurface, AfxRect(Outer[j].first, y, Outer[j].second, y + 1), rcClip, dwPen, hdc->iROP2);
    }
  return TRUE;
  }

BOOL Polygon(HDC hdc, const POINT *apt, int cpt)
  {
  if (!hdc || !apt || cpt < 2) return FALSE;
  RECT rcClip;
  if (!AfxDCClip(hdc, rcClip)) return TRUE;
  std::vector<POINT> Pts(cpt);
  int yMin = INT_MAX, yMax = INT_MIN;
  for (int i = 0; i < cpt; i++)
    {
    Pts[i].x = AfxDCToSfcX(hdc, apt[i].x); Pts[i].y = AfxDCToSfcY(hdc, apt[i].y);
    yMin = std::min(yMin, (int)Pts[i].y); yMax = std::max(yMax, (int)Pts[i].y);
    }
  // Alternate fill at pixel centres
  AfxBrush *pBrush = AfxBrushFromHandle(hdc->hBrush);
  std::vector<double> xs;
  for (int y = yMin; y < yMax; y++)
    {
    double fy = y + 0.5;
    xs.clear();
    for (int i = 0; i < cpt; i++)
      {
      const POINT &a = Pts[i], &b = Pts[(i + 1) % cpt];
      if ((a.y <= fy && b.y > fy) || (b.y <= fy && a.y > fy))
        xs.push_back(a.x + (fy - a.y) * (b.x - a.x) / (double)(b.y - a.y));
      }
    std::sort(xs.begin(), xs.end());
    for (size_t k = 0; k + 1 < xs.size(); k += 2)
      FillShapeSpan(hdc, pBrush, (int)ceil(xs[k] - 0.5), (int)ceil(xs[k + 1] - 0.5), y, rcClip);
    }
  AfxPen *pPen = AfxPenFromHandle(hdc->hPen);
  for (int i = 0; i < cpt; i++)
    PenLine(hdc, pPen, Pts[i].x, Pts[i].y, Pts[(i + 1) % cpt].x, Pts[(i + 1) % cpt].y, rcClip);
  return TRUE;
  }

//==================================================================================
// Blits
//==================================================================================

// A ternary raster operation on 24-bit pixels: bit i of the ROP code
// (bits 16..23) gives the result for P (bit 2), S (bit 1), D (bit 0).
static inline DWORD Rop3(DWORD D, DWORD S, DWORD P, DWORD dwRop)
  {
  switch (dwRop)
    {
    case SRCCOPY: return S;
    case SRCAND: return S & D;
    case SRCPAINT: return S | D;
    case SRCINVERT: return S ^ D;
    case NOTSRCCOPY: return ~S & 0xffffff;
    case PATCOPY: return P;
    case BLACKNESS: return 0;
    case WHITENESS: return 0xffffff;
    case DSTINVERT: return ~D & 0xffffff;
    case PATINVERT: return P ^ D;
    }
  BYTE bCode = (BYTE)(dwRop >> 16);
  DWORD dwResult = 0;
  for (int i = 0; i < 8; i++)
    if (bCode & (1 << i))
      dwResult |= ((i & 4) ? P : ~P) & ((i & 2) ? S : ~S) & ((i & 1) ? D : ~D);
  return dwResult & 0xffffff;
  }

static inline BOOL RopUsesSource(DWORD dwRop) { BYTE b = (BYTE)(dwRop >> 16); return ((b >> 2) & 0x33) != (b & 0x33); }
static inline BOOL RopUsesPattern(DWORD dwRop) { BYTE b = (BYTE)(dwRop >> 16); return ((b >> 4) & 0x0f) != (b & 0x0f); }

// Stretches pixels of a source (32-bit, Pitch in pixels, top-down) to a
// destination rect in surface coordinates; negative sizes mirror
static void StretchPixels(HDC hDst, int xDst, int yDst, int wDst, int iHDst,
                          const DWORD *pSrc, int iSrcPitch, int iSrcWdt, int iSrcHgt,
                          int xSrc, int ySrc, int wSrc, int hSrc, DWORD dwRop)
  {
  RECT rcClip;
  if (!AfxDCClip(hDst, rcClip) || !wDst || !iHDst || !wSrc || !hSrc) return;
  // Normalize mirroring into the source step
  if (wDst < 0) { xDst += wDst; wDst = -wDst; xSrc += wSrc; wSrc = -wSrc; }
  if (iHDst < 0) { yDst += iHDst; iHDst = -iHDst; ySrc += hSrc; hSrc = -hSrc; }
  RECT rc = AfxRect(xDst, yDst, xDst + wDst, yDst + iHDst);
  if (!AfxRectIntersect(rc, rcClip)) return;
  AfxBrush *pBrush = RopUsesPattern(dwRop) ? AfxBrushFromHandle(hDst->hBrush) : NULL;
  BOOL fSrc = RopUsesSource(dwRop) && pSrc;
  for (int y = rc.top; y < rc.bottom; y++)
    {
    // Source row: the centre of the destination pixel
    int sy;
    if (hSrc > 0) sy = ySrc + (int)(((int64_t)(y - yDst) * 2 + 1) * hSrc / (2 * (int64_t)iHDst));
    else sy = ySrc - 1 - (int)(((int64_t)(y - yDst) * 2 + 1) * (-hSrc) / (2 * (int64_t)iHDst));
    if (fSrc && (sy < 0 || sy >= iSrcHgt)) continue;
    DWORD *pd = AfxSfcPixel(hDst->pSurface, rc.left, y);
    for (int x = rc.left; x < rc.right; x++, pd++)
      {
      DWORD S = 0, P = 0;
      if (fSrc)
        {
        int sx;
        if (wSrc > 0) sx = xSrc + (int)(((int64_t)(x - xDst) * 2 + 1) * wSrc / (2 * (int64_t)wDst));
        else sx = xSrc - 1 - (int)(((int64_t)(x - xDst) * 2 + 1) * (-wSrc) / (2 * (int64_t)wDst));
        if (sx < 0 || sx >= iSrcWdt) continue;
        S = pSrc[(ptrdiff_t)sy * iSrcPitch + sx] & 0xffffff;
        }
      if (pBrush && !BrushPixel(hDst, pBrush, x, y, P)) P = 0;
      *pd = Rop3(*pd & 0xffffff, S, P, dwRop);
      }
    }
  }

BOOL PatBlt(HDC hdc, int x, int y, int w, int h, DWORD rop)
  {
  if (!hdc) return FALSE;
  if (w < 0) { x += w; w = -w; }
  if (h < 0) { y += h; h = -h; }
  StretchPixels(hdc, AfxDCToSfcX(hdc, x), AfxDCToSfcY(hdc, y), w, h, NULL, 0, 0, 0, 0, 0, 1, 1, rop);
  return TRUE;
  }

BOOL StretchBlt(HDC hdcDest, int xDest, int yDest, int wDest, int hDest, HDC hdcSrc,
                int xSrc, int ySrc, int wSrc, int hSrc, DWORD rop)
  {
  if (!hdcDest) return FALSE;
  if (!RopUsesSource(rop))
    return PatBlt(hdcDest, xDest, yDest, wDest, hDest, rop);
  if (!hdcSrc || !hdcSrc->pSurface || !hdcSrc->pSurface->Pixels) return FALSE;
  AfxSurface *pSrc = hdcSrc->pSurface;
  // Copying a surface onto itself: take a copy of the source first
  std::vector<DWORD> Copy;
  const DWORD *pSrcPixels = pSrc->Pixels; int iPitch = pSrc->Pitch;
  if (pSrc == hdcDest->pSurface)
    {
    Copy.resize((size_t)pSrc->Wdt * pSrc->Hgt);
    for (int y = 0; y < pSrc->Hgt; y++) memcpy(&Copy[(size_t)y * pSrc->Wdt], AfxSfcPixel(pSrc, 0, y), pSrc->Wdt * sizeof(DWORD));
    pSrcPixels = Copy.data(); iPitch = pSrc->Wdt;
    }
  StretchPixels(hdcDest, AfxDCToSfcX(hdcDest, xDest), AfxDCToSfcY(hdcDest, yDest), wDest, hDest,
                pSrcPixels, iPitch, pSrc->Wdt, pSrc->Hgt,
                AfxDCToSfcX(hdcSrc, xSrc), AfxDCToSfcY(hdcSrc, ySrc), wSrc, hSrc, rop);
  return TRUE;
  }

BOOL BitBlt(HDC hdc, int x, int y, int cx, int cy, HDC hdcSrc, int x1, int y1, DWORD rop)
  {
  return StretchBlt(hdc, x, y, cx, cy, hdcSrc, x1, y1, cx, cy, rop);
  }

int StretchDIBits(HDC hdc, int xDest, int yDest, int DestWidth, int DestHeight, int xSrc, int ySrc,
                  int SrcWidth, int SrcHeight, const void *lpBits, const BITMAPINFO *lpbmi,
                  UINT iUsage, DWORD rop)
  {
  if (!hdc || !lpbmi) return 0;
  std::vector<DWORD> Pixels; int iWdt, iHgt;
  if (!AfxDecodeDIB(lpbmi, lpBits, iUsage, hdc, Pixels, iWdt, iHgt)) return 0;
  // The source origin of a bottom-up DIB is its lower left corner
  int ySrcTop = ySrc;
  if (lpbmi->bmiHeader.biHeight > 0) ySrcTop = iHgt - ySrc - SrcHeight;
  StretchPixels(hdc, AfxDCToSfcX(hdc, xDest), AfxDCToSfcY(hdc, yDest), DestWidth, DestHeight,
                Pixels.data(), iWdt, iWdt, iHgt, xSrc, ySrcTop, SrcWidth, SrcHeight, rop);
  return abs(SrcHeight);
  }

int SetDIBitsToDevice(HDC hdc, int xDest, int yDest, DWORD w, DWORD h, int xSrc, int ySrc,
                      UINT StartScan, UINT cLines, const void *lpvBits, const BITMAPINFO *lpbmi, UINT ColorUse)
  {
  if (!hdc || !lpbmi) return 0;
  std::vector<DWORD> Pixels; int iWdt, iHgt;
  if (!AfxDecodeDIB(lpbmi, lpvBits, ColorUse, hdc, Pixels, iWdt, iHgt)) return 0;
  // Port: the whole DIB is passed (StartScan 0, cLines = height)
  int ySrcTop = ySrc;
  if (lpbmi->bmiHeader.biHeight > 0) ySrcTop = iHgt - ySrc - (int)h;
  StretchPixels(hdc, AfxDCToSfcX(hdc, xDest), AfxDCToSfcY(hdc, yDest), (int)w, (int)h,
                Pixels.data(), iWdt, iWdt, iHgt, xSrc, ySrcTop, (int)w, (int)h, SRCCOPY);
  return (int)cLines;
  }

//==================================================================================
// DrawEdge
//==================================================================================

static void FillSfc(HDC hDC, const RECT &rcSfc, DWORD dwPixel)
  {
  RECT rcClip;
  if (AfxDCClip(hDC, rcClip)) AfxSfcFill(hDC->pSurface, rcSfc, rcClip, dwPixel);
  }

BOOL DrawEdge(HDC hdc, LPRECT qrc, UINT edge, UINT grfFlags)
  {
  if (!hdc || !qrc) return FALSE;
  RECT rc = AfxDCToSfcRect(hdc, *qrc);
  UINT nOuter = edge & BDR_OUTER, nInner = edge & BDR_INNER;
  BOOL fSoft = (grfFlags & BF_SOFT) != 0;
  // The colours of the outer and inner lines, top-left and bottom-right
  int iLTOuter = -1, iRBOuter = -1, iLTInner = -1, iRBInner = -1;
  if (grfFlags & BF_MONO)
    {
    if (nOuter) iLTOuter = iRBOuter = COLOR_WINDOWFRAME;
    if (nInner) iLTInner = iRBInner = COLOR_WINDOW;
    }
  else if (grfFlags & BF_FLAT)
    {
    if (nOuter) iLTOuter = iRBOuter = COLOR_BTNSHADOW;
    if (nInner) iLTInner = iRBInner = COLOR_BTNFACE;
    }
  else
    {
    if (nOuter & BDR_RAISEDOUTER) { iLTOuter = fSoft ? COLOR_BTNHIGHLIGHT : COLOR_3DLIGHT; iRBOuter = COLOR_3DDKSHADOW; }
    else if (nOuter & BDR_SUNKENOUTER) { iLTOuter = fSoft ? COLOR_3DDKSHADOW : COLOR_BTNSHADOW; iRBOuter = COLOR_BTNHIGHLIGHT; }
    if (nInner & BDR_RAISEDINNER) { iLTInner = fSoft ? COLOR_3DLIGHT : COLOR_BTNHIGHLIGHT; iRBInner = COLOR_BTNSHADOW; }
    else if (nInner & BDR_SUNKENINNER) { iLTInner = fSoft ? COLOR_BTNSHADOW : COLOR_3DDKSHADOW; iRBInner = COLOR_3DLIGHT; }
    }
  if (grfFlags & BF_DIAGONAL)
    {
    // Port: diagonal edges are not used by the frontend; drawn as nothing
    return TRUE;
    }
  RECT r = rc;
  auto Line = [&](int iLT, int iRB)
    {
    if (iLT < 0 && iRB < 0) return;
    // Bottom and right first, so the top-left lines win at the corners
    if (iRB >= 0)
      {
      if (grfFlags & BF_BOTTOM) FillSfc(hdc, AfxRect(r.left, r.bottom - 1, r.right, r.bottom), AfxSysPixel(iRB));
      if (grfFlags & BF_RIGHT) FillSfc(hdc, AfxRect(r.right - 1, r.top, r.right, r.bottom), AfxSysPixel(iRB));
      }
    if (iLT >= 0)
      {
      if (grfFlags & BF_TOP) FillSfc(hdc, AfxRect(r.left, r.top, r.right - ((grfFlags & BF_RIGHT) && iRB >= 0 ? 1 : 0), r.top + 1), AfxSysPixel(iLT));
      if (grfFlags & BF_LEFT) FillSfc(hdc, AfxRect(r.left, r.top, r.left + 1, r.bottom - ((grfFlags & BF_BOTTOM) && iRB >= 0 ? 1 : 0)), AfxSysPixel(iLT));
      }
    if (grfFlags & BF_LEFT) r.left++;
    if (grfFlags & BF_TOP) r.top++;
    if (grfFlags & BF_RIGHT) r.right--;
    if (grfFlags & BF_BOTTOM) r.bottom--;
    };
  Line(iLTOuter, iRBOuter);
  Line(iLTInner, iRBInner);
  if (grfFlags & BF_MIDDLE)
    FillSfc(hdc, r, AfxSysPixel((grfFlags & BF_MONO) ? COLOR_WINDOW : COLOR_BTNFACE));
  if (grfFlags & BF_ADJUST)
    {
    RECT rcAdj = r;
    OffsetRect(&rcAdj, -(hdc->ptOrigin.x + hdc->ptViewportOrg.x), -(hdc->ptOrigin.y + hdc->ptViewportOrg.y));
    *qrc = rcAdj;
    }
  return TRUE;
  }

void AfxDraw3dFrame(HDC hDC, const RECT &rc, BOOL fSunken, BOOL fThick)
  {
  RECT r = rc;
  UINT nEdge = fSunken ? (fThick ? EDGE_SUNKEN : BDR_SUNKENOUTER) : (fThick ? EDGE_RAISED : BDR_RAISEDINNER);
  DrawEdge(hDC, &r, nEdge, BF_RECT | (fSunken ? 0 : BF_SOFT));
  }

//==================================================================================
// DrawFrameControl
//==================================================================================

// Pixel art helpers: rows of characters, each character a colour code
static void DrawArt(HDC hDC, int x, int y, const char *const *pRows, int iRows, const DWORD *pColors, const char *szCodes)
  {
  RECT rcClip;
  if (!AfxDCClip(hDC, rcClip)) return;
  for (int j = 0; j < iRows; j++)
    for (int i = 0; pRows[j][i]; i++)
      {
      const char *p = strchr(szCodes, pRows[j][i]);
      if (!p) continue;
      POINT pt = { x + i, y + j };
      if (PtInRect(&rcClip, pt)) *AfxSfcPixel(hDC->pSurface, pt.x, pt.y) = pColors[p - szCodes];
      }
  }

static const char *const CheckMark[7] = {
  "......#",
  ".....##",
  "#...###",
  "##.###.",
  "#####..",
  ".###...",
  "..#....",
  };

static void DrawCheckMark(HDC hDC, int x, int y, DWORD dwColor)
  {
  DrawArt(hDC, x, y, CheckMark, 7, &dwColor, "#");
  }

void AfxDrawCheckBox(HDC hDC, const RECT &rc, UINT nState)
  {
  // rc in device coordinates; a 13x13 box centred vertically at the left
  int iSize = 13;
  RECT rcSfc = AfxDCToSfcRect(hDC, rc);
  int x = rcSfc.left, y = rcSfc.top + (rcSfc.bottom - rcSfc.top - iSize) / 2;
  BOOL fGray = (nState & (DFCS_INACTIVE | DFCS_PUSHED)) != 0;
  if (nState & DFCS_BUTTONRADIO)
    {
    // 12x12 Win95 radio button
    static const char *const Radio[12] = {
      "....SSSS....",
      "..SSKKKKSS..",
      ".SKKWWWWKKH.",
      ".SKWWWWWWLH.",
      "SKWWWWWWWWLH",
      "SKWWWWWWWWLH",
      "SKWWWWWWWWLH",
      "SKWWWWWWWWLH",
      ".SKWWWWWWLH.",
      ".SLLWWWWLLH.",
      "..HHLLLLHH..",
      "....HHHH....",
      };
    DWORD Colors[5] = { AfxSysPixel(COLOR_BTNSHADOW), AfxSysPixel(COLOR_3DDKSHADOW),
                        fGray ? AfxSysPixel(COLOR_BTNFACE) : AfxSysPixel(COLOR_WINDOW),
                        AfxSysPixel(COLOR_3DLIGHT), AfxSysPixel(COLOR_BTNHIGHLIGHT) };
    int ry = rcSfc.top + (rcSfc.bottom - rcSfc.top - 12) / 2;
    DrawArt(hDC, x, ry, Radio, 12, Colors, "SKWLH");
    if (nState & DFCS_CHECKED)
      {
      static const char *const Dot[4] = { ".##.", "####", "####", ".##." };
      DWORD dwDot = (nState & DFCS_INACTIVE) ? AfxSysPixel(COLOR_BTNSHADOW) : AfxSysPixel(COLOR_WINDOWTEXT);
      DrawArt(hDC, x + 4, ry + 4, Dot, 4, &dwDot, "#");
      }
    return;
    }
  // Check box: sunken edge, white (or grey) inside, check mark
  RECT rcClip;
  if (!AfxDCClip(hDC, rcClip)) return;
  AfxSfcFill(hDC->pSurface, AfxRect(x, y, x + iSize - 1, y + 1), rcClip, AfxSysPixel(COLOR_BTNSHADOW));
  AfxSfcFill(hDC->pSurface, AfxRect(x, y, x + 1, y + iSize - 1), rcClip, AfxSysPixel(COLOR_BTNSHADOW));
  AfxSfcFill(hDC->pSurface, AfxRect(x + 1, y + 1, x + iSize - 2, y + 2), rcClip, AfxSysPixel(COLOR_3DDKSHADOW));
  AfxSfcFill(hDC->pSurface, AfxRect(x + 1, y + 1, x + 2, y + iSize - 2), rcClip, AfxSysPixel(COLOR_3DDKSHADOW));
  AfxSfcFill(hDC->pSurface, AfxRect(x, y + iSize - 1, x + iSize, y + iSize), rcClip, AfxSysPixel(COLOR_BTNHIGHLIGHT));
  AfxSfcFill(hDC->pSurface, AfxRect(x + iSize - 1, y, x + iSize, y + iSize), rcClip, AfxSysPixel(COLOR_BTNHIGHLIGHT));
  AfxSfcFill(hDC->pSurface, AfxRect(x + 1, y + iSize - 2, x + iSize - 1, y + iSize - 1), rcClip, AfxSysPixel(COLOR_3DLIGHT));
  AfxSfcFill(hDC->pSurface, AfxRect(x + iSize - 2, y + 1, x + iSize - 1, y + iSize - 1), rcClip, AfxSysPixel(COLOR_3DLIGHT));
  AfxSfcFill(hDC->pSurface, AfxRect(x + 2, y + 2, x + iSize - 2, y + iSize - 2), rcClip,
             fGray ? AfxSysPixel(COLOR_BTNFACE) : AfxSysPixel(COLOR_WINDOW));
  if (nState & DFCS_CHECKED)
    {
    DWORD dwCheck = (nState & DFCS_INACTIVE) ? AfxSysPixel(COLOR_BTNSHADOW) : AfxSysPixel(COLOR_WINDOWTEXT);
    DrawCheckMark(hDC, x + 3, y + 3, dwCheck); // surface coordinates
    }
  }

// Arrow glyphs (centred in rc, surface coordinates)
static void DrawArrowGlyph(HDC hDC, const RECT &rcSfc, int iDir, DWORD dwColor, int iSize)
  {
  // iDir: 0 up, 1 down, 2 left, 3 right; iSize = rows of the triangle
  RECT rcClip;
  if (!AfxDCClip(hDC, rcClip)) return;
  int cx = (rcSfc.left + rcSfc.right) / 2, cy = (rcSfc.top + rcSfc.bottom) / 2;
  for (int i = 0; i < iSize; i++)
    {
    int iLen = 2 * (iSize - 1 - i) + 1;
    switch (iDir)
      {
      case 0: AfxSfcFill(hDC->pSurface, AfxRect(cx - iLen / 2, cy + iSize / 2 - i, cx + iLen / 2 + 1, cy + iSize / 2 - i + 1), rcClip, dwColor); break;
      case 1: AfxSfcFill(hDC->pSurface, AfxRect(cx - iLen / 2, cy - iSize / 2 + i, cx + iLen / 2 + 1, cy - iSize / 2 + i + 1), rcClip, dwColor); break;
      case 2: AfxSfcFill(hDC->pSurface, AfxRect(cx + iSize / 2 - i, cy - iLen / 2, cx + iSize / 2 - i + 1, cy + iLen / 2 + 1), rcClip, dwColor); break;
      case 3: AfxSfcFill(hDC->pSurface, AfxRect(cx - iSize / 2 + i, cy - iLen / 2, cx - iSize / 2 + i + 1, cy + iLen / 2 + 1), rcClip, dwColor); break;
      }
    }
  }

void AfxDrawScrollArrow(HDC hDC, const RECT &rc, UINT nState)
  {
  RECT r = rc;
  // Button face
  if (nState & DFCS_PUSHED)
    {
    RECT rcSfc = AfxDCToSfcRect(hDC, r);
    FillSfc(hDC, rcSfc, AfxSysPixel(COLOR_BTNFACE));
    DrawEdge(hDC, &r, BDR_SUNKENOUTER, BF_RECT | BF_FLAT);
    }
  else
    DrawEdge(hDC, &r, EDGE_RAISED, BF_RECT | BF_SOFT | BF_MIDDLE);
  RECT rcSfc = AfxDCToSfcRect(hDC, rc);
  if (nState & DFCS_PUSHED) OffsetRect(&rcSfc, 1, 1);
  int iDir = 1;
  switch (nState & 0xff)
    {
    case DFCS_SCROLLUP: iDir = 0; break;
    case DFCS_SCROLLDOWN: case DFCS_SCROLLCOMBOBOX: iDir = 1; break;
    case DFCS_SCROLLLEFT: iDir = 2; break;
    case DFCS_SCROLLRIGHT: iDir = 3; break;
    }
  int w = rc.right - rc.left, h = rc.bottom - rc.top;
  int iSize = std::max(2, std::min(4, (std::min(w, h) - 4) / 3));
  if (nState & DFCS_INACTIVE)
    {
    RECT rcShadow = rcSfc; OffsetRect(&rcShadow, 1, 1);
    DrawArrowGlyph(hDC, rcShadow, iDir, AfxSysPixel(COLOR_BTNHIGHLIGHT), iSize);
    DrawArrowGlyph(hDC, rcSfc, iDir, AfxSysPixel(COLOR_BTNSHADOW), iSize);
    }
  else
    DrawArrowGlyph(hDC, rcSfc, iDir, AfxSysPixel(COLOR_BTNTEXT), iSize);
  }

BOOL DrawFrameControl(HDC hdc, LPRECT lprc, UINT uType, UINT uState)
  {
  if (!hdc || !lprc) return FALSE;
  RECT rc = *lprc;
  switch (uType)
    {
    case DFC_BUTTON:
      if (uState & DFCS_BUTTONPUSH)
        {
        if (uState & (DFCS_PUSHED | DFCS_CHECKED))
          {
          RECT rcSfc = AfxDCToSfcRect(hdc, rc);
          FillSfc(hdc, rcSfc, AfxSysPixel(COLOR_BTNFACE));
          DrawEdge(hdc, &rc, (uState & DFCS_FLAT) ? BDR_SUNKENOUTER : EDGE_SUNKEN, BF_RECT | ((uState & DFCS_PUSHED) ? BF_FLAT : 0));
          }
        else
          DrawEdge(hdc, &rc, (uState & DFCS_FLAT) ? BDR_RAISEDINNER : EDGE_RAISED, BF_RECT | BF_SOFT | BF_MIDDLE);
        return TRUE;
        }
      AfxDrawCheckBox(hdc, rc, uState);
      return TRUE;
    case DFC_SCROLL:
      AfxDrawScrollArrow(hdc, rc, uState);
      return TRUE;
    case DFC_CAPTION:
      {
      DrawEdge(hdc, &rc, (uState & DFCS_PUSHED) ? EDGE_SUNKEN : EDGE_RAISED, BF_RECT | BF_SOFT | BF_MIDDLE);
      RECT rcSfc = AfxDCToSfcRect(hdc, *lprc);
      if (uState & DFCS_PUSHED) OffsetRect(&rcSfc, 1, 1);
      int cx = (rcSfc.left + rcSfc.right) / 2 - 4, cy = (rcSfc.top + rcSfc.bottom) / 2 - 4;
      DWORD dw = AfxSysPixel((uState & DFCS_INACTIVE) ? COLOR_BTNSHADOW : COLOR_BTNTEXT);
      if ((uState & 0xff) == DFCS_CAPTIONHELP)
        {
        static const char *const Help[8] = { "..####..", ".##..##.", ".....##.", "....##..", "...##...", "...##...", "........", "...##..." };
        DrawArt(hdc, cx, cy - 1, Help, 8, &dw, "#");
        }
      else
        {
        static const char *const Close[7] = { "##....##", ".##..##.", "..####..", "...##...", "..####..", ".##..##.", "##....##" };
        DrawArt(hdc, cx, cy, Close, 7, &dw, "#");
        }
      return TRUE;
      }
    case DFC_MENU:
      {
      RECT rcSfc = AfxDCToSfcRect(hdc, rc);
      DWORD dw = hdc->crText & 0xffffff ? AfxDCColor(hdc, hdc->crText) : 0;
      if ((uState & 0xff) == DFCS_MENUCHECK)
        DrawCheckMark(hdc, (rcSfc.left + rcSfc.right) / 2 - 3, (rcSfc.top + rcSfc.bottom) / 2 - 3, dw);
      else
        DrawArrowGlyph(hdc, rcSfc, 3, dw, 4);
      return TRUE;
      }
    }
  return FALSE;
  }

//==================================================================================
// Icons
//==================================================================================

HICON AfxCreateIcon(int cx, int cy, BOOL fCursor)
  {
  HICON hIcon = new HICON__;
  hIcon->cx = cx; hIcon->cy = cy;
  hIcon->fCursor = fCursor;
  hIcon->ptHotspot.x = hIcon->ptHotspot.y = 0;
  hIcon->nStockId = 0;
  hIcon->fShared = FALSE;
  hIcon->pImage = AfxSurfaceCreate(cx, cy);
  std::fill_n(hIcon->pImage->Pixels, (size_t)cx * cy, (DWORD)AFX_PIXEL_TRANSPARENT);
  return hIcon;
  }

void AfxDrawIconSurface(HDC hDC, int x, int y, const AfxSurface *pImage, int cx, int cy)
  {
  RECT rcClip;
  if (!pImage || !AfxDCClip(hDC, rcClip)) return;
  AfxSfcBlit(hDC->pSurface, AfxDCToSfcX(hDC, x), AfxDCToSfcY(hDC, y), pImage, 0, 0, std::min(cx, pImage->Wdt), std::min(cy, pImage->Hgt), rcClip, TRUE);
  }

BOOL DrawIcon(HDC hDC, int X, int Y, HICON hIcon)
  {
  if (!hDC || !hIcon) return FALSE;
  AfxDrawIconSurface(hDC, X, Y, hIcon->pImage, hIcon->cx, hIcon->cy);
  return TRUE;
  }

// The stock icons and cursors of LoadIcon/LoadCursor(NULL, ...), drawn here
HICON AfxMakeStockIcon(UINT nId, BOOL fCursor)
  {
  HICON hIcon = AfxCreateIcon(fCursor ? 32 : 32, 32, fCursor);
  hIcon->nStockId = nId;
  hIcon->fShared = TRUE;
  AfxSurface *pSfc = hIcon->pImage;
  auto Px = [&](int x, int y, DWORD c) { if (x >= 0 && y >= 0 && x < pSfc->Wdt && y < pSfc->Hgt) *AfxSfcPixel(pSfc, x, y) = c; };
  auto Disc = [&](double cx, double cy, double r, DWORD c)
    {
    for (int y = 0; y < 32; y++) for (int x = 0; x < 32; x++)
      if ((x + 0.5 - cx) * (x + 0.5 - cx) + (y + 0.5 - cy) * (y + 0.5 - cy) <= r * r) Px(x, y, c);
    };
  auto Art = [&](int x0, int y0, const char *const *pRows, int n, DWORD c)
    {
    for (int j = 0; j < n; j++) for (int i = 0; pRows[j][i]; i++) if (pRows[j][i] == '#') Px(x0 + i, y0 + j, c);
    };
  if (fCursor)
    {
    // Only the arrow has a picture; the window system maps the others to system cursors
    static const char *const Arrow[16] = {
      "K...........", "KK..........", "KWK.........", "KWWK........", "KWWWK.......", "KWWWWK......",
      "KWWWWWK.....", "KWWWWWWK....", "KWWWWWWWK...", "KWWWWWKKKK..", "KWWKWWK.....", "KWK.KWWK....",
      "KK..KWWK....", "K....KWWK...", ".....KWWK...", "......KK...." };
    for (int j = 0; j < 16; j++) for (int i = 0; Arrow[j][i]; i++)
      if (Arrow[j][i] != '.') Px(i, j, Arrow[j][i] == 'K' ? 0x000000 : 0xffffff);
    return hIcon;
    }
  switch (nId)
    {
    case 32513: // IDI_HAND
      {
      Disc(16, 16, 15, 0x000000); Disc(16, 16, 14, 0xff0000);
      for (int i = -6; i <= 6; i++)
        for (int t = -1; t <= 1; t++) { Px(16 + i + t, 16 + i, 0xffffff); Px(16 + i + t, 15 - i, 0xffffff); }
      break;
      }
    case 32514: // IDI_QUESTION
    case 32516: // IDI_ASTERISK
      {
      Disc(16, 15, 14, 0x000000); Disc(16, 15, 13, 0xffffff);
      for (int j = 0; j < 5; j++) for (int i = 0; i <= j; i++) Px(8 - i + j, 26 + j, j == 4 || i == 0 ? 0x000000 : 0xffffff);
      if (nId == 32514)
        {
        static const char *const Q[14] = { "..######..", ".########.", "###....###", "###....###", ".......###", "......###.",
          ".....###..", "....###...", "....###...", "....###...", "..........", "....###...", "....###...", "....###..." };
        Art(11, 8, Q, 14, 0x0000ff);
        }
      else
        {
        static const char *const I[16] = { "..###.", "..###.", "......", "######", "..####", "..####", "..####", "..####",
          "..####", "..####", "..####", "..####", "..####", "..####", "..####", "######" };
        Art(13, 6, I, 16, 0x0000ff);
        }
      break;
      }
    case 32515: // IDI_EXCLAMATION
      {
      for (int y = 2; y < 30; y++)
        {
        int hw = (y - 2) * 15 / 28;
        for (int x = 16 - hw - 1; x <= 16 + hw; x++)
          Px(x, y, (x == 16 - hw - 1 || x == 16 + hw || y == 29) ? 0x000000 : 0xffff00);
        }
      for (int y = 10; y < 22; y++) for (int x = 15; x < 18; x++) Px(x, y, 0x000000);
      for (int y = 24; y < 27; y++) for (int x = 15; x < 18; x++) Px(x, y, 0x000000);
      break;
      }
    default: // IDI_APPLICATION: a window
      {
      for (int y = 4; y < 28; y++) for (int x = 2; x < 30; x++)
        Px(x, y, (x == 2 || x == 29 || y == 4 || y == 27) ? 0x000000 : (y < 9 ? 0x000080 : 0xffffff));
      break;
      }
    }
  return hIcon;
  }
