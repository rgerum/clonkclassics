/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* "Errors on round execution" (dialog 135): shows Clonk4.log after the
   engine failed (exit code 0). CMainDlg::ShowErrorLog fills m_strLog. */

#pragma once

#include "stdafx.h"
#include "resource.h"

// 4.07: sizeof 0x60, vtable 0x457ad0. Stack object in CMainDlg::ShowErrorLog.
class CErrorDlg : public CDialog
  {
  public:
    CErrorDlg(CWnd *pParent=NULL); // 4.07: 0x40daf4
    virtual ~CErrorDlg(); // 4.07: 0x40d427 (scalar deleting 0x40db49)
  public:
    //{{AFX_DATA(CErrorDlg)
    enum { IDD = IDD_ERROR };
    CString m_strLog; // +0x5c edit 1163
    //}}AFX_DATA
  protected:
    //{{AFX_VIRTUAL(CErrorDlg)
    virtual void DoDataExchange(CDataExchange *pDX); // 4.07: 0x40db65 (DDX_Text 1163)
    //}}AFX_VIRTUAL
    //{{AFX_MSG(CErrorDlg)
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x457ab0 (empty), GetMessageMap 0x40db7a
  };
