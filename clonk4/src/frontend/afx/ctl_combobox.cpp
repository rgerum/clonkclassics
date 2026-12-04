/* Port: the COMBOBOX window class (package A) */

/* Drop-down lists (CBS_DROPDOWNLIST) and drop-down combo boxes
   (CBS_DROPDOWN, with an Edit child), also owner-drawn (fixed/variable,
   with or without strings) and sorted. The list is a "ComboLBox" popup
   window (ctl_listbox.cpp) shown below the combo box while it is dropped
   down; the mouse is captured by it as in Win32. As in Win32 the height
   of the combo box in a template is its dropped-down height; the window
   itself is as high as its selection field. CB_ messages are passed to the
   list; CBN_ notifications go to the parent. Port: CBS_SIMPLE behaves
   like CBS_DROPDOWN (the frontend has none). */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

#include <algorithm>

// ctl_listbox.cpp
void AfxListBoxDrawItem(HWND hList, HDC hDC, int i, const RECT &rc, BOOL fSelected);
int AfxListBoxItemsHeight(HWND hList, int iMaxItems);
void AfxListBoxEnsureVisible(HWND hList, int i);
int AfxListBoxItemFromPoint(HWND hList, POINT ptClient, BOOL *pfOutside);

namespace
  {
  const UINT ListID = 1000, EditID = 1001;

  struct ComboData
    {
    HWND hList;
    HWND hEdit;
    WNDPROC pfnEditProc;   // the edit's own window procedure (it is subclassed)
    int iDroppedHeight;    // the template height
    int iFieldHeight;      // client height of the selection field
    BOOL fOwnerFieldHeight; // the field height came from WM_MEASUREITEM/CB_SETITEMHEIGHT
    BOOL fDropped;
    BOOL fFocus;
    BOOL fButtonDown;      // the click that dropped the list is still down
    BOOL fClosing;
    BOOL fSizing;
    int iSelAtDrop;
    BOOL fExtendedUI;
    };

  ComboData *Data(HWND hWnd) { return (ComboData*)AfxGetCtrlData(hWnd); }
  UINT Kind(HWND hWnd) { return hWnd->dwStyle & 3; }
  BOOL IsDropList(HWND hWnd) { return Kind(hWnd) == CBS_DROPDOWNLIST; }
  BOOL IsOwnerDraw(HWND hWnd) { return (hWnd->dwStyle & (CBS_OWNERDRAWFIXED | CBS_OWNERDRAWVARIABLE)) != 0; }
  BOOL HasStrings(HWND hWnd) { return !IsOwnerDraw(hWnd) || (hWnd->dwStyle & CBS_HASSTRINGS); }
  }

static void Notify(HWND hWnd, UINT nCode)
  {
  AfxSendCommand(hWnd, nCode);
  }

static LRESULT ToList(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  ComboData *pData = Data(hWnd);
  if (!pData || !AfxIsLiveWindow(pData->hList)) return CB_ERR;
  return SendMessage(pData->hList, nMsg, wParam, lParam);
  }

static int CurSel(HWND hWnd)
  {
  return (int)ToList(hWnd, LB_GETCURSEL, 0, 0);
  }

//==================================================================================
// Geometry
//==================================================================================

static void FieldRects(HWND hWnd, RECT &rcField, RECT &rcButton, RECT &rcText)
  {
  RECT rc;
  GetClientRect(hWnd, &rc);
  rcButton = rc;
  rcButton.left = std::max(rc.left, rc.right - (int)AFX_CXVSCROLL);
  rcField = rc;
  rcField.right = rcButton.left;
  rcText = rcField;
  InflateRect(&rcText, -1, -1);
  }

static int TextHeight(HWND hWnd)
  {
  SIZE size = { 0, 0 };
  AfxTextExtent(AfxWindowFont(hWnd), "Ay", 2, &size);
  return std::max<int>(size.cy, 1);
  }

// The window is as high as the field plus the client edge
static void FitHeight(HWND hWnd)
  {
  ComboData *pData = Data(hWnd);
  RECT rcEdge = { 0, 0, 0, pData->iFieldHeight };
  AdjustWindowRectEx(&rcEdge, hWnd->dwStyle, FALSE, hWnd->dwExStyle);
  int h = rcEdge.bottom - rcEdge.top;
  int w = hWnd->rcWindow.right - hWnd->rcWindow.left;
  if (hWnd->rcWindow.bottom - hWnd->rcWindow.top != h)
    {
    pData->fSizing = TRUE;
    SetWindowPos(hWnd, NULL, 0, 0, w, h, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    pData->fSizing = FALSE;
    }
  if (AfxIsLiveWindow(pData->hEdit))
    {
    RECT rcField, rcButton, rcText;
    FieldRects(hWnd, rcField, rcButton, rcText);
    MoveWindow(pData->hEdit, rcText.left + 1, rcText.top, rcText.right - rcText.left - 1, rcText.bottom - rcText.top, TRUE);
    }
  }

static void MeasureField(HWND hWnd)
  {
  ComboData *pData = Data(hWnd);
  if (pData->fOwnerFieldHeight) return;
  if (IsOwnerDraw(hWnd) && hWnd->pParent)
    {
    // The selection field: itemID -1; the list items: itemID 0 (fixed)
    MEASUREITEMSTRUCT mis = { ODT_COMBOBOX, (UINT)hWnd->nID, (UINT)-1, 0, (UINT)TextHeight(hWnd), 0 };
    SendMessage(hWnd->pParent, WM_MEASUREITEM, hWnd->nID, (LPARAM)&mis);
    pData->iFieldHeight = std::max<int>((int)mis.itemHeight, 1) + 4;
    if ((hWnd->dwStyle & CBS_OWNERDRAWFIXED) && AfxIsLiveWindow(pData->hList))
      {
      MEASUREITEMSTRUCT mis2 = { ODT_COMBOBOX, (UINT)hWnd->nID, 0, 0, (UINT)TextHeight(hWnd), 0 };
      SendMessage(hWnd->pParent, WM_MEASUREITEM, hWnd->nID, (LPARAM)&mis2);
      SendMessage(pData->hList, LB_SETITEMHEIGHT, 0, MAKELPARAM(std::max<int>((int)mis2.itemHeight, 1), 0));
      }
    pData->fOwnerFieldHeight = TRUE;
    }
  else pData->iFieldHeight = TextHeight(hWnd) + 4;
  }

//==================================================================================
// Dropping down
//==================================================================================

static void UpdateEditFromList(HWND hWnd)
  {
  ComboData *pData = Data(hWnd);
  if (!AfxIsLiveWindow(pData->hEdit)) return;
  int i = CurSel(hWnd);
  std::string s;
  if (i >= 0 && HasStrings(hWnd))
    {
    int n = (int)ToList(hWnd, LB_GETTEXTLEN, i, 0);
    std::vector<char> buf(std::max(n, 0) + 1, 0);
    ToList(hWnd, LB_GETTEXT, i, (LPARAM)buf.data());
    s = buf.data();
    }
  SetWindowText(pData->hEdit, s.c_str());
  SendMessage(pData->hEdit, EM_SETSEL, 0, -1);
  }

static void CloseUp(HWND hWnd, BOOL fOK)
  {
  ComboData *pData = Data(hWnd);
  if (!pData->fDropped || pData->fClosing) return;
  pData->fClosing = TRUE;
  pData->fDropped = FALSE;
  pData->fButtonDown = FALSE;
  HWND hList = pData->hList;
  if (AfxIsLiveWindow(hList) && GetCapture() == hList) ReleaseCapture();
  if (AfxIsLiveWindow(hList)) ShowWindow(hList, SW_HIDE);
  InvalidateRect(hWnd, NULL, TRUE);
  if (fOK)
    {
    if (CurSel(hWnd) != pData->iSelAtDrop)
      {
      UpdateEditFromList(hWnd);
      Notify(hWnd, CBN_SELCHANGE);
      }
    if (AfxIsLiveWindow(hWnd)) Notify(hWnd, CBN_SELENDOK);
    }
  else
    {
    ToList(hWnd, LB_SETCURSEL, (WPARAM)pData->iSelAtDrop, 0);
    Notify(hWnd, CBN_SELENDCANCEL);
    }
  if (AfxIsLiveWindow(hWnd))
    {
    Notify(hWnd, CBN_CLOSEUP);
    if (AfxIsLiveWindow(hWnd)) Data(hWnd)->fClosing = FALSE;
    }
  }

static void DropDown(HWND hWnd)
  {
  ComboData *pData = Data(hWnd);
  if (pData->fDropped || !AfxIsLiveWindow(pData->hList)) return;
  Notify(hWnd, CBN_DROPDOWN);
  if (!AfxIsLiveWindow(hWnd)) return;
  pData = Data(hWnd);
  // Below the combo box (above if there is no room), the template's dropped height
  RECT rcCombo = hWnd->rcWindow;
  int iCount = (int)ToList(hWnd, LB_GETCOUNT, 0, 0);
  int iItems = AfxListBoxItemsHeight(pData->hList, std::max(iCount, 1));
  if (iCount <= 0) iItems = (int)ToList(hWnd, LB_GETITEMHEIGHT, 0, 0);
  int iMax = pData->iDroppedHeight - (rcCombo.bottom - rcCombo.top);
  if (iMax < (int)ToList(hWnd, LB_GETITEMHEIGHT, 0, 0)) iMax = (int)ToList(hWnd, LB_GETITEMHEIGHT, 0, 0) + 2;
  int h = std::min(iItems + 2, iMax);
  int w = rcCombo.right - rcCombo.left;
  int x = rcCombo.left, y = rcCombo.bottom;
  int cyScreen = GetSystemMetrics(SM_CYSCREEN);
  if (y + h > cyScreen && rcCombo.top - h >= 0) y = rcCombo.top - h;
  pData->iSelAtDrop = CurSel(hWnd);
  // The list gets a scroll bar only when it needs one
  DWORD dwListStyle = pData->hList->dwStyle;
  BOOL fNeedScroll = iItems + 2 > h;
  if (fNeedScroll != ((dwListStyle & WS_VSCROLL) != 0))
    SetWindowLong(pData->hList, GWL_STYLE, (LONG)(fNeedScroll ? (dwListStyle | WS_VSCROLL) : (dwListStyle & ~WS_VSCROLL)));
  SetWindowPos(pData->hList, HWND_TOP, x, y, w, h, SWP_NOACTIVATE | SWP_SHOWWINDOW);
  if (pData->iSelAtDrop >= 0) AfxListBoxEnsureVisible(pData->hList, pData->iSelAtDrop);
  pData->fDropped = TRUE;
  SetCapture(pData->hList);
  InvalidateRect(hWnd, NULL, TRUE);
  }

// Mouse input of the dropped list (ctl_listbox.cpp sends it, screen coordinates)
LRESULT AfxComboDropDownMouse(HWND hCombo, HWND hList, UINT nMsg, POINT ptScreen)
  {
  ComboData *pData = Data(hCombo);
  if (!pData) return 0;
  if (nMsg == WM_CAPTURECHANGED)
    {
    // Someone else took the mouse: the list closes
    if (pData->fDropped && !pData->fClosing && GetCapture() != hList) CloseUp(hCombo, FALSE);
    return 0;
    }
  if (!pData->fDropped) return 0;
  POINT ptClient = { ptScreen.x - hList->rcClient.left, ptScreen.y - hList->rcClient.top };
  BOOL fInList = PtInRect(&hList->rcClient, ptScreen);
  switch (nMsg)
    {
    case WM_MOUSEMOVE:
      if (fInList)
        {
        BOOL fOutside;
        int i = AfxListBoxItemFromPoint(hList, ptClient, &fOutside);
        if (!fOutside && i >= 0 && i != CurSel(hCombo)) SendMessage(hList, LB_SETCURSEL, i, 0);
        }
      else if (pData->fButtonDown && GetKeyState(VK_LBUTTON) < 0 && ptScreen.x >= hList->rcWindow.left && ptScreen.x < hList->rcWindow.right)
        {
        // Dragging above or below the list scrolls it
        if (ptScreen.y >= hList->rcWindow.bottom)
          SendMessage(hList, WM_VSCROLL, SB_LINEDOWN, 0);
        }
      return 0;
    case WM_LBUTTONDOWN:
      if (fInList) return 0;  // chosen on release
      if (PtInRect(&hList->rcWindow, ptScreen))
        {
        // The list's scroll bar
        int iHit = (int)SendMessage(hList, WM_NCHITTEST, 0, MAKELPARAM(ptScreen.x, ptScreen.y));
        if (iHit == HTVSCROLL)
          {
          AfxNCRects nc;
          AfxGetNCRects(hList, nc);
          AfxScrollBarTrack(hList, SB_VERT, nc.rcVScroll, ptScreen);
          if (AfxIsLiveWindow(hList) && Data(hCombo) && Data(hCombo)->fDropped) SetCapture(hList);
          }
        return 0;
        }
      // A click outside closes the list (on the combo box itself too)
      CloseUp(hCombo, FALSE);
      return 0;
    case WM_LBUTTONUP:
      if (fInList)
        {
        BOOL fOutside;
        int i = AfxListBoxItemFromPoint(hList, ptClient, &fOutside);
        if (!fOutside && i >= 0)
          {
          SendMessage(hList, LB_SETCURSEL, i, 0);
          CloseUp(hCombo, TRUE);
          return 0;
          }
        }
      pData->fButtonDown = FALSE;
      return 0;
    }
  return 0;
  }

//==================================================================================
// Painting
//==================================================================================

static void Paint(HWND hWnd, HDC hDC)
  {
  ComboData *pData = Data(hWnd);
  RECT rcField, rcButton, rcText;
  FieldRects(hWnd, rcField, rcButton, rcText);
  BOOL fDisabled = (hWnd->dwStyle & WS_DISABLED) != 0;
  HBRUSH hbr = AfxGetCtlColorBrush(hWnd, hDC, fDisabled ? CTLCOLOR_STATIC : CTLCOLOR_EDIT);
  COLORREF crText = fDisabled ? AfxSysColorRef(COLOR_GRAYTEXT) : GetTextColor(hDC);
  if (hbr) FillRect(hDC, &rcField, hbr);
  UINT nArrow = DFCS_SCROLLCOMBOBOX | (pData->fDropped && pData->fButtonDown ? DFCS_PUSHED | DFCS_FLAT : 0) | (fDisabled ? DFCS_INACTIVE : 0);
  AfxDrawScrollArrow(hDC, rcButton, nArrow);
  if (!IsDropList(hWnd)) return; // the edit shows the text
  int i = CurSel(hWnd);
  BOOL fSelected = pData->fFocus && !pData->fDropped && !fDisabled;
  HGDIOBJ hOld = SelectObject(hDC, AfxWindowFont(hWnd));
  int iOldMode = SetBkMode(hDC, TRANSPARENT);
  RECT rcItem = rcText;
  InflateRect(&rcItem, -1, -1);
  if (IsOwnerDraw(hWnd))
    {
    DRAWITEMSTRUCT dis;
    dis.CtlType = ODT_COMBOBOX;
    dis.CtlID = (UINT)hWnd->nID;
    dis.itemID = (UINT)i;
    dis.itemAction = ODA_DRAWENTIRE;
    dis.itemState = ODS_COMBOBOXEDIT | (fSelected ? ODS_SELECTED | ODS_FOCUS : 0) | (fDisabled ? ODS_DISABLED : 0);
    dis.hwndItem = hWnd;
    dis.hDC = hDC;
    dis.rcItem = rcItem;
    dis.itemData = i >= 0 ? (ULONG_PTR)ToList(hWnd, LB_GETITEMDATA, i, 0) : 0;
    if (hWnd->pParent) SendMessage(hWnd->pParent, WM_DRAWITEM, hWnd->nID, (LPARAM)&dis);
    }
  else
    {
    SetTextColor(hDC, crText);
    if (fSelected) AfxFillSysColor(hDC, rcItem, COLOR_HIGHLIGHT);
    if (i >= 0) AfxListBoxDrawItem(pData->hList, hDC, i, rcItem, fSelected);
    if (fSelected) DrawFocusRect(hDC, &rcItem);
    }
  if (AfxIsLiveWindow(hWnd))
    {
    SetBkMode(hDC, iOldMode);
    SelectObject(hDC, hOld);
    }
  }

//==================================================================================
// Keyboard
//==================================================================================

static void SelectAndNotify(HWND hWnd, int i)
  {
  ComboData *pData = Data(hWnd);
  int n = (int)ToList(hWnd, LB_GETCOUNT, 0, 0);
  if (n <= 0) return;
  i = std::max(0, std::min(i, n - 1));
  if (pData->fDropped)
    {
    ToList(hWnd, LB_SETCURSEL, i, 0);
    return;
    }
  if (i == CurSel(hWnd)) return;
  ToList(hWnd, LB_SETCURSEL, i, 0);
  UpdateEditFromList(hWnd);
  InvalidateRect(hWnd, NULL, TRUE);
  Notify(hWnd, CBN_SELCHANGE);
  }

// TRUE if the key was used
static BOOL KeyDown(HWND hWnd, UINT nVK, BOOL fAlt)
  {
  ComboData *pData = Data(hWnd);
  if ((nVK == VK_F4 && !fAlt) || (fAlt && (nVK == VK_DOWN || nVK == VK_UP)))
    {
    if (pData->fDropped) CloseUp(hWnd, TRUE);
    else DropDown(hWnd);
    return TRUE;
    }
  if (pData->fDropped)
    {
    if (nVK == VK_RETURN) { CloseUp(hWnd, TRUE); return TRUE; }
    if (nVK == VK_ESCAPE) { CloseUp(hWnd, FALSE); return TRUE; }
    }
  int i = CurSel(hWnd);
  int iPage = 8;
  switch (nVK)
    {
    case VK_UP: SelectAndNotify(hWnd, i < 0 ? 0 : i - 1); break;
    case VK_DOWN: SelectAndNotify(hWnd, i < 0 ? 0 : i + 1); break;
    case VK_LEFT: if (!IsDropList(hWnd)) return FALSE; SelectAndNotify(hWnd, i < 0 ? 0 : i - 1); break;
    case VK_RIGHT: if (!IsDropList(hWnd)) return FALSE; SelectAndNotify(hWnd, i < 0 ? 0 : i + 1); break;
    case VK_PRIOR: SelectAndNotify(hWnd, i - iPage); break;
    case VK_NEXT: SelectAndNotify(hWnd, i + iPage); break;
    case VK_HOME: if (!IsDropList(hWnd)) return FALSE; SelectAndNotify(hWnd, 0); break;
    case VK_END: if (!IsDropList(hWnd)) return FALSE; SelectAndNotify(hWnd, (int)ToList(hWnd, LB_GETCOUNT, 0, 0) - 1); break;
    default: return FALSE;
    }
  if (pData->fDropped && AfxIsLiveWindow(pData->hList)) AfxListBoxEnsureVisible(pData->hList, CurSel(hWnd));
  return TRUE;
  }

// The edit of a drop-down combo box: arrows, F4 and Alt+arrows go to the combo box
static LRESULT CALLBACK ComboEditProc(HWND hEdit, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  HWND hCombo = hEdit->pParent;
  ComboData *pData = hCombo ? Data(hCombo) : NULL;
  WNDPROC pfnOld = pData ? pData->pfnEditProc : AfxEditWndProc;
  if (!pData) return CallWindowProc(pfnOld, hEdit, nMsg, wParam, lParam);
  switch (nMsg)
    {
    case WM_KEYDOWN: case WM_SYSKEYDOWN:
      if (wParam == VK_UP || wParam == VK_DOWN || wParam == VK_F4 || wParam == VK_PRIOR || wParam == VK_NEXT
          || (pData->fDropped && (wParam == VK_RETURN || wParam == VK_ESCAPE)))
        {
        if (KeyDown(hCombo, (UINT)wParam, nMsg == WM_SYSKEYDOWN)) return 0;
        }
      break;
    case WM_GETDLGCODE:
      {
      LRESULT l = CallWindowProc(pfnOld, hEdit, nMsg, wParam, lParam);
      if (pData->fDropped) l |= DLGC_WANTALLKEYS;
      return l;
      }
    }
  return CallWindowProc(pfnOld, hEdit, nMsg, wParam, lParam);
  }

//==================================================================================
// The window procedure
//==================================================================================

LRESULT CALLBACK AfxComboBoxWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  ComboData *pData = Data(hWnd);
  if (!pData && nMsg != WM_NCCREATE) return DefWindowProc(hWnd, nMsg, wParam, lParam);
  switch (nMsg)
    {
    case WM_NCCREATE:
      {
      pData = new ComboData;
      memset(pData, 0, sizeof(ComboData));
      pData->iSelAtDrop = -1;
      pData->iDroppedHeight = hWnd->rcWindow.bottom - hWnd->rcWindow.top;
      AfxSetCtrlData(hWnd, pData);
      if (Kind(hWnd) == CBS_SIMPLE) hWnd->dwStyle = (hWnd->dwStyle & ~3) | CBS_DROPDOWN;
      // The Win95 combo box: a sunken field with the button inside
      // (WS_VSCROLL/WS_HSCROLL are for the list, not the combo box window)
      DWORD dwStyle = hWnd->dwStyle & ~(WS_BORDER | WS_VSCROLL | WS_HSCROLL);
      SetWindowLong(hWnd, GWL_STYLE, (LONG)dwStyle);
      SetWindowLong(hWnd, GWL_EXSTYLE, (LONG)(hWnd->dwExStyle | WS_EX_CLIENTEDGE));
      return TRUE;
      }
    case WM_CREATE:
      {
      CREATESTRUCT *pcs = (CREATESTRUCT*)lParam;
      // The list: a popup owned by the dialog
      DWORD dwListStyle = WS_POPUP | WS_BORDER | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT;
      if (hWnd->dwStyle & CBS_OWNERDRAWFIXED) dwListStyle |= LBS_OWNERDRAWFIXED;
      if (hWnd->dwStyle & CBS_OWNERDRAWVARIABLE) dwListStyle |= LBS_OWNERDRAWVARIABLE;
      if (hWnd->dwStyle & CBS_SORT) dwListStyle |= LBS_SORT;
      if (hWnd->dwStyle & CBS_HASSTRINGS) dwListStyle |= LBS_HASSTRINGS;
      if (hWnd->dwStyle & CBS_DISABLENOSCROLL) dwListStyle |= LBS_DISABLENOSCROLL;
      HWND hOwner = AfxTopLevel(hWnd);
      pData->hList = CreateWindowEx(WS_EX_TOOLWINDOW, "ComboLBox", "", dwListStyle, 0, 0,
                                    hWnd->rcWindow.right - hWnd->rcWindow.left, 100, hOwner, NULL,
                                    pcs ? pcs->hInstance : NULL, (LPVOID)hWnd);
      if (!pData->hList) return -1;
      SetWindowLong(pData->hList, GWL_ID, ListID);
      if (!IsDropList(hWnd))
        {
        pData->hEdit = CreateWindowEx(0, "Edit", "", WS_CHILD | WS_VISIBLE | ((hWnd->dwStyle & CBS_AUTOHSCROLL) ? ES_AUTOHSCROLL : 0),
                                      0, 0, 10, 10, hWnd, (HMENU)(UINT_PTR)EditID, pcs ? pcs->hInstance : NULL, NULL);
        if (pData->hEdit)
          {
          pData->pfnEditProc = pData->hEdit->pfnWndProc;
          pData->hEdit->pfnWndProc = ComboEditProc;
          }
        }
      MeasureField(hWnd);
      FitHeight(hWnd);
      return 0;
      }
    case WM_NCDESTROY:
      if (AfxIsLiveWindow(pData->hList)) DestroyWindow(pData->hList);
      delete pData;
      AfxSetCtrlData(hWnd, NULL);
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_WINDOWPOSCHANGING:
      {
      // A new height is the dropped height; the window keeps its field height
      WINDOWPOS *pwp = (WINDOWPOS*)lParam;
      if (pwp && !(pwp->flags & SWP_NOSIZE) && !pData->fSizing)
        {
        RECT rcEdge = { 0, 0, 0, pData->iFieldHeight };
        AdjustWindowRectEx(&rcEdge, hWnd->dwStyle, FALSE, hWnd->dwExStyle);
        int h = rcEdge.bottom - rcEdge.top;
        if (pwp->cy != h && pData->iFieldHeight > 0)
          {
          pData->iDroppedHeight = pwp->cy;
          pwp->cy = h;
          }
        }
      return 0;
      }
    case WM_SIZE:
      if (AfxIsLiveWindow(pData->hEdit))
        {
        RECT rcField, rcButton, rcText;
        FieldRects(hWnd, rcField, rcButton, rcText);
        MoveWindow(pData->hEdit, rcText.left + 1, rcText.top, rcText.right - rcText.left - 1, rcText.bottom - rcText.top, TRUE);
        }
      return 0;
    case WM_SETFONT:
      DefWindowProc(hWnd, nMsg, wParam, lParam);
      if (AfxIsLiveWindow(pData->hList)) SendMessage(pData->hList, WM_SETFONT, wParam, FALSE);
      if (AfxIsLiveWindow(pData->hEdit)) SendMessage(pData->hEdit, WM_SETFONT, wParam, FALSE);
      if (!IsOwnerDraw(hWnd) && AfxIsLiveWindow(pData->hList))
        SendMessage(pData->hList, LB_SETITEMHEIGHT, 0, MAKELPARAM(TextHeight(hWnd), 0));
      MeasureField(hWnd);
      FitHeight(hWnd);
      if (LOWORD(lParam)) InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case WM_GETDLGCODE:
      return DLGC_WANTARROWS | DLGC_WANTCHARS | (pData->fDropped ? DLGC_WANTMESSAGE : 0);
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
      if (AfxIsLiveWindow(pData->hEdit)) EnableWindow(pData->hEdit, (BOOL)wParam);
      if (!wParam && pData->fDropped) CloseUp(hWnd, FALSE);
      InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case WM_SETFOCUS:
      if (AfxIsLiveWindow(pData->hEdit))
        {
        SetFocus(pData->hEdit);
        SendMessage(pData->hEdit, EM_SETSEL, 0, -1);
        return 0;
        }
      if (!pData->fFocus)
        {
        pData->fFocus = TRUE;
        InvalidateRect(hWnd, NULL, TRUE);
        Notify(hWnd, CBN_SETFOCUS);
        }
      return 0;
    case WM_KILLFOCUS:
      {
      HWND hNew = (HWND)wParam;
      if (hNew && (hNew == pData->hEdit || hNew == pData->hList)) return 0;
      if (pData->fDropped) CloseUp(hWnd, FALSE);
      if (!AfxIsLiveWindow(hWnd)) return 0;
      if (pData->fFocus)
        {
        pData->fFocus = FALSE;
        InvalidateRect(hWnd, NULL, TRUE);
        Notify(hWnd, CBN_KILLFOCUS);
        }
      return 0;
      }
    case WM_COMMAND:
      if ((HWND)lParam == pData->hEdit && pData->hEdit)
        {
        switch (HIWORD(wParam))
          {
          case EN_CHANGE: Notify(hWnd, CBN_EDITCHANGE); break;
          case EN_UPDATE: Notify(hWnd, CBN_EDITUPDATE); break;
          case EN_SETFOCUS:
            if (!pData->fFocus) { pData->fFocus = TRUE; Notify(hWnd, CBN_SETFOCUS); }
            break;
          case EN_KILLFOCUS:
            {
            HWND hNew = GetFocus();
            if (hNew != hWnd && hNew != pData->hList)
              {
              if (pData->fDropped) CloseUp(hWnd, FALSE);
              if (AfxIsLiveWindow(hWnd) && pData->fFocus) { pData->fFocus = FALSE; Notify(hWnd, CBN_KILLFOCUS); }
              }
            break;
            }
          }
        }
      return 0;
    case WM_LBUTTONDOWN: case WM_LBUTTONDBLCLK:
      {
      if (GetFocus() != hWnd && GetFocus() != pData->hEdit) SetFocus(hWnd);
      if (!AfxIsLiveWindow(hWnd)) return 0;
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      RECT rcField, rcButton, rcText;
      FieldRects(hWnd, rcField, rcButton, rcText);
      if (!IsDropList(hWnd) && !PtInRect(&rcButton, pt)) return 0;
      if (pData->fDropped) CloseUp(hWnd, TRUE);
      else
        {
        DropDown(hWnd);
        if (AfxIsLiveWindow(hWnd)) Data(hWnd)->fButtonDown = TRUE;
        }
      return 0;
      }
    case WM_KEYDOWN: case WM_SYSKEYDOWN:
      if (KeyDown(hWnd, (UINT)wParam, nMsg == WM_SYSKEYDOWN)) return 0;
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_CHAR:
      if (IsDropList(hWnd) && HasStrings(hWnd) && wParam >= 32)
        {
        char sz[2] = { (char)wParam, 0 };
        int i = (int)ToList(hWnd, LB_FINDSTRING, (WPARAM)CurSel(hWnd), (LPARAM)sz);
        if (i >= 0) SelectAndNotify(hWnd, i);
        if (pData->fDropped && AfxIsLiveWindow(pData->hList)) AfxListBoxEnsureVisible(pData->hList, CurSel(hWnd));
        }
      return 0;
    case WM_MOUSEWHEEL:
      if (!pData->fDropped) SelectAndNotify(hWnd, CurSel(hWnd) - (short)HIWORD(wParam) / 120);
      return 0;
    case WM_GETTEXT: case WM_GETTEXTLENGTH:
      {
      if (AfxIsLiveWindow(pData->hEdit)) return SendMessage(pData->hEdit, nMsg, wParam, lParam);
      int i = CurSel(hWnd);
      std::string s;
      if (i >= 0 && HasStrings(hWnd))
        {
        int n = (int)ToList(hWnd, LB_GETTEXTLEN, i, 0);
        std::vector<char> buf(std::max(n, 0) + 1, 0);
        ToList(hWnd, LB_GETTEXT, i, (LPARAM)buf.data());
        s = buf.data();
        }
      if (nMsg == WM_GETTEXTLENGTH) return (LRESULT)s.size();
      if (!lParam || wParam < 1) return 0;
      int n = std::min<int>((int)s.size(), (int)wParam - 1);
      memcpy((char*)lParam, s.c_str(), n);
      ((char*)lParam)[n] = 0;
      return n;
      }
    case WM_SETTEXT:
      {
      if (AfxIsLiveWindow(pData->hEdit)) return SendMessage(pData->hEdit, nMsg, wParam, lParam);
      int i = (int)ToList(hWnd, LB_FINDSTRINGEXACT, (WPARAM)-1, lParam);
      if (i < 0) return CB_ERR;
      ToList(hWnd, LB_SETCURSEL, i, 0);
      InvalidateRect(hWnd, NULL, TRUE);
      return TRUE;
      }

    // CB_ messages
    case CB_ADDSTRING:
      return ToList(hWnd, LB_ADDSTRING, 0, lParam);
    case CB_INSERTSTRING:
      return ToList(hWnd, LB_INSERTSTRING, wParam, lParam);
    case CB_DELETESTRING:
      {
      LRESULT l = ToList(hWnd, LB_DELETESTRING, wParam, 0);
      InvalidateRect(hWnd, NULL, TRUE);
      return l;
      }
    case CB_RESETCONTENT:
      ToList(hWnd, LB_RESETCONTENT, 0, 0);
      if (AfxIsLiveWindow(pData->hEdit)) SetWindowText(pData->hEdit, "");
      InvalidateRect(hWnd, NULL, TRUE);
      return CB_OKAY;
    case CB_GETCOUNT:
      return ToList(hWnd, LB_GETCOUNT, 0, 0);
    case CB_GETCURSEL:
      return CurSel(hWnd);
    case CB_SETCURSEL:
      {
      int i = (int)(INT_PTR)wParam;
      LRESULT l = ToList(hWnd, LB_SETCURSEL, (WPARAM)i, 0);
      if (pData->fDropped && i >= 0) AfxListBoxEnsureVisible(pData->hList, i);
      UpdateEditFromList(hWnd);
      InvalidateRect(hWnd, NULL, TRUE);
      return (i < 0 || l == LB_ERR) ? CB_ERR : l;
      }
    case CB_GETLBTEXT:
      return ToList(hWnd, LB_GETTEXT, wParam, lParam);
    case CB_GETLBTEXTLEN:
      return ToList(hWnd, LB_GETTEXTLEN, wParam, 0);
    case CB_FINDSTRING:
      return ToList(hWnd, LB_FINDSTRING, wParam, lParam);
    case CB_FINDSTRINGEXACT:
      return ToList(hWnd, LB_FINDSTRINGEXACT, wParam, lParam);
    case CB_SELECTSTRING:
      {
      int i = (int)ToList(hWnd, LB_FINDSTRING, wParam, lParam);
      if (i < 0) return CB_ERR;
      ToList(hWnd, LB_SETCURSEL, i, 0);
      UpdateEditFromList(hWnd);
      InvalidateRect(hWnd, NULL, TRUE);
      return i;
      }
    case CB_GETITEMDATA:
      return ToList(hWnd, LB_GETITEMDATA, wParam, 0);
    case CB_SETITEMDATA:
      return ToList(hWnd, LB_SETITEMDATA, wParam, lParam);
    case CB_SETITEMHEIGHT:
      if ((int)(INT_PTR)wParam == -1)
        {
        int h = (int)LOWORD(lParam);
        if (h <= 0 || h > 255) return CB_ERR;
        pData->iFieldHeight = h + 4;
        pData->fOwnerFieldHeight = TRUE;
        FitHeight(hWnd);
        InvalidateRect(hWnd, NULL, TRUE);
        return 0;
        }
      return ToList(hWnd, LB_SETITEMHEIGHT, wParam, lParam);
    case CB_GETITEMHEIGHT:
      if ((int)(INT_PTR)wParam == -1) return pData->iFieldHeight - 4;
      return ToList(hWnd, LB_GETITEMHEIGHT, wParam, 0);
    case CB_SHOWDROPDOWN:
      if (wParam) DropDown(hWnd);
      else CloseUp(hWnd, FALSE);
      return TRUE;
    case CB_GETDROPPEDSTATE:
      return pData->fDropped;
    case CB_GETDROPPEDCONTROLRECT:
      if (lParam)
        {
        RECT *prc = (RECT*)lParam;
        *prc = hWnd->rcWindow;
        prc->bottom = prc->top + std::max<int>(pData->iDroppedHeight, prc->bottom - prc->top);
        }
      return CB_OKAY;
    case CB_SETEXTENDEDUI:
      pData->fExtendedUI = (BOOL)wParam;
      return CB_OKAY;
    case CB_GETEXTENDEDUI:
      return pData->fExtendedUI;
    case CB_LIMITTEXT:
      if (!AfxIsLiveWindow(pData->hEdit)) return CB_ERR;
      SendMessage(pData->hEdit, EM_LIMITTEXT, wParam, 0);
      return TRUE;
    case CB_GETEDITSEL:
      if (!AfxIsLiveWindow(pData->hEdit)) return CB_ERR;
      return SendMessage(pData->hEdit, EM_GETSEL, wParam, lParam);
    case CB_SETEDITSEL:
      if (!AfxIsLiveWindow(pData->hEdit)) return CB_ERR;
      SendMessage(pData->hEdit, EM_SETSEL, (WPARAM)(short)LOWORD(lParam), (LPARAM)(short)HIWORD(lParam));
      return TRUE;
    case CB_DIR:
      return CB_ERR; // Port: not used by the frontend
    case WM_CUT: case WM_COPY: case WM_PASTE: case WM_CLEAR: case WM_UNDO:
      if (AfxIsLiveWindow(pData->hEdit)) return SendMessage(pData->hEdit, nMsg, wParam, lParam);
      return 0;
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }
