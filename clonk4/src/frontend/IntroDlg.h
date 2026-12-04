/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The intro screen (dialog 134, bitmap 0x7b stretched over it): Welcome
   (help), Melee demo, Settle demo and Start game. With ShowDlgs\SplashDlg
   the same dialog is created modeless without buttons as the splash screen
   while InitInstance loads. */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "Dib.h"
#include "SkinControls.h"

class CClonkApp;

// 4.07: sizeof 0x170, vtable 0x4578c8. Stack object in InitInstance.
class CIntroDlg : public CDialog
  {
  public:
    CIntroDlg(CWnd *pParent=NULL); // 4.07: 0x40ce8a (loads bitmap 0x7b)
    virtual ~CIntroDlg(); // 4.07: 0x40367f (scalar deleting 0x40cf25)
  public:
    //{{AFX_DATA(CIntroDlg)
    enum { IDD = IDD_INTRO };
    CBitmapButtonEx m_btnWelcome;    // +0x5c 1162
    CBitmapButtonEx m_btnStartGame;  // +0x9c 1161
    CBitmapButtonEx m_btnSettleDemo; // +0xdc 1160
    CBitmapButtonEx m_btnMeleeDemo;  // +0x11c 1159
    //}}AFX_DATA
    CClonkApp *m_pApp; // +0x15c
    CDib m_dibIntro;   // +0x160 bitmap 0x7b
  public:
    // Modeless Create(IDD_INTRO), hides the four buttons, shows it during loading
    void CreateSplash(); // 4.07: 0x40d126
  protected:
    // CreateProcess 'Clonk.c4x /replay "<file>"' with the dialog hidden, waits for it
    void PlayDemo(CString strFilename); // 4.07: 0x40d22b
  protected:
    //{{AFX_VIRTUAL(CIntroDlg)
    virtual void DoDataExchange(CDataExchange *pDX); // 4.07: 0x40cf41
    virtual void OnOK(); // 4.07: 0x40c2cc (empty, shared with CMainDlg::OnOK)
    //}}AFX_VIRTUAL
    //{{AFX_MSG(CIntroDlg)
    virtual BOOL OnInitDialog(); // 4.07: 0x40cf99 (icon 0x9b, theApp font on the buttons)
    afx_msg void OnStartGame();  // 4.07: 0x40d179 (BN_CLICKED 1161: OnCancel())
    afx_msg void OnWelcome();    // 4.07: 0x40d181 (BN_CLICKED 1162: WinHelp("Welcome" 57393, HELP_KEY))
    afx_msg void OnMeleeDemo();  // 4.07: 0x40d1d1 (BN_CLICKED 1159: PlayDemo(RoundPath+"demos.c4f\melee.c4s"))
    afx_msg void OnSettleDemo(); // 4.07: 0x40d1fe (BN_CLICKED 1160: PlayDemo(RoundPath+"demos.c4f\settle.c4s"))
    afx_msg BOOL OnEraseBkgnd(CDC *pDC); // 4.07: 0x40d458 (CDib::StretchToWindow)
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x457830, GetMessageMap 0x40cf93
  };
