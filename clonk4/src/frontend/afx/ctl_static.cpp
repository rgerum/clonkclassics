/* Port: the STATIC window class (package A) */

/* Text (left, centred, right, no word wrap, simple), icons and bitmaps
   (from the template's resource ordinal or STM_SETIMAGE/STM_SETICON),
   black/gray/white rectangles and frames, etched lines and frames,
   SS_SUNKEN and owner-drawn statics. The background comes from
   WM_CTLCOLORSTATIC (the app's transparent statics answer NULL_BRUSH).
   Without SS_NOTIFY a static is transparent for the mouse. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

namespace
  {
  struct StaticData
    {
    HICON hIcon;
    HBITMAP hBitmap;
    };
  StaticData *Data(HWND hWnd) { return (StaticData*)AfxGetCtrlData(hWnd); }
  UINT Type(HWND hWnd) { return hWnd->dwStyle & SS_TYPEMASK; }
  }

// Fits the control to its image (unless SS_CENTERIMAGE/SS_REALSIZEIMAGE)
static void SizeToImage(HWND hWnd)
  {
  if (hWnd->dwStyle & (SS_CENTERIMAGE | SS_REALSIZEIMAGE)) return;
  StaticData *pData = Data(hWnd);
  int cx = 0, cy = 0;
  if (Type(hWnd) == SS_ICON && pData->hIcon) { cx = pData->hIcon->cx; cy = pData->hIcon->cy; }
  else if (Type(hWnd) == SS_BITMAP && pData->hBitmap)
    {
    BITMAP bm;
    if (GetObject(pData->hBitmap, sizeof(bm), &bm)) { cx = bm.bmWidth; cy = bm.bmHeight; }
    }
  if (cx > 0 && cy > 0)
    {
    // The window size includes the non-client edge
    RECT rc = { 0, 0, cx, cy };
    AdjustWindowRectEx(&rc, hWnd->dwStyle, FALSE, hWnd->dwExStyle);
    SetWindowPos(hWnd, NULL, 0, 0, rc.right - rc.left, rc.bottom - rc.top, SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOZORDER);
    }
  }

static void PaintText(HWND hWnd, HDC hDC, const RECT &rc)
  {
  HBRUSH hbr = AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_STATIC);
  if (hbr) FillRect(hDC, &rc, hbr);
  UINT nFormat;
  switch (Type(hWnd))
    {
    case SS_CENTER: nFormat = DT_CENTER | DT_EXPANDTABS | DT_WORDBREAK; break;
    case SS_RIGHT: nFormat = DT_RIGHT | DT_EXPANDTABS | DT_WORDBREAK; break;
    case SS_SIMPLE: nFormat = DT_LEFT | DT_SINGLELINE; break;
    case SS_LEFTNOWORDWRAP: nFormat = DT_LEFT | DT_EXPANDTABS; break;
    default: nFormat = DT_LEFT | DT_EXPANDTABS | DT_WORDBREAK; break;
    }
  if (hWnd->dwStyle & SS_NOPREFIX) nFormat |= DT_NOPREFIX;
  if ((hWnd->dwStyle & SS_CENTERIMAGE) && Type(hWnd) != SS_SIMPLE)
    {
    // Text with SS_CENTERIMAGE: one line, vertically centred
    nFormat = (nFormat & ~(DT_WORDBREAK | DT_EXPANDTABS)) | DT_SINGLELINE | DT_VCENTER;
    }
  if (hWnd->strText.empty()) return;
  HGDIOBJ hOld = SelectObject(hDC, AfxWindowFont(hWnd));
  RECT rcText = rc;
  if (hWnd->dwStyle & WS_DISABLED)
    {
    // Win95: disabled text is embossed
    int iOldMode = SetBkMode(hDC, TRANSPARENT);
    RECT rcShadow = rcText;
    OffsetRect(&rcShadow, 1, 1);
    SetTextColor(hDC, AfxSysColorRef(COLOR_3DHILIGHT));
    DrawText(hDC, hWnd->strText.c_str(), -1, &rcShadow, nFormat);
    SetTextColor(hDC, AfxSysColorRef(COLOR_GRAYTEXT));
    DrawText(hDC, hWnd->strText.c_str(), -1, &rcText, nFormat);
    SetBkMode(hDC, iOldMode);
    }
  else DrawText(hDC, hWnd->strText.c_str(), -1, &rcText, nFormat);
  SelectObject(hDC, hOld);
  }

static void PaintImage(HWND hWnd, HDC hDC, const RECT &rc)
  {
  StaticData *pData = Data(hWnd);
  HBRUSH hbr = AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_STATIC);
  BOOL fCenter = (hWnd->dwStyle & SS_CENTERIMAGE) != 0;
  // Win32 fills the background of an icon, but of a bitmap only around a
  // centred one: an SS_BITMAP static without bitmap leaves what the parent
  // drew (the roster's portrait)
  if (hbr && (Type(hWnd) == SS_ICON || (pData->hBitmap && fCenter))) FillRect(hDC, &rc, hbr);
  if (Type(hWnd) == SS_ICON && pData->hIcon)
    {
    int x = fCenter ? (rc.left + rc.right - pData->hIcon->cx) / 2 : rc.left;
    int y = fCenter ? (rc.top + rc.bottom - pData->hIcon->cy) / 2 : rc.top;
    DrawIcon(hDC, x, y, pData->hIcon);
    }
  else if (Type(hWnd) == SS_BITMAP && pData->hBitmap)
    {
    BITMAP bm;
    if (!GetObject(pData->hBitmap, sizeof(bm), &bm)) return;
    int x = fCenter ? (rc.left + rc.right - bm.bmWidth) / 2 : rc.left;
    int y = fCenter ? (rc.top + rc.bottom - bm.bmHeight) / 2 : rc.top;
    HDC hMemDC = CreateCompatibleDC(hDC);
    HGDIOBJ hOld = SelectObject(hMemDC, pData->hBitmap);
    BitBlt(hDC, x, y, bm.bmWidth, bm.bmHeight, hMemDC, 0, 0, SRCCOPY);
    SelectObject(hMemDC, hOld);
    DeleteDC(hMemDC);
    }
  }

static void PaintRect(HWND hWnd, HDC hDC, RECT rc)
  {
  int nColor;
  switch (Type(hWnd))
    {
    case SS_BLACKRECT: case SS_BLACKFRAME: nColor = COLOR_3DDKSHADOW; break;
    case SS_GRAYRECT: case SS_GRAYFRAME: nColor = COLOR_3DSHADOW; break;
    default: nColor = COLOR_3DHILIGHT; break;
    }
  // Win32 asks the parent anyway
  AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_STATIC);
  switch (Type(hWnd))
    {
    case SS_BLACKRECT: case SS_GRAYRECT: case SS_WHITERECT:
      AfxFillSysColor(hDC, rc, nColor);
      break;
    default:
      FrameRect(hDC, &rc, GetSysColorBrush(nColor));
      break;
    }
  }

static void Paint(HWND hWnd, HDC hDC)
  {
  RECT rc;
  GetClientRect(hWnd, &rc);
  switch (Type(hWnd))
    {
    case SS_LEFT: case SS_CENTER: case SS_RIGHT: case SS_SIMPLE: case SS_LEFTNOWORDWRAP:
      PaintText(hWnd, hDC, rc);
      break;
    case SS_ICON: case SS_BITMAP:
      PaintImage(hWnd, hDC, rc);
      break;
    case SS_BLACKRECT: case SS_GRAYRECT: case SS_WHITERECT:
    case SS_BLACKFRAME: case SS_GRAYFRAME: case SS_WHITEFRAME:
      PaintRect(hWnd, hDC, rc);
      break;
    case SS_ETCHEDHORZ:
      AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_STATIC);
      DrawEdge(hDC, &rc, EDGE_ETCHED, BF_TOP);
      break;
    case SS_ETCHEDVERT:
      AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_STATIC);
      DrawEdge(hDC, &rc, EDGE_ETCHED, BF_LEFT);
      break;
    case SS_ETCHEDFRAME:
      AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_STATIC);
      DrawEdge(hDC, &rc, EDGE_ETCHED, BF_RECT);
      break;
    case SS_OWNERDRAW:
      {
      DRAWITEMSTRUCT dis;
      dis.CtlType = ODT_STATIC;
      dis.CtlID = (UINT)hWnd->nID;
      dis.itemID = 0;
      dis.itemAction = ODA_DRAWENTIRE;
      dis.itemState = (hWnd->dwStyle & WS_DISABLED) ? ODS_DISABLED : 0;
      dis.hwndItem = hWnd;
      dis.hDC = hDC;
      dis.rcItem = rc;
      dis.itemData = 0;
      AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_STATIC);
      HGDIOBJ hOld = SelectObject(hDC, AfxWindowFont(hWnd));
      if (hWnd->pParent) SendMessage(hWnd->pParent, WM_DRAWITEM, hWnd->nID, (LPARAM)&dis);
      if (AfxIsLiveWindow(hWnd)) SelectObject(hDC, hOld);
      break;
      }
    default:
      // SS_USERITEM, SS_ENHMETAFILE: nothing
      break;
    }
  }

LRESULT CALLBACK AfxStaticWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  StaticData *pData = Data(hWnd);
  if (!pData && nMsg != WM_NCCREATE) return DefWindowProc(hWnd, nMsg, wParam, lParam);
  switch (nMsg)
    {
    case WM_NCCREATE:
      pData = new StaticData;
      memset(pData, 0, sizeof(StaticData));
      AfxSetCtrlData(hWnd, pData);
      // SS_SUNKEN is a static edge
      if (hWnd->dwStyle & SS_SUNKEN) SetWindowLong(hWnd, GWL_EXSTYLE, (LONG)(hWnd->dwExStyle | WS_EX_STATICEDGE));
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_CREATE:
      {
      // An icon or bitmap named by the template (a resource ordinal or name)
      CREATESTRUCT *pcs = (CREATESTRUCT*)lParam;
      LPCSTR lpszName = pcs ? pcs->lpszName : NULL;
      if (lpszName && (IS_INTRESOURCE(lpszName) || *lpszName))
        {
        if (Type(hWnd) == SS_ICON)
          {
          pData->hIcon = LoadIcon(pcs->hInstance, lpszName);
          if (!pData->hIcon && AfxGetResourceHandle()) pData->hIcon = LoadIcon(AfxGetResourceHandle(), lpszName);
          SizeToImage(hWnd);
          }
        else if (Type(hWnd) == SS_BITMAP)
          {
          pData->hBitmap = LoadBitmap(pcs->hInstance, lpszName);
          if (!pData->hBitmap && AfxGetResourceHandle()) pData->hBitmap = LoadBitmap(AfxGetResourceHandle(), lpszName);
          SizeToImage(hWnd);
          }
        }
      return 0;
      }
    case WM_NCDESTROY:
      delete pData;
      AfxSetCtrlData(hWnd, NULL);
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_NCHITTEST:
      if (hWnd->dwStyle & SS_NOTIFY) return DefWindowProc(hWnd, nMsg, wParam, lParam);
      return HTTRANSPARENT;
    case WM_GETDLGCODE:
      return DLGC_STATIC;
    case WM_ERASEBKGND:
      return 1;
    case WM_PAINT:
      {
      PAINTSTRUCT ps;
      HDC hDC = BeginPaint(hWnd, &ps);
      if (hDC) Paint(hWnd, hDC);
      if (AfxIsLiveWindow(hWnd)) EndPaint(hWnd, &ps);
      return 0;
      }
    case WM_ENABLE:
      InvalidateRect(hWnd, NULL, FALSE);
      return 0;
    case WM_SETTEXT:
      DefWindowProc(hWnd, nMsg, wParam, lParam);
      InvalidateRect(hWnd, NULL, TRUE);
      return TRUE;
    case WM_SETFONT:
      DefWindowProc(hWnd, nMsg, wParam, lParam);
      if (LOWORD(lParam)) InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case WM_LBUTTONDOWN:
      if (hWnd->dwStyle & SS_NOTIFY) AfxSendCommand(hWnd, STN_CLICKED);
      return 0;
    case WM_LBUTTONDBLCLK:
      if (hWnd->dwStyle & SS_NOTIFY) AfxSendCommand(hWnd, STN_DBLCLK);
      return 0;
    case STM_GETICON:
      return (LRESULT)pData->hIcon;
    case STM_SETICON:
      {
      if (Type(hWnd) != SS_ICON) return 0;
      HICON hOld = pData->hIcon;
      pData->hIcon = (HICON)wParam;
      SizeToImage(hWnd);
      InvalidateRect(hWnd, NULL, TRUE);
      return (LRESULT)hOld;
      }
    case STM_GETIMAGE:
      if (wParam == IMAGE_BITMAP) return (LRESULT)pData->hBitmap;
      if (wParam == IMAGE_ICON || wParam == IMAGE_CURSOR) return (LRESULT)pData->hIcon;
      return 0;
    case STM_SETIMAGE:
      {
      LRESULT lOld = 0;
      if (wParam == IMAGE_BITMAP)
        {
        if (Type(hWnd) != SS_BITMAP) return 0;
        lOld = (LRESULT)pData->hBitmap;
        pData->hBitmap = (HBITMAP)lParam;
        }
      else if (wParam == IMAGE_ICON || wParam == IMAGE_CURSOR)
        {
        if (Type(hWnd) != SS_ICON) return 0;
        lOld = (LRESULT)pData->hIcon;
        pData->hIcon = (HICON)lParam;
        }
      else return 0;
      SizeToImage(hWnd);
      InvalidateRect(hWnd, NULL, TRUE);
      return lOld;
      }
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }
