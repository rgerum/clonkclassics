/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* A message with "Don't display this message again" (dialog 148). The
   profile value ShowDlgs\<text id> switches a message off. */

#include "stdafx.h"
#include "MessageDlg.h"
#include "ClonkApp.h"
#include "Dib.h"
#include "FrontendUtil.h"

// 4.07: 0x4696b4. The "Maybe"/"Dunno" buttons on the 1st of a month, once per run.
bool g_bMessageDlgJoke=true;

// 4.07: 0x4171c0
CMessageDlg::CMessageDlg(UINT nTextID, BOOL bCancel, CWnd *pParent)
  : CDialog(CMessageDlg::IDD, pParent)
  {
  m_bCancel=bCancel;
  m_nTextID=nTextID;
  //{{AFX_DATA_INIT(CMessageDlg)
  m_bDontShow=FALSE;
  //}}AFX_DATA_INIT
  m_pApp=(CClonkApp*)AfxGetApp();
  m_pBackground=&m_pApp->m_dibBackground;
  m_strText=LoadResString(nTextID);
  }

// 4.07: 0x4036f3
CMessageDlg::~CMessageDlg()
  {
  }

// 4.07: 0x4172d0
void CMessageDlg::DoDataExchange(CDataExchange *pDX)
  {
  //{{AFX_DATA_MAP(CMessageDlg)
  DDX_Control(pDX,IDC_MESSAGE_TEXT,m_ctlText);
  DDX_Control(pDX,IDC_MESSAGE_ICON,m_ctlIcon);
  DDX_Control(pDX,IDCANCEL,m_btnCancel);
  DDX_Control(pDX,IDOK,m_btnOK);
  DDX_Control(pDX,IDC_MESSAGE_DONTSHOW,m_chkDontShow);
  DDX_Check(pDX,IDC_MESSAGE_DONTSHOW,m_bDontShow);
  DDX_Text(pDX,IDC_MESSAGE_TEXT,m_strText);
  //}}AFX_DATA_MAP
  }

// 4.07: 0x4590c0 (base CDialog)
BEGIN_MESSAGE_MAP(CMessageDlg, CDialog)
  //{{AFX_MSG_MAP(CMessageDlg)
  ON_WM_PAINT()
  ON_WM_ERASEBKGND()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x417356
BOOL CMessageDlg::OnInitDialog()
  {
  CDialog::OnInitDialog();
  m_ctlText.SetFont(&m_pApp->m_fntNormal);
  m_chkDontShow.SetFont(&m_pApp->m_fntNormal);
  m_btnOK.SetFont(&m_pApp->m_fntNormal);
  m_btnCancel.SetFont(&m_pApp->m_fntNormal);
  CRect rectOK; m_btnOK.GetWindowRect(&rectOK); ScreenToClient(&rectOK);
  CRect rectCancel; m_btnCancel.GetWindowRect(&rectCancel); ScreenToClient(&rectCancel);
  // No Cancel: OK moves halfway to the Cancel button
  if (!m_bCancel)
    {
    m_btnCancel.ShowWindow(SW_HIDE);
    int iWdt=rectOK.right-rectOK.left;
    rectOK.left=rectOK.left+(rectCancel.left-rectOK.left)/2;
    rectOK.right=iWdt+rectOK.left;
    m_btnOK.MoveWindow(rectOK.left,rectOK.top,rectOK.right-rectOK.left,rectOK.bottom-rectOK.top);
    }
  // On the first of a month
  if (g_bMessageDlgJoke)
    {
    SYSTEMTIME st;
    GetLocalTime(&st);
    if (st.wDay==1)
      {
      m_btnOK.SetWindowText(LoadResString(IDS_BTN_DUNNO));
      m_btnCancel.SetWindowText(LoadResString(IDS_BTN_MAYBE));
      }
    }
  g_bMessageDlgJoke=false;
  return TRUE;
  }

// 4.07: 0x417510
int CMessageDlg::DoModal()
  {
  CString strValue;
  strValue.Format("%i",m_nTextID);
  // Switched off: as if OK
  if (!AfxGetApp()->GetProfileInt("ShowDlgs",strValue,1))
    return IDOK;
  int iResult=CDialog::DoModal();
  AfxGetApp()->WriteProfileInt("ShowDlgs",strValue,!m_bDontShow);
  return iResult;
  }

// 4.07: 0x4175b1
void CMessageDlg::OnPaint()
  {
  CPaintDC dc(this);
  CRect rect; m_ctlIcon.GetWindowRect(&rect); ScreenToClient(&rect);
  ImageList_Draw(m_pApp->m_imlIcons.m_hImageList,3,dc.GetSafeHdc(),rect.left,rect.top,ILD_TRANSPARENT);
  }

// 4.07: 0x41763b
BOOL CMessageDlg::OnEraseBkgnd(CDC *pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x417651
void CMessageDlg::OnCancel()
  {
  // Keeps the check box value
  UpdateData(TRUE);
  CDialog::OnCancel();
  }
