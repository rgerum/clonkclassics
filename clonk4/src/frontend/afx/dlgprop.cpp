/* Port: mini MFC for the Clonk 4 frontend: property sheets (CPropertySheet, CPropertyPage, PropertySheet) */

/* Port: comctl32's property sheet is built here: PropertySheet() creates a
   "#32770" dialog with OK, Cancel, Apply (and Help) and a SysTabControl32
   (AFX_IDC_TAB_CONTROL), sized to the largest page and laid out as comctl32
   4.71 did. The pages are child dialogs created when first shown, and get
   PSN_SETACTIVE/PSN_KILLACTIVE/PSN_APPLY/PSN_RESET/PSN_QUERYCANCEL; the sheet
   answers the PSM_* messages. Wizards (PSH_WIZARD) get Back/Next/Finish
   buttons instead of the tabs.

   CPropertySheet and CPropertyPage are MFC 4.2's (dlgprop.cpp): DoModal
   runs the sheet modeless with the CWnd's own modal loop, as 4.2 did, so
   the 4.07 library code (CPropertySheet::OnInitDialog, AddPage, SetActivePage,
   DoModal) is followed from the decompile. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <algorithm>
#include <map>
#include <string>

#ifndef ON_WM_NCCREATE
#define ON_WM_NCCREATE() \
  { WM_NCCREATE, 0, 0, 0, AfxSig_is, AFX_MSG_FN(BOOL (AFX_MSG_CALL CWnd::*)(LPCREATESTRUCT), &ThisClass::OnNcCreate) },
#endif
#ifndef WM_COMMANDHELP
#define WM_COMMANDHELP 0x0365 // MFC afxpriv.h
#endif
#define PSCB_INITIALIZED 1
#define PSCB_PRECREATE   2
#define PSPCB_RELEASE    1
#define PSPCB_CREATE     2
#define PSWIZB_BACK           0x00000001
#define PSWIZB_NEXT           0x00000002
#define PSWIZB_FINISH         0x00000004
#define PSWIZB_DISABLEDFINISH 0x00000008
#define IDC_SHEET_BACK   0x3023 // ID_WIZBACK
#define IDC_SHEET_NEXT   0x3024 // ID_WIZNEXT
#define IDC_SHEET_FINISH 0x3025 // ID_WIZFINISH

// MFC's standard sheet buttons (4.07: the table at 0x46b310)
static const int StandardButtons[] = { IDOK, IDCANCEL, ID_APPLY_NOW, IDHELP };

//==================================================================================
// The sheet window (comctl32's part)
//==================================================================================

namespace
{

struct SheetPage
  {
  PROPSHEETPAGE psp;
  HWND hWnd;
  AfxDlgTemplate Template;
  BOOL fLoaded;
  BOOL fChanged;
  std::string strTitle;
  };

struct SheetData
  {
  PROPSHEETHEADER psh;
  std::string strCaption;
  std::vector<SheetPage*> Pages;
  int iCur;
  HWND hSheet, hTab;
  BOOL fWizard;
  BOOL fModeless;
  BOOL fDone;
  INT_PTR iResult;
  DWORD dwRestart;     // ID_PSRESTARTWINDOWS/ID_PSREBOOTSYSTEM
  DWORD dwWizButtons;
  BOOL fCancelToClose;
  RECT rcPage;         // the page area (sheet client coordinates)
  std::string strFinish;
  };

std::map<HWND, SheetData*> &Sheets() { static auto *pMap = new std::map<HWND, SheetData*>; return *pMap; }

// Template sizes of the page templates (PSP_DLGINDIRECT has no size)
std::map<const void*, DWORD> &TemplateSizes() { static auto *pMap = new std::map<const void*, DWORD>; return *pMap; }

// CPropertySheet::Create's style (MFC: the thread state's m_dwPropStyle)
DWORD PropStyle = 0, PropExStyle = 0;

SheetData *GetSheet(HWND hWnd)
  {
  auto it = Sheets().find(hWnd);
  return it != Sheets().end() ? it->second : NULL;
  }

std::string ResString(HINSTANCE hInst, LPCSTR psz)
  {
  if (!psz) return "";
  if (!IS_INTRESOURCE(psz)) return psz;
  char szBuf[256] = "";
  LoadString(hInst, (UINT)(uintptr_t)psz, szBuf, sizeof(szBuf));
  return szBuf;
  }

BOOL LoadPage(SheetPage *pPage)
  {
  if (pPage->fLoaded) return TRUE;
  const void *pData = NULL;
  DWORD dwSize = 0;
  if (pPage->psp.dwFlags & PSP_DLGINDIRECT)
    {
    pData = pPage->psp.pResource;
    auto it = TemplateSizes().find(pData);
    dwSize = (it != TemplateSizes().end()) ? it->second : 0x10000;
    }
  else
    pData = AfxFindResourceData(pPage->psp.hInstance, pPage->psp.pszTemplate, RT_DIALOG, &dwSize);
  if (!pData || !AfxParseDialogTemplate(pData, dwSize, pPage->Template)) return FALSE;
  pPage->fLoaded = TRUE;
  if (pPage->psp.dwFlags & PSP_USETITLE) pPage->strTitle = ResString(pPage->psp.hInstance, pPage->psp.pszTitle);
  else pPage->strTitle = pPage->Template.strTitle;
  return TRUE;
  }

SheetPage *NewPage(const PROPSHEETPAGE *ppsp)
  {
  SheetPage *pPage = new SheetPage;
  memset(&pPage->psp, 0, sizeof(pPage->psp));
  memcpy(&pPage->psp, ppsp, std::min<size_t>(sizeof(PROPSHEETPAGE), std::max<DWORD>(ppsp->dwSize, sizeof(PROPSHEETPAGE))));
  pPage->hWnd = NULL;
  pPage->fLoaded = FALSE;
  pPage->fChanged = FALSE;
  return pPage;
  }

LRESULT NotifyPage(SheetData *pSheet, int i, UINT nCode, LPARAM lParam = 0)
  {
  if (i < 0 || i >= (int)pSheet->Pages.size() || !pSheet->Pages[i]->hWnd) return 0;
  PSHNOTIFY nm;
  nm.hdr.hwndFrom = pSheet->hSheet;
  nm.hdr.idFrom = 0;
  nm.hdr.code = nCode;
  nm.lParam = lParam;
  return SendMessage(pSheet->Pages[i]->hWnd, WM_NOTIFY, 0, (LPARAM)&nm);
  }

RECT DlgRect(HWND hDlg, int x, int y, int cx, int cy)
  {
  RECT rc = AfxRect(x, y, x + cx, y + cy);
  MapDialogRect(hDlg, &rc);
  return rc;
  }

void MoveCtrl(HWND hCtrl, const RECT &rc)
  {
  if (hCtrl) SetWindowPos(hCtrl, NULL, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, SWP_NOZORDER | SWP_NOACTIVATE);
  }

// Lays out the tab control, the page area, the buttons and the sheet
void Relayout(SheetData *pSheet)
  {
  HWND hDlg = pSheet->hSheet;
  // The largest page
  int pw = 0, ph = 0;
  for (SheetPage *pPage : pSheet->Pages)
    if (LoadPage(pPage))
      {
      RECT rc = AfxRect(0, 0, pPage->Template.cx, pPage->Template.cy);
      AfxDialogUnitsToPixels(rc);
      pw = std::max(pw, (int)rc.right); ph = std::max(ph, (int)rc.bottom);
      }
  RECT rcMargin = DlgRect(hDlg, 0, 0, 4, 4), rcButton = DlgRect(hDlg, 0, 0, 50, 14), rcGap = DlgRect(hDlg, 0, 0, 4, 4);
  int mx = rcMargin.right, my = rcMargin.bottom, bw = rcButton.right, bh = rcButton.bottom, gap = rcGap.right;
  RECT rcArea; // tab control or page area
  if (!pSheet->fWizard && pSheet->hTab)
    {
    // The tab control around the page area
    SetWindowPos(pSheet->hTab, NULL, mx, my, pw + 8, ph + 64, SWP_NOZORDER | SWP_NOACTIVATE);
    RECT rc = AfxRect(0, 0, pw, ph);
    SendMessage(pSheet->hTab, TCM_ADJUSTRECT, TRUE, (LPARAM)&rc);
    rcArea = AfxRect(mx, my, mx + rc.right - rc.left, my + rc.bottom - rc.top);
    MoveCtrl(pSheet->hTab, rcArea);
    pSheet->rcPage = AfxRect(mx - rc.left, my - rc.top, mx - rc.left + pw, my - rc.top + ph);
    ShowWindow(pSheet->hTab, SW_SHOWNA);
    }
  else
    {
    rcArea = AfxRect(0, 0, pw, ph);
    pSheet->rcPage = rcArea;
    if (pSheet->hTab) ShowWindow(pSheet->hTab, SW_HIDE);
    }
  // The buttons, right-aligned below
  int y = rcArea.bottom + my;
  int x = rcArea.right;
  std::vector<int> Ids;
  if (pSheet->fWizard)
    {
    if (pSheet->psh.dwFlags & PSH_HASHELP) Ids.push_back(IDHELP);
    Ids.push_back(IDCANCEL);
    Ids.push_back((pSheet->dwWizButtons & (PSWIZB_FINISH | PSWIZB_DISABLEDFINISH)) ? IDC_SHEET_FINISH : IDC_SHEET_NEXT);
    Ids.push_back(IDC_SHEET_BACK);
    }
  else
    {
    if (pSheet->psh.dwFlags & PSH_HASHELP) Ids.push_back(IDHELP);
    if (!(pSheet->psh.dwFlags & PSH_NOAPPLYNOW)) Ids.push_back(ID_APPLY_NOW);
    Ids.push_back(IDCANCEL);
    Ids.push_back(IDOK);
    }
  static const int AllButtons[] = { IDOK, IDCANCEL, ID_APPLY_NOW, IDHELP, IDC_SHEET_BACK, IDC_SHEET_NEXT, IDC_SHEET_FINISH };
  for (int id : AllButtons)
    if (std::find(Ids.begin(), Ids.end(), id) == Ids.end())
      if (HWND hButton = GetDlgItem(hDlg, id)) ShowWindow(hButton, SW_HIDE);
  for (size_t i = 0; i < Ids.size(); i++)
    {
    HWND hButton = GetDlgItem(hDlg, Ids[i]);
    // Back and Next touch each other in a wizard
    if (Ids[i] == IDC_SHEET_BACK && i > 0) x += gap;
    x -= bw;
    MoveCtrl(hButton, AfxRect(x, y, x + bw, y + bh));
    if (hButton) ShowWindow(hButton, SW_SHOWNA);
    x -= gap;
    }
  // The sheet's size
  RECT rcClient = AfxRect(0, 0, rcArea.right + mx, y + bh + my);
  RECT rcWindow = rcClient;
  AdjustWindowRectEx(&rcWindow, GetWindowLong(hDlg, GWL_STYLE), FALSE, GetWindowLong(hDlg, GWL_EXSTYLE));
  RECT rcOld;
  GetWindowRect(hDlg, &rcOld);
  int w = rcWindow.right - rcWindow.left, h = rcWindow.bottom - rcWindow.top;
  if (w != rcOld.right - rcOld.left || h != rcOld.bottom - rcOld.top)
    {
    // Keep the centre while the sheet is not shown yet, else the top left
    POINT pt = { rcOld.left, rcOld.top };
    if (!IsWindowVisible(hDlg)) { pt.x = (rcOld.left + rcOld.right - w) / 2; pt.y = (rcOld.top + rcOld.bottom - h) / 2; }
    if (HWND hParent = GetParent(hDlg)) if (GetWindowLong(hDlg, GWL_STYLE) & WS_CHILD) ScreenToClient(hParent, &pt);
    SetWindowPos(hDlg, NULL, pt.x, pt.y, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
    }
  // The pages
  for (SheetPage *pPage : pSheet->Pages)
    if (pPage->hWnd)
      SetWindowPos(pPage->hWnd, NULL, pSheet->rcPage.left, pSheet->rcPage.top,
                   pSheet->rcPage.right - pSheet->rcPage.left, pSheet->rcPage.bottom - pSheet->rcPage.top,
                   SWP_NOZORDER | SWP_NOACTIVATE);
  }

BOOL CreatePage(SheetData *pSheet, int i)
  {
  SheetPage *pPage = pSheet->Pages[i];
  if (pPage->hWnd) return TRUE;
  if (!LoadPage(pPage)) return FALSE;
  // MFC's AfxPropPageCallback hooks the CPropertyPage's creation here
  if ((pPage->psp.dwFlags & PSP_USECALLBACK) && pPage->psp.pfnCallback)
    if (!pPage->psp.pfnCallback(NULL, PSPCB_CREATE, &pPage->psp)) return FALSE;
  // A child dialog without caption or frame
  AfxDlgTemplate Template = pPage->Template;
  Template.dwStyle &= ~(WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_BORDER | WS_THICKFRAME | DS_MODALFRAME | WS_VISIBLE |
                        WS_DISABLED | DS_CENTER | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | DS_SYSMODAL);
  Template.dwStyle |= WS_CHILD | DS_CONTROL | DS_3DLOOK;
  Template.dwExStyle &= ~(WS_EX_DLGMODALFRAME | WS_EX_CLIENTEDGE | WS_EX_WINDOWEDGE | WS_EX_STATICEDGE);
  Template.dwExStyle |= WS_EX_CONTROLPARENT;
  Template.strTitle.clear();
  Template.strMenu.clear();
  Template.x = Template.y = 0;
  HWND hPage = AfxCreateDialog(pPage->psp.hInstance, Template, pSheet->hSheet, pPage->psp.pfnDlgProc, (LPARAM)&pPage->psp);
  if (!hPage) return FALSE;
  pPage->hWnd = hPage;
  // Above the tab control
  SetWindowPos(hPage, HWND_TOP, pSheet->rcPage.left, pSheet->rcPage.top,
               pSheet->rcPage.right - pSheet->rcPage.left, pSheet->rcPage.bottom - pSheet->rcPage.top, SWP_NOACTIVATE);
  return TRUE;
  }

void UpdateWizardButtons(SheetData *pSheet)
  {
  if (!pSheet->fWizard) return;
  HWND hDlg = pSheet->hSheet;
  DWORD dw = pSheet->dwWizButtons;
  if (HWND h = GetDlgItem(hDlg, IDC_SHEET_BACK)) EnableWindow(h, (dw & PSWIZB_BACK) != 0);
  if (HWND h = GetDlgItem(hDlg, IDC_SHEET_NEXT)) EnableWindow(h, (dw & PSWIZB_NEXT) != 0);
  if (HWND h = GetDlgItem(hDlg, IDC_SHEET_FINISH)) EnableWindow(h, (dw & PSWIZB_FINISH) != 0);
  if (!pSheet->strFinish.empty()) if (HWND h = GetDlgItem(hDlg, IDC_SHEET_FINISH)) SetWindowText(h, pSheet->strFinish.c_str());
  int iDef = (dw & PSWIZB_FINISH) ? IDC_SHEET_FINISH : ((dw & PSWIZB_NEXT) ? IDC_SHEET_NEXT : IDCANCEL);
  SendMessage(hDlg, DM_SETDEFID, iDef, 0);
  Relayout(pSheet);
  }

// Shows page iNew (PSN_KILLACTIVE to the current page if fKill)
BOOL SetCurPage(SheetData *pSheet, int iNew, BOOL fKill)
  {
  if (iNew < 0 || iNew >= (int)pSheet->Pages.size()) return FALSE;
  if (iNew == pSheet->iCur && pSheet->Pages[iNew]->hWnd)
    {
    // The tab rows may have changed (COptionsSheet adds the tab icons, then SetActivePage(0))
    Relayout(pSheet);
    return TRUE;
    }
  if (fKill && pSheet->iCur >= 0 && NotifyPage(pSheet, pSheet->iCur, PSN_KILLACTIVE)) return FALSE;
  if (!CreatePage(pSheet, iNew)) return FALSE;
  if (NotifyPage(pSheet, iNew, PSN_SETACTIVE) == -1)
    {
    // The page refuses: keep the current page
    if (pSheet->iCur >= 0 && pSheet->hTab) SendMessage(pSheet->hTab, TCM_SETCURSEL, pSheet->iCur, 0);
    return FALSE;
    }
  int iOld = pSheet->iCur;
  pSheet->iCur = iNew;
  if (pSheet->hTab) SendMessage(pSheet->hTab, TCM_SETCURSEL, iNew, 0);
  // The tab row may have changed (an image list set after the start)
  Relayout(pSheet);
  HWND hPage = pSheet->Pages[iNew]->hWnd;
  SetWindowPos(hPage, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
  if (iOld >= 0 && iOld != iNew && pSheet->Pages[iOld]->hWnd) ShowWindow(pSheet->Pages[iOld]->hWnd, SW_HIDE);
  // Port: the window system clips no siblings: the page is painted after the tab control
  InvalidateRect(hPage, NULL, TRUE);
  return TRUE;
  }

void EndSheet(SheetData *pSheet, int iButton)
  {
  pSheet->fDone = TRUE;
  pSheet->iResult = (iButton == IDOK) ? (pSheet->dwRestart ? pSheet->dwRestart : 1) : 0;
  // PSM_GETCURRENTPAGEHWND now gives NULL: MFC's modal loop ends with that
  pSheet->iCur = -1;
  if (!pSheet->fModeless) EndDialog(pSheet->hSheet, pSheet->iResult);
  }

BOOL ApplyAll(SheetData *pSheet, BOOL fOK)
  {
  if (pSheet->iCur >= 0 && NotifyPage(pSheet, pSheet->iCur, PSN_KILLACTIVE)) return FALSE;
  for (int i = 0; i < (int)pSheet->Pages.size(); i++)
    {
    if (!pSheet->Pages[i]->hWnd) continue;
    LRESULT lResult = NotifyPage(pSheet, i, PSN_APPLY, fOK);
    if (lResult == PSNRET_INVALID_NOCHANGEPAGE) { SetCurPage(pSheet, i, FALSE); return FALSE; }
    if (lResult == PSNRET_INVALID) return FALSE;
    }
  for (SheetPage *pPage : pSheet->Pages) pPage->fChanged = FALSE;
  if (HWND hApply = GetDlgItem(pSheet->hSheet, ID_APPLY_NOW)) EnableWindow(hApply, FALSE);
  return TRUE;
  }

void OnOK(SheetData *pSheet)
  {
  if (ApplyAll(pSheet, TRUE)) EndSheet(pSheet, IDOK);
  }

void OnCancel(SheetData *pSheet)
  {
  if (pSheet->iCur >= 0 && NotifyPage(pSheet, pSheet->iCur, PSN_QUERYCANCEL)) return;
  for (int i = 0; i < (int)pSheet->Pages.size(); i++)
    if (pSheet->Pages[i]->hWnd) NotifyPage(pSheet, i, PSN_RESET);
  EndSheet(pSheet, IDCANCEL);
  }

// A wizard's Back/Next result: 0 the neighbour, -1 stay, else a page's template id
void WizardStep(SheetData *pSheet, int iDir)
  {
  LRESULT lResult = NotifyPage(pSheet, pSheet->iCur, iDir > 0 ? PSN_WIZNEXT : PSN_WIZBACK);
  if (lResult == -1) return;
  int iNew = pSheet->iCur + iDir;
  if (lResult)
    for (int i = 0; i < (int)pSheet->Pages.size(); i++)
      {
      SheetPage *pPage = pSheet->Pages[i];
      if ((LPCSTR)lResult == pPage->psp.pszTemplate || (const void*)lResult == (const void*)pPage->psp.pResource) { iNew = i; break; }
      }
  SetCurPage(pSheet, iNew, FALSE);
  }

void FreeSheet(SheetData *pSheet)
  {
  for (SheetPage *pPage : pSheet->Pages)
    {
    if ((pPage->psp.dwFlags & PSP_USECALLBACK) && pPage->psp.pfnCallback)
      pPage->psp.pfnCallback(NULL, PSPCB_RELEASE, &pPage->psp);
    delete pPage;
    }
  pSheet->Pages.clear();
  }

int FindPage(SheetData *pSheet, HPROPSHEETPAGE hPage)
  {
  for (int i = 0; i < (int)pSheet->Pages.size(); i++) if ((HPROPSHEETPAGE)pSheet->Pages[i] == hPage) return i;
  return -1;
  }

void InsertTab(SheetData *pSheet, int i)
  {
  if (!pSheet->hTab) return;
  LoadPage(pSheet->Pages[i]);
  TCITEM ti;
  memset(&ti, 0, sizeof(ti));
  ti.mask = TCIF_TEXT;
  ti.pszText = (LPSTR)pSheet->Pages[i]->strTitle.c_str();
  SendMessage(pSheet->hTab, TCM_INSERTITEM, i, (LPARAM)&ti);
  }

void RemovePage(SheetData *pSheet, int i)
  {
  if (i < 0 || i >= (int)pSheet->Pages.size()) return;
  SheetPage *pPage = pSheet->Pages[i];
  if (i == pSheet->iCur)
    {
    int iNext = (i + 1 < (int)pSheet->Pages.size()) ? i + 1 : i - 1;
    if (iNext >= 0) SetCurPage(pSheet, iNext, FALSE);
    }
  if (pPage->hWnd) DestroyWindow(pPage->hWnd);
  if (pSheet->hTab) SendMessage(pSheet->hTab, TCM_DELETEITEM, i, 0);
  if ((pPage->psp.dwFlags & PSP_USECALLBACK) && pPage->psp.pfnCallback)
    pPage->psp.pfnCallback(NULL, PSPCB_RELEASE, &pPage->psp);
  delete pPage;
  pSheet->Pages.erase(pSheet->Pages.begin() + i);
  if (pSheet->iCur > i) pSheet->iCur--;
  else if (pSheet->iCur == i) pSheet->iCur = -1;
  }

BOOL CALLBACK SetResult(HWND hDlg, LRESULT lResult)
  {
  SetWindowLongPtr(hDlg, DWL_MSGRESULT, lResult);
  return TRUE;
  }

INT_PTR CALLBACK SheetDlgProc(HWND hDlg, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  SheetData *pSheet = GetSheet(hDlg);
  if (nMsg == WM_INITDIALOG)
    {
    pSheet = (SheetData*)lParam;
    if (!pSheet) return FALSE;
    pSheet->hSheet = hDlg;
    Sheets()[hDlg] = pSheet;
    pSheet->hTab = GetDlgItem(hDlg, AFX_IDC_TAB_CONTROL);
    for (int i = 0; i < (int)pSheet->Pages.size(); i++) InsertTab(pSheet, i);
    if (pSheet->fWizard) pSheet->dwWizButtons = PSWIZB_BACK | PSWIZB_NEXT;
    Relayout(pSheet);
    // The start page
    int iStart = 0;
    if (pSheet->psh.dwFlags & PSH_USEPSTARTPAGE)
      {
      std::string strStart = ResString(pSheet->psh.hInstance, pSheet->psh.pStartPage);
      for (int i = 0; i < (int)pSheet->Pages.size(); i++) if (pSheet->Pages[i]->strTitle == strStart) iStart = i;
      }
    else iStart = (int)pSheet->psh.nStartPage;
    if (iStart < 0 || iStart >= (int)pSheet->Pages.size()) iStart = 0;
    if (!pSheet->Pages.empty() && !SetCurPage(pSheet, iStart, FALSE))
      for (int i = 0; i < (int)pSheet->Pages.size() && pSheet->iCur < 0; i++) SetCurPage(pSheet, i, FALSE);
    UpdateWizardButtons(pSheet);
    if ((pSheet->psh.dwFlags & PSH_USECALLBACK) && pSheet->psh.pfnCallback)
      pSheet->psh.pfnCallback(hDlg, PSCB_INITIALIZED, 0);
    return TRUE;
    }
  if (!pSheet) return FALSE;
  switch (nMsg)
    {
    case WM_DESTROY:
      Sheets().erase(hDlg);
      // Modal sheets of PropertySheet() are freed by it, modeless ones here
      if (pSheet->fModeless) { FreeSheet(pSheet); delete pSheet; }
      else pSheet->hSheet = NULL;
      return FALSE;
    case WM_COMMAND:
      if (HIWORD(wParam) != BN_CLICKED) return FALSE;
      switch (LOWORD(wParam))
        {
        case IDOK: if (!pSheet->fWizard) OnOK(pSheet); return TRUE;
        case IDCANCEL: OnCancel(pSheet); return TRUE;
        case ID_APPLY_NOW: ApplyAll(pSheet, FALSE); return TRUE;
        case IDHELP: NotifyPage(pSheet, pSheet->iCur, PSN_HELP); return TRUE;
        case IDC_SHEET_BACK: WizardStep(pSheet, -1); return TRUE;
        case IDC_SHEET_NEXT: WizardStep(pSheet, +1); return TRUE;
        case IDC_SHEET_FINISH:
          if (!NotifyPage(pSheet, pSheet->iCur, PSN_WIZFINISH)) EndSheet(pSheet, IDOK);
          return TRUE;
        }
      return FALSE;
    case WM_NOTIFY:
      {
      NMHDR *pHdr = (NMHDR*)lParam;
      if (!pHdr || pHdr->hwndFrom != pSheet->hTab) return FALSE;
      if (pHdr->code == TCN_SELCHANGING)
        {
        // The current page may refuse to be left
        return SetResult(hDlg, pSheet->iCur >= 0 ? NotifyPage(pSheet, pSheet->iCur, PSN_KILLACTIVE) : 0);
        }
      if (pHdr->code == TCN_SELCHANGE)
        {
        int iSel = (int)SendMessage(pSheet->hTab, TCM_GETCURSEL, 0, 0);
        if (!SetCurPage(pSheet, iSel, FALSE) && pSheet->iCur >= 0)
          SendMessage(pSheet->hTab, TCM_SETCURSEL, pSheet->iCur, 0);
        return SetResult(hDlg, 0);
        }
      return FALSE;
      }
    case WM_CLOSE:
      SendMessage(hDlg, WM_COMMAND, MAKEWPARAM(IDCANCEL, BN_CLICKED), (LPARAM)GetDlgItem(hDlg, IDCANCEL));
      return TRUE;
    case WM_SHOWWINDOW:
      // Port: the tab control may have got icons since WM_INITDIALOG
      if (wParam) Relayout(pSheet);
      return FALSE;
    case PSM_SETCURSEL:
      {
      int i = (int)wParam;
      if (lParam) i = FindPage(pSheet, (HPROPSHEETPAGE)lParam);
      return SetResult(hDlg, SetCurPage(pSheet, i, TRUE));
      }
    case PSM_SETCURSELID:
      for (int i = 0; i < (int)pSheet->Pages.size(); i++)
        if (pSheet->Pages[i]->psp.pszTemplate == (LPCSTR)lParam) return SetResult(hDlg, SetCurPage(pSheet, i, TRUE));
      return SetResult(hDlg, FALSE);
    case PSM_REMOVEPAGE:
      {
      int i = (int)wParam;
      if (lParam) i = FindPage(pSheet, (HPROPSHEETPAGE)lParam);
      RemovePage(pSheet, i);
      return SetResult(hDlg, 0);
      }
    case PSM_ADDPAGE:
      {
      if (!lParam) return SetResult(hDlg, FALSE);
      pSheet->Pages.push_back((SheetPage*)lParam);
      InsertTab(pSheet, (int)pSheet->Pages.size() - 1);
      Relayout(pSheet);
      return SetResult(hDlg, TRUE);
      }
    case PSM_CHANGED:
    case PSM_UNCHANGED:
      {
      BOOL fAny = FALSE;
      for (SheetPage *pPage : pSheet->Pages)
        {
        if (pPage->hWnd == (HWND)wParam) pPage->fChanged = nMsg == PSM_CHANGED;
        fAny |= pPage->fChanged;
        }
      if (HWND hApply = GetDlgItem(hDlg, ID_APPLY_NOW)) EnableWindow(hApply, fAny);
      return SetResult(hDlg, 0);
      }
    case PSM_RESTARTWINDOWS:
      pSheet->dwRestart |= ID_PSRESTARTWINDOWS;
      return SetResult(hDlg, 0);
    case PSM_REBOOTSYSTEM:
      pSheet->dwRestart |= ID_PSREBOOTSYSTEM;
      return SetResult(hDlg, 0);
    case PSM_CANCELTOCLOSE:
      pSheet->fCancelToClose = TRUE;
      if (HWND hCancel = GetDlgItem(hDlg, IDCANCEL)) EnableWindow(hCancel, FALSE);
      if (HWND hOK = GetDlgItem(hDlg, IDOK)) SetWindowText(hOK, "Close");
      return SetResult(hDlg, 0);
    case PSM_QUERYSIBLINGS:
      for (SheetPage *pPage : pSheet->Pages)
        if (pPage->hWnd)
          if (LRESULT lResult = SendMessage(pPage->hWnd, PSM_QUERYSIBLINGS, wParam, lParam)) return SetResult(hDlg, lResult);
      return SetResult(hDlg, 0);
    case PSM_APPLY:
      return SetResult(hDlg, ApplyAll(pSheet, FALSE));
    case PSM_SETTITLE:
      {
      std::string strTitle = ResString(pSheet->psh.hInstance, (LPCSTR)lParam);
      if (wParam & PSH_PROPTITLE) strTitle += " Properties";
      SetWindowText(hDlg, strTitle.c_str());
      return SetResult(hDlg, 0);
      }
    case PSM_SETWIZBUTTONS:
      pSheet->dwWizButtons = (DWORD)lParam;
      UpdateWizardButtons(pSheet);
      return SetResult(hDlg, 0);
    case PSM_SETFINISHTEXT:
      pSheet->strFinish = lParam ? (LPCSTR)lParam : "";
      pSheet->dwWizButtons |= PSWIZB_FINISH;
      UpdateWizardButtons(pSheet);
      return SetResult(hDlg, 0);
    case PSM_PRESSBUTTON:
      {
      int id = 0;
      switch (wParam)
        {
        case PSBTN_BACK: id = IDC_SHEET_BACK; break;
        case PSBTN_NEXT: id = IDC_SHEET_NEXT; break;
        case PSBTN_FINISH: id = IDC_SHEET_FINISH; break;
        case PSBTN_OK: id = IDOK; break;
        case PSBTN_APPLYNOW: id = ID_APPLY_NOW; break;
        case PSBTN_CANCEL: id = IDCANCEL; break;
        case PSBTN_HELP: id = IDHELP; break;
        }
      HWND hButton = GetDlgItem(hDlg, id);
      if (hButton && IsWindowEnabled(hButton))
        PostMessage(hDlg, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), (LPARAM)hButton);
      return SetResult(hDlg, 0);
      }
    case PSM_GETTABCONTROL:
      return SetResult(hDlg, (LRESULT)pSheet->hTab);
    case PSM_GETCURRENTPAGEHWND:
      return SetResult(hDlg, (pSheet->iCur >= 0 && !pSheet->fDone) ? (LRESULT)pSheet->Pages[pSheet->iCur]->hWnd : 0);
    case PSM_ISDIALOGMESSAGE:
      {
      MSG *pMsg = (MSG*)lParam;
      if (!pMsg) return SetResult(hDlg, FALSE);
      // Ctrl+Tab, Ctrl+Shift+Tab, Ctrl+PageDown, Ctrl+PageUp change the page
      if (pMsg->message == WM_KEYDOWN && GetKeyState(VK_CONTROL) < 0 && !pSheet->fWizard &&
          (pMsg->wParam == VK_TAB || pMsg->wParam == VK_PRIOR || pMsg->wParam == VK_NEXT))
        {
        int n = (int)pSheet->Pages.size();
        BOOL fBack = pMsg->wParam == VK_PRIOR || (pMsg->wParam == VK_TAB && GetKeyState(VK_SHIFT) < 0);
        if (n > 0) SetCurPage(pSheet, (pSheet->iCur + (fBack ? n - 1 : 1)) % n, TRUE);
        return SetResult(hDlg, TRUE);
        }
      return SetResult(hDlg, IsDialogMessage(hDlg, pMsg));
      }
    }
  return FALSE;
  }

void AddButton(AfxDlgTemplate &t, WORD wID, const char *szText, DWORD dwStyle)
  {
  AfxDlgItem Item;
  Item.dwStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | dwStyle;
  Item.dwExStyle = 0;
  Item.x = Item.y = 0; Item.cx = 50; Item.cy = 14;
  Item.wID = wID;
  Item.strClass = "Button";
  Item.strText = szText;
  Item.wTextOrdinal = 0;
  t.Items.push_back(Item);
  }

} // namespace

//==================================================================================
// PropertySheet, CreatePropertySheetPage, DestroyPropertySheetPage
//==================================================================================

HPROPSHEETPAGE CreatePropertySheetPage(const PROPSHEETPAGE *lppsp)
  {
  if (!lppsp) return NULL;
  return (HPROPSHEETPAGE)NewPage(lppsp);
  }

BOOL DestroyPropertySheetPage(HPROPSHEETPAGE hPage)
  {
  if (!hPage) return FALSE;
  SheetPage *pPage = (SheetPage*)hPage;
  if (pPage->hWnd) DestroyWindow(pPage->hWnd);
  delete pPage;
  return TRUE;
  }

INT_PTR PropertySheet(const PROPSHEETHEADER *lppsph)
  {
  if (!lppsph) return -1;
  SheetData *pSheet = new SheetData;
  pSheet->psh = *lppsph;
  pSheet->iCur = -1;
  pSheet->hSheet = pSheet->hTab = NULL;
  pSheet->fWizard = (lppsph->dwFlags & PSH_WIZARD) != 0;
  pSheet->fModeless = (lppsph->dwFlags & PSH_MODELESS) != 0;
  pSheet->fDone = FALSE;
  pSheet->iResult = 0;
  pSheet->dwRestart = 0;
  pSheet->dwWizButtons = 0;
  pSheet->fCancelToClose = FALSE;
  SetRectEmpty(&pSheet->rcPage);
  // The pages
  for (UINT i = 0; i < lppsph->nPages; i++)
    {
    if (lppsph->dwFlags & PSH_PROPSHEETPAGE)
      {
      const PROPSHEETPAGE *ppsp = (const PROPSHEETPAGE*)((const BYTE*)lppsph->ppsp + i * std::max<DWORD>(lppsph->ppsp->dwSize, sizeof(PROPSHEETPAGE)));
      pSheet->Pages.push_back(NewPage(ppsp));
      }
    else if (lppsph->phpage && lppsph->phpage[i])
      pSheet->Pages.push_back((SheetPage*)lppsph->phpage[i]);
    }
  // The sheet's template (dialog units; Relayout sets the pixels)
  int iPageCx = 212, iPageCy = 188;
  std::string strFont = "MS Sans Serif";
  WORD wPoint = 8;
  BOOL fFirst = TRUE;
  for (SheetPage *pPage : pSheet->Pages)
    if (LoadPage(pPage))
      {
      if (fFirst) { iPageCx = iPageCy = 0; fFirst = FALSE; if (!pPage->Template.strFont.empty()) { strFont = pPage->Template.strFont; wPoint = pPage->Template.wPointSize; } }
      iPageCx = std::max(iPageCx, (int)pPage->Template.cx);
      iPageCy = std::max(iPageCy, (int)pPage->Template.cy);
      }
  AfxDlgTemplate t;
  t.dwStyle = WS_POPUP | WS_CAPTION | WS_SYSMENU | DS_MODALFRAME | DS_SETFONT | DS_3DLOOK | DS_CONTEXTHELP | DS_CENTER;
  t.dwExStyle = WS_EX_DLGMODALFRAME | WS_EX_CONTROLPARENT;
  if (lppsph->dwFlags & PSH_MODELESS) t.dwStyle |= WS_VISIBLE;
  // CPropertySheet::Create's style (AfxPropSheetCallback, PSCB_PRECREATE)
  if ((lppsph->dwFlags & PSH_USECALLBACK) && lppsph->pfnCallback)
    {
    DLGTEMPLATE dt;
    memset(&dt, 0, sizeof(dt));
    dt.style = t.dwStyle;
    dt.dwExtendedStyle = t.dwExStyle;
    lppsph->pfnCallback(NULL, PSCB_PRECREATE, (LPARAM)&dt);
    t.dwStyle = dt.style | DS_SETFONT;
    t.dwExStyle = dt.dwExtendedStyle;
    }
  t.x = t.y = 0;
  t.cx = (short)(iPageCx + 16);
  t.cy = (short)(iPageCy + 48);
  pSheet->strCaption = ResString(lppsph->hInstance, lppsph->pszCaption);
  if (lppsph->dwFlags & PSH_PROPTITLE) pSheet->strCaption += " Properties";
  t.strTitle = pSheet->strCaption;
  t.wPointSize = wPoint;
  t.strFont = strFont;
  // The buttons (first: they are on top in the z-order, as in comctl32's template)
  if (pSheet->fWizard)
    {
    AddButton(t, IDC_SHEET_BACK, "< &Back", 0);
    AddButton(t, IDC_SHEET_NEXT, "&Next >", BS_DEFPUSHBUTTON);
    AddButton(t, IDC_SHEET_FINISH, "Finish", 0);
    AddButton(t, IDCANCEL, "Cancel", 0);
    AddButton(t, IDHELP, "&Help", 0);
    }
  else
    {
    AddButton(t, IDOK, "OK", BS_DEFPUSHBUTTON | WS_GROUP);
    AddButton(t, IDCANCEL, "Cancel", 0);
    AddButton(t, ID_APPLY_NOW, "&Apply", WS_DISABLED);
    AddButton(t, IDHELP, "&Help", 0);
    }
  // The tab control: 28 dialog units high at first (MFC's OnInitDialog
  // shrinks a taller one before the pages are added)
  AfxDlgItem Tab;
  Tab.dwStyle = WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_GROUP | WS_CLIPSIBLINGS | TCS_MULTILINE;
  Tab.dwExStyle = 0;
  Tab.x = 4; Tab.y = 4; Tab.cx = (short)(iPageCx + 8); Tab.cy = 28;
  Tab.wID = AFX_IDC_TAB_CONTROL;
  Tab.strClass = WC_TABCONTROL;
  Tab.wTextOrdinal = 0;
  t.Items.push_back(Tab);
  InitCommonControls();
  HWND hSheet = AfxCreateDialog(lppsph->hInstance, t, lppsph->hwndParent, SheetDlgProc, (LPARAM)pSheet);
  if (!hSheet)
    {
    FreeSheet(pSheet);
    delete pSheet;
    return -1;
    }
  if (pSheet->fModeless) return (INT_PTR)hSheet;
  // Modal: the sheet's own loop
  ShowWindow(hSheet, SW_SHOW);
  AfxRunModalLoop(hSheet);
  INT_PTR iResult = pSheet->iResult;
  if (IsWindow(hSheet)) DestroyWindow(hSheet);
  FreeSheet(pSheet);
  delete pSheet;
  return iResult;
  }

//==================================================================================
// CPropertyPage
//==================================================================================

// MFC's AfxPropPageCallback: the page's CWnd is attached when comctl32 creates it
static UINT CALLBACK AfxPropPageCallback(HWND, UINT message, PROPSHEETPAGE *pPropPage)
  {
  switch (message)
    {
    case PSPCB_CREATE:
      {
      CPropertyPage *pPage = (CPropertyPage*)pPropPage->lParam;
      AfxHookWindowCreate(pPage);
      return TRUE;
      }
    case PSPCB_RELEASE:
      // Port: the hook of a page that was never created is cleared by AfxUnhookWindowCreate
      return 0;
    }
  return 0;
  }

BEGIN_MESSAGE_MAP(CPropertyPage, CDialog)
  ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

CPropertyPage::CPropertyPage()
  {
  CommonConstruct(NULL, 0);
  }

// 4.07 lib: 0x447511
CPropertyPage::CPropertyPage(UINT nIDTemplate, UINT nIDCaption)
  {
  ASSERT(nIDTemplate != 0);
  CommonConstruct(MAKEINTRESOURCE(nIDTemplate), nIDCaption);
  }

CPropertyPage::CPropertyPage(LPCTSTR lpszTemplateName, UINT nIDCaption)
  {
  CommonConstruct(lpszTemplateName, nIDCaption);
  }

void CPropertyPage::Construct(UINT nIDTemplate, UINT nIDCaption)
  {
  CommonConstruct(MAKEINTRESOURCE(nIDTemplate), nIDCaption);
  }

void CPropertyPage::Construct(LPCTSTR lpszTemplateName, UINT nIDCaption)
  {
  CommonConstruct(lpszTemplateName, nIDCaption);
  }

// 4.07 lib: 0x44757c
void CPropertyPage::CommonConstruct(LPCTSTR lpszTemplateName, UINT nIDCaption)
  {
  memset(&m_psp, 0, sizeof(m_psp));
  m_psp.dwSize = sizeof(m_psp);
  m_psp.dwFlags = PSP_USECALLBACK;
  if (lpszTemplateName != NULL) m_psp.hInstance = AfxGetResourceHandle();
  m_psp.pszTemplate = lpszTemplateName;
  m_psp.pfnDlgProc = AfxDlgProc;
  m_psp.lParam = (LPARAM)this;
  m_psp.pfnCallback = AfxPropPageCallback;
  if (nIDCaption != 0)
    {
    VERIFY(m_strCaption.LoadString(nIDCaption));
    m_psp.pszTitle = m_strCaption;
    m_psp.dwFlags |= PSP_USETITLE;
    }
  // Port: there is no help file viewer (AfxHelpEnabled is FALSE): no PSP_HASHELP
  if (IS_INTRESOURCE(lpszTemplateName)) m_nIDHelp = LOWORD((DWORD_PTR)lpszTemplateName);
  m_lpszTemplateName = m_psp.pszTemplate;
  m_bFirstSetActive = TRUE;
  }

// 4.07 lib: 0x447617
CPropertyPage::~CPropertyPage()
  {
  // MFC: Cleanup (OLE controls) and the page's changed template copy
  if (m_hDialogTemplate != NULL)
    {
    free((void*)m_hDialogTemplate);
    m_hDialogTemplate = NULL;
    }
  }

void CPropertyPage::CancelToClose()
  {
  ASSERT(::IsWindow(m_hWnd));
  ASSERT(GetParent() != NULL);
  GetParent()->SendMessage(PSM_CANCELTOCLOSE);
  }

void CPropertyPage::SetModified(BOOL bChanged)
  {
  if (m_hWnd == NULL) return;
  ASSERT(::IsWindow(m_hWnd));
  ASSERT(GetParent() != NULL);
  CWnd *pParentWnd = GetParent();
  if (bChanged) pParentWnd->SendMessage(PSM_CHANGED, (WPARAM)m_hWnd);
  else pParentWnd->SendMessage(PSM_UNCHANGED, (WPARAM)m_hWnd);
  }

LRESULT CPropertyPage::QuerySiblings(WPARAM wParam, LPARAM lParam)
  {
  ASSERT(::IsWindow(m_hWnd));
  ASSERT(GetParent() != NULL);
  CWnd *pParentWnd = GetParent();
  return pParentWnd->SendMessage(PSM_QUERYSIBLINGS, wParam, lParam);
  }

BOOL CPropertyPage::OnApply()
  {
  ASSERT_VALID(this);
  OnOK();
  return TRUE;
  }

void CPropertyPage::OnReset()
  {
  ASSERT_VALID(this);
  OnCancel();
  }

// 4.07 lib: 0x447854 (empty in the release build)
void CPropertyPage::OnOK()
  {
  ASSERT_VALID(this);
  }

void CPropertyPage::OnCancel()
  {
  ASSERT_VALID(this);
  }

BOOL CPropertyPage::OnSetActive()
  {
  ASSERT_VALID(this);
  if (m_bFirstSetActive) m_bFirstSetActive = FALSE;
  else UpdateData(FALSE);
  return TRUE;
  }

BOOL CPropertyPage::OnKillActive()
  {
  ASSERT_VALID(this);
  // Page specific validation
  if (!UpdateData())
    {
    TRACE0("UpdateData failed during page deactivation\n");
    return FALSE;
    }
  return TRUE;
  }

BOOL CPropertyPage::OnQueryCancel()
  {
  return TRUE; // ok to cancel
  }

LRESULT CPropertyPage::OnWizardBack()
  {
  return 0;
  }

LRESULT CPropertyPage::OnWizardNext()
  {
  return 0;
  }

BOOL CPropertyPage::OnWizardFinish()
  {
  return TRUE;
  }

BOOL CPropertyPage::PreTranslateMessage(MSG *pMsg)
  {
  VERIFY(!CWnd::PreTranslateMessage(pMsg));
  return FALSE; // handled by CPropertySheet::PreTranslateMessage
  }

BOOL CPropertyPage::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT *pResult)
  {
  ASSERT(pResult != NULL);
  NMHDR *pNMHDR = (NMHDR*)lParam;
  // The message map first
  if (CDialog::OnNotify(wParam, lParam, pResult)) return TRUE;
  // From the page itself or the sheet only
  if (pNMHDR->hwndFrom != m_hWnd && pNMHDR->hwndFrom != ::GetParent(m_hWnd)) return FALSE;
  switch (pNMHDR->code)
    {
    case PSN_SETACTIVE:
      *pResult = OnSetActive() ? 0 : -1;
      break;
    case PSN_KILLACTIVE:
      *pResult = !OnKillActive();
      break;
    case PSN_APPLY:
      *pResult = OnApply() ? PSNRET_NOERROR : PSNRET_INVALID_NOCHANGEPAGE;
      break;
    case PSN_RESET:
      OnReset();
      return TRUE;
    case PSN_QUERYCANCEL:
      *pResult = !OnQueryCancel();
      break;
    case PSN_WIZNEXT:
      *pResult = OnWizardNext();
      break;
    case PSN_WIZBACK:
      *pResult = OnWizardBack();
      break;
    case PSN_WIZFINISH:
      *pResult = !OnWizardFinish();
      break;
    case PSN_HELP:
      SendMessage(WM_COMMAND, ID_HELP);
      return TRUE;
    default:
      return FALSE; // not handled
    }
  return TRUE;
  }

void CPropertyPage::EndDialog(int nID)
  {
  // A page should not end the dialog; the sheet does it in its place
  CPropertySheet *pParent = (CPropertySheet*)GetParent();
  if (pParent != NULL && ::IsWindow(pParent->m_hWnd) && GetSheet(pParent->m_hWnd)) pParent->EndDialog(nID);
  }

BOOL CPropertyPage::IsButtonEnabled(int iButton)
  {
  HWND hWnd = ::GetDlgItem(::GetParent(m_hWnd), iButton);
  if (hWnd == NULL) return FALSE;
  return ::IsWindowEnabled(hWnd);
  }

HBRUSH CPropertyPage::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
  {
  LRESULT lResult;
  if (pWnd->SendChildNotifyLastMsg(&lResult)) return (HBRUSH)lResult;
  if (!GrayCtlColor(pDC->m_hDC, pWnd->GetSafeHwnd(), nCtlColor, GetSysColorBrush(COLOR_BTNFACE), GetSysColor(COLOR_BTNTEXT)))
    return (HBRUSH)Default();
  return GetSysColorBrush(COLOR_BTNFACE);
  }

//==================================================================================
// CPropertySheet
//==================================================================================

// MFC's AfxPropSheetCallback: the style of a sheet made by Create
static int CALLBACK AfxPropSheetCallback(HWND, UINT message, LPARAM lParam)
  {
  if (message == PSCB_PRECREATE)
    {
    LPDLGTEMPLATE lpTemplate = (LPDLGTEMPLATE)lParam;
    if (lpTemplate->style != PropStyle || lpTemplate->dwExtendedStyle != PropExStyle)
      {
      lpTemplate->style = PropStyle;
      lpTemplate->dwExtendedStyle = PropExStyle;
      }
    return TRUE;
    }
  return 0;
  }

BEGIN_MESSAGE_MAP(CPropertySheet, CWnd)
  ON_WM_CTLCOLOR()
  ON_WM_NCCREATE()
  ON_MESSAGE(WM_INITDIALOG, HandleInitDialog)
  ON_MESSAGE(WM_COMMANDHELP, OnCommandHelp)
  ON_WM_CLOSE()
  ON_WM_SYSCOMMAND()
  ON_MESSAGE(DM_SETDEFID, OnSetDefID)
END_MESSAGE_MAP()

CPropertySheet::CPropertySheet()
  {
  CommonConstruct(NULL, 0);
  }

CPropertySheet::CPropertySheet(UINT nIDCaption, CWnd *pParentWnd, UINT iSelectPage)
  {
  ASSERT(nIDCaption != 0);
  VERIFY(m_strCaption.LoadString(nIDCaption));
  CommonConstruct(pParentWnd, iSelectPage);
  }

// 4.07 lib: 0x447b64
CPropertySheet::CPropertySheet(LPCTSTR pszCaption, CWnd *pParentWnd, UINT iSelectPage)
  {
  ASSERT(pszCaption != NULL);
  m_strCaption = pszCaption;
  CommonConstruct(pParentWnd, iSelectPage);
  }

void CPropertySheet::Construct(UINT nIDCaption, CWnd *pParentWnd, UINT iSelectPage)
  {
  ASSERT(nIDCaption != 0);
  VERIFY(m_strCaption.LoadString(nIDCaption));
  CommonConstruct(pParentWnd, iSelectPage);
  }

void CPropertySheet::Construct(LPCTSTR pszCaption, CWnd *pParentWnd, UINT iSelectPage)
  {
  ASSERT(pszCaption != NULL);
  m_strCaption = pszCaption;
  CommonConstruct(pParentWnd, iSelectPage);
  }

// 4.07 lib: 0x447bc8
void CPropertySheet::CommonConstruct(CWnd *pParentWnd, UINT iSelectPage)
  {
  memset(&m_psh, 0, sizeof(m_psh));
  m_bModeless = FALSE;
  m_psh.pszCaption = m_strCaption;
  m_psh.dwSize = sizeof(m_psh);
  m_psh.dwFlags = PSH_PROPSHEETPAGE;
  m_psh.nStartPage = iSelectPage;
  m_bStacked = TRUE;
  // Port: no help viewer (AfxHelpEnabled is FALSE): no PSH_HASHELP
  m_pParentWnd = pParentWnd;
  }

// 4.07 lib: 0x447c20
CPropertySheet::~CPropertySheet()
  {
  delete [] (PROPSHEETPAGE*)m_psh.ppsp;
  }

// MFC's PreProcessPageTemplate (4.07: 0x4476cf): the page's template as
// PSP_DLGINDIRECT. Port: no font change (every page is "MS Sans Serif" 8).
static void PreProcessPageTemplate(PROPSHEETPAGE &psp, BOOL)
  {
  if (!(psp.dwFlags & PSP_DLGINDIRECT))
    {
    DWORD dwSize = 0;
    const BYTE *pData = AfxFindResourceData(psp.hInstance, psp.pszTemplate, RT_DIALOG, &dwSize);
    if (pData) TemplateSizes()[pData] = dwSize;
    psp.pResource = (LPCDLGTEMPLATE)pData;
    }
  psp.dwFlags |= PSP_DLGINDIRECT;
  }

// 4.07: 0x447f21
void CPropertySheet::BuildPropPageArray()
  {
  delete [] (PROPSHEETPAGE*)m_psh.ppsp;
  m_psh.ppsp = NULL;
  PROPSHEETPAGE *ppsp = new PROPSHEETPAGE[m_pages.GetSize()];
  m_psh.ppsp = ppsp;
  for (int i = 0; i < m_pages.GetSize(); i++)
    {
    CPropertyPage *pPage = GetPage(i);
    memcpy(&ppsp[i], &pPage->m_psp, sizeof(pPage->m_psp));
    PreProcessPageTemplate(ppsp[i], (m_psh.dwFlags & PSH_WIZARD) != 0);
    }
  m_psh.nPages = m_pages.GetSize();
  }

int CPropertySheet::GetPageCount() const
  {
  ASSERT_VALID(this);
  if (m_hWnd == NULL) return m_pages.GetSize();
  CTabCtrl *pTab = GetTabControl();
  ASSERT_VALID(pTab);
  return pTab->GetItemCount();
  }

// 4.07: 0x447f95
int CPropertySheet::GetActiveIndex() const
  {
  if (m_hWnd == NULL) return m_psh.nStartPage;
  CTabCtrl *pTabControl = GetTabControl();
  return pTabControl->GetCurSel();
  }

// 4.07: 0x447d5d
CPropertyPage *CPropertySheet::GetActivePage() const
  {
  ASSERT_VALID(this);
  CPropertyPage *pPage;
  if (m_hWnd != NULL)
    pPage = (CPropertyPage*)CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETCURRENTPAGEHWND, 0, 0));
  else
    pPage = GetPage(GetActiveIndex());
  return pPage;
  }

int CPropertySheet::GetPageIndex(CPropertyPage *pPage)
  {
  for (int i = 0; i < GetPageCount(); i++)
    if (GetPage(i) == pPage) return i;
  return -1; // pPage not found
  }

// 4.07 lib: 0x447fb7
BOOL CPropertySheet::SetActivePage(int nPage)
  {
  if (m_hWnd == NULL)
    {
    m_psh.nStartPage = nPage;
    return TRUE;
    }
  return (BOOL)SendMessage(PSM_SETCURSEL, nPage);
  }

BOOL CPropertySheet::SetActivePage(CPropertyPage *pPage)
  {
  ASSERT_VALID(this);
  ASSERT(pPage != NULL);
  int nPage = GetPageIndex(pPage);
  ASSERT(pPage >= 0);
  return SetActivePage(nPage);
  }

void CPropertySheet::SetTitle(LPCTSTR lpszText, UINT nStyle)
  {
  ASSERT((nStyle & ~PSH_PROPTITLE) == 0); // only PSH_PROPTITLE is valid
  ASSERT(lpszText != NULL);
  if (m_hWnd == NULL)
    {
    // set internal state
    m_strCaption = lpszText;
    m_psh.pszCaption = m_strCaption;
    m_psh.dwFlags &= ~PSH_PROPTITLE;
    m_psh.dwFlags |= nStyle;
    }
  else
    {
    // set external state
    SendMessage(PSM_SETTITLE, nStyle, (LPARAM)lpszText);
    }
  }

void CPropertySheet::SetFinishText(LPCTSTR lpszText)
  {
  ASSERT(::IsWindow(m_hWnd));
  SendMessage(PSM_SETFINISHTEXT, 0, (LPARAM)lpszText);
  }

void CPropertySheet::SetWizardButtons(DWORD dwFlags)
  {
  ASSERT(::IsWindow(m_hWnd));
  SendMessage(PSM_SETWIZBUTTONS, 0, dwFlags);
  }

// 4.07 lib: 0x447db0
int CPropertySheet::DoModal()
  {
  ASSERT_VALID(this);
  ASSERT(m_hWnd == NULL);
  // Register the common controls
  InitCommonControls();
  // Finish the PROPSHEETHEADER
  BuildPropPageArray();
  // Port: AfxGetApp()->EnableModeless(FALSE) (OLE servers) is left out
  // The parent window
  HWND hWndTop;
  CWnd *pParentWnd = CWnd::GetSafeOwner(m_pParentWnd, &hWndTop);
  HWND hWndParent = pParentWnd->GetSafeHwnd();
  m_psh.hwndParent = hWndParent;
  BOOL bEnableParent = FALSE;
  if (pParentWnd != NULL && pParentWnd->IsWindowEnabled())
    {
    pParentWnd->EnableWindow(FALSE);
    bEnableParent = TRUE;
    }
  HWND hWndCapture = ::GetCapture();
  if (hWndCapture != NULL) ::SendMessage(hWndCapture, WM_CANCELMODE, 0, 0);
  // The modal loop and the creation
  m_nFlags |= WF_CONTINUEMODAL;
  m_nModalResult = 0;
  AfxHookWindowCreate(this);
  m_psh.dwFlags |= PSH_MODELESS;
  m_nFlags |= WF_CONTINUEMODAL;
  HWND hWnd = (HWND)::PropertySheet(&m_psh);
  m_psh.dwFlags &= ~PSH_MODELESS;
  AfxUnhookWindowCreate();
  // Failed?
  if (hWnd == NULL || hWnd == (HWND)-1)
    {
    m_nFlags &= ~WF_CONTINUEMODAL;
    m_nModalResult = -1;
    }
  int nResult = m_nModalResult;
  if (m_nFlags & WF_CONTINUEMODAL)
    {
    // The modal loop
    DWORD dwFlags = MLF_SHOWONIDLE;
    if (GetStyle() & DS_NOIDLEMSG) dwFlags |= MLF_NOIDLEMSG;
    nResult = RunModalLoop(dwFlags);
    }
  // Hide the window before enabling the parent
  if (m_hWnd != NULL)
    SetWindowPos(NULL, 0, 0, 0, 0, SWP_HIDEWINDOW | SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE | SWP_NOZORDER);
  if (bEnableParent) ::EnableWindow(hWndParent, TRUE);
  if (pParentWnd != NULL && ::GetActiveWindow() == m_hWnd) ::SetActiveWindow(hWndParent);
  // Clean up
  DestroyWindow();
  if (hWndTop != NULL) ::EnableWindow(hWndTop, TRUE);
  return nResult;
  }

BOOL CPropertySheet::Create(CWnd *pParentWnd, DWORD dwStyle, DWORD dwExStyle)
  {
  if (dwStyle == (DWORD)-1)
    {
    PropStyle = DS_MODALFRAME | DS_3DLOOK | DS_CONTEXTHELP | DS_SETFONT | WS_POPUP | WS_VISIBLE | WS_CAPTION;
    if (!(m_psh.dwFlags & PSH_WIZARD)) PropStyle |= WS_SYSMENU;
    }
  else
    PropStyle = dwStyle;
  PropExStyle = dwExStyle;
  InitCommonControls();
  // Finish the PROPSHEETHEADER
  BuildPropPageArray();
  m_bModeless = TRUE;
  m_psh.dwFlags |= (PSH_MODELESS | PSH_USECALLBACK);
  m_psh.pfnCallback = AfxPropSheetCallback;
  m_psh.hwndParent = pParentWnd->GetSafeHwnd();
  // Hook the window creation
  AfxHookWindowCreate(this);
  HWND hWnd = (HWND)::PropertySheet(&m_psh);
  // Clean up on failure
  if (!AfxUnhookWindowCreate()) PostNcDestroy();
  if (hWnd == NULL || hWnd == (HWND)-1) return FALSE;
  ASSERT(hWnd == m_hWnd);
  return TRUE;
  }

// 4.07 lib: 0x447fdf
void CPropertySheet::AddPage(CPropertyPage *pPage)
  {
  ASSERT_VALID(this);
  ASSERT(pPage != NULL);
  // Add the page to the internal list
  m_pages.SetAtGrow(m_pages.GetSize(), pPage);
  // Add the page externally too if the sheet exists
  if (m_hWnd != NULL)
    {
    PROPSHEETPAGE psp;
    memcpy(&psp, &pPage->m_psp, sizeof(psp));
    PreProcessPageTemplate(psp, (m_psh.dwFlags & PSH_WIZARD) != 0);
    HPROPSHEETPAGE hPSP = CreatePropertySheetPage(&psp);
    if (hPSP == NULL) return; // MFC: AfxThrowMemoryException
    if (!SendMessage(PSM_ADDPAGE, 0, (LPARAM)hPSP))
      DestroyPropertySheetPage(hPSP);
    }
  }

void CPropertySheet::RemovePage(CPropertyPage *pPage)
  {
  ASSERT_VALID(this);
  ASSERT(pPage != NULL);
  int nPage = GetPageIndex(pPage);
  ASSERT(nPage >= 0);
  RemovePage(nPage);
  }

void CPropertySheet::RemovePage(int nPage)
  {
  ASSERT_VALID(this);
  // Remove the page externally
  if (m_hWnd != NULL) SendMessage(PSM_REMOVEPAGE, nPage);
  // Remove it from the internal list
  m_pages.RemoveAt(nPage);
  }

void CPropertySheet::EndDialog(int nEndID)
  {
  ASSERT_VALID(this);
  CWnd::EndModalLoop(nEndID);
  if (m_bModeless) DestroyWindow();
  else PostMessage(PSM_PRESSBUTTON, PSBTN_CANCEL);
  }

BOOL CPropertySheet::PressButton(int nButton)
  {
  ASSERT(::IsWindow(m_hWnd));
  return (BOOL)SendMessage(PSM_PRESSBUTTON, nButton);
  }

// 4.07: 0x447c77
BOOL CPropertySheet::PreTranslateMessage(MSG *pMsg)
  {
  ASSERT_VALID(this);
  // Tooltips and the like
  if (CWnd::PreTranslateMessage(pMsg)) return TRUE;
  // Ctrl+Tab, Shift+Ctrl+Tab, Ctrl+PageUp and Ctrl+PageDown go to the sheet
  if (pMsg->message == WM_KEYDOWN && GetAsyncKeyState(VK_CONTROL) < 0 &&
      (pMsg->wParam == VK_TAB || pMsg->wParam == VK_PRIOR || pMsg->wParam == VK_NEXT))
    {
    if (SendMessage(PSM_ISDIALOGMESSAGE, 0, (LPARAM)pMsg)) return TRUE;
    }
  // The rest with IsDialogMessage (CWnd::PreTranslateInput)
  if ((pMsg->message < WM_KEYFIRST || pMsg->message > WM_KEYLAST) &&
      (pMsg->message < WM_MOUSEFIRST || pMsg->message > WM_MOUSELAST))
    return FALSE;
  return IsDialogMessage(pMsg);
  }

// 4.07: 0x4482b2
BOOL CPropertySheet::OnCommand(WPARAM wParam, LPARAM lParam)
  {
  // The message map first
  if (CWnd::OnCommand(wParam, lParam)) return TRUE;
  UINT nID = LOWORD(wParam);
  HWND hWndCtrl = (HWND)lParam;
  int nCode = HIWORD(wParam);
  // m_nModalResult is the id of the last push button clicked
  if (hWndCtrl != NULL && nCode == BN_CLICKED)
    {
    if (::SendMessage(hWndCtrl, WM_GETDLGCODE, 0, 0) & (DLGC_BUTTON | DLGC_DEFPUSHBUTTON))
      {
      LONG lStyle = ::GetWindowLong(hWndCtrl, GWL_STYLE) & 0x0F;
      if (lStyle == BS_PUSHBUTTON || lStyle == BS_DEFPUSHBUTTON || lStyle == BS_USERBUTTON || lStyle == BS_OWNERDRAW)
        m_nModalResult = nID;
      }
    }
  return FALSE;
  }

// 4.07 lib: 0x4480a2
BOOL CPropertySheet::OnInitDialog()
  {
  // Not a wizard: the tab control is at most 32 dialog units high before
  // the pages come in (MFC 4.2's layout fix for comctl32's template)
  if (!(m_psh.dwFlags & PSH_WIZARD))
    {
    HWND hWnd = ::GetDlgItem(m_hWnd, AFX_IDC_TAB_CONTROL);
    CRect rectOld;
    ::GetWindowRect(hWnd, &rectOld);
    ScreenToClient(rectOld);
    CRect rectNew(0, 0, 0, 32);
    ::MapDialogRect(m_hWnd, &rectNew);
    if (rectNew.bottom < rectOld.bottom)
      {
      // Move the tab control and the buttons
      int cyDiff = rectOld.Height() - rectNew.bottom;
      ::SetWindowPos(hWnd, NULL, 0, 0, rectOld.Width(), rectNew.bottom, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
      for (int i = 0; i < (int)(sizeof(StandardButtons) / sizeof(StandardButtons[0])); i++)
        {
        hWnd = ::GetDlgItem(m_hWnd, StandardButtons[i]);
        if (hWnd != NULL)
          {
          ::GetWindowRect(hWnd, &rectOld);
          ScreenToClient(&rectOld);
          ::SetWindowPos(hWnd, NULL, rectOld.left, rectOld.top - cyDiff, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
          }
        }
      // And the sheet itself
      GetWindowRect(&rectOld);
      SetWindowPos(NULL, 0, 0, rectOld.Width(), rectOld.Height() - cyDiff, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
      }
    }
  BOOL bResult = (BOOL)Default();
  // Scrolling tabs unless stacked tabs are wanted
  if (!m_bStacked)
    {
    HWND hWndTab = (HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0);
    if (hWndTab != NULL) ::SetWindowLong(hWndTab, GWL_STYLE, ::GetWindowLong(hWndTab, GWL_STYLE) & ~TCS_MULTILINE);
    }
  // A modeless sheet has no buttons (the area below the tab is cut off)
  if (m_bModeless && !(m_psh.dwFlags & PSH_WIZARD))
    {
    CRect rectWnd;
    GetWindowRect(rectWnd);
    CRect rectButton;
    HWND hWnd = ::GetDlgItem(m_hWnd, IDOK);
    ::GetWindowRect(hWnd, rectButton);
    SetWindowPos(NULL, 0, 0, rectWnd.Width(), rectButton.top - rectWnd.top, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    for (int i = 0; i < (int)(sizeof(StandardButtons) / sizeof(StandardButtons[0])); i++)
      {
      hWnd = ::GetDlgItem(m_hWnd, StandardButtons[i]);
      if (hWnd != NULL)
        {
        ::ShowWindow(hWnd, SW_HIDE);
        ::EnableWindow(hWnd, FALSE);
        }
      }
    }
  // Centre the sheet on its parent
  if (!(GetStyle() & WS_CHILD)) CenterWindow();
  return bResult;
  }

BOOL CPropertySheet::ContinueModal()
  {
  // CWnd::EndModalLoop can end it
  if (!CWnd::ContinueModal()) return FALSE;
  // The sheet is done when it has no current page
  ASSERT(::IsWindow(m_hWnd));
  BOOL bResult = SendMessage(PSM_GETCURRENTPAGEHWND) != 0;
  return bResult;
  }

// 4.07: 0x447cd8
BOOL CPropertySheet::OnCmdMsg(UINT nID, int nCode, void *pExtra, AFX_CMDHANDLERINFO *pHandlerInfo)
  {
  ASSERT_VALID(this);
  // The sheet's own map
  if (CWnd::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo)) return TRUE;
  if ((nCode != CN_COMMAND && nCode != CN_UPDATE_COMMAND_UI) || !(nID & 0x8000) || nID >= 0xf000)
    return FALSE;
  // The parent and the thread get the last chance
  CWnd *pOwner = GetParent();
  if (pOwner != NULL && pOwner->OnCmdMsg(nID, nCode, pExtra, pHandlerInfo)) return TRUE;
  CWinThread *pThread = AfxGetThread();
  if (pThread != NULL && pThread->OnCmdMsg(nID, nCode, pExtra, pHandlerInfo)) return TRUE;
  return FALSE;
  }

BOOL CPropertySheet::OnNcCreate(LPCREATESTRUCT)
  {
  // MFC does not support the caption's help button: it is turned off here
  ModifyStyleEx(WS_EX_CONTEXTHELP, 0);
  return (BOOL)Default();
  }

LRESULT CPropertySheet::HandleInitDialog(WPARAM, LPARAM)
  {
  LRESULT lResult = OnInitDialog();
  return lResult;
  }

HBRUSH CPropertySheet::OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor)
  {
  LRESULT lResult;
  if (pWnd->SendChildNotifyLastMsg(&lResult)) return (HBRUSH)lResult;
  if (!GrayCtlColor(pDC->m_hDC, pWnd->GetSafeHwnd(), nCtlColor, GetSysColorBrush(COLOR_BTNFACE), GetSysColor(COLOR_BTNTEXT)))
    return (HBRUSH)Default();
  return GetSysColorBrush(COLOR_BTNFACE);
  }

LRESULT CPropertySheet::OnCommandHelp(WPARAM wParam, LPARAM lParam)
  {
  ASSERT_VALID(this);
  CPropertyPage *pPage = GetActivePage();
  if (!pPage) return 0;
  return AfxCallWndProc(pPage, pPage->m_hWnd, WM_COMMANDHELP, wParam, lParam);
  }

void CPropertySheet::OnClose()
  {
  m_nModalResult = IDCANCEL;
  if (m_bModeless) DestroyWindow();
  else Default();
  }

void CPropertySheet::OnSysCommand(UINT nID, LPARAM)
  {
  m_nModalResult = IDCANCEL;
  switch (nID & 0xFFF0)
    {
    case SC_CLOSE:
      if (m_bModeless)
        {
        SendMessage(WM_CLOSE);
        return;
        }
    }
  Default();
  }

LRESULT CPropertySheet::OnSetDefID(WPARAM wParam, LPARAM)
  {
  // A wizard's default button may be hidden or disabled: then take a visible one
  HWND hWnd;
  if ((m_psh.dwFlags & PSH_WIZARD) &&
      ((hWnd = ::GetDlgItem(m_hWnd, (int)wParam)) == NULL || !(::GetWindowLong(hWnd, GWL_STYLE) & WS_VISIBLE) || !::IsWindowEnabled(hWnd)))
    {
    static const int WizardButtons[] = { IDC_SHEET_NEXT, IDC_SHEET_FINISH, IDC_SHEET_BACK, IDCANCEL };
    for (int id : WizardButtons)
      {
      hWnd = ::GetDlgItem(m_hWnd, id);
      if (hWnd && (::GetWindowLong(hWnd, GWL_STYLE) & WS_VISIBLE) && ::IsWindowEnabled(hWnd))
        {
        // Default() passes the message on with the changed id
        AfxGetCurrentMsg()->wParam = id;
        break;
        }
      }
    }
  return Default();
  }
