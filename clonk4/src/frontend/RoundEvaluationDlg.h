/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* "Round evaluation": after a round that ended normally, the round title
   and time and, for each of the up to four participants, the portrait,
   the round's value, bonus, level and score, with a Properties button.

   4.07: created on the stack by CMainDlg::ShowRoundEvaluation (0x40f5de),
   which fills m_pPlayer and m_pRoster. Texts: 'Round: %s'
   (LastRound.Title), 'Time: %s' (TimeString(LastRound.Duration)), per
   player '%s\n%s\n\nValue: %d\nBonus: %d\nLevel: %d%%\n\nScore: %d'. */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "SkinControls.h"

class CClonkApp;
class CDib;
class CPlayerInfo;
class CPlayerRosterPage;

// 4.07: vtable 0x4594a0, sizeof 0x410
class CRoundEvaluationDlg : public CDialog
  {
  public:
    CRoundEvaluationDlg(CWnd* pParent = NULL); // 4.07: 0x41782d
    virtual ~CRoundEvaluationDlg(); // 4.07: 0x40f69f (scalar deleting 0x41798c)
  public:
    //{{AFX_DATA(CRoundEvaluationDlg)
    enum { IDD = IDD_ROUNDEVALUATION };
    CBitmapButtonEx    m_btnProperties1; // +0x5c  1110
    CBitmapButtonEx    m_btnProperties2; // +0x9c  1113
    CBitmapButtonEx    m_btnProperties3; // +0xdc  1116
    CBitmapButtonEx    m_btnProperties4; // +0x11c 1119
    CBitmapButtonEx    m_btnOK;          // +0x15c IDOK
    CTransparentStatic m_stcRound;       // +0x19c 1123
    CTransparentStatic m_stcPlayer4;     // +0x1d8 1121
    CTransparentStatic m_stcPlayer3;     // +0x214 1118
    CTransparentStatic m_stcPlayer2;     // +0x250 1115
    CTransparentStatic m_stcPlayer1;     // +0x28c 1112
    CStatic            m_ctlPortrait4;   // +0x2c8 1120
    CStatic            m_ctlPortrait3;   // +0x304 1117
    CStatic            m_ctlPortrait2;   // +0x340 1114
    CStatic            m_ctlPortrait1;   // +0x37c 1111
    CTransparentStatic m_stcTime;        // +0x3b8 1122
    //}}AFX_DATA
    CPlayerInfo *m_pPlayer[4];           // +0x3f4 participants (NULL = unused slot)
    CPlayerRosterPage *m_pRoster;        // +0x404 for the Properties buttons
    CClonkApp *m_pApp;                   // +0x408
    CDib *m_pBackground;                 // +0x40c &app->m_dibBackground (+0x16c)
  //{{AFX_VIRTUAL(CRoundEvaluationDlg)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x4179a8
  //}}AFX_VIRTUAL
  protected:
    //{{AFX_MSG(CRoundEvaluationDlg)
    virtual BOOL OnInitDialog();         // 4.07: 0x417ac3
    afx_msg void OnPaint();              // 4.07: 0x417e56 portraits
    afx_msg BOOL OnEraseBkgnd(CDC* pDC); // 4.07: 0x417f44
    afx_msg void OnProperties1();        // 4.07: 0x417f5a BN_CLICKED 1110: m_pRoster->EditPlayer(m_pPlayer[0], this)
    afx_msg void OnProperties2();        // 4.07: 0x417f6d BN_CLICKED 1113
    afx_msg void OnProperties3();        // 4.07: 0x417f80 BN_CLICKED 1116
    afx_msg void OnProperties4();        // 4.07: 0x417f93 BN_CLICKED 1119
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4593f0, GetMessageMap 0x417abd
  };
