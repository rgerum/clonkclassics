/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* Registration (dialog 149), extension pack registration (dialog 150),
   and the handler of dialog 162 (a registration code generator that is
   never created). */

#include "stdafx.h"
#include "RegistrationDlg.h"
#include "FrontendUtil.h"

//--------------------------------- CRegistrationDlg ------------------------------

// 4.07: 0x41774e
CRegistrationDlg::CRegistrationDlg(CWnd *pParent)
  : CDialog(CRegistrationDlg::IDD, pParent)
  {
  // The login name as the default registration name
  char szUserName[0x20];
  szUserName[0]=0; // Port: 4.07 leaves the buffer uninitialized if GetUserName fails
  DWORD dwSize=0x1e;
  GetUserName(szUserName,&dwSize);
  //{{AFX_DATA_INIT(CRegistrationDlg)
  m_strName = szUserName;
  m_strCode = _T("");
  //}}AFX_DATA_INIT
  }

// 4.07: 0x410185
CRegistrationDlg::~CRegistrationDlg()
  {
  }

// 4.07: 0x4177f1
void CRegistrationDlg::DoDataExchange(CDataExchange *pDX)
  {
  //{{AFX_DATA_MAP(CRegistrationDlg)
  DDX_Text(pDX,IDC_REG_CODE,m_strCode);
  DDV_MaxChars(pDX,m_strCode,10);
  DDX_Text(pDX,IDC_REG_NAME,m_strName);
  //}}AFX_DATA_MAP
  }

// 4.07: 0x4592f8 (base CDialog, no entries)
BEGIN_MESSAGE_MAP(CRegistrationDlg, CDialog)
  //{{AFX_MSG_MAP(CRegistrationDlg)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

//--------------------------------- CExtensionRegDlg ------------------------------

// 4.07: 0x417664
CExtensionRegDlg::CExtensionRegDlg(CWnd *pParent)
  : CDialog(CExtensionRegDlg::IDD, pParent)
  {
  //{{AFX_DATA_INIT(CExtensionRegDlg)
  m_strCode = _T("");
  //}}AFX_DATA_INIT
  }

// 4.07: 0x4104ee
CExtensionRegDlg::~CExtensionRegDlg()
  {
  }

// 4.07: 0x4176d5
void CExtensionRegDlg::DoDataExchange(CDataExchange *pDX)
  {
  //{{AFX_DATA_MAP(CExtensionRegDlg)
  DDX_Text(pDX,IDC_EXTREG_CODE,m_strCode);
  DDV_MaxChars(pDX,m_strCode,10);
  //}}AFX_DATA_MAP
  }

// 4.07: 0x4591e8 (base CDialog)
BEGIN_MESSAGE_MAP(CExtensionRegDlg, CDialog)
  //{{AFX_MSG_MAP(CExtensionRegDlg)
  ON_BN_CLICKED(IDC_EXTREG_HELP, OnHelp)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x4176fe
void CExtensionRegDlg::OnHelp()
  {
  AfxGetApp()->WinHelp((DWORD_PTR)(LPCTSTR)LoadResString(IDS_HELP_EXTENSIONPACKS),HELP_KEY);
  }

//------------------------------------ CRegCodeDlg --------------------------------

// 4.07: 0x459760 (base CDialog). The orphan map of dialog 162: no
// GetMessageMap refers to it in 4.07.
BEGIN_MESSAGE_MAP(CRegCodeDlg, CDialog)
  //{{AFX_MSG_MAP(CRegCodeDlg)
  ON_EN_CHANGE(IDC_REGCODE_TEXT, OnChangeEdit)
  ON_EN_CHANGE(IDC_REGCODE_KEY, OnChangeEdit)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x418f9b
void CRegCodeDlg::OnChangeEdit()
  {
  CString strText,strKey,strScrambled,strUnscrambled;
  GetDlgItem(IDC_REGCODE_TEXT)->GetWindowText(strText);
  GetDlgItem(IDC_REGCODE_KEY)->GetWindowText(strKey);
  strScrambled=ScrambleString(strText,strKey);
  strUnscrambled=UnscrambleString(strText,strKey);
  GetDlgItem(IDC_REGCODE_SCRAMBLED)->SetWindowText(strScrambled);
  GetDlgItem(IDC_REGCODE_UNSCRAMBLED)->SetWindowText(strUnscrambled);
  GetDlgItem(IDC_REGCODE_CHECK)->SetWindowText(UnscrambleString(strScrambled,strKey));
  }
