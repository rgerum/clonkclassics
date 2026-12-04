/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* "New rank name": asked by CMainDlg::EvaluateRound when a player reaches
   a rank that has no name yet. */

#include "stdafx.h"
#include "RankNameDlg.h"
#include "ClonkApp.h"

// 4.07: 0x410520
CRankNameDlg::CRankNameDlg(CWnd* pParent /*=NULL*/)
  : CDialog(CRankNameDlg::IDD, pParent)
  {
  m_pApp=(CClonkApp*)AfxGetApp();
  m_pBackground=&m_pApp->m_dibBackground;
  //{{AFX_DATA_INIT(CRankNameDlg)
  m_strName = _T("");
  //}}AFX_DATA_INIT
  }

// 4.07: 0x40f4e7
CRankNameDlg::~CRankNameDlg()
  {
  }

// 4.07: 0x4105dc
void CRankNameDlg::DoDataExchange(CDataExchange* pDX)
  {
  CDialog::DoDataExchange(pDX);
  //{{AFX_DATA_MAP(CRankNameDlg)
  DDX_Control(pDX, IDC_RANKNAME_PROMPT, m_stcText);
  DDX_Control(pDX, IDOK, m_btnOK);
  DDX_Control(pDX, IDC_RANKNAME_NAME, m_edtName);
  DDX_Text(pDX, IDC_RANKNAME_NAME, m_strName);
  DDV_MaxChars(pDX, m_strName, 30);
  //}}AFX_DATA_MAP
  }

BEGIN_MESSAGE_MAP(CRankNameDlg, CDialog)
  //{{AFX_MSG_MAP(CRankNameDlg)
  ON_WM_ERASEBKGND()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x410639
BOOL CRankNameDlg::OnInitDialog()
  {
  CDialog::OnInitDialog();

  // Fonts
  m_stcText.SetFont(&m_pApp->m_fntNormal);
  m_edtName.SetFont(&m_pApp->m_fntNormal);
  m_btnOK.SetFont(&m_pApp->m_fntNormal);

  m_edtName.SetMargins(3,3);

  return TRUE;
  }

// 4.07: 0x4106c0
BOOL CRankNameDlg::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }
