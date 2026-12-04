/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The Options property sheet (menu 32775 "Options...") */

#include "stdafx.h"
#include "OptionsSheet.h"
#include "ClonkApp.h"

// 4.07: 0x412ea9
COptionsSheet::COptionsSheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
  : CPropertySheet(pszCaption, pParentWnd, iSelectPage)
  {
  AddPage(&m_pageGraphics);
  AddPage(&m_pageSound);
  AddPage(&m_pageKeyboard);
  AddPage(&m_pageGamePad);
  AddPage(&m_pageProgram);
  AddPage(&m_pageMode);
  m_imlTabs.Create(MAKEINTRESOURCE(IDB_TABICONS), 16, 0, RGB(255,0,255));
  }

// 4.07: 0x413038
COptionsSheet::~COptionsSheet()
  {
  }

BEGIN_MESSAGE_MAP(COptionsSheet, CPropertySheet)
  //{{AFX_MSG_MAP(COptionsSheet)
  ON_WM_HELPINFO()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x4130d9
BOOL COptionsSheet::OnInitDialog()
  {
  CPropertySheet::OnInitDialog();
  // The "?" caption button
  ModifyStyleEx(0, WS_EX_CONTEXTHELP);
  // Tab icons (with comctl32 4.71 or newer)
  if (((CClonkApp*)AfxGetApp())->m_iComCtlVersion > 400)
    {
    CTabCtrl *pTab = GetTabControl();
    pTab->SetImageList(&m_imlTabs);
    TCITEM tcItem;
    tcItem.mask = TCIF_IMAGE;
    tcItem.iImage = 2; ::SendMessage(pTab->m_hWnd, TCM_SETITEM, 0, (LPARAM)&tcItem);
    tcItem.iImage = 5; ::SendMessage(pTab->m_hWnd, TCM_SETITEM, 1, (LPARAM)&tcItem);
    tcItem.iImage = 10; ::SendMessage(pTab->m_hWnd, TCM_SETITEM, 2, (LPARAM)&tcItem);
    tcItem.iImage = 12; ::SendMessage(pTab->m_hWnd, TCM_SETITEM, 3, (LPARAM)&tcItem);
    tcItem.iImage = 6; ::SendMessage(pTab->m_hWnd, TCM_SETITEM, 4, (LPARAM)&tcItem);
    tcItem.iImage = 11; ::SendMessage(pTab->m_hWnd, TCM_SETITEM, 5, (LPARAM)&tcItem);
    }
  SetActivePage(0);
  return TRUE;
  }

// 4.07: 0x4131ba
BOOL COptionsSheet::OnHelpInfo(HELPINFO* pHelpInfo)
  {
  AfxGetApp()->WinHelp(pHelpInfo->iCtrlId, HELP_CONTEXTPOPUP);
  return TRUE;
  }
