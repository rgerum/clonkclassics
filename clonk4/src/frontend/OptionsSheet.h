/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The Options property sheet (menu 32775 "Options...")

   4.07: created on the stack by CMainDlg::OnOptions (0x40e909) with the
   caption LoadString(57451 "Options"), the main dialog as parent and page
   0. The caller sets PSH_NOAPPLYNOW in m_psh.dwFlags before DoModal; after
   it, it restarts the frontend music and, in round-options mode, reloads
   the option pages. GetRuntimeClass gives "CPropertySheet" (no
   DECLARE_DYNAMIC of its own). Inline MFC members emitted in the app for
   this sheet and CPlayerSheet: CPropertySheet::GetTabControl 0x4131d8
   (PSM_GETTABCONTROL) and CTabCtrl::SetImageList 0x4131f1
   (TCM_SETIMAGELIST). */

#pragma once

#include "stdafx.h"
#include "OptionsPages.h"

// 4.07: vtable 0x4586e0, sizeof 0xe9c
class COptionsSheet : public CPropertySheet
  {
  public:
    // 4.07: 0x412ea9 CPropertySheet(pszCaption, pParentWnd, iSelectPage);
    // AddPage for the six pages in member order; the tab icons from bitmap
    // 0x70 (112), 16 px, mask RGB(255,0,255)
    COptionsSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
    virtual ~COptionsSheet(); // 4.07: 0x413038 (scalar deleting 0x412fb4)

  public:
    CGraphicsPage m_pageGraphics; // +0x088 IDD 139
    CSoundPage m_pageSound;       // +0x140 IDD 143
    CKeyboardPage m_pageKeyboard; // +0x2dc IDD 140
    CGamePadPage m_pageGamePad;   // +0x868 IDD 142
    CProgramPage m_pageProgram;   // +0xb70 IDD 138
    CModePage m_pageMode;         // +0xe00 IDD 141
    CImageList m_imlTabs;         // +0xe94 tab icons i = page i

    //{{AFX_VIRTUAL(COptionsSheet)
  public:
    // 4.07: 0x4130d9 (slot 50) CPropertySheet::OnInitDialog;
    // ModifyStyleEx(0, WS_EX_CONTEXTHELP); if app+0x424 > 400, the tab
    // control gets m_imlTabs and image i on tab i (TCM_SETITEM, TCIF_IMAGE)
    // for the six tabs; SetActivePage(0)
    virtual BOOL OnInitDialog();
    //}}AFX_VIRTUAL

  protected:
    //{{AFX_MSG(COptionsSheet)
    // 4.07: 0x4131ba WM_HELP: AfxGetApp()->WinHelp(pHelpInfo->iCtrlId,
    // HELP_CONTEXTPOPUP); returns TRUE
    afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4586a8 (base CPropertySheet 0x45bf30), GetMessageMap 0x4130d3
  };
