/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* "Round evaluation": the round's title and time, and for each of the up to
   four participants the portrait, the round's results and a Properties
   button. */

#include "stdafx.h"
#include "RoundEvaluationDlg.h"
#include "ClonkApp.h"
#include "PlayerInfo.h"
#include "PlayerRosterPage.h"
#include "FrontendUtil.h"

// 4.07: 0x41782d
CRoundEvaluationDlg::CRoundEvaluationDlg(CWnd* pParent /*=NULL*/)
  : CDialog(CRoundEvaluationDlg::IDD, pParent)
  {
  //{{AFX_DATA_INIT(CRoundEvaluationDlg)
  //}}AFX_DATA_INIT
  m_pApp=(CClonkApp*)AfxGetApp();
  m_pRoster=NULL;
  for (int cnt=0; cnt<4; cnt++) m_pPlayer[cnt]=NULL;
  m_pBackground=&m_pApp->m_dibBackground;
  }

// 4.07: 0x40f69f
CRoundEvaluationDlg::~CRoundEvaluationDlg()
  {
  }

// 4.07: 0x4179a8
void CRoundEvaluationDlg::DoDataExchange(CDataExchange* pDX)
  {
  CDialog::DoDataExchange(pDX);
  //{{AFX_DATA_MAP(CRoundEvaluationDlg)
  DDX_Control(pDX, IDC_EVAL_PROPERTIES1, m_btnProperties1);
  DDX_Control(pDX, IDC_EVAL_PROPERTIES2, m_btnProperties2);
  DDX_Control(pDX, IDC_EVAL_PROPERTIES3, m_btnProperties3);
  DDX_Control(pDX, IDC_EVAL_PROPERTIES4, m_btnProperties4);
  DDX_Control(pDX, IDOK, m_btnOK);
  DDX_Control(pDX, IDC_EVAL_ROUND, m_stcRound);
  DDX_Control(pDX, IDC_EVAL_TEXT4, m_stcPlayer4);
  DDX_Control(pDX, IDC_EVAL_TEXT3, m_stcPlayer3);
  DDX_Control(pDX, IDC_EVAL_TEXT2, m_stcPlayer2);
  DDX_Control(pDX, IDC_EVAL_TEXT1, m_stcPlayer1);
  DDX_Control(pDX, IDC_EVAL_PORTRAIT4, m_ctlPortrait4);
  DDX_Control(pDX, IDC_EVAL_PORTRAIT3, m_ctlPortrait3);
  DDX_Control(pDX, IDC_EVAL_PORTRAIT2, m_ctlPortrait2);
  DDX_Control(pDX, IDC_EVAL_PORTRAIT1, m_ctlPortrait1);
  DDX_Control(pDX, IDC_EVAL_INFO, m_stcTime);
  //}}AFX_DATA_MAP
  }

BEGIN_MESSAGE_MAP(CRoundEvaluationDlg, CDialog)
  //{{AFX_MSG_MAP(CRoundEvaluationDlg)
  ON_WM_PAINT()
  ON_WM_ERASEBKGND()
  ON_BN_CLICKED(IDC_EVAL_PROPERTIES1, OnProperties1)
  ON_BN_CLICKED(IDC_EVAL_PROPERTIES2, OnProperties2)
  ON_BN_CLICKED(IDC_EVAL_PROPERTIES3, OnProperties3)
  ON_BN_CLICKED(IDC_EVAL_PROPERTIES4, OnProperties4)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x417ac3
BOOL CRoundEvaluationDlg::OnInitDialog()
  {
  CDialog::OnInitDialog();

  // Fonts
  m_stcRound.SetFont(&m_pApp->m_fntBold);
  m_stcTime.SetFont(&m_pApp->m_fntNormal);
  m_stcPlayer1.SetFont(&m_pApp->m_fntNormal);
  m_stcPlayer2.SetFont(&m_pApp->m_fntNormal);
  m_stcPlayer3.SetFont(&m_pApp->m_fntNormal);
  m_stcPlayer4.SetFont(&m_pApp->m_fntNormal);
  m_btnProperties1.SetFont(&m_pApp->m_fntNormal);
  m_btnProperties2.SetFont(&m_pApp->m_fntNormal);
  m_btnProperties3.SetFont(&m_pApp->m_fntNormal);
  m_btnProperties4.SetFont(&m_pApp->m_fntNormal);
  m_btnOK.SetFont(&m_pApp->m_fntNormal);

  // Unused slots. 4.07?: the first slot's button is never disabled (the
  // first participant always exists).
  if (!m_pPlayer[1]) m_btnProperties2.EnableWindow(FALSE);
  if (!m_pPlayer[2]) m_btnProperties3.EnableWindow(FALSE);
  if (!m_pPlayer[3]) m_btnProperties4.EnableWindow(FALSE);

  CString strText;

  // Round title and time (from the first player's last round)
  if (m_pPlayer[0])
    {
    C4RoundResult &rRound=m_pPlayer[0]->LastRound;
    strText.Format(LoadResString(IDS_EVAL_ROUND),rRound.Title);
    m_stcRound.SetWindowText(strText);
    strText.Format(LoadResString(IDS_EVAL_TIME),(LPCTSTR)TimeString(rRound.Duration));
    m_stcTime.SetWindowText(strText);
    }

  // Players
  CTransparentStatic *pText[4] = { &m_stcPlayer1, &m_stcPlayer2, &m_stcPlayer3, &m_stcPlayer4 };
  for (int iPlayer=0; iPlayer<4; iPlayer++)
    if (m_pPlayer[iPlayer])
      {
      CPlayerInfo *pPlr=m_pPlayer[iPlayer];
      CString strName=CString(pPlr->Name).Left(15);
      CString strRank=CString(pPlr->RankName).Left(15);
      strText.Format(LoadResString(IDS_EVAL_PLAYER),
                     (LPCTSTR)strRank,(LPCTSTR)strName,
                     pPlr->LastRound.Score,
                     pPlr->LastRound.Bonus,
                     pPlr->LastRound.Level,
                     pPlr->LastRound.FinalScore);
      pText[iPlayer]->SetWindowText(strText);
      }

  return TRUE;
  }

// 4.07: 0x417e56
void CRoundEvaluationDlg::OnPaint()
  {
  CPaintDC dc(this); // device context for painting

  CStatic *pFrame[4] = { &m_ctlPortrait1, &m_ctlPortrait2, &m_ctlPortrait3, &m_ctlPortrait4 };
  for (int iPlayer=0; iPlayer<4; iPlayer++)
    if (m_pPlayer[iPlayer])
      {
      CRect rcFrame;
      pFrame[iPlayer]->GetWindowRect(&rcFrame);
      ScreenToClient(&rcFrame);
      m_pPlayer[iPlayer]->m_dibPortrait.Draw(dc.GetSafeHdc(),rcFrame.left,rcFrame.top,rcFrame.Width(),rcFrame.Height(),true);
      }
  }

// 4.07: 0x417f44
BOOL CRoundEvaluationDlg::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x417f5a
void CRoundEvaluationDlg::OnProperties1()
  {
  m_pRoster->EditPlayer(m_pPlayer[0],this);
  }

// 4.07: 0x417f6d
void CRoundEvaluationDlg::OnProperties2()
  {
  m_pRoster->EditPlayer(m_pPlayer[1],this);
  }

// 4.07: 0x417f80
void CRoundEvaluationDlg::OnProperties3()
  {
  m_pRoster->EditPlayer(m_pPlayer[2],this);
  }

// 4.07: 0x417f93
void CRoundEvaluationDlg::OnProperties4()
  {
  m_pRoster->EditPlayer(m_pPlayer[3],this);
  }
