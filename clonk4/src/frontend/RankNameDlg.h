/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* "New rank name": asked by CMainDlg::EvaluateRound when a player reaches a
   rank that has no name yet. The name is stored with C4RankSystem::Check
   (registry "Rank%03d") and copied into C4PlayerInfoCore::RankName; an
   empty name becomes "New Rank" (57354). */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "SkinControls.h"

class CClonkApp;
class CDib;

// 4.07: vtable 0x457e88, sizeof 0x120
class CRankNameDlg : public CDialog
  {
  public:
    CRankNameDlg(CWnd* pParent = NULL); // 4.07: 0x410520
    virtual ~CRankNameDlg(); // 4.07: 0x40f4e7 (scalar deleting 0x4105c0)
  public:
    //{{AFX_DATA(CRankNameDlg)
    enum { IDD = IDD_RANKNAME };
    CTransparentStatic m_stcText; // +0x5c  1203
    CBitmapButtonEx    m_btnOK;   // +0x98  IDOK
    CEdit              m_edtName; // +0xd8  1202
    CString m_strName;            // +0x114 1202 (DDV_MaxChars 30)
    //}}AFX_DATA
    CClonkApp *m_pApp;            // +0x118
    CDib *m_pBackground;          // +0x11c &app->m_dibBackground (+0x16c)
  //{{AFX_VIRTUAL(CRankNameDlg)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x4105dc
  //}}AFX_VIRTUAL
  protected:
    //{{AFX_MSG(CRankNameDlg)
    virtual BOOL OnInitDialog();         // 4.07: 0x410639 fonts, EM_SETMARGINS 3,3
    afx_msg BOOL OnEraseBkgnd(CDC* pDC); // 4.07: 0x4106c0
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x457e50, GetMessageMap 0x410633
  };
