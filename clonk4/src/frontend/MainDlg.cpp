/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The main window (dialog 136): one tab control with three modes (player
   roster, round selection, round options), the engine start with the round
   evaluation afterwards, saving modified rounds, registration and the
   frontend music. */

#include "stdafx.h"
#include "MainDlg.h"
#include "ClonkApp.h"
#include "FrontendUtil.h"
#include "FrontendEngine.h"
#include "FrontendGroup.h"
#include "ErrorDlg.h"
#include "RankNameDlg.h"
#include "PromotionDlg.h"
#include "RoundEvaluationDlg.h"
#include "OptionsSheet.h"
#include "RegistrationDlg.h"

#include <StdFile.h>
#include <C4Config.h> // CalcRegistrationCode

// 4.07: 0x40db80
CMainDlg::CMainDlg(CWnd *pParent)
  : CDialog(CMainDlg::IDD, pParent)
  {
  m_pApp=(CClonkApp*)AfxGetApp();
  m_iOptionTab=0;
  m_pCurPage=NULL;
  m_imlTabs.Create(MAKEINTRESOURCE(0x70),16,0,0xff00ff);
  m_dibBackground.LoadResource(0x67);
  }

// 4.07: 0x40dd25
CMainDlg::~CMainDlg()
  {
  StopMidi();
  m_dibBackground.Clear();
  }

// 4.07: 0x40de71
void CMainDlg::DoDataExchange(CDataExchange *pDX)
  {
  //{{AFX_DATA_MAP(CMainDlg)
  DDX_Control(pDX, IDC_MAIN_RECORD, m_chkRecord);
  DDX_Control(pDX, IDC_MAIN_TAB, m_ctlMainTab);
  DDX_Control(pDX, IDC_MAIN_SAVE, m_btnSave);
  DDX_Control(pDX, IDC_MAIN_START, m_btnStart);
  DDX_Control(pDX, IDC_MAIN_PREVIOUS, m_btnPrevious);
  DDX_Control(pDX, IDC_MAIN_NEXT, m_btnNext);
  //}}AFX_DATA_MAP
  }

// 4.07: 0x457ba8 (base CDialog 0x45a2a8)
BEGIN_MESSAGE_MAP(CMainDlg, CDialog)
  //{{AFX_MSG_MAP(CMainDlg)
  ON_WM_ERASEBKGND()
  ON_WM_HELPINFO()
  ON_NOTIFY(TCN_SELCHANGE, IDC_MAIN_TAB, OnMainTabSelChange)
  ON_BN_CLICKED(IDC_MAIN_PREVIOUS, OnPrevious)
  ON_BN_CLICKED(IDC_MAIN_NEXT, OnNext)
  ON_COMMAND(32775, OnOptions)
  ON_COMMAND(32774, OnImportClonk3Players)
  ON_BN_CLICKED(IDC_MAIN_START, OnStart)
  ON_BN_CLICKED(IDC_MAIN_SAVE, OnSave)
  ON_WM_PALETTECHANGED()
  ON_WM_QUERYNEWPALETTE()
  ON_MESSAGE(MM_MCINOTIFY, OnMciNotify)
  ON_COMMAND(32773, OnDeveloperCommand)
  ON_COMMAND(32776, OnRegister)
  ON_COMMAND(32780, OnDeveloperCommand)
  ON_COMMAND(32777, OnRegisterExtension)
  ON_COMMAND(32785, OnDeveloperCommand)
  ON_COMMAND(32786, OnDeveloperCommand)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x40deed
BOOL CMainDlg::OnInitDialog()
  {
  CDialog::OnInitDialog();
  // Fonts
  m_ctlMainTab.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnPrevious.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnNext.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnSave.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnStart.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_chkRecord.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  CenterWindow();
  // Icon
  SetIcon(LoadIcon(AfxGetResourceHandle(),MAKEINTRESOURCE(0x9b)),TRUE);
  SetIcon(LoadIcon(AfxGetResourceHandle(),MAKEINTRESOURCE(0x9b)),FALSE);
  // Recording only from level 4, the Developer menu only from level 3
  if (m_pApp->m_iRegistered<4)
    m_chkRecord.ShowWindow(SW_HIDE);
  if (m_pApp->m_iRegistered<3)
    GetMenu()->DeleteMenu(1,MF_BYPOSITION);
  // Music: Frontend.mid from Music.c4g
  m_Music.Open(m_pApp->m_strExePath+LoadResString(0xe064),LoadResString(0xe038));
  m_Music.Play(true);
  ShowPlayerRoster();
  return TRUE;
  }

// 4.07: 0x40c2cc (the empty function shared with CIntroDlg and the option pages)
void CMainDlg::OnOK()
  {
  }

// 4.07: 0x40e0d6
void CMainDlg::OnMainTabSelChange(NMHDR *pNMHDR, LRESULT *pResult)
  {
  if (m_nMode==MainDlg_RoundOptions)
    {
    HidePage();
    int iTab=m_ctlMainTab.GetCurSel();
    TC_ITEM tci;
    tci.mask=TCIF_PARAM;
    m_ctlMainTab.GetItem(iTab,&tci);
    switch (tci.lParam)
      {
      case 0: ShowPage(&m_pageGameRules,IDD_GAMERULES,true); break;
      case 1: ShowPage(&m_pageEquipment,IDD_EQUIPMENT,true); break;
      case 2: ShowPage(&m_pageLandscape,IDD_LANDSCAPE,true); break;
      case 3: ShowPage(&m_pageWeather,IDD_WEATHER,true); break;
      case 4: ShowPage(&m_pageEnvironment,IDD_ENVIRONMENT,true); break;
      case 5: ShowPage(&m_pageDisasters,IDD_DISASTERS,true); break;
      case 6: ShowPage(&m_pagePro,IDD_PRO,true); break;
      default:
        {
        // 4.07: a message box was removed here; only its text is left
        CString strMessage("Diese Editpage");
        break;
        }
      }
    m_iOptionTab=iTab;
    InvalidateTabArea(true);
    }
  *pResult=0;
  }

// 4.07: 0x40e1da
void CMainDlg::OnPrevious()
  {
  switch (m_nMode)
    {
    case MainDlg_PlayerRoster: DestroyWindow(); break; // "&Quit"
    case MainDlg_RoundSelection: ShowPlayerRoster(); break;
    case MainDlg_RoundOptions: ShowRoundSelection(); break;
    }
  }

// 4.07: 0x40e1fb
void CMainDlg::OnNext()
  {
  switch (m_nMode)
    {
    case MainDlg_PlayerRoster: ShowRoundSelection(); break;
    case MainDlg_RoundSelection: ShowRoundOptions(); break;
    }
  }

// 4.07: 0x40e214
void CMainDlg::ShowPlayerRoster()
  {
  HidePage();
  m_ctlMainTab.DeleteAllItems();
  TC_ITEM tci;
  tci.mask=TCIF_TEXT;
  tci.pszText=LoadResStringStatic(0xe06e);
  m_ctlMainTab.InsertItem(0,&tci);
  m_nMode=MainDlg_PlayerRoster;
  ShowPage(&m_pagePlayerRoster,IDD_PLAYERROSTER,true);
  m_btnPrevious.SetWindowText(LoadResString(0xe073));
  m_btnNext.SetWindowText(LoadResString(0xe030));
  m_btnNext.EnableWindow(TRUE);
  m_btnNext.ShowWindow(SW_SHOW);
  m_btnSave.ShowWindow(SW_HIDE);
  m_btnStart.ShowWindow(SW_HIDE);
  SetCaption(LoadResString(0xe06f));
  InvalidateTabArea(false);
  }

// 4.07: 0x40e33b
void CMainDlg::ShowRoundSelection()
  {
  HidePage();
  m_ctlMainTab.DeleteAllItems();
  TC_ITEM tci;
  tci.mask=TCIF_TEXT;
  tci.pszText=LoadResStringStatic(0xe083);
  m_ctlMainTab.InsertItem(0,&tci);
  m_nMode=MainDlg_RoundSelection;
  ShowPage(&m_pageRoundSelect,IDD_ROUNDSELECT,true);
  m_btnPrevious.SetWindowText(LoadResString(0xe02d));
  m_btnNext.SetWindowText(LoadResString(0xe02e));
  // Round options: if the round allows them, is the user's own, or for developers
  bool fOptions=false;
  int iRound=m_pageRoundSelect.m_iScenario;
  if (iRound>-1)
    {
    CRoundInfo &rRound=m_pApp->m_Rounds[iRound];
    if (rRound.Head.EnableRoundOptions) fOptions=true;
    if (_mbscmp((const unsigned char*)(LPCTSTR)rRound.m_strMaker,(const unsigned char*)(LPCTSTR)m_pApp->m_strUserName)==0) fOptions=true;
    if (m_pApp->m_iRegistered>3) fOptions=true;
    }
  m_btnNext.EnableWindow(fOptions);
  m_btnNext.ShowWindow(SW_SHOW);
  m_btnSave.ShowWindow(SW_HIDE);
  m_btnStart.ShowWindow(SW_SHOW);
  SetCaption(LoadResString(0xe084));
  InvalidateTabArea(false);
  }

// 4.07: 0x40e4c6
void CMainDlg::ShowRoundOptions()
  {
  AfxGetApp()->BeginWaitCursor();
  CClonkApp *pApp=m_pApp;
  pApp->PrepareEditRound(&m_pApp->m_Rounds[m_pageRoundSelect.m_iScenario]);
  HidePage();
  m_ctlMainTab.DeleteAllItems();
  m_nMode=MainDlg_RoundOptions;
  // The tabs; each item's lParam selects its page (OnMainTabSelChange)
  TC_ITEM tci;
  tci.mask=TCIF_TEXT|TCIF_PARAM;
  tci.lParam=0; tci.pszText=LoadResStringStatic(0xe012); m_ctlMainTab.InsertItem(0,&tci); // Game
  tci.lParam=2; tci.pszText=LoadResStringStatic(0xe013); m_ctlMainTab.InsertItem(1,&tci); // Landscape
  tci.lParam=1; tci.pszText=LoadResStringStatic(0xe011); m_ctlMainTab.InsertItem(2,&tci); // Equipment
  tci.lParam=4; tci.pszText=LoadResStringStatic((m_pApp->m_iUserMode<2) ? 0xe00f : 0xe010); m_ctlMainTab.InsertItem(3,&tci); // Animals/Environment
  tci.lParam=3; tci.pszText=LoadResStringStatic(0xe016); m_ctlMainTab.InsertItem(4,&tci); // Weather
  tci.lParam=5; tci.pszText=LoadResStringStatic(0xe00e); m_ctlMainTab.InsertItem(5,&tci); // Disasters
  if (m_pApp->m_iUserMode>1)
    { tci.lParam=6; tci.pszText=LoadResStringStatic(0xe09f); m_ctlMainTab.InsertItem(6,&tci); } // Pro
  // Buttons
  m_btnPrevious.SetWindowText(LoadResString(0xe02f));
  m_btnNext.ShowWindow(SW_HIDE);
  m_btnSave.ShowWindow(SW_SHOW);
  m_btnStart.ShowWindow(SW_SHOW);
  SetCaption(LoadResString(0xe082)+" - "+CString(pApp->m_EditRound.Head.Title));
  // Create the pages (hidden) and fill them
  ShowPage(&m_pageGameRules,IDD_GAMERULES,false);
  ShowPage(&m_pageEquipment,IDD_EQUIPMENT,false);
  ShowPage(&m_pageLandscape,IDD_LANDSCAPE,false);
  ShowPage(&m_pageWeather,IDD_WEATHER,false);
  ShowPage(&m_pageEnvironment,IDD_ENVIRONMENT,false);
  ShowPage(&m_pageDisasters,IDD_DISASTERS,false);
  ShowPage(&m_pagePro,IDD_PRO,false);
  m_pageGameRules.LoadScenario();
  m_pageEquipment.LoadScenario();
  m_pageLandscape.LoadScenario();
  m_pageWeather.LoadScenario();
  m_pageEnvironment.LoadScenario();
  m_pageDisasters.LoadScenario();
  m_pagePro.LoadScenario();
  // The last option tab again
  m_ctlMainTab.SetCurSel(m_iOptionTab);
  LRESULT lResult;
  OnMainTabSelChange(NULL,&lResult);
  InvalidateTabArea(false);
  AfxGetApp()->EndWaitCursor();
  }

// 4.07: 0x40e859
void CMainDlg::ShowPage(CDialog *pPage, UINT nIDTemplate, bool bShow)
  {
  if (!pPage->m_hWnd)
    {
    pPage->Create(nIDTemplate,&m_ctlMainTab);
    // Fit to the tab control's display area
    RECT rect;
    ::GetClientRect(m_ctlMainTab.m_hWnd,&rect);
    m_ctlMainTab.AdjustRect(FALSE,&rect);
    rect.left-=2; rect.right+=2; rect.bottom+=2;
    pPage->MoveWindow(rect.left,rect.top,rect.right-rect.left,rect.bottom-rect.top,TRUE);
    }
  if (bShow) pPage->ShowWindow(SW_SHOW);
  m_pCurPage=pPage;
  }

// 4.07: 0x40e8ec
void CMainDlg::HidePage()
  {
  if (m_pCurPage) m_pCurPage->ShowWindow(SW_HIDE);
  m_pCurPage=NULL;
  }

// 4.07: 0x40e909
void CMainDlg::OnOptions()
  {
  COptionsSheet dlgOptions(LoadResString(0xe06b));
  dlgOptions.m_psh.dwFlags|=PSH_NOAPPLYNOW;
  dlgOptions.DoModal();
  // The music may have been switched on or off
  StopMidi();
  m_Music.Play(true);
  // The user mode may have changed
  if (m_nMode==MainDlg_RoundOptions)
    {
    // 4.07: 0x41051f with ECX=&m_pageGameRules: the game page's UpdateComplexity
    // is an empty function, COMDAT-folded with OnDeveloperCommand
    OnDeveloperCommand();
    m_pageEquipment.UpdateComplexity();
    m_pageLandscape.UpdateComplexity();
    m_pageWeather.UpdateComplexity();
    m_pageEnvironment.UpdateComplexity();
    ::InvalidateRect(m_hWnd,NULL,TRUE);
    }
  }

// 4.07: 0x40e9df
void CMainDlg::OnStart()
  {
  CRoundInfo *pSelRound=&m_pApp->m_Rounds[m_pageRoundSelect.m_iScenario]; // 4.07 bug: indexes with -1 when nothing is selected (only used in mode 1 and for the record name)
  CRoundInfo *pRound=pSelRound;
  if (m_nMode!=MainDlg_RoundSelection) pRound=&m_pApp->m_EditRound;

  // Registration
  if (m_pApp->m_iRegistered<1)
    {
    if (m_nMode==MainDlg_RoundOptions)
      { AfxMessageBox(0xe061,MB_ICONSTOP); return; }
    if (!pRound->Head.EnableUnregisteredAccess)
      { AfxMessageBox(0xe063,MB_ICONSTOP); return; }
    }
  // Extension packs
  if (pRound->Head.IsUnregisteredExtension(m_pApp->m_strUserName,m_pApp->GetProfileString(LoadResString(0xe078),"AddOnRegCodes","")))
    { AfxMessageBox(0xe050,MB_ICONSTOP); return; }
  // Missions
  if (pRound->Head.NoMissionAccess(m_pApp->GetProfileString(LoadResString(0xe078),"MissionPasswords","")))
    { AfxMessageBox(0xe055,MB_ICONSTOP); return; }

  // Record file
  BOOL fRecord=m_chkRecord.GetCheck();
  CString strRecordFile;
  if (fRecord)
    {
    strRecordFile=SaveFileDialog(LoadResString(0xe02a),m_pApp->m_strRoundPath+GetFileTitle(pSelRound->m_strFilename)+" (Aufnahme).c4s");
    if (strRecordFile.IsEmpty()) return;
    if (_mbsicmp((const unsigned char*)(LPCTSTR)GetExtension(strRecordFile),(const unsigned char*)"c4s"))
      strRecordFile+=".c4s";
    }

  // Command line: the scenario
  CString strCmdLine;
  strCmdLine=m_pApp->m_strExePath+"Clonk.c4x \"";
  if (m_nMode==MainDlg_RoundSelection)
    {
    if (pSelRound->m_iFolder>-1)
      strCmdLine+=m_pApp->m_Folders[pSelRound->m_iFolder].m_strFilename+"\\";
    strCmdLine+=pSelRound->m_strFilename+'"';
    }
  else if (m_nMode==MainDlg_RoundOptions)
    {
    SaveEditRound();
    // 4.07 bug: the opening quote is written twice ('Clonk.c4x ""...'); the
    // Windows command line parser reads it as one argument all the same
    strCmdLine+=('"'+m_pApp->m_strTempPath+LoadResString(0xe015))+'"';
    }
  // The participating players, by start slot
  for (int iSlot=0; iSlot<4; iSlot++)
    for (int cnt=0; cnt<m_pApp->m_Players.GetSize(); cnt++)
      {
      CPlayerInfo &rPlayer=m_pApp->m_Players[cnt];
      if (rPlayer.m_fParticipating)
        if (rPlayer.PrefPosition==iSlot)
          strCmdLine+=(" \""+rPlayer.m_strFilename)+'"';
      }
  // Replay
  BOOL fReplay=pRound->Head.Replay;
  if (fReplay)
    strCmdLine+=" \"/Replay\"";
  // Record
  if (fRecord)
    strCmdLine+=(" \"/Record:"+strRecordFile)+'"';

  // Player count: at least 1 (cooperative), 2 (melee) or 3 (teamwork); replays need none
  if (!fReplay)
    {
    int iMode=pRound->Game.Mode;
    if (m_pApp->CountParticipants()<iMode+1)
      {
      switch (iMode)
        {
        case 0: AfxMessageBox(0xe056,MB_ICONSTOP); break;
        case 1: AfxMessageBox(0xe057,MB_ICONSTOP); break;
        case 2: AfxMessageBox(0xe058,MB_ICONSTOP); break;
        }
      return;
      }
    }
  if (m_pApp->CountParticipants()>pRound->Head.MaxPlayer)
    {
    CString strMessage;
    strMessage.Format(LoadResString(0xe04e),pRound->Head.MaxPlayer);
    AfxMessageBox(strMessage,MB_ICONSTOP,0);
    return;
    }

  // Run the engine
  ShowWindow(SW_HIDE);
  StopMidi();
  EraseItem(m_pApp->m_strTempPath+LoadResString(0xe015));
  RenameFile(m_pApp->m_strTempPath+LoadResString(0xe014),m_pApp->m_strTempPath+LoadResString(0xe015));
  char szCmdLine[0x1000]; // 4.07 bug: no length check (lstrcpy)
  lstrcpy(szCmdLine,strCmdLine);
  STARTUPINFO StartupInfo;
  memset(&StartupInfo,0,sizeof(StartupInfo));
  StartupInfo.cb=0x44; // 4.07: sizeof(STARTUPINFO) on Win32
  PROCESS_INFORMATION ProcessInfo;
  memset(&ProcessInfo,0,sizeof(ProcessInfo));
  // Port: CreateProcess (afx/process.cpp) starts clonk4-engine next to the
  // frontend for "Clonk.c4x" and splits the command line into argv
  CreateProcess(NULL,szCmdLine,NULL,NULL,TRUE,0,NULL,NULL,&StartupInfo,&ProcessInfo);
  WaitForSingleObject(ProcessInfo.hProcess,INFINITE);
  RenameFile(m_pApp->m_strTempPath+LoadResString(0xe015),m_pApp->m_strTempPath+LoadResString(0xe014));
  ShowWindow(SW_RESTORE);
  m_Music.Play(true);

  // Exit code: 0 failure, 2 round over
  DWORD dwExitCode;
  GetExitCodeProcess(ProcessInfo.hProcess,&dwExitCode);
  // 4.07 bug: the process and thread handles are never closed
  if (dwExitCode==0)
    ShowErrorLog();
  else if ((dwExitCode==2) && !fReplay)
    EvaluateRound();

  // A new record appears in the round selection
  if (fRecord)
    {
    m_pApp->LoadRounds();
    if (m_nMode!=MainDlg_RoundOptions)
      m_pageRoundSelect.RefillRoundTree();
    }
  }

// 4.07: 0x40f240
void CMainDlg::ShowErrorLog()
  {
  CErrorDlg dlgError;
  char szLine[1024+1];
  // Port: the log path is in the 1998 form with '\\'
  char szOSPath[StdOSMaxPath];
  FILE *fhLog=fopen(StdOSPath(m_pApp->m_strLogPath+"Clonk4.log",szOSPath),"rb");
  if (!fhLog)
    {
    AfxMessageBox(0xe042,MB_ICONEXCLAMATION);
    }
  else
    {
    while (fgets(szLine,1024,fhLog))
      dlgError.m_strLog+=szLine;
    fclose(fhLog);
    dlgError.DoModal();
    }
  }

// 4.07: 0x40f310
void CMainDlg::EvaluateRound()
  {
  ShowRoundEvaluation();
  for (int cnt=0; cnt<m_pApp->m_Players.GetSize(); cnt++)
    {
    CPlayerInfo *pPlayer=&m_pApp->m_Players[cnt];
    if (pPlayer->m_fParticipating)
      if (pPlayer->CheckPromotion(m_pApp->m_PlayerRanks))
        {
        // A new rank without a name: ask for one
        if (!m_pApp->m_PlayerRanks.Name(pPlayer->Rank))
          {
          CRankNameDlg dlgRankName;
          dlgRankName.DoModal();
          if (dlgRankName.m_strName.IsEmpty())
            dlgRankName.m_strName=LoadResString(0xe00a);
          m_pApp->m_PlayerRanks.Check(pPlayer->Rank,dlgRankName.m_strName);
          lstrcpy(pPlayer->RankName,dlgRankName.m_strName);
          }
        // Promotion
        CPromotionDlg dlgPromotion;
        dlgPromotion.m_strText.Format(LoadResString(0xe072),pPlayer->Name,pPlayer->RankName);
        dlgPromotion.DoModal();
        lstrcpy(pPlayer->Comment,dlgPromotion.m_strComment);
        pPlayer->Save("");
        }
    }
  m_pagePlayerRoster.Refresh(false);
  }

// 4.07: 0x40f5de
void CMainDlg::ShowRoundEvaluation()
  {
  CRoundEvaluationDlg dlgEvaluation;
  int iPlayer=0;
  for (int cnt=0; cnt<m_pApp->m_Players.GetSize(); cnt++)
    if (m_pApp->m_Players[cnt].m_fParticipating)
      {
      // Reload the player: the engine has written it
      m_pApp->LoadPlayer("",cnt);
      // 4.07 bug: no check against the four slots
      dlgEvaluation.m_pPlayer[iPlayer++]=&m_pApp->m_Players[cnt];
      }
  dlgEvaluation.m_pRoster=&m_pagePlayerRoster;
  dlgEvaluation.DoModal();
  }

// 4.07: 0x40f7b3
BOOL CMainDlg::OnEraseBkgnd(CDC *pDC)
  {
  m_dibBackground.Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x40f7c9
BOOL CMainDlg::OnHelpInfo(HELPINFO *pHelpInfo)
  {
  m_pApp->WinHelp(pHelpInfo->iCtrlId,HELP_CONTEXTPOPUP);
  return TRUE;
  }

// 4.07: 0x40f7e6
void CMainDlg::InvalidateTabArea(bool bErase)
  {
  RECT rcClient,rcInvalid,rcInvalid2,rcItem;
  ::GetClientRect(m_hWnd,&rcClient);
  if (!bErase || (m_ctlMainTab.GetRowCount()<2))
    {
    // The tab header rows
    m_ctlMainTab.GetItemRect(0,&rcItem);
    int iRows=m_ctlMainTab.GetRowCount();
    SetRect(&rcInvalid,3,3,rcClient.right-3,(rcItem.bottom-rcItem.top)*iRows+14);
    ::InvalidateRect(m_hWnd,&rcInvalid,TRUE);
    return;
    }
  // Several rows: the strips left and right of the tab control
  SetRect(&rcInvalid,3,3,15,80);
  SetRect(&rcInvalid2,rcClient.right-15,3,rcClient.right-3,80);
  ::InvalidateRect(m_hWnd,&rcInvalid,TRUE);
  ::InvalidateRect(m_hWnd,&rcInvalid2,TRUE);
  }

// 4.07: 0x40f8c1
void CMainDlg::OnPaletteChanged(CWnd *pFocusWnd)
  {
  if (pFocusWnd!=this) OnQueryNewPalette();
  }

// 4.07: 0x40f8cf
BOOL CMainDlg::OnQueryNewPalette()
  {
  ::InvalidateRect(m_hWnd,NULL,TRUE);
  return TRUE;
  }

// 4.07: 0x40f8e0
LRESULT CMainDlg::OnMciNotify(WPARAM wParam, LPARAM lParam)
  {
  // Loop the music
  if (wParam & MCI_NOTIFY_SUCCESSFUL)
    {
    m_Music.Rewind();
    m_Music.Play(true);
    }
  return TRUE;
  }

// 4.07: 0x40f905
void CMainDlg::OnSave()
  {
  CClonkApp *pApp=m_pApp;
  if (pApp->m_iRegistered<1) { AfxMessageBox(0xe062,MB_ICONSTOP); return; }
  if (pApp->m_bCDMode) { AfxMessageBox(0xe09e,MB_ICONSTOP); return; }
  CString strTempFile=m_pApp->m_strTempPath+LoadResString(0xe014);
  CString strDir,strFile;
  // Start in the round's directory
  strDir=m_pApp->m_strRoundPath;
  if (FileAttributes(m_pApp->m_strEditRoundPath) & FILE_ATTRIBUTE_DIRECTORY)
    strDir=m_pApp->m_strEditRoundPath+"\\";
  bool fDone=false;
  char *szTitle=pApp->m_EditRound.Head.Title;
  do
    {
    strFile=SaveFileDialog(LoadResString(0xe02a),(strDir+szTitle)+".c4s");
    if (strFile.IsEmpty())
      fDone=true;
    else
      {
      // Only the round path and its folders (*.c4f) are listed in the round selection
      strDir=GetPath(strFile);
      bool fListed=false;
      if (_mbsicmp((const unsigned char*)(LPCTSTR)strDir,(const unsigned char*)(LPCTSTR)m_pApp->m_strRoundPath)==0) fListed=true;
      CString strFolder=strDir.Left(strDir.GetLength()-1);
      if (_mbsicmp((const unsigned char*)(LPCTSTR)GetExtension(strFolder),(const unsigned char*)"c4f")==0)
        if (_mbsicmp((const unsigned char*)(LPCTSTR)GetPath(strFolder),(const unsigned char*)(LPCTSTR)m_pApp->m_strRoundPath)==0)
          fListed=true;
      if (fListed || (AfxMessageBox(0xe059,MB_OKCANCEL|MB_ICONQUESTION)==IDOK))
        fDone=true;
      }
    }
  while (!fDone);
  if (!strFile.IsEmpty())
    {
    lstrcpy(szTitle,GetFileTitle(strFile));
    if (_mbsicmp((const unsigned char*)(LPCTSTR)GetExtension(strFile),(const unsigned char*)"c4s"))
      strFile+=".c4s";
    pApp->m_EditRound.m_strFilename=strFile;
    pApp->m_EditRound.m_iFolder=-1;
    m_pApp->m_strEditRoundPath.Empty();
    AfxGetApp()->BeginWaitCursor();
    SaveEditRound();
    // 4.07 bug: compares the file name with the whole temp path, so it always copies
    if (_mbscmp((const unsigned char*)(LPCTSTR)GetFileName(pApp->m_EditRound.m_strFilename),(const unsigned char*)(LPCTSTR)strTempFile))
      CopyItem(strTempFile,pApp->m_EditRound.m_strFilename);
    m_pApp->LoadRounds();
    m_pageRoundSelect.m_bNeedRefill=1;
    SetCaption(LoadResString(0xe082)+" - "+CString(szTitle));
    AfxGetApp()->EndWaitCursor();
    }
  }

// 4.07: 0x40fd88
void CMainDlg::SaveEditRound()
  {
  CClonkApp *pApp=m_pApp;
  CString strTempFile=m_pApp->m_strTempPath+LoadResString(0xe014);
  // Pages -> scenario
  m_pageGameRules.SaveScenario();
  m_pageEquipment.SaveScenario();
  // 4.07: 0x41051f with ECX=&m_pageLandscape: an empty function here (the
  // landscape page saves whenever a value changes)
  OnDeveloperCommand();
  m_pageWeather.SaveScenario();
  m_pageEnvironment.SaveScenario();
  m_pageDisasters.SaveScenario();
  m_pagePro.SaveScenario();
  pApp->m_EditRound.AddCooperativeGoalObjects();
  pApp->m_EditRound.Head.EnableUnregisteredAccess=0;
  // Into the group
  C4FrontendGroup hGroup;
  if (!hGroup.Open(strTempFile,FALSE))
    OnDeveloperCommand(); // 4.07: a removed log call with hGroup.GetError()
  if (!pApp->m_EditRound.Save(hGroup))
    OnDeveloperCommand(); // 4.07: a removed log call with hGroup.GetError()
  // Someone else's round: drop its title and description
  if (_mbscmp((const unsigned char*)(LPCTSTR)m_pApp->m_strUserName,(const unsigned char*)(LPCTSTR)pApp->m_EditRound.m_strMaker))
    {
    hGroup.Delete(LoadResString(0xe0a8));
    hGroup.Delete(LoadResString(0xe0a7));
    hGroup.Delete(LoadResString(0xe0a5));
    }
  hGroup.SetMaker(m_pApp->m_strUserName);
  hGroup.SetPassword(NULL);
  hGroup.Sort("C4Scenario.c4b|Title.txt|Desc*.rtf|Title.bmp|Landscape.bmp");
  if (!hGroup.Close())
    OnDeveloperCommand(); // 4.07: a removed log call with hGroup.GetError()
  }

// 4.07: 0x40ffc2
void CMainDlg::OnRegister()
  {
  CRegistrationDlg dlgRegister;
  CString strOldCode=m_pApp->GetProfileString(m_pApp->m_strSection,"RegCode","");
  CString strCode;
  dlgRegister.m_strName=m_pApp->m_strUserName;
  dlgRegister.m_strCode=strOldCode;
  if (dlgRegister.DoModal()==IDOK)
    {
    strCode=CalcRegistrationCode(dlgRegister.m_strName,"Monsterangriff");
    if ((_mbscmp((const unsigned char*)(LPCTSTR)dlgRegister.m_strCode,(const unsigned char*)(LPCTSTR)strCode)==0) && !strCode.IsEmpty())
      {
      AfxMessageBox(0xe05c,MB_ICONINFORMATION);
      m_pApp->m_iRegistered=1;
      m_pApp->m_strUserName=dlgRegister.m_strName;
      m_pApp->WriteProfileString(m_pApp->m_strSection,"UserName",m_pApp->m_strUserName);
      m_pApp->WriteProfileString(m_pApp->m_strSection,"RegCode",strCode);
      ShowPlayerRoster();
      }
    else if (_mbscmp((const unsigned char*)(LPCTSTR)dlgRegister.m_strCode,(const unsigned char*)"4472982458")==0)
      {
      // The master code text
      AfxMessageBox(DescrambleResString(0xe0af,""),0,0);
      }
    else
      AfxMessageBox(0xe05b,MB_ICONEXCLAMATION);
    }
  }

// 4.07: 0x4101c9
void CMainDlg::OnImportClonk3Players()
  {
  CString strFilename=OpenFileDialog(LoadResString(0xe02b));
  if (!strFilename.IsEmpty())
    {
    if (!ImportClonk3Players(strFilename,m_pApp->m_strPlayerPath,LoadResString(0xe049),&((CClonkApp*)AfxGetApp())->m_PlayerRanks))
      AfxMessageBox(0xe048,MB_ICONEXCLAMATION);
    else
      m_pagePlayerRoster.Refresh(true);
    }
  }

// 4.07: 0x4102a0
void CMainDlg::SetCaption(CString strSubtitle)
  {
  CString strCaption=LoadResString(0xe000)+" - "+strSubtitle;
  if (m_pApp->m_iRegistered==0)
    strCaption+=" "+DescrambleResString(0xe095,"**#12 ))");
  SetWindowText(strCaption);
  }

// 4.07: 0x41039a
void CMainDlg::OnRegisterExtension()
  {
  if (m_pApp->m_iRegistered<1)
    { AfxMessageBox(0xe060,MB_ICONSTOP); return; }
  CExtensionRegDlg dlgExtension;
  CString strEntry("AddOnRegCodes");
  CString strCodes=m_pApp->GetProfileString(LoadResString(0xe078),strEntry,"");
  if (dlgExtension.DoModal()==IDOK)
    m_pApp->WriteProfileString(LoadResString(0xe078),strEntry,(strCodes+dlgExtension.m_strCode)+";");
  }

// 4.07: 0x41051f (an empty 'ret', COMDAT-folded; also used for removed log calls)
void CMainDlg::OnDeveloperCommand()
  {
  }
