/* Port: the dialog manager and CDialog (package A) */

/* DefDlgProc ("#32770"), the dialog keyboard interface of IsDialogMessage
   (Tab and Shift+Tab, arrows in groups, Enter for the default button, Esc
   for IDCANCEL, mnemonics), the default push button, the dialog item
   functions, EndDialog, and MFC 4.2's CDialog with its modal loop
   (DoModal: PreModal, CreateDlgIndirect, RunModalLoop, PostModal). The
   tab and group searches follow the documented Win32 behaviour (as
   reimplemented by Wine/ReactOS). */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

//==================================================================================
// Dialog data
//==================================================================================

static BOOL IsDialogWindow(HWND hWnd)
  {
  return AfxIsLiveWindow(hWnd) && (hWnd->fDialog || hWnd->pClass->strName == "#32770");
  }

AfxDlgData *AfxGetDlgData(HWND hDlg)
  {
  if (!IsDialogWindow(hDlg)) return NULL;
  if (!hDlg->pCtrlData)
    {
    AfxDlgData *pData = new AfxDlgData;
    memset(pData, 0, sizeof(AfxDlgData));
    hDlg->pCtrlData = pData;
    }
  return (AfxDlgData*)hDlg->pCtrlData;
  }

HWND AfxGetParentDialog(HWND hCtl)
  {
  for (HWND h = AfxIsLiveWindow(hCtl) ? hCtl->pParent : NULL; h; h = h->pParent)
    if (IsDialogWindow(h)) return h;
  return NULL;
  }

//==================================================================================
// Dialog item functions
//==================================================================================

HWND GetDlgItem(HWND hDlg, int nIDDlgItem)
  {
  if (!AfxIsLiveWindow(hDlg)) return NULL;
  for (HWND hChild : hDlg->Children)
    if ((WORD)hChild->nID == (WORD)nIDDlgItem) return hChild;
  return NULL;
  }

BOOL SetDlgItemText(HWND hDlg, int nIDDlgItem, LPCSTR lpString)
  {
  HWND hCtl = GetDlgItem(hDlg, nIDDlgItem);
  return hCtl ? SetWindowText(hCtl, lpString) : FALSE;
  }

UINT GetDlgItemText(HWND hDlg, int nIDDlgItem, LPSTR lpString, int cchMax)
  {
  if (lpString && cchMax > 0) lpString[0] = 0;
  HWND hCtl = GetDlgItem(hDlg, nIDDlgItem);
  return hCtl ? (UINT)GetWindowText(hCtl, lpString, cchMax) : 0;
  }

BOOL SetDlgItemInt(HWND hDlg, int nIDDlgItem, UINT uValue, BOOL bSigned)
  {
  char sz[32];
  if (bSigned) snprintf(sz, sizeof(sz), "%d", (int)uValue);
  else snprintf(sz, sizeof(sz), "%u", uValue);
  return SetDlgItemText(hDlg, nIDDlgItem, sz);
  }

UINT GetDlgItemInt(HWND hDlg, int nIDDlgItem, BOOL *lpTranslated, BOOL bSigned)
  {
  if (lpTranslated) *lpTranslated = FALSE;
  char sz[64];
  if (!GetDlgItem(hDlg, nIDDlgItem)) return 0;
  GetDlgItemText(hDlg, nIDDlgItem, sz, sizeof(sz));
  // Leading and trailing blanks are allowed, nothing else
  const char *p = sz;
  while (*p == ' ' || *p == '\t') p++;
  BOOL fNeg = FALSE;
  if (bSigned && *p == '-') { fNeg = TRUE; p++; }
  else if (*p == '+') p++;
  if (*p < '0' || *p > '9') return 0;
  unsigned long long n = 0;
  while (*p >= '0' && *p <= '9')
    {
    n = n * 10 + (unsigned)(*p++ - '0');
    if (n > 0xFFFFFFFFull) return 0;
    }
  while (*p == ' ' || *p == '\t') p++;
  if (*p) return 0;
  if (bSigned)
    {
    if ((!fNeg && n > 0x7FFFFFFFull) || (fNeg && n > 0x80000000ull)) return 0;
    if (lpTranslated) *lpTranslated = TRUE;
    return fNeg ? (UINT)(-(long long)n) : (UINT)n;
    }
  if (lpTranslated) *lpTranslated = TRUE;
  return (UINT)n;
  }

LRESULT SendDlgItemMessage(HWND hDlg, int nIDDlgItem, UINT Msg, WPARAM wParam, LPARAM lParam)
  {
  HWND hCtl = GetDlgItem(hDlg, nIDDlgItem);
  return hCtl ? SendMessage(hCtl, Msg, wParam, lParam) : 0;
  }

BOOL CheckDlgButton(HWND hDlg, int nIDButton, UINT uCheck)
  {
  SendDlgItemMessage(hDlg, nIDButton, BM_SETCHECK, uCheck, 0);
  return TRUE;
  }

UINT IsDlgButtonChecked(HWND hDlg, int nIDButton)
  {
  return (UINT)SendDlgItemMessage(hDlg, nIDButton, BM_GETCHECK, 0, 0);
  }

BOOL CheckRadioButton(HWND hDlg, int nIDFirstButton, int nIDLastButton, int nIDCheckButton)
  {
  for (int nID = nIDFirstButton; nID <= nIDLastButton; nID++)
    SendDlgItemMessage(hDlg, nID, BM_SETCHECK, nID == nIDCheckButton ? BST_CHECKED : BST_UNCHECKED, 0);
  return TRUE;
  }

//==================================================================================
// Tab and group order
//==================================================================================

static DWORD Style(HWND hWnd) { return (DWORD)GetWindowLong(hWnd, GWL_STYLE); }
static DWORD ExStyle(HWND hWnd) { return (DWORD)GetWindowLong(hWnd, GWL_EXSTYLE); }

static HWND NextTabItem(HWND hwndMain, HWND hwndDlg, HWND hwndCtrl, BOOL fPrevious)
  {
  UINT wndSearch = fPrevious ? GW_HWNDPREV : GW_HWNDNEXT;
  HWND hChildFirst = NULL;
  if (!hwndCtrl)
    {
    hChildFirst = GetWindow(hwndDlg, GW_CHILD);
    if (fPrevious) hChildFirst = GetWindow(hChildFirst, GW_HWNDLAST);
    }
  else if (IsChild(hwndMain, hwndCtrl))
    {
    hChildFirst = GetWindow(hwndCtrl, wndSearch);
    if (!hChildFirst)
      {
      if (GetParent(hwndCtrl) != hwndMain)
        // i.e. if we are not at the top level of the recursion
        hChildFirst = GetWindow(GetParent(hwndCtrl), wndSearch);
      else
        hChildFirst = GetWindow(hwndCtrl, fPrevious ? GW_HWNDLAST : GW_HWNDFIRST);
      }
    }
  while (hChildFirst)
    {
    DWORD dsStyle = Style(hChildFirst);
    DWORD exStyle = ExStyle(hChildFirst);
    if ((exStyle & WS_EX_CONTROLPARENT) && (dsStyle & WS_VISIBLE) && !(dsStyle & WS_DISABLED))
      {
      HWND retWnd = NextTabItem(hwndMain, hChildFirst, NULL, fPrevious);
      if (retWnd) return retWnd;
      }
    else if ((dsStyle & WS_TABSTOP) && (dsStyle & WS_VISIBLE) && !(dsStyle & WS_DISABLED))
      return hChildFirst;
    hChildFirst = GetWindow(hChildFirst, wndSearch);
    }
  HWND retWnd = NULL;
  if (hwndCtrl)
    {
    HWND hParent = GetParent(hwndCtrl);
    while (hParent)
      {
      if (hParent == hwndMain) break;
      retWnd = NextTabItem(hwndMain, GetParent(hParent), hParent, fPrevious);
      if (retWnd) break;
      hParent = GetParent(hParent);
      }
    if (!retWnd) retWnd = NextTabItem(hwndMain, hwndMain, NULL, fPrevious);
    }
  return retWnd ? retWnd : hwndCtrl;
  }

HWND GetNextDlgTabItem(HWND hDlg, HWND hCtl, BOOL bPrevious)
  {
  if (!AfxIsLiveWindow(hDlg)) return NULL;
  if (hCtl && !AfxIsLiveWindow(hCtl)) return NULL;
  if (hDlg == hCtl) hCtl = NULL;
  if (!hCtl && bPrevious) return NULL;
  return NextTabItem(hDlg, hDlg, hCtl, bPrevious);
  }

HWND GetNextDlgGroupItem(HWND hDlg, HWND hCtl, BOOL bPrevious)
  {
  if (!AfxIsLiveWindow(hDlg)) return NULL;
  HWND hwnd, hwndNext, retvalue, hwndLastGroup = NULL;
  BOOL fLooped = FALSE, fSkipping = FALSE;
  if (hDlg == hCtl) hCtl = NULL;
  if (!hCtl && bPrevious) return NULL;
  if (hCtl)
    {
    // Make sure hCtl is a descendant of the dialog
    HWND parent = GetParent(hCtl);
    while (parent && parent != hDlg) parent = GetParent(parent);
    if (parent != hDlg) return NULL;
    }
  else
    {
    // No control specified: start from the beginning
    if (!(hCtl = GetWindow(hDlg, GW_CHILD))) return NULL;
    if ((Style(hCtl) & (WS_VISIBLE | WS_DISABLED)) == WS_VISIBLE) return hCtl;
    }
  // Always go forward around the group and list of controls; for the
  // previous control keep track; for the next break when you find one
  retvalue = hCtl;
  hwnd = hCtl;
  for (;;)
    {
    hwndNext = GetWindow(hwnd, GW_HWNDNEXT);
    while (!hwndNext)
      {
      // Climb out until there is a next sibling of the ancestor or we reach
      // the top (in which case we loop back to the start)
      if (hDlg == GetParent(hwnd))
        {
        // Wrap around to the beginning of the list, within the same group (once only)
        if (fLooped) return retvalue;
        fLooped = TRUE;
        hwndNext = GetWindow(hDlg, GW_CHILD);
        }
      else
        {
        hwnd = GetParent(hwnd);
        hwndNext = GetWindow(hwnd, GW_HWNDNEXT);
        }
      }
    hwnd = hwndNext;
    // Wander down the leading edge of controlparents
    while ((ExStyle(hwnd) & WS_EX_CONTROLPARENT) && (Style(hwnd) & (WS_VISIBLE | WS_DISABLED)) == WS_VISIBLE
           && (hwndNext = GetWindow(hwnd, GW_CHILD)))
      hwnd = hwndNext;
    if (Style(hwnd) & WS_GROUP)
      {
      hwndLastGroup = hwnd;
      if (!fSkipping) fSkipping = TRUE; // look for the beginning of the group
      }
    if (hwnd == hCtl)
      {
      if (!fSkipping) break;
      if (hwndLastGroup == hwnd) break;
      hwnd = hwndLastGroup;
      fSkipping = FALSE;
      fLooped = FALSE;
      }
    if (!fSkipping && (Style(hwnd) & (WS_VISIBLE | WS_DISABLED)) == WS_VISIBLE)
      {
      retvalue = hwnd;
      if (!bPrevious) break;
      }
    }
  return retvalue;
  }

//==================================================================================
// Focus and the default push button
//==================================================================================

static HWND FindDefButton(HWND hDlg)
  {
  for (HWND hChild : hDlg->Children)
    if (SendMessage(hChild, WM_GETDLGCODE, 0, 0) & DLGC_DEFPUSHBUTTON) return hChild;
  return NULL;
  }

// Win32's CheckDefPushButton: a push button with the focus shows as the
// default; otherwise the dialog's default ID does
void AfxCheckDefPushButton(HWND hDlg, HWND hNew)
  {
  AfxDlgData *pData = AfxGetDlgData(hDlg);
  if (!pData) return;
  HWND hCurDef = FindDefButton(hDlg);
  HWND hTarget = NULL;
  UINT nCode = (AfxIsLiveWindow(hNew) && hNew->pParent == hDlg) ? (UINT)SendMessage(hNew, WM_GETDLGCODE, 0, 0) : 0;
  if (nCode & (DLGC_UNDEFPUSHBUTTON | DLGC_DEFPUSHBUTTON)) hTarget = hNew;
  else if (pData->fHasDefID)
    {
    HWND hDef = GetDlgItem(hDlg, (int)pData->nDefID);
    if (hDef && (SendMessage(hDef, WM_GETDLGCODE, 0, 0) & (DLGC_UNDEFPUSHBUTTON | DLGC_DEFPUSHBUTTON))) hTarget = hDef;
    }
  else hTarget = hCurDef;
  if (hCurDef && hCurDef != hTarget) SendMessage(hCurDef, BM_SETSTYLE, BS_PUSHBUTTON, TRUE);
  if (hTarget && hTarget != hCurDef) SendMessage(hTarget, BM_SETSTYLE, BS_DEFPUSHBUTTON, TRUE);
  hDlg->pDefButton = hTarget;
  }

void AfxDlgSetFocus(HWND hDlg, HWND hCtl)
  {
  if (!AfxIsLiveWindow(hCtl)) return;
  if (SendMessage(hCtl, WM_GETDLGCODE, 0, 0) & DLGC_HASSETSEL) SendMessage(hCtl, EM_SETSEL, 0, -1);
  SetFocus(hCtl);
  (void)hDlg;
  }

static void SaveFocus(HWND hDlg)
  {
  HWND hFocus = GetFocus();
  if (hFocus && IsChild(hDlg, hFocus)) hDlg->pLastFocus = hFocus;
  }

static void RestoreFocus(HWND hDlg, BOOL fJustActivate)
  {
  if (!AfxIsLiveWindow(hDlg->pLastFocus) || !IsChild(hDlg, hDlg->pLastFocus)
      || !IsWindowVisible(hDlg->pLastFocus) || !IsWindowEnabled(hDlg->pLastFocus))
    {
    hDlg->pLastFocus = GetNextDlgTabItem(hDlg, NULL, FALSE);
    if (!AfxIsLiveWindow(hDlg->pLastFocus)) { hDlg->pLastFocus = NULL; return; }
    }
  if (fJustActivate) SetFocus(hDlg->pLastFocus);
  else AfxDlgSetFocus(hDlg, hDlg->pLastFocus);
  }

//==================================================================================
// DefDlgProc
//==================================================================================

static LRESULT DefDlgDefault(HWND hDlg, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  AfxDlgData *pData = AfxGetDlgData(hDlg);
  switch (nMsg)
    {
    case WM_ERASEBKGND:
      {
      HBRUSH hbr = (HBRUSH)SendMessage(hDlg, WM_CTLCOLORDLG, wParam, (LPARAM)hDlg);
      if (!hbr) hbr = (HBRUSH)DefWindowProc(hDlg, WM_CTLCOLORDLG, wParam, (LPARAM)hDlg);
      if (hbr)
        {
        RECT rc;
        GetClientRect(hDlg, &rc);
        FillRect((HDC)wParam, &rc, hbr);
        }
      return 1;
      }
    case WM_NCDESTROY:
      if (pData)
        {
        if (pData->fOwnFont && pData->hFont) DeleteObject(pData->hFont);
        delete pData;
        hDlg->pCtrlData = NULL;
        }
      return DefWindowProc(hDlg, nMsg, wParam, lParam);
    case WM_SHOWWINDOW:
      if (!wParam) SaveFocus(hDlg);
      return DefWindowProc(hDlg, nMsg, wParam, lParam);
    case WM_ACTIVATE:
      if (LOWORD(wParam) != WA_INACTIVE) RestoreFocus(hDlg, TRUE);
      else SaveFocus(hDlg);
      return 0;
    case WM_SETFOCUS:
      RestoreFocus(hDlg, FALSE);
      return 0;
    case DM_SETDEFID:
      if (pData && !hDlg->fEndDialog)
        {
        pData->nDefID = (UINT)wParam;
        pData->fHasDefID = TRUE;
        HWND hFocus = GetFocus();
        AfxCheckDefPushButton(hDlg, IsChild(hDlg, hFocus) ? hFocus : NULL);
        }
      return TRUE;
    case DM_GETDEFID:
      {
      if (!pData || hDlg->fEndDialog) return 0;
      if (pData->fHasDefID) return MAKELONG(pData->nDefID, DC_HASDEFID);
      HWND hDef = FindDefButton(hDlg);
      if (hDef) return MAKELONG(GetDlgCtrlID(hDef), DC_HASDEFID);
      return 0;
      }
    case WM_NEXTDLGCTL:
      {
      HWND hDest = (HWND)wParam;
      if (!LOWORD(lParam)) hDest = GetNextDlgTabItem(hDlg, GetFocus(), (BOOL)wParam);
      if (AfxIsLiveWindow(hDest)) AfxDlgSetFocus(hDlg, hDest);
      return 0;
      }
    case WM_GETFONT:
      return (LRESULT)(pData ? pData->hFont : hDlg->hFont);
    case WM_SETFONT:
      if (pData && !pData->hFont) pData->hFont = (HFONT)wParam;
      return DefWindowProc(hDlg, nMsg, wParam, lParam);
    case WM_CLOSE:
      {
      HWND hCancel = GetDlgItem(hDlg, IDCANCEL);
      if (!hCancel || IsWindowEnabled(hCancel))
        PostMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDCANCEL, BN_CLICKED), (LPARAM)hCancel);
      return 0;
      }
    case WM_GETDLGCODE:
      return 0;
    }
  return DefWindowProc(hDlg, nMsg, wParam, lParam);
  }

LRESULT CALLBACK AfxDefDlgWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  return DefDlgProc(hWnd, nMsg, wParam, lParam);
  }

LRESULT DefDlgProc(HWND hDlg, UINT Msg, WPARAM wParam, LPARAM lParam)
  {
  if (!AfxIsLiveWindow(hDlg)) return 0;
  DLGPROC pfnDlgProc = hDlg->pfnDlgProc;
  if (pfnDlgProc)
    {
    hDlg->lMsgResult = 0;
    INT_PTR nResult = pfnDlgProc(hDlg, Msg, wParam, lParam);
    if (!AfxIsLiveWindow(hDlg)) return nResult;
    if (nResult)
      {
      switch (Msg)
        {
        case WM_COMPAREITEM: case WM_VKEYTOITEM: case WM_CHARTOITEM: case WM_QUERYDRAGICON: case WM_INITDIALOG:
        case WM_CTLCOLORMSGBOX: case WM_CTLCOLOREDIT: case WM_CTLCOLORLISTBOX: case WM_CTLCOLORBTN:
        case WM_CTLCOLORDLG: case WM_CTLCOLORSCROLLBAR: case WM_CTLCOLORSTATIC:
          return nResult;
        }
      return hDlg->lMsgResult;
      }
    if (Msg == WM_INITDIALOG) return 0;
    }
  return DefDlgDefault(hDlg, Msg, wParam, lParam);
  }

BOOL EndDialog(HWND hDlg, INT_PTR nResult)
  {
  if (!AfxIsLiveWindow(hDlg)) return FALSE;
  hDlg->iDlgResult = (int)nResult;
  hDlg->fEndDialog = TRUE;
  AfxDlgData *pData = AfxGetDlgData(hDlg);
  HWND hOwner = hDlg->pOwner;
  if (pData && pData->fOwnerDisabled && AfxIsLiveWindow(hOwner))
    {
    EnableWindow(hOwner, TRUE);
    pData->fOwnerDisabled = FALSE;
    }
  // Windows sets the focus to the dialog itself in EndDialog
  if (IsChild(hDlg, GetFocus())) SetFocus(hDlg);
  SetWindowPos(hDlg, NULL, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_HIDEWINDOW);
  // unblock the dialog loop
  PostMessage(hDlg, WM_NULL, 0, 0);
  return TRUE;
  }

//==================================================================================
// IsDialogMessage
//==================================================================================

// A control with mnemonic ch: statics and group boxes pass the focus on,
// buttons are clicked
static BOOL DlgMnemonic(HWND hWnd, HWND hDlg, WPARAM wParam)
  {
  char chWanted = (char)wParam;
  if (chWanted >= 'A' && chWanted <= 'Z') chWanted += 32;
  HWND hwndControl = hWnd;
  do
    {
    HWND hwndNext;
    DWORD style = Style(hwndControl);
    if ((style & (WS_VISIBLE | WS_DISABLED)) == WS_VISIBLE)
      {
      UINT dlgCode = (UINT)SendMessage(hwndControl, WM_GETDLGCODE, 0, 0);
      if ((dlgCode & (DLGC_BUTTON | DLGC_STATIC)) && !(dlgCode & DLGC_STATIC && (style & SS_NOPREFIX)))
        {
        char ch = AfxGetMnemonic(hwndControl->strText.c_str());
        if (ch && ch == chWanted)
          {
          if ((dlgCode & DLGC_STATIC) || (style & BS_TYPEMASK) == BS_GROUPBOX)
            {
            // set focus to the control and bump it on to the next one
            SendMessage(hDlg, WM_NEXTDLGCTL, (WPARAM)hwndControl, 1);
            SendMessage(hDlg, WM_NEXTDLGCTL, 0, 0);
            }
          else if (dlgCode & DLGC_BUTTON)
            SendMessage(hwndControl, BM_CLICK, 0, 0);
          return TRUE;
          }
        }
      hwndNext = GetWindow(hwndControl, GW_CHILD);
      }
    else hwndNext = NULL;
    if (!hwndNext) hwndNext = GetWindow(hwndControl, GW_HWNDNEXT);
    while (!hwndNext && hwndControl)
      {
      hwndControl = GetParent(hwndControl);
      if (hwndControl == hDlg)
        {
        if (hWnd == hDlg) { hwndNext = hWnd; break; } // prevent endless loop
        hwndNext = GetWindow(hDlg, GW_CHILD);
        }
      else hwndNext = GetWindow(hwndControl, GW_HWNDNEXT);
      }
    hwndControl = hwndNext;
    }
  while (hwndControl && hwndControl != hWnd);
  return FALSE;
  }

BOOL IsDialogMessage(HWND hDlg, LPMSG lpMsg)
  {
  if (!AfxIsLiveWindow(hDlg) || !lpMsg) return FALSE;
  if (hDlg != lpMsg->hwnd && !IsChild(hDlg, lpMsg->hwnd)) return FALSE;
  UINT dlgCode;
  switch (lpMsg->message)
    {
    case WM_KEYDOWN:
      dlgCode = (UINT)SendMessage(lpMsg->hwnd, WM_GETDLGCODE, lpMsg->wParam, (LPARAM)lpMsg);
      if (dlgCode & DLGC_WANTMESSAGE) break;
      switch (lpMsg->wParam)
        {
        case VK_TAB:
          if (!(dlgCode & DLGC_WANTTAB))
            {
            SendMessage(hDlg, WM_NEXTDLGCTL, GetKeyState(VK_SHIFT) < 0, 0);
            return TRUE;
            }
          break;
        case VK_RIGHT: case VK_DOWN: case VK_LEFT: case VK_UP:
          if (!(dlgCode & DLGC_WANTARROWS))
            {
            BOOL fPrevious = lpMsg->wParam == VK_LEFT || lpMsg->wParam == VK_UP;
            HWND hwndNext = GetNextDlgGroupItem(hDlg, lpMsg->hwnd, fPrevious);
            if (hwndNext && SendMessage(hwndNext, WM_GETDLGCODE, lpMsg->wParam, (LPARAM)lpMsg) == (DLGC_BUTTON | DLGC_RADIOBUTTON))
              {
              SetFocus(hwndNext);
              if ((Style(hwndNext) & BS_TYPEMASK) == BS_AUTORADIOBUTTON && SendMessage(hwndNext, BM_GETCHECK, 0, 0) != BST_CHECKED)
                SendMessage(hwndNext, BM_CLICK, 1, 0);
              }
            else if (hwndNext) SendMessage(hDlg, WM_NEXTDLGCTL, (WPARAM)hwndNext, 1);
            return TRUE;
            }
          break;
        case VK_CANCEL: case VK_ESCAPE:
          SendMessage(hDlg, WM_COMMAND, IDCANCEL, (LPARAM)GetDlgItem(hDlg, IDCANCEL));
          return TRUE;
        case VK_EXECUTE: case VK_RETURN:
          {
          HWND hwndFocus = GetFocus();
          DWORD dw;
          if (IsChild(hDlg, hwndFocus) && (SendMessage(hwndFocus, WM_GETDLGCODE, 0, 0) & DLGC_DEFPUSHBUTTON))
            SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(GetDlgCtrlID(hwndFocus), BN_CLICKED), (LPARAM)hwndFocus);
          else if (DC_HASDEFID == HIWORD(dw = (DWORD)SendMessage(hDlg, DM_GETDEFID, 0, 0)))
            {
            HWND hwndDef = GetDlgItem(hDlg, LOWORD(dw));
            if (!hwndDef || IsWindowEnabled(hwndDef))
              SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(LOWORD(dw), BN_CLICKED), (LPARAM)hwndDef);
            }
          else
            SendMessage(hDlg, WM_COMMAND, IDOK, (LPARAM)GetDlgItem(hDlg, IDOK));
          return TRUE;
          }
        }
      break;
    case WM_CHAR:
      dlgCode = (UINT)SendMessage(lpMsg->hwnd, WM_GETDLGCODE, lpMsg->wParam, (LPARAM)lpMsg);
      if (dlgCode & (DLGC_WANTCHARS | DLGC_WANTMESSAGE)) break;
      if (lpMsg->wParam == '\t' && (dlgCode & DLGC_WANTTAB)) break;
      // fall through
    case WM_SYSCHAR:
      if (DlgMnemonic(lpMsg->hwnd, hDlg, lpMsg->wParam)) return TRUE; // don't translate or dispatch
      break;
    }
  TranslateMessage(lpMsg);
  DispatchMessage(lpMsg);
  return TRUE;
  }

//==================================================================================
// CDialog
//==================================================================================

namespace
  {
  HBRUSH g_hDlgBkBrush = NULL;
  COLORREF g_crDlgTextClr = (COLORREF)-1;
  }

// CWinApp::SetDialogBkColor (appcore.cpp)
void AfxSetDialogBkColor(COLORREF clrCtlBk, COLORREF clrCtlText)
  {
  if (g_hDlgBkBrush) DeleteObject(g_hDlgBkBrush);
  g_hDlgBkBrush = CreateSolidBrush(clrCtlBk);
  g_crDlgTextClr = clrCtlText;
  }

CDialog::CDialog()
  {
  m_nIDHelp = 0;
  m_lpszTemplateName = NULL;
  m_hDialogTemplate = NULL;
  m_lpDialogTemplate = NULL;
  m_lpDialogInit = NULL;
  m_pParentWnd = NULL;
  m_hWndTop = NULL;
  }

CDialog::CDialog(LPCTSTR lpszTemplateName, CWnd *pParentWnd)
  {
  m_pParentWnd = pParentWnd;
  m_lpszTemplateName = lpszTemplateName;
  m_nIDHelp = IS_INTRESOURCE(lpszTemplateName) ? LOWORD((DWORD_PTR)lpszTemplateName) : 0;
  m_hDialogTemplate = NULL;
  m_lpDialogTemplate = NULL;
  m_lpDialogInit = NULL;
  m_hWndTop = NULL;
  }

CDialog::CDialog(UINT nIDTemplate, CWnd *pParentWnd)
  {
  m_pParentWnd = pParentWnd;
  m_lpszTemplateName = MAKEINTRESOURCE(nIDTemplate);
  m_nIDHelp = nIDTemplate;
  m_hDialogTemplate = NULL;
  m_lpDialogTemplate = NULL;
  m_lpDialogInit = NULL;
  m_hWndTop = NULL;
  }

CDialog::~CDialog()
  {
  if (m_hWnd != NULL) DestroyWindow();
  }

BOOL CDialog::Create(LPCTSTR lpszTemplateName, CWnd *pParentWnd)
  {
  m_lpszTemplateName = lpszTemplateName; // used for help
  if (IS_INTRESOURCE(m_lpszTemplateName) && m_nIDHelp == 0) m_nIDHelp = LOWORD((DWORD_PTR)m_lpszTemplateName);
  return CreateDlg(lpszTemplateName, pParentWnd);
  }

BOOL CDialog::CreateDlg(LPCTSTR lpszTemplateName, CWnd *pParentWnd)
  {
  // load resource
  HINSTANCE hInst = AfxFindResourceHandle(lpszTemplateName, RT_DIALOG);
  DWORD dwSize = 0;
  const BYTE *pData = AfxFindResourceData(hInst, lpszTemplateName, RT_DIALOG, &dwSize);
  if (!pData) return FALSE;
  // create a modeless dialog
  return CreateDlgIndirect((LPCDLGTEMPLATE)pData, pParentWnd, hInst);
  }

BOOL CDialog::CreateIndirect(LPCDLGTEMPLATE lpDialogTemplate, CWnd *pParentWnd, void *lpDialogInit)
  {
  m_lpDialogInit = lpDialogInit;
  return CreateDlgIndirect(lpDialogTemplate, pParentWnd, NULL);
  }

BOOL CDialog::CreateIndirect(HGLOBAL hDialogTemplate, CWnd *pParentWnd)
  {
  LPCDLGTEMPLATE lpTemplate = (LPCDLGTEMPLATE)LockResource(hDialogTemplate);
  return CreateIndirect(lpTemplate, pParentWnd, NULL);
  }

BOOL CDialog::CreateDlgIndirect(LPCDLGTEMPLATE lpDialogTemplate, CWnd *pParentWnd, HINSTANCE hInst)
  {
  if (!hInst) hInst = AfxGetResourceHandle();
  HWND hWnd = NULL;
  // setup for modal loop and creation
  m_nModalResult = -1;
  m_nFlags |= WF_CONTINUEMODAL;
  // create modeless dialog
  AfxHookWindowCreate(this);
  hWnd = ::CreateDialogIndirectParam(hInst, lpDialogTemplate, pParentWnd->GetSafeHwnd(), AfxDlgProc, 0);
  if (!AfxUnhookWindowCreate()) PostNcDestroy(); // cleanup if Create fails too soon
  // handle EndDialog calls during OnInitDialog
  if (hWnd != NULL && !(m_nFlags & WF_CONTINUEMODAL))
    {
    ::DestroyWindow(hWnd);
    hWnd = NULL;
    }
  return hWnd != NULL;
  }

BOOL CDialog::InitModalIndirect(LPCDLGTEMPLATE lpDialogTemplate, CWnd *pParentWnd, void *lpDialogInit)
  {
  // must be called on an empty constructed CDialog
  m_lpDialogTemplate = lpDialogTemplate;
  m_lpDialogInit = lpDialogInit;
  m_pParentWnd = pParentWnd;
  return TRUE;
  }

BOOL CDialog::InitModalIndirect(HGLOBAL hDialogTemplate, CWnd *pParentWnd)
  {
  m_hDialogTemplate = hDialogTemplate;
  m_pParentWnd = pParentWnd;
  return TRUE;
  }

HWND CDialog::PreModal()
  {
  // find parent HWND (and disable the top level parent)
  HWND hWnd = CWnd::GetSafeOwner(m_pParentWnd, &m_hWndTop)->GetSafeHwnd();
  // hook for creation of dialog
  AfxHookWindowCreate(this);
  // return window to use as parent for dialog
  return hWnd;
  }

void CDialog::PostModal()
  {
  AfxUnhookWindowCreate(); // just in case
  Detach();                // just in case
  // re-enable windows
  if (::IsWindow(m_hWndTop)) ::EnableWindow(m_hWndTop, TRUE);
  m_hWndTop = NULL;
  }

int CDialog::DoModal()
  {
  // load resource as necessary
  LPCDLGTEMPLATE lpDialogTemplate = m_lpDialogTemplate;
  HINSTANCE hInst = AfxGetResourceHandle();
  if (m_lpszTemplateName != NULL)
    {
    hInst = AfxFindResourceHandle(m_lpszTemplateName, RT_DIALOG);
    DWORD dwSize = 0;
    lpDialogTemplate = (LPCDLGTEMPLATE)AfxFindResourceData(hInst, m_lpszTemplateName, RT_DIALOG, &dwSize);
    }
  else if (m_hDialogTemplate != NULL)
    lpDialogTemplate = (LPCDLGTEMPLATE)LockResource(m_hDialogTemplate);
  if (lpDialogTemplate == NULL) return -1;

  // disable parent (before creating dialog)
  HWND hWndParent = PreModal();
  AfxUnhookWindowCreate();
  BOOL bEnableParent = FALSE;
  if (hWndParent != NULL && ::IsWindowEnabled(hWndParent))
    {
    ::EnableWindow(hWndParent, FALSE);
    bEnableParent = TRUE;
    }

  // create modeless dialog
  AfxHookWindowCreate(this);
  if (CreateDlgIndirect(lpDialogTemplate, CWnd::FromHandle(hWndParent), hInst))
    {
    if (m_nFlags & WF_CONTINUEMODAL)
      {
      // enter modal loop
      DWORD dwFlags = MLF_SHOWONIDLE;
      if (GetStyle() & DS_NOIDLEMSG) dwFlags |= MLF_NOIDLEMSG;
      RunModalLoop(dwFlags);
      }
    // hide the window before enabling the parent, etc.
    if (m_hWnd != NULL)
      SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW | SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOZORDER);
    }

  if (bEnableParent) ::EnableWindow(hWndParent, TRUE);
  if (hWndParent != NULL && ::GetActiveWindow() == m_hWnd) ::SetActiveWindow(hWndParent);

  // destroy modal window
  DestroyWindow();
  PostModal();
  return m_nModalResult;
  }

void CDialog::GotoDlgCtrl(CWnd *pWndCtrl)
  {
  if (m_hWnd != NULL) SendMessage(WM_NEXTDLGCTL, (WPARAM)pWndCtrl->m_hWnd, 1L);
  }

void CDialog::EndDialog(int nResult)
  {
  if (m_nFlags & (WF_MODALLOOP | WF_CONTINUEMODAL)) EndModalLoop(nResult);
  ::EndDialog(m_hWnd, nResult);
  }

BOOL CDialog::OnInitDialog()
  {
  // execute dialog RT_DLGINIT resource
  BOOL bDlgInit;
  if (m_lpDialogInit != NULL) bDlgInit = ExecuteDlgInit(m_lpDialogInit);
  else bDlgInit = ExecuteDlgInit(m_lpszTemplateName);
  if (!bDlgInit)
    {
    EndDialog(-1);
    return FALSE;
    }
  // transfer data into the dialog from member variables
  if (!UpdateData(FALSE))
    {
    EndDialog(-1);
    return FALSE;
    }
  // enable/disable help button automatically
  // Port: there is no help viewer, the help button is hidden
  CWnd *pHelpButton = GetDlgItem(ID_HELP);
  if (pHelpButton != NULL) pHelpButton->ShowWindow(SW_HIDE);
  return TRUE; // set focus to first one
  }

void CDialog::OnSetFont(CFont*)
  {
  // ignore it
  }

void CDialog::OnOK()
  {
  if (!UpdateData(TRUE)) return; // the UpdateData routine will set focus to correct item
  EndDialog(IDOK);
  }

void CDialog::OnCancel()
  {
  EndDialog(IDCANCEL);
  }

void CDialog::PreInitDialog()
  {
  // ignore it
  }

LRESULT CDialog::HandleInitDialog(WPARAM, LPARAM)
  {
  PreInitDialog();
  // Default will call the dialog proc, and thus OnInitDialog
  return Default();
  }

LRESULT CDialog::HandleSetFont(WPARAM wParam, LPARAM)
  {
  // Call OnSetFont to handle dialog font
  OnSetFont(CFont::FromHandle((HFONT)wParam));
  return Default();
  }

LRESULT CDialog::OnCommandHelp(WPARAM, LPARAM lParam)
  {
  if (lParam == 0 && m_nIDHelp != 0) lParam = HID_BASE_RESOURCE + m_nIDHelp;
  if (lParam != 0)
    {
    CWinApp *pApp = AfxGetApp();
    if (pApp != NULL) pApp->WinHelp((DWORD_PTR)lParam);
    return TRUE;
    }
  return FALSE;
  }

LRESULT CDialog::OnHelpHitTest(WPARAM, LPARAM)
  {
  if (m_nIDHelp != 0) return HID_BASE_RESOURCE + m_nIDHelp;
  return 0;
  }

void CDialog::OnPaint()
  {
  Default();
  }

HBRUSH CDialog::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
  {
  // MFC's OnGrayCtlColor: reflection first, then SetDialogBkColor's brush
  LRESULT lResult;
  if (pWnd->SendChildNotifyLastMsg(&lResult)) return (HBRUSH)lResult; // eat it
  if (!GrayCtlColor(pDC->m_hDC, pWnd->GetSafeHwnd(), nCtlColor, g_hDlgBkBrush, g_crDlgTextClr))
    return (HBRUSH)Default();
  return g_hDlgBkBrush;
  }

BOOL CDialog::PreTranslateMessage(MSG *pMsg)
  {
  // for modeless processing (or modal)
  if (m_hWnd == NULL) return FALSE;
  // allow tooltip messages to be filtered
  if (CWnd::PreTranslateMessage(pMsg)) return TRUE;
  // fix around for VK_ESCAPE in a multiline Edit that is on a Dialog that
  // doesn't have a cancel or the cancel is disabled
  if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_ESCAPE || pMsg->wParam == VK_CANCEL)
      && (::GetWindowLong(pMsg->hwnd, GWL_STYLE) & ES_MULTILINE) && AfxIsLiveWindow(pMsg->hwnd)
      && AfxStrEqualNoCase(pMsg->hwnd->pClass->strName.c_str(), "Edit"))
    {
    HWND hItem = ::GetDlgItem(m_hWnd, IDCANCEL);
    if (hItem == NULL || ::IsWindowEnabled(hItem))
      {
      SendMessage(WM_COMMAND, IDCANCEL, 0);
      return TRUE;
      }
    }
  // filter both messages to dialog and from children (CWnd::PreTranslateInput)
  if ((pMsg->message < WM_KEYFIRST || pMsg->message > WM_KEYLAST) && (pMsg->message < WM_MOUSEFIRST || pMsg->message > WM_MOUSELAST))
    return FALSE;
  return IsDialogMessage(pMsg);
  }

BOOL CDialog::OnCmdMsg(UINT nID, int nCode, void *pExtra, AFX_CMDHANDLERINFO *pHandlerInfo)
  {
  if (CWnd::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo)) return TRUE;
  if ((nCode != CN_COMMAND && (UINT)nCode != CN_UPDATE_COMMAND_UI) || nID < 0x8000 || nID >= 0xf000)
    {
    // control notification or non-command button or system command
    return FALSE; // not routed any further
    }
  // if we have an owner window, give it second crack
  CWnd *pOwner = GetParent();
  if (pOwner != NULL && pOwner->OnCmdMsg(nID, nCode, pExtra, pHandlerInfo)) return TRUE;
  // last crack goes to the current CWinThread object
  CWinThread *pThread = AfxGetThread();
  if (pThread != NULL && pThread->OnCmdMsg(nID, nCode, pExtra, pHandlerInfo)) return TRUE;
  return FALSE;
  }

BOOL CDialog::CheckAutoCenter()
  {
  // load resource as necessary
  LPCDLGTEMPLATE lpDialogTemplate = m_lpDialogTemplate;
  if (m_lpszTemplateName != NULL)
    {
    HINSTANCE hInst = AfxFindResourceHandle(m_lpszTemplateName, RT_DIALOG);
    DWORD dwSize = 0;
    lpDialogTemplate = (LPCDLGTEMPLATE)AfxFindResourceData(hInst, m_lpszTemplateName, RT_DIALOG, &dwSize);
    }
  else if (m_hDialogTemplate != NULL)
    lpDialogTemplate = (LPCDLGTEMPLATE)LockResource(m_hDialogTemplate);
  // determine if dialog should be centered
  BOOL bResult = TRUE;
  if (lpDialogTemplate != NULL)
    {
    AfxDlgTemplate tpl;
    if (AfxParseDialogTemplate(lpDialogTemplate, 0x100000, tpl))
      bResult = !(tpl.dwStyle & (DS_CENTER | DS_CENTERMOUSE | DS_ABSALIGN)) && tpl.x == 0 && tpl.y == 0;
    }
  return bResult;
  }

INT_PTR CALLBACK AfxDlgProc(HWND hWnd, UINT message, WPARAM, LPARAM)
  {
  if (message == WM_INITDIALOG)
    {
    // special case for WM_INITDIALOG
    CDialog *pDlg = dynamic_cast<CDialog*>(CWnd::FromHandlePermanent(hWnd));
    if (pDlg != NULL) return pDlg->OnInitDialog();
    return 1;
    }
  return 0;
  }

BEGIN_MESSAGE_MAP(CDialog, CWnd)
  ON_COMMAND(IDOK, OnOK)
  ON_COMMAND(IDCANCEL, OnCancel)
  ON_MESSAGE(WM_COMMANDHELP, OnCommandHelp)
  ON_MESSAGE(WM_HELPHITTEST, OnHelpHitTest)
  ON_MESSAGE(WM_INITDIALOG, HandleInitDialog)
  ON_MESSAGE(WM_SETFONT, HandleSetFont)
  ON_WM_CTLCOLOR()
END_MESSAGE_MAP()
