/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CGameRulesPage: round options tab "Game" (dialog 130): game mode,
   elimination, rule set, realism and the cooperative goal (none, Goldmine,
   Monsterkill, economy score, extended). SaveScenario writes the goal into
   C4Scenario.Game (Goldmine = ClearObjects 'GOLD' + ClearMaterial "Gold"
   150, Monsterkill = ClearObjects 'MONS', Economy = ValueGain >= 100) after
   resetting the goal fields (0x41d2f0). "Extended" sets app+0x39bc, which
   enables the goal lists of the Pro page.

   4.07: vtable 0x457110, base CDialog, sizeof 0x758 (CMainDlg+0x65c). The
   MFC inlines CEdit::SetMargins (0x40a0ff) and CSpinButtonCtrl::SetRange
   (0x40a122) were emitted out of line after this class's code; the scalar
   deleting destructors of CStatic (0x4067a6), CEdit (0x4067c2) and
   CSpinButtonCtrl (0x4067de) in the Disasters page's file. */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "Dib.h"
#include "SkinControls.h"

class CClonkApp;

class CGameRulesPage : public CDialog
  {
  // Construction
  public:
    CGameRulesPage(CWnd* pParent = NULL); // 4.07: 0x409214
    virtual ~CGameRulesPage(); // 4.07: 0x4094a3 (scalar deleting 0x409487)

  // Dialog Data
  public:
    //{{AFX_DATA(CGameRulesPage)
    enum { IDD = IDD_GAMERULES };
    CTransparentButton m_btnShareScore;    // +0x5c 1386 'Share cooperative score'
    CSpinButtonCtrl m_spnValueGain;        // +0x98 1135
    CEdit m_edtValueGain;                  // +0xd4 1134
    CStatic m_stcRulesIcon;                // +0x110 1147
    CStatic m_stcEliminationIcon;          // +0x14c 1127
    CStatic m_stcRealismIcon;              // +0x188 1144
    CStatic m_stcModeIcon;                 // +0x1c4 1139
    CStatic m_stcGoalIcon;                 // +0x200 1132
    CTransparentStatic m_stcRealism;       // +0x23c 1146 'Realism:'
    CTransparentButton m_btnSnowIn;        // +0x278 1145 'Structures snow in'
    CTransparentButton m_btnNeedEnergy;    // +0x2b4 1143 'Machines demand energy'
    CTransparentButton m_btnNeedMaterial;  // +0x2f0 1142 'Construction demands material'
    CTransparentButton m_btnNoGoal;        // +0x32c 1131 'No goal'
    CTransparentButton m_btnGoldmine;      // +0x368 1129 'Goldmine'
    CTransparentButton m_btnMonsterkill;   // +0x3a4 1130 'Monsterkill'
    CTransparentButton m_btnEconomy;       // +0x3e0 1133 'Economy score:'
    CTransparentButton m_btnExtended;      // +0x41c 1368 'Extended'
    CTransparentStatic m_stcGoal;          // +0x458 1136 'Cooperative/single game goal:'
    CTransparentButton m_btnSurrender;     // +0x494 1150 'Surrender is allow'
    CTransparentStatic m_stcRuleSet;       // +0x4d0 1149 'Rule set:'
    CTransparentStatic m_stcElimination;   // +0x50c 1128 'Player elimination:'
    CTransparentStatic m_stcGameMode;      // +0x548 1140 'Game mode:'
    CTransparentButton m_btnKillCaptain;   // +0x584 1124 'Kill the captain'
    CTransparentButton m_btnEliminateCrew; // +0x5c0 1125 'Eliminate crew'
    CTransparentButton m_btnCaptureFlag;   // +0x5fc 1126 'Capture the flag'
    CTransparentButton m_btnRemoveFlag;    // +0x638 1148 'Flag is removeable'
    CTransparentButton m_btnCooperative;   // +0x674 1137 '&Cooperative/single'
    CTransparentButton m_btnMelee;         // +0x6b0 1138 '&Melee'
    CTransparentButton m_btnTeamwork;      // +0x6ec 1141 'Melee &teamwork'
    int m_iElimination;                    // +0x728 DDX_Radio 1124 Game.Elimination (C4Scenario+0x320)
    int m_iMode;                           // +0x72c DDX_Radio 1137 Game.Mode (+0x31c)
    int m_iCooperativeGoal;                // +0x730 DDX_Radio 1131 (+0x738): 0 none, 1 Goldmine, 2 Monsterkill, 3 Economy, 4 Extended
    BOOL m_fSurrender;                     // +0x734 1150 Game.EnableSurrender (+0x328)
    BOOL m_fNeedMaterial;                  // +0x738 1142 Realism.ConstructionNeedsMaterial (+0x3360)
    BOOL m_fNeedEnergy;                    // +0x73c 1143 Realism.StructuresNeedEnergy (+0x3368)
    BOOL m_fRemoveFlag;                    // +0x740 1148 Game.EnableRemoveFlag (+0x324)
    BOOL m_fSnowIn;                        // +0x744 1145 Realism.StructuresSnowIn (+0x336c)
    int m_iValueGain;                      // +0x748 DDX_Text 1134 Game.ValueGain (+0x3f4)
    BOOL m_fShareScore;                    // +0x74c 1386 Game.AverageScore (+0x32c)
    //}}AFX_DATA
    CClonkApp *m_pApp;                     // +0x750
    CDib *m_pBackground;                   // +0x754 app+0x14c

  // Operations
  public:
    void LoadScenario(); // 4.07: 0x409d0d
    void SaveScenario(); // 4.07: 0x409de4 UpdateData(TRUE), members -> scenario, goals
    // 4.07: 0x409f77 goal radios 1129-1133 (1368 only in Pro), the economy edit/spin
    // when "Economy score" is checked
    void EnableGoalControls(bool fEnable);

  // Overrides
    //{{AFX_VIRTUAL(CGameRulesPage)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x40967f
    //}}AFX_VIRTUAL

  // Implementation
  protected:
    //{{AFX_MSG(CGameRulesPage)
    virtual BOOL OnInitDialog(); // 4.07: 0x40994b EM_SETMARGINS on 1134, spin 1135 range 100..30000
    virtual void OnOK();     // 4.07: 0x40c2cc (empty, shared)
    virtual void OnCancel(); // 4.07: 0x40c2cc (empty, shared)
    afx_msg void OnPaint(); // 4.07: 0x409c24 images 4,5,2,6,7 of app+0x17c into 1139/1127/1132/1147/1144 (helper 0x41b498)
    afx_msg BOOL OnEraseBkgnd(CDC* pDC); // 4.07: 0x409cf7
    afx_msg void OnCooperative(); // 4.07: 0x409f4b BN_CLICKED 1137
    afx_msg void OnMelee(); // 4.07: 0x409f61 BN_CLICKED 1138 and 1141
    afx_msg void OnGoalPlain(); // 4.07: 0x40a064 BN_CLICKED 1131/1129/1130
    afx_msg void OnEconomyScore(); // 4.07: 0x40a090 BN_CLICKED 1133
    afx_msg void OnExtended(); // 4.07: 0x40a0bc BN_CLICKED 1368: app+0x39bc = 1
    afx_msg void OnKillFocusValueGain(); // 4.07: 0x40a0e8 EN_KILLFOCUS 1134: BoundEditValue(100, 30000)
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x456fe8, GetMessageMap 0x409945
  };
