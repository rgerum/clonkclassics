/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The About box (dialog 125): the about picture (bitmap 0x9f) with an OK
   button. It is dragged by the picture; a double click shows the file
   versions of the frontend and the engine. */

#include "stdafx.h"
#include "AboutDlg.h"
#include "ClonkApp.h"
#include "VersionInfo.h"
#include "FrontendUtil.h"

// 4.07: 0x401000
CAboutDlg::CAboutDlg(CWnd *pParent)
  : CDialog(CAboutDlg::IDD, pParent)
  {
  m_pApp=(CClonkApp*)AfxGetApp();
  m_dibAbout.LoadResource(IDB_ABOUT);
  }

// 4.07: 0x401084
CAboutDlg::~CAboutDlg()
  {
  m_dibAbout.Clear();
  }

// 4.07: 0x4010ce
void CAboutDlg::DoDataExchange(CDataExchange *pDX)
  {
  DDX_Control(pDX,IDOK,m_btnOK);
  }

// 4.07: 0x4565c0 (base CDialog)
BEGIN_MESSAGE_MAP(CAboutDlg, CDialog)
  //{{AFX_MSG_MAP(CAboutDlg)
  ON_WM_ERASEBKGND()
  ON_WM_NCHITTEST()
  ON_WM_NCLBUTTONDBLCLK()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x4010e6
BOOL CAboutDlg::OnEraseBkgnd(CDC *pDC)
  {
  m_dibAbout.Draw(pDC->m_hDC,0,0,0,0,true);
  return TRUE;
  }

// 4.07: 0x401103
BOOL CAboutDlg::OnInitDialog()
  {
  CDialog::OnInitDialog();
  m_btnOK.SetFont(&m_pApp->m_fntNormal);
  // The dialog takes the size of the picture
  MoveWindow(0,0,m_dibAbout.m_pBMIH->biWidth,m_dibAbout.m_pBMIH->biHeight,TRUE);
  CenterWindow();
  // OK centred at y=190
  CRect rectOK; m_btnOK.GetWindowRect(&rectOK);
  ScreenToClient(&rectOK);
  CRect rectClient; GetClientRect(&rectClient);
  m_btnOK.MoveWindow(rectClient.Width()/2-rectOK.Width()/2,190,rectOK.Width(),rectOK.Height(),TRUE);
  return TRUE;
  }

// 4.07: 0x4011c3
UINT CAboutDlg::OnNcHitTest(CPoint point)
  {
  return HTCAPTION;
  }

// 4.07: 0x4011c9
void CAboutDlg::OnNcLButtonDblClk(UINT nHitTest, CPoint point)
  {
  CVersionInfo viFrontend(m_pApp->m_strExePath+"clonk4.exe");
  CVersionInfo viEngine(m_pApp->m_strExePath+"clonk.c4x");
  AfxMessageBox( LoadResString(IDS_VERSION_FRONTEND)+": "+viFrontend.GetFileVersion()+"\r\n"
               + LoadResString(IDS_VERSION_ENGINE)+": "+viEngine.GetFileVersion(),
                 MB_ICONINFORMATION);
  }
