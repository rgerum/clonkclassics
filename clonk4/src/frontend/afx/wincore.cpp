/* Port: the window manager of the mini MFC (package A) */

/* Win32 USER windows on the internal window tree (afxwnd_impl.h, AFX.md
   "Window model"): window classes, CreateWindowEx/DestroyWindow, the
   window tree and z-order, geometry and the non-client metrics of the
   Win95 look, styles, text, focus, capture and activation, and
   DefWindowProc. Messages and input are in winmsg.cpp, painting in
   winpaint.cpp, the SDL window in winsdl.cpp. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

#include <SDL.h>

#include <algorithm>
#include <set>

//==================================================================================
// State
//==================================================================================

namespace
  {
  std::vector<AfxWndClass*> &Classes() { static std::vector<AfxWndClass*> v; return v; }
  std::set<HWND> &LiveWindows() { static std::set<HWND> s; return s; }
  HWND g_hFocus = NULL;
  HWND g_hActive = NULL;
  HWND g_hCapture = NULL;
  // The CWnd that the next CreateWindowEx attaches (AfxHookWindowCreate)
  CWnd *g_pWndInit = NULL;
  }

std::vector<HWND> &AfxTopLevelWindows()
  {
  static std::vector<HWND> v;
  return v;
  }

BOOL AfxIsLiveWindow(HWND hWnd)
  {
  return hWnd != NULL && LiveWindows().count(hWnd) != 0;
  }

BOOL IsWindow(HWND hWnd)
  {
  return AfxIsLiveWindow(hWnd);
  }

HWND AfxTopLevel(HWND hWnd)
  {
  while (hWnd && hWnd->pParent) hWnd = hWnd->pParent;
  return hWnd;
  }

BOOL AfxIsSelfOrChild(HWND hAncestor, HWND hWnd)
  {
  if (!hAncestor) return FALSE;
  for (; hWnd; hWnd = hWnd->pParent)
    if (hWnd == hAncestor) return TRUE;
  return FALSE;
  }

BOOL AfxIsReallyVisible(HWND hWnd)
  {
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  for (; hWnd; hWnd = hWnd->pParent)
    if (!(hWnd->dwStyle & WS_VISIBLE)) return FALSE;
  return TRUE;
  }

static BOOL IsDialogClass(HWND hWnd)
  {
  return hWnd->fDialog || (hWnd->pClass && hWnd->pClass->strName == "#32770");
  }

//==================================================================================
// Window classes
//==================================================================================

static AfxWndClass *FindClass(LPCSTR lpszClassName)
  {
  if (!lpszClassName) return NULL;
  if (IS_INTRESOURCE(lpszClassName))
    {
    // Atoms of the predefined classes (DLGITEMTEMPLATE)
    static const char *Atoms[] = { "Button", "Edit", "Static", "ListBox", "ScrollBar", "ComboBox" };
    WORD w = (WORD)(UINT_PTR)lpszClassName;
    if (w >= 0x80 && w <= 0x85) lpszClassName = Atoms[w - 0x80];
    else if (w == 32770) lpszClassName = "#32770";
    else return NULL;
    }
  for (AfxWndClass *pClass : Classes())
    if (AfxStrEqualNoCase(pClass->strName.c_str(), lpszClassName)) return pClass;
  return NULL;
  }

const AfxWndClass *AfxFindWndClass(LPCSTR lpszClassName)
  {
  return FindClass(lpszClassName);
  }

ATOM RegisterClass(const WNDCLASS *lpWndClass)
  {
  if (!lpWndClass || !lpWndClass->lpszClassName) return 0;
  // Win32 refuses a second registration of the same name
  if (FindClass(lpWndClass->lpszClassName)) return 0;
  AfxWndClass *pClass = new AfxWndClass;
  pClass->strName = lpWndClass->lpszClassName;
  pClass->style = lpWndClass->style;
  pClass->lpfnWndProc = lpWndClass->lpfnWndProc;
  pClass->cbWndExtra = lpWndClass->cbWndExtra;
  pClass->hInstance = lpWndClass->hInstance;
  pClass->hIcon = lpWndClass->hIcon;
  pClass->hCursor = lpWndClass->hCursor;
  pClass->hbrBackground = lpWndClass->hbrBackground;
  Classes().push_back(pClass);
  return (ATOM)(0xC000 + Classes().size());
  }

BOOL UnregisterClass(LPCSTR lpClassName, HINSTANCE)
  {
  AfxWndClass *pClass = FindClass(lpClassName);
  if (!pClass) return FALSE;
  // Port: classes stay registered while windows may still use them;
  // the frontend never unregisters a class it still needs
  for (HWND hWnd : LiveWindows())
    if (hWnd->pClass == pClass) return FALSE;
  Classes().erase(std::find(Classes().begin(), Classes().end(), pClass));
  delete pClass;
  return TRUE;
  }

BOOL GetClassInfo(HINSTANCE, LPCSTR lpClassName, LPWNDCLASS lpWndClass)
  {
  AfxWndClass *pClass = FindClass(lpClassName);
  if (!pClass || !lpWndClass) return FALSE;
  memset(lpWndClass, 0, sizeof(WNDCLASS));
  lpWndClass->style = pClass->style;
  lpWndClass->lpfnWndProc = pClass->lpfnWndProc;
  lpWndClass->cbWndExtra = pClass->cbWndExtra;
  lpWndClass->hInstance = pClass->hInstance;
  lpWndClass->hIcon = pClass->hIcon;
  lpWndClass->hCursor = pClass->hCursor;
  lpWndClass->hbrBackground = pClass->hbrBackground;
  lpWndClass->lpszClassName = pClass->strName.c_str();
  return TRUE;
  }

int GetClassName(HWND hWnd, LPSTR lpClassName, int nMaxCount)
  {
  if (!AfxIsLiveWindow(hWnd) || !lpClassName || nMaxCount < 1) return 0;
  strncpy(lpClassName, hWnd->pClass->strName.c_str(), nMaxCount - 1);
  lpClassName[nMaxCount - 1] = 0;
  return (int)strlen(lpClassName);
  }

//==================================================================================
// Non-client metrics (Win95 classic)
//==================================================================================

BOOL AfxHasCaption(HWND hWnd)
  {
  return !hWnd->pParent && !AfxIsDesktopWnd(hWnd) && (hWnd->dwStyle & WS_CAPTION) == WS_CAPTION;
  }

static void NCLayout(HWND hWnd, const RECT &rcWindow, AfxNCRects &nc, RECT &rcClient)
  {
  memset(&nc, 0, sizeof(nc));
  RECT rc = rcWindow;
  DWORD dwStyle = hWnd->dwStyle, dwExStyle = hWnd->dwExStyle;
  if (!hWnd->pParent)
    {
    if (AfxIsDesktopWnd(hWnd))
      {
      // Port: the desktop window is shown without frame and caption (the
      // OS window has them); only its menu bar is drawn
      if (hWnd->hMenu)
        {
        SetRect(&nc.rcMenu, rc.left, rc.top, rc.right, rc.top + AFX_CYMENU);
        rc.top += AFX_CYMENU;
        }
      }
    else
      {
      if (dwStyle & WS_THICKFRAME) nc.iFrame = AFX_CXFRAME;
      else if ((dwStyle & WS_DLGFRAME) || (dwExStyle & WS_EX_DLGMODALFRAME)) nc.iFrame = AFX_CXDLGFRAME;
      else if (dwStyle & WS_BORDER) nc.iFrame = 1;
      InflateRect(&rc, -nc.iFrame, -nc.iFrame);
      if ((dwStyle & WS_CAPTION) == WS_CAPTION)
        {
        SetRect(&nc.rcCaption, rc.left, rc.top, rc.right, rc.top + AFX_CYCAPTION - 1);
        // Caption buttons: 16x14, 2 pixels from the top and right
        int x = nc.rcCaption.right - 2;
        if (dwStyle & WS_SYSMENU)
          {
          SetRect(&nc.rcCloseBtn, x - 16, nc.rcCaption.top + 2, x, nc.rcCaption.top + 16);
          x -= 18;
          if (dwExStyle & WS_EX_CONTEXTHELP)
            SetRect(&nc.rcHelpBtn, x - 16, nc.rcCaption.top + 2, x, nc.rcCaption.top + 16);
          if (!(dwExStyle & WS_EX_DLGMODALFRAME))
            SetRect(&nc.rcIcon, nc.rcCaption.left + 2, nc.rcCaption.top + 1, nc.rcCaption.left + 18, nc.rcCaption.top + 17);
          }
        rc.top += AFX_CYCAPTION;
        }
      if (hWnd->hMenu)
        {
        SetRect(&nc.rcMenu, rc.left, rc.top, rc.right, rc.top + AFX_CYMENU);
        rc.top += AFX_CYMENU;
        }
      }
    }
  else
    {
    // Child windows: WS_BORDER is a flat black line, WS_DLGFRAME a 3D frame
    if ((dwStyle & WS_CAPTION) == WS_BORDER) { nc.iEdge += 1; nc.fBorderFlat = TRUE; }
    else if (dwStyle & WS_DLGFRAME) nc.iFrame = AFX_CXDLGFRAME;
    InflateRect(&rc, -nc.iFrame, -nc.iFrame);
    }
  if (dwExStyle & WS_EX_CLIENTEDGE) nc.iEdge += AFX_CXEDGE;
  if (dwExStyle & WS_EX_STATICEDGE) nc.iEdge += 1;
  InflateRect(&rc, -nc.iEdge, -nc.iEdge);
  // Scroll bars
  BOOL fV = (dwStyle & WS_VSCROLL) != 0, fH = (dwStyle & WS_HSCROLL) != 0;
  if (fV && rc.right - rc.left >= AFX_CXVSCROLL)
    {
    SetRect(&nc.rcVScroll, rc.right - AFX_CXVSCROLL, rc.top, rc.right, rc.bottom - (fH ? AFX_CYHSCROLL : 0));
    rc.right -= AFX_CXVSCROLL;
    }
  if (fH && rc.bottom - rc.top >= AFX_CYHSCROLL)
    {
    SetRect(&nc.rcHScroll, rc.left, rc.bottom - AFX_CYHSCROLL, rc.right, rc.bottom);
    rc.bottom -= AFX_CYHSCROLL;
    if (fV) SetRect(&nc.rcSizeBox, nc.rcVScroll.left, nc.rcHScroll.top, nc.rcVScroll.right, nc.rcHScroll.bottom);
    }
  if (rc.right < rc.left) rc.right = rc.left;
  if (rc.bottom < rc.top) rc.bottom = rc.top;
  rcClient = rc;
  }

void AfxCalcClientRect(HWND hWnd, const RECT &rcWindow, RECT &rcClient)
  {
  AfxNCRects nc;
  NCLayout(hWnd, rcWindow, nc, rcClient);
  }

void AfxGetNCRects(HWND hWnd, AfxNCRects &nc)
  {
  RECT rcClient;
  NCLayout(hWnd, hWnd->rcWindow, nc, rcClient);
  }

BOOL AdjustWindowRectEx(LPRECT lpRect, DWORD dwStyle, BOOL bMenu, DWORD dwExStyle)
  {
  if (!lpRect) return FALSE;
  // Top-level metrics (the dialog templates and CalcWindowRect use it)
  int iFrame = 0;
  if (dwStyle & WS_THICKFRAME) iFrame = AFX_CXFRAME;
  else if ((dwStyle & WS_DLGFRAME) || (dwExStyle & WS_EX_DLGMODALFRAME)) iFrame = AFX_CXDLGFRAME;
  else if (dwStyle & WS_BORDER) iFrame = 1;
  if (dwStyle & WS_CHILD)
    {
    iFrame = ((dwStyle & WS_CAPTION) == WS_BORDER) ? 1 : ((dwStyle & WS_DLGFRAME) ? AFX_CXDLGFRAME : 0);
    }
  int iEdge = 0;
  if (dwExStyle & WS_EX_CLIENTEDGE) iEdge += AFX_CXEDGE;
  if (dwExStyle & WS_EX_STATICEDGE) iEdge += 1;
  InflateRect(lpRect, iFrame + iEdge, iFrame + iEdge);
  if (!(dwStyle & WS_CHILD) && (dwStyle & WS_CAPTION) == WS_CAPTION) lpRect->top -= AFX_CYCAPTION;
  if (bMenu) lpRect->top -= AFX_CYMENU;
  return TRUE;
  }

static void UpdateClientRect(HWND hWnd)
  {
  AfxCalcClientRect(hWnd, hWnd->rcWindow, hWnd->rcClient);
  }

//==================================================================================
// The desktop window
//==================================================================================

HWND AfxGetDesktopWnd()
  {
  for (HWND hWnd : AfxTopLevelWindows())
    if (!hWnd->pOwner && (hWnd->dwStyle & WS_VISIBLE) && !hWnd->fDestroying)
      return hWnd;
  return NULL;
  }

BOOL AfxIsDesktopWnd(HWND hWnd)
  {
  return hWnd && hWnd == AfxGetDesktopWnd();
  }

static HWND g_hLastDesktop = NULL;

static void OffsetWindowTree(HWND hWnd, int dx, int dy)
  {
  OffsetRect(&hWnd->rcWindow, dx, dy);
  OffsetRect(&hWnd->rcClient, dx, dy);
  for (HWND hChild : hWnd->Children) OffsetWindowTree(hChild, dx, dy);
  }

// Port: the desktop window sits at (0,0) without frame. When another window
// becomes the desktop window, its client area is kept and its window rect
// is laid out again; the old one gets its frame back.
void AfxDesktopChanged()
  {
  HWND hDesktop = AfxGetDesktopWnd();
  if (hDesktop != g_hLastDesktop)
    {
    HWND hOld = g_hLastDesktop;
    g_hLastDesktop = hDesktop;
    if (AfxIsLiveWindow(hOld))
      {
      // Give the old desktop window its frame back around its client area
      RECT rc = hOld->rcClient;
      AdjustWindowRectEx(&rc, hOld->dwStyle, hOld->hMenu != NULL, hOld->dwExStyle);
      RECT rcOldClient = hOld->rcClient;
      hOld->rcWindow = rc;
      UpdateClientRect(hOld);
      int cdx = hOld->rcClient.left - rcOldClient.left, cdy = hOld->rcClient.top - rcOldClient.top;
      for (HWND hChild : hOld->Children) OffsetWindowTree(hChild, cdx, cdy);
      if (hOld->pSurface) AfxSurfaceResize(hOld->pSurface, rc.right - rc.left, rc.bottom - rc.top);
      hOld->fNcPaint = TRUE;
      AfxInvalidate(hOld, NULL, TRUE);
      }
    }
  if (hDesktop)
    {
    // Keep the client size; frame and caption go
    int cx = hDesktop->rcClient.right - hDesktop->rcClient.left;
    int cy = hDesktop->rcClient.bottom - hDesktop->rcClient.top;
    RECT rcNew = { 0, 0, cx, cy + (hDesktop->hMenu ? AFX_CYMENU : 0) };
    if (!EqualRect(&rcNew, &hDesktop->rcWindow))
      {
      RECT rcOldClient = hDesktop->rcClient;
      hDesktop->rcWindow = rcNew;
      UpdateClientRect(hDesktop);
      int cdx = hDesktop->rcClient.left - rcOldClient.left, cdy = hDesktop->rcClient.top - rcOldClient.top;
      for (HWND hChild : hDesktop->Children) OffsetWindowTree(hChild, cdx, cdy);
      if (hDesktop->pSurface) AfxSurfaceResize(hDesktop->pSurface, rcNew.right, rcNew.bottom);
      hDesktop->fNcPaint = TRUE;
      AfxInvalidate(hDesktop, NULL, TRUE);
      }
    }
  AfxUpdateMainWindow();
  AfxScreenChanged();
  }

//==================================================================================
// Creating and destroying
//==================================================================================

void AFXAPI AfxHookWindowCreate(CWnd *pWnd)
  {
  g_pWndInit = pWnd;
  }

BOOL AFXAPI AfxUnhookWindowCreate()
  {
  if (g_pWndInit != NULL)
    {
    g_pWndInit = NULL;
    return FALSE; // the hook was not consumed: creation failed
    }
  return TRUE;
  }

// MFC's _AfxCbtFilterHook (HCBT_CREATEWND): attach the hooked CWnd and
// subclass the window to AfxWndProc before it sees WM_NCCREATE
static void CbtCreateWnd(HWND hWnd)
  {
  CWnd *pWndInit = g_pWndInit;
  if (!pWndInit) return;
  g_pWndInit = NULL;
  pWndInit->Attach(hWnd);
  pWndInit->PreSubclassWindow();
  WNDPROC *pOldWndProc = CWndPeer::SuperWndProcAddr(pWndInit);
  WNDPROC oldWndProc = hWnd->pfnWndProc;
  hWnd->pfnWndProc = AfxGetAfxWndProc();
  if (oldWndProc != AfxGetAfxWndProc()) *pOldWndProc = oldWndProc;
  }

HWND CreateWindowEx(DWORD dwExStyle, LPCSTR lpClassName, LPCSTR lpWindowName, DWORD dwStyle,
                    int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu,
                    HINSTANCE hInstance, LPVOID lpParam)
  {
  AfxWndClass *pClass = FindClass(lpClassName);
  if (!pClass) return NULL;
  if ((dwStyle & WS_CHILD) && !AfxIsLiveWindow(hWndParent)) return NULL;
  if (hWndParent && !AfxIsLiveWindow(hWndParent)) hWndParent = NULL;

  HWND hWnd = new HWND__;
  hWnd->pClass = pClass;
  hWnd->pfnWndProc = pClass->lpfnWndProc;
  hWnd->pfnDlgProc = NULL;
  hWnd->pParent = NULL;
  hWnd->pOwner = NULL;
  hWnd->dwStyle = dwStyle;
  hWnd->dwExStyle = dwExStyle;
  hWnd->nID = 0;
  hWnd->hInstance = hInstance;
  memset(&hWnd->rcWindow, 0, sizeof(RECT));
  memset(&hWnd->rcClient, 0, sizeof(RECT));
  if (lpWindowName && !IS_INTRESOURCE(lpWindowName)) hWnd->strText = lpWindowName;
  hWnd->hFont = NULL;
  hWnd->hIcon[0] = hWnd->hIcon[1] = NULL;
  hWnd->hMenu = NULL;
  hWnd->lUserData = 0;
  hWnd->lMsgResult = 0;
  hWnd->lDlgUser = 0;
  hWnd->Extra.assign(pClass->cbWndExtra / 4 + 1, 0);
  hWnd->pCtrlData = NULL;
  hWnd->pCWnd = NULL;
  SetRectEmpty(&hWnd->rcUpdate);
  hWnd->fEraseBkgnd = FALSE;
  hWnd->fNcPaint = TRUE;
  hWnd->fNoRedraw = FALSE;
  hWnd->fDestroying = FALSE;
  hWnd->fDialog = FALSE;
  hWnd->iDlgResult = 0;
  hWnd->fEndDialog = FALSE;
  hWnd->pDefButton = NULL;
  hWnd->pLastFocus = NULL;
  memset(&hWnd->siHorz, 0, sizeof(SCROLLINFO));
  memset(&hWnd->siVert, 0, sizeof(SCROLLINFO));
  hWnd->siHorz.cbSize = hWnd->siVert.cbSize = sizeof(SCROLLINFO);
  hWnd->siHorz.nMax = hWnd->siVert.nMax = 100;
  hWnd->pSurface = NULL;

  // Not visible yet; WS_VISIBLE is applied after WM_CREATE
  BOOL fVisible = (dwStyle & WS_VISIBLE) != 0;
  hWnd->dwStyle &= ~WS_VISIBLE;
  if (nWidth < 0) nWidth = 0;
  if (nHeight < 0) nHeight = 0;

  if (dwStyle & WS_CHILD)
    {
    hWnd->pParent = hWndParent;
    hWnd->nID = (UINT_PTR)hMenu;
    SetRect(&hWnd->rcWindow, X, Y, X + nWidth, Y + nHeight);
    OffsetRect(&hWnd->rcWindow, hWndParent->rcClient.left, hWndParent->rcClient.top);
    // The first created child is on top: new children go to the bottom
    hWndParent->Children.push_back(hWnd);
    }
  else
    {
    // The owner of a top-level window is the top-level window of hWndParent
    hWnd->pOwner = AfxTopLevel(hWndParent);
    hWnd->hMenu = hMenu;
    if (hMenu && !IsMenu(hMenu)) hWnd->hMenu = NULL;
    SetRect(&hWnd->rcWindow, X, Y, X + nWidth, Y + nHeight);
    hWnd->pSurface = AfxSurfaceCreate(std::max(nWidth, 1), std::max(nHeight, 1));
    AfxTopLevelWindows().push_back(hWnd);
    }
  UpdateClientRect(hWnd);
  LiveWindows().insert(hWnd);

  // MFC's CBT hook
  CbtCreateWnd(hWnd);

  CREATESTRUCT cs;
  cs.lpCreateParams = lpParam;
  cs.hInstance = hInstance;
  cs.hMenu = hMenu;
  cs.hwndParent = hWndParent;
  cs.cx = nWidth; cs.cy = nHeight; cs.x = X; cs.y = Y;
  cs.style = (LONG)dwStyle;
  cs.lpszName = lpWindowName;
  cs.lpszClass = lpClassName;
  cs.dwExStyle = dwExStyle;
  if (!SendMessage(hWnd, WM_NCCREATE, 0, (LPARAM)&cs))
    {
    DestroyWindow(hWnd);
    return NULL;
    }
  if (!AfxIsLiveWindow(hWnd)) return NULL;
  if (SendMessage(hWnd, WM_CREATE, 0, (LPARAM)&cs) == -1)
    {
    DestroyWindow(hWnd);
    return NULL;
    }
  if (!AfxIsLiveWindow(hWnd)) return NULL;
  // Win32 sends WM_SIZE and WM_MOVE after WM_CREATE
  SendMessage(hWnd, WM_SIZE, SIZE_RESTORED, MAKELPARAM(hWnd->rcClient.right - hWnd->rcClient.left, hWnd->rcClient.bottom - hWnd->rcClient.top));
  POINT ptClient = { hWnd->rcClient.left, hWnd->rcClient.top };
  if (hWnd->pParent) { ptClient.x -= hWnd->pParent->rcClient.left; ptClient.y -= hWnd->pParent->rcClient.top; }
  SendMessage(hWnd, WM_MOVE, 0, MAKELPARAM(ptClient.x, ptClient.y));
  if (!AfxIsLiveWindow(hWnd)) return NULL;
  if ((dwStyle & WS_CHILD) && !(dwExStyle & WS_EX_NOPARENTNOTIFY))
    SendMessage(hWndParent, WM_PARENTNOTIFY, MAKEWPARAM(WM_CREATE, hWnd->nID), (LPARAM)hWnd);
  if (!AfxIsLiveWindow(hWnd)) return NULL;
  if (fVisible) ShowWindow(hWnd, SW_SHOW);
  return hWnd;
  }

static void SendDestroy(HWND hWnd)
  {
  SendMessage(hWnd, WM_DESTROY, 0, 0);
  std::vector<HWND> children = hWnd->Children;
  for (HWND hChild : children)
    if (AfxIsLiveWindow(hChild) && !hChild->fDestroying)
      {
      hChild->fDestroying = TRUE;
      SendDestroy(hChild);
      }
  }

static void FreeWindow(HWND hWnd)
  {
  std::vector<HWND> children = hWnd->Children;
  for (HWND hChild : children)
    if (AfxIsLiveWindow(hChild)) FreeWindow(hChild);
  if (!AfxIsLiveWindow(hWnd)) return;
  SendMessage(hWnd, WM_NCDESTROY, 0, 0);
  AfxKillTimersFor(hWnd);
  AfxRemoveMessagesFor(hWnd);
  AfxForgetTempWnd(hWnd);
  if (hWnd->pCWnd && hWnd->pCWnd->m_hWnd == hWnd) hWnd->pCWnd->m_hWnd = NULL; // not detached in WM_NCDESTROY
  if (g_hFocus == hWnd) g_hFocus = NULL;
  if (g_hCapture == hWnd) g_hCapture = NULL;
  if (g_hActive == hWnd) g_hActive = NULL;
  if (hWnd->pParent)
    {
    std::vector<HWND> &v = hWnd->pParent->Children;
    v.erase(std::remove(v.begin(), v.end(), hWnd), v.end());
    if (hWnd->pParent->pDefButton == hWnd) hWnd->pParent->pDefButton = NULL;
    if (hWnd->pParent->pLastFocus == hWnd) hWnd->pParent->pLastFocus = NULL;
    }
  else
    {
    std::vector<HWND> &v = AfxTopLevelWindows();
    v.erase(std::remove(v.begin(), v.end(), hWnd), v.end());
    }
  // Dialogs that remember this window
  for (HWND h : LiveWindows())
    {
    if (h->pDefButton == hWnd) h->pDefButton = NULL;
    if (h->pLastFocus == hWnd) h->pLastFocus = NULL;
    if (h->pOwner == hWnd) h->pOwner = NULL;
    }
  LiveWindows().erase(hWnd);
  if (hWnd->pSurface) AfxSurfaceDestroy(hWnd->pSurface);
  delete hWnd;
  }

BOOL DestroyWindow(HWND hWnd)
  {
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  if (hWnd->fDestroying) return TRUE;
  // Owned windows go first
  if (!hWnd->pParent)
    {
    std::vector<HWND> owned;
    for (HWND h : AfxTopLevelWindows()) if (h->pOwner == hWnd) owned.push_back(h);
    for (HWND h : owned) DestroyWindow(h);
    if (!AfxIsLiveWindow(hWnd) || hWnd->fDestroying) return TRUE;
    }
  // Hide it (this also moves activation and focus away)
  if (hWnd->dwStyle & WS_VISIBLE)
    SetWindowPos(hWnd, NULL, 0, 0, 0, 0, SWP_HIDEWINDOW | SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER);
  if (!AfxIsLiveWindow(hWnd)) return TRUE;
  hWnd->fDestroying = TRUE;
  if (AfxIsSelfOrChild(hWnd, g_hCapture)) ReleaseCapture();
  if (AfxIsSelfOrChild(hWnd, g_hFocus))
    {
    HWND hParent = hWnd->pParent;
    g_hFocus = NULL;
    if (hParent && AfxIsLiveWindow(hParent) && !hParent->fDestroying) SetFocus(hParent);
    }
  if (hWnd->pParent && !(hWnd->dwExStyle & WS_EX_NOPARENTNOTIFY) && !hWnd->pParent->fDestroying)
    SendMessage(hWnd->pParent, WM_PARENTNOTIFY, MAKEWPARAM(WM_DESTROY, hWnd->nID), (LPARAM)hWnd);
  BOOL fTopLevel = !hWnd->pParent;
  if (fTopLevel && g_hActive == hWnd) AfxActivateOtherWindow(hWnd);
  SendDestroy(hWnd);
  FreeWindow(hWnd);
  if (fTopLevel) AfxDesktopChanged();
  AfxScreenChanged();
  return TRUE;
  }

//==================================================================================
// Tree
//==================================================================================

BOOL IsChild(HWND hWndParent, HWND hWnd)
  {
  if (!AfxIsLiveWindow(hWndParent) || !AfxIsLiveWindow(hWnd)) return FALSE;
  for (HWND h = hWnd->pParent; h; h = h->pParent)
    if (h == hWndParent) return TRUE;
  return FALSE;
  }

HWND GetParent(HWND hWnd)
  {
  if (!AfxIsLiveWindow(hWnd)) return NULL;
  if (hWnd->dwStyle & WS_CHILD) return hWnd->pParent;
  // A top-level window with WS_POPUP: the owner
  if (hWnd->dwStyle & WS_POPUP) return hWnd->pOwner;
  return NULL;
  }

HWND SetParent(HWND hWndChild, HWND hWndNewParent)
  {
  if (!AfxIsLiveWindow(hWndChild) || !hWndChild->pParent || !AfxIsLiveWindow(hWndNewParent)) return NULL;
  HWND hOld = hWndChild->pParent;
  if (hOld == hWndNewParent) return hOld;
  BOOL fVisible = (hWndChild->dwStyle & WS_VISIBLE) != 0;
  if (fVisible) ShowWindow(hWndChild, SW_HIDE);
  // Keep the position relative to the parent's client area
  int dx = hWndNewParent->rcClient.left - hOld->rcClient.left;
  int dy = hWndNewParent->rcClient.top - hOld->rcClient.top;
  std::vector<HWND> &v = hOld->Children;
  v.erase(std::remove(v.begin(), v.end(), hWndChild), v.end());
  hWndChild->pParent = hWndNewParent;
  hWndNewParent->Children.insert(hWndNewParent->Children.begin(), hWndChild);
  OffsetWindowTree(hWndChild, dx, dy);
  if (fVisible) ShowWindow(hWndChild, SW_SHOWNA);
  return hOld;
  }

HWND GetWindow(HWND hWnd, UINT uCmd)
  {
  if (!AfxIsLiveWindow(hWnd)) return NULL;
  if (uCmd == GW_CHILD) return hWnd->Children.empty() ? NULL : hWnd->Children.front();
  if (uCmd == GW_OWNER) return hWnd->pParent ? NULL : hWnd->pOwner;
  // Siblings: children of the parent top first; top-level windows top first
  std::vector<HWND> list;
  if (hWnd->pParent) list = hWnd->pParent->Children;
  else
    {
    list = AfxTopLevelWindows();
    std::reverse(list.begin(), list.end());
    }
  auto it = std::find(list.begin(), list.end(), hWnd);
  if (it == list.end()) return NULL;
  switch (uCmd)
    {
    case GW_HWNDFIRST: return list.front();
    case GW_HWNDLAST: return list.back();
    case GW_HWNDNEXT: return (it + 1 == list.end()) ? NULL : *(it + 1);
    case GW_HWNDPREV: return (it == list.begin()) ? NULL : *(it - 1);
    }
  return NULL;
  }

HWND GetTopWindow(HWND hWnd)
  {
  if (!hWnd)
    {
    std::vector<HWND> &v = AfxTopLevelWindows();
    return v.empty() ? NULL : v.back();
    }
  return GetWindow(hWnd, GW_CHILD);
  }

// Port: the desktop is not a window; GetDesktopWindow returns NULL, which
// the window functions treat as the screen
HWND GetDesktopWindow()
  {
  return NULL;
  }

static BOOL IsOwnedBy(HWND hWnd, HWND hOwner)
  {
  for (HWND h = hWnd->pOwner; h; h = h->pOwner)
    if (h == hOwner) return TRUE;
  return FALSE;
  }

HWND GetLastActivePopup(HWND hWnd)
  {
  if (!AfxIsLiveWindow(hWnd)) return NULL;
  if (g_hActive && IsOwnedBy(g_hActive, hWnd)) return g_hActive;
  std::vector<HWND> &v = AfxTopLevelWindows();
  for (auto it = v.rbegin(); it != v.rend(); ++it)
    if (((*it)->dwStyle & WS_VISIBLE) && !((*it)->dwStyle & WS_DISABLED) && IsOwnedBy(*it, hWnd))
      return *it;
  return hWnd;
  }

BOOL EnumChildWindows(HWND hWndParent, WNDENUMPROC lpEnumFunc, LPARAM lParam)
  {
  if (!lpEnumFunc) return FALSE;
  std::vector<HWND> list;
  if (!hWndParent) list = AfxTopLevelWindows();
  else if (AfxIsLiveWindow(hWndParent))
    {
    // All descendants, depth first
    std::vector<HWND> stack(hWndParent->Children.rbegin(), hWndParent->Children.rend());
    while (!stack.empty())
      {
      HWND h = stack.back(); stack.pop_back();
      list.push_back(h);
      for (auto it = h->Children.rbegin(); it != h->Children.rend(); ++it) stack.push_back(*it);
      }
    }
  for (HWND h : list)
    if (AfxIsLiveWindow(h) && !lpEnumFunc(h, lParam)) break;
  return TRUE;
  }

//==================================================================================
// Hit testing
//==================================================================================

static HWND ChildFromPoint(HWND hParent, POINT pt, BOOL fSkipDisabled, int *piHitTest)
  {
  // Children top first; WM_NCHITTEST HTTRANSPARENT passes to the next one
  for (HWND hChild : hParent->Children)
    {
    if (!(hChild->dwStyle & WS_VISIBLE) || !PtInRect(&hChild->rcWindow, pt)) continue;
    if (fSkipDisabled && (hChild->dwStyle & WS_DISABLED)) continue;
    HWND hDeeper = PtInRect(&hChild->rcClient, pt) ? ChildFromPoint(hChild, pt, fSkipDisabled, piHitTest) : NULL;
    if (hDeeper) return hDeeper;
    int iHit = (int)SendMessage(hChild, WM_NCHITTEST, 0, MAKELPARAM(pt.x, pt.y));
    if (iHit == HTTRANSPARENT) continue;
    if (piHitTest) *piHitTest = iHit;
    return hChild;
    }
  return NULL;
  }

HWND AfxWindowFromPoint(POINT ptScreen, int *piHitTest)
  {
  std::vector<HWND> v = AfxTopLevelWindows();
  for (auto it = v.rbegin(); it != v.rend(); ++it)
    {
    HWND hTop = *it;
    if (!(hTop->dwStyle & WS_VISIBLE) || hTop->fDestroying || !PtInRect(&hTop->rcWindow, ptScreen)) continue;
    // Disabled children are skipped: their parent gets the input
    HWND hChild = PtInRect(&hTop->rcClient, ptScreen) ? ChildFromPoint(hTop, ptScreen, TRUE, piHitTest) : NULL;
    if (hChild) return hChild;
    if (piHitTest) *piHitTest = (int)SendMessage(hTop, WM_NCHITTEST, 0, MAKELPARAM(ptScreen.x, ptScreen.y));
    return hTop;
    }
  if (piHitTest) *piHitTest = HTNOWHERE;
  return NULL;
  }

HWND WindowFromPoint(POINT Point)
  {
  return AfxWindowFromPoint(Point, NULL);
  }

HWND ChildWindowFromPoint(HWND hWndParent, POINT Point)
  {
  // Point in client coordinates of hWndParent; disabled and hidden windows count too
  if (!AfxIsLiveWindow(hWndParent)) return NULL;
  POINT pt = { Point.x + hWndParent->rcClient.left, Point.y + hWndParent->rcClient.top };
  if (!PtInRect(&hWndParent->rcWindow, pt)) return NULL;
  for (HWND hChild : hWndParent->Children)
    if (PtInRect(&hChild->rcWindow, pt)) return hChild;
  return hWndParent;
  }

//==================================================================================
// Window data
//==================================================================================

LONG_PTR GetWindowLongPtr(HWND hWnd, int nIndex)
  {
  if (!AfxIsLiveWindow(hWnd)) return 0;
  switch (nIndex)
    {
    case GWL_WNDPROC: return (LONG_PTR)hWnd->pfnWndProc;
    case GWL_HINSTANCE: return (LONG_PTR)hWnd->hInstance;
    case GWL_HWNDPARENT: return (LONG_PTR)(hWnd->pParent ? hWnd->pParent : hWnd->pOwner);
    case GWL_ID: return (LONG_PTR)hWnd->nID;
    case GWL_STYLE: return (LONG_PTR)(LONG)hWnd->dwStyle;
    case GWL_EXSTYLE: return (LONG_PTR)(LONG)hWnd->dwExStyle;
    case GWL_USERDATA: return hWnd->lUserData;
    }
  if (nIndex < 0) return 0;
  if (IsDialogClass(hWnd))
    {
    if (nIndex == DWL_MSGRESULT) return hWnd->lMsgResult;
    if (nIndex == DWL_DLGPROC) return (LONG_PTR)hWnd->pfnDlgProc;
    if (nIndex == DWL_USER) return hWnd->lDlgUser;
    }
  size_t i = (size_t)nIndex / 4;
  return i < hWnd->Extra.size() ? hWnd->Extra[i] : 0;
  }

LONG_PTR SetWindowLongPtr(HWND hWnd, int nIndex, LONG_PTR dwNewLong)
  {
  if (!AfxIsLiveWindow(hWnd)) return 0;
  LONG_PTR lOld = GetWindowLongPtr(hWnd, nIndex);
  switch (nIndex)
    {
    case GWL_WNDPROC: hWnd->pfnWndProc = (WNDPROC)dwNewLong; return lOld;
    case GWL_HINSTANCE: hWnd->hInstance = (HINSTANCE)dwNewLong; return lOld;
    case GWL_HWNDPARENT:
      if (!hWnd->pParent) hWnd->pOwner = AfxTopLevel((HWND)dwNewLong);
      return lOld;
    case GWL_ID: hWnd->nID = (UINT_PTR)dwNewLong; return lOld;
    case GWL_STYLE:
      {
      DWORD dwOld = hWnd->dwStyle;
      DWORD dwNew = (DWORD)dwNewLong;
      SendMessage(hWnd, WM_STYLECHANGING, GWL_STYLE, 0);
      // WS_VISIBLE and WS_DISABLED change state without the usual messages, as in Win32
      hWnd->dwStyle = dwNew;
      UpdateClientRect(hWnd);
      SendMessage(hWnd, WM_STYLECHANGED, GWL_STYLE, 0);
      if ((dwOld ^ dwNew) & WS_VISIBLE)
        {
        if (hWnd->pParent) AfxInvalidate(hWnd->pParent, NULL, TRUE);
        if (!hWnd->pParent) AfxDesktopChanged();
        }
      AfxScreenChanged();
      return lOld;
      }
    case GWL_EXSTYLE:
      SendMessage(hWnd, WM_STYLECHANGING, GWL_EXSTYLE, 0);
      hWnd->dwExStyle = (DWORD)dwNewLong;
      UpdateClientRect(hWnd);
      SendMessage(hWnd, WM_STYLECHANGED, GWL_EXSTYLE, 0);
      return lOld;
    case GWL_USERDATA: hWnd->lUserData = dwNewLong; return lOld;
    }
  if (nIndex < 0) return 0;
  if (IsDialogClass(hWnd))
    {
    if (nIndex == DWL_MSGRESULT) { hWnd->lMsgResult = dwNewLong; return lOld; }
    if (nIndex == DWL_DLGPROC) { hWnd->pfnDlgProc = (DLGPROC)dwNewLong; return lOld; }
    if (nIndex == DWL_USER) { hWnd->lDlgUser = dwNewLong; return lOld; }
    }
  size_t i = (size_t)nIndex / 4;
  if (i >= hWnd->Extra.size()) hWnd->Extra.resize(i + 1, 0);
  hWnd->Extra[i] = dwNewLong;
  return lOld;
  }

LONG GetWindowLong(HWND hWnd, int nIndex)
  {
  return (LONG)GetWindowLongPtr(hWnd, nIndex);
  }

LONG SetWindowLong(HWND hWnd, int nIndex, LONG dwNewLong)
  {
  // Port: pointer values (GWL_WNDPROC, DWL_DLGPROC) need SetWindowLongPtr
  return (LONG)SetWindowLongPtr(hWnd, nIndex, (LONG_PTR)dwNewLong);
  }

int GetWindowText(HWND hWnd, LPSTR lpString, int nMaxCount)
  {
  if (!lpString || nMaxCount < 1) return 0;
  lpString[0] = 0;
  if (!AfxIsLiveWindow(hWnd)) return 0;
  return (int)SendMessage(hWnd, WM_GETTEXT, nMaxCount, (LPARAM)lpString);
  }

int GetWindowTextLength(HWND hWnd)
  {
  if (!AfxIsLiveWindow(hWnd)) return 0;
  return (int)SendMessage(hWnd, WM_GETTEXTLENGTH, 0, 0);
  }

BOOL SetWindowText(HWND hWnd, LPCSTR lpString)
  {
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  return (BOOL)SendMessage(hWnd, WM_SETTEXT, 0, (LPARAM)(lpString ? lpString : ""));
  }

int GetDlgCtrlID(HWND hWnd)
  {
  if (!AfxIsLiveWindow(hWnd) || !hWnd->pParent) return 0;
  return (int)hWnd->nID;
  }

HMENU GetMenu(HWND hWnd)
  {
  if (!AfxIsLiveWindow(hWnd) || hWnd->pParent) return NULL;
  return hWnd->hMenu;
  }

BOOL SetMenu(HWND hWnd, HMENU hMenu)
  {
  if (!AfxIsLiveWindow(hWnd) || hWnd->pParent) return FALSE;
  if (hMenu && !IsMenu(hMenu)) return FALSE;
  // The client area keeps its place on the screen; the window grows
  RECT rcOldClient = hWnd->rcClient;
  BOOL fHad = hWnd->hMenu != NULL;
  hWnd->hMenu = hMenu;
  if (fHad != (hMenu != NULL))
    {
    if (hMenu) hWnd->rcWindow.bottom += AFX_CYMENU;
    else hWnd->rcWindow.bottom -= AFX_CYMENU;
    UpdateClientRect(hWnd);
    int cdx = hWnd->rcClient.left - rcOldClient.left, cdy = hWnd->rcClient.top - rcOldClient.top;
    for (HWND hChild : hWnd->Children) OffsetWindowTree(hChild, cdx, cdy);
    if (hWnd->pSurface) AfxSurfaceResize(hWnd->pSurface, hWnd->rcWindow.right - hWnd->rcWindow.left, hWnd->rcWindow.bottom - hWnd->rcWindow.top);
    AfxInvalidate(hWnd, NULL, TRUE);
    SendMessage(hWnd, WM_SIZE, SIZE_RESTORED, MAKELPARAM(hWnd->rcClient.right - hWnd->rcClient.left, hWnd->rcClient.bottom - hWnd->rcClient.top));
    }
  hWnd->fNcPaint = TRUE;
  if (AfxIsDesktopWnd(hWnd)) AfxDesktopChanged();
  AfxScreenChanged();
  return TRUE;
  }

BOOL DrawMenuBar(HWND hWnd)
  {
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  hWnd->fNcPaint = TRUE;
  AfxScreenChanged();
  return TRUE;
  }

// Port: there is no system menu
HMENU GetSystemMenu(HWND, BOOL)
  {
  return NULL;
  }

//==================================================================================
// Geometry
//==================================================================================

BOOL GetWindowRect(HWND hWnd, LPRECT lpRect)
  {
  if (!lpRect) return FALSE;
  if (!hWnd)
    {
    SetRect(lpRect, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN));
    return TRUE;
    }
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  *lpRect = hWnd->rcWindow;
  return TRUE;
  }

BOOL GetClientRect(HWND hWnd, LPRECT lpRect)
  {
  if (!lpRect) return FALSE;
  if (!hWnd) return GetWindowRect(NULL, lpRect);
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  SetRect(lpRect, 0, 0, hWnd->rcClient.right - hWnd->rcClient.left, hWnd->rcClient.bottom - hWnd->rcClient.top);
  return TRUE;
  }

BOOL ClientToScreen(HWND hWnd, LPPOINT lpPoint)
  {
  if (!lpPoint) return FALSE;
  if (!hWnd) return TRUE;
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  lpPoint->x += hWnd->rcClient.left;
  lpPoint->y += hWnd->rcClient.top;
  return TRUE;
  }

BOOL ScreenToClient(HWND hWnd, LPPOINT lpPoint)
  {
  if (!lpPoint) return FALSE;
  if (!hWnd) return TRUE;
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  lpPoint->x -= hWnd->rcClient.left;
  lpPoint->y -= hWnd->rcClient.top;
  return TRUE;
  }

int MapWindowPoints(HWND hWndFrom, HWND hWndTo, LPPOINT lpPoints, UINT cPoints)
  {
  int dx = 0, dy = 0;
  if (AfxIsLiveWindow(hWndFrom)) { dx += hWndFrom->rcClient.left; dy += hWndFrom->rcClient.top; }
  if (AfxIsLiveWindow(hWndTo)) { dx -= hWndTo->rcClient.left; dy -= hWndTo->rcClient.top; }
  for (UINT i = 0; i < cPoints; i++) { lpPoints[i].x += dx; lpPoints[i].y += dy; }
  return MAKELONG((WORD)(short)dx, (WORD)(short)dy);
  }

int GetSystemMetrics(int nIndex)
  {
  switch (nIndex)
    {
    case SM_CXSCREEN: case SM_CXFULLSCREEN:
      {
      HWND hDesktop = AfxGetDesktopWnd();
      // Port: before the first window is shown, a 640x480 screen
      return hDesktop ? hDesktop->rcWindow.right - hDesktop->rcWindow.left : 640;
      }
    case SM_CYSCREEN: case SM_CYFULLSCREEN:
      {
      HWND hDesktop = AfxGetDesktopWnd();
      return hDesktop ? hDesktop->rcWindow.bottom - hDesktop->rcWindow.top : 480;
      }
    case SM_CXVSCROLL: case SM_CXHSCROLL: return AFX_CXVSCROLL;
    case SM_CYHSCROLL: case SM_CYVSCROLL: return AFX_CYHSCROLL;
    case SM_CYVTHUMB: case SM_CXHTHUMB: return 16;
    case SM_CYCAPTION: return AFX_CYCAPTION;
    case SM_CXBORDER: case SM_CYBORDER: return 1;
    case SM_CXDLGFRAME: case SM_CYDLGFRAME: return AFX_CXDLGFRAME;
    case SM_CXFRAME: case SM_CYFRAME: return AFX_CXFRAME;
    case SM_CXEDGE: case SM_CYEDGE: return AFX_CXEDGE;
    case SM_CXICON: case SM_CYICON: case SM_CXCURSOR: case SM_CYCURSOR: return 32;
    case SM_CXSMICON: case SM_CYSMICON: return 16;
    case SM_CYMENU: return AFX_CYMENU;
    case SM_CXDOUBLECLK: case SM_CYDOUBLECLK: return 4;
    }
  return 0;
  }

// Sets rcWindow (screen) and everything that follows from it
static void SetWindowRectInternal(HWND hWnd, const RECT &rcNew)
  {
  RECT rcOldClient = hWnd->rcClient;
  hWnd->rcWindow = rcNew;
  UpdateClientRect(hWnd);
  int cdx = hWnd->rcClient.left - rcOldClient.left, cdy = hWnd->rcClient.top - rcOldClient.top;
  for (HWND hChild : hWnd->Children) OffsetWindowTree(hChild, cdx, cdy);
  if (hWnd->pSurface)
    AfxSurfaceResize(hWnd->pSurface, std::max<int>(rcNew.right - rcNew.left, 1), std::max<int>(rcNew.bottom - rcNew.top, 1));
  }

static void InvalidateParentArea(HWND hWnd, const RECT &rcScreen)
  {
  if (hWnd->pParent)
    {
    RECT rc = rcScreen;
    OffsetRect(&rc, -hWnd->pParent->rcClient.left, -hWnd->pParent->rcClient.top);
    AfxInvalidate(hWnd->pParent, &rc, TRUE);
    }
  AfxScreenChanged();
  }

static void FocusAwayFromHidden(HWND hWnd)
  {
  if (g_hFocus && AfxIsSelfOrChild(hWnd, g_hFocus))
    {
    HWND hParent = hWnd->pParent;
    SetFocus(hParent);
    }
  }

BOOL SetWindowPos(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags)
  {
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  // The desktop window stays at (0,0)
  if (AfxIsDesktopWnd(hWnd) && !(uFlags & SWP_HIDEWINDOW)) { X = 0; Y = 0; }
  WINDOWPOS wp;
  wp.hwnd = hWnd;
  wp.hwndInsertAfter = hWndInsertAfter;
  RECT rcOld = hWnd->rcWindow;
  POINT ptOld = { rcOld.left, rcOld.top };
  if (hWnd->pParent) { ptOld.x -= hWnd->pParent->rcClient.left; ptOld.y -= hWnd->pParent->rcClient.top; }
  wp.x = (uFlags & SWP_NOMOVE) ? ptOld.x : X;
  wp.y = (uFlags & SWP_NOMOVE) ? ptOld.y : Y;
  wp.cx = (uFlags & SWP_NOSIZE) ? rcOld.right - rcOld.left : std::max(cx, 0);
  wp.cy = (uFlags & SWP_NOSIZE) ? rcOld.bottom - rcOld.top : std::max(cy, 0);
  wp.flags = uFlags;
  SendMessage(hWnd, WM_WINDOWPOSCHANGING, 0, (LPARAM)&wp);
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  uFlags = wp.flags;
  BOOL fWasVisible = AfxIsReallyVisible(hWnd);

  // Hiding first
  if ((uFlags & SWP_HIDEWINDOW) && (hWnd->dwStyle & WS_VISIBLE))
    {
    hWnd->dwStyle &= ~WS_VISIBLE;
    if (fWasVisible) InvalidateParentArea(hWnd, rcOld);
    if (!hWnd->pParent)
      {
      if (g_hActive == hWnd) AfxActivateOtherWindow(hWnd);
      AfxDesktopChanged();
      }
    FocusAwayFromHidden(hWnd);
    }

  // Position and size
  RECT rcNew;
  rcNew.left = wp.x; rcNew.top = wp.y;
  if (hWnd->pParent) { rcNew.left += hWnd->pParent->rcClient.left; rcNew.top += hWnd->pParent->rcClient.top; }
  if (AfxIsDesktopWnd(hWnd)) { rcNew.left = 0; rcNew.top = 0; }
  rcNew.right = rcNew.left + wp.cx;
  rcNew.bottom = rcNew.top + wp.cy;
  BOOL fMoved = rcNew.left != rcOld.left || rcNew.top != rcOld.top;
  BOOL fSized = (rcNew.right - rcNew.left) != (rcOld.right - rcOld.left) || (rcNew.bottom - rcNew.top) != (rcOld.bottom - rcOld.top);
  if (fMoved || fSized || (uFlags & SWP_FRAMECHANGED))
    {
    SetWindowRectInternal(hWnd, rcNew);
    if (AfxIsReallyVisible(hWnd) && !(uFlags & SWP_NOREDRAW))
      {
      InvalidateParentArea(hWnd, rcOld);
      hWnd->fNcPaint = TRUE;
      AfxInvalidate(hWnd, NULL, TRUE);
      }
    if (AfxIsDesktopWnd(hWnd)) AfxDesktopChanged();
    }

  // z-order
  if (!(uFlags & SWP_NOZORDER))
    {
    if (hWnd->pParent)
      {
      std::vector<HWND> &v = hWnd->pParent->Children;
      v.erase(std::remove(v.begin(), v.end(), hWnd), v.end());
      if (hWndInsertAfter == HWND_TOP || hWndInsertAfter == HWND_TOPMOST || hWndInsertAfter == HWND_NOTOPMOST) v.insert(v.begin(), hWnd);
      else if (hWndInsertAfter == HWND_BOTTOM) v.push_back(hWnd);
      else
        {
        auto it = std::find(v.begin(), v.end(), hWndInsertAfter);
        if (it == v.end()) v.insert(v.begin(), hWnd);
        else v.insert(it + 1, hWnd);
        }
      if (AfxIsReallyVisible(hWnd)) AfxInvalidate(hWnd, NULL, TRUE);
      }
    else if (hWndInsertAfter == HWND_BOTTOM)
      {
      std::vector<HWND> &v = AfxTopLevelWindows();
      v.erase(std::remove(v.begin(), v.end(), hWnd), v.end());
      v.insert(v.begin(), hWnd);
      AfxDesktopChanged();
      }
    else AfxRaiseTopLevel(hWnd);
    }

  // Showing last
  if ((uFlags & SWP_SHOWWINDOW) && !(hWnd->dwStyle & WS_VISIBLE))
    {
    hWnd->dwStyle |= WS_VISIBLE;
    hWnd->fNcPaint = TRUE;
    AfxInvalidate(hWnd, NULL, TRUE);
    if (!hWnd->pParent)
      {
      AfxDesktopChanged();
      if (!(uFlags & SWP_NOACTIVATE)) SetActiveWindow(hWnd);
      }
    }
  else if (!(uFlags & (SWP_NOACTIVATE | SWP_HIDEWINDOW)) && !hWnd->pParent && (hWnd->dwStyle & WS_VISIBLE))
    SetActiveWindow(hWnd);
  AfxScreenChanged();

  if (!AfxIsLiveWindow(hWnd)) return TRUE;
  if (!fMoved) wp.flags |= SWP_NOMOVE;
  if (!fSized) wp.flags |= SWP_NOSIZE;
  SendMessage(hWnd, WM_WINDOWPOSCHANGED, 0, (LPARAM)&wp);
  return TRUE;
  }

BOOL MoveWindow(HWND hWnd, int X, int Y, int nWidth, int nHeight, BOOL bRepaint)
  {
  return SetWindowPos(hWnd, NULL, X, Y, nWidth, nHeight, SWP_NOZORDER | SWP_NOACTIVATE | (bRepaint ? 0 : SWP_NOREDRAW));
  }

BOOL ShowWindow(HWND hWnd, int nCmdShow)
  {
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  BOOL fWasVisible = (hWnd->dwStyle & WS_VISIBLE) != 0;
  BOOL fShow = nCmdShow != SW_HIDE;
  if (fShow == fWasVisible)
    {
    // Showing an already visible top-level window activates it
    if (fShow && !hWnd->pParent && nCmdShow != SW_SHOWNA && nCmdShow != SW_SHOWNOACTIVATE && nCmdShow != SW_SHOWMINNOACTIVE)
      SetActiveWindow(hWnd);
    return fWasVisible;
    }
  SendMessage(hWnd, WM_SHOWWINDOW, fShow, 0);
  if (!AfxIsLiveWindow(hWnd)) return fWasVisible;
  UINT uFlags = SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | (fShow ? SWP_SHOWWINDOW : SWP_HIDEWINDOW);
  if (hWnd->pParent || nCmdShow == SW_SHOWNA || nCmdShow == SW_SHOWNOACTIVATE || nCmdShow == SW_SHOWMINNOACTIVE || !fShow)
    uFlags |= SWP_NOACTIVATE;
  SetWindowPos(hWnd, NULL, 0, 0, 0, 0, uFlags);
  return fWasVisible;
  }

BOOL GetWindowPlacement(HWND hWnd, WINDOWPLACEMENT *lpwndpl)
  {
  if (!AfxIsLiveWindow(hWnd) || !lpwndpl) return FALSE;
  lpwndpl->flags = 0;
  lpwndpl->showCmd = (hWnd->dwStyle & WS_VISIBLE) ? SW_SHOWNORMAL : SW_HIDE;
  lpwndpl->ptMinPosition.x = lpwndpl->ptMinPosition.y = -1;
  lpwndpl->ptMaxPosition.x = lpwndpl->ptMaxPosition.y = -1;
  RECT rc = hWnd->rcWindow;
  if (hWnd->pParent) OffsetRect(&rc, -hWnd->pParent->rcClient.left, -hWnd->pParent->rcClient.top);
  lpwndpl->rcNormalPosition = rc;
  return TRUE;
  }

BOOL BringWindowToTop(HWND hWnd)
  {
  return SetWindowPos(hWnd, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
  }

void AfxRaiseTopLevel(HWND hWnd)
  {
  if (!AfxIsLiveWindow(hWnd) || hWnd->pParent) return;
  std::vector<HWND> &v = AfxTopLevelWindows();
  // hWnd and its owned windows (in their order) go to the top
  std::vector<HWND> moving, rest;
  for (HWND h : v)
    if (h == hWnd || IsOwnedBy(h, hWnd)) moving.push_back(h);
    else rest.push_back(h);
  // hWnd first among the moving ones (below its owned windows)
  moving.erase(std::remove(moving.begin(), moving.end(), hWnd), moving.end());
  moving.insert(moving.begin(), hWnd);
  // If hWnd itself is owned, it must stay above its owner: rest keeps that
  v = rest;
  v.insert(v.end(), moving.begin(), moving.end());
  AfxDesktopChanged();
  }

BOOL IsWindowVisible(HWND hWnd)
  {
  return AfxIsReallyVisible(hWnd);
  }

BOOL IsWindowEnabled(HWND hWnd)
  {
  return AfxIsLiveWindow(hWnd) && !(hWnd->dwStyle & WS_DISABLED);
  }

BOOL IsIconic(HWND) { return FALSE; }
BOOL IsZoomed(HWND) { return FALSE; }

BOOL EnableWindow(HWND hWnd, BOOL bEnable)
  {
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  BOOL fWasDisabled = (hWnd->dwStyle & WS_DISABLED) != 0;
  if (bEnable && fWasDisabled)
    {
    hWnd->dwStyle &= ~WS_DISABLED;
    SendMessage(hWnd, WM_ENABLE, TRUE, 0);
    }
  else if (!bEnable && !fWasDisabled)
    {
    SendMessage(hWnd, WM_CANCELMODE, 0, 0);
    if (AfxIsSelfOrChild(hWnd, g_hCapture)) ReleaseCapture();
    hWnd->dwStyle |= WS_DISABLED;
    // A disabled window loses the focus
    if (AfxIsSelfOrChild(hWnd, g_hFocus)) SetFocus(NULL);
    SendMessage(hWnd, WM_ENABLE, FALSE, 0);
    }
  if (AfxIsLiveWindow(hWnd) && !hWnd->pParent)
    {
    hWnd->fNcPaint = TRUE;
    AfxScreenChanged();
    // A window that could not be activated while it was disabled (after a
    // modal dialog closed) is activated now
    if (bEnable && fWasDisabled && !g_hActive && (hWnd->dwStyle & WS_VISIBLE) && !hWnd->fDestroying)
      SetActiveWindow(hWnd);
    }
  return fWasDisabled;
  }

//==================================================================================
// Focus, activation, capture
//==================================================================================

HWND GetFocus() { return g_hFocus; }
HWND GetActiveWindow() { return g_hActive; }
HWND GetForegroundWindow() { return g_hActive; }
HWND GetCapture() { return g_hCapture; }

HWND SetFocus(HWND hWnd)
  {
  HWND hOld = g_hFocus;
  if (hWnd && !AfxIsLiveWindow(hWnd)) return NULL;
  if (hWnd == hOld) return hOld;
  if (hWnd)
    {
    // The focus goes to a window of the active top-level window
    HWND hTop = AfxTopLevel(hWnd);
    if (hTop->fDestroying) return NULL;
    if (hTop != g_hActive)
      {
      SetActiveWindow(hTop);
      if (!AfxIsLiveWindow(hWnd)) return NULL;
      hOld = g_hFocus;
      if (hWnd == hOld) return hOld;
      }
    }
  g_hFocus = hWnd;
  if (AfxIsLiveWindow(hOld)) SendMessage(hOld, WM_KILLFOCUS, (WPARAM)hWnd, 0);
  // The focus may have moved on during WM_KILLFOCUS
  if (g_hFocus != hWnd) return AfxIsLiveWindow(hOld) ? hOld : NULL;
  if (hWnd) SendMessage(hWnd, WM_SETFOCUS, (WPARAM)(AfxIsLiveWindow(hOld) ? hOld : NULL), 0);
  // The dialog manager moves the default push button with the focus
  if (AfxIsLiveWindow(hWnd) && g_hFocus == hWnd)
    {
    HWND hDlg = AfxGetParentDialog(hWnd);
    if (hDlg && hWnd->pParent == hDlg) AfxCheckDefPushButton(hDlg, hWnd);
    }
  return AfxIsLiveWindow(hOld) ? hOld : NULL;
  }

HWND SetActiveWindow(HWND hWnd)
  {
  if (hWnd) hWnd = AfxTopLevel(hWnd);
  if (hWnd && (!AfxIsLiveWindow(hWnd) || hWnd->fDestroying)) return NULL;
  HWND hOld = g_hActive;
  if (hWnd == hOld)
    {
    if (hWnd) AfxRaiseTopLevel(hWnd);
    return hOld;
    }
  if (AfxIsLiveWindow(hOld))
    {
    SendMessage(hOld, WM_NCACTIVATE, FALSE, 0);
    SendMessage(hOld, WM_ACTIVATE, MAKEWPARAM(WA_INACTIVE, 0), (LPARAM)hWnd);
    }
  if (hWnd && g_hActive != hOld && g_hActive != NULL) return AfxIsLiveWindow(hOld) ? hOld : NULL; // re-entered
  g_hActive = hWnd;
  // The focus leaves the old top-level window
  if (g_hFocus && AfxTopLevel(g_hFocus) != hWnd)
    {
    HWND hFocusOld = g_hFocus;
    g_hFocus = NULL;
    if (AfxIsLiveWindow(hFocusOld)) SendMessage(hFocusOld, WM_KILLFOCUS, 0, 0);
    }
  if (hWnd && AfxIsLiveWindow(hWnd))
    {
    AfxRaiseTopLevel(hWnd);
    SendMessage(hWnd, WM_NCACTIVATE, TRUE, 0);
    if (AfxIsLiveWindow(hWnd))
      SendMessage(hWnd, WM_ACTIVATE, MAKEWPARAM(WA_ACTIVE, 0), (LPARAM)(AfxIsLiveWindow(hOld) ? hOld : NULL));
    }
  AfxScreenChanged();
  return AfxIsLiveWindow(hOld) ? hOld : NULL;
  }

BOOL SetForegroundWindow(HWND hWnd)
  {
  return SetActiveWindow(hWnd) != NULL || g_hActive == AfxTopLevel(hWnd);
  }

void AfxActivateOtherWindow(HWND hWnd)
  {
  // The owner if it can take it, else the topmost visible enabled window
  HWND hNew = NULL;
  if (hWnd->pOwner && AfxIsLiveWindow(hWnd->pOwner) && (hWnd->pOwner->dwStyle & WS_VISIBLE)
      && !(hWnd->pOwner->dwStyle & WS_DISABLED) && !hWnd->pOwner->fDestroying)
    hNew = hWnd->pOwner;
  if (!hNew)
    {
    std::vector<HWND> &v = AfxTopLevelWindows();
    for (auto it = v.rbegin(); it != v.rend(); ++it)
      if (*it != hWnd && ((*it)->dwStyle & WS_VISIBLE) && !((*it)->dwStyle & WS_DISABLED) && !(*it)->fDestroying
          && (*it)->pClass->strName != "#32768" && (*it)->pClass->strName != "ComboLBox")
        { hNew = *it; break; }
    }
  if (g_hActive == hWnd)
    {
    if (hNew) SetActiveWindow(hNew);
    else
      {
      SendMessage(hWnd, WM_NCACTIVATE, FALSE, 0);
      SendMessage(hWnd, WM_ACTIVATE, MAKEWPARAM(WA_INACTIVE, 0), 0);
      g_hActive = NULL;
      if (g_hFocus && AfxTopLevel(g_hFocus) == hWnd) g_hFocus = NULL;
      }
    }
  }

HWND SetCapture(HWND hWnd)
  {
  HWND hOld = g_hCapture;
  if (hWnd && !AfxIsLiveWindow(hWnd)) return NULL;
  g_hCapture = hWnd;
  if (hOld != hWnd && AfxIsLiveWindow(hOld)) SendMessage(hOld, WM_CAPTURECHANGED, 0, (LPARAM)hWnd);
  return AfxIsLiveWindow(hOld) ? hOld : NULL;
  }

BOOL ReleaseCapture()
  {
  HWND hOld = g_hCapture;
  g_hCapture = NULL;
  if (AfxIsLiveWindow(hOld)) SendMessage(hOld, WM_CAPTURECHANGED, 0, 0);
  return TRUE;
  }

//==================================================================================
// Notifications
//==================================================================================

LRESULT AfxSendCommand(HWND hCtrl, UINT nCode)
  {
  if (!AfxIsLiveWindow(hCtrl) || !hCtrl->pParent) return 0;
  return SendMessage(hCtrl->pParent, WM_COMMAND, MAKEWPARAM(hCtrl->nID, nCode), (LPARAM)hCtrl);
  }

LRESULT AfxSendNotify(HWND hCtrl, UINT nCode, NMHDR *pHdr)
  {
  if (!AfxIsLiveWindow(hCtrl)) return 0;
  NMHDR hdr;
  if (!pHdr) pHdr = &hdr;
  pHdr->hwndFrom = hCtrl;
  pHdr->idFrom = hCtrl->nID;
  pHdr->code = nCode;
  HWND hParent = hCtrl->pParent ? hCtrl->pParent : hCtrl->pOwner;
  if (!hParent) return 0;
  return SendMessage(hParent, WM_NOTIFY, hCtrl->nID, (LPARAM)pHdr);
  }

HBRUSH AfxGetCtlColorBrush(HWND hCtrl, HDC hDC, UINT nCtlColor)
  {
  if (!AfxIsLiveWindow(hCtrl)) return NULL;
  HWND hParent = hCtrl->pParent ? hCtrl->pParent : hCtrl;
  HBRUSH hbr = (HBRUSH)SendMessage(hParent, WM_CTLCOLORMSGBOX + nCtlColor, (WPARAM)hDC, (LPARAM)hCtrl);
  if (!hbr) hbr = (HBRUSH)DefWindowProc(hParent, WM_CTLCOLORMSGBOX + nCtlColor, (WPARAM)hDC, (LPARAM)hCtrl);
  return hbr;
  }

//==================================================================================
// DefWindowProc
//==================================================================================

static LRESULT NCHitTest(HWND hWnd, POINT pt)
  {
  if (!PtInRect(&hWnd->rcWindow, pt)) return HTNOWHERE;
  if (PtInRect(&hWnd->rcClient, pt)) return HTCLIENT;
  AfxNCRects nc;
  AfxGetNCRects(hWnd, nc);
  if (PtInRect(&nc.rcVScroll, pt)) return HTVSCROLL;
  if (PtInRect(&nc.rcHScroll, pt)) return HTHSCROLL;
  if (PtInRect(&nc.rcSizeBox, pt)) return HTGROWBOX;
  if (PtInRect(&nc.rcMenu, pt)) return HTMENU;
  if (PtInRect(&nc.rcCloseBtn, pt)) return HTCLOSE;
  if (PtInRect(&nc.rcHelpBtn, pt)) return HTHELP;
  if (PtInRect(&nc.rcIcon, pt)) return HTSYSMENU;
  if (PtInRect(&nc.rcCaption, pt)) return HTCAPTION;
  return HTBORDER;
  }

// Caption drag: Win32's move loop (SC_MOVE), as a nested message loop
namespace
  {
  struct MoveTrack
    {
    HWND hWnd;
    POINT ptStart;
    RECT rcStart;
    BOOL fDone;
    };
  BOOL MoveTrackFilter(MSG &msg, void *pData)
    {
    MoveTrack *pTrack = (MoveTrack*)pData;
    if (!AfxIsLiveWindow(pTrack->hWnd)) { pTrack->fDone = TRUE; return FALSE; }
    if (msg.message == WM_MOUSEMOVE || msg.message == WM_LBUTTONUP || msg.message == WM_NCMOUSEMOVE)
      {
      POINT pt = msg.pt;
      int x = pTrack->rcStart.left + pt.x - pTrack->ptStart.x;
      int y = pTrack->rcStart.top + pt.y - pTrack->ptStart.y;
      // Keep the caption reachable
      int cxScreen = GetSystemMetrics(SM_CXSCREEN), cyScreen = GetSystemMetrics(SM_CYSCREEN);
      int cx = pTrack->rcStart.right - pTrack->rcStart.left;
      x = std::max(std::min(x, cxScreen - 20), 20 - cx);
      y = std::max(std::min(y, cyScreen - 20), 0);
      SetWindowPos(pTrack->hWnd, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
      if (msg.message == WM_LBUTTONUP) pTrack->fDone = TRUE;
      return TRUE;
      }
    if (msg.message == WM_KEYDOWN && msg.wParam == VK_ESCAPE)
      {
      SetWindowPos(pTrack->hWnd, NULL, pTrack->rcStart.left, pTrack->rcStart.top, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
      pTrack->fDone = TRUE;
      return TRUE;
      }
    if (msg.message == WM_CANCELMODE || (msg.message >= WM_MOUSEFIRST && msg.message <= WM_MOUSELAST)) return TRUE;
    return FALSE;
    }

  // A caption button: pressed while the mouse is on it, fires on release
  struct ButtonTrack
    {
    HWND hWnd;
    RECT rcBtn;
    BOOL fInside, fDone;
    int iHit;
    };
  BOOL ButtonTrackFilter(MSG &msg, void *pData)
    {
    ButtonTrack *pTrack = (ButtonTrack*)pData;
    if (!AfxIsLiveWindow(pTrack->hWnd)) { pTrack->fDone = TRUE; return FALSE; }
    if (msg.message == WM_MOUSEMOVE || msg.message == WM_LBUTTONUP)
      {
      BOOL fInside = PtInRect(&pTrack->rcBtn, msg.pt);
      if (fInside != pTrack->fInside) { pTrack->fInside = fInside; pTrack->hWnd->fNcPaint = TRUE; AfxScreenChanged(); }
      if (msg.message == WM_LBUTTONUP) pTrack->fDone = TRUE;
      return TRUE;
      }
    if (msg.message >= WM_MOUSEFIRST && msg.message <= WM_MOUSELAST) return TRUE;
    return FALSE;
    }
  }

// The caption button being pressed (for drawing)
static HWND g_hPressedNCWnd = NULL;
static int g_iPressedNCHit = 0;
BOOL AfxGetPressedCaptionButton(HWND hWnd, int iHit)
  {
  return hWnd == g_hPressedNCWnd && iHit == g_iPressedNCHit;
  }

static void TrackCaptionButton(HWND hWnd, int iHit, const RECT &rcBtn)
  {
  ButtonTrack track = { hWnd, rcBtn, TRUE, FALSE, iHit };
  g_hPressedNCWnd = hWnd; g_iPressedNCHit = iHit;
  hWnd->fNcPaint = TRUE;
  SetCapture(hWnd);
  AfxTrackLoop(ButtonTrackFilter, &track, &track.fDone);
  if (GetCapture() == hWnd) ReleaseCapture();
  g_hPressedNCWnd = NULL; g_iPressedNCHit = 0;
  if (!AfxIsLiveWindow(hWnd)) return;
  hWnd->fNcPaint = TRUE;
  AfxScreenChanged();
  if (track.fInside)
    {
    if (iHit == HTCLOSE) SendMessage(hWnd, WM_SYSCOMMAND, SC_CLOSE, 0);
    else if (iHit == HTHELP) SendMessage(hWnd, WM_SYSCOMMAND, SC_CONTEXTHELP, 0);
    }
  }

static void DefCtlColor(HDC hDC, UINT nCtlColor, HBRUSH &hbr)
  {
  switch (nCtlColor)
    {
    case CTLCOLOR_EDIT: case CTLCOLOR_LISTBOX:
      SetBkColor(hDC, AfxSysColorRef(COLOR_WINDOW));
      SetTextColor(hDC, AfxSysColorRef(COLOR_WINDOWTEXT));
      hbr = GetSysColorBrush(COLOR_WINDOW);
      break;
    case CTLCOLOR_SCROLLBAR:
      SetBkColor(hDC, RGB(255, 255, 255));
      SetTextColor(hDC, RGB(0, 0, 0));
      hbr = GetSysColorBrush(COLOR_SCROLLBAR);
      break;
    default:
      SetBkColor(hDC, AfxSysColorRef(COLOR_3DFACE));
      SetTextColor(hDC, AfxSysColorRef(COLOR_WINDOWTEXT));
      hbr = GetSysColorBrush(COLOR_3DFACE);
      break;
    }
  }

LRESULT DefWindowProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
  {
  if (!AfxIsLiveWindow(hWnd)) return 0;
  switch (Msg)
    {
    case WM_NCCREATE:
      return TRUE;
    case WM_NCCALCSIZE:
      return 0;
    case WM_NCHITTEST:
      {
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      return NCHitTest(hWnd, pt);
      }
    case WM_NCPAINT:
      AfxDrawNonClient(hWnd);
      return 0;
    case WM_NCACTIVATE:
      hWnd->fNcPaint = TRUE;
      AfxScreenChanged();
      return TRUE;
    case WM_ERASEBKGND:
      {
      HBRUSH hbr = hWnd->pClass->hbrBackground;
      if (!hbr) return 0;
      if ((UINT_PTR)hbr <= COLOR_INFOBK + 1) hbr = GetSysColorBrush((int)(UINT_PTR)hbr - 1);
      RECT rc;
      GetClientRect(hWnd, &rc);
      FillRect((HDC)wParam, &rc, hbr);
      return 1;
      }
    case WM_PAINT:
      {
      PAINTSTRUCT ps;
      BeginPaint(hWnd, &ps);
      EndPaint(hWnd, &ps);
      return 0;
      }
    case WM_SETTEXT:
      hWnd->strText = lParam ? (const char*)lParam : "";
      if (!hWnd->pParent)
        {
        hWnd->fNcPaint = TRUE;
        if (AfxIsDesktopWnd(hWnd)) AfxUpdateMainWindow();
        AfxScreenChanged();
        }
      return TRUE;
    case WM_GETTEXT:
      {
      if (!lParam || wParam < 1) return 0;
      int iLen = std::min<int>((int)hWnd->strText.size(), (int)wParam - 1);
      memcpy((char*)lParam, hWnd->strText.data(), iLen);
      ((char*)lParam)[iLen] = 0;
      return iLen;
      }
    case WM_GETTEXTLENGTH:
      return (LRESULT)hWnd->strText.size();
    case WM_SETFONT:
      hWnd->hFont = (HFONT)wParam;
      if (LOWORD(lParam)) AfxInvalidate(hWnd, NULL, TRUE);
      return 0;
    case WM_GETFONT:
      return (LRESULT)hWnd->hFont;
    case WM_SETICON:
      {
      HICON hOld = hWnd->hIcon[wParam ? 1 : 0];
      hWnd->hIcon[wParam ? 1 : 0] = (HICON)lParam;
      hWnd->fNcPaint = TRUE;
      return (LRESULT)hOld;
      }
    case WM_GETICON:
      return (LRESULT)hWnd->hIcon[wParam ? 1 : 0];
    case WM_SETREDRAW:
      hWnd->fNoRedraw = !wParam;
      return 0;
    case WM_CLOSE:
      DestroyWindow(hWnd);
      return 0;
    case WM_WINDOWPOSCHANGED:
      {
      WINDOWPOS *pwp = (WINDOWPOS*)lParam;
      if (pwp && !(pwp->flags & SWP_NOMOVE))
        {
        POINT pt = { hWnd->rcClient.left, hWnd->rcClient.top };
        if (hWnd->pParent) { pt.x -= hWnd->pParent->rcClient.left; pt.y -= hWnd->pParent->rcClient.top; }
        SendMessage(hWnd, WM_MOVE, 0, MAKELPARAM(pt.x, pt.y));
        }
      if (pwp && !(pwp->flags & SWP_NOSIZE) && AfxIsLiveWindow(hWnd))
        SendMessage(hWnd, WM_SIZE, SIZE_RESTORED, MAKELPARAM(hWnd->rcClient.right - hWnd->rcClient.left, hWnd->rcClient.bottom - hWnd->rcClient.top));
      return 0;
      }
    case WM_MOUSEACTIVATE:
      if (hWnd->pParent)
        {
        LRESULT lResult = SendMessage(hWnd->pParent, WM_MOUSEACTIVATE, wParam, lParam);
        if (lResult) return lResult;
        }
      return MA_ACTIVATE;
    case WM_SETCURSOR:
      if (hWnd->pParent && SendMessage(hWnd->pParent, WM_SETCURSOR, wParam, lParam)) return TRUE;
      if (LOWORD(lParam) == HTCLIENT)
        {
        SetCursor(hWnd->pClass->hCursor ? hWnd->pClass->hCursor : LoadCursor(NULL, IDC_ARROW));
        return TRUE;
        }
      SetCursor(LoadCursor(NULL, IDC_ARROW));
      return FALSE;
    case WM_ACTIVATE:
      if (LOWORD(wParam) != WA_INACTIVE && !hWnd->pParent) SetFocus(hWnd);
      return 0;
    case WM_CANCELMODE:
      if (g_hCapture == hWnd) ReleaseCapture();
      return 0;
    case WM_NCLBUTTONDOWN:
      {
      if (hWnd->dwStyle & WS_DISABLED) return 0;
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      AfxNCRects nc;
      AfxGetNCRects(hWnd, nc);
      switch (wParam)
        {
        case HTCAPTION:
          {
          if (!hWnd->pParent && !AfxIsDesktopWnd(hWnd))
            {
            SetActiveWindow(hWnd);
            MoveTrack track = { hWnd, pt, hWnd->rcWindow, FALSE };
            SetCapture(hWnd);
            AfxTrackLoop(MoveTrackFilter, &track, &track.fDone);
            if (GetCapture() == hWnd) ReleaseCapture();
            }
          return 0;
          }
        case HTCLOSE: TrackCaptionButton(hWnd, HTCLOSE, nc.rcCloseBtn); return 0;
        case HTHELP: TrackCaptionButton(hWnd, HTHELP, nc.rcHelpBtn); return 0;
        case HTMENU:
          {
          int iItem = AfxMenuBarItemFromPoint(hWnd, pt);
          if (iItem >= 0) AfxMenuBarTrack(hWnd, iItem, FALSE);
          return 0;
          }
        case HTVSCROLL: AfxScrollBarTrack(hWnd, SB_VERT, nc.rcVScroll, pt); return 0;
        case HTHSCROLL: AfxScrollBarTrack(hWnd, SB_HORZ, nc.rcHScroll, pt); return 0;
        }
      return 0;
      }
    case WM_NCLBUTTONDBLCLK:
      if (wParam == HTVSCROLL || wParam == HTHSCROLL)
        return DefWindowProc(hWnd, WM_NCLBUTTONDOWN, wParam, lParam);
      return 0;
    case WM_SYSCOMMAND:
      switch (wParam & 0xFFF0)
        {
        case SC_CLOSE: SendMessage(hWnd, WM_CLOSE, 0, 0); return 0;
        case SC_KEYMENU:
          {
          // Alt+letter or F10: the menu bar of the top-level window
          HWND hTop = AfxTopLevel(hWnd);
          if (!hTop->hMenu) return 0;
          int iItem = lParam ? AfxMenuBarFindMnemonic(hTop, (char)lParam) : 0;
          if (iItem >= 0) AfxMenuBarTrack(hTop, iItem, TRUE);
          return 0;
          }
        }
      return 0;
    case WM_SYSKEYDOWN:
      if (wParam == VK_F4 && !hWnd->pParent) { PostMessage(hWnd, WM_SYSCOMMAND, SC_CLOSE, 0); return 0; }
      if (wParam == VK_F4 && hWnd->pParent) { PostMessage(AfxTopLevel(hWnd), WM_SYSCOMMAND, SC_CLOSE, 0); return 0; }
      return 0;
    case WM_SYSCHAR:
      {
      // Alt+mnemonic opens the menu bar
      HWND hTop = AfxTopLevel(hWnd);
      if (hTop->hMenu && AfxMenuBarFindMnemonic(hTop, (char)wParam) >= 0)
        SendMessage(hTop, WM_SYSCOMMAND, SC_KEYMENU, (LPARAM)(BYTE)wParam);
      else MessageBeep(0);
      return 0;
      }
    case WM_KEYDOWN:
      if (wParam == VK_F10 && !(GetKeyState(VK_SHIFT) < 0))
        {
        HWND hTop = AfxTopLevel(hWnd);
        if (hTop->hMenu) SendMessage(hTop, WM_SYSCOMMAND, SC_KEYMENU, 0);
        }
      return 0;
    case WM_CTLCOLORMSGBOX: case WM_CTLCOLOREDIT: case WM_CTLCOLORLISTBOX: case WM_CTLCOLORBTN:
    case WM_CTLCOLORDLG: case WM_CTLCOLORSCROLLBAR: case WM_CTLCOLORSTATIC:
      {
      HBRUSH hbr = NULL;
      DefCtlColor((HDC)wParam, Msg - WM_CTLCOLORMSGBOX, hbr);
      return (LRESULT)hbr;
      }
    case WM_CONTEXTMENU:
    case WM_HELP:
      if (hWnd->pParent) return SendMessage(hWnd->pParent, Msg, wParam, lParam);
      return 0;
    case WM_VKEYTOITEM: case WM_CHARTOITEM:
      return -1;
    case WM_GETDLGCODE:
      return 0;
    case WM_QUERYDRAGICON:
      return (LRESULT)hWnd->pClass->hIcon;
    }
  return 0;
  }

//==================================================================================
// The placeholder for classes that are not registered
//==================================================================================

// Port: a dialog control of an unknown class (a package that is not linked
// yet) becomes a gray box with the class name, instead of failing the
// dialog as Win32 would
LRESULT CALLBACK AfxPlaceholderWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  if (nMsg == WM_PAINT)
    {
    PAINTSTRUCT ps;
    HDC hDC = BeginPaint(hWnd, &ps);
    RECT rc;
    GetClientRect(hWnd, &rc);
    AfxFillSysColor(hDC, rc, COLOR_3DSHADOW);
    HBRUSH hbr = CreateSolidBrush(RGB(0, 0, 0));
    FrameRect(hDC, &rc, hbr);
    DeleteObject(hbr);
    HGDIOBJ hOld = SelectObject(hDC, AfxWindowFont(hWnd));
    SetBkMode(hDC, TRANSPARENT);
    SetTextColor(hDC, RGB(255, 255, 255));
    std::string str = "[" + hWnd->strText + "]";
    DrawText(hDC, str.c_str(), -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    SelectObject(hDC, hOld);
    EndPaint(hWnd, &ps);
    return 0;
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }
