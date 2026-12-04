/* Port: scroll bars: the SCROLLBAR class, the scroll API and CScrollBar (package A) */

/* The scroll bars of windows with WS_HSCROLL/WS_VSCROLL (drawn and tracked
   in the non-client area, winpaint.cpp) and SCROLLBAR controls share
   SCROLLINFO and the Win95 drawing. SetScrollInfo hides a window's bar
   that is not needed unless SIF_DISABLENOSCROLL, as in Win32. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

#include <algorithm>

//==================================================================================
// The scroll API
//==================================================================================

static BOOL IsBarNeeded(const SCROLLINFO &si)
  {
  int iRange = si.nMax - si.nMin;
  if (iRange <= 0) return FALSE;
  if (si.nPage && (int)si.nPage > iRange) return FALSE;
  return TRUE;
  }

static void RedrawBar(HWND hWnd, int nBar)
  {
  if (nBar == SB_CTL) InvalidateRect(hWnd, NULL, FALSE);
  else { hWnd->fNcPaint = TRUE; AfxScreenChanged(); }
  }

int SetScrollInfo(HWND hwnd, int nBar, LPCSCROLLINFO lpsi, BOOL redraw)
  {
  SCROLLINFO *psi = AfxGetScrollInfoPtr(hwnd, nBar);
  if (!psi || !lpsi) return 0;
  if (lpsi->fMask & SIF_RANGE) { psi->nMin = lpsi->nMin; psi->nMax = lpsi->nMax; }
  if (lpsi->fMask & SIF_PAGE) psi->nPage = lpsi->nPage;
  if (lpsi->fMask & SIF_POS) psi->nPos = lpsi->nPos;
  // The position stays in its range
  int iMaxPos = psi->nMax - std::max<int>((int)psi->nPage - 1, 0);
  if (psi->nPos > iMaxPos) psi->nPos = iMaxPos;
  if (psi->nPos < psi->nMin) psi->nPos = psi->nMin;
  if (nBar != SB_CTL && (lpsi->fMask & (SIF_RANGE | SIF_PAGE)))
    {
    // A window's bar that is not needed goes away (or is disabled)
    BOOL fNeeded = IsBarNeeded(*psi);
    DWORD dwBit = nBar == SB_HORZ ? WS_HSCROLL : WS_VSCROLL;
    if (!fNeeded && !(lpsi->fMask & SIF_DISABLENOSCROLL) && (hwnd->dwStyle & dwBit)) ShowScrollBar(hwnd, nBar, FALSE);
    else if ((fNeeded || (lpsi->fMask & SIF_DISABLENOSCROLL)) && !(hwnd->dwStyle & dwBit)) ShowScrollBar(hwnd, nBar, TRUE);
    }
  if (redraw) RedrawBar(hwnd, nBar);
  return psi->nPos;
  }

BOOL GetScrollInfo(HWND hwnd, int nBar, LPSCROLLINFO lpsi)
  {
  SCROLLINFO *psi = AfxGetScrollInfoPtr(hwnd, nBar);
  if (!psi || !lpsi) return FALSE;
  if (lpsi->fMask & SIF_RANGE) { lpsi->nMin = psi->nMin; lpsi->nMax = psi->nMax; }
  if (lpsi->fMask & SIF_PAGE) lpsi->nPage = psi->nPage;
  if (lpsi->fMask & SIF_POS) lpsi->nPos = psi->nPos;
  if (lpsi->fMask & SIF_TRACKPOS) lpsi->nTrackPos = psi->nTrackPos;
  return TRUE;
  }

int SetScrollPos(HWND hWnd, int nBar, int nPos, BOOL bRedraw)
  {
  SCROLLINFO *psi = AfxGetScrollInfoPtr(hWnd, nBar);
  if (!psi) return 0;
  int iOld = psi->nPos;
  SCROLLINFO si = { sizeof(si), SIF_POS, 0, 0, 0, nPos, 0 };
  SetScrollInfo(hWnd, nBar, &si, bRedraw);
  return iOld;
  }

int GetScrollPos(HWND hWnd, int nBar)
  {
  SCROLLINFO *psi = AfxGetScrollInfoPtr(hWnd, nBar);
  return psi ? psi->nPos : 0;
  }

BOOL SetScrollRange(HWND hWnd, int nBar, int nMinPos, int nMaxPos, BOOL bRedraw)
  {
  SCROLLINFO *psi = AfxGetScrollInfoPtr(hWnd, nBar);
  if (!psi) return FALSE;
  SCROLLINFO si = { sizeof(si), SIF_RANGE, nMinPos, nMaxPos, 0, 0, 0 };
  SetScrollInfo(hWnd, nBar, &si, bRedraw);
  return TRUE;
  }

BOOL GetScrollRange(HWND hWnd, int nBar, LPINT lpMinPos, LPINT lpMaxPos)
  {
  SCROLLINFO *psi = AfxGetScrollInfoPtr(hWnd, nBar);
  if (!psi) return FALSE;
  if (lpMinPos) *lpMinPos = psi->nMin;
  if (lpMaxPos) *lpMaxPos = psi->nMax;
  return TRUE;
  }

BOOL ShowScrollBar(HWND hWnd, int wBar, BOOL bShow)
  {
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  if (wBar == SB_CTL)
    {
    ShowWindow(hWnd, bShow ? SW_SHOW : SW_HIDE);
    return TRUE;
    }
  DWORD dwBits = 0;
  if (wBar == SB_HORZ || wBar == SB_BOTH) dwBits |= WS_HSCROLL;
  if (wBar == SB_VERT || wBar == SB_BOTH) dwBits |= WS_VSCROLL;
  DWORD dwStyle = bShow ? (hWnd->dwStyle | dwBits) : (hWnd->dwStyle & ~dwBits);
  if (dwStyle == hWnd->dwStyle) return TRUE;
  RECT rcOldClient = hWnd->rcClient;
  SetWindowLong(hWnd, GWL_STYLE, (LONG)dwStyle);
  hWnd->fNcPaint = TRUE;
  AfxInvalidate(hWnd, NULL, TRUE);
  // The client area changed size
  if (!EqualRect(&rcOldClient, &hWnd->rcClient))
    SendMessage(hWnd, WM_SIZE, SIZE_RESTORED, MAKELPARAM(hWnd->rcClient.right - hWnd->rcClient.left, hWnd->rcClient.bottom - hWnd->rcClient.top));
  return TRUE;
  }

// Port: the arrows of a window's own bars cannot be disabled one by one;
// SCROLLBAR controls are enabled or disabled as a whole
BOOL EnableScrollBar(HWND hWnd, UINT wSBflags, UINT wArrows)
  {
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  if (wSBflags == SB_CTL) EnableWindow(hWnd, wArrows != ESB_DISABLE_BOTH);
  return TRUE;
  }

// The window content is drawn again rather than moved; child windows move
int ScrollWindowEx(HWND hWnd, int dx, int dy, const RECT *prcScroll, const RECT *prcClip, HRGN, LPRECT prcUpdate, UINT flags)
  {
  if (!AfxIsLiveWindow(hWnd)) return ERROR;
  if (flags & SW_SCROLLCHILDREN)
    {
    std::vector<HWND> children = hWnd->Children;
    for (HWND hChild : children)
      {
      if (!AfxIsLiveWindow(hChild)) continue;
      RECT rc = hChild->rcWindow;
      OffsetRect(&rc, -hWnd->rcClient.left, -hWnd->rcClient.top);
      if (prcScroll)
        {
        RECT rcTest;
        if (!IntersectRect(&rcTest, &rc, prcScroll)) continue;
        }
      SetWindowPos(hChild, NULL, rc.left + dx, rc.top + dy, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
      }
    }
  RECT rcUpdate;
  GetClientRect(hWnd, &rcUpdate);
  if (prcScroll) IntersectRect(&rcUpdate, &rcUpdate, prcScroll);
  if (prcClip) IntersectRect(&rcUpdate, &rcUpdate, prcClip);
  if (prcUpdate) *prcUpdate = rcUpdate;
  if (flags & SW_INVALIDATE) InvalidateRect(hWnd, &rcUpdate, (flags & SW_ERASE) != 0);
  else InvalidateRect(hWnd, &rcUpdate, TRUE);
  return SIMPLEREGION;
  }

BOOL ScrollWindow(HWND hWnd, int XAmount, int YAmount, const RECT *lpRect, const RECT *lpClipRect)
  {
  // Without a scroll rect the children move too
  return ScrollWindowEx(hWnd, XAmount, YAmount, lpRect, lpClipRect, NULL, NULL,
                        SW_INVALIDATE | SW_ERASE | (lpRect ? 0 : SW_SCROLLCHILDREN)) != ERROR;
  }

//==================================================================================
// The SCROLLBAR class
//==================================================================================

LRESULT CALLBACK AfxScrollBarWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  BOOL fVert = (hWnd->dwStyle & SBS_VERT) != 0;
  switch (nMsg)
    {
    case WM_GETDLGCODE:
      return DLGC_WANTARROWS;
    case WM_ERASEBKGND:
      return 1;
    case WM_PAINT:
      {
      PAINTSTRUCT ps;
      HDC hDC = BeginPaint(hWnd, &ps);
      if (hDC)
        {
        RECT rc;
        GetClientRect(hWnd, &rc);
        // Win32 asks the parent; the bar draws itself
        AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_SCROLLBAR);
        SCROLLINFO *psi = AfxGetScrollInfoPtr(hWnd, SB_CTL);
        AfxScrollBarDraw(hDC, rc, fVert, *psi, !(hWnd->dwStyle & WS_DISABLED), AfxScrollBarPressedPart(hWnd, SB_CTL));
        }
      EndPaint(hWnd, &ps);
      return 0;
      }
    case WM_ENABLE:
      InvalidateRect(hWnd, NULL, FALSE);
      return 0;
    case WM_LBUTTONDOWN: case WM_LBUTTONDBLCLK:
      {
      POINT pt = { GET_X_LPARAM(lParam) + hWnd->rcClient.left, GET_Y_LPARAM(lParam) + hWnd->rcClient.top };
      AfxScrollBarTrack(hWnd, SB_CTL, hWnd->rcClient, pt);
      return 0;
      }
    case WM_KEYDOWN:
      {
      UINT nCode = (UINT)-1;
      switch (wParam)
        {
        case VK_UP: case VK_LEFT: nCode = SB_LINEUP; break;
        case VK_DOWN: case VK_RIGHT: nCode = SB_LINEDOWN; break;
        case VK_PRIOR: nCode = SB_PAGEUP; break;
        case VK_NEXT: nCode = SB_PAGEDOWN; break;
        case VK_HOME: nCode = SB_TOP; break;
        case VK_END: nCode = SB_BOTTOM; break;
        }
      if (nCode != (UINT)-1 && hWnd->pParent)
        {
        UINT nMsgScroll = fVert ? WM_VSCROLL : WM_HSCROLL;
        SendMessage(hWnd->pParent, nMsgScroll, MAKEWPARAM(nCode, 0), (LPARAM)hWnd);
        if (AfxIsLiveWindow(hWnd)) SendMessage(hWnd->pParent, nMsgScroll, MAKEWPARAM(SB_ENDSCROLL, 0), (LPARAM)hWnd);
        }
      return 0;
      }
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }

//==================================================================================
// CScrollBar
//==================================================================================

BOOL CScrollBar::Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID)
  {
  CWnd *pWnd = this;
  return pWnd->Create("SCROLLBAR", NULL, dwStyle, rect, pParentWnd, nID);
  }

CScrollBar::~CScrollBar()
  {
  DestroyWindow();
  }

int CScrollBar::GetScrollPos() const
  {
  return ::GetScrollPos(m_hWnd, SB_CTL);
  }

int CScrollBar::SetScrollPos(int nPos, BOOL bRedraw)
  {
  return ::SetScrollPos(m_hWnd, SB_CTL, nPos, bRedraw);
  }

void CScrollBar::GetScrollRange(LPINT lpMinPos, LPINT lpMaxPos) const
  {
  ::GetScrollRange(m_hWnd, SB_CTL, lpMinPos, lpMaxPos);
  }

void CScrollBar::SetScrollRange(int nMinPos, int nMaxPos, BOOL bRedraw)
  {
  ::SetScrollRange(m_hWnd, SB_CTL, nMinPos, nMaxPos, bRedraw);
  }

void CScrollBar::ShowScrollBar(BOOL bShow)
  {
  ::ShowScrollBar(m_hWnd, SB_CTL, bShow);
  }

BOOL CScrollBar::EnableScrollBar(UINT nArrowFlags)
  {
  return ::EnableScrollBar(m_hWnd, SB_CTL, nArrowFlags);
  }
