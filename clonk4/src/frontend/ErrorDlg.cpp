/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* "Errors on round execution" (dialog 135): the engine's Clonk4.log. */

#include "stdafx.h"
#include "ErrorDlg.h"

// 4.07: 0x40daf4
CErrorDlg::CErrorDlg(CWnd *pParent)
  : CDialog(CErrorDlg::IDD, pParent)
  {
  //{{AFX_DATA_INIT(CErrorDlg)
  m_strLog = _T("");
  //}}AFX_DATA_INIT
  }

// 4.07: 0x40d427
CErrorDlg::~CErrorDlg()
  {
  }

// 4.07: 0x40db65
void CErrorDlg::DoDataExchange(CDataExchange *pDX)
  {
  //{{AFX_DATA_MAP(CErrorDlg)
  DDX_Text(pDX,IDC_ERROR_LOG,m_strLog);
  //}}AFX_DATA_MAP
  }

// 4.07: 0x457ab0 (base CDialog, no entries)
BEGIN_MESSAGE_MAP(CErrorDlg, CDialog)
  //{{AFX_MSG_MAP(CErrorDlg)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()
