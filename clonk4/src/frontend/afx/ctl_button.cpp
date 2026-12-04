/* Port: the BUTTON window class (package A) */

/* Push buttons (normal and default), check boxes (also auto and
   3-state), radio buttons (also auto), group boxes and owner-drawn
   buttons, with the Win95 look and the Win32 messages and notifications
   (BM_*, BN_CLICKED, BN_DOUBLECLICKED, BN_SETFOCUS/KILLFOCUS with
   BS_NOTIFY, WM_GETDLGCODE for the dialog manager). Check boxes, radio
   buttons and group boxes get their colours from WM_CTLCOLORSTATIC, push
   buttons and owner-drawn ones from WM_CTLCOLORBTN, as in Win32. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

namespace
  {
  struct ButtonData
    {
    UINT nState;        // BST_CHECKED/BST_INDETERMINATE, BST_PUSHED, BST_FOCUS
    BOOL fBtnPressed;   // mouse or space is down on it
    HBITMAP hBitmap;
    HICON hIcon;
    };

  ButtonData *Data(HWND hWnd) { return (ButtonData*)AfxGetCtrlData(hWnd); }
  UINT Type(HWND hWnd) { return hWnd->dwStyle & BS_TYPEMASK; }
  BOOL IsPushType(UINT nType) { return nType == BS_PUSHBUTTON || nType == BS_DEFPUSHBUTTON; }
  BOOL IsCheckType(UINT nType)
    {
    return nType == BS_CHECKBOX || nType == BS_AUTOCHECKBOX || nType == BS_3STATE || nType == BS_AUTO3STATE
        || nType == BS_RADIOBUTTON || nType == BS_AUTORADIOBUTTON;
    }
  BOOL IsRadioType(UINT nType) { return nType == BS_RADIOBUTTON || nType == BS_AUTORADIOBUTTON; }
  }

static void Notify(HWND hWnd, UINT nCode)
  {
  AfxSendCommand(hWnd, nCode);
  }

//==================================================================================
// Painting
//==================================================================================

// Text with '&' mnemonics in the button's font; disabled is Win95 embossed
static void DrawLabel(HDC hDC, HWND hWnd, RECT rc, UINT nFormat, BOOL fDisabled, COLORREF crText)
  {
  if (fDisabled)
    {
    RECT rcShadow = rc;
    OffsetRect(&rcShadow, 1, 1);
    SetTextColor(hDC, AfxSysColorRef(COLOR_3DHILIGHT));
    DrawText(hDC, hWnd->strText.c_str(), -1, &rcShadow, nFormat);
    SetTextColor(hDC, AfxSysColorRef(COLOR_GRAYTEXT));
    }
  else SetTextColor(hDC, crText);
  DrawText(hDC, hWnd->strText.c_str(), -1, &rc, nFormat);
  }

static UINT TextFormat(HWND hWnd, UINT nDefaultHorz)
  {
  DWORD dwStyle = hWnd->dwStyle;
  UINT nFormat = 0;
  switch (dwStyle & (BS_LEFT | BS_RIGHT | BS_CENTER))
    {
    case BS_LEFT: nFormat |= DT_LEFT; break;
    case BS_RIGHT: nFormat |= DT_RIGHT; break;
    case BS_CENTER: nFormat |= DT_CENTER; break;
    default: nFormat |= nDefaultHorz; break;
    }
  if (dwStyle & BS_MULTILINE) nFormat |= DT_WORDBREAK;
  else
    {
    nFormat |= DT_SINGLELINE;
    switch (dwStyle & (BS_TOP | BS_BOTTOM | BS_VCENTER))
      {
      case BS_TOP: nFormat |= DT_TOP; break;
      case BS_BOTTOM: nFormat |= DT_BOTTOM; break;
      default: nFormat |= DT_VCENTER; break;
      }
    }
  return nFormat;
  }

// The image of BS_BITMAP/BS_ICON buttons, centred
static BOOL DrawImage(HDC hDC, HWND hWnd, const RECT &rc, int iOffset)
  {
  ButtonData *pData = Data(hWnd);
  if ((hWnd->dwStyle & BS_ICON) && pData->hIcon)
    {
    DrawIcon(hDC, (rc.left + rc.right - pData->hIcon->cx) / 2 + iOffset, (rc.top + rc.bottom - pData->hIcon->cy) / 2 + iOffset, pData->hIcon);
    return TRUE;
    }
  if ((hWnd->dwStyle & BS_BITMAP) && pData->hBitmap)
    {
    BITMAP bm;
    if (!GetObject(pData->hBitmap, sizeof(bm), &bm)) return TRUE;
    HDC hMemDC = CreateCompatibleDC(hDC);
    HGDIOBJ hOld = SelectObject(hMemDC, pData->hBitmap);
    BitBlt(hDC, (rc.left + rc.right - bm.bmWidth) / 2 + iOffset, (rc.top + rc.bottom - bm.bmHeight) / 2 + iOffset,
           bm.bmWidth, bm.bmHeight, hMemDC, 0, 0, SRCCOPY);
    SelectObject(hMemDC, hOld);
    DeleteDC(hMemDC);
    return TRUE;
    }
  return FALSE;
  }

static void PaintPushButton(HWND hWnd, HDC hDC)
  {
  ButtonData *pData = Data(hWnd);
  RECT rc;
  GetClientRect(hWnd, &rc);
  // Win32 asks the parent for the colours, but draws the face itself
  AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_BTN);
  BOOL fPushed = (pData->nState & BST_PUSHED) != 0;
  BOOL fDisabled = (hWnd->dwStyle & WS_DISABLED) != 0;
  HBRUSH hbrFrame = CreateSolidBrush(AfxSysColorRef(COLOR_WINDOWFRAME));
  if (Type(hWnd) == BS_DEFPUSHBUTTON || fPushed)
    {
    FrameRect(hDC, &rc, hbrFrame);
    InflateRect(&rc, -1, -1);
    }
  if (fPushed)
    {
    // Win95: a pressed button is flat with a shadow line inside the black frame
    AfxFillSysColor(hDC, rc, COLOR_3DFACE);
    FrameRect(hDC, &rc, GetSysColorBrush(COLOR_3DSHADOW));
    }
  else DrawFrameControl(hDC, &rc, DFC_BUTTON, DFCS_BUTTONPUSH);
  DeleteObject(hbrFrame);
  int iOffset = fPushed ? 1 : 0;
  RECT rcText = rc;
  InflateRect(&rcText, -2, -2);
  if (!DrawImage(hDC, hWnd, rcText, iOffset))
    {
    OffsetRect(&rcText, iOffset, iOffset);
    HGDIOBJ hOld = SelectObject(hDC, AfxWindowFont(hWnd));
    SetBkMode(hDC, TRANSPARENT);
    DrawLabel(hDC, hWnd, rcText, TextFormat(hWnd, DT_CENTER), fDisabled, AfxSysColorRef(COLOR_BTNTEXT));
    SelectObject(hDC, hOld);
    }
  if ((pData->nState & BST_FOCUS) && !fDisabled)
    {
    RECT rcFocus;
    GetClientRect(hWnd, &rcFocus);
    InflateRect(&rcFocus, -4, -4);
    DrawFocusRect(hDC, &rcFocus);
    }
  }

static void PaintCheckButton(HWND hWnd, HDC hDC)
  {
  ButtonData *pData = Data(hWnd);
  RECT rc;
  GetClientRect(hWnd, &rc);
  HBRUSH hbr = AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_STATIC);
  COLORREF crText = GetTextColor(hDC);
  if (hbr) FillRect(hDC, &rc, hbr);
  BOOL fDisabled = (hWnd->dwStyle & WS_DISABLED) != 0;
  UINT nType = Type(hWnd);
  // The box: 13 pixels at the left (BS_LEFTTEXT: at the right)
  const int iBox = 13;
  RECT rcBox = rc, rcText = rc;
  if (hWnd->dwStyle & BS_LEFTTEXT)
    {
    rcBox.left = rc.right - iBox;
    rcText.right = rcBox.left - 4;
    }
  else
    {
    rcBox.right = rc.left + iBox;
    rcText.left = rcBox.right + 4;
    }
  // The box is centred vertically unless BS_TOP/BS_BOTTOM
  if ((hWnd->dwStyle & (BS_TOP | BS_BOTTOM | BS_VCENTER)) == BS_TOP) rcBox.bottom = rcBox.top + iBox;
  else if ((hWnd->dwStyle & (BS_TOP | BS_BOTTOM | BS_VCENTER)) == BS_BOTTOM) rcBox.top = rcBox.bottom - iBox;
  UINT nBoxState = IsRadioType(nType) ? DFCS_BUTTONRADIO : DFCS_BUTTONCHECK;
  if ((nType == BS_3STATE || nType == BS_AUTO3STATE) && (pData->nState & BST_INDETERMINATE)) nBoxState |= DFCS_BUTTON3STATE | DFCS_CHECKED;
  else if (pData->nState & BST_CHECKED) nBoxState |= DFCS_CHECKED;
  if (pData->nState & BST_PUSHED) nBoxState |= DFCS_PUSHED;
  if (fDisabled) nBoxState |= DFCS_INACTIVE;
  AfxDrawCheckBox(hDC, rcBox, nBoxState);
  // The text
  HGDIOBJ hOld = SelectObject(hDC, AfxWindowFont(hWnd));
  int iOldMode = SetBkMode(hDC, TRANSPARENT);
  UINT nFormat = TextFormat(hWnd, DT_LEFT);
  if (!DrawImage(hDC, hWnd, rcText, 0))
    DrawLabel(hDC, hWnd, rcText, nFormat, fDisabled, crText);
  // The focus rect around the text
  if ((pData->nState & BST_FOCUS) && !hWnd->strText.empty())
    {
    RECT rcCalc = rcText;
    DrawText(hDC, hWnd->strText.c_str(), -1, &rcCalc, nFormat | DT_CALCRECT);
    // DT_CALCRECT keeps left/top: place it as the text was drawn
    int w = rcCalc.right - rcCalc.left, h = rcCalc.bottom - rcCalc.top;
    RECT rcFocus = rcText;
    if (nFormat & DT_RIGHT) rcFocus.left = rcText.right - w;
    else if (nFormat & DT_CENTER) rcFocus.left = (rcText.left + rcText.right - w) / 2;
    rcFocus.right = rcFocus.left + w;
    if (nFormat & DT_SINGLELINE)
      {
      if (nFormat & DT_VCENTER) rcFocus.top = (rcText.top + rcText.bottom - h) / 2;
      else if (nFormat & DT_BOTTOM) rcFocus.top = rcText.bottom - h;
      }
    rcFocus.bottom = rcFocus.top + h;
    InflateRect(&rcFocus, 1, 1);
    IntersectRect(&rcFocus, &rcFocus, &rc);
    DrawFocusRect(hDC, &rcFocus);
    }
  SetBkMode(hDC, iOldMode);
  SelectObject(hDC, hOld);
  }

static void PaintGroupBox(HWND hWnd, HDC hDC)
  {
  RECT rc;
  GetClientRect(hWnd, &rc);
  // Group boxes act like statics: WM_CTLCOLORSTATIC; the inside is not erased
  HBRUSH hbr = AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_STATIC);
  COLORREF crText = GetTextColor(hDC);
  HGDIOBJ hOld = SelectObject(hDC, AfxWindowFont(hWnd));
  TEXTMETRIC tm;
  GetTextMetrics(hDC, &tm);
  RECT rcFrame = rc;
  rcFrame.top += tm.tmHeight / 2 - 1;
  DrawEdge(hDC, &rcFrame, EDGE_ETCHED, BF_RECT);
  if (!hWnd->strText.empty())
    {
    RECT rcText = rc;
    InflateRect(&rcText, -7, 1);
    UINT nFormat = DT_SINGLELINE | DT_TOP | ((hWnd->dwStyle & BS_CENTER) == BS_CENTER ? DT_CENTER : (hWnd->dwStyle & BS_RIGHT) ? DT_RIGHT : DT_LEFT);
    RECT rcCalc = rcText;
    DrawText(hDC, hWnd->strText.c_str(), -1, &rcCalc, nFormat | DT_CALCRECT);
    int w = rcCalc.right - rcCalc.left;
    if (nFormat & DT_CENTER) rcText.left = (rcText.left + rcText.right - w) / 2;
    else if (nFormat & DT_RIGHT) rcText.left = rcText.right - w;
    rcText.right = rcText.left + w;
    rcText.bottom = rcText.top + tm.tmHeight;
    // There is a 1-pixel margin at the left, right and bottom
    RECT rcBack = rcText;
    rcBack.left--; rcBack.right++; rcBack.bottom++;
    if (hbr) FillRect(hDC, &rcBack, hbr);
    SetBkMode(hDC, TRANSPARENT);
    DrawLabel(hDC, hWnd, rcText, nFormat, (hWnd->dwStyle & WS_DISABLED) != 0, crText);
    }
  SelectObject(hDC, hOld);
  }

static void PaintOwnerDraw(HWND hWnd, HDC hDC, UINT nAction)
  {
  ButtonData *pData = Data(hWnd);
  DRAWITEMSTRUCT dis;
  dis.CtlType = ODT_BUTTON;
  dis.CtlID = (UINT)hWnd->nID;
  dis.itemID = 0;
  dis.itemAction = nAction;
  dis.itemState = ((pData->nState & BST_FOCUS) ? ODS_FOCUS : 0) | ((pData->nState & BST_PUSHED) ? ODS_SELECTED : 0)
                | ((hWnd->dwStyle & WS_DISABLED) ? ODS_DISABLED : 0);
  dis.hwndItem = hWnd;
  dis.hDC = hDC;
  GetClientRect(hWnd, &dis.rcItem);
  dis.itemData = 0;
  HGDIOBJ hOld = SelectObject(hDC, AfxWindowFont(hWnd));
  // Win32 sends WM_CTLCOLORBTN first (it sets up the DC), then WM_DRAWITEM
  AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_BTN);
  if (hWnd->pParent) SendMessage(hWnd->pParent, WM_DRAWITEM, hWnd->nID, (LPARAM)&dis);
  if (AfxIsLiveWindow(hWnd)) SelectObject(hDC, hOld);
  }

static void Paint(HWND hWnd, HDC hDC, UINT nAction)
  {
  UINT nType = Type(hWnd);
  if (IsPushType(nType)) PaintPushButton(hWnd, hDC);
  else if (nType == BS_GROUPBOX) PaintGroupBox(hWnd, hDC);
  else if (nType == BS_OWNERDRAW) PaintOwnerDraw(hWnd, hDC, nAction);
  else if (IsCheckType(nType)) PaintCheckButton(hWnd, hDC);
  else PaintPushButton(hWnd, hDC); // BS_USERBUTTON and unknown types
  }

// A state change: owner-drawn buttons are drawn at once (ODA_SELECT,
// ODA_FOCUS), as in Win32; the others are invalidated
static void StateChanged(HWND hWnd, UINT nAction)
  {
  if (Type(hWnd) == BS_OWNERDRAW)
    {
    if (!AfxIsReallyVisible(hWnd) || hWnd->fNoRedraw) return;
    HDC hDC = GetDC(hWnd);
    if (hDC)
      {
      PaintOwnerDraw(hWnd, hDC, nAction);
      ReleaseDC(hWnd, hDC);
      }
    return;
    }
  InvalidateRect(hWnd, NULL, FALSE);
  }

//==================================================================================
// Behaviour
//==================================================================================

// BS_AUTORADIOBUTTON: the other auto radio buttons of the group are unchecked
static void UncheckGroup(HWND hWnd)
  {
  HWND hParent = hWnd->pParent;
  if (!hParent) return;
  HWND hStart = GetNextDlgGroupItem(hParent, hWnd, TRUE);
  HWND h = hStart;
  for (int iGuard = 0; h && iGuard < 1000; iGuard++)
    {
    if (h != hWnd && AfxStrEqualNoCase(h->pClass->strName.c_str(), "Button") && Type(h) == BS_AUTORADIOBUTTON)
      SendMessage(h, BM_SETCHECK, BST_UNCHECKED, 0);
    h = GetNextDlgGroupItem(hParent, h, FALSE);
    if (h == hStart) break;
    }
  }

static void Click(HWND hWnd)
  {
  ButtonData *pData = Data(hWnd);
  switch (Type(hWnd))
    {
    case BS_AUTOCHECKBOX:
      SendMessage(hWnd, BM_SETCHECK, !(pData->nState & BST_CHECKED), 0);
      break;
    case BS_AUTORADIOBUTTON:
      SendMessage(hWnd, BM_SETCHECK, TRUE, 0);
      break;
    case BS_AUTO3STATE:
      SendMessage(hWnd, BM_SETCHECK, (pData->nState & BST_INDETERMINATE) ? 0 : ((pData->nState & 3) + 1), 0);
      break;
    }
  }

LRESULT CALLBACK AfxButtonWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  ButtonData *pData = Data(hWnd);
  if (!pData && nMsg != WM_NCCREATE) return DefWindowProc(hWnd, nMsg, wParam, lParam);
  switch (nMsg)
    {
    case WM_NCCREATE:
      pData = new ButtonData;
      memset(pData, 0, sizeof(ButtonData));
      AfxSetCtrlData(hWnd, pData);
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_NCDESTROY:
      delete pData;
      AfxSetCtrlData(hWnd, NULL);
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_GETDLGCODE:
      switch (Type(hWnd))
        {
        case BS_PUSHBUTTON: return DLGC_BUTTON | DLGC_UNDEFPUSHBUTTON;
        case BS_DEFPUSHBUTTON: return DLGC_BUTTON | DLGC_DEFPUSHBUTTON;
        case BS_RADIOBUTTON: case BS_AUTORADIOBUTTON: return DLGC_BUTTON | DLGC_RADIOBUTTON;
        case BS_GROUPBOX: return DLGC_STATIC;
        }
      return DLGC_BUTTON;
    case WM_NCHITTEST:
      // Group boxes are transparent for the mouse
      if (Type(hWnd) == BS_GROUPBOX) return HTTRANSPARENT;
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_ENABLE:
      InvalidateRect(hWnd, NULL, FALSE);
      return 0;
    case WM_ERASEBKGND:
      return 1;
    case WM_PAINT:
      {
      PAINTSTRUCT ps;
      HDC hDC = BeginPaint(hWnd, &ps);
      if (hDC) Paint(hWnd, hDC, ODA_DRAWENTIRE);
      if (AfxIsLiveWindow(hWnd)) EndPaint(hWnd, &ps);
      return 0;
      }
    case WM_LBUTTONDBLCLK:
      if ((hWnd->dwStyle & BS_NOTIFY) || IsRadioType(Type(hWnd)) || Type(hWnd) == BS_USERBUTTON || Type(hWnd) == BS_OWNERDRAW)
        {
        Notify(hWnd, BN_DOUBLECLICKED);
        return 0;
        }
      // fall through: a second click
    case WM_LBUTTONDOWN:
      if (Type(hWnd) == BS_GROUPBOX) return 0;
      SetCapture(hWnd);
      SetFocus(hWnd);
      if (!AfxIsLiveWindow(hWnd)) return 0;
      pData->fBtnPressed = TRUE;
      SendMessage(hWnd, BM_SETSTATE, TRUE, 0);
      return 0;
    case WM_KEYDOWN:
      if (wParam == VK_SPACE && Type(hWnd) != BS_GROUPBOX && !pData->fBtnPressed)
        {
        SendMessage(hWnd, BM_SETSTATE, TRUE, 0);
        pData->fBtnPressed = TRUE;
        SetCapture(hWnd);
        }
      return 0;
    case WM_KEYUP:
      if (wParam != VK_SPACE) return 0;
      // fall through
    case WM_LBUTTONUP:
      {
      if (!pData->fBtnPressed) return 0;
      pData->fBtnPressed = FALSE;
      if (!(pData->nState & BST_PUSHED))
        {
        if (GetCapture() == hWnd) ReleaseCapture();
        return 0;
        }
      SendMessage(hWnd, BM_SETSTATE, FALSE, 0);
      RECT rc;
      GetClientRect(hWnd, &rc);
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      if (nMsg == WM_KEYUP || PtInRect(&rc, pt))
        {
        Click(hWnd);
        if (GetCapture() == hWnd) ReleaseCapture();
        if (AfxIsLiveWindow(hWnd)) Notify(hWnd, BN_CLICKED);
        }
      else if (GetCapture() == hWnd) ReleaseCapture();
      return 0;
      }
    case WM_CAPTURECHANGED:
      if ((HWND)lParam != hWnd && pData->fBtnPressed)
        {
        pData->fBtnPressed = FALSE;
        if (pData->nState & BST_PUSHED) SendMessage(hWnd, BM_SETSTATE, FALSE, 0);
        }
      return 0;
    case WM_MOUSEMOVE:
      if (GetCapture() == hWnd && pData->fBtnPressed)
        {
        RECT rc;
        GetClientRect(hWnd, &rc);
        POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
        BOOL fIn = PtInRect(&rc, pt);
        if (fIn != ((pData->nState & BST_PUSHED) != 0)) SendMessage(hWnd, BM_SETSTATE, fIn, 0);
        }
      return 0;
    case WM_SETTEXT:
      DefWindowProc(hWnd, nMsg, wParam, lParam);
      InvalidateRect(hWnd, NULL, Type(hWnd) == BS_GROUPBOX);
      if (Type(hWnd) == BS_GROUPBOX && hWnd->pParent)
        {
        // The label covers part of the parent: let it paint there again
        RECT rc = hWnd->rcWindow;
        OffsetRect(&rc, -hWnd->pParent->rcClient.left, -hWnd->pParent->rcClient.top);
        InvalidateRect(hWnd->pParent, &rc, TRUE);
        }
      return TRUE;
    case WM_SETFONT:
      DefWindowProc(hWnd, nMsg, wParam, lParam);
      if (LOWORD(lParam)) InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case WM_SETFOCUS:
      pData->nState |= BST_FOCUS;
      StateChanged(hWnd, ODA_FOCUS);
      if (hWnd->dwStyle & BS_NOTIFY) Notify(hWnd, BN_SETFOCUS);
      return 0;
    case WM_KILLFOCUS:
      pData->nState &= ~BST_FOCUS;
      if (pData->fBtnPressed && GetCapture() == hWnd)
        {
        pData->fBtnPressed = FALSE;
        ReleaseCapture();
        if (pData->nState & BST_PUSHED) SendMessage(hWnd, BM_SETSTATE, FALSE, 0);
        }
      StateChanged(hWnd, ODA_FOCUS);
      if (hWnd->dwStyle & BS_NOTIFY) Notify(hWnd, BN_KILLFOCUS);
      return 0;
    case WM_SYSCOLORCHANGE:
      InvalidateRect(hWnd, NULL, FALSE);
      return 0;
    case BM_GETCHECK:
      return pData->nState & (BST_CHECKED | BST_INDETERMINATE);
    case BM_SETCHECK:
      {
      UINT nType = Type(hWnd);
      UINT nCheck = (UINT)wParam & 3;
      if (nType == BS_3STATE || nType == BS_AUTO3STATE) { if (nCheck > BST_INDETERMINATE) nCheck = BST_INDETERMINATE; }
      else if (nCheck > BST_CHECKED) nCheck = BST_CHECKED;
      if ((pData->nState & 3) != nCheck && IsCheckType(nType))
        {
        pData->nState = (pData->nState & ~3) | nCheck;
        InvalidateRect(hWnd, NULL, FALSE);
        }
      // A checked radio button with WS_TABSTOP handling: Win32 sets
      // WS_TABSTOP on the checked radio button of a group
      if (IsRadioType(nType))
        {
        if (nCheck) hWnd->dwStyle |= WS_TABSTOP;
        else hWnd->dwStyle &= ~WS_TABSTOP;
        }
      if (nType == BS_AUTORADIOBUTTON && nCheck == BST_CHECKED) UncheckGroup(hWnd);
      return 0;
      }
    case BM_GETSTATE:
      return pData->nState;
    case BM_SETSTATE:
      {
      UINT nOld = pData->nState;
      if (wParam) pData->nState |= BST_PUSHED;
      else pData->nState &= ~BST_PUSHED;
      if (nOld != pData->nState)
        {
        if (Type(hWnd) == BS_USERBUTTON || Type(hWnd) == BS_OWNERDRAW)
          Notify(hWnd, wParam ? BN_HILITE : BN_UNHILITE);
        if (AfxIsLiveWindow(hWnd)) StateChanged(hWnd, ODA_SELECT);
        }
      return 0;
      }
    case BM_SETSTYLE:
      {
      DWORD dwStyle = (hWnd->dwStyle & ~BS_TYPEMASK) | ((DWORD)wParam & BS_TYPEMASK);
      if (dwStyle != hWnd->dwStyle)
        {
        hWnd->dwStyle = dwStyle;
        if (LOWORD(lParam)) InvalidateRect(hWnd, NULL, FALSE);
        }
      return 0;
      }
    case BM_CLICK:
      SendMessage(hWnd, WM_LBUTTONDOWN, 0, 0);
      SendMessage(hWnd, WM_LBUTTONUP, 0, 0);
      return 0;
    case BM_GETIMAGE:
      if (wParam == IMAGE_BITMAP) return (LRESULT)pData->hBitmap;
      if (wParam == IMAGE_ICON) return (LRESULT)pData->hIcon;
      return 0;
    case BM_SETIMAGE:
      {
      LRESULT lOld = 0;
      if (wParam == IMAGE_BITMAP) { lOld = (LRESULT)pData->hBitmap; pData->hBitmap = (HBITMAP)lParam; }
      else if (wParam == IMAGE_ICON) { lOld = (LRESULT)pData->hIcon; pData->hIcon = (HICON)lParam; }
      InvalidateRect(hWnd, NULL, FALSE);
      return lOld;
      }
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }
