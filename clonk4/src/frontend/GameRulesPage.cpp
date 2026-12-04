/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CGameRulesPage: round options tab "Game" */

#include "stdafx.h"
#include "GameRulesPage.h"
#include "ClonkApp.h"
#include "FrontendUtil.h"

#include <Standard.h>

// 4.07: 0x409214
CGameRulesPage::CGameRulesPage(CWnd* pParent /*=NULL*/)
  : CDialog(CGameRulesPage::IDD, pParent)
  {
  m_pApp=(CClonkApp*)AfxGetApp();
  //{{AFX_DATA_INIT(CGameRulesPage)
  m_iElimination = 0;
  m_iMode = 0;
  m_iCooperativeGoal = 0;
  m_fSurrender = FALSE;
  m_fNeedMaterial = FALSE;
  m_fNeedEnergy = FALSE;
  m_fRemoveFlag = FALSE;
  m_fSnowIn = FALSE;
  m_iValueGain = 0;
  m_fShareScore = FALSE;
  //}}AFX_DATA_INIT
  m_pBackground=&m_pApp->m_dibTab;
  }

// 4.07: 0x4094a3
CGameRulesPage::~CGameRulesPage()
  {
  }

// 4.07: 0x40967f
void CGameRulesPage::DoDataExchange(CDataExchange* pDX)
  {
  //{{AFX_DATA_MAP(CGameRulesPage)
  DDX_Control(pDX, IDC_GAME_AVERAGESCORE, m_btnShareScore);
  DDX_Control(pDX, IDC_GAME_VALUEGAIN_SPIN, m_spnValueGain);
  DDX_Control(pDX, IDC_GAME_VALUEGAIN, m_edtValueGain);
  DDX_Control(pDX, IDC_GAME_RULES_ICON, m_stcRulesIcon);
  DDX_Control(pDX, IDC_GAME_ELIMINATION_ICON, m_stcEliminationIcon);
  DDX_Control(pDX, IDC_GAME_REALISM_ICON, m_stcRealismIcon);
  DDX_Control(pDX, IDC_GAME_MODE_ICON, m_stcModeIcon);
  DDX_Control(pDX, IDC_GAME_GOAL_ICON, m_stcGoalIcon);
  DDX_Control(pDX, IDC_GAME_REALISM_LABEL, m_stcRealism);
  DDX_Control(pDX, IDC_GAME_SNOWIN, m_btnSnowIn);
  DDX_Control(pDX, IDC_GAME_NEEDENERGY, m_btnNeedEnergy);
  DDX_Control(pDX, IDC_GAME_NEEDMATERIAL, m_btnNeedMaterial);
  DDX_Control(pDX, IDC_GAME_NOGOAL, m_btnNoGoal);
  DDX_Control(pDX, IDC_GAME_GOLDMINE, m_btnGoldmine);
  DDX_Control(pDX, IDC_GAME_MONSTERKILL, m_btnMonsterkill);
  DDX_Control(pDX, IDC_GAME_ECONOMY, m_btnEconomy);
  DDX_Control(pDX, IDC_GAME_EXTENDED, m_btnExtended);
  DDX_Control(pDX, IDC_GAME_GOAL_LABEL, m_stcGoal);
  DDX_Control(pDX, IDC_GAME_SURRENDER, m_btnSurrender);
  DDX_Control(pDX, IDC_GAME_RULES_LABEL, m_stcRuleSet);
  DDX_Control(pDX, IDC_GAME_ELIMINATION_LABEL, m_stcElimination);
  DDX_Control(pDX, IDC_GAME_MODE_LABEL, m_stcGameMode);
  DDX_Control(pDX, IDC_GAME_KILLCAPTAIN, m_btnKillCaptain);
  DDX_Control(pDX, IDC_GAME_ELIMINATECREW, m_btnEliminateCrew);
  DDX_Control(pDX, IDC_GAME_CAPTUREFLAG, m_btnCaptureFlag);
  DDX_Control(pDX, IDC_GAME_REMOVEFLAG, m_btnRemoveFlag);
  DDX_Control(pDX, IDC_GAME_COOPERATIVE, m_btnCooperative);
  DDX_Control(pDX, IDC_GAME_MELEE, m_btnMelee);
  DDX_Control(pDX, IDC_GAME_TEAMWORK, m_btnTeamwork);
  DDX_Radio(pDX, IDC_GAME_KILLCAPTAIN, m_iElimination);
  DDX_Radio(pDX, IDC_GAME_COOPERATIVE, m_iMode);
  DDX_Radio(pDX, IDC_GAME_NOGOAL, m_iCooperativeGoal);
  DDX_Check(pDX, IDC_GAME_SURRENDER, m_fSurrender);
  DDX_Check(pDX, IDC_GAME_NEEDMATERIAL, m_fNeedMaterial);
  DDX_Check(pDX, IDC_GAME_NEEDENERGY, m_fNeedEnergy);
  DDX_Check(pDX, IDC_GAME_REMOVEFLAG, m_fRemoveFlag);
  DDX_Check(pDX, IDC_GAME_SNOWIN, m_fSnowIn);
  DDX_Text(pDX, IDC_GAME_VALUEGAIN, m_iValueGain);
  DDX_Check(pDX, IDC_GAME_AVERAGESCORE, m_fShareScore);
  //}}AFX_DATA_MAP
  }

// 4.07: map 0x456fe8
BEGIN_MESSAGE_MAP(CGameRulesPage, CDialog)
  //{{AFX_MSG_MAP(CGameRulesPage)
  ON_WM_PAINT()
  ON_WM_ERASEBKGND()
  ON_BN_CLICKED(IDC_GAME_COOPERATIVE, OnCooperative)
  ON_BN_CLICKED(IDC_GAME_MELEE, OnMelee)
  ON_BN_CLICKED(IDC_GAME_TEAMWORK, OnMelee)
  ON_BN_CLICKED(IDC_GAME_NOGOAL, OnGoalPlain)
  ON_BN_CLICKED(IDC_GAME_ECONOMY, OnEconomyScore)
  ON_BN_CLICKED(IDC_GAME_GOLDMINE, OnGoalPlain)
  ON_BN_CLICKED(IDC_GAME_MONSTERKILL, OnGoalPlain)
  ON_BN_CLICKED(IDC_GAME_EXTENDED, OnExtended)
  ON_EN_KILLFOCUS(IDC_GAME_VALUEGAIN, OnKillFocusValueGain)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x40994b
BOOL CGameRulesPage::OnInitDialog()
  {
  CDialog::OnInitDialog();
  m_stcGameMode.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnCooperative.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnMelee.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnTeamwork.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcElimination.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnKillCaptain.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnEliminateCrew.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnCaptureFlag.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcGoal.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnGoldmine.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnNoGoal.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnMonsterkill.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnExtended.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnEconomy.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_edtValueGain.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcRuleSet.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnRemoveFlag.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnSurrender.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcRealism.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnNeedMaterial.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnNeedEnergy.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnSnowIn.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnShareScore.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_edtValueGain.SetMargins(3,3);
  m_spnValueGain.SetRange(100,30000);
  return TRUE;
  }

// 4.07: 0x40c2cc (the empty function shared by the pages)
void CGameRulesPage::OnOK()
  {
  }

// 4.07: 0x40c2cc
void CGameRulesPage::OnCancel()
  {
  }

// 4.07: 0x409c24
void CGameRulesPage::OnPaint()
  {
  CPaintDC dc(this);
  DrawImageListIcon(&m_pApp->m_imlIcons,&dc,&m_stcModeIcon,4);
  DrawImageListIcon(&m_pApp->m_imlIcons,&dc,&m_stcEliminationIcon,5);
  DrawImageListIcon(&m_pApp->m_imlIcons,&dc,&m_stcGoalIcon,2);
  DrawImageListIcon(&m_pApp->m_imlIcons,&dc,&m_stcRulesIcon,6);
  DrawImageListIcon(&m_pApp->m_imlIcons,&dc,&m_stcRealismIcon,7);
  }

// 4.07: 0x409cf7
BOOL CGameRulesPage::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x409d0d
void CGameRulesPage::LoadScenario()
  {
  C4Scenario &rScenario=m_pApp->m_EditRound;
  m_iMode=rScenario.Game.Mode;
  m_iElimination=rScenario.Game.Elimination;
  m_fRemoveFlag=rScenario.Game.EnableRemoveFlag;
  m_fSurrender=rScenario.Game.EnableSurrender;
  m_fShareScore=rScenario.Game.AverageScore;
  m_fNeedMaterial=rScenario.Realism.ConstructionNeedsMaterial;
  m_fNeedEnergy=rScenario.Realism.StructuresNeedEnergy;
  m_fSnowIn=rScenario.Realism.StructuresSnowIn;
  m_iCooperativeGoal=rScenario.Game.CooperativeGoal;
  m_iValueGain=rScenario.Game.ValueGain;
  UpdateData(FALSE);
  // Goals and the shared score only for a cooperative round
  EnableGoalControls(m_iMode==C4S_Cooperative);
  m_btnShareScore.EnableWindow(m_iMode==C4S_Cooperative);
  m_pApp->m_fExtendedGoals = (m_iCooperativeGoal==C4S_Extended);
  // 4.07: here a call to the empty 0x41051f (CMainDlg::OnDeveloperCommand,
  // COMDAT-folded; a removed debug call) followed
  }

// 4.07: 0x409de4
void CGameRulesPage::SaveScenario()
  {
  C4Scenario &rScenario=m_pApp->m_EditRound;
  UpdateData(TRUE);
  rScenario.Game.Mode=m_iMode;
  rScenario.Game.Elimination=m_iElimination;
  rScenario.Game.EnableRemoveFlag=m_fRemoveFlag;
  rScenario.Game.EnableSurrender=m_fSurrender;
  rScenario.Game.AverageScore=m_fShareScore;
  rScenario.Realism.ConstructionNeedsMaterial=m_fNeedMaterial;
  rScenario.Realism.StructuresNeedEnergy=m_fNeedEnergy;
  rScenario.Realism.StructuresSnowIn=m_fSnowIn;
  // The cooperative goal is written into the game goal fields
  if (rScenario.Game.Mode==C4S_Cooperative)
    switch (m_iCooperativeGoal)
      {
      case C4S_NoGoal:
        rScenario.Game.ClearCooperativeGoals();
        rScenario.Game.CooperativeGoal=m_iCooperativeGoal;
        break;
      case C4S_Goldmine:
        rScenario.Game.ClearCooperativeGoals();
        rScenario.Game.CooperativeGoal=m_iCooperativeGoal;
        rScenario.Game.ClearObjects.SetIDCount(C4Id("GOLD"),0,TRUE);
        rScenario.Game.ClearMaterial.Set("Gold",150);
        break;
      case C4S_Monsterkill:
        rScenario.Game.ClearCooperativeGoals();
        rScenario.Game.CooperativeGoal=m_iCooperativeGoal;
        rScenario.Game.ClearObjects.SetIDCount(C4Id("MONS"),0,TRUE);
        break;
      case C4S_ValueGain:
        rScenario.Game.ClearCooperativeGoals();
        rScenario.Game.CooperativeGoal=m_iCooperativeGoal;
        rScenario.Game.ValueGain=Max(m_iValueGain,100);
        break;
      case C4S_Extended:
        // The goal lists are edited on the Pro page
        rScenario.Game.CooperativeGoal=C4S_Extended;
        break;
      }
  else
    rScenario.Game.ClearCooperativeGoals();
  }

// 4.07: 0x409f4b
void CGameRulesPage::OnCooperative()
  {
  EnableGoalControls(true);
  m_btnShareScore.EnableWindow(TRUE);
  }

// 4.07: 0x409f61
void CGameRulesPage::OnMelee()
  {
  EnableGoalControls(false);
  m_btnShareScore.EnableWindow(FALSE);
  }

// 4.07: 0x409f77
void CGameRulesPage::EnableGoalControls(bool fEnable)
  {
  // Below Pro, an extended goal (set in Pro) cannot be changed
  if (m_pApp->m_iUserMode<2)
    if (m_btnExtended.SendMessage(BM_GETCHECK,0,0))
      fEnable=false;
  m_btnNoGoal.EnableWindow(fEnable);
  m_btnGoldmine.EnableWindow(fEnable);
  m_btnMonsterkill.EnableWindow(fEnable);
  m_btnEconomy.EnableWindow(fEnable);
  if (m_pApp->m_iUserMode<2)
    m_btnExtended.EnableWindow(FALSE);
  else
    m_btnExtended.EnableWindow(fEnable);
  m_edtValueGain.EnableWindow(fEnable && m_btnEconomy.SendMessage(BM_GETCHECK,0,0));
  m_spnValueGain.EnableWindow(fEnable && m_btnEconomy.SendMessage(BM_GETCHECK,0,0));
  }

// 4.07: 0x40a064
void CGameRulesPage::OnGoalPlain()
  {
  m_edtValueGain.EnableWindow(FALSE);
  m_spnValueGain.EnableWindow(FALSE);
  m_pApp->m_fExtendedGoals=false;
  }

// 4.07: 0x40a090
void CGameRulesPage::OnEconomyScore()
  {
  m_edtValueGain.EnableWindow(TRUE);
  m_spnValueGain.EnableWindow(TRUE);
  m_pApp->m_fExtendedGoals=false;
  }

// 4.07: 0x40a0bc
void CGameRulesPage::OnExtended()
  {
  m_edtValueGain.EnableWindow(FALSE);
  m_spnValueGain.EnableWindow(FALSE);
  m_pApp->m_fExtendedGoals=true;
  }

// 4.07: 0x40a0e8
void CGameRulesPage::OnKillFocusValueGain()
  {
  BoundEditValue(&m_edtValueGain,100,30000);
  }
