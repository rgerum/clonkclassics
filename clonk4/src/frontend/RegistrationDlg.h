/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* Registration dialogs: Clonk 4 registration (dialog 149), extension pack
   registration (dialog 150), and the class of dialog 162, a registration
   code generator that is linked in but never created. */

#pragma once

#include "stdafx.h"
#include "resource.h"

// 4.07: sizeof 0x64, vtable 0x459318. CMainDlg::OnRegister checks the code
// against CalcRegistrationCode(name, "Monsterangriff").
class CRegistrationDlg : public CDialog
  {
  public:
    CRegistrationDlg(CWnd *pParent=NULL); // 4.07: 0x41774e (m_strName = GetUserName)
    virtual ~CRegistrationDlg(); // 4.07: 0x410185 (scalar deleting 0x4177d5)
  public:
    //{{AFX_DATA(CRegistrationDlg)
    enum { IDD = IDD_REGISTRATION };
    CString m_strCode; // +0x5c edit 1318, DDV_MaxChars 10
    CString m_strName; // +0x60 edit 1320
    //}}AFX_DATA
  protected:
    //{{AFX_VIRTUAL(CRegistrationDlg)
    virtual void DoDataExchange(CDataExchange *pDX); // 4.07: 0x4177f1
    //}}AFX_VIRTUAL
    //{{AFX_MSG(CRegistrationDlg)
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4592f8 (empty), GetMessageMap 0x417827
  };

// 4.07: sizeof 0x60, vtable 0x459220. The code is appended to the profile
// value AddOnRegCodes.
class CExtensionRegDlg : public CDialog
  {
  public:
    CExtensionRegDlg(CWnd *pParent=NULL); // 4.07: 0x417664
    virtual ~CExtensionRegDlg(); // 4.07: 0x4104ee (scalar deleting 0x4176b9)
  public:
    //{{AFX_DATA(CExtensionRegDlg)
    enum { IDD = IDD_EXTENSIONREG };
    CString m_strCode; // +0x5c edit 1006, DDV_MaxChars 10
    //}}AFX_DATA
  protected:
    //{{AFX_VIRTUAL(CExtensionRegDlg)
    virtual void DoDataExchange(CDataExchange *pDX); // 4.07: 0x4176d5
    //}}AFX_VIRTUAL
    //{{AFX_MSG(CExtensionRegDlg)
    afx_msg void OnHelp(); // 4.07: 0x4176fe (BN_CLICKED 1369: WinHelp("Extension packs" 57506, HELP_KEY))
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4591e8, GetMessageMap 0x4176f8
  };

// 4.07: dialog 162. Only its message map (0x459760) and handler are linked;
// no vtable, constructor or GetMessageMap refers to it, so it is never
// created. The layout beyond CDialog is unknown. 4.07?: the class name.
class CRegCodeDlg : public CDialog
  {
  public:
    enum { IDD = IDD_REGCODE };
  protected:
    //{{AFX_MSG(CRegCodeDlg)
    // EN_CHANGE on 1380/1382: reads both edits, computes the codes with
    // ScrambleString/UnscrambleString and writes them to 1381, 1385 and 1383
    afx_msg void OnChangeEdit(); // 4.07: 0x418f9b
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x459760 (orphan)
  };
