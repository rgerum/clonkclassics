/* Port: mini MFC for the Clonk 4 frontend: GDI objects, DCs, bitmaps, palettes, regions */

/* Port: Win32 GDI on 32-bit surfaces (docs/frontend/AFX.md "Painting").
   Every handle the frontend creates points to an AfxGdiObject that is
   registered here; a handle that is not registered is an engine HBITMAP
   (StdDDrawPort.h) and is converted when used. DCs (HDC__) are views on a
   surface: a top-level window's backing store or a memory DC's bitmap. The
   clip region of a DC is a rectangle; complex regions clip to their
   bounding box. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <StdDDrawPort.h>
#include <StdFile.h>

#include <algorithm>
#include <map>
#include <unordered_set>

//==================================================================================
// Surfaces
//==================================================================================

AfxSurface *AfxSurfaceCreate(int iWdt, int iHgt)
  {
  AfxSurface *pSfc = new AfxSurface;
  pSfc->Wdt = std::max(iWdt, 0);
  pSfc->Hgt = std::max(iHgt, 0);
  pSfc->Pitch = pSfc->Wdt;
  pSfc->Pixels = NULL;
  pSfc->fOwned = TRUE;
  if (pSfc->Wdt * pSfc->Hgt)
    pSfc->Pixels = new DWORD[(size_t)pSfc->Wdt * pSfc->Hgt]();
  return pSfc;
  }

void AfxSurfaceResize(AfxSurface *pSfc, int iWdt, int iHgt)
  {
  if (!pSfc) return;
  iWdt = std::max(iWdt, 0); iHgt = std::max(iHgt, 0);
  if (iWdt == pSfc->Wdt && iHgt == pSfc->Hgt) return;
  DWORD *pNew = (iWdt * iHgt) ? new DWORD[(size_t)iWdt * iHgt]() : NULL;
  int w = std::min(iWdt, pSfc->Wdt), h = std::min(iHgt, pSfc->Hgt);
  for (int y = 0; y < h; y++)
    memcpy(pNew + (size_t)y * iWdt, AfxSfcPixel(pSfc, 0, y), w * sizeof(DWORD));
  if (pSfc->fOwned) delete [] pSfc->Pixels;
  pSfc->Pixels = pNew;
  pSfc->Wdt = iWdt; pSfc->Hgt = iHgt; pSfc->Pitch = iWdt;
  pSfc->fOwned = TRUE;
  }

void AfxSurfaceDestroy(AfxSurface *pSfc)
  {
  if (!pSfc) return;
  if (pSfc->fOwned) delete [] pSfc->Pixels;
  delete pSfc;
  }

//==================================================================================
// The object registry
//==================================================================================

static std::unordered_set<AfxGdiObject*> &GdiObjects()
  {
  static std::unordered_set<AfxGdiObject*> *pObjects = new std::unordered_set<AfxGdiObject*>; // Port: never destroyed (global objects use it in their destructors)
  return *pObjects;
  }

static std::unordered_set<HDC> &GdiDCs()
  {
  static std::unordered_set<HDC> *pDCs = new std::unordered_set<HDC>; // Port: never destroyed (global objects use it in their destructors)
  return *pDCs;
  }

AfxGdiObject *AfxGdiLookup(HGDIOBJ h)
  {
  if (!h) return NULL;
  auto &Objects = GdiObjects();
  auto it = Objects.find((AfxGdiObject*)h);
  return (it != Objects.end()) ? *it : NULL;
  }

void AfxGdiRegister(AfxGdiObject *pObj)
  {
  if (pObj) GdiObjects().insert(pObj);
  }

void AfxGdiUnregister(AfxGdiObject *pObj)
  {
  if (pObj) GdiObjects().erase(pObj);
  }

// A DIB section: its bits belong to the bitmap
struct AfxDIBSection : AfxBitmap
  {
  std::vector<DWORD> Buffer;
  };

static AfxBitmap *NewBitmap(int iWdt, int iHgt)
  {
  AfxBitmap *pBmp = new AfxBitmap;
  pBmp->nType = OBJ_BITMAP;
  pBmp->fStock = FALSE;
  pBmp->pSurface = AfxSurfaceCreate(iWdt, iHgt);
  pBmp->hdcSelected = NULL;
  AfxGdiRegister(pBmp);
  return pBmp;
  }

static void FreeObject(AfxGdiObject *pObj)
  {
  AfxGdiUnregister(pObj);
  if (pObj->nType == OBJ_BITMAP)
    {
    AfxBitmap *pBmp = (AfxBitmap*)pObj;
    if (pBmp->hdcSelected && GdiDCs().count(pBmp->hdcSelected))
      {
      // Still selected: Win32 fails; the port detaches it from the DC
      pBmp->hdcSelected->pSurface = NULL;
      pBmp->hdcSelected->hBitmap = NULL;
      }
    AfxSurfaceDestroy(pBmp->pSurface);
    }
  else if (pObj->nType == OBJ_BRUSH)
    {
    AfxBrush *pBrush = (AfxBrush*)pObj;
    if (pBrush->pPattern) FreeObject(pBrush->pPattern);
    }
  delete pObj;
  }

//==================================================================================
// Engine bitmaps (HBITMAP__ of StdDDrawPort.h)
//==================================================================================

struct EngineBitmapEntry
  {
  AfxBitmap *pBitmap;
  BYTE *pBits;
  int iWdt, iHgt;
  DWORD dwHash;
  };

static std::map<HBITMAP, EngineBitmapEntry> &EngineBitmaps()
  {
  static std::map<HBITMAP, EngineBitmapEntry> *pMap = new std::map<HBITMAP, EngineBitmapEntry>; // Port: never destroyed (global objects use it in their destructors)
  return *pMap;
  }

static DWORD HashEngineBitmap(HBITMAP hbm)
  {
  DWORD dwHash = 2166136261u;
  size_t iSize = (size_t)hbm->Pitch * hbm->Hgt;
  for (size_t i = 0; i < iSize; i++) dwHash = (dwHash ^ hbm->Bits[i]) * 16777619u;
  for (int i = 0; i < 256; i++)
    dwHash = (dwHash ^ (hbm->Colors[i].rgbRed | (hbm->Colors[i].rgbGreen << 8) | (hbm->Colors[i].rgbBlue << 16))) * 16777619u;
  return dwHash;
  }

AfxBitmap *AfxBitmapFromHandle(HBITMAP hbm)
  {
  if (!hbm) return NULL;
  AfxGdiObject *pObj = AfxGdiLookup(hbm);
  if (pObj) return (pObj->nType == OBJ_BITMAP) ? (AfxBitmap*)pObj : NULL;
  // An engine bitmap: an 8-bit bottom-up DIB with its colour table. The
  // engine frees it with DeleteBitmap, which the frontend cannot see, so
  // the cached conversion is checked against the bits.
  if (hbm->Wdt <= 0 || hbm->Hgt <= 0 || !hbm->Bits) return NULL;
  auto &Map = EngineBitmaps();
  DWORD dwHash = HashEngineBitmap(hbm);
  auto it = Map.find(hbm);
  if (it != Map.end())
    {
    EngineBitmapEntry &e = it->second;
    if (e.pBits == hbm->Bits && e.iWdt == hbm->Wdt && e.iHgt == hbm->Hgt && e.dwHash == dwHash
        && AfxGdiLookup(e.pBitmap))
      return e.pBitmap;
    if (AfxGdiLookup(e.pBitmap)) FreeObject(e.pBitmap);
    Map.erase(it);
    }
  AfxBitmap *pBmp = NewBitmap(hbm->Wdt, hbm->Hgt);
  DWORD Colors[256];
  for (int i = 0; i < 256; i++)
    Colors[i] = (hbm->Colors[i].rgbRed << 16) | (hbm->Colors[i].rgbGreen << 8) | hbm->Colors[i].rgbBlue;
  for (int y = 0; y < hbm->Hgt; y++)
    {
    const BYTE *pRow = hbm->Bits + (size_t)(hbm->Hgt - 1 - y) * hbm->Pitch;
    DWORD *pDst = AfxSfcPixel(pBmp->pSurface, 0, y);
    for (int x = 0; x < hbm->Wdt; x++) pDst[x] = Colors[pRow[x]];
    }
  EngineBitmapEntry e = { pBmp, hbm->Bits, hbm->Wdt, hbm->Hgt, dwHash };
  Map[hbm] = e;
  return pBmp;
  }

static BOOL ForgetEngineBitmap(HGDIOBJ h)
  {
  auto &Map = EngineBitmaps();
  auto it = Map.find((HBITMAP)h);
  if (it == Map.end()) return FALSE;
  if (AfxGdiLookup(it->second.pBitmap)) FreeObject(it->second.pBitmap);
  Map.erase(it);
  return TRUE;
  }

//==================================================================================
// DIBs
//==================================================================================

int AfxDIBColorCount(const BITMAPINFOHEADER *pbmih)
  {
  if (pbmih->biBitCount <= 8)
    return pbmih->biClrUsed ? (int)pbmih->biClrUsed : (1 << pbmih->biBitCount);
  if (pbmih->biCompression == BI_BITFIELDS) return 3;
  return pbmih->biClrUsed;
  }

static int MaskShift(DWORD dwMask)
  {
  int i = 0;
  if (!dwMask) return 0;
  while (!(dwMask & 1)) { dwMask >>= 1; i++; }
  return i;
  }

static DWORD MaskScale(DWORD dwValue, DWORD dwMask)
  {
  // A masked channel scaled to 0..255
  if (!dwMask) return 0;
  DWORD dwMax = dwMask >> MaskShift(dwMask);
  return (((dwValue & dwMask) >> MaskShift(dwMask)) * 255 + dwMax / 2) / dwMax;
  }

BOOL AfxDecodeDIB(const BITMAPINFO *pbmi, const void *pBits, UINT iUsage, HDC hDC,
                  std::vector<DWORD> &rPixels, int &iWdt, int &iHgt)
  {
  if (!pbmi) return FALSE;
  const BITMAPINFOHEADER &bih = pbmi->bmiHeader;
  if (bih.biSize < 40) return FALSE; // no BITMAPCOREHEADER in the 1998 data
  iWdt = bih.biWidth;
  BOOL fTopDown = bih.biHeight < 0;
  iHgt = fTopDown ? -bih.biHeight : bih.biHeight;
  if (iWdt <= 0 || iHgt <= 0 || iWdt > 16384 || iHgt > 16384) return FALSE;
  int iColors = AfxDIBColorCount(&bih);
  const BYTE *pColorTable = (const BYTE*)pbmi + bih.biSize;
  if (!pBits) pBits = pColorTable + iColors * (iUsage == DIB_PAL_COLORS ? 2 : 4);
  // The colour table as pixels
  DWORD Palette[256] = { 0 };
  if (bih.biBitCount <= 8)
    for (int i = 0; i < std::min(iColors, 256); i++)
      {
      if (iUsage == DIB_PAL_COLORS)
        Palette[i] = AfxDCColor(hDC, PALETTEINDEX(((const WORD*)pColorTable)[i]));
      else
        {
        const RGBQUAD &q = ((const RGBQUAD*)pColorTable)[i];
        Palette[i] = (q.rgbRed << 16) | (q.rgbGreen << 8) | q.rgbBlue;
        }
      }
  rPixels.assign((size_t)iWdt * iHgt, 0);
  const BYTE *pSrc = (const BYTE*)pBits;
  // Row y of the DIB (bottom-up unless fTopDown) to row r of the result
  auto RowOut = [&](int y) -> DWORD* { return &rPixels[(size_t)(fTopDown ? y : iHgt - 1 - y) * iWdt]; };
  if (bih.biCompression == BI_RLE8 || bih.biCompression == BI_RLE4)
    {
    // Run length encoded (bottom-up)
    BOOL fRLE4 = bih.biCompression == BI_RLE4;
    DWORD dwSize = bih.biSizeImage ? bih.biSizeImage : 0x7fffffff;
    DWORD p = 0; int x = 0, y = 0;
    auto Put = [&](int iIndex) { if (x < iWdt && y < iHgt) RowOut(y)[x] = Palette[iIndex & 0xff]; x++; };
    while (p + 1 < dwSize && y < iHgt)
      {
      BYTE b0 = pSrc[p++], b1 = pSrc[p++];
      if (b0)
        {
        for (int i = 0; i < b0; i++)
          Put(fRLE4 ? ((i & 1) ? (b1 & 0x0f) : (b1 >> 4)) : b1);
        }
      else if (b1 == 0) { x = 0; y++; }
      else if (b1 == 1) break;
      else if (b1 == 2) { if (p + 1 >= dwSize) break; x += pSrc[p++]; y += pSrc[p++]; }
      else
        {
        int n = b1;
        if (fRLE4)
          {
          for (int i = 0; i < n; i++) Put((i & 1) ? (pSrc[p + i / 2] & 0x0f) : (pSrc[p + i / 2] >> 4));
          int iBytes = (n + 1) / 2;
          p += iBytes + (iBytes & 1);
          }
        else
          {
          for (int i = 0; i < n; i++) Put(pSrc[p + i]);
          p += n + (n & 1);
          }
        }
      }
    return TRUE;
    }
  int iBpp = bih.biBitCount;
  int iStride = ((iWdt * iBpp + 31) / 32) * 4;
  DWORD dwRMask = 0x7c00, dwGMask = 0x03e0, dwBMask = 0x001f;
  if (bih.biCompression == BI_BITFIELDS)
    {
    const DWORD *pMasks = (const DWORD*)pColorTable;
    dwRMask = pMasks[0]; dwGMask = pMasks[1]; dwBMask = pMasks[2];
    }
  else if (iBpp == 32) { dwRMask = 0xff0000; dwGMask = 0xff00; dwBMask = 0xff; }
  for (int y = 0; y < iHgt; y++)
    {
    const BYTE *pRow = pSrc + (size_t)y * iStride;
    DWORD *pDst = RowOut(y);
    switch (iBpp)
      {
      case 1:
        for (int x = 0; x < iWdt; x++) pDst[x] = Palette[(pRow[x >> 3] >> (7 - (x & 7))) & 1];
        break;
      case 4:
        for (int x = 0; x < iWdt; x++) pDst[x] = Palette[(x & 1) ? (pRow[x >> 1] & 0x0f) : (pRow[x >> 1] >> 4)];
        break;
      case 8:
        for (int x = 0; x < iWdt; x++) pDst[x] = Palette[pRow[x]];
        break;
      case 16:
        for (int x = 0; x < iWdt; x++)
          {
          DWORD v = pRow[2 * x] | (pRow[2 * x + 1] << 8);
          pDst[x] = (MaskScale(v, dwRMask) << 16) | (MaskScale(v, dwGMask) << 8) | MaskScale(v, dwBMask);
          }
        break;
      case 24:
        for (int x = 0; x < iWdt; x++)
          pDst[x] = (pRow[3 * x + 2] << 16) | (pRow[3 * x + 1] << 8) | pRow[3 * x];
        break;
      case 32:
        for (int x = 0; x < iWdt; x++)
          {
          DWORD v = ((const DWORD*)pRow)[x];
          pDst[x] = (MaskScale(v, dwRMask) << 16) | (MaskScale(v, dwGMask) << 8) | MaskScale(v, dwBMask);
          }
        break;
      default:
        return FALSE;
      }
    }
  return TRUE;
  }

AfxBitmap *AfxBitmapFromDIB(const BITMAPINFO *pbmi, const void *pBits)
  {
  std::vector<DWORD> Pixels; int iWdt, iHgt;
  if (!AfxDecodeDIB(pbmi, pBits, DIB_RGB_COLORS, NULL, Pixels, iWdt, iHgt)) return NULL;
  AfxBitmap *pBmp = NewBitmap(iWdt, iHgt);
  memcpy(pBmp->pSurface->Pixels, Pixels.data(), Pixels.size() * sizeof(DWORD));
  return pBmp;
  }

//==================================================================================
// Stock objects
//==================================================================================

static AfxGdiObject *StockObjects[DEFAULT_GUI_FONT + 1];
static AfxBitmap *StockBitmap = NULL; // the 1x1 bitmap of new memory DCs

static AfxFont *MakeFont(const LOGFONT &lf)
  {
  AfxFont *pFont = new AfxFont;
  pFont->nType = OBJ_FONT;
  pFont->fStock = FALSE;
  pFont->lf = lf;
  // Port: the bitmap font has a 13 pixel cell with 11 pixels above the
  // baseline ("MS Sans Serif" 8 pt at 96 dpi: lfHeight -11). Larger fonts
  // are drawn at integer multiples.
  int iScale = 1;
  if (lf.lfHeight < 0) iScale = (-lf.lfHeight + 5) / 11;
  else if (lf.lfHeight > 0) iScale = (lf.lfHeight + 6) / 13;
  pFont->iScale = std::max(1, std::min(iScale, 8));
  pFont->iHeight = 13 * pFont->iScale;
  pFont->iAscent = 11 * pFont->iScale;
  pFont->fBold = lf.lfWeight >= FW_SEMIBOLD;
  AfxGdiRegister(pFont);
  return pFont;
  }

static LOGFONT GuiLogFont(BOOL fBold)
  {
  LOGFONT lf;
  memset(&lf, 0, sizeof(lf));
  lf.lfHeight = -11;
  lf.lfWeight = fBold ? FW_BOLD : FW_NORMAL;
  lf.lfCharSet = ANSI_CHARSET;
  lf.lfPitchAndFamily = VARIABLE_PITCH | FF_SWISS;
  strcpy(lf.lfFaceName, "MS Sans Serif");
  return lf;
  }

HFONT AfxGetDefaultGuiFont(BOOL fBold)
  {
  static AfxFont *pBold = NULL;
  if (!fBold) return (HFONT)GetStockObject(DEFAULT_GUI_FONT);
  if (!pBold) { pBold = MakeFont(GuiLogFont(TRUE)); pBold->fStock = TRUE; }
  return (HFONT)pBold;
  }

static AfxBrush *MakeBrush(UINT nStyle, COLORREF cr, int iHatch)
  {
  AfxBrush *pBrush = new AfxBrush;
  pBrush->nType = OBJ_BRUSH;
  pBrush->fStock = FALSE;
  pBrush->nStyle = nStyle;
  pBrush->crColor = cr;
  pBrush->iHatch = iHatch;
  pBrush->pPattern = NULL;
  pBrush->iSysColor = -1;
  AfxGdiRegister(pBrush);
  return pBrush;
  }

static AfxPen *MakePen(int iStyle, int iWidth, COLORREF cr)
  {
  AfxPen *pPen = new AfxPen;
  pPen->nType = OBJ_PEN;
  pPen->fStock = FALSE;
  pPen->iStyle = iStyle;
  pPen->iWidth = std::max(iWidth, 1);
  pPen->crColor = cr;
  AfxGdiRegister(pPen);
  return pPen;
  }

HGDIOBJ GetStockObject(int i)
  {
  if (i < 0 || i > DEFAULT_GUI_FONT) return NULL;
  if (!StockObjects[i])
    {
    AfxGdiObject *pObj = NULL;
    switch (i)
      {
      case WHITE_BRUSH: pObj = MakeBrush(BS_SOLID, RGB(255, 255, 255), 0); break;
      case LTGRAY_BRUSH: pObj = MakeBrush(BS_SOLID, RGB(192, 192, 192), 0); break;
      case GRAY_BRUSH: pObj = MakeBrush(BS_SOLID, RGB(128, 128, 128), 0); break;
      case DKGRAY_BRUSH: pObj = MakeBrush(BS_SOLID, RGB(64, 64, 64), 0); break;
      case BLACK_BRUSH: pObj = MakeBrush(BS_SOLID, RGB(0, 0, 0), 0); break;
      case NULL_BRUSH: pObj = MakeBrush(BS_NULL, 0, 0); break;
      case WHITE_PEN: pObj = MakePen(PS_SOLID, 1, RGB(255, 255, 255)); break;
      case BLACK_PEN: pObj = MakePen(PS_SOLID, 1, RGB(0, 0, 0)); break;
      case NULL_PEN: pObj = MakePen(PS_NULL, 1, 0); break;
      case OEM_FIXED_FONT: case ANSI_FIXED_FONT: case ANSI_VAR_FONT: case SYSTEM_FONT:
      case DEVICE_DEFAULT_FONT: case SYSTEM_FIXED_FONT: case DEFAULT_GUI_FONT:
        // Port: every font is the bitmap font
        pObj = MakeFont(GuiLogFont(FALSE));
        if (i != DEFAULT_GUI_FONT && i != ANSI_VAR_FONT)
          strcpy(((AfxFont*)pObj)->lf.lfFaceName, (i == SYSTEM_FONT) ? "System" : "Fixedsys");
        break;
      case DEFAULT_PALETTE:
        {
        AfxPalette *pPal = new AfxPalette;
        pPal->nType = OBJ_PAL;
        // The 20 static colours
        static const BYTE Static[20][3] = {
          {0,0,0},{128,0,0},{0,128,0},{128,128,0},{0,0,128},{128,0,128},{0,128,128},{192,192,192},
          {192,220,192},{166,202,240},{255,251,240},{160,160,164},{128,128,128},{255,0,0},{0,255,0},
          {255,255,0},{0,0,255},{255,0,255},{0,255,255},{255,255,255} };
        for (int c = 0; c < 20; c++)
          {
          PALETTEENTRY pe = { Static[c][0], Static[c][1], Static[c][2], 0 };
          pPal->Entries.push_back(pe);
          }
        AfxGdiRegister(pPal);
        pObj = pPal;
        break;
        }
      default: return NULL;
      }
    pObj->fStock = TRUE;
    StockObjects[i] = pObj;
    }
  return (HGDIOBJ)StockObjects[i];
  }

static AfxBitmap *GetStockBitmap()
  {
  if (!StockBitmap)
    {
    StockBitmap = NewBitmap(1, 1);
    StockBitmap->fStock = TRUE;
    }
  return StockBitmap;
  }

HBRUSH GetSysColorBrush(int nIndex)
  {
  static AfxBrush *pBrushes[COLOR_INFOBK + 1];
  if (nIndex < 0 || nIndex > COLOR_INFOBK) return NULL;
  if (!pBrushes[nIndex])
    {
    pBrushes[nIndex] = MakeBrush(BS_SOLID, AfxSysColor(nIndex), 0);
    pBrushes[nIndex]->fStock = TRUE;
    pBrushes[nIndex]->iSysColor = nIndex;
    }
  return (HBRUSH)pBrushes[nIndex];
  }

AfxPen *AfxPenFromHandle(HPEN hPen)
  {
  AfxGdiObject *pObj = AfxGdiLookup(hPen);
  if (pObj && pObj->nType == OBJ_PEN) return (AfxPen*)pObj;
  return (AfxPen*)GetStockObject(BLACK_PEN);
  }

AfxBrush *AfxBrushFromHandle(HBRUSH hBrush)
  {
  // COLOR_x+1 values (WNDCLASS hbrBackground, FillRect)
  if ((uintptr_t)hBrush >= 1 && (uintptr_t)hBrush <= COLOR_INFOBK + 1)
    return (AfxBrush*)GetSysColorBrush((int)(uintptr_t)hBrush - 1);
  AfxGdiObject *pObj = AfxGdiLookup(hBrush);
  if (pObj && pObj->nType == OBJ_BRUSH) return (AfxBrush*)pObj;
  return NULL;
  }

AfxFont *AfxFontFromHandle(HFONT hFont)
  {
  AfxGdiObject *pObj = AfxGdiLookup(hFont);
  if (pObj && pObj->nType == OBJ_FONT) return (AfxFont*)pObj;
  return (AfxFont*)GetStockObject(DEFAULT_GUI_FONT);
  }

AfxPalette *AfxPaletteFromHandle(HPALETTE hPal)
  {
  AfxGdiObject *pObj = AfxGdiLookup(hPal);
  if (pObj && pObj->nType == OBJ_PAL) return (AfxPalette*)pObj;
  return NULL;
  }

//==================================================================================
// Object creation
//==================================================================================

HPEN CreatePen(int iStyle, int cWidth, COLORREF color)
  {
  return (HPEN)MakePen(iStyle, cWidth, color);
  }

HPEN CreatePenIndirect(const LOGPEN *plpen)
  {
  if (!plpen) return NULL;
  return CreatePen(plpen->lopnStyle, plpen->lopnWidth.x, plpen->lopnColor);
  }

HBRUSH CreateSolidBrush(COLORREF color)
  {
  return (HBRUSH)MakeBrush(BS_SOLID, color, 0);
  }

HBRUSH CreateHatchBrush(int iHatch, COLORREF color)
  {
  return (HBRUSH)MakeBrush(BS_HATCHED, color, iHatch);
  }

HBRUSH CreatePatternBrush(HBITMAP hbm)
  {
  AfxBitmap *pSrc = AfxBitmapFromHandle(hbm);
  if (!pSrc || !pSrc->pSurface) return NULL;
  AfxBrush *pBrush = MakeBrush(BS_PATTERN, 0, 0);
  // Win32 copies the bitmap
  AfxSurface *pSfc = pSrc->pSurface;
  pBrush->pPattern = NewBitmap(pSfc->Wdt, pSfc->Hgt);
  AfxGdiUnregister(pBrush->pPattern); // owned by the brush, not a handle
  for (int y = 0; y < pSfc->Hgt; y++)
    memcpy(AfxSfcPixel(pBrush->pPattern->pSurface, 0, y), AfxSfcPixel(pSfc, 0, y), pSfc->Wdt * sizeof(DWORD));
  return (HBRUSH)pBrush;
  }

HBRUSH CreateBrushIndirect(const LOGBRUSH *plbrush)
  {
  if (!plbrush) return NULL;
  switch (plbrush->lbStyle)
    {
    case BS_SOLID: return CreateSolidBrush(plbrush->lbColor);
    case BS_NULL: return (HBRUSH)GetStockObject(NULL_BRUSH);
    case BS_HATCHED: return CreateHatchBrush((int)plbrush->lbHatch, plbrush->lbColor);
    case BS_PATTERN: return CreatePatternBrush((HBITMAP)plbrush->lbHatch);
    }
  return NULL;
  }

HFONT CreateFontIndirect(const LOGFONT *lplf)
  {
  if (!lplf) return NULL;
  return (HFONT)MakeFont(*lplf);
  }

HBITMAP CreateBitmap(int nWidth, int nHeight, UINT nPlanes, UINT nBitCount, const void *lpBits)
  {
  if (nWidth <= 0 || nHeight <= 0) return NULL;
  AfxBitmap *pBmp = NewBitmap(nWidth, nHeight);
  if (lpBits)
    {
    // Device dependent bits: rows padded to WORDs, top-down
    int iBpp = nPlanes * nBitCount;
    int iStride = ((nWidth * iBpp + 15) / 16) * 2;
    const BYTE *pSrc = (const BYTE*)lpBits;
    for (int y = 0; y < nHeight; y++)
      {
      const BYTE *pRow = pSrc + (size_t)y * iStride;
      DWORD *pDst = AfxSfcPixel(pBmp->pSurface, 0, y);
      for (int x = 0; x < nWidth; x++)
        switch (iBpp)
          {
          case 1: pDst[x] = ((pRow[x >> 3] >> (7 - (x & 7))) & 1) ? 0xffffff : 0; break;
          case 8: pDst[x] = pRow[x] * 0x010101; break;
          case 16: { DWORD v = pRow[2 * x] | (pRow[2 * x + 1] << 8);
                     pDst[x] = (MaskScale(v, 0xf800) << 16) | (MaskScale(v, 0x07e0) << 8) | MaskScale(v, 0x1f); break; }
          case 24: pDst[x] = (pRow[3 * x + 2] << 16) | (pRow[3 * x + 1] << 8) | pRow[3 * x]; break;
          case 32: pDst[x] = ((const DWORD*)pRow)[x] & 0xffffff; break;
          }
      }
    }
  return (HBITMAP)pBmp;
  }

HBITMAP CreateCompatibleBitmap(HDC hdc, int cx, int cy)
  {
  return (HBITMAP)NewBitmap(std::max(cx, 1), std::max(cy, 1));
  }

HBITMAP CreateDIBitmap(HDC hdc, const BITMAPINFOHEADER *pbmih, DWORD flInit, const void *pjBits,
                       const BITMAPINFO *pbmi, UINT iUsage)
  {
  if (!pbmih) return NULL;
  if (!(flInit & CBM_INIT) || !pbmi)
    return CreateCompatibleBitmap(hdc, pbmih->biWidth, pbmih->biHeight < 0 ? -pbmih->biHeight : pbmih->biHeight);
  std::vector<DWORD> Pixels; int iWdt, iHgt;
  if (!AfxDecodeDIB(pbmi, pjBits, iUsage, hdc, Pixels, iWdt, iHgt)) return NULL;
  AfxBitmap *pBmp = NewBitmap(iWdt, iHgt);
  memcpy(pBmp->pSurface->Pixels, Pixels.data(), Pixels.size() * sizeof(DWORD));
  return (HBITMAP)pBmp;
  }

HBITMAP CreateDIBSection(HDC hdc, const BITMAPINFO *pbmi, UINT usage, void **ppvBits, HANDLE hSection, DWORD offset)
  {
  // Port: only 32-bit BI_RGB sections share their bits with the surface
  // (a bottom-up section is a surface with a negative pitch)
  if (ppvBits) *ppvBits = NULL;
  if (!pbmi || pbmi->bmiHeader.biBitCount != 32 || pbmi->bmiHeader.biCompression != BI_RGB) return NULL;
  int iWdt = pbmi->bmiHeader.biWidth, iHgt = pbmi->bmiHeader.biHeight;
  BOOL fTopDown = iHgt < 0; if (fTopDown) iHgt = -iHgt;
  if (iWdt <= 0 || iHgt <= 0) return NULL;
  AfxDIBSection *pBmp = new AfxDIBSection;
  pBmp->nType = OBJ_BITMAP;
  pBmp->fStock = FALSE;
  pBmp->hdcSelected = NULL;
  pBmp->Buffer.assign((size_t)iWdt * iHgt, 0);
  AfxSurface *pSfc = new AfxSurface;
  pSfc->Wdt = iWdt; pSfc->Hgt = iHgt; pSfc->fOwned = FALSE;
  if (fTopDown) { pSfc->Pixels = pBmp->Buffer.data(); pSfc->Pitch = iWdt; }
  else { pSfc->Pixels = pBmp->Buffer.data() + (size_t)(iHgt - 1) * iWdt; pSfc->Pitch = -iWdt; }
  pBmp->pSurface = pSfc;
  AfxGdiRegister(pBmp);
  if (ppvBits) *ppvBits = pBmp->Buffer.data();
  return (HBITMAP)pBmp;
  }

int GetDIBits(HDC hdc, HBITMAP hbm, UINT start, UINT cLines, LPVOID lpvBits, LPBITMAPINFO lpbmi, UINT usage)
  {
  AfxBitmap *pBmp = AfxBitmapFromHandle(hbm);
  if (!pBmp || !pBmp->pSurface || !lpbmi) return 0;
  AfxSurface *pSfc = pBmp->pSurface;
  BITMAPINFOHEADER &bih = lpbmi->bmiHeader;
  if (!lpvBits)
    {
    // Fill in the format
    if (!bih.biBitCount) bih.biBitCount = 32;
    bih.biWidth = pSfc->Wdt;
    bih.biHeight = pSfc->Hgt;
    bih.biPlanes = 1;
    bih.biCompression = BI_RGB;
    bih.biSizeImage = ((pSfc->Wdt * bih.biBitCount + 31) / 32) * 4 * pSfc->Hgt;
    return pSfc->Hgt;
    }
  int iBpp = bih.biBitCount;
  if (iBpp != 24 && iBpp != 32) return 0; // Port: only true colour
  BOOL fTopDown = bih.biHeight < 0;
  int iStride = ((pSfc->Wdt * iBpp + 31) / 32) * 4;
  int iLines = 0;
  for (UINT l = 0; l < cLines; l++)
    {
    int iDIBRow = start + l; // counted from the bottom unless top-down
    int y = fTopDown ? iDIBRow : pSfc->Hgt - 1 - iDIBRow;
    if (y < 0 || y >= pSfc->Hgt) continue;
    BYTE *pRow = (BYTE*)lpvBits + (size_t)l * iStride;
    const DWORD *pSrc = AfxSfcPixel(pSfc, 0, y);
    for (int x = 0; x < pSfc->Wdt; x++)
      if (iBpp == 32) ((DWORD*)pRow)[x] = pSrc[x] & 0xffffff;
      else { pRow[3 * x] = (BYTE)pSrc[x]; pRow[3 * x + 1] = (BYTE)(pSrc[x] >> 8); pRow[3 * x + 2] = (BYTE)(pSrc[x] >> 16); }
    iLines++;
    }
  return iLines;
  }

int SetDIBits(HDC hdc, HBITMAP hbm, UINT start, UINT cLines, const void *lpBits, const BITMAPINFO *lpbmi, UINT ColorUse)
  {
  AfxBitmap *pBmp = AfxBitmapFromHandle(hbm);
  if (!pBmp || !pBmp->pSurface || !lpbmi || !lpBits) return 0;
  std::vector<DWORD> Pixels; int iWdt, iHgt;
  if (!AfxDecodeDIB(lpbmi, lpBits, ColorUse, hdc, Pixels, iWdt, iHgt)) return 0;
  BOOL fTopDown = lpbmi->bmiHeader.biHeight < 0;
  AfxSurface *pSfc = pBmp->pSurface;
  int iLines = 0;
  for (UINT l = 0; l < cLines; l++)
    {
    int iDIBRow = start + l;
    int yDIB = fTopDown ? iDIBRow : iHgt - 1 - iDIBRow;      // in the decoded picture
    int yBmp = fTopDown ? iDIBRow : pSfc->Hgt - 1 - iDIBRow; // in the bitmap
    if (yDIB < 0 || yDIB >= iHgt || yBmp < 0 || yBmp >= pSfc->Hgt) continue;
    memcpy(AfxSfcPixel(pSfc, 0, yBmp), &Pixels[(size_t)yDIB * iWdt], std::min(iWdt, pSfc->Wdt) * sizeof(DWORD));
    iLines++;
    }
  return iLines;
  }

//==================================================================================
// Palettes
//==================================================================================

HPALETTE CreatePalette(const LOGPALETTE *plpal)
  {
  if (!plpal) return NULL;
  AfxPalette *pPal = new AfxPalette;
  pPal->nType = OBJ_PAL;
  pPal->fStock = FALSE;
  pPal->Entries.assign(plpal->palPalEntry, plpal->palPalEntry + plpal->palNumEntries);
  AfxGdiRegister(pPal);
  return (HPALETTE)pPal;
  }

UINT GetPaletteEntries(HPALETTE hpal, UINT iStart, UINT cEntries, LPPALETTEENTRY pPalEntries)
  {
  AfxPalette *pPal = AfxPaletteFromHandle(hpal);
  if (!pPal) return 0;
  if (!pPalEntries) return (UINT)pPal->Entries.size();
  UINT n = 0;
  for (; n < cEntries && iStart + n < pPal->Entries.size(); n++) pPalEntries[n] = pPal->Entries[iStart + n];
  return n;
  }

UINT SetPaletteEntries(HPALETTE hpal, UINT iStart, UINT cEntries, const PALETTEENTRY *pPalEntries)
  {
  AfxPalette *pPal = AfxPaletteFromHandle(hpal);
  if (!pPal || !pPalEntries) return 0;
  UINT n = 0;
  for (; n < cEntries && iStart + n < pPal->Entries.size(); n++) pPal->Entries[iStart + n] = pPalEntries[n];
  return n;
  }

UINT GetNearestPaletteIndex(HPALETTE h, COLORREF color)
  {
  AfxPalette *pPal = AfxPaletteFromHandle(h);
  if (!pPal || pPal->Entries.empty()) return CLR_INVALID;
  int r = GetRValue(color), g = GetGValue(color), b = GetBValue(color);
  UINT iBest = 0; int iBestDist = INT_MAX;
  for (UINT i = 0; i < pPal->Entries.size(); i++)
    {
    const PALETTEENTRY &pe = pPal->Entries[i];
    int d = (pe.peRed - r) * (pe.peRed - r) + (pe.peGreen - g) * (pe.peGreen - g) + (pe.peBlue - b) * (pe.peBlue - b);
    if (d < iBestDist) { iBestDist = d; iBest = i; }
    }
  return iBest;
  }

HPALETTE SelectPalette(HDC hdc, HPALETTE hPal, BOOL bForceBkgd)
  {
  if (!hdc) return NULL;
  HPALETTE hOld = hdc->hPalette;
  hdc->hPalette = hPal ? hPal : (HPALETTE)GetStockObject(DEFAULT_PALETTE);
  return hOld ? hOld : (HPALETTE)GetStockObject(DEFAULT_PALETTE);
  }

UINT RealizePalette(HDC hdc)
  {
  // Port: a 32-bit surface has no hardware palette; PALETTEINDEX colours
  // resolve through the selected palette when drawn
  return 0;
  }

//==================================================================================
// Colours
//==================================================================================

DWORD AfxDCColor(HDC hDC, COLORREF cr)
  {
  if ((cr & 0xff000000) == 0x01000000)
    {
    // PALETTEINDEX
    AfxPalette *pPal = hDC ? AfxPaletteFromHandle(hDC->hPalette) : NULL;
    if (!pPal) pPal = (AfxPalette*)GetStockObject(DEFAULT_PALETTE);
    UINT i = cr & 0xffff;
    if (i >= pPal->Entries.size()) return 0;
    const PALETTEENTRY &pe = pPal->Entries[i];
    return (pe.peRed << 16) | (pe.peGreen << 8) | pe.peBlue;
    }
  return AfxColorToPixel(cr & 0xffffff);
  }

//==================================================================================
// Regions
//==================================================================================

typedef std::vector<RECT> RectList;

static AfxRgn *RgnFromHandle(HRGN h)
  {
  AfxGdiObject *pObj = AfxGdiLookup(h);
  if (pObj && pObj->nType == OBJ_REGION) return (AfxRgn*)pObj;
  return NULL;
  }

static RECT RgnBox(const RectList &Rects)
  {
  RECT rc = { 0, 0, 0, 0 };
  BOOL fFirst = TRUE;
  for (const RECT &r : Rects)
    {
    if (IsRectEmpty(&r)) continue;
    if (fFirst) { rc = r; fFirst = FALSE; }
    else UnionRect(&rc, &rc, &r);
    }
  return rc;
  }

static int RgnType(const RectList &Rects)
  {
  int n = 0;
  for (const RECT &r : Rects) if (!IsRectEmpty(&r)) n++;
  return n == 0 ? NULLREGION : (n == 1 ? SIMPLEREGION : COMPLEXREGION);
  }

static BOOL RgnContains(const RectList &Rects, int x, int y)
  {
  POINT pt = { x, y };
  for (const RECT &r : Rects) if (PtInRect(&r, pt)) return TRUE;
  return FALSE;
  }

// Combines two rectangle unions on the grid of their edges
static RectList RgnCombine(const RectList &a, const RectList &b, int iMode)
  {
  std::vector<int> xs, ys;
  for (const RectList *p : { &a, &b })
    for (const RECT &r : *p)
      if (!IsRectEmpty(&r)) { xs.push_back(r.left); xs.push_back(r.right); ys.push_back(r.top); ys.push_back(r.bottom); }
  std::sort(xs.begin(), xs.end()); xs.erase(std::unique(xs.begin(), xs.end()), xs.end());
  std::sort(ys.begin(), ys.end()); ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
  RectList Result;
  for (size_t j = 0; j + 1 < ys.size(); j++)
    {
    RectList Band;
    for (size_t i = 0; i + 1 < xs.size(); i++)
      {
      int cx = xs[i], cy = ys[j];
      BOOL fA = RgnContains(a, cx, cy), fB = RgnContains(b, cx, cy), fIn = FALSE;
      switch (iMode)
        {
        case RGN_AND: fIn = fA && fB; break;
        case RGN_OR: fIn = fA || fB; break;
        case RGN_XOR: fIn = fA != fB; break;
        case RGN_DIFF: fIn = fA && !fB; break;
        case RGN_COPY: fIn = fA; break;
        }
      if (!fIn) continue;
      if (!Band.empty() && Band.back().right == xs[i]) Band.back().right = xs[i + 1];
      else Band.push_back(AfxRect(xs[i], ys[j], xs[i + 1], ys[j + 1]));
      }
    // Merge with the band above when it has the same spans
    BOOL fMerged = FALSE;
    if (!Band.empty() && !Result.empty())
      {
      size_t n = Band.size();
      if (Result.size() >= n)
        {
        size_t k = Result.size() - n;
        fMerged = TRUE;
        for (size_t m = 0; m < n; m++)
          {
          const RECT &u = Result[k + m];
          if (u.bottom != Band[m].top || u.left != Band[m].left || u.right != Band[m].right) { fMerged = FALSE; break; }
          }
        if (fMerged)
          {
          // the merged rects must be exactly the last band
          if (k > 0 && Result[k - 1].bottom == Result[k].bottom) fMerged = FALSE;
          }
        if (fMerged) for (size_t m = 0; m < n; m++) Result[k + m].bottom = Band[m].bottom;
        }
      }
    if (!fMerged) Result.insert(Result.end(), Band.begin(), Band.end());
    }
  return Result;
  }

HRGN CreateRectRgn(int x1, int y1, int x2, int y2)
  {
  AfxRgn *pRgn = new AfxRgn;
  pRgn->nType = OBJ_REGION;
  pRgn->fStock = FALSE;
  RECT rc = AfxRect(std::min(x1, x2), std::min(y1, y2), std::max(x1, x2), std::max(y1, y2));
  if (!IsRectEmpty(&rc)) pRgn->Rects.push_back(rc);
  AfxGdiRegister(pRgn);
  return (HRGN)pRgn;
  }

HRGN CreateRectRgnIndirect(const RECT *lprect)
  {
  if (!lprect) return NULL;
  return CreateRectRgn(lprect->left, lprect->top, lprect->right, lprect->bottom);
  }

int CombineRgn(HRGN hrgnDst, HRGN hrgnSrc1, HRGN hrgnSrc2, int iMode)
  {
  AfxRgn *pDst = RgnFromHandle(hrgnDst), *pSrc1 = RgnFromHandle(hrgnSrc1), *pSrc2 = RgnFromHandle(hrgnSrc2);
  if (!pDst || !pSrc1 || (iMode != RGN_COPY && !pSrc2)) return ERROR;
  RectList Empty;
  pDst->Rects = RgnCombine(pSrc1->Rects, pSrc2 ? pSrc2->Rects : Empty, iMode);
  return RgnType(pDst->Rects);
  }

// For CRgn (wingdi.cpp)
BOOL AfxRgnPtIn(HRGN hRgn, int x, int y)
  {
  AfxRgn *pRgn = RgnFromHandle(hRgn);
  return pRgn && RgnContains(pRgn->Rects, x, y);
  }

int AfxRgnBox(HRGN hRgn, LPRECT lpRect)
  {
  AfxRgn *pRgn = RgnFromHandle(hRgn);
  if (!pRgn) return ERROR;
  *lpRect = RgnBox(pRgn->Rects);
  return RgnType(pRgn->Rects);
  }

//==================================================================================
// Rectangles
//==================================================================================

BOOL IntersectRect(LPRECT lprcDst, const RECT *lprcSrc1, const RECT *lprcSrc2)
  {
  RECT rc;
  rc.left = std::max(lprcSrc1->left, lprcSrc2->left);
  rc.top = std::max(lprcSrc1->top, lprcSrc2->top);
  rc.right = std::min(lprcSrc1->right, lprcSrc2->right);
  rc.bottom = std::min(lprcSrc1->bottom, lprcSrc2->bottom);
  if (IsRectEmpty(&rc)) { SetRectEmpty(lprcDst); return FALSE; }
  *lprcDst = rc;
  return TRUE;
  }

BOOL UnionRect(LPRECT lprcDst, const RECT *lprcSrc1, const RECT *lprcSrc2)
  {
  BOOL fEmpty1 = IsRectEmpty(lprcSrc1), fEmpty2 = IsRectEmpty(lprcSrc2);
  if (fEmpty1 && fEmpty2) { SetRectEmpty(lprcDst); return FALSE; }
  if (fEmpty1) { *lprcDst = *lprcSrc2; return TRUE; }
  if (fEmpty2) { *lprcDst = *lprcSrc1; return TRUE; }
  RECT rc;
  rc.left = std::min(lprcSrc1->left, lprcSrc2->left);
  rc.top = std::min(lprcSrc1->top, lprcSrc2->top);
  rc.right = std::max(lprcSrc1->right, lprcSrc2->right);
  rc.bottom = std::max(lprcSrc1->bottom, lprcSrc2->bottom);
  *lprcDst = rc;
  return TRUE;
  }

BOOL SubtractRect(LPRECT lprcDst, const RECT *lprcSrc1, const RECT *lprcSrc2)
  {
  // The result must be a rectangle: rc2 has to cover rc1 completely in one direction
  RECT rc = *lprcSrc1, rcInt;
  if (IsRectEmpty(&rc)) { SetRectEmpty(lprcDst); return FALSE; }
  if (IntersectRect(&rcInt, lprcSrc1, lprcSrc2))
    {
    if (EqualRect(&rcInt, &rc)) { SetRectEmpty(lprcDst); return FALSE; }
    if (rcInt.top == rc.top && rcInt.bottom == rc.bottom)
      {
      if (rcInt.left == rc.left) rc.left = rcInt.right;
      else if (rcInt.right == rc.right) rc.right = rcInt.left;
      }
    else if (rcInt.left == rc.left && rcInt.right == rc.right)
      {
      if (rcInt.top == rc.top) rc.top = rcInt.bottom;
      else if (rcInt.bottom == rc.bottom) rc.bottom = rcInt.top;
      }
    }
  *lprcDst = rc;
  return TRUE;
  }

//==================================================================================
// DCs
//==================================================================================

static HDC NewDC()
  {
  HDC hDC = new HDC__();
  hDC->pSurface = NULL;
  hDC->hWnd = NULL;
  hDC->fMemory = FALSE;
  hDC->ptOrigin.x = hDC->ptOrigin.y = 0;
  hDC->ptViewportOrg.x = hDC->ptViewportOrg.y = 0;
  SetRectEmpty(&hDC->rcClip);
  SetRectEmpty(&hDC->rcClipBase);
  hDC->hPen = (HPEN)GetStockObject(BLACK_PEN);
  hDC->hBrush = (HBRUSH)GetStockObject(WHITE_BRUSH);
  hDC->hFont = (HFONT)GetStockObject(SYSTEM_FONT);
  hDC->hBitmap = NULL;
  hDC->hPalette = (HPALETTE)GetStockObject(DEFAULT_PALETTE);
  hDC->crText = RGB(0, 0, 0);
  hDC->crBk = RGB(255, 255, 255);
  hDC->iBkMode = OPAQUE;
  hDC->iROP2 = R2_COPYPEN;
  hDC->iStretchMode = BLACKONWHITE;
  hDC->nTextAlign = TA_LEFT | TA_TOP;
  hDC->ptPos.x = hDC->ptPos.y = 0;
  GdiDCs().insert(hDC);
  return hDC;
  }

static void FreeDC(HDC hDC)
  {
  if (!hDC) return;
  if (hDC->fMemory && hDC->hBitmap)
    {
    AfxBitmap *pBmp = AfxBitmapFromHandle(hDC->hBitmap);
    if (pBmp && pBmp->hdcSelected == hDC) pBmp->hdcSelected = NULL;
    }
  GdiDCs().erase(hDC);
  delete hDC;
  }

BOOL AfxIsDC(HDC hDC) { return hDC && GdiDCs().count(hDC); }

HDC AfxCreateWindowDC(HWND hWnd, BOOL fClient, const RECT *prcClip)
  {
  HDC hDC = NewDC();
  hDC->hWnd = hWnd;
  // The default GUI font is what a window DC starts with in the port
  hDC->hFont = (HFONT)GetStockObject(SYSTEM_FONT);
  if (!hWnd) return hDC; // the screen DC: nothing to draw on
  // The top-level window that owns the surface
  HWND hTop = hWnd;
  while ((hTop->dwStyle & WS_CHILD) && hTop->pParent) hTop = hTop->pParent;
  AfxSurface *pSfc = hTop->pSurface;
  if (!pSfc) return hDC;
  hDC->pSurface = pSfc;
  POINT ptTop = { hTop->rcWindow.left, hTop->rcWindow.top };
  const RECT &rcArea = fClient ? hWnd->rcClient : hWnd->rcWindow;
  hDC->ptOrigin.x = rcArea.left - ptTop.x;
  hDC->ptOrigin.y = rcArea.top - ptTop.y;
  // Visible part: the area within every ancestor's client rect
  RECT rcVis = rcArea;
  for (HWND h = hWnd; (h->dwStyle & WS_CHILD) && h->pParent; h = h->pParent)
    AfxRectIntersect(rcVis, h->pParent->rcClient);
  OffsetRect(&rcVis, -ptTop.x, -ptTop.y);
  RECT rcSfc = AfxRect(0, 0, pSfc->Wdt, pSfc->Hgt);
  if (!AfxRectIntersect(rcVis, rcSfc)) SetRectEmpty(&rcVis);
  hDC->rcClipBase = rcVis;
  if (prcClip)
    {
    RECT rc = *prcClip;
    OffsetRect(&rc, hDC->ptOrigin.x, hDC->ptOrigin.y);
    if (!AfxRectIntersect(rcVis, rc)) SetRectEmpty(&rcVis);
    }
  hDC->rcClip = rcVis;
  return hDC;
  }

void AfxReleaseWindowDC(HDC hDC)
  {
  if (AfxIsDC(hDC) && !hDC->fMemory) FreeDC(hDC);
  }

HDC CreateCompatibleDC(HDC hdc)
  {
  HDC hDC = NewDC();
  hDC->fMemory = TRUE;
  AfxBitmap *pBmp = GetStockBitmap();
  hDC->hBitmap = (HBITMAP)pBmp;
  hDC->pSurface = pBmp->pSurface;
  hDC->rcClip = hDC->rcClipBase = AfxRect(0, 0, 1, 1);
  return hDC;
  }

HDC CreateDC(LPCSTR lpszDriver, LPCSTR lpszDevice, LPCSTR lpszOutput, const void *lpInitData)
  {
  // Port: only the display; it is the screen DC of GetDC(NULL)
  return AfxCreateWindowDC(NULL, TRUE, NULL);
  }

BOOL DeleteDC(HDC hdc)
  {
  if (!AfxIsDC(hdc)) return FALSE;
  FreeDC(hdc);
  return TRUE;
  }

HWND WindowFromDC(HDC hDC)
  {
  return AfxIsDC(hDC) ? hDC->hWnd : NULL;
  }

int SaveDC(HDC hdc)
  {
  if (!hdc) return 0;
  HDC__ State;
  State.pSurface = hdc->pSurface; State.hWnd = hdc->hWnd; State.fMemory = hdc->fMemory;
  State.ptOrigin = hdc->ptOrigin; State.ptViewportOrg = hdc->ptViewportOrg;
  State.rcClip = hdc->rcClip; State.rcClipBase = hdc->rcClipBase;
  State.hPen = hdc->hPen; State.hBrush = hdc->hBrush; State.hFont = hdc->hFont;
  State.hBitmap = hdc->hBitmap; State.hPalette = hdc->hPalette;
  State.crText = hdc->crText; State.crBk = hdc->crBk;
  State.iBkMode = hdc->iBkMode; State.iROP2 = hdc->iROP2; State.iStretchMode = hdc->iStretchMode;
  State.nTextAlign = hdc->nTextAlign; State.ptPos = hdc->ptPos;
  hdc->SavedStates.push_back(State);
  return (int)hdc->SavedStates.size();
  }

BOOL RestoreDC(HDC hdc, int nSavedDC)
  {
  if (!hdc) return FALSE;
  int n = (int)hdc->SavedStates.size();
  if (nSavedDC < 0) nSavedDC = n + 1 + nSavedDC;
  if (nSavedDC < 1 || nSavedDC > n) return FALSE;
  HDC__ &State = hdc->SavedStates[nSavedDC - 1];
  // The selected bitmap of a memory DC
  if (hdc->fMemory && hdc->hBitmap != State.hBitmap)
    SelectObject(hdc, State.hBitmap);
  hdc->ptOrigin = State.ptOrigin; hdc->ptViewportOrg = State.ptViewportOrg;
  hdc->rcClip = State.rcClip; hdc->rcClipBase = State.rcClipBase;
  hdc->hPen = State.hPen; hdc->hBrush = State.hBrush; hdc->hFont = State.hFont;
  hdc->hPalette = State.hPalette;
  hdc->crText = State.crText; hdc->crBk = State.crBk;
  hdc->iBkMode = State.iBkMode; hdc->iROP2 = State.iROP2; hdc->iStretchMode = State.iStretchMode;
  hdc->nTextAlign = State.nTextAlign; hdc->ptPos = State.ptPos;
  hdc->SavedStates.resize(nSavedDC - 1);
  return TRUE;
  }

HGDIOBJ SelectObject(HDC hdc, HGDIOBJ h)
  {
  if (!hdc || !h) return NULL;
  AfxGdiObject *pObj = AfxGdiLookup(h);
  if (!pObj)
    {
    // An engine HBITMAP
    if (!hdc->fMemory) return NULL;
    AfxBitmap *pBmp = AfxBitmapFromHandle((HBITMAP)h);
    if (!pBmp) return NULL;
    pObj = pBmp;
    }
  HGDIOBJ hOld = NULL;
  switch (pObj->nType)
    {
    case OBJ_PEN: hOld = hdc->hPen; hdc->hPen = (HPEN)h; break;
    case OBJ_BRUSH: hOld = hdc->hBrush; hdc->hBrush = (HBRUSH)h; break;
    case OBJ_FONT: hOld = hdc->hFont; hdc->hFont = (HFONT)h; break;
    case OBJ_PAL: hOld = hdc->hPalette; hdc->hPalette = (HPALETTE)h; break;
    case OBJ_REGION: return (HGDIOBJ)(uintptr_t)SelectClipRgn(hdc, (HRGN)h);
    case OBJ_BITMAP:
      {
      if (!hdc->fMemory) return NULL;
      AfxBitmap *pBmp = (AfxBitmap*)pObj;
      hOld = hdc->hBitmap;
      AfxBitmap *pOldBmp = AfxBitmapFromHandle(hdc->hBitmap);
      if (pOldBmp && pOldBmp->hdcSelected == hdc) pOldBmp->hdcSelected = NULL;
      hdc->hBitmap = (HBITMAP)h;
      pBmp->hdcSelected = hdc;
      hdc->pSurface = pBmp->pSurface;
      hdc->rcClip = hdc->rcClipBase = AfxRect(0, 0, pBmp->pSurface ? pBmp->pSurface->Wdt : 0,
                                                    pBmp->pSurface ? pBmp->pSurface->Hgt : 0);
      break;
      }
    }
  return hOld;
  }

BOOL DeleteObject(HGDIOBJ ho)
  {
  AfxGdiObject *pObj = AfxGdiLookup(ho);
  if (!pObj) return ho ? ForgetEngineBitmap(ho) : FALSE;
  if (pObj->fStock) return TRUE;
  FreeObject(pObj);
  return TRUE;
  }

int GetObject(HANDLE h, int c, LPVOID pv)
  {
  AfxGdiObject *pObj = AfxGdiLookup(h);
  if (!pObj && h) pObj = AfxBitmapFromHandle((HBITMAP)h);
  if (!pObj) return 0;
  switch (pObj->nType)
    {
    case OBJ_PEN:
      {
      AfxPen *pPen = (AfxPen*)pObj;
      LOGPEN lp; lp.lopnStyle = pPen->iStyle; lp.lopnWidth.x = pPen->iWidth; lp.lopnWidth.y = 0; lp.lopnColor = pPen->crColor;
      if (pv) memcpy(pv, &lp, std::min(c, (int)sizeof(lp)));
      return sizeof(lp);
      }
    case OBJ_BRUSH:
      {
      AfxBrush *pBrush = (AfxBrush*)pObj;
      LOGBRUSH lb; lb.lbStyle = pBrush->nStyle; lb.lbColor = pBrush->crColor; lb.lbHatch = pBrush->iHatch;
      if (pv) memcpy(pv, &lb, std::min(c, (int)sizeof(lb)));
      return sizeof(lb);
      }
    case OBJ_FONT:
      if (pv) memcpy(pv, &((AfxFont*)pObj)->lf, std::min(c, (int)sizeof(LOGFONT)));
      return sizeof(LOGFONT);
    case OBJ_PAL:
      {
      WORD w = (WORD)((AfxPalette*)pObj)->Entries.size();
      if (pv && c >= 2) *(WORD*)pv = w;
      return 2;
      }
    case OBJ_BITMAP:
      {
      AfxBitmap *pBmp = (AfxBitmap*)pObj;
      BITMAP bm;
      memset(&bm, 0, sizeof(bm));
      if (pBmp->pSurface)
        {
        bm.bmWidth = pBmp->pSurface->Wdt; bm.bmHeight = pBmp->pSurface->Hgt;
        bm.bmWidthBytes = bm.bmWidth * 4;
        }
      bm.bmPlanes = 1; bm.bmBitsPixel = 32;
      if (AfxDIBSection *pSection = dynamic_cast<AfxDIBSection*>(pBmp)) bm.bmBits = pSection->Buffer.data();
      if (pv) memcpy(pv, &bm, std::min(c, (int)sizeof(bm)));
      return sizeof(bm);
      }
    case OBJ_REGION:
      return 0;
    }
  return 0;
  }

DWORD GetObjectType(HGDIOBJ h)
  {
  if (AfxIsDC((HDC)h)) return ((HDC)h)->fMemory ? OBJ_MEMDC : OBJ_DC;
  AfxGdiObject *pObj = AfxGdiLookup(h);
  if (pObj) return pObj->nType;
  return 0;
  }

HGDIOBJ GetCurrentObject(HDC hdc, UINT type)
  {
  if (!hdc) return NULL;
  switch (type)
    {
    case OBJ_PEN: return hdc->hPen;
    case OBJ_BRUSH: return hdc->hBrush;
    case OBJ_FONT: return hdc->hFont;
    case OBJ_PAL: return hdc->hPalette;
    case OBJ_BITMAP: return hdc->hBitmap;
    }
  return NULL;
  }

int GetDeviceCaps(HDC hdc, int index)
  {
  // A 32-bit display at 96 dpi without a palette
  int iWdt = GetSystemMetrics(SM_CXSCREEN), iHgt = GetSystemMetrics(SM_CYSCREEN);
  switch (index)
    {
    case DRIVERVERSION: return 0x400;
    case TECHNOLOGY: return 1; // DT_RASDISPLAY
    case HORZSIZE: return iWdt * 254 / 960;
    case VERTSIZE: return iHgt * 254 / 960;
    case HORZRES: return iWdt;
    case VERTRES: return iHgt;
    case BITSPIXEL: return 32;
    case PLANES: return 1;
    case NUMBRUSHES: case NUMPENS: case NUMCOLORS: return -1;
    case NUMFONTS: return 0;
    case RASTERCAPS: return RC_BITBLT | RC_DIBTODEV | RC_STRETCHBLT | RC_STRETCHDIB;
    case LOGPIXELSX: case LOGPIXELSY: return 96;
    case SIZEPALETTE: return 0;
    case NUMRESERVED: return 20;
    case COLORRES: return 24;
    }
  return 0;
  }

//==================================================================================
// Clipping
//==================================================================================

RECT AfxDCToSfcRect(HDC hDC, const RECT &rc)
  {
  RECT r = rc;
  OffsetRect(&r, hDC->ptOrigin.x + hDC->ptViewportOrg.x, hDC->ptOrigin.y + hDC->ptViewportOrg.y);
  return r;
  }

BOOL AfxDCClip(HDC hDC, RECT &rcClip)
  {
  if (!hDC || !hDC->pSurface) return FALSE;
  rcClip = hDC->rcClip;
  RECT rcSfc = AfxRect(0, 0, hDC->pSurface->Wdt, hDC->pSurface->Hgt);
  return AfxRectIntersect(rcClip, rcSfc);
  }

static int ClipType(HDC hdc)
  {
  return IsRectEmpty(&hdc->rcClip) ? NULLREGION : SIMPLEREGION;
  }

int SelectClipRgn(HDC hdc, HRGN hrgn)
  {
  if (!hdc) return ERROR;
  hdc->rcClip = hdc->rcClipBase;
  if (hrgn)
    {
    AfxRgn *pRgn = RgnFromHandle(hrgn);
    if (!pRgn) return ERROR;
    // Port: the clip is the region's bounding box. Region coordinates are
    // device units (not moved by the viewport origin).
    RECT rc = RgnBox(pRgn->Rects);
    OffsetRect(&rc, hdc->ptOrigin.x, hdc->ptOrigin.y);
    if (!AfxRectIntersect(hdc->rcClip, rc)) SetRectEmpty(&hdc->rcClip);
    }
  return ClipType(hdc);
  }

int IntersectClipRect(HDC hdc, int left, int top, int right, int bottom)
  {
  if (!hdc) return ERROR;
  RECT rc = AfxDCToSfcRect(hdc, AfxRect(left, top, right, bottom));
  if (!AfxRectIntersect(hdc->rcClip, rc)) SetRectEmpty(&hdc->rcClip);
  return ClipType(hdc);
  }

int ExcludeClipRect(HDC hdc, int left, int top, int right, int bottom)
  {
  if (!hdc) return ERROR;
  RECT rc = AfxDCToSfcRect(hdc, AfxRect(left, top, right, bottom));
  RectList Clip(1, hdc->rcClip), Excl(1, rc);
  RectList Result = RgnCombine(Clip, Excl, RGN_DIFF);
  // Port: a rectangle clip; an excluded hole keeps the bounding box
  hdc->rcClip = RgnBox(Result);
  return RgnType(Result);
  }

int GetClipBox(HDC hdc, LPRECT lprect)
  {
  if (!hdc || !lprect) return ERROR;
  RECT rc = hdc->rcClip;
  OffsetRect(&rc, -(hdc->ptOrigin.x + hdc->ptViewportOrg.x), -(hdc->ptOrigin.y + hdc->ptViewportOrg.y));
  *lprect = rc;
  return ClipType(hdc);
  }

BOOL PtVisible(HDC hdc, int x, int y)
  {
  if (!hdc) return FALSE;
  POINT pt = { AfxDCToSfcX(hdc, x), AfxDCToSfcY(hdc, y) };
  return PtInRect(&hdc->rcClip, pt);
  }

BOOL RectVisible(HDC hdc, const RECT *lprect)
  {
  if (!hdc || !lprect) return FALSE;
  RECT rc = AfxDCToSfcRect(hdc, *lprect), rcInt;
  return IntersectRect(&rcInt, &rc, &hdc->rcClip);
  }

//==================================================================================
// Attributes
//==================================================================================

COLORREF SetTextColor(HDC hdc, COLORREF color)
  {
  if (!hdc) return CLR_INVALID;
  COLORREF crOld = hdc->crText; hdc->crText = color; return crOld;
  }
COLORREF GetTextColor(HDC hdc) { return hdc ? hdc->crText : CLR_INVALID; }
COLORREF SetBkColor(HDC hdc, COLORREF color)
  {
  if (!hdc) return CLR_INVALID;
  COLORREF crOld = hdc->crBk; hdc->crBk = color; return crOld;
  }
COLORREF GetBkColor(HDC hdc) { return hdc ? hdc->crBk : CLR_INVALID; }
int SetBkMode(HDC hdc, int mode)
  {
  if (!hdc || (mode != TRANSPARENT && mode != OPAQUE)) return 0;
  int iOld = hdc->iBkMode; hdc->iBkMode = mode; return iOld;
  }
int GetBkMode(HDC hdc) { return hdc ? hdc->iBkMode : 0; }
int SetROP2(HDC hdc, int rop2)
  {
  if (!hdc) return 0;
  int iOld = hdc->iROP2; hdc->iROP2 = rop2; return iOld;
  }
int SetStretchBltMode(HDC hdc, int mode)
  {
  if (!hdc) return 0;
  int iOld = hdc->iStretchMode; hdc->iStretchMode = mode; return iOld;
  }
UINT SetTextAlign(HDC hdc, UINT align)
  {
  if (!hdc) return GDI_ERROR;
  UINT nOld = hdc->nTextAlign; hdc->nTextAlign = align; return nOld;
  }
int SetMapMode(HDC hdc, int iMode)
  {
  // Port: MM_TEXT only
  return hdc ? MM_TEXT : 0;
  }
BOOL SetViewportOrgEx(HDC hdc, int x, int y, LPPOINT lppt)
  {
  if (!hdc) return FALSE;
  if (lppt) *lppt = hdc->ptViewportOrg;
  hdc->ptViewportOrg.x = x; hdc->ptViewportOrg.y = y;
  return TRUE;
  }
BOOL GetViewportOrgEx(HDC hdc, LPPOINT lppoint)
  {
  if (!hdc || !lppoint) return FALSE;
  *lppoint = hdc->ptViewportOrg;
  return TRUE;
  }
BOOL OffsetViewportOrgEx(HDC hdc, int x, int y, LPPOINT lppt)
  {
  if (!hdc) return FALSE;
  if (lppt) *lppt = hdc->ptViewportOrg;
  hdc->ptViewportOrg.x += x; hdc->ptViewportOrg.y += y;
  return TRUE;
  }
BOOL SetWindowOrgEx(HDC hdc, int x, int y, LPPOINT lppt)
  {
  // Port: in MM_TEXT the window origin is the negative viewport origin;
  // the port keeps only the sum
  if (!hdc) return FALSE;
  if (lppt) { lppt->x = -hdc->ptViewportOrg.x; lppt->y = -hdc->ptViewportOrg.y; }
  hdc->ptViewportOrg.x = -x; hdc->ptViewportOrg.y = -y;
  return TRUE;
  }

//==================================================================================
// Resources: bitmaps, icons, cursors
//==================================================================================

HBITMAP LoadBitmap(HINSTANCE hInstance, LPCSTR lpBitmapName)
  {
  // Port: no OEM bitmaps (NULL instance)
  if (!hInstance) return NULL;
  DWORD dwSize = 0;
  const BYTE *pData = AfxFindResourceData(hInstance, lpBitmapName, RT_BITMAP, &dwSize);
  if (!pData || dwSize < sizeof(BITMAPINFOHEADER)) return NULL;
  return (HBITMAP)AfxBitmapFromDIB((const BITMAPINFO*)pData, NULL);
  }

// An icon or cursor image (RT_ICON/RT_CURSOR without the hot spot): a DIB
// of twice the height, the colour (XOR) bits followed by the AND mask
static HICON IconFromImage(const BYTE *pData, DWORD dwSize, BOOL fCursor)
  {
  if (!pData || dwSize < sizeof(BITMAPINFOHEADER)) return NULL;
  BITMAPINFOHEADER bih = *(const BITMAPINFOHEADER*)pData;
  if (bih.biSize < 40 || bih.biWidth <= 0 || bih.biHeight <= 0) return NULL;
  int iWdt = bih.biWidth, iHgt = bih.biHeight / 2;
  int iColors = AfxDIBColorCount(&bih);
  const BYTE *pXor = pData + bih.biSize + iColors * 4;
  int iXorStride = ((iWdt * bih.biBitCount + 31) / 32) * 4;
  const BYTE *pAnd = pXor + (size_t)iXorStride * iHgt;
  int iAndStride = ((iWdt + 31) / 32) * 4;
  // Decode the colour part as a DIB of the real height
  std::vector<BYTE> Info(bih.biSize + iColors * 4);
  memcpy(Info.data(), pData, Info.size());
  BITMAPINFOHEADER *pbih = (BITMAPINFOHEADER*)Info.data();
  pbih->biHeight = iHgt;
  pbih->biSizeImage = 0;
  std::vector<DWORD> Pixels; int w, h;
  if (!AfxDecodeDIB((const BITMAPINFO*)Info.data(), pXor, DIB_RGB_COLORS, NULL, Pixels, w, h)) return NULL;
  HICON hIcon = AfxCreateIcon(iWdt, iHgt, fCursor);
  BOOL fHasMask = (pAnd + (size_t)iAndStride * iHgt) <= pData + dwSize;
  for (int y = 0; y < iHgt; y++)
    {
    DWORD *pDst = AfxSfcPixel(hIcon->pImage, 0, y);
    const BYTE *pMaskRow = pAnd + (size_t)(iHgt - 1 - y) * iAndStride;
    for (int x = 0; x < iWdt; x++)
      {
      BOOL fTransparent = fHasMask && ((pMaskRow[x >> 3] >> (7 - (x & 7))) & 1);
      DWORD dw = Pixels[(size_t)y * iWdt + x];
      // AND 1 with XOR colour would invert the screen: shown transparent
      pDst[x] = fTransparent ? AFX_PIXEL_TRANSPARENT : dw;
      }
    }
  return hIcon;
  }

// Picks the entry of an icon/cursor group closest to the size (32x32 by default)
static HICON LoadIconGroup(HINSTANCE hInst, LPCSTR lpName, BOOL fCursor, int cxWant, int cyWant)
  {
  DWORD dwSize = 0;
  const BYTE *pGroup = AfxFindResourceData(hInst, lpName, fCursor ? RT_GROUP_CURSOR : RT_GROUP_ICON, &dwSize);
  if (!pGroup || dwSize < 6) return NULL;
  int iCount = ((const WORD*)pGroup)[2];
  if (!cxWant) cxWant = 32;
  if (!cyWant) cyWant = 32;
  int iBest = -1, iBestScore = INT_MAX;
  for (int i = 0; i < iCount && 6 + 14 * (DWORD)(i + 1) <= dwSize; i++)
    {
    const BYTE *e = pGroup + 6 + 14 * i;
    int w, h, iBpp;
    if (fCursor) { w = ((const WORD*)e)[0]; h = ((const WORD*)e)[1] / 2; iBpp = ((const WORD*)e)[3]; }
    else { w = e[0] ? e[0] : 256; h = e[1] ? e[1] : 256; iBpp = ((const WORD*)(e + 6))[0]; }
    int iScore = abs(w - cxWant) * 100 + abs(h - cyWant) * 100 - std::min(iBpp, 32);
    if (iScore < iBestScore) { iBestScore = iScore; iBest = i; }
    }
  if (iBest < 0) return NULL;
  WORD wId = *(const WORD*)(pGroup + 6 + 14 * iBest + 12);
  DWORD dwImgSize = 0;
  const BYTE *pImg = AfxFindResourceData(hInst, MAKEINTRESOURCE(wId), fCursor ? RT_CURSOR : RT_ICON, &dwImgSize);
  if (!pImg) return NULL;
  HICON hIcon;
  if (fCursor)
    {
    if (dwImgSize < 4) return NULL;
    hIcon = IconFromImage(pImg + 4, dwImgSize - 4, TRUE);
    if (hIcon) { hIcon->ptHotspot.x = ((const WORD*)pImg)[0]; hIcon->ptHotspot.y = ((const WORD*)pImg)[1]; }
    }
  else
    hIcon = IconFromImage(pImg, dwImgSize, FALSE);
  return hIcon;
  }

// Resource icons are shared (LoadIcon returns the same handle each time)
static HICON SharedIcon(HINSTANCE hInst, LPCSTR lpName, BOOL fCursor)
  {
  static std::map<std::pair<std::pair<HINSTANCE, std::string>, BOOL>, HICON> Shared;
  std::string strKey = IS_INTRESOURCE(lpName) ? ("#" + std::to_string((unsigned)(uintptr_t)lpName)) : std::string(lpName);
  for (char &c : strKey) c = (char)toupper((unsigned char)c);
  auto Key = std::make_pair(std::make_pair(hInst, strKey), fCursor);
  auto it = Shared.find(Key);
  if (it != Shared.end()) return it->second;
  HICON hIcon = NULL;
  if (!hInst)
    {
    if (IS_INTRESOURCE(lpName)) hIcon = AfxMakeStockIcon((UINT)(uintptr_t)lpName, fCursor);
    }
  else
    hIcon = LoadIconGroup(hInst, lpName, fCursor, 0, 0);
  if (hIcon) hIcon->fShared = TRUE;
  Shared[Key] = hIcon;
  return hIcon;
  }

HICON LoadIcon(HINSTANCE hInstance, LPCSTR lpIconName)
  {
  return SharedIcon(hInstance, lpIconName, FALSE);
  }

HCURSOR LoadCursor(HINSTANCE hInstance, LPCSTR lpCursorName)
  {
  return SharedIcon(hInstance, lpCursorName, TRUE);
  }

HANDLE LoadImage(HINSTANCE hInst, LPCSTR name, UINT type, int cx, int cy, UINT fuLoad)
  {
  if (fuLoad & LR_LOADFROMFILE)
    {
    // Port: bitmap files only
    if (type != IMAGE_BITMAP || !name) return NULL;
    char szOSPath[StdOSMaxPath];
    FILE *fh = fopen(StdOSPath(name, szOSPath), "rb");
    if (!fh) return NULL;
    std::vector<BYTE> Data;
    BYTE Buf[4096]; size_t n;
    while ((n = fread(Buf, 1, sizeof(Buf), fh)) > 0) Data.insert(Data.end(), Buf, Buf + n);
    fclose(fh);
    if (Data.size() < sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER) || Data[0] != 'B' || Data[1] != 'M') return NULL;
    const BITMAPFILEHEADER *pfh = (const BITMAPFILEHEADER*)Data.data();
    const BYTE *pInfo = Data.data() + sizeof(BITMAPFILEHEADER);
    const BYTE *pBits = (pfh->bfOffBits && pfh->bfOffBits < Data.size()) ? Data.data() + pfh->bfOffBits : NULL;
    return (HANDLE)AfxBitmapFromDIB((const BITMAPINFO*)pInfo, pBits);
    }
  switch (type)
    {
    case IMAGE_BITMAP: return (HANDLE)LoadBitmap(hInst, name);
    case IMAGE_ICON:
    case IMAGE_CURSOR:
      {
      BOOL fCursor = type == IMAGE_CURSOR;
      if ((fuLoad & LR_SHARED) || !hInst || (!cx && !cy)) return (HANDLE)SharedIcon(hInst, name, fCursor);
      return (HANDLE)LoadIconGroup(hInst, name, fCursor, cx, cy);
      }
    }
  return NULL;
  }

BOOL DestroyIcon(HICON hIcon)
  {
  if (!hIcon) return FALSE;
  if (hIcon->fShared) return TRUE;
  AfxSurfaceDestroy(hIcon->pImage);
  delete hIcon;
  return TRUE;
  }

BOOL DestroyCursor(HCURSOR hCursor)
  {
  return DestroyIcon(hCursor);
  }
