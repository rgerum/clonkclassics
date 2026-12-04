/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* "Player promotion": shown after a round for every promoted player
   ('%s is promoted to %s. Congratulations!'), with a comment edit that
   CMainDlg::EvaluateRound copies into the player's comment. */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "SkinControls.h"
#include "Dib.h"

class CClonkApp;

// 4.07: vtable 0x458d68, sizeof 0x16c
class CPromotionDlg : public CDialog
  {
  public:
    CPromotionDlg(CWnd* pParent = NULL); // 4.07: 0x415f2a (background bitmap 0xa3)
    virtual ~CPromotionDlg(); // 4.07: 0x40f54c (scalar deleting 0x41600b)
  public:
    //{{AFX_DATA(CPromotionDlg)
    enum { IDD = IDD_PROMOTION };
    CBitmapButtonEx    m_btnOK;      // +0x5c  IDOK
    CTransparentStatic m_stcText;    // +0x9c  1314
    CTransparentStatic m_stc1313;    // +0xd8  1313
    CEdit              m_edtComment; // +0x114 1312
    CString m_strComment;            // +0x150 1312 (DDV_MaxChars)
    CString m_strText;               // +0x154 1314
    //}}AFX_DATA
    CClonkApp *m_pApp;               // +0x158
    CDib m_dibBackground;            // +0x15c bitmap 0xa3
  //{{AFX_VIRTUAL(CPromotionDlg)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x416027
  //}}AFX_VIRTUAL
  protected:
    //{{AFX_MSG(CPromotionDlg)
    virtual BOOL OnInitDialog();         // 4.07: 0x4160aa fonts, EM_SETMARGINS
    afx_msg BOOL OnEraseBkgnd(CDC* pDC); // 4.07: 0x41614f stretches m_dibBackground over the dialog
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x458d30, GetMessageMap 0x4160a4
  };
