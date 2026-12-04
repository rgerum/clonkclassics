/* Port: MessageBox and AfxMessageBox (package A) */

/* MessageBox builds a Win95-style "#32770" box in memory: the icon, the
   text (word-wrapped), the buttons of the MB_ type with the MB_DEFBUTTONn
   default, centred on the screen (the desktop window), and runs it with
   the dialog modal loop. As in Win32, Esc gives IDCANCEL if there is a
   Cancel button, IDOK for MB_OK, and nothing otherwise. AfxMessageBox
   goes through CWinApp::DoMessageBox as in MFC 4.2. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

#include <algorithm>

namespace
  {
  struct MBButton { int nID; const char *szText; };

  void ButtonsOf(UINT uType, std::vector<MBButton> &v)
    {
    switch (uType & MB_TYPEMASK)
      {
      case MB_OKCANCEL: v = { { IDOK, "OK" }, { IDCANCEL, "Cancel" } }; break;
      case MB_ABORTRETRYIGNORE: v = { { IDABORT, "&Abort" }, { IDRETRY, "&Retry" }, { IDIGNORE, "&Ignore" } }; break;
      case MB_YESNOCANCEL: v = { { IDYES, "&Yes" }, { IDNO, "&No" }, { IDCANCEL, "Cancel" } }; break;
      case MB_YESNO: v = { { IDYES, "&Yes" }, { IDNO, "&No" } }; break;
      case MB_RETRYCANCEL: v = { { IDRETRY, "&Retry" }, { IDCANCEL, "Cancel" } }; break;
      default: v = { { IDOK, "OK" } }; break;
      }
    }

  INT_PTR CALLBACK MsgBoxDlgProc(HWND hDlg, UINT nMsg, WPARAM wParam, LPARAM)
    {
    if (nMsg != WM_COMMAND) return FALSE;
    int nID = LOWORD(wParam);
    if (nID == IDCANCEL && !GetDlgItem(hDlg, IDCANCEL))
      {
      // Esc or the close box: IDOK for a box with only OK, else nothing
      HWND hOK = GetDlgItem(hDlg, IDOK);
      if (hOK && !GetDlgItem(hDlg, IDNO) && !GetDlgItem(hDlg, IDRETRY)) EndDialog(hDlg, IDOK);
      return TRUE;
      }
    if (GetDlgItem(hDlg, nID)) EndDialog(hDlg, nID);
    return TRUE;
    }

  const int Margin = 11;
  const int ButtonW = 75, ButtonH = 23, ButtonGap = 6;
  }

int MessageBox(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType)
  {
  HWND hOwner = AfxTopLevel(AfxIsLiveWindow(hWnd) ? hWnd : NULL);
  if (!lpText) lpText = "";
  if (!lpCaption) lpCaption = "Error";
  HFONT hFont = AfxGetDefaultGuiFont(FALSE);

  // The icon
  LPCSTR lpIcon = NULL;
  switch (uType & MB_ICONMASK)
    {
    case MB_ICONHAND: lpIcon = IDI_HAND; break;
    case MB_ICONQUESTION: lpIcon = IDI_QUESTION; break;
    case MB_ICONEXCLAMATION: lpIcon = IDI_EXCLAMATION; break;
    case MB_ICONASTERISK: lpIcon = IDI_ASTERISK; break;
    }
  HICON hIcon = lpIcon ? LoadIcon(NULL, lpIcon) : NULL;
  int cxIcon = hIcon ? 32 : 0, cyIcon = hIcon ? 32 : 0;

  // The text: word-wrapped to at most 3/4 of the screen
  int cxScreen = GetSystemMetrics(SM_CXSCREEN), cyScreen = GetSystemMetrics(SM_CYSCREEN);
  int iMaxText = std::max(160, cxScreen * 3 / 4 - 2 * Margin - (hIcon ? cxIcon + Margin : 0));
  HDC hDC = GetDC(NULL);
  HGDIOBJ hOld = SelectObject(hDC, hFont);
  RECT rcText = { 0, 0, iMaxText, 0 };
  DrawText(hDC, lpText, -1, &rcText, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX | DT_EXPANDTABS);
  SelectObject(hDC, hOld);
  ReleaseDC(NULL, hDC);
  int cxText = rcText.right - rcText.left, cyText = rcText.bottom - rcText.top;
  // Lines that fit need no more than their own width
  int cxWidest = 0;
  for (const char *p = lpText; ; )
    {
    const char *e = strchr(p, '\n');
    int n = e ? (int)(e - p) : (int)strlen(p);
    SIZE size = { 0, 0 };
    AfxTextExtent(hFont, p, (n > 0 && p[n - 1] == '\r') ? n - 1 : n, &size);
    cxWidest = std::max<int>(cxWidest, size.cx);
    if (!e) break;
    p = e + 1;
    }
  if (cxWidest < cxText) cxText = cxWidest;

  std::vector<MBButton> Buttons;
  ButtonsOf(uType, Buttons);
  int nButtons = (int)Buttons.size();
  int cxButtons = nButtons * ButtonW + (nButtons - 1) * ButtonGap;

  // Layout in client coordinates
  int xText = Margin + (hIcon ? cxIcon + Margin + 1 : 0);
  int yText = Margin + ((hIcon && cyText < cyIcon) ? (cyIcon - cyText) / 2 : 0);
  int cxClient = std::max(xText + cxText + Margin, cxButtons + 2 * Margin);
  int yButtons = std::max(yText + cyText, Margin + cyIcon) + Margin + 4;
  int cyClient = yButtons + ButtonH + Margin;

  DWORD dwStyle = WS_POPUP | WS_CAPTION | WS_SYSMENU | DS_MODALFRAME;
  DWORD dwExStyle = WS_EX_DLGMODALFRAME;
  RECT rcWindow = { 0, 0, cxClient, cyClient };
  AdjustWindowRectEx(&rcWindow, dwStyle, FALSE, dwExStyle);
  int cx = rcWindow.right - rcWindow.left, cy = rcWindow.bottom - rcWindow.top;
  int x = std::max(0, (cxScreen - cx) / 2), y = std::max(0, (cyScreen - cy) / 2);

  HWND hDlg = CreateWindowEx(dwExStyle, "#32770", lpCaption, dwStyle, x, y, cx, cy, hOwner, NULL, NULL, NULL);
  if (!hDlg) return 0;
  hDlg->fDialog = TRUE;
  hDlg->pfnDlgProc = MsgBoxDlgProc;
  AfxDlgData *pData = AfxGetDlgData(hDlg);
  if (pData) pData->hFont = hFont;
  SendMessage(hDlg, WM_SETFONT, (WPARAM)hFont, FALSE);

  if (hIcon)
    {
    HWND hIconWnd = CreateWindowEx(WS_EX_NOPARENTNOTIFY, "Static", "", WS_CHILD | WS_VISIBLE | SS_ICON, Margin, Margin, cxIcon, cyIcon, hDlg, (HMENU)(UINT_PTR)0xFFFF, NULL, NULL);
    if (hIconWnd) SendMessage(hIconWnd, STM_SETICON, (WPARAM)hIcon, 0);
    }
  HWND hTextWnd = CreateWindowEx(WS_EX_NOPARENTNOTIFY, "Static", lpText, WS_CHILD | WS_VISIBLE | SS_LEFT | SS_NOPREFIX | WS_GROUP,
                                 xText, yText, cxText + 1, cyText, hDlg, (HMENU)(UINT_PTR)0xFFFF, NULL, NULL);
  if (hTextWnd) SendMessage(hTextWnd, WM_SETFONT, (WPARAM)hFont, FALSE);

  int iDefault = 0;
  if ((uType & MB_DEFMASK) == MB_DEFBUTTON2) iDefault = 1;
  else if ((uType & MB_DEFMASK) == MB_DEFBUTTON3) iDefault = 2;
  if (iDefault >= nButtons) iDefault = 0;
  int xButton = (cxClient - cxButtons) / 2;
  HWND hDefault = NULL;
  for (int i = 0; i < nButtons; i++)
    {
    DWORD dwBtnStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | (i == 0 ? WS_GROUP : 0) | (i == iDefault ? BS_DEFPUSHBUTTON : BS_PUSHBUTTON);
    HWND hBtn = CreateWindowEx(WS_EX_NOPARENTNOTIFY, "Button", Buttons[i].szText, dwBtnStyle, xButton, yButtons, ButtonW, ButtonH,
                               hDlg, (HMENU)(UINT_PTR)Buttons[i].nID, NULL, NULL);
    if (hBtn) SendMessage(hBtn, WM_SETFONT, (WPARAM)hFont, FALSE);
    if (i == iDefault) hDefault = hBtn;
    xButton += ButtonW + ButtonGap;
    }
  if (hDefault)
    {
    SendMessage(hDlg, DM_SETDEFID, Buttons[iDefault].nID, 0);
    hDlg->pLastFocus = hDefault; // the focus when it is activated
    }
  MessageBeep(uType & MB_ICONMASK);
  return (int)AfxRunModalLoop(hDlg);
  }

//==================================================================================
// MFC
//==================================================================================

static int DoMessageBoxImpl(CWinApp *pApp, LPCTSTR lpszPrompt, UINT nType, UINT nIDPrompt)
  {
  // disable windows for modal dialog
  HWND hWndTop;
  HWND hWnd = CWnd::GetSafeOwner(NULL, &hWndTop)->GetSafeHwnd();
  // set help context if possible
  DWORD dwOldPromptContext = pApp ? pApp->m_dwPromptContext : 0;
  if (pApp && nIDPrompt != 0) pApp->m_dwPromptContext = HID_BASE_PROMPT + nIDPrompt;
  // determine icon based on type specified
  if ((nType & MB_ICONMASK) == 0)
    {
    switch (nType & MB_TYPEMASK)
      {
      case MB_OK: case MB_OKCANCEL: case MB_YESNO: case MB_YESNOCANCEL:
        nType |= MB_ICONEXCLAMATION;
        break;
      }
    }
  // display the message box
  int nResult = ::MessageBox(hWnd, lpszPrompt, pApp ? pApp->m_pszAppName : NULL, nType);
  // restore prompt context if possible
  if (pApp) pApp->m_dwPromptContext = dwOldPromptContext;
  // re-enable windows
  if (hWndTop != NULL) ::EnableWindow(hWndTop, TRUE);
  return nResult;
  }

int CWinApp::DoMessageBox(LPCTSTR lpszPrompt, UINT nType, UINT nIDPrompt)
  {
  return DoMessageBoxImpl(this, lpszPrompt, nType, nIDPrompt);
  }

int AFXAPI AfxMessageBox(LPCTSTR lpszText, UINT nType, UINT nIDHelp)
  {
  CWinApp *pApp = AfxGetApp();
  if (pApp != NULL) return pApp->DoMessageBox(lpszText, nType, nIDHelp);
  return DoMessageBoxImpl(NULL, lpszText, nType, nIDHelp);
  }

int AFXAPI AfxMessageBox(UINT nIDPrompt, UINT nType, UINT nIDHelp)
  {
  CString string;
  string.LoadString(nIDPrompt);
  if (nIDHelp == (UINT)-1) nIDHelp = nIDPrompt;
  return AfxMessageBox(string, nType, nIDHelp);
  }
