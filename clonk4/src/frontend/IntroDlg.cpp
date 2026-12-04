/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The intro screen (dialog 134) and, created modeless without buttons, the
   splash screen shown while InitInstance loads. The demos run the engine
   with /replay and wait for it. */

#include "stdafx.h"
#include "IntroDlg.h"
#include "ClonkApp.h"
#include "ErrorDlg.h"
#include "FrontendUtil.h"

#include <StdFile.h>

// 4.07: 0x40ce8a
CIntroDlg::CIntroDlg(CWnd *pParent)
  : CDialog(CIntroDlg::IDD, pParent)
  {
  m_pApp=(CClonkApp*)AfxGetApp();
  m_dibIntro.LoadResource(IDB_INTRO);
  }

// 4.07: 0x40367f
CIntroDlg::~CIntroDlg()
  {
  m_dibIntro.Clear();
  }

// 4.07: 0x40cf41
void CIntroDlg::DoDataExchange(CDataExchange *pDX)
  {
  DDX_Control(pDX,IDC_INTRO_WELCOME,m_btnWelcome);
  DDX_Control(pDX,IDC_INTRO_STARTGAME,m_btnStartGame);
  DDX_Control(pDX,IDC_INTRO_SETTLEDEMO,m_btnSettleDemo);
  DDX_Control(pDX,IDC_INTRO_MELEEDEMO,m_btnMeleeDemo);
  }

// 4.07: 0x457830 (base CDialog)
BEGIN_MESSAGE_MAP(CIntroDlg, CDialog)
  //{{AFX_MSG_MAP(CIntroDlg)
  ON_BN_CLICKED(IDC_INTRO_STARTGAME, OnStartGame)
  ON_BN_CLICKED(IDC_INTRO_WELCOME, OnWelcome)
  ON_BN_CLICKED(IDC_INTRO_MELEEDEMO, OnMeleeDemo)
  ON_BN_CLICKED(IDC_INTRO_SETTLEDEMO, OnSettleDemo)
  ON_WM_ERASEBKGND()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x40c2cc (the empty 'ret', COMDAT-folded with CMainDlg::OnOK and
// the round option pages' OnOK/OnCancel)
void CIntroDlg::OnOK()
  {
  }

// 4.07: 0x40cf99
BOOL CIntroDlg::OnInitDialog()
  {
  CDialog::OnInitDialog();
  SetIcon(AfxGetApp()->LoadIcon(IDR_MAINFRAME),TRUE);
  SetIcon(AfxGetApp()->LoadIcon(IDR_MAINFRAME),FALSE);
  m_btnMeleeDemo.SetFont(&m_pApp->m_fntNormal);
  m_btnSettleDemo.SetFont(&m_pApp->m_fntNormal);
  m_btnWelcome.SetFont(&m_pApp->m_fntNormal);
  m_btnStartGame.SetFont(&m_pApp->m_fntNormal);
  SetWindowText(LoadResString(IDS_APP_TITLE));
  // The size of the intro picture
  MoveWindow(0,0,550,413);
  CenterWindow();
  m_btnMeleeDemo.MoveWindow(10,330,140,27);
  m_btnSettleDemo.MoveWindow(40,370,140,27);
  m_btnWelcome.MoveWindow(395,330,140,27);
  m_btnStartGame.MoveWindow(365,370,140,27);
  return TRUE;
  }

// 4.07: 0x40d126
void CIntroDlg::CreateSplash()
  {
  Create(IDD_INTRO);
  m_btnMeleeDemo.ShowWindow(SW_HIDE);
  m_btnSettleDemo.ShowWindow(SW_HIDE);
  m_btnWelcome.ShowWindow(SW_HIDE);
  m_btnStartGame.ShowWindow(SW_HIDE);
  ShowWindow(SW_SHOW);
  UpdateWindow();
  }

// 4.07: 0x40d179
void CIntroDlg::OnStartGame()
  {
  OnCancel();
  }

// 4.07: 0x40d181
void CIntroDlg::OnWelcome()
  {
  m_pApp->WinHelp((DWORD_PTR)(LPCTSTR)LoadResString(IDS_HELP_WELCOME),HELP_KEY);
  }

// 4.07: 0x40d1d1
void CIntroDlg::OnMeleeDemo()
  {
  PlayDemo(m_pApp->m_strRoundPath+"demos.c4f\\melee.c4s");
  }

// 4.07: 0x40d1fe
void CIntroDlg::OnSettleDemo()
  {
  PlayDemo(m_pApp->m_strRoundPath+"demos.c4f\\settle.c4s");
  }

// 4.07: 0x40d22b
void CIntroDlg::PlayDemo(CString strFilename)
  {
  char szCmdLine[0x1000+1];
  char szLine[0x400+1];
  STARTUPINFO StartupInfo;
  PROCESS_INFORMATION ProcessInfo;
  DWORD dwExitCode;
  CString strCmdLine;
  strCmdLine=m_pApp->m_strExePath+"Clonk.c4x /replay \""+strFilename+"\"";
  lstrcpy(szCmdLine,strCmdLine);
  ShowWindow(SW_HIDE);
  memset(&StartupInfo,0,sizeof(StartupInfo)); StartupInfo.cb=0x44; // 4.07: sizeof(STARTUPINFO)
  memset(&ProcessInfo,0,sizeof(ProcessInfo));
  CreateProcess(NULL,szCmdLine,NULL,NULL,TRUE,0,NULL,NULL,&StartupInfo,&ProcessInfo);
  WaitForSingleObject(ProcessInfo.hProcess,INFINITE);
  ShowWindow(SW_RESTORE);
  // 4.07 bug: the process and thread handles are never closed
  GetExitCodeProcess(ProcessInfo.hProcess,&dwExitCode);
  // Exit code 0: the round failed, show the log
  if (dwExitCode==0)
    {
    CErrorDlg dlg;
    // Port: the log path to the OS form
    char szOSPath[StdOSMaxPath];
    FILE *fhLog=fopen(StdOSPath(m_pApp->m_strLogPath+"Clonk4.log",szOSPath),"rb");
    if (!fhLog)
      AfxMessageBox(IDS_MSG_NOERRORLOG,MB_ICONEXCLAMATION);
    else
      {
      while (fgets(szLine,0x400,fhLog))
        dlg.m_strLog+=szLine;
      fclose(fhLog);
      dlg.DoModal();
      }
    }
  }

// 4.07: 0x40d458
BOOL CIntroDlg::OnEraseBkgnd(CDC *pDC)
  {
  m_dibIntro.StretchToWindow(pDC,this);
  return TRUE;
  }
