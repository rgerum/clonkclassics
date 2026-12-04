/* Port: invalidation, the paint pass and the non-client parts (package A) */

/* AFX.md "Painting": update rects per window, a parent's invalid area also
   invalidates the overlapping parts of its children (the 1998 dialogs have
   no WS_CLIPCHILDREN), the paint pass (WM_NCPAINT, WM_ERASEBKGND from
   BeginPaint, WM_PAINT, then the children bottom-up), the paint and window
   DCs on package B's GDI, and the Win95 non-client look: frames, the navy
   caption with its buttons, client edges and scroll bars. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

#include <algorithm>

BOOL AfxGetPressedCaptionButton(HWND hWnd, int iHit); // wincore.cpp

//==================================================================================
// Helpers
//==================================================================================

COLORREF AfxSysColorRef(int nIndex)
  {
  return (COLORREF)GetSysColor(nIndex);
  }

void AfxFillSysColor(HDC hDC, const RECT &rc, int nIndex)
  {
  FillRect(hDC, &rc, GetSysColorBrush(nIndex));
  }

HFONT AfxWindowFont(HWND hWnd)
  {
  if (AfxIsLiveWindow(hWnd) && hWnd->hFont) return hWnd->hFont;
  return AfxGetDefaultGuiFont(FALSE);
  }

void AfxDrawMnemonicText(HDC hDC, const char *szText, RECT rc, UINT nFormat)
  {
  // DrawText underlines '&' mnemonics unless DT_NOPREFIX
  DrawText(hDC, szText, -1, &rc, nFormat);
  }

char AfxGetMnemonic(const char *szText)
  {
  if (!szText) return 0;
  for (const char *p = szText; *p; p++)
    if (*p == '&')
      {
      if (p[1] == '&') { p++; continue; }
      char c = p[1];
      if (c >= 'A' && c <= 'Z') c += 32;
      return c;
      }
  return 0;
  }

//==================================================================================
// Invalidation
//==================================================================================

static BOOL g_fScreenDirty = TRUE;
// Which scroll bar part is pressed (for drawing)
static HWND g_hSBPressed = NULL;
static int g_nSBPressedBar = 0, g_iSBPressedPart = 0;
static BOOL g_fPaintPending = FALSE;

void AfxScreenChanged()
  {
  g_fScreenDirty = TRUE;
  }

BOOL AfxTakeScreenDirty()
  {
  BOOL f = g_fScreenDirty;
  g_fScreenDirty = FALSE;
  return f;
  }

void AfxInvalidate(HWND hWnd, const RECT *prcClient, BOOL fErase)
  {
  if (!AfxIsLiveWindow(hWnd)) return;
  RECT rcArea = { 0, 0, hWnd->rcClient.right - hWnd->rcClient.left, hWnd->rcClient.bottom - hWnd->rcClient.top };
  RECT rc = rcArea;
  if (prcClient && !IntersectRect(&rc, prcClient, &rcArea)) return;
  if (IsRectEmpty(&rc)) return;
  if (IsRectEmpty(&hWnd->rcUpdate)) hWnd->rcUpdate = rc;
  else UnionRect(&hWnd->rcUpdate, &hWnd->rcUpdate, &rc);
  if (fErase) hWnd->fEraseBkgnd = TRUE;
  g_fPaintPending = TRUE;
  // The parts of the children below it
  RECT rcScreen = rc;
  OffsetRect(&rcScreen, hWnd->rcClient.left, hWnd->rcClient.top);
  for (HWND hChild : hWnd->Children)
    {
    if (!(hChild->dwStyle & WS_VISIBLE)) continue;
    RECT rcChild;
    if (!IntersectRect(&rcChild, &rcScreen, &hChild->rcWindow)) continue;
    RECT rcInClient;
    if (!EqualRect(&hChild->rcWindow, &hChild->rcClient))
      {
      // The child's non-client part is covered unless the area is inside its client rect
      if (!(IntersectRect(&rcInClient, &rcChild, &hChild->rcClient) && EqualRect(&rcInClient, &rcChild)))
        hChild->fNcPaint = TRUE;
      }
    if (IntersectRect(&rcInClient, &rcChild, &hChild->rcClient))
      {
      OffsetRect(&rcInClient, -hChild->rcClient.left, -hChild->rcClient.top);
      AfxInvalidate(hChild, &rcInClient, fErase);
      }
    }
  }

static BOOL NeedsPaint(HWND hWnd)
  {
  if (!(hWnd->dwStyle & WS_VISIBLE)) return FALSE;
  if (hWnd->fNcPaint || !IsRectEmpty(&hWnd->rcUpdate)) return TRUE;
  for (HWND hChild : hWnd->Children)
    if (NeedsPaint(hChild)) return TRUE;
  return FALSE;
  }

void AfxPaintWindow(HWND hWnd)
  {
  if (!AfxIsReallyVisible(hWnd) || hWnd->fNoRedraw) return;
  if (hWnd->fNcPaint)
    {
    hWnd->fNcPaint = FALSE;
    SendMessage(hWnd, WM_NCPAINT, 1, 0);
    if (!AfxIsLiveWindow(hWnd)) return;
    }
  if (!IsRectEmpty(&hWnd->rcUpdate))
    {
    // The update "region" is the union of the invalidated rects, so the
    // window paints more than was invalidated: the children in that bigger
    // area must paint again too (Win32 keeps exact regions)
    RECT rcUpdate = hWnd->rcUpdate;
    AfxInvalidate(hWnd, &rcUpdate, hWnd->fEraseBkgnd);
    SendMessage(hWnd, WM_PAINT, 0, 0);
    if (!AfxIsLiveWindow(hWnd)) return;
    // A window procedure that did not validate does not get WM_PAINT forever
    SetRectEmpty(&hWnd->rcUpdate);
    hWnd->fEraseBkgnd = FALSE;
    }
  // The children bottom-up: the top child is painted last
  std::vector<HWND> children = hWnd->Children;
  for (auto it = children.rbegin(); it != children.rend(); ++it)
    if (AfxIsLiveWindow(*it) && NeedsPaint(*it)) AfxPaintWindow(*it);
  AfxScreenChanged();
  }

void AfxPaintTopLevel(HWND hWnd)
  {
  AfxPaintWindow(hWnd);
  }

BOOL AfxPaintPending()
  {
  if (!g_fPaintPending)
    {
    // Non-client paints do not set the flag; look for them too
    BOOL fAny = FALSE;
    for (HWND hWnd : AfxTopLevelWindows())
      if (NeedsPaint(hWnd)) { fAny = TRUE; break; }
    if (!fAny) return FALSE;
    }
  g_fPaintPending = FALSE;
  BOOL fPainted = FALSE;
  std::vector<HWND> v = AfxTopLevelWindows();
  for (HWND hWnd : v)
    if (AfxIsLiveWindow(hWnd) && NeedsPaint(hWnd))
      {
      AfxPaintWindow(hWnd);
      fPainted = TRUE;
      }
  return fPainted;
  }

//==================================================================================
// Win32 painting entry points
//==================================================================================

HDC BeginPaint(HWND hWnd, LPPAINTSTRUCT lpPaint)
  {
  if (!AfxIsLiveWindow(hWnd) || !lpPaint) return NULL;
  memset(lpPaint, 0, sizeof(PAINTSTRUCT));
  RECT rcUpdate = hWnd->rcUpdate;
  BOOL fErase = hWnd->fEraseBkgnd;
  SetRectEmpty(&hWnd->rcUpdate);
  hWnd->fEraseBkgnd = FALSE;
  HDC hDC = AfxCreateWindowDC(hWnd, TRUE, &rcUpdate);
  lpPaint->hdc = hDC;
  lpPaint->rcPaint = rcUpdate;
  lpPaint->fErase = FALSE;
  if (fErase && hDC)
    lpPaint->fErase = !SendMessage(hWnd, WM_ERASEBKGND, (WPARAM)hDC, 0);
  return hDC;
  }

BOOL EndPaint(HWND, const PAINTSTRUCT *lpPaint)
  {
  if (lpPaint && lpPaint->hdc) AfxReleaseWindowDC(lpPaint->hdc);
  AfxScreenChanged();
  return TRUE;
  }

HDC GetDC(HWND hWnd)
  {
  // Port: the screen DC is a memory DC (GetDeviceCaps works on it)
  if (!hWnd) return CreateCompatibleDC(NULL);
  if (!AfxIsLiveWindow(hWnd)) return NULL;
  return AfxCreateWindowDC(hWnd, TRUE, NULL);
  }

HDC GetWindowDC(HWND hWnd)
  {
  if (!hWnd) return CreateCompatibleDC(NULL);
  if (!AfxIsLiveWindow(hWnd)) return NULL;
  return AfxCreateWindowDC(hWnd, FALSE, NULL);
  }

int ReleaseDC(HWND, HDC hDC)
  {
  if (!hDC) return 0;
  if (hDC->fMemory) DeleteDC(hDC);
  else AfxReleaseWindowDC(hDC);
  AfxScreenChanged();
  return 1;
  }

BOOL InvalidateRect(HWND hWnd, const RECT *lpRect, BOOL bErase)
  {
  if (!hWnd)
    {
    for (HWND h : AfxTopLevelWindows()) { h->fNcPaint = TRUE; AfxInvalidate(h, NULL, bErase); }
    return TRUE;
    }
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  AfxInvalidate(hWnd, lpRect, bErase);
  return TRUE;
  }

BOOL ValidateRect(HWND hWnd, const RECT *lpRect)
  {
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  if (!lpRect) { SetRectEmpty(&hWnd->rcUpdate); hWnd->fEraseBkgnd = FALSE; return TRUE; }
  RECT rc;
  // What is left of the update rect, as far as it is a rectangle
  if (SubtractRect(&rc, &hWnd->rcUpdate, lpRect)) hWnd->rcUpdate = rc;
  else SetRectEmpty(&hWnd->rcUpdate);
  return TRUE;
  }

// The bounding box of a region (NULLREGION if empty)
static int RgnBox(HRGN hRgn, RECT &rc)
  {
  SetRectEmpty(&rc);
  AfxRgn *pRgn = dynamic_cast<AfxRgn*>(AfxGdiLookup((HGDIOBJ)hRgn));
  if (!pRgn) return NULLREGION;
  for (const RECT &r : pRgn->Rects)
    {
    if (IsRectEmpty(&r)) continue;
    if (IsRectEmpty(&rc)) rc = r;
    else UnionRect(&rc, &rc, &r);
    }
  return IsRectEmpty(&rc) ? NULLREGION : SIMPLEREGION;
  }

BOOL InvalidateRgn(HWND hWnd, HRGN hRgn, BOOL bErase)
  {
  if (!hRgn) return InvalidateRect(hWnd, NULL, bErase);
  RECT rc;
  if (RgnBox(hRgn, rc) == NULLREGION) return TRUE;
  return InvalidateRect(hWnd, &rc, bErase);
  }

BOOL UpdateWindow(HWND hWnd)
  {
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  if (NeedsPaint(hWnd)) AfxPaintWindow(hWnd);
  return TRUE;
  }

BOOL RedrawWindow(HWND hWnd, const RECT *lprcUpdate, HRGN hrgnUpdate, UINT flags)
  {
  if (hWnd && !AfxIsLiveWindow(hWnd)) return FALSE;
  if (!hWnd)
    {
    for (HWND h : AfxTopLevelWindows()) RedrawWindow(h, lprcUpdate, hrgnUpdate, flags);
    return TRUE;
    }
  RECT rc;
  const RECT *prc = lprcUpdate;
  if (!prc && hrgnUpdate && RgnBox(hrgnUpdate, rc) != NULLREGION) prc = &rc;
  if (flags & RDW_INVALIDATE)
    {
    AfxInvalidate(hWnd, prc, (flags & RDW_ERASE) != 0);
    if (flags & RDW_FRAME) hWnd->fNcPaint = TRUE;
    }
  if (flags & RDW_VALIDATE)
    {
    ValidateRect(hWnd, prc);
    if (flags & RDW_NOFRAME) hWnd->fNcPaint = FALSE;
    }
  if (flags & (RDW_UPDATENOW | RDW_ERASENOW)) UpdateWindow(hWnd);
  AfxScreenChanged();
  return TRUE;
  }

BOOL GetUpdateRect(HWND hWnd, LPRECT lpRect, BOOL)
  {
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  if (lpRect) *lpRect = hWnd->rcUpdate;
  return !IsRectEmpty(&hWnd->rcUpdate);
  }

static HWND g_hLocked = NULL;

BOOL LockWindowUpdate(HWND hWndLock)
  {
  if (hWndLock)
    {
    if (g_hLocked && AfxIsLiveWindow(g_hLocked)) return FALSE;
    if (!AfxIsLiveWindow(hWndLock)) return FALSE;
    g_hLocked = hWndLock;
    hWndLock->fNoRedraw = TRUE;
    return TRUE;
    }
  if (AfxIsLiveWindow(g_hLocked))
    {
    g_hLocked->fNoRedraw = FALSE;
    g_hLocked->fNcPaint = TRUE;
    AfxInvalidate(g_hLocked, NULL, TRUE);
    }
  g_hLocked = NULL;
  return TRUE;
  }

//==================================================================================
// Non-client drawing
//==================================================================================

// Win95 raised frame: light/black outside, white/gray inside
static void DrawRaisedEdge(HDC hDC, RECT rc)
  {
  DrawEdge(hDC, &rc, EDGE_RAISED, BF_RECT);
  }

static void DrawCaptionButton(HDC hDC, RECT rc, int iHit, BOOL fPressed, BOOL fEnabled)
  {
  DrawEdge(hDC, &rc, fPressed ? EDGE_SUNKEN : EDGE_RAISED, BF_RECT | BF_MIDDLE);
  int dx = fPressed ? 1 : 0;
  COLORREF cr = fEnabled ? RGB(0, 0, 0) : AfxSysColorRef(COLOR_GRAYTEXT);
  if (iHit == HTCLOSE)
    {
    // The Win95 "x": two 2-pixel diagonals, 8x7
    int x0 = rc.left + 4 + dx, y0 = rc.top + 3 + dx;
    for (int i = 0; i < 7; i++)
      {
      SetPixel(hDC, x0 + i, y0 + i, cr); SetPixel(hDC, x0 + i + 1, y0 + i, cr);
      SetPixel(hDC, x0 + 6 - i, y0 + i, cr); SetPixel(hDC, x0 + 7 - i, y0 + i, cr);
      }
    if (!fEnabled)
      for (int i = 0; i < 7; i++) SetPixel(hDC, x0 + 8 - i, y0 + i + 1, RGB(255, 255, 255));
    }
  else if (iHit == HTHELP)
    {
    RECT rcText = rc;
    OffsetRect(&rcText, dx, dx);
    HGDIOBJ hOld = SelectObject(hDC, AfxGetDefaultGuiFont(TRUE));
    SetBkMode(hDC, TRANSPARENT);
    SetTextColor(hDC, cr);
    DrawText(hDC, "?", 1, &rcText, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(hDC, hOld);
    }
  }

void AfxDrawNonClient(HWND hWnd)
  {
  if (!AfxIsReallyVisible(hWnd)) return;
  AfxNCRects nc;
  AfxGetNCRects(hWnd, nc);
  if (nc.iFrame == 0 && nc.iEdge == 0 && IsRectEmpty(&nc.rcCaption) && IsRectEmpty(&nc.rcMenu)
      && IsRectEmpty(&nc.rcVScroll) && IsRectEmpty(&nc.rcHScroll))
    return;
  HDC hDC = AfxCreateWindowDC(hWnd, FALSE, NULL);
  if (!hDC) return;
  int ox = hWnd->rcWindow.left, oy = hWnd->rcWindow.top;
  auto Local = [ox, oy](RECT rc) { OffsetRect(&rc, -ox, -oy); return rc; };
  RECT rc = Local(hWnd->rcWindow);

  // Frame
  if (nc.iFrame == 1)
    {
    HBRUSH hbr = CreateSolidBrush(AfxSysColorRef(COLOR_WINDOWFRAME));
    FrameRect(hDC, &rc, hbr);
    DeleteObject(hbr);
    }
  else if (nc.iFrame >= 2)
    {
    DrawRaisedEdge(hDC, rc);
    RECT rcIn = rc;
    InflateRect(&rcIn, -2, -2);
    HBRUSH hbr = GetSysColorBrush(COLOR_3DFACE);
    for (int i = 2; i < nc.iFrame; i++)
      {
      FrameRect(hDC, &rcIn, hbr);
      InflateRect(&rcIn, -1, -1);
      }
    }
  InflateRect(&rc, -nc.iFrame, -nc.iFrame);

  // Caption
  if (!IsRectEmpty(&nc.rcCaption))
    {
    HWND hActive = GetActiveWindow();
    BOOL fActive = hActive == hWnd;
    // A window whose popup is active is drawn active too (menus, drop-down lists)
    if (!fActive && AfxIsLiveWindow(hActive) && hActive->pOwner == hWnd
        && (hActive->pClass->strName == "#32768" || hActive->pClass->strName == "ComboLBox"))
      fActive = TRUE;
    RECT rcCap = Local(nc.rcCaption);
    AfxFillSysColor(hDC, rcCap, fActive ? COLOR_ACTIVECAPTION : COLOR_INACTIVECAPTION);
    // The line between caption and the rest
    RECT rcLine = { rcCap.left, rcCap.bottom, rcCap.right, rcCap.bottom + 1 };
    AfxFillSysColor(hDC, rcLine, COLOR_3DFACE);
    RECT rcText = rcCap;
    rcText.left += 2;
    if (!IsRectEmpty(&nc.rcIcon))
      {
      HICON hIcon = hWnd->hIcon[0] ? hWnd->hIcon[0] : hWnd->hIcon[1];
      if (!hIcon) hIcon = hWnd->pClass->hIcon;
      if (hIcon)
        {
        RECT rcIcon = Local(nc.rcIcon);
        DrawIcon(hDC, rcIcon.left, rcIcon.top, hIcon);
        }
      rcText.left = Local(nc.rcIcon).right + 2;
      }
    if (!IsRectEmpty(&nc.rcHelpBtn)) rcText.right = Local(nc.rcHelpBtn).left - 2;
    else if (!IsRectEmpty(&nc.rcCloseBtn)) rcText.right = Local(nc.rcCloseBtn).left - 2;
    HGDIOBJ hOld = SelectObject(hDC, AfxGetDefaultGuiFont(TRUE));
    SetBkMode(hDC, TRANSPARENT);
    SetTextColor(hDC, AfxSysColorRef(fActive ? COLOR_CAPTIONTEXT : COLOR_INACTIVECAPTIONTEXT));
    DrawText(hDC, hWnd->strText.c_str(), -1, &rcText, DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX | DT_END_ELLIPSIS);
    SelectObject(hDC, hOld);
    if (!IsRectEmpty(&nc.rcCloseBtn))
      DrawCaptionButton(hDC, Local(nc.rcCloseBtn), HTCLOSE, AfxGetPressedCaptionButton(hWnd, HTCLOSE), TRUE);
    if (!IsRectEmpty(&nc.rcHelpBtn))
      DrawCaptionButton(hDC, Local(nc.rcHelpBtn), HTHELP, AfxGetPressedCaptionButton(hWnd, HTHELP), TRUE);
    rc.top += AFX_CYCAPTION;
    }

  // Menu bar
  if (!IsRectEmpty(&nc.rcMenu))
    {
    AfxDrawMenuBar(hWnd, hDC);
    rc.top = Local(nc.rcMenu).bottom;
    }

  // Client edges, outside in
  if (nc.iEdge)
    {
    RECT rcEdge = rc;
    if (nc.fBorderFlat)
      {
      HBRUSH hbr = CreateSolidBrush(AfxSysColorRef(COLOR_WINDOWFRAME));
      FrameRect(hDC, &rcEdge, hbr);
      DeleteObject(hbr);
      InflateRect(&rcEdge, -1, -1);
      }
    if (hWnd->dwExStyle & WS_EX_CLIENTEDGE)
      {
      DrawEdge(hDC, &rcEdge, EDGE_SUNKEN, BF_RECT);
      InflateRect(&rcEdge, -2, -2);
      }
    if (hWnd->dwExStyle & WS_EX_STATICEDGE)
      DrawEdge(hDC, &rcEdge, BDR_SUNKENOUTER, BF_RECT);
    }

  // Scroll bars
  BOOL fEnabled = !(hWnd->dwStyle & WS_DISABLED);
  if (!IsRectEmpty(&nc.rcVScroll))
    AfxScrollBarDraw(hDC, Local(nc.rcVScroll), TRUE, hWnd->siVert, fEnabled, AfxScrollBarPressedPart(hWnd, SB_VERT));
  if (!IsRectEmpty(&nc.rcHScroll))
    AfxScrollBarDraw(hDC, Local(nc.rcHScroll), FALSE, hWnd->siHorz, fEnabled, AfxScrollBarPressedPart(hWnd, SB_HORZ));
  if (!IsRectEmpty(&nc.rcSizeBox))
    AfxFillSysColor(hDC, Local(nc.rcSizeBox), COLOR_3DFACE);

  AfxReleaseWindowDC(hDC);
  AfxScreenChanged();
  }

//==================================================================================
// Scroll bars
//==================================================================================

static int ArrowSize(const RECT &rc, BOOL fVert)
  {
  int iLen = fVert ? rc.bottom - rc.top : rc.right - rc.left;
  int iThick = fVert ? rc.right - rc.left : rc.bottom - rc.top;
  return std::min(iThick, iLen / 2);
  }

static BOOL ScrollBarActive(const SCROLLINFO &si)
  {
  int iRange = si.nMax - si.nMin;
  if (iRange <= 0) return FALSE;
  if (si.nPage && (int)si.nPage > iRange) return FALSE;
  return TRUE;
  }

void AfxScrollBarThumb(const RECT &rc, BOOL fVert, const SCROLLINFO &si, int &iThumbPos, int &iThumbLen)
  {
  int iArrow = ArrowSize(rc, fVert);
  int iLen = fVert ? rc.bottom - rc.top : rc.right - rc.left;
  int iTrack = iLen - 2 * iArrow;
  iThumbPos = iThumbLen = 0;
  if (!ScrollBarActive(si) || iTrack < 8) return;
  int iRange = si.nMax - si.nMin + 1;
  if (si.nPage) iThumbLen = std::max<int>((int)((long long)iTrack * si.nPage / iRange), 8);
  else iThumbLen = std::min(iArrow, iTrack);
  if (iThumbLen > iTrack) iThumbLen = iTrack;
  int iMaxPos = si.nMax - std::max<int>((int)si.nPage - 1, 0);
  int iSpan = iMaxPos - si.nMin;
  int iPos = std::max(si.nMin, std::min(si.nPos, iMaxPos));
  iThumbPos = iArrow + (iSpan > 0 ? (int)((long long)(iTrack - iThumbLen) * (iPos - si.nMin) / iSpan) : 0);
  }

int AfxScrollBarHitTest(const RECT &rc, BOOL fVert, const SCROLLINFO &si, POINT pt)
  {
  if (!PtInRect(&rc, pt)) return SBP_NONE;
  int iArrow = ArrowSize(rc, fVert);
  int iOff = fVert ? pt.y - rc.top : pt.x - rc.left;
  int iLen = fVert ? rc.bottom - rc.top : rc.right - rc.left;
  if (iOff < iArrow) return SBP_LINEUP;
  if (iOff >= iLen - iArrow) return SBP_LINEDOWN;
  int iThumbPos, iThumbLen;
  AfxScrollBarThumb(rc, fVert, si, iThumbPos, iThumbLen);
  if (!iThumbLen) return SBP_NONE;
  if (iOff < iThumbPos) return SBP_PAGEUP;
  if (iOff >= iThumbPos + iThumbLen) return SBP_PAGEDOWN;
  return SBP_THUMB;
  }

// The Win95 track: a checker of white and the face colour (black when pressed)
static void DrawTrack(HDC hDC, const RECT &rc, BOOL fPressed)
  {
  if (IsRectEmpty(&rc)) return;
  AfxFillSysColor(hDC, rc, fPressed ? COLOR_3DDKSHADOW : COLOR_3DFACE);
  if (fPressed) return;
  COLORREF cr = AfxSysColorRef(COLOR_3DHILIGHT);
  for (int y = rc.top; y < rc.bottom; y++)
    for (int x = rc.left + ((rc.left + y) & 1); x < rc.right; x += 2)
      SetPixel(hDC, x, y, cr);
  }


void AfxScrollBarDraw(HDC hDC, const RECT &rc, BOOL fVert, const SCROLLINFO &si, BOOL fEnabled, int iPressed)
  {
  if (IsRectEmpty(&rc)) return;
  int iArrow = ArrowSize(rc, fVert);
  BOOL fActive = fEnabled && ScrollBarActive(si);
  RECT rcUp = rc, rcDown = rc, rcTrack = rc;
  if (fVert)
    {
    rcUp.bottom = rc.top + iArrow;
    rcDown.top = rc.bottom - iArrow;
    rcTrack.top = rcUp.bottom; rcTrack.bottom = rcDown.top;
    }
  else
    {
    rcUp.right = rc.left + iArrow;
    rcDown.left = rc.right - iArrow;
    rcTrack.left = rcUp.right; rcTrack.right = rcDown.left;
    }
  UINT nInactive = fActive ? 0 : DFCS_INACTIVE;
  AfxDrawScrollArrow(hDC, rcUp, (fVert ? DFCS_SCROLLUP : DFCS_SCROLLLEFT) | nInactive | (iPressed == SBP_LINEUP ? DFCS_PUSHED | DFCS_FLAT : 0));
  AfxDrawScrollArrow(hDC, rcDown, (fVert ? DFCS_SCROLLDOWN : DFCS_SCROLLRIGHT) | nInactive | (iPressed == SBP_LINEDOWN ? DFCS_PUSHED | DFCS_FLAT : 0));
  int iThumbPos, iThumbLen;
  AfxScrollBarThumb(rc, fVert, si, iThumbPos, iThumbLen);
  if (!fActive || !iThumbLen)
    {
    DrawTrack(hDC, rcTrack, FALSE);
    return;
    }
  RECT rcThumb = rc, rcPageUp = rcTrack, rcPageDown = rcTrack;
  if (fVert)
    {
    rcThumb.top = rc.top + iThumbPos; rcThumb.bottom = rcThumb.top + iThumbLen;
    rcPageUp.bottom = rcThumb.top; rcPageDown.top = rcThumb.bottom;
    }
  else
    {
    rcThumb.left = rc.left + iThumbPos; rcThumb.right = rcThumb.left + iThumbLen;
    rcPageUp.right = rcThumb.left; rcPageDown.left = rcThumb.right;
    }
  DrawTrack(hDC, rcPageUp, iPressed == SBP_PAGEUP);
  DrawTrack(hDC, rcPageDown, iPressed == SBP_PAGEDOWN);
  DrawEdge(hDC, &rcThumb, EDGE_RAISED, BF_RECT | BF_MIDDLE);
  }

SCROLLINFO *AfxGetScrollInfoPtr(HWND hWnd, int nBar)
  {
  if (!AfxIsLiveWindow(hWnd)) return NULL;
  switch (nBar)
    {
    case SB_HORZ: return &hWnd->siHorz;
    case SB_VERT: return &hWnd->siVert;
    case SB_CTL: return (hWnd->dwStyle & SBS_VERT) ? &hWnd->siVert : &hWnd->siHorz;
    }
  return NULL;
  }

namespace
  {
  struct SBTrack
    {
    HWND hWnd;
    int nBar;
    BOOL fVert;
    RECT rcBar;       // screen
    int iPart;
    int iThumbOffset; // mouse position within the thumb
    int iTrackPos;
    BOOL fInside;
    BOOL fDone;
    };

  void SBNotify(SBTrack &t, UINT nCode, int iPos)
    {
    UINT nMsg = t.fVert ? WM_VSCROLL : WM_HSCROLL;
    HWND hTarget = t.nBar == SB_CTL ? t.hWnd->pParent : t.hWnd;
    if (!AfxIsLiveWindow(hTarget)) return;
    SendMessage(hTarget, nMsg, MAKEWPARAM(nCode, (WORD)iPos), (LPARAM)(t.nBar == SB_CTL ? t.hWnd : NULL));
    }

  UINT PartCode(int iPart)
    {
    switch (iPart)
      {
      case SBP_LINEUP: return SB_LINEUP;
      case SBP_LINEDOWN: return SB_LINEDOWN;
      case SBP_PAGEUP: return SB_PAGEUP;
      case SBP_PAGEDOWN: return SB_PAGEDOWN;
      }
    return SB_ENDSCROLL;
    }

  void SBRedraw(SBTrack &t)
    {
    if (!AfxIsLiveWindow(t.hWnd)) return;
    if (t.nBar == SB_CTL) InvalidateRect(t.hWnd, NULL, FALSE);
    else t.hWnd->fNcPaint = TRUE;
    AfxScreenChanged();
    }

  int ThumbPosFromPoint(SBTrack &t, POINT pt)
    {
    SCROLLINFO *psi = AfxGetScrollInfoPtr(t.hWnd, t.nBar);
    int iArrow = ArrowSize(t.rcBar, t.fVert);
    int iLen = t.fVert ? t.rcBar.bottom - t.rcBar.top : t.rcBar.right - t.rcBar.left;
    int iThumbPos, iThumbLen;
    AfxScrollBarThumb(t.rcBar, t.fVert, *psi, iThumbPos, iThumbLen);
    int iTrack = iLen - 2 * iArrow - iThumbLen;
    int iOff = (t.fVert ? pt.y - t.rcBar.top : pt.x - t.rcBar.left) - t.iThumbOffset - iArrow;
    int iMaxPos = psi->nMax - std::max<int>((int)psi->nPage - 1, 0);
    if (iTrack <= 0) return psi->nMin;
    iOff = std::max(0, std::min(iOff, iTrack));
    return psi->nMin + (int)(((long long)iOff * (iMaxPos - psi->nMin) + iTrack / 2) / iTrack);
    }

  const UINT_PTR SBTimerID = 0xFFF0;

  BOOL SBTrackFilter(MSG &msg, void *pData)
    {
    SBTrack &t = *(SBTrack*)pData;
    if (!AfxIsLiveWindow(t.hWnd)) { t.fDone = TRUE; return FALSE; }
    SCROLLINFO *psi = AfxGetScrollInfoPtr(t.hWnd, t.nBar);
    switch (msg.message)
      {
      case WM_MOUSEMOVE:
        if (t.iPart == SBP_THUMB)
          {
          int iPos = ThumbPosFromPoint(t, msg.pt);
          if (iPos != t.iTrackPos)
            {
            t.iTrackPos = iPos;
            psi->nTrackPos = iPos;
            SBNotify(t, SB_THUMBTRACK, iPos);
            }
          }
        else
          {
          BOOL fInside = AfxScrollBarHitTest(t.rcBar, t.fVert, *psi, msg.pt) == t.iPart;
          if (fInside != t.fInside) { t.fInside = fInside; g_iSBPressedPart = fInside ? t.iPart : 0; SBRedraw(t); }
          }
        return TRUE;
      case WM_LBUTTONUP:
        if (t.iPart == SBP_THUMB) SBNotify(t, SB_THUMBPOSITION, t.iTrackPos);
        SBNotify(t, SB_ENDSCROLL, 0);
        t.fDone = TRUE;
        return TRUE;
      case WM_TIMER:
        if (msg.hwnd == t.hWnd && msg.wParam == SBTimerID)
          {
          SetTimer(t.hWnd, SBTimerID, 50, NULL);
          if (t.fInside && t.iPart != SBP_THUMB)
            {
            // Page clicks stop when the thumb reaches the mouse
            if (AfxScrollBarHitTest(t.rcBar, t.fVert, *psi, msg.pt) == t.iPart || t.iPart == SBP_LINEUP || t.iPart == SBP_LINEDOWN)
              SBNotify(t, PartCode(t.iPart), 0);
            }
          return TRUE;
          }
        return FALSE;
      case WM_KEYDOWN:
        if (msg.wParam == VK_ESCAPE) { t.fDone = TRUE; return TRUE; }
        return FALSE;
      case WM_CANCELMODE:
        t.fDone = TRUE;
        return FALSE;
      }
    if (msg.message >= WM_MOUSEFIRST && msg.message <= WM_MOUSELAST) return TRUE;
    return FALSE;
    }
  }

void AfxScrollBarTrack(HWND hWnd, int nBar, const RECT &rcBarScreen, POINT ptScreen)
  {
  SCROLLINFO *psi = AfxGetScrollInfoPtr(hWnd, nBar);
  if (!psi) return;
  BOOL fVert = nBar == SB_VERT || (nBar == SB_CTL && (hWnd->dwStyle & SBS_VERT));
  if (!ScrollBarActive(*psi) || (hWnd->dwStyle & WS_DISABLED)) return;
  SBTrack t;
  t.hWnd = hWnd; t.nBar = nBar; t.fVert = fVert; t.rcBar = rcBarScreen;
  t.iPart = AfxScrollBarHitTest(rcBarScreen, fVert, *psi, ptScreen);
  t.iThumbOffset = 0; t.iTrackPos = psi->nPos; t.fInside = TRUE; t.fDone = FALSE;
  if (t.iPart == SBP_NONE) return;
  if (t.iPart == SBP_THUMB)
    {
    int iThumbPos, iThumbLen;
    AfxScrollBarThumb(rcBarScreen, fVert, *psi, iThumbPos, iThumbLen);
    t.iThumbOffset = (fVert ? ptScreen.y - rcBarScreen.top : ptScreen.x - rcBarScreen.left) - iThumbPos;
    psi->nTrackPos = psi->nPos;
    }
  g_hSBPressed = hWnd; g_nSBPressedBar = nBar; g_iSBPressedPart = t.iPart;
  SBRedraw(t);
  SetCapture(hWnd);
  if (t.iPart != SBP_THUMB)
    {
    SBNotify(t, PartCode(t.iPart), 0);
    SetTimer(hWnd, SBTimerID, 400, NULL);
    }
  AfxTrackLoop(SBTrackFilter, &t, &t.fDone);
  if (AfxIsLiveWindow(hWnd)) KillTimer(hWnd, SBTimerID);
  if (GetCapture() == hWnd) ReleaseCapture();
  g_hSBPressed = NULL; g_nSBPressedBar = 0; g_iSBPressedPart = 0;
  SBRedraw(t);
  }

// The pressed part of a window's scroll bar, for drawing
int AfxScrollBarPressedPart(HWND hWnd, int nBar)
  {
  return (hWnd == g_hSBPressed && nBar == g_nSBPressedBar) ? g_iSBPressedPart : 0;
  }
