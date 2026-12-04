/* Port: mini MFC for the Clonk 4 frontend: CGdiObject ... CPaintDC (MFC wingdi.cpp) */

/* Port: MFC 4.2's GDI classes on the port's GDI (gdi.cpp). FromHandle
   gives the permanent object of a handle or a temporary one, which
   DeleteTempMap frees at idle time (CWinThread::OnIdle, package A). */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <unordered_map>

//==================================================================================
// Handle maps
//==================================================================================

template <class TObject, class THandle> struct AfxHandleMap
  {
  std::unordered_map<THandle, TObject*> Permanent, Temporary;
  TObject *LookupPermanent(THandle h)
    {
    auto it = Permanent.find(h);
    return it != Permanent.end() ? it->second : NULL;
    }
  TObject *Lookup(THandle h)
    {
    if (TObject *p = LookupPermanent(h)) return p;
    auto it = Temporary.find(h);
    return it != Temporary.end() ? it->second : NULL;
    }
  };

static AfxHandleMap<CGdiObject, HGDIOBJ> &GdiMap() { static auto *pMap = new AfxHandleMap<CGdiObject, HGDIOBJ>; return *pMap; }
static AfxHandleMap<CDC, HDC> &DCMap() { static auto *pMap = new AfxHandleMap<CDC, HDC>; return *pMap; }

//==================================================================================
// CGdiObject
//==================================================================================

// 4.07 lib: 0x444db9
CGdiObject *PASCAL CGdiObject::FromHandle(HGDIOBJ hObject)
  {
  if (!hObject) return NULL;
  auto &Map = GdiMap();
  if (CGdiObject *pObj = Map.Lookup(hObject)) return pObj;
  CGdiObject *pObj = new CGdiObject;
  pObj->m_hObject = hObject;
  Map.Temporary[hObject] = pObj;
  return pObj;
  }

void PASCAL CGdiObject::DeleteTempMap()
  {
  auto &Map = GdiMap();
  for (auto &it : Map.Temporary) { it.second->m_hObject = NULL; delete it.second; }
  Map.Temporary.clear();
  }

// 4.07 lib: 0x444dcf
BOOL CGdiObject::Attach(HGDIOBJ hObject)
  {
  if (!hObject) return FALSE;
  m_hObject = hObject;
  GdiMap().Permanent[hObject] = this;
  return TRUE;
  }

HGDIOBJ CGdiObject::Detach()
  {
  HGDIOBJ hObject = m_hObject;
  if (hObject)
    {
    auto &Map = GdiMap();
    auto it = Map.Permanent.find(hObject);
    if (it != Map.Permanent.end() && it->second == this) Map.Permanent.erase(it);
    }
  m_hObject = NULL;
  return hObject;
  }

// 4.07: 0x40dac1 (an out-of-line copy in the app)
CGdiObject::~CGdiObject()
  {
  DeleteObject();
  }

// 4.07 lib: 0x444e26
BOOL CGdiObject::DeleteObject()
  {
  if (!m_hObject) return FALSE;
  return ::DeleteObject(Detach());
  }

//==================================================================================
// CPen, CBrush, CFont, CBitmap, CPalette, CRgn
//==================================================================================

CPen::CPen(int nPenStyle, int nWidth, COLORREF crColor)
  {
  Attach(::CreatePen(nPenStyle, nWidth, crColor));
  }

CBrush::CBrush(COLORREF crColor)
  {
  Attach(::CreateSolidBrush(crColor));
  }

// 4.07 lib: 0x444e86
CBrush::CBrush(int nIndex, COLORREF crColor)
  {
  Attach(::CreateHatchBrush(nIndex, crColor));
  }

CBrush::CBrush(CBitmap *pBitmap)
  {
  Attach(::CreatePatternBrush((HBITMAP)pBitmap->GetSafeHandle()));
  }

BOOL CBrush::CreatePatternBrush(CBitmap *pBitmap)
  {
  return Attach(::CreatePatternBrush((HBITMAP)pBitmap->GetSafeHandle()));
  }

BOOL CFont::CreateFont(int nHeight, int nWidth, int nEscapement, int nOrientation, int nWeight,
                       BYTE bItalic, BYTE bUnderline, BYTE cStrikeOut, BYTE nCharSet,
                       BYTE nOutPrecision, BYTE nClipPrecision, BYTE nQuality,
                       BYTE nPitchAndFamily, LPCTSTR lpszFacename)
  {
  LOGFONT lf;
  memset(&lf, 0, sizeof(lf));
  lf.lfHeight = nHeight; lf.lfWidth = nWidth;
  lf.lfEscapement = nEscapement; lf.lfOrientation = nOrientation;
  lf.lfWeight = nWeight; lf.lfItalic = bItalic; lf.lfUnderline = bUnderline; lf.lfStrikeOut = cStrikeOut;
  lf.lfCharSet = nCharSet; lf.lfOutPrecision = nOutPrecision; lf.lfClipPrecision = nClipPrecision;
  lf.lfQuality = nQuality; lf.lfPitchAndFamily = nPitchAndFamily;
  if (lpszFacename) lstrcpyn(lf.lfFaceName, lpszFacename, LF_FACESIZE);
  return Attach(::CreateFontIndirect(&lf));
  }

BOOL CFont::CreatePointFont(int nPointSize, LPCTSTR lpszFaceName, CDC *pDC)
  {
  LOGFONT lf;
  memset(&lf, 0, sizeof(lf));
  lf.lfCharSet = DEFAULT_CHARSET;
  lf.lfHeight = nPointSize;
  if (lpszFaceName) lstrcpyn(lf.lfFaceName, lpszFaceName, LF_FACESIZE);
  return CreatePointFontIndirect(&lf, pDC);
  }

// 4.07 lib: 0x44741d
BOOL CFont::CreatePointFontIndirect(const LOGFONT *lpLogFont, CDC *pDC)
  {
  // lfHeight is in tenths of a point: to pixels at the device's LOGPIXELSY (MM_TEXT)
  HDC hDC = pDC ? pDC->m_hAttribDC : NULL;
  LOGFONT logFont = *lpLogFont;
  int y = ::GetDeviceCaps(hDC, LOGPIXELSY) * logFont.lfHeight / 720;
  logFont.lfHeight = -abs(y);
  return CreateFontIndirect(&logFont);
  }

// 4.07: 0x41bfb6 is the app's copy of the inline LoadBitmap(UINT)
BOOL CBitmap::LoadBitmap(LPCTSTR lpszResourceName)
  {
  return Attach(::LoadBitmap(AfxGetResourceHandle(), lpszResourceName));
  }

BOOL CBitmap::LoadOEMBitmap(UINT nIDBitmap)
  {
  // Port: there are no OEM bitmaps
  return Attach(::LoadBitmap(NULL, MAKEINTRESOURCE(nIDBitmap)));
  }

BOOL CBitmap::CreateBitmapIndirect(LPBITMAP lpBitmap)
  {
  return Attach(::CreateBitmap(lpBitmap->bmWidth, lpBitmap->bmHeight, lpBitmap->bmPlanes,
                               lpBitmap->bmBitsPixel, lpBitmap->bmBits));
  }

BOOL CBitmap::CreateCompatibleBitmap(CDC *pDC, int nWidth, int nHeight)
  {
  return Attach(::CreateCompatibleBitmap(pDC->GetSafeHdc(), nWidth, nHeight));
  }

DWORD CBitmap::SetBitmapBits(DWORD dwCount, const void *lpBits)
  {
  // 32 bits per pixel, rows top-down
  AfxBitmap *pBmp = AfxBitmapFromHandle((HBITMAP)m_hObject);
  if (!pBmp || !pBmp->pSurface || !lpBits) return 0;
  AfxSurface *pSfc = pBmp->pSurface;
  DWORD dwPixels = std::min<DWORD>(dwCount / 4, (DWORD)(pSfc->Wdt * pSfc->Hgt));
  for (DWORD i = 0; i < dwPixels; i++)
    *AfxSfcPixel(pSfc, i % pSfc->Wdt, i / pSfc->Wdt) = ((const DWORD*)lpBits)[i] & 0xffffff;
  return dwPixels * 4;
  }

DWORD CBitmap::GetBitmapBits(DWORD dwCount, LPVOID lpBits) const
  {
  AfxBitmap *pBmp = AfxBitmapFromHandle((HBITMAP)m_hObject);
  if (!pBmp || !pBmp->pSurface || !lpBits) return 0;
  AfxSurface *pSfc = pBmp->pSurface;
  DWORD dwPixels = std::min<DWORD>(dwCount / 4, (DWORD)(pSfc->Wdt * pSfc->Hgt));
  for (DWORD i = 0; i < dwPixels; i++)
    ((DWORD*)lpBits)[i] = *AfxSfcPixel(pSfc, i % pSfc->Wdt, i / pSfc->Wdt) & 0xffffff;
  return dwPixels * 4;
  }

CSize CBitmap::GetBitmapDimension() const
  {
  // SetBitmapDimensionEx is never called: the dimension is 0,0
  return CSize(0, 0);
  }

BOOL CPalette::CreateHalftonePalette(CDC *pDC)
  {
  // The 20 static colours and a 6x6x6 colour cube
  std::vector<BYTE> Buffer(sizeof(LOGPALETTE) + 256 * sizeof(PALETTEENTRY));
  LOGPALETTE *pLog = (LOGPALETTE*)Buffer.data();
  pLog->palVersion = 0x300;
  PALETTEENTRY Static[20];
  ::GetPaletteEntries((HPALETTE)::GetStockObject(DEFAULT_PALETTE), 0, 20, Static);
  int n = 0;
  for (int i = 0; i < 10; i++) pLog->palPalEntry[n++] = Static[i];
  for (int r = 0; r < 6; r++) for (int g = 0; g < 6; g++) for (int b = 0; b < 6; b++)
    {
    PALETTEENTRY pe = { (BYTE)(r * 51), (BYTE)(g * 51), (BYTE)(b * 51), 0 };
    pLog->palPalEntry[n++] = pe;
    }
  while (n < 246) { BYTE v = (BYTE)((n - 226) * 12); PALETTEENTRY pe = { v, v, v, 0 }; pLog->palPalEntry[n++] = pe; }
  for (int i = 10; i < 20; i++) pLog->palPalEntry[n++] = Static[i];
  pLog->palNumEntries = (WORD)n;
  return CreatePalette(pLog);
  }

int CPalette::GetEntryCount()
  {
  WORD nEntries = 0;
  ::GetObject(m_hObject, sizeof(WORD), &nEntries);
  return nEntries;
  }

BOOL CPalette::ResizePalette(UINT nNumEntries)
  {
  AfxPalette *pPal = AfxPaletteFromHandle((HPALETTE)m_hObject);
  if (!pPal) return FALSE;
  PALETTEENTRY pe = { 0, 0, 0, 0 };
  pPal->Entries.resize(nNumEntries, pe);
  return TRUE;
  }

BOOL CRgn::PtInRegion(int x, int y) const
  {
  return AfxRgnPtIn((HRGN)m_hObject, x, y);
  }

int CRgn::GetRgnBox(LPRECT lpRect) const
  {
  return AfxRgnBox((HRGN)m_hObject, lpRect);
  }

//==================================================================================
// CDC
//==================================================================================

// 4.07 lib: 0x44458c
CDC::CDC()
  {
  m_hDC = NULL;
  m_hAttribDC = NULL;
  m_bPrinting = FALSE;
  }

// 4.07 lib: 0x4446be
CDC::~CDC()
  {
  if (m_hDC != NULL) ::DeleteDC(Detach());
  }

CWnd *CDC::GetWindow() const
  {
  return CWnd::FromHandle(::WindowFromDC(m_hDC));
  }

// 4.07 lib: 0x444640
CDC *PASCAL CDC::FromHandle(HDC hDC)
  {
  if (!hDC) return NULL;
  auto &Map = DCMap();
  if (CDC *pDC = Map.Lookup(hDC)) return pDC;
  CDC *pDC = new CDC;
  pDC->m_hDC = pDC->m_hAttribDC = hDC;
  Map.Temporary[hDC] = pDC;
  return pDC;
  }

void PASCAL CDC::DeleteTempMap()
  {
  auto &Map = DCMap();
  for (auto &it : Map.Temporary) { it.second->m_hDC = it.second->m_hAttribDC = NULL; delete it.second; }
  Map.Temporary.clear();
  }

// 4.07 lib: 0x444656
BOOL CDC::Attach(HDC hDC)
  {
  if (!hDC) return FALSE;
  m_hDC = hDC;
  DCMap().Permanent[hDC] = this;
  SetAttribDC(m_hDC);
  return TRUE;
  }

HDC CDC::Detach()
  {
  HDC hDC = m_hDC;
  if (hDC)
    {
    auto &Map = DCMap();
    auto it = Map.Permanent.find(hDC);
    if (it != Map.Permanent.end() && it->second == this) Map.Permanent.erase(it);
    }
  ReleaseAttribDC();
  ReleaseOutputDC();
  return hDC;
  }

void CDC::SetAttribDC(HDC hDC) { m_hAttribDC = hDC; }
void CDC::SetOutputDC(HDC hDC) { m_hDC = hDC; }
void CDC::ReleaseAttribDC() { m_hAttribDC = NULL; }
void CDC::ReleaseOutputDC() { m_hDC = NULL; }

BOOL CDC::DeleteDC()
  {
  if (m_hDC == NULL) return FALSE;
  return ::DeleteDC(Detach());
  }

int CDC::SaveDC()
  {
  int nRetVal = 0;
  if (m_hAttribDC != NULL) nRetVal = ::SaveDC(m_hAttribDC);
  if (m_hDC != m_hAttribDC && ::SaveDC(m_hDC) != 0) nRetVal = -1;
  return nRetVal;
  }

BOOL CDC::RestoreDC(int nSavedDC)
  {
  BOOL bRetVal = TRUE;
  if (m_hDC != m_hAttribDC) bRetVal = ::RestoreDC(m_hDC, nSavedDC);
  if (m_hAttribDC != NULL) bRetVal = (bRetVal && ::RestoreDC(m_hAttribDC, nSavedDC));
  return bRetVal;
  }

// 4.07 lib: 0x444791
CGdiObject *PASCAL CDC::SelectGdiObject(HDC hDC, HGDIOBJ h)
  {
  return CGdiObject::FromHandle(::SelectObject(hDC, h));
  }

CGdiObject *CDC::SelectStockObject(int nIndex)
  {
  HGDIOBJ hObject = ::GetStockObject(nIndex);
  HGDIOBJ hOldObj = NULL;
  if (m_hDC != m_hAttribDC) hOldObj = ::SelectObject(m_hDC, hObject);
  if (m_hAttribDC != NULL) hOldObj = ::SelectObject(m_hAttribDC, hObject);
  return CGdiObject::FromHandle(hOldObj);
  }

CFont *CDC::SelectObject(CFont *pFont)
  {
  HGDIOBJ hOldObj = NULL;
  if (m_hDC != m_hAttribDC) hOldObj = ::SelectObject(m_hDC, pFont->GetSafeHandle());
  if (m_hAttribDC != NULL) hOldObj = ::SelectObject(m_hAttribDC, pFont->GetSafeHandle());
  return (CFont*)CGdiObject::FromHandle(hOldObj);
  }

int CDC::SelectObject(CRgn *pRgn)
  {
  int nRetVal = ERROR;
  if (m_hDC != m_hAttribDC) nRetVal = (int)(intptr_t)::SelectObject(m_hDC, pRgn->GetSafeHandle());
  if (m_hAttribDC != NULL) nRetVal = (int)(intptr_t)::SelectObject(m_hAttribDC, pRgn->GetSafeHandle());
  return nRetVal;
  }

CPen *CDC::GetCurrentPen() const { return (CPen*)CGdiObject::FromHandle(::GetCurrentObject(m_hDC, OBJ_PEN)); }
CBrush *CDC::GetCurrentBrush() const { return (CBrush*)CGdiObject::FromHandle(::GetCurrentObject(m_hDC, OBJ_BRUSH)); }
CPalette *CDC::GetCurrentPalette() const { return (CPalette*)CGdiObject::FromHandle(::GetCurrentObject(m_hDC, OBJ_PAL)); }
CFont *CDC::GetCurrentFont() const { return (CFont*)CGdiObject::FromHandle(::GetCurrentObject(m_hDC, OBJ_FONT)); }
CBitmap *CDC::GetCurrentBitmap() const { return (CBitmap*)CGdiObject::FromHandle(::GetCurrentObject(m_hDC, OBJ_BITMAP)); }

// 4.07 lib: 0x444840
CPalette *CDC::SelectPalette(CPalette *pPalette, BOOL bForceBackground)
  {
  return (CPalette*)CGdiObject::FromHandle(::SelectPalette(m_hDC, (HPALETTE)pPalette->GetSafeHandle(), bForceBackground));
  }

COLORREF CDC::SetBkColor(COLORREF crColor)
  {
  COLORREF crRetVal = CLR_INVALID;
  if (m_hDC != m_hAttribDC) crRetVal = ::SetBkColor(m_hDC, crColor);
  if (m_hAttribDC != NULL) crRetVal = ::SetBkColor(m_hAttribDC, crColor);
  return crRetVal;
  }

// 4.07 lib: 0x44489a
int CDC::SetBkMode(int nBkMode)
  {
  int nRetVal = 0;
  if (m_hDC != m_hAttribDC) nRetVal = ::SetBkMode(m_hDC, nBkMode);
  if (m_hAttribDC != NULL) nRetVal = ::SetBkMode(m_hAttribDC, nBkMode);
  return nRetVal;
  }

int CDC::SetROP2(int nDrawMode)
  {
  int nRetVal = 0;
  if (m_hDC != m_hAttribDC) nRetVal = ::SetROP2(m_hDC, nDrawMode);
  if (m_hAttribDC != NULL) nRetVal = ::SetROP2(m_hAttribDC, nDrawMode);
  return nRetVal;
  }

int CDC::SetStretchBltMode(int nStretchMode)
  {
  int nRetVal = 0;
  if (m_hDC != m_hAttribDC) nRetVal = ::SetStretchBltMode(m_hDC, nStretchMode);
  if (m_hAttribDC != NULL) nRetVal = ::SetStretchBltMode(m_hAttribDC, nStretchMode);
  return nRetVal;
  }

COLORREF CDC::SetTextColor(COLORREF crColor)
  {
  COLORREF crRetVal = CLR_INVALID;
  if (m_hDC != m_hAttribDC) crRetVal = ::SetTextColor(m_hDC, crColor);
  if (m_hAttribDC != NULL) crRetVal = ::SetTextColor(m_hAttribDC, crColor);
  return crRetVal;
  }

UINT CDC::SetTextAlign(UINT nFlags)
  {
  UINT nRetVal = GDI_ERROR;
  if (m_hDC != m_hAttribDC) nRetVal = ::SetTextAlign(m_hDC, nFlags);
  if (m_hAttribDC != NULL) nRetVal = ::SetTextAlign(m_hAttribDC, nFlags);
  return nRetVal;
  }

UINT CDC::GetTextAlign() const
  {
  return m_hAttribDC ? m_hAttribDC->nTextAlign : 0;
  }

CPoint CDC::GetViewportOrg() const
  {
  POINT point = { 0, 0 };
  ::GetViewportOrgEx(m_hAttribDC, &point);
  return point;
  }

int CDC::SetMapMode(int nMapMode)
  {
  int nRetVal = 0;
  if (m_hDC != m_hAttribDC) nRetVal = ::SetMapMode(m_hDC, nMapMode);
  if (m_hAttribDC != NULL) nRetVal = ::SetMapMode(m_hAttribDC, nMapMode);
  return nRetVal;
  }

CPoint CDC::SetViewportOrg(int x, int y)
  {
  POINT point = { 0, 0 };
  if (m_hDC != m_hAttribDC) ::SetViewportOrgEx(m_hDC, x, y, &point);
  if (m_hAttribDC != NULL) ::SetViewportOrgEx(m_hAttribDC, x, y, &point);
  return point;
  }

CPoint CDC::OffsetViewportOrg(int nWidth, int nHeight)
  {
  POINT point = { 0, 0 };
  if (m_hDC != m_hAttribDC) ::OffsetViewportOrgEx(m_hDC, nWidth, nHeight, &point);
  if (m_hAttribDC != NULL) ::OffsetViewportOrgEx(m_hAttribDC, nWidth, nHeight, &point);
  return point;
  }

// Port: MM_TEXT only; the extents are always 1,1
CSize CDC::SetViewportExt(int, int) { return CSize(1, 1); }
CSize CDC::ScaleViewportExt(int, int, int, int) { return CSize(1, 1); }
CSize CDC::SetWindowExt(int, int) { return CSize(1, 1); }
CSize CDC::ScaleWindowExt(int, int, int, int) { return CSize(1, 1); }

CPoint CDC::SetWindowOrg(int x, int y)
  {
  POINT point = { 0, 0 };
  if (m_hDC != m_hAttribDC) ::SetWindowOrgEx(m_hDC, x, y, &point);
  if (m_hAttribDC != NULL) ::SetWindowOrgEx(m_hAttribDC, x, y, &point);
  return point;
  }

int CDC::GetClipBox(LPRECT lpRect) const
  {
  return ::GetClipBox(m_hDC, lpRect);
  }

BOOL CDC::RectVisible(LPCRECT lpRect) const
  {
  return ::RectVisible(m_hDC, lpRect);
  }

int CDC::SelectClipRgn(CRgn *pRgn)
  {
  int nRetVal = ERROR;
  if (m_hDC != m_hAttribDC) nRetVal = ::SelectClipRgn(m_hDC, (HRGN)pRgn->GetSafeHandle());
  if (m_hAttribDC != NULL) nRetVal = ::SelectClipRgn(m_hAttribDC, (HRGN)pRgn->GetSafeHandle());
  return nRetVal;
  }

int CDC::ExcludeClipRect(int x1, int y1, int x2, int y2)
  {
  int nRetVal = ERROR;
  if (m_hDC != m_hAttribDC) nRetVal = ::ExcludeClipRect(m_hDC, x1, y1, x2, y2);
  if (m_hAttribDC != NULL) nRetVal = ::ExcludeClipRect(m_hAttribDC, x1, y1, x2, y2);
  return nRetVal;
  }

int CDC::IntersectClipRect(int x1, int y1, int x2, int y2)
  {
  int nRetVal = ERROR;
  if (m_hDC != m_hAttribDC) nRetVal = ::IntersectClipRect(m_hDC, x1, y1, x2, y2);
  if (m_hAttribDC != NULL) nRetVal = ::IntersectClipRect(m_hAttribDC, x1, y1, x2, y2);
  return nRetVal;
  }

CPoint CDC::GetCurrentPosition() const
  {
  return m_hAttribDC ? CPoint(m_hAttribDC->ptPos) : CPoint(0, 0);
  }

CPoint CDC::MoveTo(int x, int y)
  {
  POINT point = { 0, 0 };
  if (m_hDC != m_hAttribDC) ::MoveToEx(m_hDC, x, y, &point);
  if (m_hAttribDC != NULL) ::MoveToEx(m_hAttribDC, x, y, &point);
  return point;
  }

BOOL CDC::LineTo(int x, int y)
  {
  if (m_hAttribDC != NULL && m_hDC != m_hAttribDC) ::MoveToEx(m_hAttribDC, x, y, NULL);
  return ::LineTo(m_hDC, x, y);
  }

// 4.07 lib: 0x4473f3
void CDC::FillSolidRect(LPCRECT lpRect, COLORREF clr)
  {
  ::SetBkColor(m_hDC, clr);
  ::ExtTextOut(m_hDC, 0, 0, ETO_OPAQUE, lpRect, NULL, 0, NULL);
  }

void CDC::FillSolidRect(int x, int y, int cx, int cy, COLORREF clr)
  {
  ::SetBkColor(m_hDC, clr);
  CRect rect(x, y, x + cx, y + cy);
  ::ExtTextOut(m_hDC, 0, 0, ETO_OPAQUE, &rect, NULL, 0, NULL);
  }

void CDC::Draw3dRect(LPCRECT lpRect, COLORREF clrTopLeft, COLORREF clrBottomRight)
  {
  Draw3dRect(lpRect->left, lpRect->top, lpRect->right - lpRect->left, lpRect->bottom - lpRect->top,
             clrTopLeft, clrBottomRight);
  }

void CDC::Draw3dRect(int x, int y, int cx, int cy, COLORREF clrTopLeft, COLORREF clrBottomRight)
  {
  FillSolidRect(x, y, cx - 1, 1, clrTopLeft);
  FillSolidRect(x, y, 1, cy - 1, clrTopLeft);
  FillSolidRect(x + cx, y, -1, cy, clrBottomRight);
  FillSolidRect(x, y + cy, cx, -1, clrBottomRight);
  }

BOOL CDC::TextOut(int x, int y, LPCTSTR lpszString, int nCount)
  {
  return ::TextOut(m_hDC, x, y, lpszString, nCount);
  }

BOOL CDC::ExtTextOut(int x, int y, UINT nOptions, LPCRECT lpRect, LPCTSTR lpszString, UINT nCount, LPINT lpDxWidths)
  {
  return ::ExtTextOut(m_hDC, x, y, nOptions, lpRect, lpszString, nCount, lpDxWidths);
  }

CSize CDC::TabbedTextOut(int x, int y, LPCTSTR lpszString, int nCount, int nTabPositions, LPINT lpnTabStopPositions, int nTabOrigin)
  {
  return CSize((DWORD)::TabbedTextOut(m_hDC, x, y, lpszString, nCount, nTabPositions, lpnTabStopPositions, nTabOrigin));
  }

int CDC::DrawText(LPCTSTR lpszString, int nCount, LPRECT lpRect, UINT nFormat)
  {
  return ::DrawText(m_hDC, lpszString, nCount, lpRect, nFormat);
  }

BOOL CDC::GrayString(CBrush *pBrush, BOOL (CALLBACK *lpfnOutput)(HDC, LPARAM, int), LPARAM lpData, int nCount, int x, int y, int nWidth, int nHeight)
  {
  return ::GrayString(m_hDC, (HBRUSH)pBrush->GetSafeHandle(), (void*)lpfnOutput, lpData, nCount, x, y, nWidth, nHeight);
  }

int CDC::GetTextFace(CString &rString) const
  {
  int nResult = ::GetTextFace(m_hAttribDC, 256, rString.GetBuffer(256));
  rString.ReleaseBuffer();
  return nResult;
  }

//==================================================================================
// CClientDC, CWindowDC, CPaintDC
//==================================================================================

CClientDC::CClientDC(CWnd *pWnd)
  {
  Attach(::GetDC(m_hWnd = pWnd->GetSafeHwnd()));
  }

CClientDC::~CClientDC()
  {
  ::ReleaseDC(m_hWnd, Detach());
  }

CWindowDC::CWindowDC(CWnd *pWnd)
  {
  Attach(::GetWindowDC(m_hWnd = pWnd->GetSafeHwnd()));
  }

CWindowDC::~CWindowDC()
  {
  ::ReleaseDC(m_hWnd, Detach());
  }

// 4.07 lib: 0x444c7c
CPaintDC::CPaintDC(CWnd *pWnd)
  {
  Attach(::BeginPaint(m_hWnd = pWnd->m_hWnd, &m_ps));
  }

// 4.07 lib: 0x444cee
CPaintDC::~CPaintDC()
  {
  ::EndPaint(m_hWnd, &m_ps);
  Detach();
  }
