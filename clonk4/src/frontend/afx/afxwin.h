/* Port: mini MFC 4.2 for the Clonk 4 frontend: windows, GDI, dialogs (afxwin.h) */

/* CSize/CPoint/CRect, the GDI objects and CDC, CMenu, CCmdTarget and the
   message maps, CWnd, CDialog, the standard controls (CStatic, CButton,
   CListBox, CCheckListBox, CComboBox, CEdit, CScrollBar), CDataExchange
   with the DDX/DDV functions, CWinThread/CWinApp and the Afx* globals.

   Members keep MFC 4.2's names, signatures and semantics. Members that MFC
   4.2 has inline (afxwin1.inl/afxwin2.inl: mostly ::SendMessage or a
   Win32 call on m_hWnd) are inline here too; the rest is implemented by
   package A on the Win32 subset (afxwin32.h) and the window system
   (afxwnd_impl.h); the GDI classes (CGdiObject ... CPaintDC) are package
   B's, the profile functions of CWinApp package F's (PACKAGES.md).
   Virtual functions are declared in MFC 4.2's vtable
   order, so the slot numbers in docs/frontend/MFC_API.md still read right.

   Port: the message map layout is that of later MFCs (a function that
   returns the base map instead of a pointer to it, and BEGIN_MESSAGE_MAP
   defines ThisClass), because standard C++ needs `&Class::Member` to take
   a member function's address. The entries and AfxSig numbers are MFC
   4.2's. */

#pragma once

#include "afx.h"
#include "afxcoll.h"

class CWnd;
class CDC;
class CMenu;
class CWinApp;
class CWinThread;
class CDialog;
class CCmdUI;
class CDataExchange;
class CGdiObject;
class CBitmap;
class CBrush;
class CFont;
class CPalette;
class CPen;
class CRgn;
class CImageList;
struct AFX_CMDHANDLERINFO;

//==================================================================================
// CSize, CPoint, CRect (afxwin1.inl: all inline)
//==================================================================================

class CPoint;
class CRect;

class CSize : public tagSIZE
  {
  public:
    CSize() {}
    CSize(int initCX, int initCY) { cx = initCX; cy = initCY; }
    CSize(SIZE initSize) { *(SIZE*)this = initSize; }
    CSize(POINT initPt) { cx = initPt.x; cy = initPt.y; }
    CSize(DWORD dwSize) { cx = (short)LOWORD(dwSize); cy = (short)HIWORD(dwSize); }
    BOOL operator==(SIZE size) const { return cx == size.cx && cy == size.cy; }
    BOOL operator!=(SIZE size) const { return cx != size.cx || cy != size.cy; }
    void operator+=(SIZE size) { cx += size.cx; cy += size.cy; }
    void operator-=(SIZE size) { cx -= size.cx; cy -= size.cy; }
    CSize operator+(SIZE size) const { return CSize(cx + size.cx, cy + size.cy); }
    CSize operator-(SIZE size) const { return CSize(cx - size.cx, cy - size.cy); }
    CSize operator-() const { return CSize(-cx, -cy); }
  };

class CPoint : public tagPOINT
  {
  public:
    CPoint() {}
    CPoint(int initX, int initY) { x = initX; y = initY; }
    CPoint(POINT initPt) { *(POINT*)this = initPt; }
    CPoint(SIZE initSize) { x = initSize.cx; y = initSize.cy; }
    CPoint(DWORD dwPoint) { x = (short)LOWORD(dwPoint); y = (short)HIWORD(dwPoint); }
    void Offset(int xOffset, int yOffset) { x += xOffset; y += yOffset; }
    void Offset(POINT point) { x += point.x; y += point.y; }
    void Offset(SIZE size) { x += size.cx; y += size.cy; }
    BOOL operator==(POINT point) const { return x == point.x && y == point.y; }
    BOOL operator!=(POINT point) const { return x != point.x || y != point.y; }
    void operator+=(SIZE size) { x += size.cx; y += size.cy; }
    void operator-=(SIZE size) { x -= size.cx; y -= size.cy; }
    void operator+=(POINT point) { x += point.x; y += point.y; }
    void operator-=(POINT point) { x -= point.x; y -= point.y; }
    CPoint operator+(SIZE size) const { return CPoint(x + size.cx, y + size.cy); }
    CPoint operator-(SIZE size) const { return CPoint(x - size.cx, y - size.cy); }
    CPoint operator-() const { return CPoint(-x, -y); }
    CPoint operator+(POINT point) const { return CPoint(x + point.x, y + point.y); }
    CSize operator-(POINT point) const { return CSize(x - point.x, y - point.y); }
  };

class CRect : public tagRECT
  {
  public:
    CRect() {}
    CRect(int l, int t, int r, int b) { left = l; top = t; right = r; bottom = b; }
    CRect(const RECT &srcRect) { ::CopyRect(this, &srcRect); }
    CRect(LPCRECT lpSrcRect) { ::CopyRect(this, lpSrcRect); }
    CRect(POINT point, SIZE size) { right = (left = point.x) + size.cx; bottom = (top = point.y) + size.cy; }
    CRect(POINT topLeft, POINT bottomRight) { left = topLeft.x; top = topLeft.y; right = bottomRight.x; bottom = bottomRight.y; }

    int Width() const { return right - left; }
    int Height() const { return bottom - top; }
    CSize Size() const { return CSize(right - left, bottom - top); }
    CPoint &TopLeft() { return *((CPoint*)this); }
    CPoint &BottomRight() { return *((CPoint*)this+1); }
    const CPoint &TopLeft() const { return *((CPoint*)this); }
    const CPoint &BottomRight() const { return *((CPoint*)this+1); }
    CPoint CenterPoint() const { return CPoint((left+right)/2, (top+bottom)/2); }
    operator LPRECT() { return this; }
    operator LPCRECT() const { return this; }
    BOOL IsRectEmpty() const { return ::IsRectEmpty(this); }
    BOOL IsRectNull() const { return left == 0 && right == 0 && top == 0 && bottom == 0; }
    BOOL PtInRect(POINT point) const { return ::PtInRect(this, point); }

    void SetRect(int x1, int y1, int x2, int y2) { ::SetRect(this, x1, y1, x2, y2); }
    void SetRectEmpty() { ::SetRectEmpty(this); }
    void CopyRect(LPCRECT lpSrcRect) { ::CopyRect(this, lpSrcRect); }
    BOOL EqualRect(LPCRECT lpRect) const { return ::EqualRect(this, lpRect); }
    void InflateRect(int x, int y) { ::InflateRect(this, x, y); }
    void InflateRect(SIZE size) { ::InflateRect(this, size.cx, size.cy); }
    void InflateRect(LPCRECT lpRect) { left -= lpRect->left; top -= lpRect->top; right += lpRect->right; bottom += lpRect->bottom; }
    void InflateRect(int l, int t, int r, int b) { left -= l; top -= t; right += r; bottom += b; }
    void DeflateRect(int x, int y) { ::InflateRect(this, -x, -y); }
    void DeflateRect(SIZE size) { ::InflateRect(this, -size.cx, -size.cy); }
    void OffsetRect(int x, int y) { ::OffsetRect(this, x, y); }
    void OffsetRect(SIZE size) { ::OffsetRect(this, size.cx, size.cy); }
    void OffsetRect(POINT point) { ::OffsetRect(this, point.x, point.y); }
    void NormalizeRect()
      {
      int nTemp;
      if (left > right) { nTemp = left; left = right; right = nTemp; }
      if (top > bottom) { nTemp = top; top = bottom; bottom = nTemp; }
      }
    BOOL IntersectRect(LPCRECT lpRect1, LPCRECT lpRect2) { return ::IntersectRect(this, lpRect1, lpRect2); }
    BOOL UnionRect(LPCRECT lpRect1, LPCRECT lpRect2) { return ::UnionRect(this, lpRect1, lpRect2); }
    BOOL SubtractRect(LPCRECT lpRectSrc1, LPCRECT lpRectSrc2) { return ::SubtractRect(this, lpRectSrc1, lpRectSrc2); }

    void operator=(const RECT &srcRect) { ::CopyRect(this, &srcRect); }
    BOOL operator==(const RECT &rect) const { return ::EqualRect(this, &rect); }
    BOOL operator!=(const RECT &rect) const { return !::EqualRect(this, &rect); }
    void operator+=(POINT point) { ::OffsetRect(this, point.x, point.y); }
    void operator+=(SIZE size) { ::OffsetRect(this, size.cx, size.cy); }
    void operator+=(LPCRECT lpRect) { InflateRect(lpRect); }
    void operator-=(POINT point) { ::OffsetRect(this, -point.x, -point.y); }
    void operator-=(SIZE size) { ::OffsetRect(this, -size.cx, -size.cy); }
    void operator&=(const RECT &rect) { ::IntersectRect(this, this, &rect); }
    void operator|=(const RECT &rect) { ::UnionRect(this, this, &rect); }
    CRect operator+(POINT pt) const { CRect rect(*this); ::OffsetRect(&rect, pt.x, pt.y); return rect; }
    CRect operator-(POINT pt) const { CRect rect(*this); ::OffsetRect(&rect, -pt.x, -pt.y); return rect; }
    CRect operator+(SIZE size) const { CRect rect(*this); ::OffsetRect(&rect, size.cx, size.cy); return rect; }
    CRect operator-(SIZE size) const { CRect rect(*this); ::OffsetRect(&rect, -size.cx, -size.cy); return rect; }
    CRect operator&(const RECT &rect2) const { CRect rect; ::IntersectRect(&rect, this, &rect2); return rect; }
    CRect operator|(const RECT &rect2) const { CRect rect; ::UnionRect(&rect, this, &rect2); return rect; }
  };

//==================================================================================
// GDI objects
//==================================================================================

// 4.07: m_hObject at +4 (sizeof 8)
class CGdiObject : public CObject
  {
  public:
    static CGdiObject *PASCAL FromHandle(HGDIOBJ hObject); // 4.07 lib: 0x444db9 (temporary object if not attached)
    static void PASCAL DeleteTempMap();
    BOOL Attach(HGDIOBJ hObject);  // 4.07 lib: 0x444dcf
    HGDIOBJ Detach();
    HGDIOBJ m_hObject;             // +0x04
    operator HGDIOBJ() const { return this == NULL ? NULL : m_hObject; }
    HGDIOBJ GetSafeHandle() const { return this == NULL ? NULL : m_hObject; }
    CGdiObject() { m_hObject = NULL; }
    virtual ~CGdiObject();         // 4.07: 0x40dac1 (out-of-line copy in the app; DeleteObject)
    BOOL DeleteObject();           // 4.07 lib: 0x444e26
    int GetObject(int nCount, LPVOID lpObject) const { return ::GetObject(m_hObject, nCount, lpObject); }
    UINT GetObjectType() const { return (UINT)::GetObjectType(m_hObject); }
    BOOL CreateStockObject(int nIndex) { return (m_hObject = ::GetStockObject(nIndex)) != NULL; }
    BOOL UnrealizeObject() { return TRUE; }
    BOOL operator==(const CGdiObject &obj) const { return obj.m_hObject == m_hObject; }
    BOOL operator!=(const CGdiObject &obj) const { return obj.m_hObject != m_hObject; }
  };

class CPen : public CGdiObject
  {
  public:
    static CPen *PASCAL FromHandle(HPEN hPen) { return (CPen*)CGdiObject::FromHandle(hPen); }
    CPen() {}
    CPen(int nPenStyle, int nWidth, COLORREF crColor);
    BOOL CreatePen(int nPenStyle, int nWidth, COLORREF crColor) { return Attach(::CreatePen(nPenStyle, nWidth, crColor)); }
    BOOL CreatePenIndirect(LOGPEN *lpLogPen) { return Attach(::CreatePenIndirect(lpLogPen)); }
    operator HPEN() const { return (HPEN)(this == NULL ? NULL : m_hObject); }
    virtual ~CPen() {}
  };

class CBrush : public CGdiObject
  {
  public:
    static CBrush *PASCAL FromHandle(HBRUSH hBrush) { return (CBrush*)CGdiObject::FromHandle(hBrush); }
    CBrush() {}
    CBrush(COLORREF crColor);
    CBrush(int nIndex, COLORREF crColor); // 4.07 lib: 0x444e86 (hatch brush)
    CBrush(CBitmap *pBitmap);
    BOOL CreateSolidBrush(COLORREF crColor) { return Attach(::CreateSolidBrush(crColor)); }
    BOOL CreateHatchBrush(int nIndex, COLORREF crColor) { return Attach(::CreateHatchBrush(nIndex, crColor)); }
    BOOL CreateBrushIndirect(const LOGBRUSH *lpLogBrush) { return Attach(::CreateBrushIndirect(lpLogBrush)); }
    BOOL CreatePatternBrush(CBitmap *pBitmap);
    BOOL CreateSysColorBrush(int nIndex) { return Attach(::GetSysColorBrush(nIndex)); }
    operator HBRUSH() const { return (HBRUSH)(this == NULL ? NULL : m_hObject); }
    virtual ~CBrush() {}
  };

// 4.07: the app module has a copy of CFont's vtable (0x456980) and its
// scalar deleting destructor (0x4056a3), because the constructor is inline
class CFont : public CGdiObject
  {
  public:
    static CFont *PASCAL FromHandle(HFONT hFont) { return (CFont*)CGdiObject::FromHandle(hFont); }
    CFont() {}
    BOOL CreateFontIndirect(const LOGFONT *lpLogFont) { return Attach(::CreateFontIndirect(lpLogFont)); }
    BOOL CreateFont(int nHeight, int nWidth, int nEscapement, int nOrientation, int nWeight,
                    BYTE bItalic, BYTE bUnderline, BYTE cStrikeOut, BYTE nCharSet,
                    BYTE nOutPrecision, BYTE nClipPrecision, BYTE nQuality,
                    BYTE nPitchAndFamily, LPCTSTR lpszFacename);
    BOOL CreatePointFont(int nPointSize, LPCTSTR lpszFaceName, CDC *pDC = NULL);
    BOOL CreatePointFontIndirect(const LOGFONT *lpLogFont, CDC *pDC = NULL); // 4.07 lib: 0x44741d
    operator HFONT() const { return (HFONT)(this == NULL ? NULL : m_hObject); }
    int GetLogFont(LOGFONT *pLogFont) { return GetObject(sizeof(LOGFONT), pLogFont); }
    virtual ~CFont() {}
  };

class CBitmap : public CGdiObject
  {
  public:
    static CBitmap *PASCAL FromHandle(HBITMAP hBitmap) { return (CBitmap*)CGdiObject::FromHandle(hBitmap); }
    CBitmap() {}
    // 4.07: 0x41bfb6 is an out-of-line copy of this inline in the app
    BOOL LoadBitmap(LPCTSTR lpszResourceName);
    BOOL LoadBitmap(UINT nIDResource) { return LoadBitmap(MAKEINTRESOURCE(nIDResource)); }
    BOOL LoadOEMBitmap(UINT nIDBitmap);
    BOOL CreateBitmap(int nWidth, int nHeight, UINT nPlanes, UINT nBitcount, const void *lpBits)
      { return Attach(::CreateBitmap(nWidth, nHeight, nPlanes, nBitcount, lpBits)); }
    BOOL CreateBitmapIndirect(LPBITMAP lpBitmap);
    BOOL CreateCompatibleBitmap(CDC *pDC, int nWidth, int nHeight);
    BOOL CreateDiscardableBitmap(CDC *pDC, int nWidth, int nHeight) { return CreateCompatibleBitmap(pDC, nWidth, nHeight); }
    operator HBITMAP() const { return (HBITMAP)(this == NULL ? NULL : m_hObject); }
    int GetBitmap(BITMAP *pBitMap) { return GetObject(sizeof(BITMAP), pBitMap); }
    DWORD SetBitmapBits(DWORD dwCount, const void *lpBits);
    DWORD GetBitmapBits(DWORD dwCount, LPVOID lpBits) const;
    CSize GetBitmapDimension() const;
    virtual ~CBitmap() {}
  };

// 4.07: the app module has a copy of CPalette's vtable (0x456968) and its
// scalar deleting destructor (0x4056f2)
class CPalette : public CGdiObject
  {
  public:
    static CPalette *PASCAL FromHandle(HPALETTE hPalette) { return (CPalette*)CGdiObject::FromHandle(hPalette); }
    CPalette() {}
    BOOL CreatePalette(LPLOGPALETTE lpLogPalette) { return Attach(::CreatePalette(lpLogPalette)); }
    BOOL CreateHalftonePalette(CDC *pDC);
    operator HPALETTE() const { return (HPALETTE)(this == NULL ? NULL : m_hObject); }
    int GetEntryCount();
    UINT GetPaletteEntries(UINT nStartIndex, UINT nNumEntries, LPPALETTEENTRY lpPaletteColors) const
      { return ::GetPaletteEntries((HPALETTE)m_hObject, nStartIndex, nNumEntries, lpPaletteColors); }
    UINT SetPaletteEntries(UINT nStartIndex, UINT nNumEntries, LPPALETTEENTRY lpPaletteColors)
      { return ::SetPaletteEntries((HPALETTE)m_hObject, nStartIndex, nNumEntries, lpPaletteColors); }
    void AnimatePalette(UINT nStartIndex, UINT nNumEntries, LPPALETTEENTRY lpPaletteColors)
      { SetPaletteEntries(nStartIndex, nNumEntries, lpPaletteColors); }
    UINT GetNearestPaletteIndex(COLORREF crColor) const { return ::GetNearestPaletteIndex((HPALETTE)m_hObject, crColor); }
    BOOL ResizePalette(UINT nNumEntries);
    virtual ~CPalette() {}
  };

class CRgn : public CGdiObject
  {
  public:
    static CRgn *PASCAL FromHandle(HRGN hRgn) { return (CRgn*)CGdiObject::FromHandle(hRgn); }
    operator HRGN() const { return (HRGN)(this == NULL ? NULL : m_hObject); }
    CRgn() {}
    BOOL CreateRectRgn(int x1, int y1, int x2, int y2) { return Attach(::CreateRectRgn(x1, y1, x2, y2)); }
    BOOL CreateRectRgnIndirect(LPCRECT lpRect) { return Attach(::CreateRectRgnIndirect(lpRect)); }
    int CombineRgn(CRgn *pRgn1, CRgn *pRgn2, int nCombineMode)
      { return ::CombineRgn((HRGN)m_hObject, (HRGN)pRgn1->GetSafeHandle(), (HRGN)pRgn2->GetSafeHandle(), nCombineMode); }
    int CopyRgn(CRgn *pRgnSrc) { return ::CombineRgn((HRGN)m_hObject, (HRGN)pRgnSrc->GetSafeHandle(), NULL, RGN_COPY); }
    BOOL PtInRegion(int x, int y) const;
    BOOL PtInRegion(POINT point) const { return PtInRegion(point.x, point.y); }
    int GetRgnBox(LPRECT lpRect) const;
    virtual ~CRgn() {}
  };

//==================================================================================
// CDC and its derived classes
//==================================================================================

// 4.07: m_hDC +4, m_hAttribDC +8, m_bPrinting +0xc (sizeof 0x10). The
// virtual functions are in MFC 4.2's order (SetTextColor is slot 14,
// TextOut 25, DrawText 28: the app calls them through the vtable).
class CDC : public CObject
  {
  public:
    HDC m_hDC;         // +0x04 the output DC
    HDC m_hAttribDC;   // +0x08 the attribute DC (the same as m_hDC on screen)
    BOOL m_bPrinting;  // +0x0c

    HDC GetSafeHdc() const { return this == NULL ? NULL : m_hDC; }
    CWnd *GetWindow() const;
    static CDC *PASCAL FromHandle(HDC hDC);  // 4.07 lib: 0x444640 (temporary object if not attached)
    static void PASCAL DeleteTempMap();
    BOOL Attach(HDC hDC);                    // 4.07 lib: 0x444656
    HDC Detach();
    virtual void SetAttribDC(HDC hDC);
    virtual void SetOutputDC(HDC hDC);
    virtual void ReleaseAttribDC();
    virtual void ReleaseOutputDC();
    BOOL IsPrinting() const { return m_bPrinting; }

    CDC();                                   // 4.07 lib: 0x44458c
    virtual ~CDC();                          // 4.07 lib: 0x4446be (DeleteDC(Detach()) if m_hDC)
    BOOL CreateDC(LPCTSTR lpszDriverName, LPCTSTR lpszDeviceName, LPCTSTR lpszOutput, const void *lpInitData)
      { return Attach(::CreateDC(lpszDriverName, lpszDeviceName, lpszOutput, lpInitData)); }
    BOOL CreateCompatibleDC(CDC *pDC) { return Attach(::CreateCompatibleDC(pDC->GetSafeHdc())); }
    BOOL DeleteDC();

    // Device-context functions
    virtual int SaveDC();
    virtual BOOL RestoreDC(int nSavedDC);
    int GetDeviceCaps(int nIndex) const { return ::GetDeviceCaps(m_hAttribDC, nIndex); }

    // Type-safe selection helpers
    virtual CGdiObject *SelectStockObject(int nIndex);
    CPen *SelectObject(CPen *pPen) { return (CPen*)SelectGdiObject(m_hDC, pPen->GetSafeHandle()); }
    CBrush *SelectObject(CBrush *pBrush) { return (CBrush*)SelectGdiObject(m_hDC, pBrush->GetSafeHandle()); }
    virtual CFont *SelectObject(CFont *pFont);
    CBitmap *SelectObject(CBitmap *pBitmap) { return (CBitmap*)SelectGdiObject(m_hDC, pBitmap->GetSafeHandle()); }
    int SelectObject(CRgn *pRgn);
    CGdiObject *SelectObject(CGdiObject *pObject) { return SelectGdiObject(m_hDC, pObject->GetSafeHandle()); }
    HGDIOBJ SelectObject(HGDIOBJ hObject) { return ::SelectObject(m_hDC, hObject); }
    static CGdiObject *PASCAL SelectGdiObject(HDC hDC, HGDIOBJ h); // 4.07 lib: 0x444791
    CPen *GetCurrentPen() const;
    CBrush *GetCurrentBrush() const;
    CPalette *GetCurrentPalette() const;
    CFont *GetCurrentFont() const;
    CBitmap *GetCurrentBitmap() const;

    // Color and color palette functions
    COLORREF GetNearestColor(COLORREF crColor) const { return crColor; }
    CPalette *SelectPalette(CPalette *pPalette, BOOL bForceBackground); // 4.07 lib: 0x444840
    UINT RealizePalette() { return ::RealizePalette(m_hDC); }

    // Drawing-attribute functions
    COLORREF GetBkColor() const { return ::GetBkColor(m_hAttribDC); }
    int GetBkMode() const { return ::GetBkMode(m_hAttribDC); }
    COLORREF GetTextColor() const { return ::GetTextColor(m_hAttribDC); }
    virtual COLORREF SetBkColor(COLORREF crColor);
    int SetBkMode(int nBkMode);              // 4.07 lib: 0x44489a (m_hDC and m_hAttribDC)
    int SetROP2(int nDrawMode);
    int SetStretchBltMode(int nStretchMode);
    virtual COLORREF SetTextColor(COLORREF crColor);
    UINT SetTextAlign(UINT nFlags);

    // Mapping functions (MM_TEXT only)
    int GetMapMode() const { return MM_TEXT; }
    CPoint GetViewportOrg() const;
    virtual int SetMapMode(int nMapMode);
    virtual CPoint SetViewportOrg(int x, int y);
    CPoint SetViewportOrg(POINT point) { return SetViewportOrg(point.x, point.y); }
    virtual CPoint OffsetViewportOrg(int nWidth, int nHeight);
    virtual CSize SetViewportExt(int cx, int cy);
    virtual CSize ScaleViewportExt(int xNum, int xDenom, int yNum, int yDenom);
    virtual CSize SetWindowExt(int cx, int cy);
    virtual CSize ScaleWindowExt(int xNum, int xDenom, int yNum, int yDenom);
    CPoint SetWindowOrg(int x, int y);
    void DPtoLP(LPPOINT, int = 1) const {}
    void DPtoLP(LPRECT) const {}
    void LPtoDP(LPPOINT, int = 1) const {}
    void LPtoDP(LPRECT) const {}

    // Clipping functions
    virtual int GetClipBox(LPRECT lpRect) const;
    BOOL PtVisible(int x, int y) const { return ::PtVisible(m_hDC, x, y); }
    BOOL PtVisible(POINT point) const { return ::PtVisible(m_hDC, point.x, point.y); }
    virtual BOOL RectVisible(LPCRECT lpRect) const;
    int SelectClipRgn(CRgn *pRgn);
    int ExcludeClipRect(int x1, int y1, int x2, int y2);
    int ExcludeClipRect(LPCRECT lpRect) { return ExcludeClipRect(lpRect->left, lpRect->top, lpRect->right, lpRect->bottom); }
    int IntersectClipRect(int x1, int y1, int x2, int y2);
    int IntersectClipRect(LPCRECT lpRect) { return IntersectClipRect(lpRect->left, lpRect->top, lpRect->right, lpRect->bottom); }

    // Line-output functions
    CPoint GetCurrentPosition() const;
    CPoint MoveTo(int x, int y);
    CPoint MoveTo(POINT point) { return MoveTo(point.x, point.y); }
    BOOL LineTo(int x, int y);
    BOOL LineTo(POINT point) { return LineTo(point.x, point.y); }
    BOOL Polyline(LPPOINT lpPoints, int nCount) { return ::Polyline(m_hDC, lpPoints, nCount); }

    // Simple drawing functions
    void FillRect(LPCRECT lpRect, CBrush *pBrush) { ::FillRect(m_hDC, lpRect, (HBRUSH)pBrush->GetSafeHandle()); }
    void FrameRect(LPCRECT lpRect, CBrush *pBrush) { ::FrameRect(m_hDC, lpRect, (HBRUSH)pBrush->GetSafeHandle()); }
    void InvertRect(LPCRECT lpRect) { ::InvertRect(m_hDC, lpRect); }
    BOOL DrawIcon(int x, int y, HICON hIcon) { return ::DrawIcon(m_hDC, x, y, hIcon); }
    BOOL DrawIcon(POINT point, HICON hIcon) { return ::DrawIcon(m_hDC, point.x, point.y, hIcon); }
    void DrawFocusRect(LPCRECT lpRect) { ::DrawFocusRect(m_hDC, lpRect); }
    BOOL DrawEdge(LPRECT lpRect, UINT nEdge, UINT nFlags) { return ::DrawEdge(m_hDC, lpRect, nEdge, nFlags); }
    BOOL DrawFrameControl(LPRECT lpRect, UINT nType, UINT nState) { return ::DrawFrameControl(m_hDC, lpRect, nType, nState); }
    void FillSolidRect(LPCRECT lpRect, COLORREF clr); // 4.07 lib: 0x4473f3
    void FillSolidRect(int x, int y, int cx, int cy, COLORREF clr);
    void Draw3dRect(LPCRECT lpRect, COLORREF clrTopLeft, COLORREF clrBottomRight);
    void Draw3dRect(int x, int y, int cx, int cy, COLORREF clrTopLeft, COLORREF clrBottomRight);

    // Ellipse and polygon functions
    BOOL Ellipse(int x1, int y1, int x2, int y2) { return ::Ellipse(m_hDC, x1, y1, x2, y2); }
    BOOL Ellipse(LPCRECT lpRect) { return ::Ellipse(m_hDC, lpRect->left, lpRect->top, lpRect->right, lpRect->bottom); }
    BOOL Polygon(LPPOINT lpPoints, int nCount) { return ::Polygon(m_hDC, lpPoints, nCount); }
    BOOL Rectangle(int x1, int y1, int x2, int y2) { return ::Rectangle(m_hDC, x1, y1, x2, y2); }
    BOOL Rectangle(LPCRECT lpRect) { return ::Rectangle(m_hDC, lpRect->left, lpRect->top, lpRect->right, lpRect->bottom); }

    // Bitmap functions
    BOOL PatBlt(int x, int y, int nWidth, int nHeight, DWORD dwRop) { return ::PatBlt(m_hDC, x, y, nWidth, nHeight, dwRop); }
    BOOL BitBlt(int x, int y, int nWidth, int nHeight, CDC *pSrcDC, int xSrc, int ySrc, DWORD dwRop)
      { return ::BitBlt(m_hDC, x, y, nWidth, nHeight, pSrcDC->GetSafeHdc(), xSrc, ySrc, dwRop); }
    BOOL StretchBlt(int x, int y, int nWidth, int nHeight, CDC *pSrcDC, int xSrc, int ySrc, int nSrcWidth, int nSrcHeight, DWORD dwRop)
      { return ::StretchBlt(m_hDC, x, y, nWidth, nHeight, pSrcDC->GetSafeHdc(), xSrc, ySrc, nSrcWidth, nSrcHeight, dwRop); }
    COLORREF GetPixel(int x, int y) const { return ::GetPixel(m_hDC, x, y); }
    COLORREF GetPixel(POINT point) const { return ::GetPixel(m_hDC, point.x, point.y); }
    COLORREF SetPixel(int x, int y, COLORREF crColor) { return ::SetPixel(m_hDC, x, y, crColor); }
    COLORREF SetPixel(POINT point, COLORREF crColor) { return ::SetPixel(m_hDC, point.x, point.y, crColor); }

    // Text functions
    virtual BOOL TextOut(int x, int y, LPCTSTR lpszString, int nCount);
    BOOL TextOut(int x, int y, const CString &str) { return TextOut(x, y, (LPCTSTR)str, str.GetLength()); }
    virtual BOOL ExtTextOut(int x, int y, UINT nOptions, LPCRECT lpRect, LPCTSTR lpszString, UINT nCount, LPINT lpDxWidths);
    BOOL ExtTextOut(int x, int y, UINT nOptions, LPCRECT lpRect, const CString &str, LPINT lpDxWidths)
      { return ExtTextOut(x, y, nOptions, lpRect, (LPCTSTR)str, str.GetLength(), lpDxWidths); }
    virtual CSize TabbedTextOut(int x, int y, LPCTSTR lpszString, int nCount, int nTabPositions, LPINT lpnTabStopPositions, int nTabOrigin);
    virtual int DrawText(LPCTSTR lpszString, int nCount, LPRECT lpRect, UINT nFormat);
    int DrawText(const CString &str, LPRECT lpRect, UINT nFormat) { return DrawText((LPCTSTR)str, str.GetLength(), lpRect, nFormat); }
    CSize GetTextExtent(LPCTSTR lpszString, int nCount) const
      { SIZE size; ::GetTextExtentPoint32(m_hAttribDC, lpszString, nCount, &size); return size; }
    CSize GetTextExtent(const CString &str) const { return GetTextExtent((LPCTSTR)str, str.GetLength()); }
    CSize GetOutputTextExtent(LPCTSTR lpszString, int nCount) const
      { SIZE size; ::GetTextExtentPoint32(m_hDC, lpszString, nCount, &size); return size; }
    CSize GetOutputTextExtent(const CString &str) const { return GetOutputTextExtent((LPCTSTR)str, str.GetLength()); }
    virtual BOOL GrayString(CBrush *pBrush, BOOL (CALLBACK *lpfnOutput)(HDC, LPARAM, int), LPARAM lpData, int nCount, int x, int y, int nWidth, int nHeight);
    UINT GetTextAlign() const;
    int GetTextFace(int nCount, LPTSTR lpszFacename) const { return ::GetTextFace(m_hAttribDC, nCount, lpszFacename); }
    int GetTextFace(CString &rString) const;
    BOOL GetTextMetrics(LPTEXTMETRIC lpMetrics) const { return ::GetTextMetrics(m_hAttribDC, lpMetrics); }
    BOOL GetOutputTextMetrics(LPTEXTMETRIC lpMetrics) const { return ::GetTextMetrics(m_hDC, lpMetrics); }
  };

class CClientDC : public CDC
  {
  public:
    CClientDC(CWnd *pWnd);
    virtual ~CClientDC();
  protected:
    HWND m_hWnd;
  };

class CWindowDC : public CDC
  {
  public:
    CWindowDC(CWnd *pWnd);
    virtual ~CWindowDC();
  protected:
    HWND m_hWnd;
  };

// 4.07: m_hWnd +0x10, m_ps +0x14 (sizeof 0x54)
class CPaintDC : public CDC
  {
  public:
    CPaintDC(CWnd *pWnd);   // 4.07 lib: 0x444c7c (BeginPaint)
    virtual ~CPaintDC();    // 4.07 lib: 0x444cee (EndPaint, Detach)
  protected:
    HWND m_hWnd;            // +0x10
  public:
    PAINTSTRUCT m_ps;       // +0x14
  };

//==================================================================================
// CMenu
//==================================================================================

// 4.07: m_hMenu +4 (sizeof 8). The app has out-of-line copies of ~CMenu
// (0x407932), its scalar deleting destructor (0x407916) and LoadMenu(UINT)
// (0x407965).
class CMenu : public CObject
  {
  public:
    CMenu() { m_hMenu = NULL; }
    BOOL CreateMenu() { return Attach(::CreateMenu()); }
    BOOL CreatePopupMenu() { return Attach(::CreatePopupMenu()); }
    BOOL LoadMenu(LPCTSTR lpszResourceName);
    BOOL LoadMenu(UINT nIDResource) { return LoadMenu(MAKEINTRESOURCE(nIDResource)); }
    BOOL LoadMenuIndirect(const void *lpMenuTemplate) { return Attach(::LoadMenuIndirect(lpMenuTemplate)); }
    BOOL DestroyMenu();                       // 4.07 lib: 0x443a46
    HMENU m_hMenu;                            // +0x04
    HMENU GetSafeHmenu() const { return this == NULL ? NULL : m_hMenu; }
    operator HMENU() const { return this == NULL ? NULL : m_hMenu; }
    static CMenu *PASCAL FromHandle(HMENU hMenu); // 4.07 lib: 0x4439bd
    static void PASCAL DeleteTempMap();
    BOOL Attach(HMENU hMenu);                 // 4.07 lib: 0x4439ef
    HMENU Detach();
    BOOL DeleteMenu(UINT nPosition, UINT nFlags) { return ::DeleteMenu(m_hMenu, nPosition, nFlags); }
    BOOL TrackPopupMenu(UINT nFlags, int x, int y, CWnd *pWnd, LPCRECT lpRect = 0); // 4.07 lib: 0x440218
    BOOL operator==(const CMenu &menu) const { return m_hMenu == menu.m_hMenu; }
    BOOL operator!=(const CMenu &menu) const { return m_hMenu != menu.m_hMenu; }
    BOOL AppendMenu(UINT nFlags, UINT_PTR nIDNewItem = 0, LPCTSTR lpszNewItem = NULL)
      { return ::AppendMenu(m_hMenu, nFlags, nIDNewItem, lpszNewItem); }
    UINT CheckMenuItem(UINT nIDCheckItem, UINT nCheck) { return (UINT)::CheckMenuItem(m_hMenu, nIDCheckItem, nCheck); }
    UINT EnableMenuItem(UINT nIDEnableItem, UINT nEnable) { return ::EnableMenuItem(m_hMenu, nIDEnableItem, nEnable); }
    UINT GetMenuItemCount() const { return ::GetMenuItemCount(m_hMenu); }
    UINT GetMenuItemID(int nPos) const { return ::GetMenuItemID(m_hMenu, nPos); }
    UINT GetMenuState(UINT nID, UINT nFlags) const { return ::GetMenuState(m_hMenu, nID, nFlags); }
    int GetMenuString(UINT nIDItem, LPTSTR lpString, int nMaxCount, UINT nFlags) const
      { return ::GetMenuString(m_hMenu, nIDItem, lpString, nMaxCount, nFlags); }
    int GetMenuString(UINT nIDItem, CString &rString, UINT nFlags) const;
    CMenu *GetSubMenu(int nPos) const { return CMenu::FromHandle(::GetSubMenu(m_hMenu, nPos)); }
    BOOL InsertMenu(UINT nPosition, UINT nFlags, UINT_PTR nIDNewItem = 0, LPCTSTR lpszNewItem = NULL)
      { return ::InsertMenu(m_hMenu, nPosition, nFlags, nIDNewItem, lpszNewItem); }
    BOOL ModifyMenu(UINT nPosition, UINT nFlags, UINT_PTR nIDNewItem = 0, LPCTSTR lpszNewItem = NULL)
      { return ::ModifyMenu(m_hMenu, nPosition, nFlags, nIDNewItem, lpszNewItem); }
    BOOL RemoveMenu(UINT nPosition, UINT nFlags) { return ::RemoveMenu(m_hMenu, nPosition, nFlags); }
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
    virtual ~CMenu();
  };

//==================================================================================
// Message maps
//==================================================================================

// MFC 4.2's signature numbers (afxmsg_.h)
enum AfxSig
  {
  AfxSig_end = 0,     // [marks end of message map]
  AfxSig_bD,          // 1  BOOL (CDC*)
  AfxSig_bb,          // 2  BOOL (BOOL)
  AfxSig_bWww,        // 3  BOOL (CWnd*, UINT, UINT)
  AfxSig_hDWw,        // 4  HBRUSH (CDC*, CWnd*, UINT)
  AfxSig_hDw,         // 5  HBRUSH (CDC*, UINT)
  AfxSig_iwWw,        // 6  int (UINT, CWnd*, UINT)
  AfxSig_iww,         // 7  int (UINT, UINT)
  AfxSig_iWww,        // 8  int (CWnd*, UINT, UINT)
  AfxSig_is,          // 9  int (LPTSTR) [LPCREATESTRUCT]
  AfxSig_lwl,         // 10 LRESULT (WPARAM, LPARAM)
  AfxSig_lwwM,        // 11 LRESULT (UINT, UINT, CMenu*)
  AfxSig_vv,          // 12 void (void)
  AfxSig_vw,          // 13 void (UINT)
  AfxSig_vww,         // 14 void (UINT, UINT)
  AfxSig_vvii,        // 15 void (int, int)
  AfxSig_vwww,        // 16 void (UINT, UINT, UINT)
  AfxSig_vwii,        // 17 void (UINT, int, int)
  AfxSig_vwl,         // 18 void (UINT, LPARAM)
  AfxSig_vbWW,        // 19 void (BOOL, CWnd*, CWnd*)
  AfxSig_vD,          // 20 void (CDC*)
  AfxSig_vM,          // 21 void (CMenu*)
  AfxSig_vMwb,        // 22 void (CMenu*, UINT, BOOL)
  AfxSig_vW,          // 23 void (CWnd*)
  AfxSig_vWww,        // 24 void (CWnd*, UINT, UINT)
  AfxSig_vWp,         // 25 void (CWnd*, CPoint)
  AfxSig_vWh,         // 26 void (CWnd*, HANDLE)
  AfxSig_vwW,         // 27 void (UINT, CWnd*)
  AfxSig_vwWb,        // 28 void (UINT, CWnd*, BOOL)
  AfxSig_vwwW,        // 29 void (UINT, UINT, CWnd*)
  AfxSig_vwwx,        // 30 void (UINT, UINT)
  AfxSig_vs,          // 31 void (LPTSTR) [reflected WM_DRAWITEM/WM_MEASUREITEM structs]
  AfxSig_vOWNER,      // 32 void (int, LPTSTR), force return TRUE
  AfxSig_iis,         // 33 int (int, LPTSTR)
  AfxSig_wp,          // 34 UINT (CPoint)
  AfxSig_wv,          // 35 UINT (void)
  AfxSig_vPOS,        // 36 void (WINDOWPOS*)
  AfxSig_vCALC,       // 37 void (BOOL, NCCALCSIZE_PARAMS*)
  AfxSig_vNMHDRpl,    // 38 void (NMHDR*, LRESULT*)
  AfxSig_bNMHDRpl,    // 39 BOOL (NMHDR*, LRESULT*)
  AfxSig_vwNMHDRpl,   // 40 void (UINT, NMHDR*, LRESULT*)
  AfxSig_bwNMHDRpl,   // 41 BOOL (UINT, NMHDR*, LRESULT*)
  AfxSig_bHELPINFO,   // 42 BOOL (HELPINFO*)
  AfxSig_vwSIZING,    // 43 void (UINT, LPRECT) -- return TRUE
  AfxSig_cmdui,       // 44 void (CCmdUI*)
  AfxSig_cmduiw,      // 45 void (CCmdUI*, UINT)
  AfxSig_vpv,         // 46 void (void*)
  AfxSig_bpv,         // 47 BOOL (void*)
  AfxSig_vwwh,        // 48 void (UINT, UINT, HANDLE)
  AfxSig_vwp,         // 49 void (UINT, CPoint)
  // Aliases (based on the implementation)
  AfxSig_bw = AfxSig_bb,     // BOOL (UINT)
  AfxSig_bh = AfxSig_bb,     // BOOL (HANDLE)
  AfxSig_iw = AfxSig_bb,     // int (UINT)
  AfxSig_ww = AfxSig_bb,     // UINT (UINT)
  AfxSig_bv = AfxSig_wv,     // BOOL (void)
  AfxSig_hv = AfxSig_wv,     // HANDLE (void)
  AfxSig_vb = AfxSig_vw,     // void (BOOL)
  AfxSig_vbh = AfxSig_vww,   // void (BOOL, HTASK)
  AfxSig_vbw = AfxSig_vww,   // void (BOOL, UINT)
  AfxSig_vhh = AfxSig_vww,   // void (HDC, HDC)
  AfxSig_vh = AfxSig_vw,     // void (HANDLE)
  AfxSig_viSS = AfxSig_vwl,  // void (int, STYLESTRUCT*)
  AfxSig_bwl = AfxSig_lwl,
  AfxSig_vwMOVING = AfxSig_vwSIZING
  };

// Command notification codes (CCmdTarget::OnCmdMsg)
#define CN_COMMAND           0
#define CN_UPDATE_COMMAND_UI ((UINT)(-1))
#define CN_EVENT             ((UINT)(-2))

// Messages reflected back to the control that sent them
#define WM_REFLECT_BASE 0xBC00

class CCmdTarget;
typedef void (AFX_MSG_CALL CCmdTarget::*AFX_PMSG)(void);
typedef void (AFX_MSG_CALL CWnd::*AFX_PMSGW)(void);

struct AFX_MSGMAP_ENTRY
  {
  UINT nMessage;  // windows message
  UINT nCode;     // control code or WM_NOTIFY code
  UINT nID;       // control ID (or 0 for windows messages)
  UINT nLastID;   // used for entries specifying a range of control id's
  UINT_PTR nSig;  // signature type (action) or pointer to message #
  AFX_PMSG pfn;   // routine to call (or special value)
  };

// Port: pfnGetBaseMap instead of 4.2's pBaseMap pointer (see the file comment)
struct AFX_MSGMAP
  {
  const AFX_MSGMAP *(PASCAL *pfnGetBaseMap)();
  const AFX_MSGMAP_ENTRY *lpEntries;
  };

#define DECLARE_MESSAGE_MAP() \
  protected: \
    static const AFX_MSGMAP *PASCAL GetThisMessageMap(); \
    virtual const AFX_MSGMAP *GetMessageMap() const;

#define BEGIN_MESSAGE_MAP(theClass, baseClass) \
  const AFX_MSGMAP *theClass::GetMessageMap() const \
    { return GetThisMessageMap(); } \
  const AFX_MSGMAP *PASCAL theClass::GetThisMessageMap() \
    { \
    typedef theClass ThisClass; \
    typedef baseClass TheBaseClass; \
    (void)sizeof(ThisClass); /* an empty map does not use it */ \
    static const AFX_MSGMAP_ENTRY _messageEntries[] = \
      {

#define END_MESSAGE_MAP() \
      { 0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0 } \
      }; \
    static const AFX_MSGMAP messageMap = { &TheBaseClass::GetThisMessageMap, &_messageEntries[0] }; \
    return &messageMap; \
    }

// Helpers for the entries: member function pointer casts as in MFC
#define AFX_MSG_FN(sig, fn) (AFX_PMSG)(AFX_PMSGW)(static_cast<sig>(fn))

// Commands and control notifications (WM_COMMAND)
#define ON_COMMAND(id, memberFxn) \
  { WM_COMMAND, CN_COMMAND, (WORD)id, (WORD)id, AfxSig_vv, (AFX_PMSG)(static_cast<void (AFX_MSG_CALL CCmdTarget::*)(void)>(&ThisClass::memberFxn)) },
#define ON_COMMAND_RANGE(id, idLast, memberFxn) \
  { WM_COMMAND, CN_COMMAND, (WORD)id, (WORD)idLast, AfxSig_vw, \
    (AFX_PMSG)(void (AFX_MSG_CALL CCmdTarget::*)(UINT))(&ThisClass::memberFxn) },
#define ON_COMMAND_EX(id, memberFxn) \
  { WM_COMMAND, CN_COMMAND, (WORD)id, (WORD)id, AfxSig_bw, \
    (AFX_PMSG)(BOOL (AFX_MSG_CALL CCmdTarget::*)(UINT))(&ThisClass::memberFxn) },
#define ON_CONTROL(wNotifyCode, id, memberFxn) \
  { WM_COMMAND, (WORD)wNotifyCode, (WORD)id, (WORD)id, AfxSig_vv, (AFX_PMSG)(static_cast<void (AFX_MSG_CALL CCmdTarget::*)(void)>(&ThisClass::memberFxn)) },
#define ON_CONTROL_RANGE(wNotifyCode, id, idLast, memberFxn) \
  { WM_COMMAND, (WORD)wNotifyCode, (WORD)id, (WORD)idLast, AfxSig_vw, \
    (AFX_PMSG)(void (AFX_MSG_CALL CCmdTarget::*)(UINT))(&ThisClass::memberFxn) },
#define ON_CONTROL_REFLECT(wNotifyCode, memberFxn) \
  { WM_COMMAND+WM_REFLECT_BASE, (WORD)wNotifyCode, 0, 0, AfxSig_vv, (AFX_PMSG)(static_cast<void (AFX_MSG_CALL CCmdTarget::*)(void)>(&ThisClass::memberFxn)) },

// WM_NOTIFY
#define ON_NOTIFY(wNotifyCode, id, memberFxn) \
  { WM_NOTIFY, (WORD)(int)wNotifyCode, (WORD)id, (WORD)id, AfxSig_vNMHDRpl, \
    (AFX_PMSG)(void (AFX_MSG_CALL CCmdTarget::*)(NMHDR*, LRESULT*))(&ThisClass::memberFxn) },
#define ON_NOTIFY_RANGE(wNotifyCode, id, idLast, memberFxn) \
  { WM_NOTIFY, (WORD)(int)wNotifyCode, (WORD)id, (WORD)idLast, AfxSig_vwNMHDRpl, \
    (AFX_PMSG)(void (AFX_MSG_CALL CCmdTarget::*)(UINT, NMHDR*, LRESULT*))(&ThisClass::memberFxn) },
#define ON_NOTIFY_EX(wNotifyCode, id, memberFxn) \
  { WM_NOTIFY, (WORD)(int)wNotifyCode, (WORD)id, (WORD)id, AfxSig_bwNMHDRpl, \
    (AFX_PMSG)(BOOL (AFX_MSG_CALL CCmdTarget::*)(UINT, NMHDR*, LRESULT*))(&ThisClass::memberFxn) },
#define ON_NOTIFY_REFLECT(wNotifyCode, memberFxn) \
  { WM_NOTIFY+WM_REFLECT_BASE, (WORD)(int)wNotifyCode, 0, 0, AfxSig_vNMHDRpl, \
    (AFX_PMSG)(void (AFX_MSG_CALL CCmdTarget::*)(NMHDR*, LRESULT*))(&ThisClass::memberFxn) },

// User messages
#define ON_MESSAGE(message, memberFxn) \
  { message, 0, 0, 0, AfxSig_lwl, \
    (AFX_PMSG)(AFX_PMSGW)(LRESULT (AFX_MSG_CALL CWnd::*)(WPARAM, LPARAM))(&ThisClass::memberFxn) },

// Button, edit, list box and combo box notifications
#define ON_BN_CLICKED(id, memberFxn)       ON_CONTROL(BN_CLICKED, id, memberFxn)
#define ON_BN_DOUBLECLICKED(id, memberFxn) ON_CONTROL(BN_DOUBLECLICKED, id, memberFxn)
#define ON_BN_SETFOCUS(id, memberFxn)      ON_CONTROL(BN_SETFOCUS, id, memberFxn)
#define ON_BN_KILLFOCUS(id, memberFxn)     ON_CONTROL(BN_KILLFOCUS, id, memberFxn)
#define ON_EN_SETFOCUS(id, memberFxn)      ON_CONTROL(EN_SETFOCUS, id, memberFxn)
#define ON_EN_KILLFOCUS(id, memberFxn)     ON_CONTROL(EN_KILLFOCUS, id, memberFxn)
#define ON_EN_CHANGE(id, memberFxn)        ON_CONTROL(EN_CHANGE, id, memberFxn)
#define ON_EN_UPDATE(id, memberFxn)        ON_CONTROL(EN_UPDATE, id, memberFxn)
#define ON_EN_MAXTEXT(id, memberFxn)       ON_CONTROL(EN_MAXTEXT, id, memberFxn)
#define ON_LBN_SELCHANGE(id, memberFxn)    ON_CONTROL(LBN_SELCHANGE, id, memberFxn)
#define ON_LBN_DBLCLK(id, memberFxn)       ON_CONTROL(LBN_DBLCLK, id, memberFxn)
#define ON_LBN_SETFOCUS(id, memberFxn)     ON_CONTROL(LBN_SETFOCUS, id, memberFxn)
#define ON_LBN_KILLFOCUS(id, memberFxn)    ON_CONTROL(LBN_KILLFOCUS, id, memberFxn)
#define ON_CBN_SELCHANGE(id, memberFxn)    ON_CONTROL(CBN_SELCHANGE, id, memberFxn)
#define ON_CBN_DBLCLK(id, memberFxn)       ON_CONTROL(CBN_DBLCLK, id, memberFxn)
#define ON_CBN_SETFOCUS(id, memberFxn)     ON_CONTROL(CBN_SETFOCUS, id, memberFxn)
#define ON_CBN_KILLFOCUS(id, memberFxn)    ON_CONTROL(CBN_KILLFOCUS, id, memberFxn)
#define ON_CBN_EDITCHANGE(id, memberFxn)   ON_CONTROL(CBN_EDITCHANGE, id, memberFxn)
#define ON_CBN_DROPDOWN(id, memberFxn)     ON_CONTROL(CBN_DROPDOWN, id, memberFxn)
#define ON_CBN_CLOSEUP(id, memberFxn)      ON_CONTROL(CBN_CLOSEUP, id, memberFxn)
#define ON_CBN_SELENDOK(id, memberFxn)     ON_CONTROL(CBN_SELENDOK, id, memberFxn)
#define ON_STN_CLICKED(id, memberFxn)      ON_CONTROL(STN_CLICKED, id, memberFxn)

// Windows messages (the handler name is fixed, as in MFC)
#define ON_WM_CREATE() \
  { WM_CREATE, 0, 0, 0, AfxSig_is, AFX_MSG_FN(int (AFX_MSG_CALL CWnd::*)(LPCREATESTRUCT), &ThisClass::OnCreate) },
#define ON_WM_DESTROY() \
  { WM_DESTROY, 0, 0, 0, AfxSig_vv, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(void), &ThisClass::OnDestroy) },
#define ON_WM_NCCREATE() \
  { WM_NCCREATE, 0, 0, 0, AfxSig_is, AFX_MSG_FN(BOOL (AFX_MSG_CALL CWnd::*)(LPCREATESTRUCT), &ThisClass::OnNcCreate) },
#define ON_WM_NCDESTROY() \
  { WM_NCDESTROY, 0, 0, 0, AfxSig_vv, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(void), &ThisClass::OnNcDestroy) },
#define ON_WM_MOVE() \
  { WM_MOVE, 0, 0, 0, AfxSig_vvii, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(int, int), &ThisClass::OnMove) },
#define ON_WM_SIZE() \
  { WM_SIZE, 0, 0, 0, AfxSig_vwii, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, int, int), &ThisClass::OnSize) },
#define ON_WM_ACTIVATE() \
  { WM_ACTIVATE, 0, 0, 0, AfxSig_vwWb, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CWnd*, BOOL), &ThisClass::OnActivate) },
#define ON_WM_SETFOCUS() \
  { WM_SETFOCUS, 0, 0, 0, AfxSig_vW, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(CWnd*), &ThisClass::OnSetFocus) },
#define ON_WM_KILLFOCUS() \
  { WM_KILLFOCUS, 0, 0, 0, AfxSig_vW, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(CWnd*), &ThisClass::OnKillFocus) },
#define ON_WM_ENABLE() \
  { WM_ENABLE, 0, 0, 0, AfxSig_vb, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(BOOL), &ThisClass::OnEnable) },
#define ON_WM_PAINT() \
  { WM_PAINT, 0, 0, 0, AfxSig_vv, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(void), &ThisClass::OnPaint) },
#define ON_WM_CLOSE() \
  { WM_CLOSE, 0, 0, 0, AfxSig_vv, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(void), &ThisClass::OnClose) },
#define ON_WM_ERASEBKGND() \
  { WM_ERASEBKGND, 0, 0, 0, AfxSig_bD, AFX_MSG_FN(BOOL (AFX_MSG_CALL CWnd::*)(CDC*), &ThisClass::OnEraseBkgnd) },
#define ON_WM_SYSCOLORCHANGE() \
  { WM_SYSCOLORCHANGE, 0, 0, 0, AfxSig_vv, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(void), &ThisClass::OnSysColorChange) },
#define ON_WM_SHOWWINDOW() \
  { WM_SHOWWINDOW, 0, 0, 0, AfxSig_vbw, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(BOOL, UINT), &ThisClass::OnShowWindow) },
#define ON_WM_CTLCOLOR() \
  { WM_CTLCOLOR, 0, 0, 0, AfxSig_hDWw, AFX_MSG_FN(HBRUSH (AFX_MSG_CALL CWnd::*)(CDC*, CWnd*, UINT), &ThisClass::OnCtlColor) },
#define ON_WM_CANCELMODE() \
  { WM_CANCELMODE, 0, 0, 0, AfxSig_vv, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(void), &ThisClass::OnCancelMode) },
#define ON_WM_SETCURSOR() \
  { WM_SETCURSOR, 0, 0, 0, AfxSig_bWww, AFX_MSG_FN(BOOL (AFX_MSG_CALL CWnd::*)(CWnd*, UINT, UINT), &ThisClass::OnSetCursor) },
#define ON_WM_MOUSEACTIVATE() \
  { WM_MOUSEACTIVATE, 0, 0, 0, AfxSig_iWww, AFX_MSG_FN(int (AFX_MSG_CALL CWnd::*)(CWnd*, UINT, UINT), &ThisClass::OnMouseActivate) },
#define ON_WM_DRAWITEM() \
  { WM_DRAWITEM, 0, 0, 0, AfxSig_vOWNER, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(int, LPDRAWITEMSTRUCT), &ThisClass::OnDrawItem) },
#define ON_WM_MEASUREITEM() \
  { WM_MEASUREITEM, 0, 0, 0, AfxSig_vOWNER, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(int, LPMEASUREITEMSTRUCT), &ThisClass::OnMeasureItem) },
#define ON_WM_DELETEITEM() \
  { WM_DELETEITEM, 0, 0, 0, AfxSig_vOWNER, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(int, LPDELETEITEMSTRUCT), &ThisClass::OnDeleteItem) },
#define ON_WM_COMPAREITEM() \
  { WM_COMPAREITEM, 0, 0, 0, AfxSig_iis, AFX_MSG_FN(int (AFX_MSG_CALL CWnd::*)(int, LPCOMPAREITEMSTRUCT), &ThisClass::OnCompareItem) },
#define ON_WM_VKEYTOITEM() \
  { WM_VKEYTOITEM, 0, 0, 0, AfxSig_iwWw, AFX_MSG_FN(int (AFX_MSG_CALL CWnd::*)(UINT, CListBox*, UINT), &ThisClass::OnVKeyToItem) },
#define ON_WM_CHARTOITEM() \
  { WM_CHARTOITEM, 0, 0, 0, AfxSig_iwWw, AFX_MSG_FN(int (AFX_MSG_CALL CWnd::*)(UINT, CListBox*, UINT), &ThisClass::OnCharToItem) },
#define ON_WM_WINDOWPOSCHANGED() \
  { WM_WINDOWPOSCHANGED, 0, 0, 0, AfxSig_vPOS, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(WINDOWPOS*), &ThisClass::OnWindowPosChanged) },
#define ON_WM_HELPINFO() \
  { WM_HELP, 0, 0, 0, AfxSig_bHELPINFO, AFX_MSG_FN(BOOL (AFX_MSG_CALL CWnd::*)(HELPINFO*), &ThisClass::OnHelpInfo) },
#define ON_WM_CONTEXTMENU() \
  { WM_CONTEXTMENU, 0, 0, 0, AfxSig_vWp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(CWnd*, CPoint), &ThisClass::OnContextMenu) },
#define ON_WM_NCHITTEST() \
  { WM_NCHITTEST, 0, 0, 0, AfxSig_wp, AFX_MSG_FN(UINT (AFX_MSG_CALL CWnd::*)(CPoint), &ThisClass::OnNcHitTest) },
#define ON_WM_NCPAINT() \
  { WM_NCPAINT, 0, 0, 0, AfxSig_vv, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(void), &ThisClass::OnNcPaint) },
#define ON_WM_NCACTIVATE() \
  { WM_NCACTIVATE, 0, 0, 0, AfxSig_bb, AFX_MSG_FN(BOOL (AFX_MSG_CALL CWnd::*)(BOOL), &ThisClass::OnNcActivate) },
#define ON_WM_GETDLGCODE() \
  { WM_GETDLGCODE, 0, 0, 0, AfxSig_wv, AFX_MSG_FN(UINT (AFX_MSG_CALL CWnd::*)(void), &ThisClass::OnGetDlgCode) },
#define ON_WM_NCMOUSEMOVE() \
  { WM_NCMOUSEMOVE, 0, 0, 0, AfxSig_vwp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CPoint), &ThisClass::OnNcMouseMove) },
#define ON_WM_NCLBUTTONDOWN() \
  { WM_NCLBUTTONDOWN, 0, 0, 0, AfxSig_vwp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CPoint), &ThisClass::OnNcLButtonDown) },
#define ON_WM_NCLBUTTONUP() \
  { WM_NCLBUTTONUP, 0, 0, 0, AfxSig_vwp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CPoint), &ThisClass::OnNcLButtonUp) },
#define ON_WM_NCLBUTTONDBLCLK() \
  { WM_NCLBUTTONDBLCLK, 0, 0, 0, AfxSig_vwp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CPoint), &ThisClass::OnNcLButtonDblClk) },
#define ON_WM_KEYDOWN() \
  { WM_KEYDOWN, 0, 0, 0, AfxSig_vwww, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, UINT, UINT), &ThisClass::OnKeyDown) },
#define ON_WM_KEYUP() \
  { WM_KEYUP, 0, 0, 0, AfxSig_vwww, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, UINT, UINT), &ThisClass::OnKeyUp) },
#define ON_WM_CHAR() \
  { WM_CHAR, 0, 0, 0, AfxSig_vwww, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, UINT, UINT), &ThisClass::OnChar) },
#define ON_WM_SYSKEYDOWN() \
  { WM_SYSKEYDOWN, 0, 0, 0, AfxSig_vwww, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, UINT, UINT), &ThisClass::OnSysKeyDown) },
#define ON_WM_SYSCHAR() \
  { WM_SYSCHAR, 0, 0, 0, AfxSig_vwww, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, UINT, UINT), &ThisClass::OnSysChar) },
#define ON_WM_SYSCOMMAND() \
  { WM_SYSCOMMAND, 0, 0, 0, AfxSig_vwl, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, LPARAM), &ThisClass::OnSysCommand) },
#define ON_WM_TIMER() \
  { WM_TIMER, 0, 0, 0, AfxSig_vw, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT), &ThisClass::OnTimer) },
#define ON_WM_HSCROLL() \
  { WM_HSCROLL, 0, 0, 0, AfxSig_vwwW, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, UINT, CScrollBar*), &ThisClass::OnHScroll) },
#define ON_WM_VSCROLL() \
  { WM_VSCROLL, 0, 0, 0, AfxSig_vwwW, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, UINT, CScrollBar*), &ThisClass::OnVScroll) },
#define ON_WM_INITMENUPOPUP() \
  { WM_INITMENUPOPUP, 0, 0, 0, AfxSig_vMwb, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(CMenu*, UINT, BOOL), &ThisClass::OnInitMenuPopup) },
#define ON_WM_MOUSEMOVE() \
  { WM_MOUSEMOVE, 0, 0, 0, AfxSig_vwp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CPoint), &ThisClass::OnMouseMove) },
#define ON_WM_LBUTTONDOWN() \
  { WM_LBUTTONDOWN, 0, 0, 0, AfxSig_vwp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CPoint), &ThisClass::OnLButtonDown) },
#define ON_WM_LBUTTONUP() \
  { WM_LBUTTONUP, 0, 0, 0, AfxSig_vwp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CPoint), &ThisClass::OnLButtonUp) },
#define ON_WM_LBUTTONDBLCLK() \
  { WM_LBUTTONDBLCLK, 0, 0, 0, AfxSig_vwp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CPoint), &ThisClass::OnLButtonDblClk) },
#define ON_WM_RBUTTONDOWN() \
  { WM_RBUTTONDOWN, 0, 0, 0, AfxSig_vwp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CPoint), &ThisClass::OnRButtonDown) },
#define ON_WM_RBUTTONUP() \
  { WM_RBUTTONUP, 0, 0, 0, AfxSig_vwp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CPoint), &ThisClass::OnRButtonUp) },
#define ON_WM_RBUTTONDBLCLK() \
  { WM_RBUTTONDBLCLK, 0, 0, 0, AfxSig_vwp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CPoint), &ThisClass::OnRButtonDblClk) },
#define ON_WM_CAPTURECHANGED() \
  { WM_CAPTURECHANGED, 0, 0, 0, AfxSig_vW, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(CWnd*), &ThisClass::OnCaptureChanged) },
#define ON_WM_QUERYNEWPALETTE() \
  { WM_QUERYNEWPALETTE, 0, 0, 0, AfxSig_bv, AFX_MSG_FN(BOOL (AFX_MSG_CALL CWnd::*)(void), &ThisClass::OnQueryNewPalette) },
#define ON_WM_PALETTECHANGED() \
  { WM_PALETTECHANGED, 0, 0, 0, AfxSig_vW, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(CWnd*), &ThisClass::OnPaletteChanged) },
#define ON_WM_PARENTNOTIFY() \
  { WM_PARENTNOTIFY, 0, 0, 0, AfxSig_vwl, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, LPARAM), &ThisClass::OnParentNotify) },

// Reflected messages (handled by the control that sent them)
#define ON_WM_CTLCOLOR_REFLECT() \
  { WM_CTLCOLOR+WM_REFLECT_BASE, 0, 0, 0, AfxSig_hDw, AFX_MSG_FN(HBRUSH (AFX_MSG_CALL CWnd::*)(CDC*, UINT), &ThisClass::CtlColor) },
#define ON_WM_DRAWITEM_REFLECT() \
  { WM_DRAWITEM+WM_REFLECT_BASE, 0, 0, 0, AfxSig_vs, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(LPDRAWITEMSTRUCT), &ThisClass::DrawItem) },
#define ON_WM_MEASUREITEM_REFLECT() \
  { WM_MEASUREITEM+WM_REFLECT_BASE, 0, 0, 0, AfxSig_vs, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(LPMEASUREITEMSTRUCT), &ThisClass::MeasureItem) },
#define ON_WM_DELETEITEM_REFLECT() \
  { WM_DELETEITEM+WM_REFLECT_BASE, 0, 0, 0, AfxSig_vs, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(LPDELETEITEMSTRUCT), &ThisClass::DeleteItem) },
#define ON_WM_COMPAREITEM_REFLECT() \
  { WM_COMPAREITEM+WM_REFLECT_BASE, 0, 0, 0, AfxSig_is, AFX_MSG_FN(int (AFX_MSG_CALL CWnd::*)(LPCOMPAREITEMSTRUCT), &ThisClass::CompareItem) },

//==================================================================================
// CCmdTarget
//==================================================================================

// 4.07: sizeof 0x1c (vptr and the OLE members m_dwRef ..., unused by the app)
class CCmdTarget : public CObject
  {
  public:
    CCmdTarget();
    virtual ~CCmdTarget();

    // Wait cursor (CWinApp::DoWaitCursor)
    void BeginWaitCursor();   // 4.07 lib: 0x4426e4
    void EndWaitCursor();     // 4.07 lib: 0x4426f9
    void RestoreWaitCursor();

    // vtable slot 5
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void *pExtra, AFX_CMDHANDLERINFO *pHandlerInfo);
    // slot 6
    virtual void OnFinalRelease();

  protected:
    long m_dwRef; // MFC 4.2: +0x04 (OLE reference count, 1)

    // slot 12
    DECLARE_MESSAGE_MAP()
  };

class CCmdUI
  {
  public:
    UINT m_nID;
    UINT m_nIndex;
    CMenu *m_pMenu;
    CMenu *m_pSubMenu;
    CWnd *m_pOther;
    BOOL m_bEnableChanged;
    BOOL m_bContinueRouting;
    UINT m_nIndexMax;
    CMenu *m_pParentMenu;
    CCmdUI();
    virtual void Enable(BOOL bOn = TRUE);
    virtual void SetCheck(int nCheck = 1);
    virtual void SetRadio(BOOL bOn = TRUE);
    virtual void SetText(LPCTSTR lpszText);
    void ContinueRouting() { m_bContinueRouting = TRUE; }
    BOOL DoUpdate(CCmdTarget *pTarget, BOOL bDisableIfNoHndler);
    virtual ~CCmdUI() {}
  };

class CWaitCursor
  {
  public:
    CWaitCursor();
    ~CWaitCursor();
    void Restore();
  };

//==================================================================================
// CWnd
//==================================================================================

class CScrollBar;
class CListBox;

// 4.07: m_hWnd +0x1c (sizeof 0x3c)
class CWnd : public CCmdTarget
  {
  public:
    // Attributes
    HWND m_hWnd;              // +0x1c must be first data member after CCmdTarget's

    operator HWND() const { return this == NULL ? NULL : m_hWnd; }
    BOOL operator==(const CWnd &wnd) const { return wnd.m_hWnd == m_hWnd; }
    BOOL operator!=(const CWnd &wnd) const { return wnd.m_hWnd != m_hWnd; }
    HWND GetSafeHwnd() const { return this == NULL ? NULL : m_hWnd; }
    DWORD GetStyle() const { return (DWORD)::GetWindowLong(m_hWnd, GWL_STYLE); }
    DWORD GetExStyle() const { return (DWORD)::GetWindowLong(m_hWnd, GWL_EXSTYLE); }
    BOOL ModifyStyle(DWORD dwRemove, DWORD dwAdd, UINT nFlags = 0);
    BOOL ModifyStyleEx(DWORD dwRemove, DWORD dwAdd, UINT nFlags = 0); // 4.07 lib: 0x4421c6
    CWnd *GetOwner() const { return m_hWndOwner != NULL ? CWnd::FromHandle(m_hWndOwner) : GetParent(); }
    void SetOwner(CWnd *pOwnerWnd) { m_hWndOwner = pOwnerWnd != NULL ? pOwnerWnd->m_hWnd : NULL; }

    // Constructors and other creation
    CWnd();                   // 4.07 lib: 0x43f334
    static CWnd *PASCAL FromHandle(HWND hWnd);          // 4.07 lib: 0x43f69f (temporary object if not attached)
    static CWnd *PASCAL FromHandlePermanent(HWND hWnd);
    static void PASCAL DeleteTempMap();
    BOOL Attach(HWND hWndNew);
    HWND Detach();
    BOOL SubclassWindow(HWND hWnd);
    BOOL SubclassDlgItem(UINT nID, CWnd *pParent);
    HWND UnsubclassWindow();

    // Window tree
    static CWnd *PASCAL GetSafeOwner(CWnd *pParent = NULL, HWND *pWndTop = NULL);
    CWnd *GetParent() const { return CWnd::FromHandle(::GetParent(m_hWnd)); }
    CWnd *SetParent(CWnd *pWndNewParent) { return CWnd::FromHandle(::SetParent(m_hWnd, pWndNewParent->GetSafeHwnd())); }
    CWnd *GetTopLevelParent() const;
    CWnd *GetTopLevelOwner() const;
    static CWnd *PASCAL WindowFromPoint(POINT point) { return CWnd::FromHandle(::WindowFromPoint(point)); }
    CWnd *ChildWindowFromPoint(POINT point) const { return CWnd::FromHandle(::ChildWindowFromPoint(m_hWnd, point)); }
    CWnd *GetWindow(UINT nCmd) const { return CWnd::FromHandle(::GetWindow(m_hWnd, nCmd)); }
    CWnd *GetNextWindow(UINT nFlag = GW_HWNDNEXT) const { return CWnd::FromHandle(::GetWindow(m_hWnd, nFlag)); }
    CWnd *GetTopWindow() const { return CWnd::FromHandle(::GetTopWindow(m_hWnd)); }
    CWnd *GetLastActivePopup() const { return CWnd::FromHandle(::GetLastActivePopup(m_hWnd)); }
    BOOL IsChild(const CWnd *pWnd) const { return ::IsChild(m_hWnd, pWnd->GetSafeHwnd()); }
    static CWnd *PASCAL GetDesktopWindow() { return CWnd::FromHandle(::GetDesktopWindow()); }

    // Window text, font, icon, menu
    void SetWindowText(LPCTSTR lpszString);                // 4.07 lib: 0x4421fa
    int GetWindowText(LPTSTR lpszStringBuf, int nMaxCount) const { return ::GetWindowText(m_hWnd, lpszStringBuf, nMaxCount); }
    void GetWindowText(CString &rString) const;            // 4.07 lib: 0x44011e
    int GetWindowTextLength() const { return ::GetWindowTextLength(m_hWnd); }
    void SetFont(CFont *pFont, BOOL bRedraw = TRUE)
      { ::SendMessage(m_hWnd, WM_SETFONT, (WPARAM)pFont->GetSafeHandle(), bRedraw); }
    CFont *GetFont() const { return CFont::FromHandle((HFONT)::SendMessage(m_hWnd, WM_GETFONT, 0, 0)); }
    HICON SetIcon(HICON hIcon, BOOL bBigIcon) { return (HICON)::SendMessage(m_hWnd, WM_SETICON, bBigIcon, (LPARAM)hIcon); }
    HICON GetIcon(BOOL bBigIcon) const { return (HICON)::SendMessage(m_hWnd, WM_GETICON, bBigIcon, 0); }
    CMenu *GetMenu() const { return CMenu::FromHandle(::GetMenu(m_hWnd)); }
    BOOL SetMenu(CMenu *pMenu) { return ::SetMenu(m_hWnd, pMenu->GetSafeHmenu()); }
    void DrawMenuBar() { ::DrawMenuBar(m_hWnd); }
    CMenu *GetSystemMenu(BOOL bRevert) const { return CMenu::FromHandle(::GetSystemMenu(m_hWnd, bRevert)); }

    // Window size and position (screen coordinates = the SDL window's pixels)
    BOOL IsIconic() const { return ::IsIconic(m_hWnd); }
    BOOL IsZoomed() const { return ::IsZoomed(m_hWnd); }
    void MoveWindow(int x, int y, int nWidth, int nHeight, BOOL bRepaint = TRUE); // 4.07 lib: 0x442286
    void MoveWindow(LPCRECT lpRect, BOOL bRepaint = TRUE)
      { MoveWindow(lpRect->left, lpRect->top, lpRect->right - lpRect->left, lpRect->bottom - lpRect->top, bRepaint); }
    BOOL SetWindowPos(const CWnd *pWndInsertAfter, int x, int y, int cx, int cy, UINT nFlags)
      { return ::SetWindowPos(m_hWnd, pWndInsertAfter->GetSafeHwnd(), x, y, cx, cy, nFlags); }
    BOOL GetWindowPlacement(WINDOWPLACEMENT *lpwndpl) const { return ::GetWindowPlacement(m_hWnd, lpwndpl); }
    void BringWindowToTop() { ::BringWindowToTop(m_hWnd); }
    void GetWindowRect(LPRECT lpRect) const { ::GetWindowRect(m_hWnd, lpRect); }
    void GetClientRect(LPRECT lpRect) const { ::GetClientRect(m_hWnd, lpRect); }
    void ClientToScreen(LPPOINT lpPoint) const { ::ClientToScreen(m_hWnd, lpPoint); }
    void ClientToScreen(LPRECT lpRect) const
      { ::ClientToScreen(m_hWnd, (LPPOINT)lpRect); ::ClientToScreen(m_hWnd, ((LPPOINT)lpRect)+1); }
    void ScreenToClient(LPPOINT lpPoint) const { ::ScreenToClient(m_hWnd, lpPoint); }
    void ScreenToClient(LPRECT lpRect) const
      { ::ScreenToClient(m_hWnd, (LPPOINT)lpRect); ::ScreenToClient(m_hWnd, ((LPPOINT)lpRect)+1); }
    void MapWindowPoints(CWnd *pwndTo, LPPOINT lpPoint, UINT nCount) const
      { ::MapWindowPoints(m_hWnd, pwndTo->GetSafeHwnd(), lpPoint, nCount); }
    void MapWindowPoints(CWnd *pwndTo, LPRECT lpRect) const
      { ::MapWindowPoints(m_hWnd, pwndTo->GetSafeHwnd(), (LPPOINT)lpRect, 2); }
    void CenterWindow(CWnd *pAlternateOwner = NULL); // 4.07 lib: 0x441a7d

    // Update and painting
    CDC *GetDC() { return CDC::FromHandle(::GetDC(m_hWnd)); }
    CDC *GetWindowDC() { return CDC::FromHandle(::GetWindowDC(m_hWnd)); }
    int ReleaseDC(CDC *pDC) { return ::ReleaseDC(m_hWnd, pDC->GetSafeHdc()); }
    CDC *BeginPaint(LPPAINTSTRUCT lpPaint) { return CDC::FromHandle(::BeginPaint(m_hWnd, lpPaint)); }
    void EndPaint(LPPAINTSTRUCT lpPaint) { ::EndPaint(m_hWnd, lpPaint); }
    void UpdateWindow() { ::UpdateWindow(m_hWnd); }
    void SetRedraw(BOOL bRedraw = TRUE) { ::SendMessage(m_hWnd, WM_SETREDRAW, bRedraw, 0); }
    BOOL GetUpdateRect(LPRECT lpRect, BOOL bErase = FALSE) { return ::GetUpdateRect(m_hWnd, lpRect, bErase); }
    void Invalidate(BOOL bErase = TRUE) { ::InvalidateRect(m_hWnd, NULL, bErase); }
    void InvalidateRect(LPCRECT lpRect, BOOL bErase = TRUE) { ::InvalidateRect(m_hWnd, lpRect, bErase); }
    void InvalidateRgn(CRgn *pRgn, BOOL bErase = TRUE) { ::InvalidateRgn(m_hWnd, (HRGN)pRgn->GetSafeHandle(), bErase); }
    void ValidateRect(LPCRECT lpRect) { ::ValidateRect(m_hWnd, lpRect); }
    BOOL ShowWindow(int nCmdShow);   // 4.07 lib: 0x442316
    BOOL IsWindowVisible() const { return ::IsWindowVisible(m_hWnd); }
    BOOL RedrawWindow(LPCRECT lpRectUpdate = NULL, CRgn *prgnUpdate = NULL, UINT flags = RDW_INVALIDATE | RDW_UPDATENOW | RDW_ERASE)
      { return ::RedrawWindow(m_hWnd, lpRectUpdate, (HRGN)prgnUpdate->GetSafeHandle(), flags); }
    BOOL LockWindowUpdate() { return ::LockWindowUpdate(m_hWnd); }
    void UnlockWindowUpdate() { ::LockWindowUpdate(NULL); }

    // Window state
    BOOL IsWindowEnabled() const;    // 4.07 lib: 0x44233d
    BOOL EnableWindow(BOOL bEnable = TRUE); // 4.07 lib: 0x442358
    static CWnd *PASCAL GetActiveWindow() { return CWnd::FromHandle(::GetActiveWindow()); }
    CWnd *SetActiveWindow() { return CWnd::FromHandle(::SetActiveWindow(m_hWnd)); }
    static CWnd *PASCAL GetForegroundWindow() { return CWnd::FromHandle(::GetForegroundWindow()); }
    BOOL SetForegroundWindow() { return ::SetForegroundWindow(m_hWnd); }
    static CWnd *PASCAL GetCapture() { return CWnd::FromHandle(::GetCapture()); }
    CWnd *SetCapture() { return CWnd::FromHandle(::SetCapture(m_hWnd)); }
    static CWnd *PASCAL GetFocus() { return CWnd::FromHandle(::GetFocus()); }
    CWnd *SetFocus();                // 4.07 lib: 0x44237f

    // Dialog-box item functions
    void CheckDlgButton(int nIDButton, UINT nCheck) { ::CheckDlgButton(m_hWnd, nIDButton, nCheck); }
    void CheckRadioButton(int nIDFirstButton, int nIDLastButton, int nIDCheckButton); // 4.07 lib: 0x44207f
    int GetCheckedRadioButton(int nIDFirstButton, int nIDLastButton); // 4.07 lib: 0x447148
    CWnd *GetDlgItem(int nID) const; // 4.07 lib: 0x4420b1
    void GetDlgItem(int nID, HWND *phWnd) const { *phWnd = ::GetDlgItem(m_hWnd, nID); }
    UINT GetDlgItemInt(int nID, BOOL *lpTrans = NULL, BOOL bSigned = TRUE) const
      { return ::GetDlgItemInt(m_hWnd, nID, lpTrans, bSigned); }
    int GetDlgItemText(int nID, LPTSTR lpStr, int nMaxCount) const { return ::GetDlgItemText(m_hWnd, nID, lpStr, nMaxCount); }
    int GetDlgItemText(int nID, CString &rString) const;
    CWnd *GetNextDlgGroupItem(CWnd *pWndCtl, BOOL bPrevious = FALSE) const
      { return CWnd::FromHandle(::GetNextDlgGroupItem(m_hWnd, pWndCtl->GetSafeHwnd(), bPrevious)); }
    CWnd *GetNextDlgTabItem(CWnd *pWndCtl, BOOL bPrevious = FALSE) const
      { return CWnd::FromHandle(::GetNextDlgTabItem(m_hWnd, pWndCtl->GetSafeHwnd(), bPrevious)); }
    UINT IsDlgButtonChecked(int nIDButton) const { return ::IsDlgButtonChecked(m_hWnd, nIDButton); }
    LRESULT SendDlgItemMessage(int nID, UINT message, WPARAM wParam = 0, LPARAM lParam = 0)
      { return ::SendDlgItemMessage(m_hWnd, nID, message, wParam, lParam); }
    void SetDlgItemInt(int nID, UINT nValue, BOOL bSigned = TRUE) { ::SetDlgItemInt(m_hWnd, nID, nValue, bSigned); }
    void SetDlgItemText(int nID, LPCTSTR lpszString) { ::SetDlgItemText(m_hWnd, nID, lpszString); }
    int GetDlgCtrlID() const;        // 4.07 lib: 0x44226b
    int SetDlgCtrlID(int nID) { return (int)::SetWindowLong(m_hWnd, GWL_ID, nID); }

    // Timers
    UINT_PTR SetTimer(UINT_PTR nIDEvent, UINT nElapse, void (CALLBACK *lpfnTimer)(HWND, UINT, UINT_PTR, DWORD))
      { return ::SetTimer(m_hWnd, nIDEvent, nElapse, lpfnTimer); }
    BOOL KillTimer(UINT_PTR nIDEvent) { return ::KillTimer(m_hWnd, nIDEvent); }

    // Messages
    LRESULT SendMessage(UINT message, WPARAM wParam = 0, LPARAM lParam = 0)
      { return ::SendMessage(m_hWnd, message, wParam, lParam); }
    BOOL PostMessage(UINT message, WPARAM wParam = 0, LPARAM lParam = 0)
      { return ::PostMessage(m_hWnd, message, wParam, lParam); }
    void SendMessageToDescendants(UINT message, WPARAM wParam = 0, LPARAM lParam = 0, BOOL bDeep = TRUE, BOOL bOnlyPerm = FALSE);
    static const MSG *PASCAL GetCurrentMessage();
    int MessageBox(LPCTSTR lpszText, LPCTSTR lpszCaption = NULL, UINT nType = MB_OK);

    // Dialog data
    BOOL UpdateData(BOOL bSaveAndValidate = TRUE); // 4.07 lib: 0x4419c4
    BOOL ExecuteDlgInit(LPCTSTR lpszResourceName);
    BOOL ExecuteDlgInit(LPVOID lpResource);

    // Message handlers that MFC's own classes and the defaults use
  protected:
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct) { return (int)Default(); }
    afx_msg BOOL OnNcCreate(LPCREATESTRUCT) { return (BOOL)Default(); }
    afx_msg void OnDestroy() { Default(); }
    afx_msg void OnNcDestroy();
    afx_msg void OnMove(int, int) { Default(); }
    afx_msg void OnSize(UINT, int, int) { Default(); }
    afx_msg void OnActivate(UINT, CWnd*, BOOL) { Default(); }
    afx_msg void OnSetFocus(CWnd*) { Default(); }
    afx_msg void OnKillFocus(CWnd*) { Default(); }
    afx_msg void OnEnable(BOOL) { Default(); }
    afx_msg void OnPaint() { Default(); }
    afx_msg void OnClose() { Default(); }
    afx_msg BOOL OnEraseBkgnd(CDC*) { return (BOOL)Default(); }
    afx_msg void OnSysColorChange();
    afx_msg void OnShowWindow(BOOL, UINT) { Default(); }
    afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
    afx_msg void OnCancelMode() { Default(); }
    afx_msg BOOL OnSetCursor(CWnd*, UINT, UINT) { return (BOOL)Default(); }
    afx_msg int OnMouseActivate(CWnd*, UINT, UINT) { return (int)Default(); }
    afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
    afx_msg void OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct);
    afx_msg void OnDeleteItem(int nIDCtl, LPDELETEITEMSTRUCT lpDeleteItemStruct);
    afx_msg int OnCompareItem(int nIDCtl, LPCOMPAREITEMSTRUCT lpCompareItemStruct);
    afx_msg int OnVKeyToItem(UINT, CListBox*, UINT) { return (int)Default(); }
    afx_msg int OnCharToItem(UINT, CListBox*, UINT) { return (int)Default(); }
    afx_msg void OnWindowPosChanged(WINDOWPOS*) { Default(); }
    afx_msg BOOL OnHelpInfo(HELPINFO *lpHelpInfo);
    afx_msg void OnContextMenu(CWnd*, CPoint) { Default(); }
    afx_msg UINT OnNcHitTest(CPoint) { return (UINT)Default(); }
    afx_msg void OnNcPaint() { Default(); }
    afx_msg BOOL OnNcActivate(BOOL) { return (BOOL)Default(); }
    afx_msg UINT OnGetDlgCode() { return (UINT)Default(); }
    afx_msg void OnNcMouseMove(UINT, CPoint) { Default(); }
    afx_msg void OnNcLButtonDown(UINT, CPoint) { Default(); }
    afx_msg void OnNcLButtonUp(UINT, CPoint) { Default(); }
    afx_msg void OnNcLButtonDblClk(UINT, CPoint) { Default(); }
    afx_msg void OnKeyDown(UINT, UINT, UINT) { Default(); }
    afx_msg void OnKeyUp(UINT, UINT, UINT) { Default(); }
    afx_msg void OnChar(UINT, UINT, UINT) { Default(); }
    afx_msg void OnSysKeyDown(UINT, UINT, UINT) { Default(); }
    afx_msg void OnSysChar(UINT, UINT, UINT) { Default(); }
    afx_msg void OnSysCommand(UINT, LPARAM) { Default(); }
    afx_msg void OnTimer(UINT) { Default(); }
    afx_msg void OnHScroll(UINT, UINT, CScrollBar*) { Default(); }
    afx_msg void OnVScroll(UINT, UINT, CScrollBar*) { Default(); }
    afx_msg void OnInitMenuPopup(CMenu*, UINT, BOOL) { Default(); }
    afx_msg void OnMouseMove(UINT, CPoint) { Default(); }
    afx_msg void OnLButtonDown(UINT, CPoint) { Default(); }
    afx_msg void OnLButtonUp(UINT, CPoint) { Default(); }
    afx_msg void OnLButtonDblClk(UINT, CPoint) { Default(); }
    afx_msg void OnRButtonDown(UINT, CPoint) { Default(); }
    afx_msg void OnRButtonUp(UINT, CPoint) { Default(); }
    afx_msg void OnRButtonDblClk(UINT, CPoint) { Default(); }
    afx_msg void OnCaptureChanged(CWnd*) { Default(); }
    afx_msg BOOL OnQueryNewPalette() { return (BOOL)Default(); }
    afx_msg void OnPaletteChanged(CWnd*) { Default(); }
    afx_msg void OnParentNotify(UINT, LPARAM) { Default(); }

  // Overridables and other helpers (in MFC 4.2's vtable order, slots 22-47)
  public:
    virtual void PreSubclassWindow();  // slot 22; 4.07: 0x43ff87 (empty)
    virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle,
                        const RECT &rect, CWnd *pParentWnd, UINT nID, void *pContext = NULL); // slot 23
    virtual BOOL DestroyWindow();      // slot 24; 4.07 lib: 0x43ff99
    virtual BOOL PreCreateWindow(CREATESTRUCT &cs); // slot 25
    virtual void CalcWindowRect(LPRECT lpClientRect, UINT nAdjustType = 0); // slot 26
    virtual int OnToolHitTest(CPoint point, void *pTI) const; // slot 27
    virtual CScrollBar *GetScrollBarCtrl(int nBar) const; // slot 28
    virtual void WinHelp(DWORD_PTR dwData, UINT nCmd = HELP_CONTEXT); // slot 29
    virtual BOOL ContinueModal();      // slot 30
    virtual void EndModalLoop(int nResult); // slot 31
  protected:
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam); // slot 32
    virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT *pResult); // slot 33
    virtual WNDPROC *GetSuperWndProcAddr(); // slot 34
    virtual void DoDataExchange(CDataExchange *pDX); // slot 35
  public:
    virtual void BeginModalState();    // slot 36
    virtual void EndModalState();      // slot 37
    virtual BOOL PreTranslateMessage(MSG *pMsg); // slot 38
  protected:
    virtual LRESULT WindowProc(UINT message, WPARAM wParam, LPARAM lParam); // slot 40
    virtual BOOL OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult); // slot 41
    virtual LRESULT DefWindowProc(UINT message, WPARAM wParam, LPARAM lParam); // slot 42
    virtual void PostNcDestroy();      // slot 43
    virtual BOOL OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult); // slot 44
    virtual BOOL CheckAutoCenter();    // slot 45
  public:
    virtual BOOL IsFrameWnd() const;   // slot 46

  public:
    virtual ~CWnd();
    BOOL CreateEx(DWORD dwExStyle, LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle,
                  int x, int y, int nWidth, int nHeight, HWND hWndParent, HMENU nIDorHMenu, LPVOID lpParam = NULL);
    BOOL CreateEx(DWORD dwExStyle, LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle,
                  const RECT &rect, CWnd *pParentWnd, UINT nID, LPVOID lpParam = NULL);
    int RunModalLoop(DWORD dwFlags = 0);
    LRESULT Default();                 // 4.07 lib: 0x43f5f4 (DefWindowProc with the current message)
    static BOOL PASCAL ReflectLastMsg(HWND hWndChild, LRESULT *pResult = NULL);
    BOOL ReflectChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult);
    BOOL SendChildNotifyLastMsg(LRESULT *pResult = NULL);
    static BOOL PASCAL GrayCtlColor(HDC hDC, HWND hWnd, UINT nCtlColor, HBRUSH hbrGray, COLORREF clrText);
    BOOL IsDialogMessage(LPMSG lpMsg) { return ::IsDialogMessage(m_hWnd, lpMsg); }
    BOOL OnCmdMsg(UINT nID, int nCode, void *pExtra, AFX_CMDHANDLERINFO *pHandlerInfo);

    // Port: the window procedure of every CWnd-owned window (AfxWndProc)
    friend LRESULT CALLBACK AfxWndProc(HWND, UINT, WPARAM, LPARAM);
    friend LRESULT AFXAPI AfxCallWndProc(CWnd *pWnd, HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam);

  protected:
    HWND m_hWndOwner;     // +0x20 implementation of SetOwner and GetOwner
    UINT m_nFlags;        // +0x24 see WF_ flags
    WNDPROC m_pfnSuper;   // +0x28 for subclassing of controls
    int m_nModalResult;   // +0x2c for return values from CWnd::RunModalLoop
    void *m_pDropTarget;  // +0x30 unused
    void *m_pCtrlCont;    // +0x34 unused (OLE control container)
    void *m_pCtrlSite;    // +0x38 unused (OLE control site)

    DECLARE_MESSAGE_MAP()
    friend class CDialog;
    friend class CPropertySheet;
    friend class CPropertyPage;
    friend class CWinApp;
    friend class CWinThread;
  };

// CWnd::m_nFlags
#define WF_TOOLTIPS        0x0001
#define WF_TEMPHIDE        0x0002
#define WF_STAYDISABLED    0x0004
#define WF_MODALLOOP       0x0008
#define WF_CONTINUEMODAL   0x0010
#define WF_OLECTLCONTAINER 0x0100
#define WF_MODALDISABLE    0x0200
#define WF_STAYACTIVE      0x0020
#define WF_NOPOPMSG        0x0040
#define WF_ISFRAME         0x0400
// CWnd::RunModalLoop flags
#define MLF_NOIDLEMSG      0x0001
#define MLF_NOKICKIDLE     0x0002
#define MLF_SHOWONIDLE     0x0004

// CWnd::CalcWindowRect
enum AdjustType { adjustBorder = 0, adjustOutside = 1 };

// The window procedure of CWnd windows (afxwnd_impl.h has the internals)
LRESULT CALLBACK AfxWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam);
LRESULT AFXAPI AfxCallWndProc(CWnd *pWnd, HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam);
WNDPROC AFXAPI AfxGetAfxWndProc();
LPCTSTR AFXAPI AfxRegisterWndClass(UINT nClassStyle, HCURSOR hCursor = 0, HBRUSH hbrBackground = 0, HICON hIcon = 0);

//==================================================================================
// CDialog
//==================================================================================

// Dialog manager messages
#define DM_GETDEFID  (WM_USER+0)
#define DM_SETDEFID  (WM_USER+1)
#define DC_HASDEFID  0x534B

// 4.07: sizeof 0x5c. Slots 48 DoModal, 49 OnInitDialog, 50 OnSetFont,
// 51 OnOK, 52 OnCancel, 53 PreInitDialog.
class CDialog : public CWnd
  {
  public:
    // Modeless construct
  protected:
    CDialog();
  public:
    BOOL Create(LPCTSTR lpszTemplateName, CWnd *pParentWnd = NULL); // 4.07 lib: 0x43eac4
    BOOL Create(UINT nIDTemplate, CWnd *pParentWnd = NULL)
      { return Create(MAKEINTRESOURCE(nIDTemplate), pParentWnd); }
    BOOL CreateIndirect(LPCDLGTEMPLATE lpDialogTemplate, CWnd *pParentWnd = NULL, void *lpDialogInit = NULL);
    BOOL CreateIndirect(HGLOBAL hDialogTemplate, CWnd *pParentWnd = NULL);

    // Modal construct
  public:
    CDialog(LPCTSTR lpszTemplateName, CWnd *pParentWnd = NULL);
    CDialog(UINT nIDTemplate, CWnd *pParentWnd = NULL); // 4.07 lib: 0x43ed8d
    BOOL InitModalIndirect(LPCDLGTEMPLATE lpDialogTemplate, CWnd *pParentWnd = NULL, void *lpDialogInit = NULL);
    BOOL InitModalIndirect(HGLOBAL hDialogTemplate, CWnd *pParentWnd = NULL);

    // Operations
  public:
    virtual int DoModal();              // slot 48; 4.07 lib: 0x43ee3b
    void MapDialogRect(LPRECT lpRect) const { ::MapDialogRect(m_hWnd, lpRect); }
    void SetHelpID(UINT nIDR) { m_nIDHelp = nIDR; }
    void NextDlgCtrl() const { ::SendMessage(m_hWnd, WM_NEXTDLGCTL, 0, 0); }
    void PrevDlgCtrl() const { ::SendMessage(m_hWnd, WM_NEXTDLGCTL, 1, 0); }
    void GotoDlgCtrl(CWnd *pWndCtrl);
    void SetDefID(UINT nID) { ::SendMessage(m_hWnd, DM_SETDEFID, nID, 0); }
    DWORD GetDefID() const { return (DWORD)::SendMessage(m_hWnd, DM_GETDEFID, 0, 0); }
    void EndDialog(int nResult);

    // Overridables (special message map entries)
    virtual BOOL OnInitDialog();        // slot 49; 4.07 lib: 0x43f0c3 (ExecuteDlgInit, UpdateData(FALSE), hides ID_HELP)
    virtual void OnSetFont(CFont *pFont); // slot 50
  protected:
    virtual void OnOK();                // slot 51; 4.07 lib: 0x43f128
    virtual void OnCancel();            // slot 52; 4.07 lib: 0x43f141
    virtual void PreInitDialog();       // slot 53

  // Implementation
  public:
    virtual ~CDialog();                 // 4.07 lib: 0x43ea86 (DestroyWindow if m_hWnd)
    virtual BOOL PreTranslateMessage(MSG *pMsg);
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void *pExtra, AFX_CMDHANDLERINFO *pHandlerInfo);
    virtual BOOL CheckAutoCenter();

  protected:
    UINT m_nIDHelp;                 // +0x3c Help ID (0 for none)
    LPCTSTR m_lpszTemplateName;     // +0x40 name or MAKEINTRESOURCE
    HGLOBAL m_hDialogTemplate;      // +0x44 indirect (m_lpDialogTemplate == NULL)
    LPCDLGTEMPLATE m_lpDialogTemplate; // +0x48 indirect if (m_lpszTemplateName == NULL)
    void *m_lpDialogInit;           // +0x4c DLGINIT resource data
    CWnd *m_pParentWnd;             // +0x50 parent/owner window
    HWND m_hWndTop;                 // +0x54 top level parent window (may be disabled)

    BOOL CreateDlg(LPCTSTR lpszTemplateName, CWnd *pParentWnd);
    BOOL CreateDlgIndirect(LPCDLGTEMPLATE lpDialogTemplate, CWnd *pParentWnd, HINSTANCE hInst);
    HWND PreModal();
    void PostModal();

    afx_msg LRESULT OnCommandHelp(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT OnHelpHitTest(WPARAM wParam, LPARAM lParam);
    afx_msg LRESULT HandleInitDialog(WPARAM, LPARAM);
    afx_msg LRESULT HandleSetFont(WPARAM, LPARAM);
    afx_msg void OnPaint();
    afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
    DECLARE_MESSAGE_MAP()
  };

// The dialog procedure of CDialogs
INT_PTR CALLBACK AfxDlgProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam);

//==================================================================================
// Standard controls
//==================================================================================

// 4.07: the app has scalar deleting destructors of CStatic (0x4067a6) and
// CEdit (0x4067c2); ~CStatic is 0x4470d8 in the library
class CStatic : public CWnd
  {
  public:
    CStatic() {}
    virtual BOOL Create(LPCTSTR lpszText, DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID = 0xffff);
    HICON SetIcon(HICON hIcon) { return (HICON)::SendMessage(m_hWnd, STM_SETICON, (WPARAM)hIcon, 0); }
    HICON GetIcon() const { return (HICON)::SendMessage(m_hWnd, STM_GETICON, 0, 0); }
    HBITMAP SetBitmap(HBITMAP hBitmap) { return (HBITMAP)::SendMessage(m_hWnd, STM_SETIMAGE, IMAGE_BITMAP, (LPARAM)hBitmap); }
    HBITMAP GetBitmap() const { return (HBITMAP)::SendMessage(m_hWnd, STM_GETIMAGE, IMAGE_BITMAP, 0); }
    HCURSOR SetCursor(HCURSOR hCursor) { return (HCURSOR)::SendMessage(m_hWnd, STM_SETIMAGE, IMAGE_CURSOR, (LPARAM)hCursor); }
    virtual ~CStatic();
  protected:
    virtual BOOL OnChildNotify(UINT, WPARAM, LPARAM, LRESULT*);
  };

// 4.07 lib: ~CButton 0x447110; the app has the scalar deleting destructor 0x411429
class CButton : public CWnd
  {
  public:
    CButton() {}
    virtual BOOL Create(LPCTSTR lpszCaption, DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID);
    UINT GetState() const { return (UINT)::SendMessage(m_hWnd, BM_GETSTATE, 0, 0); }
    void SetState(BOOL bHighlight) { ::SendMessage(m_hWnd, BM_SETSTATE, bHighlight, 0); }
    int GetCheck() const { return (int)::SendMessage(m_hWnd, BM_GETCHECK, 0, 0); }
    void SetCheck(int nCheck) { ::SendMessage(m_hWnd, BM_SETCHECK, nCheck, 0); }
    UINT GetButtonStyle() const { return (UINT)::GetWindowLong(m_hWnd, GWL_STYLE) & 0xff; }
    void SetButtonStyle(UINT nStyle, BOOL bRedraw = TRUE) { ::SendMessage(m_hWnd, BM_SETSTYLE, nStyle, (LPARAM)bRedraw); }
    HICON SetIcon(HICON hIcon) { return (HICON)::SendMessage(m_hWnd, BM_SETIMAGE, IMAGE_ICON, (LPARAM)hIcon); }
    HICON GetIcon() const { return (HICON)::SendMessage(m_hWnd, BM_GETIMAGE, IMAGE_ICON, 0); }
    HBITMAP SetBitmap(HBITMAP hBitmap) { return (HBITMAP)::SendMessage(m_hWnd, BM_SETIMAGE, IMAGE_BITMAP, (LPARAM)hBitmap); }
    HBITMAP GetBitmap() const { return (HBITMAP)::SendMessage(m_hWnd, BM_GETIMAGE, IMAGE_BITMAP, 0); }
    // slot 48: owner draw (BS_OWNERDRAW)
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
    virtual ~CButton();
  protected:
    virtual BOOL OnChildNotify(UINT, WPARAM, LPARAM, LRESULT*);
  };

// 4.07: the app has the scalar deleting destructor 0x40c096; ~CListBox
// 0x44719e is in the library
class CListBox : public CWnd
  {
  public:
    CListBox() {}
    virtual BOOL Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID);

    // General operations
    int GetCount() const { return (int)::SendMessage(m_hWnd, LB_GETCOUNT, 0, 0); }
    int GetHorizontalExtent() const { return (int)::SendMessage(m_hWnd, LB_GETHORIZONTALEXTENT, 0, 0); }
    void SetHorizontalExtent(int cxExtent) { ::SendMessage(m_hWnd, LB_SETHORIZONTALEXTENT, cxExtent, 0); }
    int GetTopIndex() const { return (int)::SendMessage(m_hWnd, LB_GETTOPINDEX, 0, 0); }
    int SetTopIndex(int nIndex) { return (int)::SendMessage(m_hWnd, LB_SETTOPINDEX, nIndex, 0); }
    DWORD_PTR GetItemData(int nIndex) const { return (DWORD_PTR)::SendMessage(m_hWnd, LB_GETITEMDATA, nIndex, 0); }
    int SetItemData(int nIndex, DWORD_PTR dwItemData) { return (int)::SendMessage(m_hWnd, LB_SETITEMDATA, nIndex, (LPARAM)dwItemData); }
    void *GetItemDataPtr(int nIndex) const { return (void*)::SendMessage(m_hWnd, LB_GETITEMDATA, nIndex, 0); }
    int SetItemDataPtr(int nIndex, void *pData) { return SetItemData(nIndex, (DWORD_PTR)pData); }
    int GetItemRect(int nIndex, LPRECT lpRect) const { return (int)::SendMessage(m_hWnd, LB_GETITEMRECT, nIndex, (LPARAM)lpRect); }
    int GetSel(int nIndex) const { return (int)::SendMessage(m_hWnd, LB_GETSEL, nIndex, 0); }
    int GetText(int nIndex, LPTSTR lpszBuffer) const { return (int)::SendMessage(m_hWnd, LB_GETTEXT, nIndex, (LPARAM)lpszBuffer); }
    void GetText(int nIndex, CString &rString) const; // 4.07 lib: 0x44727f
    int GetTextLen(int nIndex) const { return (int)::SendMessage(m_hWnd, LB_GETTEXTLEN, nIndex, 0); }
    void SetColumnWidth(int cxWidth) { ::SendMessage(m_hWnd, LB_SETCOLUMNWIDTH, cxWidth, 0); }
    BOOL SetTabStops(int nTabStops, LPINT rgTabStops) { return (BOOL)::SendMessage(m_hWnd, LB_SETTABSTOPS, nTabStops, (LPARAM)rgTabStops); }
    void SetTabStops() { ::SendMessage(m_hWnd, LB_SETTABSTOPS, 0, 0); }
    int SetItemHeight(int nIndex, UINT cyItemHeight) { return (int)::SendMessage(m_hWnd, LB_SETITEMHEIGHT, nIndex, MAKELONG(cyItemHeight, 0)); }
    int GetItemHeight(int nIndex) const { return (int)::SendMessage(m_hWnd, LB_GETITEMHEIGHT, nIndex, 0); }
    int FindStringExact(int nIndexStart, LPCTSTR lpszFind) const { return (int)::SendMessage(m_hWnd, LB_FINDSTRINGEXACT, nIndexStart, (LPARAM)lpszFind); }
    int GetCaretIndex() const { return (int)::SendMessage(m_hWnd, LB_GETCARETINDEX, 0, 0); }
    int SetCaretIndex(int nIndex, BOOL bScroll = TRUE) { return (int)::SendMessage(m_hWnd, LB_SETCARETINDEX, nIndex, MAKELONG(bScroll, 0)); }

    // Single-selection
    int GetCurSel() const { return (int)::SendMessage(m_hWnd, LB_GETCURSEL, 0, 0); }
    int SetCurSel(int nSelect) { return (int)::SendMessage(m_hWnd, LB_SETCURSEL, nSelect, 0); }

    // Multiple-selection
    int SetSel(int nIndex, BOOL bSelect = TRUE) { return (int)::SendMessage(m_hWnd, LB_SETSEL, bSelect, nIndex); }
    int GetSelCount() const { return (int)::SendMessage(m_hWnd, LB_GETSELCOUNT, 0, 0); }
    int GetSelItems(int nMaxItems, LPINT rgIndex) const { return (int)::SendMessage(m_hWnd, LB_GETSELITEMS, nMaxItems, (LPARAM)rgIndex); }
    void SetAnchorIndex(int nIndex) { ::SendMessage(m_hWnd, LB_SETANCHORINDEX, nIndex, 0); }
    int GetAnchorIndex() const { return (int)::SendMessage(m_hWnd, LB_GETANCHORINDEX, 0, 0); }

    // String operations
    int AddString(LPCTSTR lpszItem) { return (int)::SendMessage(m_hWnd, LB_ADDSTRING, 0, (LPARAM)lpszItem); }
    int DeleteString(UINT nIndex) { return (int)::SendMessage(m_hWnd, LB_DELETESTRING, nIndex, 0); }
    int InsertString(int nIndex, LPCTSTR lpszItem) { return (int)::SendMessage(m_hWnd, LB_INSERTSTRING, nIndex, (LPARAM)lpszItem); }
    void ResetContent() { ::SendMessage(m_hWnd, LB_RESETCONTENT, 0, 0); }
    int Dir(UINT attr, LPCTSTR lpszWildCard) { return (int)::SendMessage(m_hWnd, LB_DIR, attr, (LPARAM)lpszWildCard); }
    int FindString(int nStartAfter, LPCTSTR lpszItem) const { return (int)::SendMessage(m_hWnd, LB_FINDSTRING, nStartAfter, (LPARAM)lpszItem); }
    int SelectString(int nStartAfter, LPCTSTR lpszItem) { return (int)::SendMessage(m_hWnd, LB_SELECTSTRING, nStartAfter, (LPARAM)lpszItem); }
    int SelItemRange(BOOL bSelect, int nFirstItem, int nLastItem)
      { return bSelect ? (int)::SendMessage(m_hWnd, LB_SELITEMRANGEEX, nFirstItem, nLastItem)
                       : (int)::SendMessage(m_hWnd, LB_SELITEMRANGEEX, nLastItem, nFirstItem); }
    UINT ItemFromPoint(CPoint pt, BOOL &bOutside) const; // 4.07 lib: 0x4472c2

    // Overridables (must override draw, measure and compare for owner draw)
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);         // slot 48
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct); // slot 49
    virtual int CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct);
    virtual void DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);
    virtual int VKeyToItem(UINT nKey, UINT nIndex);
    virtual int CharToItem(UINT nKey, UINT nIndex);
    virtual ~CListBox();
  protected:
    virtual BOOL OnChildNotify(UINT, WPARAM, LPARAM, LRESULT*);
  };

// 4.07: the plain MFC class; the app module holds a copy of its vtable
// (0x4580f0) because the constructor is inline (CProgramPage's "Show
// dialogs" list). An owner-drawn list box with a check box in front of
// every item.
class CCheckListBox : public CListBox
  {
  public:
    CCheckListBox();
    virtual BOOL Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID);
    void SetCheckStyle(UINT nStyle);
    UINT GetCheckStyle() { return m_nStyle; }
    void SetCheck(int nIndex, int nCheck);   // 4.07 lib: 0x4484ae
    int GetCheck(int nIndex);                // 4.07 lib: 0x448529
    void Enable(int nIndex, BOOL bEnabled = TRUE);
    BOOL IsEnabled(int nIndex);
    virtual CRect OnGetCheckPosition(CRect rectItem, CRect rectCheckBox);
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
    virtual void DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);
    virtual ~CCheckListBox();  // 4.07: the app has the scalar deleting destructor 0x411445
  protected:
    void PreDrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);
    void PreMeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct);
    void PreDeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);
    virtual BOOL OnChildNotify(UINT, WPARAM, LPARAM, LRESULT*);
    virtual BOOL PreCreateWindow(CREATESTRUCT &cs);
    int CalcMinimumItemHeight();
    void InvalidateCheck(int nIndex);
    void InvalidateItem(int nIndex);
    int CheckFromPoint(CPoint point, BOOL &bInCheck);
    int m_cyText;
    UINT m_nStyle;
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
    afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
    afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
    afx_msg LRESULT OnSetFont(WPARAM, LPARAM);
    afx_msg LRESULT OnLBAddString(WPARAM, LPARAM);
    afx_msg LRESULT OnLBFindString(WPARAM, LPARAM);
    afx_msg LRESULT OnLBFindStringExact(WPARAM, LPARAM);
    afx_msg LRESULT OnLBGetItemData(WPARAM, LPARAM);
    afx_msg LRESULT OnLBGetText(WPARAM, LPARAM);
    afx_msg LRESULT OnLBInsertString(WPARAM, LPARAM);
    afx_msg LRESULT OnLBSelectString(WPARAM, LPARAM);
    afx_msg LRESULT OnLBSetItemData(WPARAM, LPARAM);
    afx_msg LRESULT OnLBSetItemHeight(WPARAM, LPARAM);
    DECLARE_MESSAGE_MAP()
  };

// 4.07: the app has the scalar deleting destructor 0x40ce6e; ~CComboBox
// 0x4472fa is in the library
class CComboBox : public CWnd
  {
  public:
    CComboBox() {}
    virtual BOOL Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID);

    // For entire combo box, edit control and list box
    int GetCount() const { return (int)::SendMessage(m_hWnd, CB_GETCOUNT, 0, 0); }
    int GetCurSel() const { return (int)::SendMessage(m_hWnd, CB_GETCURSEL, 0, 0); }
    int SetCurSel(int nSelect) { return (int)::SendMessage(m_hWnd, CB_SETCURSEL, nSelect, 0); }
    DWORD GetEditSel() const { return (DWORD)::SendMessage(m_hWnd, CB_GETEDITSEL, 0, 0); }
    BOOL LimitText(int nMaxChars) { return (BOOL)::SendMessage(m_hWnd, CB_LIMITTEXT, nMaxChars, 0); }
    BOOL SetEditSel(int nStartChar, int nEndChar) { return (BOOL)::SendMessage(m_hWnd, CB_SETEDITSEL, 0, MAKELONG(nStartChar, nEndChar)); }
    DWORD_PTR GetItemData(int nIndex) const { return (DWORD_PTR)::SendMessage(m_hWnd, CB_GETITEMDATA, nIndex, 0); }
    int SetItemData(int nIndex, DWORD_PTR dwItemData) { return (int)::SendMessage(m_hWnd, CB_SETITEMDATA, nIndex, (LPARAM)dwItemData); }
    void *GetItemDataPtr(int nIndex) const { return (void*)GetItemData(nIndex); }
    int SetItemDataPtr(int nIndex, void *pData) { return SetItemData(nIndex, (DWORD_PTR)pData); }
    int GetLBText(int nIndex, LPTSTR lpszText) const { return (int)::SendMessage(m_hWnd, CB_GETLBTEXT, nIndex, (LPARAM)lpszText); }
    void GetLBText(int nIndex, CString &rString) const;
    int GetLBTextLen(int nIndex) const { return (int)::SendMessage(m_hWnd, CB_GETLBTEXTLEN, nIndex, 0); }
    int SetItemHeight(int nIndex, UINT cyItemHeight) { return (int)::SendMessage(m_hWnd, CB_SETITEMHEIGHT, nIndex, MAKELONG(cyItemHeight, 0)); }
    int GetItemHeight(int nIndex) const { return (int)::SendMessage(m_hWnd, CB_GETITEMHEIGHT, nIndex, 0); }
    int FindStringExact(int nIndexStart, LPCTSTR lpszFind) const { return (int)::SendMessage(m_hWnd, CB_FINDSTRINGEXACT, nIndexStart, (LPARAM)lpszFind); }
    int SetExtendedUI(BOOL bExtended = TRUE) { return (int)::SendMessage(m_hWnd, CB_SETEXTENDEDUI, bExtended, 0); }
    BOOL GetExtendedUI() const { return (BOOL)::SendMessage(m_hWnd, CB_GETEXTENDEDUI, 0, 0); }
    void GetDroppedControlRect(LPRECT lprect) const { ::SendMessage(m_hWnd, CB_GETDROPPEDCONTROLRECT, 0, (LPARAM)lprect); }
    BOOL GetDroppedState() const { return (BOOL)::SendMessage(m_hWnd, CB_GETDROPPEDSTATE, 0, 0); }

    // Operations
    void ShowDropDown(BOOL bShowIt = TRUE) { ::SendMessage(m_hWnd, CB_SHOWDROPDOWN, bShowIt, 0); }
    int AddString(LPCTSTR lpszString) { return (int)::SendMessage(m_hWnd, CB_ADDSTRING, 0, (LPARAM)lpszString); }
    int DeleteString(UINT nIndex) { return (int)::SendMessage(m_hWnd, CB_DELETESTRING, nIndex, 0); }
    int InsertString(int nIndex, LPCTSTR lpszString) { return (int)::SendMessage(m_hWnd, CB_INSERTSTRING, nIndex, (LPARAM)lpszString); }
    void ResetContent() { ::SendMessage(m_hWnd, CB_RESETCONTENT, 0, 0); }
    int Dir(UINT attr, LPCTSTR lpszWildCard) { return (int)::SendMessage(m_hWnd, CB_DIR, attr, (LPARAM)lpszWildCard); }
    int FindString(int nStartAfter, LPCTSTR lpszString) const { return (int)::SendMessage(m_hWnd, CB_FINDSTRING, nStartAfter, (LPARAM)lpszString); }
    int SelectString(int nStartAfter, LPCTSTR lpszString) { return (int)::SendMessage(m_hWnd, CB_SELECTSTRING, nStartAfter, (LPARAM)lpszString); }
    void Clear() { ::SendMessage(m_hWnd, WM_CLEAR, 0, 0); }
    void Copy() { ::SendMessage(m_hWnd, WM_COPY, 0, 0); }
    void Cut() { ::SendMessage(m_hWnd, WM_CUT, 0, 0); }
    void Paste() { ::SendMessage(m_hWnd, WM_PASTE, 0, 0); }

    // Overridables (must override draw, measure and compare for owner draw)
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct);          // slot 48
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct); // slot 49
    virtual int CompareItem(LPCOMPAREITEMSTRUCT lpCompareItemStruct);
    virtual void DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct);
    virtual ~CComboBox();
  protected:
    virtual BOOL OnChildNotify(UINT, WPARAM, LPARAM, LRESULT*);
  };

// 4.07: the app has the scalar deleting destructor 0x4067c2; the library
// destructor 0x447399 is shared (folded) with the other control classes
class CEdit : public CWnd
  {
  public:
    CEdit() {}
    virtual BOOL Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID);
    BOOL CanUndo() const { return (BOOL)::SendMessage(m_hWnd, EM_CANUNDO, 0, 0); }
    int GetLineCount() const { return (int)::SendMessage(m_hWnd, EM_GETLINECOUNT, 0, 0); }
    BOOL GetModify() const { return (BOOL)::SendMessage(m_hWnd, EM_GETMODIFY, 0, 0); }
    void SetModify(BOOL bModified = TRUE) { ::SendMessage(m_hWnd, EM_SETMODIFY, bModified, 0); }
    void GetRect(LPRECT lpRect) const { ::SendMessage(m_hWnd, EM_GETRECT, 0, (LPARAM)lpRect); }
    DWORD GetSel() const { return (DWORD)::SendMessage(m_hWnd, EM_GETSEL, 0, 0); }
    void GetSel(int &nStartChar, int &nEndChar) const
      { DWORD dw = GetSel(); nStartChar = LOWORD(dw); nEndChar = HIWORD(dw); }
    int GetLine(int nIndex, LPTSTR lpszBuffer) const { return (int)::SendMessage(m_hWnd, EM_GETLINE, nIndex, (LPARAM)lpszBuffer); }
    int GetLine(int nIndex, LPTSTR lpszBuffer, int nMaxLength) const
      { *(LPWORD)lpszBuffer = (WORD)nMaxLength; return GetLine(nIndex, lpszBuffer); }
    // 4.07: 0x40a0ff is an out-of-line copy of SetMargins in the app
    void SetMargins(UINT nLeft, UINT nRight) { ::SendMessage(m_hWnd, EM_SETMARGINS, EC_LEFTMARGIN|EC_RIGHTMARGIN, MAKELONG(nLeft, nRight)); }
    DWORD GetMargins() const { return (DWORD)::SendMessage(m_hWnd, EM_GETMARGINS, 0, 0); }
    void SetLimitText(UINT nMax) { ::SendMessage(m_hWnd, EM_SETLIMITTEXT, nMax, 0); }
    UINT GetLimitText() const { return (UINT)::SendMessage(m_hWnd, EM_GETLIMITTEXT, 0, 0); }
    void EmptyUndoBuffer() {}
    BOOL FmtLines(BOOL) { return FALSE; }
    void LimitText(int nChars = 0) { ::SendMessage(m_hWnd, EM_LIMITTEXT, nChars, 0); }
    int LineFromChar(int nIndex = -1) const { return (int)::SendMessage(m_hWnd, EM_LINEFROMCHAR, nIndex, 0); }
    int LineIndex(int nLine = -1) const { return (int)::SendMessage(m_hWnd, EM_LINEINDEX, nLine, 0); }
    int LineLength(int nLine = -1) const { return (int)::SendMessage(m_hWnd, EM_LINELENGTH, nLine, 0); }
    void LineScroll(int nLines, int nChars = 0) { ::SendMessage(m_hWnd, EM_LINESCROLL, nChars, nLines); }
    void ReplaceSel(LPCTSTR lpszNewText) { ::SendMessage(m_hWnd, EM_REPLACESEL, 0, (LPARAM)lpszNewText); }
    void SetPasswordChar(TCHAR ch);
    void SetRect(LPCRECT lpRect) { ::SendMessage(m_hWnd, EM_SETRECT, 0, (LPARAM)lpRect); }
    void SetSel(DWORD dwSelection, BOOL bNoScroll = FALSE)
      { ::SendMessage(m_hWnd, EM_SETSEL, LOWORD(dwSelection), HIWORD(dwSelection)); if (!bNoScroll) ::SendMessage(m_hWnd, EM_SCROLLCARET, 0, 0); }
    void SetSel(int nStartChar, int nEndChar, BOOL bNoScroll = FALSE)
      { ::SendMessage(m_hWnd, EM_SETSEL, nStartChar, nEndChar); if (!bNoScroll) ::SendMessage(m_hWnd, EM_SCROLLCARET, 0, 0); }
    BOOL SetReadOnly(BOOL bReadOnly = TRUE) { return (BOOL)::SendMessage(m_hWnd, EM_SETREADONLY, bReadOnly, 0); }
    int GetFirstVisibleLine() const { return (int)::SendMessage(m_hWnd, EM_GETFIRSTVISIBLELINE, 0, 0); }
    BOOL Undo() { return (BOOL)::SendMessage(m_hWnd, EM_UNDO, 0, 0); }
    void Clear() { ::SendMessage(m_hWnd, WM_CLEAR, 0, 0); }
    void Copy() { ::SendMessage(m_hWnd, WM_COPY, 0, 0); }
    void Cut() { ::SendMessage(m_hWnd, WM_CUT, 0, 0); }
    void Paste() { ::SendMessage(m_hWnd, WM_PASTE, 0, 0); }
    virtual ~CEdit();
  };

class CScrollBar : public CWnd
  {
  public:
    CScrollBar() {}
    virtual BOOL Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID);
    int GetScrollPos() const;
    int SetScrollPos(int nPos, BOOL bRedraw = TRUE);
    void GetScrollRange(LPINT lpMinPos, LPINT lpMaxPos) const;
    void SetScrollRange(int nMinPos, int nMaxPos, BOOL bRedraw = TRUE);
    void ShowScrollBar(BOOL bShow = TRUE);
    BOOL EnableScrollBar(UINT nArrowFlags = 0);
    virtual ~CScrollBar();
  };

//==================================================================================
// Dialog data exchange
//==================================================================================

class CDataExchange
  {
  public:
    BOOL m_bSaveAndValidate;   // TRUE => save and validate data
    CWnd *m_pDlgWnd;           // container usually a dialog
    HWND PrepareCtrl(int nIDC);     // return HWND of control
    HWND PrepareEditCtrl(int nIDC); // return HWND of control
    void Fail();               // will throw exception (Port: longjmp-free, see UpdateData)
    CDataExchange(CWnd *pDlgWnd, BOOL bSaveAndValidate);
    HWND m_hWndLastControl;    // last control used (for validation)
    BOOL m_bEditLastControl;   // last control was an edit item
    BOOL m_bFailed;            // Port: Fail() sets it instead of throwing CUserException
  };

void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, BYTE &value);
void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, short &value);
void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, int &value);       // 4.07 lib: 0x44677c
void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, UINT &value);
void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, long &value);
void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, DWORD_PTR &value);
void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, CString &value);   // 4.07 lib: 0x4467ab
void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, float &value);
void AFXAPI DDX_Text(CDataExchange *pDX, int nIDC, double &value);
void AFXAPI DDX_Check(CDataExchange *pDX, int nIDC, int &value);      // 4.07 lib: 0x4467fd
void AFXAPI DDX_Radio(CDataExchange *pDX, int nIDC, int &value);      // 4.07 lib: 0x44684f
void AFXAPI DDX_LBString(CDataExchange *pDX, int nIDC, CString &value);
void AFXAPI DDX_LBStringExact(CDataExchange *pDX, int nIDC, CString &value);
void AFXAPI DDX_LBIndex(CDataExchange *pDX, int nIDC, int &index);
void AFXAPI DDX_CBString(CDataExchange *pDX, int nIDC, CString &value); // 4.07 lib: 0x4468e0
void AFXAPI DDX_CBStringExact(CDataExchange *pDX, int nIDC, CString &value);
void AFXAPI DDX_CBIndex(CDataExchange *pDX, int nIDC, int &index);   // 4.07 lib: 0x446960
void AFXAPI DDX_Scroll(CDataExchange *pDX, int nIDC, int &value);
void AFXAPI DDX_Control(CDataExchange *pDX, int nIDC, CWnd &rControl); // 4.07 lib: 0x446b09 (SubclassWindow)

void AFXAPI DDV_MaxChars(CDataExchange *pDX, CString const &value, int nChars); // 4.07 lib: 0x446a61
void AFXAPI DDV_MinMaxByte(CDataExchange *pDX, BYTE value, BYTE minVal, BYTE maxVal);
void AFXAPI DDV_MinMaxShort(CDataExchange *pDX, short value, short minVal, short maxVal);
void AFXAPI DDV_MinMaxInt(CDataExchange *pDX, int value, int minVal, int maxVal); // 4.07 lib: 0x446a35
void AFXAPI DDV_MinMaxLong(CDataExchange *pDX, long value, long minVal, long maxVal);
void AFXAPI DDV_MinMaxUInt(CDataExchange *pDX, UINT value, UINT minVal, UINT maxVal);
void AFXAPI DDV_MinMaxDWord(CDataExchange *pDX, DWORD value, DWORD minVal, DWORD maxVal);
void AFXAPI DDV_MinMaxFloat(CDataExchange *pDX, float const &value, float minVal, float maxVal);
void AFXAPI DDV_MinMaxDouble(CDataExchange *pDX, double const &value, double minVal, double maxVal);

//==================================================================================
// CWinThread, CWinApp
//==================================================================================

// Slots 22 InitInstance, 23 Run, 24 PreTranslateMessage, 25 PumpMessage,
// 26 OnIdle, 27 IsIdleMessage, 28 ExitInstance, 29 ProcessWndProcException,
// 30 ProcessMessageFilter, 31 GetMainWnd, 32 Delete
class CWinThread : public CCmdTarget
  {
  public:
    CWinThread();
    CWnd *m_pMainWnd;          // main window (usually same AfxGetApp()->m_pMainWnd)
    CWnd *m_pActiveWnd;        // active main window (may not be m_pMainWnd)
    BOOL m_bAutoDelete;        // enables 'delete this' after thread termination
    HANDLE m_hThread;          // this thread's HANDLE
    DWORD m_nThreadID;         // this thread's ID
    int GetThreadPriority() { return 0; }
    BOOL SetThreadPriority(int) { return TRUE; }
    DWORD SuspendThread() { return 0; }
    DWORD ResumeThread() { return 0; }
    BOOL PostThreadMessage(UINT message, WPARAM wParam, LPARAM lParam);

    virtual BOOL InitInstance();       // slot 22
    virtual int Run();                 // slot 23
    virtual BOOL PreTranslateMessage(MSG *pMsg); // slot 24
    virtual BOOL PumpMessage();        // slot 25
    virtual BOOL OnIdle(LONG lCount);  // slot 26
    virtual BOOL IsIdleMessage(MSG *pMsg); // slot 27
    virtual int ExitInstance();        // slot 28
    virtual LRESULT ProcessWndProcException(CException *e, const MSG *pMsg); // slot 29
    virtual BOOL ProcessMessageFilter(int code, LPMSG lpMsg); // slot 30
    virtual CWnd *GetMainWnd();        // slot 31
    virtual void Delete();             // slot 32
    virtual ~CWinThread();

    MSG m_msgCur;                      // current message
    CPoint m_ptCursorLast;
    UINT m_nMsgLast;
  };

// 4.07: sizeof 0xc0 (CLASSES.md: m_pszAppName +0x78, m_pszRegistryKey +0x7c,
// m_pszProfileName +0x90). Profile values: Port: they go through the
// engine's StdRegistry under HKCU\Software\<m_pszRegistryKey>\<m_pszAppName>\<section>,
// that is, into Clonk4.ini next to the engine's own values.
class CWinApp : public CWinThread
  {
  public:
    CWinApp(LPCTSTR lpszAppName = NULL); // 4.07 lib: 0x44cddb

    // Startup args (do not change)
    HINSTANCE m_hInstance;
    HINSTANCE m_hPrevInstance;
    LPTSTR m_lpCmdLine;          // Port: the command line after the program name, joined by spaces
    int m_nCmdShow;

    // Running args (can be changed in InitInstance)
    LPCTSTR m_pszAppName;        // human readable name (from constructor or AFX_IDS_APP_TITLE)
    LPCTSTR m_pszRegistryKey;    // used for registry entries
    void *m_pDocManager;         // unused

  public:
    BOOL m_bHelpMode;
    LPCTSTR m_pszExeName;        // executable name (no spaces)
    LPCTSTR m_pszHelpFilePath;   // default based on module path
    LPCTSTR m_pszProfileName;    // default based on app name

    // Cursors and icons (from AfxGetResourceHandle())
    HCURSOR LoadCursor(LPCTSTR lpszResourceName) const;
    HCURSOR LoadCursor(UINT nIDResource) const;
    HCURSOR LoadStandardCursor(LPCTSTR lpszCursorName) const { return ::LoadCursor(NULL, lpszCursorName); }
    HCURSOR LoadOEMCursor(UINT nIDCursor) const { return ::LoadCursor(NULL, MAKEINTRESOURCE(nIDCursor)); }
    HICON LoadIcon(LPCTSTR lpszResourceName) const;
    HICON LoadIcon(UINT nIDResource) const;
    HICON LoadStandardIcon(LPCTSTR lpszIconName) const { return ::LoadIcon(NULL, lpszIconName); }
    HICON LoadOEMIcon(UINT nIDIcon) const { return ::LoadIcon(NULL, MAKEINTRESOURCE(nIDIcon)); }

    // Profile settings
    UINT GetProfileInt(LPCTSTR lpszSection, LPCTSTR lpszEntry, int nDefault); // 4.07 lib: 0x44d2ff
    BOOL WriteProfileInt(LPCTSTR lpszSection, LPCTSTR lpszEntry, int nValue); // 4.07 lib: 0x446e4d
    CString GetProfileString(LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszDefault = NULL); // 4.07 lib: 0x44d36b
    BOOL WriteProfileString(LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszValue); // 4.07 lib: 0x446ec2
    BOOL GetProfileBinary(LPCTSTR lpszSection, LPCTSTR lpszEntry, LPBYTE *ppData, UINT *pBytes);
    BOOL WriteProfileBinary(LPCTSTR lpszSection, LPCTSTR lpszEntry, LPBYTE pData, UINT nBytes);

    // Overridables (slots 33..)
    virtual BOOL InitApplication();
    virtual BOOL SaveAllModified();
    virtual void AddToRecentFileList(LPCTSTR lpszPathName);
    virtual void *OpenDocumentFile(LPCTSTR lpszFileName);
    virtual int DoMessageBox(LPCTSTR lpszPrompt, UINT nType, UINT nIDPrompt); // slot 37
    virtual void DoWaitCursor(int nCode);  // slot 38: 0 => restore, 1=> begin, -1=> end
    virtual BOOL OnDDECommand(LPTSTR lpszCommand);
    virtual void WinHelp(DWORD_PTR dwData, UINT nCmd = HELP_CONTEXT); // slot 40; Port: no help viewer

    virtual BOOL InitInstance();
    virtual int ExitInstance();   // 4.07 lib: 0x44d096 (returns m_msgCur.wParam)
    virtual int Run();
    virtual BOOL OnIdle(LONG lCount);

  // Command handlers
  public:
    afx_msg void OnAppExit();
    afx_msg void OnHelp();
    afx_msg void OnHelpIndex();
    afx_msg void OnHelpFinder();           // 4.07 lib: 0x446e40 (WinHelp(0, HELP_FINDER))
    afx_msg void OnHelpUsing();
    afx_msg void OnContextHelp();

  protected:
    void SetRegistryKey(LPCTSTR lpszRegistryKey); // 4.07 lib: 0x44d1ed
    void SetRegistryKey(UINT nIDRegistryKey);
    BOOL Enable3dControls() { return TRUE; }
    BOOL Enable3dControlsStatic() { return TRUE; }
    void LoadStdProfileSettings(UINT nMaxMRU = 4);
    void SetDialogBkColor(COLORREF clrCtlBk = RGB(192, 192, 192), COLORREF clrCtlText = RGB(0, 0, 0));
    HKEY GetAppRegistryKey();
    HKEY GetSectionKey(LPCTSTR lpszSection);

  public:
    virtual ~CWinApp();                    // 4.07 lib: 0x44cf25
    int m_nWaitCursorCount;                // for wait cursor (>0 => waiting)
    HCURSOR m_hcurWaitCursorRestore;       // old cursor to restore after wait cursor
    DWORD m_dwPromptContext;               // help context override for message box

    DECLARE_MESSAGE_MAP()
  };

//==================================================================================
// Global functions
//==================================================================================

// 4.07: AFX_MODULE_STATE +4 m_pCurrentWinApp, +8 m_hCurrentInstanceHandle,
// +0xc m_hCurrentResourceHandle
struct AFX_MODULE_STATE
  {
  void *m_pVtbl_unused;
  CWinApp *m_pCurrentWinApp;
  HINSTANCE m_hCurrentInstanceHandle;
  HINSTANCE m_hCurrentResourceHandle;
  LPCTSTR m_lpszCurrentAppName;
  };
AFX_MODULE_STATE *AFXAPI AfxGetModuleState(); // 4.07 lib: 0x44d80b

// 4.07: AfxGetApp is inline; the app has an out-of-line copy at 0x41be46
inline CWinApp *AFXAPI AfxGetApp() { return AfxGetModuleState()->m_pCurrentWinApp; }
inline HINSTANCE AFXAPI AfxGetInstanceHandle() { return AfxGetModuleState()->m_hCurrentInstanceHandle; }
inline HINSTANCE AFXAPI AfxGetResourceHandle() { return AfxGetModuleState()->m_hCurrentResourceHandle; }
inline void AFXAPI AfxSetResourceHandle(HINSTANCE hInstResource) { AfxGetModuleState()->m_hCurrentResourceHandle = hInstResource; }
inline LPCTSTR AFXAPI AfxGetAppName() { return AfxGetModuleState()->m_lpszCurrentAppName; }
HINSTANCE AFXAPI AfxFindResourceHandle(LPCTSTR lpszName, LPCTSTR lpszType);
CWinThread *AFXAPI AfxGetThread();
CWnd *AFXAPI AfxGetMainWnd();

int AFXAPI AfxMessageBox(LPCTSTR lpszText, UINT nType = MB_OK, UINT nIDHelp = 0); // 4.07 lib: 0x446cce
int AFXAPI AfxMessageBox(UINT nIDPrompt, UINT nType = MB_OK, UINT nIDHelp = (UINT)-1); // 4.07 lib: 0x446cef

void AFXAPI AfxEnableControlContainer();
BOOL AFXAPI AfxInitRichEdit();

// Port: the program entry. main() (afxwnd_impl.h, package A) initializes
// SDL and the window system, then calls AfxWinMain as WinMain did.
BOOL AFXAPI AfxWinInit(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow);
int AFXAPI AfxWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow);
void AFXAPI AfxWinTerm();
