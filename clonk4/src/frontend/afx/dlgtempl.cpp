/* Port: dialog templates and the creation of dialogs (package A) */

/* RT_DIALOG templates (DLGTEMPLATE, the 1998 format) from the language DLL
   are parsed into AfxDlgTemplate and created as a "#32770" window with its
   controls, as CreateDialogIndirectParam does: dialog units in MS Sans
   Serif 8 base units, DS_SETFONT, WM_SETFONT to every control,
   WM_INITDIALOG and the first focus. Also MFC's RT_DLGINIT (list and combo
   box strings) and DialogBoxIndirectParam. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

//==================================================================================
// Parsing
//==================================================================================

namespace
  {
  struct Reader
    {
    const BYTE *pBase, *p, *pEnd;
    BOOL fError;
    WORD Word()
      {
      if (p + 2 > pEnd) { fError = TRUE; p = pEnd; return 0; }
      WORD w = (WORD)(p[0] | (p[1] << 8));
      p += 2;
      return w;
      }
    DWORD Dword() { DWORD lo = Word(); return lo | ((DWORD)Word() << 16); }
    void AlignDword() { while ((p - pBase) & 3) { if (p >= pEnd) { fError = TRUE; return; } p++; } }
    // A zero-terminated UTF-16 string
    std::string String()
      {
      std::vector<WORD> w;
      for (;;)
        {
        WORD c = Word();
        if (!c || fError) break;
        w.push_back(c);
        }
      return AfxWideToAnsi(w.data(), w.size());
      }
    // sz_Or_Ord: 0 (none), 0xFFFF + ordinal, or a string
    std::string StringOrOrd(WORD *pwOrd)
      {
      if (pwOrd) *pwOrd = 0;
      if (p + 2 > pEnd) { fError = TRUE; return std::string(); }
      WORD w = (WORD)(p[0] | (p[1] << 8));
      if (w == 0) { p += 2; return std::string(); }
      if (w == 0xFFFF)
        {
        p += 2;
        WORD wOrd = Word();
        if (pwOrd) *pwOrd = wOrd;
        char sz[16];
        snprintf(sz, sizeof(sz), "#%u", (unsigned)wOrd);
        return sz;
        }
      return String();
      }
    };

  const char *AtomClass(WORD w)
    {
    switch (w)
      {
      case 0x80: return "Button";
      case 0x81: return "Edit";
      case 0x82: return "Static";
      case 0x83: return "ListBox";
      case 0x84: return "ScrollBar";
      case 0x85: return "ComboBox";
      }
    return "";
    }
  }

BOOL AfxParseDialogTemplate(const void *pData, DWORD dwSize, AfxDlgTemplate &rTemplate)
  {
  if (!pData) return FALSE;
  Reader r;
  r.pBase = r.p = (const BYTE*)pData;
  r.pEnd = r.pBase + dwSize;
  r.fError = FALSE;
  // DLGTEMPLATEEX (version 1, signature 0xFFFF) is not used by the 1998 resources
  if (dwSize >= 4 && r.p[0] == 1 && r.p[1] == 0 && r.p[2] == 0xFF && r.p[3] == 0xFF) return FALSE;
  rTemplate = AfxDlgTemplate();
  rTemplate.dwStyle = r.Dword();
  rTemplate.dwExStyle = r.Dword();
  WORD cdit = r.Word();
  rTemplate.x = (short)r.Word();
  rTemplate.y = (short)r.Word();
  rTemplate.cx = (short)r.Word();
  rTemplate.cy = (short)r.Word();
  rTemplate.strMenu = r.StringOrOrd(NULL);
  rTemplate.strClass = r.StringOrOrd(NULL);
  rTemplate.strTitle = r.String();
  rTemplate.wPointSize = 0;
  if (rTemplate.dwStyle & DS_SETFONT)
    {
    rTemplate.wPointSize = r.Word();
    rTemplate.strFont = r.String();
    }
  for (WORD i = 0; i < cdit && !r.fError; i++)
    {
    r.AlignDword();
    AfxDlgItem item;
    item.dwStyle = r.Dword();
    item.dwExStyle = r.Dword();
    item.x = (short)r.Word();
    item.y = (short)r.Word();
    item.cx = (short)r.Word();
    item.cy = (short)r.Word();
    item.wID = r.Word();
    // Class: an atom of the predefined classes or a name
    WORD wClassOrd = 0;
    item.strClass = r.StringOrOrd(&wClassOrd);
    if (wClassOrd) item.strClass = AtomClass(wClassOrd);
    // Text: a string or a resource ordinal (SS_ICON/SS_BITMAP)
    item.strText = r.StringOrOrd(&item.wTextOrdinal);
    if (item.wTextOrdinal) item.strText.clear();
    // Creation data
    WORD cbExtra = r.Word();
    if (cbExtra)
      {
      if (r.p + cbExtra > r.pEnd) { r.fError = TRUE; break; }
      item.CreationData.assign(r.p, r.p + cbExtra);
      r.p += cbExtra;
      }
    rTemplate.Items.push_back(item);
    }
  return !r.fError;
  }

void AfxDialogUnitsToPixels(RECT &rc)
  {
  // MulDiv rounds to the nearest pixel
  auto MulDivRound = [](int a, int b, int c) -> int
    {
    long long n = (long long)a * b;
    return (int)(n >= 0 ? (n + c / 2) / c : -((-n + c / 2) / c));
    };
  rc.left = MulDivRound(rc.left, AFX_DLGBASEX, 4);
  rc.right = MulDivRound(rc.right, AFX_DLGBASEX, 4);
  rc.top = MulDivRound(rc.top, AFX_DLGBASEY, 8);
  rc.bottom = MulDivRound(rc.bottom, AFX_DLGBASEY, 8);
  }

BOOL MapDialogRect(HWND hDlg, LPRECT lpRect)
  {
  if (!lpRect) return FALSE;
  (void)hDlg;
  AfxDialogUnitsToPixels(*lpRect);
  return TRUE;
  }

// Port: the dialog base units of MS Sans Serif 8 (all the frontend's dialogs use it)
LONG GetDialogBaseUnits()
  {
  return MAKELONG(AFX_DLGBASEX, AFX_DLGBASEY);
  }

//==================================================================================
// Creation
//==================================================================================

static void RegisterPlaceholderClass()
  {
  if (AfxFindWndClass("AfxPlaceholder")) return;
  WNDCLASS wc;
  memset(&wc, 0, sizeof(wc));
  wc.lpfnWndProc = AfxPlaceholderWndProc;
  wc.lpszClassName = "AfxPlaceholder";
  RegisterClass(&wc);
  }

HWND AfxCreateDialog(HINSTANCE hInst, const AfxDlgTemplate &rTemplate, HWND hWndParent, DLGPROC lpDialogFunc, LPARAM lInitParam)
  {
  DWORD dwStyle = rTemplate.dwStyle;
  DWORD dwExStyle = rTemplate.dwExStyle;
  if (dwStyle & DS_MODALFRAME) dwExStyle |= WS_EX_DLGMODALFRAME;
  if (dwStyle & DS_CONTEXTHELP) dwExStyle |= WS_EX_CONTEXTHELP;
  if (dwStyle & DS_CONTROL)
    {
    dwStyle &= ~(WS_CAPTION | WS_SYSMENU);
    dwExStyle |= WS_EX_CONTROLPARENT;
    }
  BOOL fVisible = (dwStyle & WS_VISIBLE) != 0;
  dwStyle &= ~WS_VISIBLE;

  // The font: every face is the frontend's bitmap font
  HFONT hFont = NULL;
  BOOL fOwnFont = FALSE;
  if (dwStyle & DS_SETFONT)
    {
    if (rTemplate.wPointSize == 8) hFont = AfxGetDefaultGuiFont(FALSE);
    else
      {
      LOGFONT lf;
      memset(&lf, 0, sizeof(lf));
      lf.lfHeight = -MulDiv(rTemplate.wPointSize, 96, 72);
      lf.lfWeight = FW_NORMAL;
      lf.lfCharSet = DEFAULT_CHARSET;
      strncpy(lf.lfFaceName, rTemplate.strFont.c_str(), LF_FACESIZE - 1);
      hFont = CreateFontIndirect(&lf);
      fOwnFont = hFont != NULL;
      }
    }

  // Size and position: the template's x/y is the client origin, relative
  // to the owner's client area unless DS_ABSALIGN
  RECT rcClient = { rTemplate.x, rTemplate.y, rTemplate.x + rTemplate.cx, rTemplate.y + rTemplate.cy };
  AfxDialogUnitsToPixels(rcClient);
  HMENU hMenu = NULL;
  if (!rTemplate.strMenu.empty())
    {
    const char *szMenu = rTemplate.strMenu.c_str();
    hMenu = LoadMenu(hInst, szMenu[0] == '#' ? MAKEINTRESOURCE(atoi(szMenu + 1)) : szMenu);
    }
  RECT rcWindow = { 0, 0, rcClient.right - rcClient.left, rcClient.bottom - rcClient.top };
  if (dwStyle & WS_CHILD)
    {
    // A child dialog (DS_CONTROL pages): x/y in the parent's client area
    OffsetRect(&rcWindow, rcClient.left, rcClient.top);
    AdjustWindowRectEx(&rcWindow, dwStyle, FALSE, dwExStyle);
    }
  else
    {
    AdjustWindowRectEx(&rcWindow, dwStyle, hMenu != NULL, dwExStyle);
    POINT pt = { rcClient.left, rcClient.top };
    if (dwStyle & DS_CENTER)
      {
      pt.x = (GetSystemMetrics(SM_CXSCREEN) - (rcWindow.right - rcWindow.left)) / 2;
      pt.y = (GetSystemMetrics(SM_CYSCREEN) - (rcWindow.bottom - rcWindow.top)) / 2;
      OffsetRect(&rcWindow, pt.x - rcWindow.left, pt.y - rcWindow.top);
      }
    else
      {
      if (!(dwStyle & DS_ABSALIGN) && hWndParent) ClientToScreen(hWndParent, &pt);
      OffsetRect(&rcWindow, pt.x, pt.y);
      }
    }

  std::string strClass = rTemplate.strClass.empty() ? std::string("#32770") : rTemplate.strClass;
  HWND hDlg = CreateWindowEx(dwExStyle, strClass.c_str(), rTemplate.strTitle.c_str(), dwStyle,
                             rcWindow.left, rcWindow.top, rcWindow.right - rcWindow.left, rcWindow.bottom - rcWindow.top,
                             hWndParent, (dwStyle & WS_CHILD) ? NULL : hMenu, hInst, NULL);
  if (!hDlg)
    {
    if (fOwnFont) DeleteObject(hFont);
    return NULL;
    }
  hDlg->fDialog = TRUE;
  hDlg->pfnDlgProc = lpDialogFunc;
  AfxDlgData *pData = AfxGetDlgData(hDlg);
  if (pData)
    {
    pData->hFont = hFont;
    pData->fOwnFont = fOwnFont;
    }
  if (hFont) SendMessage(hDlg, WM_SETFONT, (WPARAM)hFont, FALSE);
  if (!AfxIsLiveWindow(hDlg)) return NULL;

  // The controls, in template order (the first one is on top)
  for (const AfxDlgItem &item : rTemplate.Items)
    {
    RECT rc = { item.x, item.y, item.x + item.cx, item.y + item.cy };
    AfxDialogUnitsToPixels(rc);
    DWORD dwItemStyle = item.dwStyle | WS_CHILD;
    DWORD dwItemExStyle = item.dwExStyle | WS_EX_NOPARENTNOTIFY;
    const char *szClass = item.strClass.c_str();
    std::string strText = item.strText;
    if (!AfxFindWndClass(szClass))
      {
      // Port: a class that is not registered (yet) becomes a placeholder
      fprintf(stderr, "[afx] dialog control %u: no window class \"%s\"\n", (unsigned)item.wID, szClass);
      RegisterPlaceholderClass();
      strText = item.strClass;
      szClass = "AfxPlaceholder";
      }
    const char *szText = item.wTextOrdinal ? MAKEINTRESOURCE(item.wTextOrdinal) : strText.c_str();
    LPVOID lpCreate = item.CreationData.empty() ? NULL : (LPVOID)item.CreationData.data();
    HWND hCtl = CreateWindowEx(dwItemExStyle, szClass, szText, dwItemStyle, rc.left, rc.top,
                               rc.right - rc.left, rc.bottom - rc.top, hDlg, (HMENU)(UINT_PTR)item.wID, hInst, lpCreate);
    if (!AfxIsLiveWindow(hDlg)) return NULL;
    if (!hCtl)
      {
      fprintf(stderr, "[afx] dialog control %u (%s) could not be created\n", (unsigned)item.wID, szClass);
      continue;
      }
    if (hFont) SendMessage(hCtl, WM_SETFONT, (WPARAM)hFont, FALSE);
    // The template's default push button is the default ID
    if (AfxStrEqualNoCase(szClass, "Button") && (dwItemStyle & BS_TYPEMASK) == BS_DEFPUSHBUTTON && pData && !pData->fHasDefID)
      {
      pData->nDefID = item.wID;
      pData->fHasDefID = TRUE;
      }
    }

  // WM_INITDIALOG with the first tab stop; TRUE sets the focus to it
  HWND hFocus = GetNextDlgTabItem(hDlg, NULL, FALSE);
  if (SendMessage(hDlg, WM_INITDIALOG, (WPARAM)hFocus, lInitParam) && AfxIsLiveWindow(hDlg))
    {
    hFocus = GetNextDlgTabItem(hDlg, NULL, FALSE);
    if (hFocus)
      {
      if (hDlg->dwStyle & WS_VISIBLE) AfxDlgSetFocus(hDlg, hFocus);
      else
        {
        // Hidden: the focus is set when the dialog is activated
        hDlg->pLastFocus = hFocus;
        if ((SendMessage(hFocus, WM_GETDLGCODE, 0, 0) & DLGC_HASSETSEL)) SendMessage(hFocus, EM_SETSEL, 0, -1);
        }
      }
    }
  if (!AfxIsLiveWindow(hDlg)) return NULL;
  if (fVisible && !(hDlg->dwStyle & WS_VISIBLE) && !hDlg->fEndDialog)
    {
    ShowWindow(hDlg, SW_SHOWNORMAL);
    if (!AfxIsLiveWindow(hDlg)) return NULL;
    }
  return hDlg;
  }

// The size of an in-memory template is not known: the parser stops at its end
static const DWORD TemplateSizeUnknown = 0x100000;

HWND CreateDialogIndirectParam(HINSTANCE hInstance, LPCDLGTEMPLATE lpTemplate, HWND hWndParent,
                               DLGPROC lpDialogFunc, LPARAM dwInitParam)
  {
  AfxDlgTemplate tpl;
  if (!AfxParseDialogTemplate(lpTemplate, TemplateSizeUnknown, tpl)) return NULL;
  return AfxCreateDialog(hInstance, tpl, hWndParent, lpDialogFunc, dwInitParam);
  }

HWND CreateDialogParam(HINSTANCE hInstance, LPCSTR lpTemplateName, HWND hWndParent,
                       DLGPROC lpDialogFunc, LPARAM dwInitParam)
  {
  DWORD dwSize = 0;
  const BYTE *pData = AfxFindResourceData(hInstance, lpTemplateName, RT_DIALOG, &dwSize);
  if (!pData) return NULL;
  AfxDlgTemplate tpl;
  if (!AfxParseDialogTemplate(pData, dwSize, tpl)) return NULL;
  return AfxCreateDialog(hInstance, tpl, hWndParent, lpDialogFunc, dwInitParam);
  }

INT_PTR DialogBoxIndirectParam(HINSTANCE hInstance, LPCDLGTEMPLATE hDialogTemplate, HWND hWndParent,
                               DLGPROC lpDialogFunc, LPARAM dwInitParam)
  {
  // The owner is a top-level window
  HWND hOwner = AfxTopLevel(hWndParent);
  BOOL fDisable = hOwner && IsWindowEnabled(hOwner);
  if (fDisable) EnableWindow(hOwner, FALSE);
  HWND hDlg = CreateDialogIndirectParam(hInstance, hDialogTemplate, hOwner, lpDialogFunc, dwInitParam);
  if (!hDlg)
    {
    if (fDisable) EnableWindow(hOwner, TRUE);
    return -1;
    }
  AfxDlgData *pData = AfxGetDlgData(hDlg);
  if (pData && fDisable) pData->fOwnerDisabled = TRUE;
  return AfxRunModalLoop(hDlg);
  }

//==================================================================================
// RT_DLGINIT
//==================================================================================

#define WIN16_LB_ADDSTRING 0x0401
#define WIN16_CB_ADDSTRING 0x0403
#define AFX_CB_ADDSTRING   0x1234

BOOL AfxExecuteDlgInit(HWND hDlg, const BYTE *pData, DWORD dwSize)
  {
  BOOL bSuccess = TRUE;
  if (!pData) return TRUE;
  const BYTE *p = pData, *pEnd = pData + dwSize;
  while (bSuccess && p + 2 <= pEnd)
    {
    WORD nIDC = (WORD)(p[0] | (p[1] << 8));
    if (nIDC == 0) break;
    if (p + 8 > pEnd) break;
    WORD nMsg = (WORD)(p[2] | (p[3] << 8));
    DWORD dwLen = (DWORD)p[4] | ((DWORD)p[5] << 8) | ((DWORD)p[6] << 16) | ((DWORD)p[7] << 24);
    p += 8;
    if (p + dwLen > pEnd) break;
    // In Win32 the WM_ messages have changed: translate the 16-bit values
    if (nMsg == WIN16_LB_ADDSTRING) nMsg = LB_ADDSTRING;
    else if (nMsg == WIN16_CB_ADDSTRING || nMsg == AFX_CB_ADDSTRING) nMsg = CB_ADDSTRING;
    // check for invalid/unknown message types
    if (nMsg == LB_ADDSTRING || nMsg == CB_ADDSTRING)
      {
      // the string is zero-terminated within its length
      std::string str((const char*)p, strnlen((const char*)p, dwLen));
      // List/Combobox returns -1 for error
      if (SendDlgItemMessage(hDlg, nIDC, nMsg, 0, (LPARAM)str.c_str()) == -1) bSuccess = FALSE;
      }
    // skip past data
    p += dwLen;
    }
  return bSuccess;
  }

BOOL CWnd::ExecuteDlgInit(LPCTSTR lpszResourceName)
  {
  // find resource handle
  const BYTE *pData = NULL;
  DWORD dwSize = 0;
  if (lpszResourceName != NULL)
    {
    HINSTANCE hInst = AfxFindResourceHandle(lpszResourceName, RT_DLGINIT);
    pData = AfxFindResourceData(hInst, lpszResourceName, RT_DLGINIT, &dwSize);
    }
  // execute it
  BOOL bResult = AfxExecuteDlgInit(m_hWnd, pData, dwSize);
  // send update message to all controls after all other siblings loaded
  if (bResult) SendMessageToDescendants(WM_INITIALUPDATE, 0, 0, FALSE, FALSE);
  return bResult;
  }

BOOL CWnd::ExecuteDlgInit(LPVOID lpResource)
  {
  // Port: the size of the resource is not known here: the list ends with a 0 id
  BOOL bResult = AfxExecuteDlgInit(m_hWnd, (const BYTE*)lpResource, lpResource ? 0x100000 : 0);
  if (bResult) SendMessageToDescendants(WM_INITIALUPDATE, 0, 0, FALSE, FALSE);
  return bResult;
  }
