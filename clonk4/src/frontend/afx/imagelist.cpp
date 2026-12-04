/* Port: mini MFC for the Clonk 4 frontend: image lists (ImageList_*, CImageList) */

/* Port: comctl32's image lists on 32-bit pixels. Each image keeps its
   mask in the pixels (AFX_PIXEL_TRANSPARENT where the mask is set).
   Engine HBITMAPs (C4Def::Image) are converted by AfxBitmapFromHandle. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <algorithm>
#include <unordered_map>
#include <unordered_set>

//==================================================================================
// ImageList_*
//==================================================================================

static std::unordered_set<HIMAGELIST> &ImageLists()
  {
  static std::unordered_set<HIMAGELIST> *pLists = new std::unordered_set<HIMAGELIST>; // Port: never destroyed (global objects use it in their destructors)
  return *pLists;
  }

static _IMAGELIST *GetList(HIMAGELIST himl)
  {
  return (himl && ImageLists().count(himl)) ? himl : NULL;
  }

static void FreeInfoBitmaps(_IMAGELIST *pList)
  {
  for (HBITMAP &hbm : pList->hbmInfo) if (hbm) { DeleteObject(hbm); hbm = NULL; }
  }

HIMAGELIST ImageList_Create(int cx, int cy, UINT flags, int cInitial, int cGrow)
  {
  if (cx <= 0 || cy <= 0) return NULL;
  _IMAGELIST *pList = new _IMAGELIST;
  pList->cx = cx; pList->cy = cy;
  pList->flags = flags;
  pList->cGrow = cGrow;
  pList->crBk = CLR_NONE;
  for (int &i : pList->iOverlay) i = -1;
  pList->hbmInfo[0] = pList->hbmInfo[1] = NULL;
  pList->Images.reserve(std::max(cInitial, 0));
  ImageLists().insert(pList);
  return pList;
  }

BOOL ImageList_Destroy(HIMAGELIST himl)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList) return FALSE;
  FreeInfoBitmaps(pList);
  ImageLists().erase(pList);
  delete pList;
  return TRUE;
  }

int ImageList_GetImageCount(HIMAGELIST himl)
  {
  _IMAGELIST *pList = GetList(himl);
  return pList ? (int)pList->Images.size() : 0;
  }

BOOL ImageList_SetImageCount(HIMAGELIST himl, UINT uNewCount)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList) return FALSE;
  pList->Images.resize(uNewCount, std::vector<DWORD>((size_t)pList->cx * pList->cy, 0));
  return TRUE;
  }

// Cuts a bitmap into images (mask: a set (white) pixel is transparent;
// crMask: pixels of that colour are transparent)
static int AddImages(_IMAGELIST *pList, HBITMAP hbmImage, HBITMAP hbmMask, COLORREF crMask, int iReplace)
  {
  AfxBitmap *pBmp = AfxBitmapFromHandle(hbmImage);
  if (!pBmp || !pBmp->pSurface) return -1;
  // Copy the source surface: converting the mask may reuse the engine cache
  AfxSurface *pSfc = pBmp->pSurface;
  std::vector<DWORD> Src((size_t)pSfc->Wdt * pSfc->Hgt);
  for (int y = 0; y < pSfc->Hgt; y++) memcpy(&Src[(size_t)y * pSfc->Wdt], AfxSfcPixel(pSfc, 0, y), pSfc->Wdt * sizeof(DWORD));
  int iWdt = pSfc->Wdt, iHgt = pSfc->Hgt;
  std::vector<DWORD> Mask;
  if (hbmMask && (pList->flags & ILC_MASK))
    if (AfxBitmap *pMask = AfxBitmapFromHandle(hbmMask))
      if (pMask->pSurface)
        {
        AfxSurface *pM = pMask->pSurface;
        Mask.assign((size_t)iWdt * iHgt, 0);
        for (int y = 0; y < std::min(iHgt, pM->Hgt); y++)
          for (int x = 0; x < std::min(iWdt, pM->Wdt); x++)
            Mask[(size_t)y * iWdt + x] = *AfxSfcPixel(pM, x, y) & 0xffffff;
        }
  DWORD dwMask = AfxColorToPixel(crMask);
  BOOL fColorMask = (crMask != CLR_NONE) && (pList->flags & ILC_MASK);
  int iCount = std::max(1, iWdt / pList->cx);
  int iFirst = -1;
  for (int n = 0; n < iCount; n++)
    {
    std::vector<DWORD> Img((size_t)pList->cx * pList->cy, 0);
    for (int y = 0; y < std::min(pList->cy, iHgt); y++)
      for (int x = 0; x < pList->cx && n * pList->cx + x < iWdt; x++)
        {
        size_t iSrc = (size_t)y * iWdt + n * pList->cx + x;
        DWORD dw = Src[iSrc] & 0xffffff;
        BOOL fTransparent = (!Mask.empty() && Mask[iSrc]) || (fColorMask && dw == dwMask);
        Img[(size_t)y * pList->cx + x] = fTransparent ? AFX_PIXEL_TRANSPARENT : dw;
        }
    if (iReplace >= 0)
      {
      if (iReplace + n < (int)pList->Images.size()) pList->Images[iReplace + n] = Img;
      if (iFirst < 0) iFirst = iReplace;
      }
    else
      {
      pList->Images.push_back(Img);
      if (iFirst < 0) iFirst = (int)pList->Images.size() - 1;
      }
    }
  FreeInfoBitmaps(pList);
  return iFirst;
  }

int ImageList_Add(HIMAGELIST himl, HBITMAP hbmImage, HBITMAP hbmMask)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList) return -1;
  return AddImages(pList, hbmImage, hbmMask, CLR_NONE, -1);
  }

int ImageList_AddMasked(HIMAGELIST himl, HBITMAP hbmImage, COLORREF crMask)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList) return -1;
  return AddImages(pList, hbmImage, NULL, crMask, -1);
  }

BOOL ImageList_Replace(HIMAGELIST himl, int i, HBITMAP hbmImage, HBITMAP hbmMask)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList || i < 0 || i >= (int)pList->Images.size()) return FALSE;
  return AddImages(pList, hbmImage, hbmMask, CLR_NONE, i) >= 0;
  }

int ImageList_ReplaceIcon(HIMAGELIST himl, int i, HICON hicon)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList || !hicon || !hicon->pImage) return -1;
  std::vector<DWORD> Img((size_t)pList->cx * pList->cy, AFX_PIXEL_TRANSPARENT);
  // Stretched to the list's size
  for (int y = 0; y < pList->cy; y++)
    for (int x = 0; x < pList->cx; x++)
      {
      int sx = x * hicon->cx / pList->cx, sy = y * hicon->cy / pList->cy;
      DWORD dw = *AfxSfcPixel(hicon->pImage, sx, sy);
      if (!(pList->flags & ILC_MASK) && (dw & AFX_PIXEL_TRANSPARENT)) dw = AfxColorToPixel(pList->crBk == CLR_NONE ? 0 : pList->crBk);
      Img[(size_t)y * pList->cx + x] = dw;
      }
  FreeInfoBitmaps(pList);
  if (i < 0) { pList->Images.push_back(Img); return (int)pList->Images.size() - 1; }
  if (i >= (int)pList->Images.size()) return -1;
  pList->Images[i] = Img;
  return i;
  }

BOOL ImageList_Remove(HIMAGELIST himl, int i)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList) return FALSE;
  FreeInfoBitmaps(pList);
  if (i < 0) { pList->Images.clear(); return TRUE; }
  if (i >= (int)pList->Images.size()) return FALSE;
  pList->Images.erase(pList->Images.begin() + i);
  return TRUE;
  }

COLORREF ImageList_SetBkColor(HIMAGELIST himl, COLORREF clrBk)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList) return CLR_NONE;
  COLORREF crOld = pList->crBk;
  pList->crBk = clrBk;
  return crOld;
  }

COLORREF ImageList_GetBkColor(HIMAGELIST himl)
  {
  _IMAGELIST *pList = GetList(himl);
  return pList ? pList->crBk : CLR_NONE;
  }

BOOL ImageList_GetIconSize(HIMAGELIST himl, int *cx, int *cy)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList) return FALSE;
  if (cx) *cx = pList->cx;
  if (cy) *cy = pList->cy;
  return TRUE;
  }

BOOL ImageList_GetImageInfo(HIMAGELIST himl, int i, IMAGEINFO *pImageInfo)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList || !pImageInfo || i < 0 || i >= (int)pList->Images.size()) return FALSE;
  // The images and the mask as strips (built when asked for)
  if (!pList->hbmInfo[0])
    {
    int n = (int)pList->Images.size();
    pList->hbmInfo[0] = CreateCompatibleBitmap(NULL, pList->cx * n, pList->cy);
    pList->hbmInfo[1] = CreateCompatibleBitmap(NULL, pList->cx * n, pList->cy);
    AfxSurface *pImg = AfxBitmapFromHandle(pList->hbmInfo[0])->pSurface;
    AfxSurface *pMask = AfxBitmapFromHandle(pList->hbmInfo[1])->pSurface;
    for (int k = 0; k < n; k++)
      for (int y = 0; y < pList->cy; y++)
        for (int x = 0; x < pList->cx; x++)
          {
          DWORD dw = pList->Images[k][(size_t)y * pList->cx + x];
          BOOL fTransparent = (dw & AFX_PIXEL_TRANSPARENT) != 0;
          *AfxSfcPixel(pImg, k * pList->cx + x, y) = fTransparent ? 0 : dw;
          *AfxSfcPixel(pMask, k * pList->cx + x, y) = fTransparent ? 0xffffff : 0;
          }
    }
  pImageInfo->hbmImage = pList->hbmInfo[0];
  pImageInfo->hbmMask = (pList->flags & ILC_MASK) ? pList->hbmInfo[1] : NULL;
  pImageInfo->Unused1 = pImageInfo->Unused2 = 0;
  SetRect(&pImageInfo->rcImage, i * pList->cx, 0, (i + 1) * pList->cx, pList->cy);
  return TRUE;
  }

HICON ImageList_GetIcon(HIMAGELIST himl, int i, UINT flags)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList || i < 0 || i >= (int)pList->Images.size()) return NULL;
  HICON hIcon = AfxCreateIcon(pList->cx, pList->cy, FALSE);
  memcpy(hIcon->pImage->Pixels, pList->Images[i].data(), pList->Images[i].size() * sizeof(DWORD));
  return hIcon;
  }

HIMAGELIST ImageList_LoadImage(HINSTANCE hi, LPCSTR lpbmp, int cx, int cGrow, COLORREF crMask, UINT uType, UINT uFlags)
  {
  // Port: bitmaps only
  if (uType != IMAGE_BITMAP) return NULL;
  HBITMAP hbm = (HBITMAP)LoadImage(hi, lpbmp, IMAGE_BITMAP, 0, 0, uFlags);
  AfxBitmap *pBmp = AfxBitmapFromHandle(hbm);
  if (!pBmp || !pBmp->pSurface) return NULL;
  int cy = pBmp->pSurface->Hgt;
  if (cx <= 0) cx = cy;
  int nImages = pBmp->pSurface->Wdt / cx;
  HIMAGELIST himl = ImageList_Create(cx, cy, (crMask != CLR_NONE ? ILC_MASK : 0) | ILC_COLOR8, nImages, cGrow);
  if (himl)
    {
    if (crMask != CLR_NONE) ImageList_AddMasked(himl, hbm, crMask);
    else ImageList_Add(himl, hbm, NULL);
    }
  DeleteObject(hbm);
  return himl;
  }

// Draws image i at device position x,y; dx,dy limit the part drawn
static void DrawImage(_IMAGELIST *pList, int i, HDC hDC, int x, int y, int dx, int dy,
                      COLORREF rgbBk, COLORREF rgbFg, UINT fStyle)
  {
  RECT rcClip;
  if (!pList || i < 0 || i >= (int)pList->Images.size() || !AfxDCClip(hDC, rcClip)) return;
  if (dx <= 0 || dx > pList->cx) dx = pList->cx;
  if (dy <= 0 || dy > pList->cy) dy = pList->cy;
  const std::vector<DWORD> &Img = pList->Images[i];
  int sx0 = AfxDCToSfcX(hDC, x), sy0 = AfxDCToSfcY(hDC, y);
  if (rgbBk == CLR_DEFAULT) rgbBk = pList->crBk;
  BOOL fTransparent = (fStyle & ILD_TRANSPARENT) || rgbBk == CLR_NONE || !(pList->flags & ILC_MASK);
  if (!(pList->flags & ILC_MASK)) fTransparent = FALSE;
  DWORD dwBk = fTransparent ? 0 : AfxDCColor(hDC, rgbBk);
  // Blending with the selection colour: 50% (ILD_SELECTED) or 25% (ILD_FOCUS), dithered
  int iBlend = (fStyle & ILD_BLEND50) ? 2 : ((fStyle & ILD_BLEND25) ? 1 : 0);
  DWORD dwFg = (rgbFg == CLR_DEFAULT || rgbFg == CLR_NONE) ? AfxSysPixel(COLOR_HIGHLIGHT) : AfxDCColor(hDC, rgbFg);
  if (rgbFg == CLR_NONE) iBlend = 0;
  for (int py = 0; py < dy; py++)
    {
    int ty = sy0 + py;
    if (ty < rcClip.top || ty >= rcClip.bottom) continue;
    for (int px = 0; px < dx; px++)
      {
      int tx = sx0 + px;
      if (tx < rcClip.left || tx >= rcClip.right) continue;
      DWORD dw = Img[(size_t)py * pList->cx + px];
      BOOL fMasked = (dw & AFX_PIXEL_TRANSPARENT) != 0;
      if (fStyle & ILD_MASK)
        {
        *AfxSfcPixel(hDC->pSurface, tx, ty) = fMasked ? 0xffffff : 0;
        continue;
        }
      if (fMasked)
        {
        if (!fTransparent) *AfxSfcPixel(hDC->pSurface, tx, ty) = dwBk;
        continue;
        }
      if (iBlend == 2 && ((px + py) & 1) == 0) dw = dwFg;
      else if (iBlend == 1 && (px & 1) == 0 && (py & 1) == 0) dw = dwFg;
      *AfxSfcPixel(hDC->pSurface, tx, ty) = dw;
      }
    }
  // Overlay image
  int iOverlay = (fStyle & ILD_OVERLAYMASK) >> 8;
  if (iOverlay > 0 && iOverlay < 16 && pList->iOverlay[iOverlay] >= 0)
    DrawImage(pList, pList->iOverlay[iOverlay], hDC, x, y, dx, dy, CLR_NONE, CLR_NONE, ILD_TRANSPARENT);
  }

void AfxImageListDraw(HIMAGELIST himl, int i, HDC hDC, int x, int y, UINT fStyle)
  {
  DrawImage(GetList(himl), i, hDC, x, y, 0, 0, CLR_DEFAULT, CLR_DEFAULT, fStyle);
  }

BOOL ImageList_Draw(HIMAGELIST himl, int i, HDC hdcDst, int x, int y, UINT fStyle)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList || !hdcDst || i < 0 || i >= (int)pList->Images.size()) return FALSE;
  DrawImage(pList, i, hdcDst, x, y, 0, 0, CLR_DEFAULT, CLR_DEFAULT, fStyle);
  return TRUE;
  }

BOOL ImageList_DrawEx(HIMAGELIST himl, int i, HDC hdcDst, int x, int y, int dx, int dy, COLORREF rgbBk, COLORREF rgbFg, UINT fStyle)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList || !hdcDst || i < 0 || i >= (int)pList->Images.size()) return FALSE;
  DrawImage(pList, i, hdcDst, x, y, dx, dy, rgbBk, rgbFg, fStyle);
  return TRUE;
  }

// ImageList_SetOverlayImage (comctl32): image iImage is overlay iOverlay
static BOOL SetOverlay(HIMAGELIST himl, int iImage, int iOverlay)
  {
  _IMAGELIST *pList = GetList(himl);
  if (!pList || iOverlay < 1 || iOverlay > 15) return FALSE;
  pList->iOverlay[iOverlay] = iImage;
  return TRUE;
  }

//==================================================================================
// CImageList
//==================================================================================

static std::unordered_map<HIMAGELIST, CImageList*> &PermanentImageLists()
  {
  static std::unordered_map<HIMAGELIST, CImageList*> *pMap = new std::unordered_map<HIMAGELIST, CImageList*>; // Port: never destroyed (global objects use it in their destructors)
  return *pMap;
  }

static std::unordered_map<HIMAGELIST, CImageList*> &TemporaryImageLists()
  {
  static std::unordered_map<HIMAGELIST, CImageList*> *pMap = new std::unordered_map<HIMAGELIST, CImageList*>; // Port: never destroyed (global objects use it in their destructors)
  return *pMap;
  }

// 4.07 lib: 0x42ae14
CImageList::CImageList()
  {
  m_hImageList = NULL;
  }

// 4.07 lib: 0x42ae3d
CImageList::~CImageList()
  {
  DeleteImageList();
  }

// 4.07 lib: 0x42af66
BOOL CImageList::Create(int cx, int cy, UINT nFlags, int nInitial, int nGrow)
  {
  return Attach(ImageList_Create(cx, cy, nFlags, nInitial, nGrow));
  }

BOOL CImageList::Create(UINT nBitmapID, int cx, int nGrow, COLORREF crMask)
  {
  return Create(MAKEINTRESOURCE(nBitmapID), cx, nGrow, crMask);
  }

// 4.07 lib: 0x42af8e
BOOL CImageList::Create(LPCTSTR lpszBitmapID, int cx, int nGrow, COLORREF crMask)
  {
  return Attach(ImageList_LoadImage(AfxGetResourceHandle(), lpszBitmapID, cx, nGrow, crMask, IMAGE_BITMAP, LR_CREATEDIBSECTION));
  }

BOOL CImageList::Create(CImageList &imagelist1, int nImage1, CImageList &imagelist2, int nImage2, int dx, int dy)
  {
  // ImageList_Merge: image 1 with image 2 on top, offset by dx,dy
  _IMAGELIST *p1 = GetList(imagelist1.m_hImageList), *p2 = GetList(imagelist2.m_hImageList);
  if (!p1 || !p2 || nImage1 < 0 || nImage1 >= (int)p1->Images.size() || nImage2 < 0 || nImage2 >= (int)p2->Images.size())
    return FALSE;
  int x1 = std::min(0, dx), y1 = std::min(0, dy);
  int x2 = std::max(p1->cx, dx + p2->cx), y2 = std::max(p1->cy, dy + p2->cy);
  HIMAGELIST himl = ImageList_Create(x2 - x1, y2 - y1, ILC_MASK | ILC_COLOR8, 1, 1);
  if (!himl) return FALSE;
  std::vector<DWORD> Img((size_t)(x2 - x1) * (y2 - y1), AFX_PIXEL_TRANSPARENT);
  auto Put = [&](_IMAGELIST *p, int n, int ox, int oy)
    {
    for (int y = 0; y < p->cy; y++) for (int x = 0; x < p->cx; x++)
      {
      DWORD dw = p->Images[n][(size_t)y * p->cx + x];
      if (!(dw & AFX_PIXEL_TRANSPARENT)) Img[(size_t)(y + oy - y1) * (x2 - x1) + x + ox - x1] = dw;
      }
    };
  Put(p1, nImage1, 0, 0);
  Put(p2, nImage2, dx, dy);
  himl->Images.push_back(Img);
  return Attach(himl);
  }

// 4.07 lib: 0x42af34
CImageList *PASCAL CImageList::FromHandle(HIMAGELIST hImageList)
  {
  if (!hImageList) return NULL;
  if (CImageList *p = FromHandlePermanent(hImageList)) return p;
  auto &Temp = TemporaryImageLists();
  auto it = Temp.find(hImageList);
  if (it != Temp.end()) return it->second;
  CImageList *p = new CImageList;
  p->m_hImageList = hImageList;
  Temp[hImageList] = p;
  return p;
  }

CImageList *PASCAL CImageList::FromHandlePermanent(HIMAGELIST hImageList)
  {
  auto &Map = PermanentImageLists();
  auto it = Map.find(hImageList);
  return it != Map.end() ? it->second : NULL;
  }

void PASCAL CImageList::DeleteTempMap()
  {
  auto &Temp = TemporaryImageLists();
  for (auto &it : Temp) { it.second->m_hImageList = NULL; delete it.second; }
  Temp.clear();
  }

BOOL CImageList::Attach(HIMAGELIST hImageList)
  {
  if (!hImageList) return FALSE;
  m_hImageList = hImageList;
  PermanentImageLists()[hImageList] = this;
  return TRUE;
  }

HIMAGELIST CImageList::Detach()
  {
  HIMAGELIST hImageList = m_hImageList;
  if (hImageList)
    {
    auto &Map = PermanentImageLists();
    auto it = Map.find(hImageList);
    if (it != Map.end() && it->second == this) Map.erase(it);
    }
  m_hImageList = NULL;
  return hImageList;
  }

// 4.07 lib: 0x42af0a
BOOL CImageList::DeleteImageList()
  {
  if (m_hImageList == NULL) return FALSE;
  return ImageList_Destroy(Detach());
  }

BOOL CImageList::SetOverlayImage(int nImage, int nOverlay)
  {
  return SetOverlay(m_hImageList, nImage, nOverlay);
  }
