/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* "Player promotion": shown by CMainDlg::EvaluateRound for every promoted
   player, with a comment for the player. */

#include "stdafx.h"
#include "PromotionDlg.h"
#include "ClonkApp.h"

// 4.07: 0x415f2a
CPromotionDlg::CPromotionDlg(CWnd* pParent /*=NULL*/)
  : CDialog(CPromotionDlg::IDD, pParent)
  {
  m_pApp=(CClonkApp*)AfxGetApp();
  m_dibBackground.LoadResource(IDB_PROMOTION);
  //{{AFX_DATA_INIT(CPromotionDlg)
  m_strComment = _T("");
  m_strText = _T("");
  //}}AFX_DATA_INIT
  }

// 4.07: 0x40f54c
CPromotionDlg::~CPromotionDlg()
  {
  }

// 4.07: 0x416027
void CPromotionDlg::DoDataExchange(CDataExchange* pDX)
  {
  CDialog::DoDataExchange(pDX);
  //{{AFX_DATA_MAP(CPromotionDlg)
  DDX_Control(pDX, IDOK, m_btnOK);
  DDX_Control(pDX, IDC_PROMOTION_TEXT, m_stcText);
  DDX_Control(pDX, IDC_PROMOTION_COMMENT_LABEL, m_stc1313);
  DDX_Control(pDX, IDC_PROMOTION_COMMENT, m_edtComment);
  DDX_Text(pDX, IDC_PROMOTION_COMMENT, m_strComment);
  DDV_MaxChars(pDX, m_strComment, 100);
  DDX_Text(pDX, IDC_PROMOTION_TEXT, m_strText);
  //}}AFX_DATA_MAP
  }

BEGIN_MESSAGE_MAP(CPromotionDlg, CDialog)
  //{{AFX_MSG_MAP(CPromotionDlg)
  ON_WM_ERASEBKGND()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x4160aa
BOOL CPromotionDlg::OnInitDialog()
  {
  CDialog::OnInitDialog();

  // Fonts
  m_stcText.SetFont(&m_pApp->m_fntNormal);
  m_stc1313.SetFont(&m_pApp->m_fntNormal);
  m_edtComment.SetFont(&m_pApp->m_fntNormal);
  m_btnOK.SetFont(&m_pApp->m_fntNormal);

  m_edtComment.SetMargins(3,3);

  return TRUE;
  }

// 4.07: 0x41614f
BOOL CPromotionDlg::OnEraseBkgnd(CDC* pDC)
  {
  // The promotion picture, stretched over the whole dialog
  m_dibBackground.StretchToWindow(pDC,this);
  return TRUE;
  }
