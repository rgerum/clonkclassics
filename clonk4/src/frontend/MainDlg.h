/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The main window (dialog 136 "Clonk 4", menu 156): one tab control with
   three modes. 0: the player roster (CPlayerRosterPage); 1: round selection
   (CRoundSelectPage); 2: round options (the seven option pages, created
   modeless on the tab control). It starts the engine (OnStart), evaluates
   rounds and plays the frontend music. See CLASSES.md "CMainDlg".

   4.07: CClonkApp::InitInstance runs it modally as a stack object
   (m_pMainWnd = &dlg). The option pages are members, constructed in this
   order by the constructor. */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "Dib.h"
#include "Sound.h"
#include "SkinControls.h"
#include "PlayerRosterPage.h"
#include "RoundSelectPage.h"
#include "GameRulesPage.h"
#include "EquipmentPage.h"
#include "LandscapePage.h"
#include "WeatherPage.h"
#include "EnvironmentPage.h"
#include "DisastersPage.h"
#include "ProPage.h"

class CClonkApp;

// CMainDlg::m_nMode
const int MainDlg_PlayerRoster   = 0,
          MainDlg_RoundSelection = 1,
          MainDlg_RoundOptions   = 2;

// 4.07: sizeof 0x35f0, vtable 0x457d78
class CMainDlg : public CDialog
  {
  public:
    // Loads the background (bitmap 0x67) and the tab icons (bitmap 0x70, 16 px, magenta)
    CMainDlg(CWnd *pParent=NULL); // 4.07: 0x40db80
    virtual ~CMainDlg(); // 4.07: 0x40dd25 (scalar deleting 0x40dd09)

  public:
    //{{AFX_DATA(CMainDlg)
    enum { IDD = IDD_MAIN };
    CTransparentButton m_chkRecord;  // +0x5c 1198 "+Record" (shown from registration level 4)
    CMainTabCtrl m_ctlMainTab;       // +0x98 1201 "MainTab"
    CBitmapButtonEx m_btnSave;       // +0xd8 1199 "S&ave..."
    CBitmapButtonEx m_btnStart;      // +0x118 1200 "&Start"
    CBitmapButtonEx m_btnPrevious;   // +0x158 1196 "<- Previous"
    CBitmapButtonEx m_btnNext;       // +0x198 1197 "Next ->"
    //}}AFX_DATA
    int m_nMode;                     // +0x1d8 MainDlg_*
    int m_iUnknown0x1dc;             // +0x1dc 4.07?: never read or written
    CPlayerRosterPage m_pagePlayerRoster;   // +0x1e0 (0x1f8) IDD 144
    CRoundSelectPage m_pageRoundSelect;     // +0x3d8 (0x284) IDD 151; its +0x5c (dlg+0x434) is the selected round
    CGameRulesPage m_pageGameRules;         // +0x65c (0x758) IDD 130
    CEquipmentPage m_pageEquipment;         // +0xdb4 (0x9f0) IDD 129
    CLandscapePage m_pageLandscape;         // +0x17a4 (0xdd0) IDD 131
    CWeatherPage m_pageWeather;             // +0x2574 (0x610) IDD 132
    CEnvironmentPage m_pageEnvironment;     // +0x2b84 (0x524) IDD 128
    CDisastersPage m_pageDisasters;         // +0x30a8 (0x358) IDD 127
    CProPage m_pagePro;                     // +0x3400 (0x1c8) IDD 158
    CClonkApp *m_pApp;               // +0x35c4
    CDib m_dibBackground;            // +0x35c8 bitmap 0x67
    CImageList m_imlTabs;            // +0x35d8 tab icons (bitmap 0x70)
    int m_iOptionTab;                // +0x35e0 last option tab (TCM_SETCURSEL on return)
    CDialog *m_pCurPage;             // +0x35e4 page shown now
    CMidiMusic m_Music;              // +0x35e8 frontend music (Frontend.mid)

  public:
    // Mode 0: single tab "Players", page 144, "&Quit"/"Round &Selection ->", caption "Player roster"
    void ShowPlayerRoster(); // 4.07: 0x40e214
    // Mode 1: tab "Rounds", page 151; Next enabled if the round allows options,
    // is the user's own, or the level is above 3; Start shown
    void ShowRoundSelection(); // 4.07: 0x40e33b
    // Mode 2: PrepareEditRound, tabs Game/Landscape/Equipment/Animals|Environment/
    // Weather/Disasters/[Pro], creates the pages and calls their LoadScenario
    void ShowRoundOptions(); // 4.07: 0x40e4c6
    // Modeless Create of pPage (nIDTemplate) on the tab control, fitted to the
    // TCM_ADJUSTRECT client rect; sets m_pCurPage
    void ShowPage(CDialog *pPage, UINT nIDTemplate, bool bShow); // 4.07: 0x40e859
    void HidePage(); // 4.07: 0x40e8ec (hides m_pCurPage, sets it to NULL)
    // Reads LogPath+"Clonk4.log" into CErrorDlg; 57410 if there is no log
    void ShowErrorLog(); // 4.07: 0x40f240
    // ShowRoundEvaluation; per participant: promotion check (C4PlayerInfoCore
    // 0x41d850), CRankNameDlg for unnamed ranks, CPromotionDlg (57458), CPlayerInfo::Save
    void EvaluateRound(); // 4.07: 0x40f310
    // Reloads the participating players, CRoundEvaluationDlg with up to 4 players
    void ShowRoundEvaluation(); // 4.07: 0x40f5de
    // Invalidates the tab header rows and the two side strips
    void InvalidateTabArea(bool bErase); // 4.07: 0x40f7e6
    // Pages -> theApp.m_EditRound; writes C4Scenario.c4b into TempPath+"~EditRound.tmp"
    // (drops Title.txt/Desc/Title.bmp if the maker differs), SetMaker
    void SaveEditRound(); // 4.07: 0x40fd88
    // "Clonk 4 - "+strSubtitle, + DescrambleResString(57493, "**#12 ))") when unregistered
    void SetCaption(CString strSubtitle); // 4.07: 0x4102a0

  public:
    //{{AFX_VIRTUAL(CMainDlg)
  protected:
    virtual void DoDataExchange(CDataExchange *pDX); // 4.07: 0x40de71 (DDX_Control only)
    // Empty: Enter does not close the dialog. 4.07: the same COMDAT-folded
    // 'ret' is the OnOK/OnCancel of the round option pages and of CIntroDlg.
    virtual void OnOK(); // 4.07: 0x40c2cc
    //}}AFX_VIRTUAL

  public:
    //{{AFX_MSG(CMainDlg)
    // Fonts, CenterWindow, icon 0x9b, hides +Record below level 4, deletes the
    // Developer menu below 3, opens and plays the music, ShowPlayerRoster
    virtual BOOL OnInitDialog(); // 4.07: 0x40deed
    // TCN_SELCHANGE 1201 in mode 2: the tab's lParam selects the page
    afx_msg void OnMainTabSelChange(NMHDR *pNMHDR, LRESULT *pResult); // 4.07: 0x40e0d6
    // BN_CLICKED 1196: roster -> DestroyWindow (Quit), selection -> roster, options -> selection
    afx_msg void OnPrevious(); // 4.07: 0x40e1da
    afx_msg void OnNext(); // 4.07: 0x40e1fb (BN_CLICKED 1197)
    // Menu 32775: COptionsSheet (PSH_NOAPPLYNOW), restarts the music, reloads
    // the option pages (UpdateComplexity) in mode 2
    afx_msg void OnOptions(); // 4.07: 0x40e909
    // BN_CLICKED 1200: registration/extension/mission checks, record file,
    // command line, player count checks, runs the engine and waits
    afx_msg void OnStart(); // 4.07: 0x40e9df
    afx_msg BOOL OnEraseBkgnd(CDC *pDC); // 4.07: 0x40f7b3 (CDib::Tile of m_dibBackground)
    afx_msg BOOL OnHelpInfo(HELPINFO *pHelpInfo); // 4.07: 0x40f7c9 (WinHelp(iCtrlId, HELP_CONTEXTPOPUP))
    afx_msg void OnPaletteChanged(CWnd *pFocusWnd); // 4.07: 0x40f8c1 (OnQueryNewPalette unless pFocusWnd == this)
    afx_msg BOOL OnQueryNewPalette(); // 4.07: 0x40f8cf (InvalidateRect, TRUE)
    // ON_MESSAGE(MM_MCINOTIFY): on MCI_NOTIFY_SUCCESSFUL rewind and play again
    afx_msg LRESULT OnMciNotify(WPARAM wParam, LPARAM lParam); // 4.07: 0x40f8e0
    // BN_CLICKED 1199: needs registration (57442) and a writable dir (57502),
    // save dialog (57433 outside RoundPath), SaveEditRound, copy, LoadRounds
    afx_msg void OnSave(); // 4.07: 0x40f905
    // Menu 32776: CRegistrationDlg; "4472982458" shows a descrambled master-code text
    afx_msg void OnRegister(); // 4.07: 0x40ffc2
    // Menu 32774: OpenFileDialog "Clonk.dat" (57387), Clonk 3 import (0x4213d0), 57416 on error
    afx_msg void OnImportClonk3Players(); // 4.07: 0x4101c9
    // Command 32777 (no menu item): needs registration (57440); CExtensionRegDlg; appends to AddOnRegCodes
    afx_msg void OnRegisterExtension(); // 4.07: 0x41039a
    // Menu 32773 Group File Editor, 32780 Test, 32785 MuesliScrambler, 32786
    // Object Manager. 4.07: an empty 'ret', COMDAT-folded, also called as a
    // no-op from load error paths (removed log calls)
    afx_msg void OnDeveloperCommand(); // 4.07: 0x41051f
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x457ba8 (base CDialog 0x45a2a8), GetMessageMap 0x40dee7
  };
