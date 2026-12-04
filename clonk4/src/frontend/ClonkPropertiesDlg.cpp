/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* "Clonk Properties": name, rank icon and name, the physical values as bars
   and the skills of one crew member. CCrewPage::OnProperties fills the
   values and copies them back on OK. */

#include "stdafx.h"
#include "ClonkPropertiesDlg.h"
#include "ClonkApp.h"

// 4.07: 0x40574e
CClonkPropertiesDlg::CClonkPropertiesDlg(CWnd* pParent /*=NULL*/)
  : CDialog(CClonkPropertiesDlg::IDD, pParent)
  {
  m_pApp=(CClonkApp*)AfxGetApp();
  m_barEnergy.m_iMax=C4MaxPhysical;
  m_barWalk.m_iMax=C4MaxPhysical;
  m_barJump.m_iMax=C4MaxPhysical;
  m_barScale.m_iMax=C4MaxPhysical;
  m_barHangle.m_iMax=C4MaxPhysical;
  m_barDig.m_iMax=C4MaxPhysical;
  m_barSwim.m_iMax=C4MaxPhysical;
  m_barThrow.m_iMax=C4MaxPhysical;
  m_barPush.m_iMax=C4MaxPhysical;
  m_barFight.m_iMax=C4MaxPhysical;
  m_barMagic.m_iMax=C4MaxPhysical;
  m_barBreath.m_iMax=150000;
  m_pBackground=&m_pApp->m_dibBackground;
  //{{AFX_DATA_INIT(CClonkPropertiesDlg)
  m_strName = _T("");
  m_fCanConstruct = FALSE;
  m_fCanChop = FALSE;
  m_fCanDig = FALSE;
  m_fCanSwimDig = FALSE;
  m_fCanHangle = FALSE;
  m_fCanScale = FALSE;
  m_iRank = 0;
  m_strRankName = _T("");
  m_strPromotion = _T("");
  m_strType = _T("");
  //}}AFX_DATA_INIT
  }

// 4.07: 0x405b2c
CClonkPropertiesDlg::~CClonkPropertiesDlg()
  {
  }

// 4.07: 0x405df8
void CClonkPropertiesDlg::DoDataExchange(CDataExchange* pDX)
  {
  CDialog::DoDataExchange(pDX);
  //{{AFX_DATA_MAP(CClonkPropertiesDlg)
  DDX_Control(pDX, IDC_CLONK_TYPEEXPERIENCE, m_stcType);
  DDX_Control(pDX, IDC_CLONK_PROMOTION, m_stcPromotion);
  DDX_Control(pDX, IDC_CLONK_RANKICON, m_ctlRankIcon);
  DDX_Control(pDX, IDC_CLONK_RANKNAME, m_stcRankName);
  DDX_Control(pDX, IDC_CLONK_WALK_LABEL, m_stcWalk);
  DDX_Control(pDX, IDC_CLONK_THROW_LABEL, m_stcThrow);
  DDX_Control(pDX, IDC_CLONK_SWIM_LABEL, m_stcSwim);
  DDX_Control(pDX, IDC_CLONK_SCALE_LABEL, m_stcScale);
  DDX_Control(pDX, IDC_CLONK_PUSH_LABEL, m_stcPush);
  DDX_Control(pDX, IDC_CLONK_MAGIC_LABEL, m_stcMagic);
  DDX_Control(pDX, IDC_CLONK_JUMP_LABEL, m_stcJump);
  DDX_Control(pDX, IDC_CLONK_HANGLE_LABEL, m_stcHangle);
  DDX_Control(pDX, IDC_CLONK_FIGHT_LABEL, m_stcFight);
  DDX_Control(pDX, IDC_CLONK_DIG_LABEL, m_stcDig);
  DDX_Control(pDX, IDC_CLONK_WALK, m_barWalk);
  DDX_Control(pDX, IDC_CLONK_THROW, m_barThrow);
  DDX_Control(pDX, IDC_CLONK_SWIM, m_barSwim);
  DDX_Control(pDX, IDC_CLONK_SCALE, m_barScale);
  DDX_Control(pDX, IDC_CLONK_PUSH, m_barPush);
  DDX_Control(pDX, IDC_CLONK_MAGIC, m_barMagic);
  DDX_Control(pDX, IDC_CLONK_JUMP, m_barJump);
  DDX_Control(pDX, IDC_CLONK_HANGLE, m_barHangle);
  DDX_Control(pDX, IDC_CLONK_FIGHT, m_barFight);
  DDX_Control(pDX, IDC_CLONK_DIG, m_barDig);
  DDX_Control(pDX, IDC_CLONK_CANSCALE, m_chkScale);
  DDX_Control(pDX, IDC_CLONK_CANHANGLE, m_chkHangle);
  DDX_Control(pDX, IDC_CLONK_CANSWIMDIG, m_chkSwimDig);
  DDX_Control(pDX, IDC_CLONK_CANDIG, m_chkDig);
  DDX_Control(pDX, IDC_CLONK_CANCHOP, m_chkChop);
  DDX_Control(pDX, IDC_CLONK_CANCONSTRUCT, m_chkBuild);
  DDX_Control(pDX, IDC_CLONK_ENERGY_LABEL, m_stcEnergy);
  DDX_Control(pDX, IDC_CLONK_RANK_LABEL, m_stcRankLabel);
  DDX_Control(pDX, IDC_CLONK_SKILLS_LABEL, m_stcSkills);
  DDX_Control(pDX, IDC_CLONK_BREATH_LABEL, m_stcBreath);
  DDX_Control(pDX, IDC_CLONK_RANK, m_edtRank);
  DDX_Control(pDX, IDC_CLONK_NAME, m_edtName);
  DDX_Control(pDX, IDC_CLONK_ENERGY, m_barEnergy);
  DDX_Control(pDX, IDC_CLONK_BREATH, m_barBreath);
  DDX_Control(pDX, IDCANCEL, m_btnCancel);
  DDX_Control(pDX, IDOK, m_btnOK);
  DDX_Control(pDX, IDC_CLONK_RANK_SPIN, m_spnRank);
  DDX_Text(pDX, IDC_CLONK_NAME, m_strName);
  DDV_MaxChars(pDX, m_strName, 30);
  DDX_Check(pDX, IDC_CLONK_CANCONSTRUCT, m_fCanConstruct);
  DDX_Check(pDX, IDC_CLONK_CANCHOP, m_fCanChop);
  DDX_Check(pDX, IDC_CLONK_CANDIG, m_fCanDig);
  DDX_Check(pDX, IDC_CLONK_CANSWIMDIG, m_fCanSwimDig);
  DDX_Check(pDX, IDC_CLONK_CANHANGLE, m_fCanHangle);
  DDX_Check(pDX, IDC_CLONK_CANSCALE, m_fCanScale);
  DDX_Text(pDX, IDC_CLONK_RANK, m_iRank);
  DDX_Text(pDX, IDC_CLONK_RANKNAME, m_strRankName);
  DDX_Text(pDX, IDC_CLONK_PROMOTION, m_strPromotion);
  DDX_Text(pDX, IDC_CLONK_TYPEEXPERIENCE, m_strType);
  //}}AFX_DATA_MAP
  }

BEGIN_MESSAGE_MAP(CClonkPropertiesDlg, CDialog)
  //{{AFX_MSG_MAP(CClonkPropertiesDlg)
  ON_WM_ERASEBKGND()
  ON_WM_HELPINFO()
  ON_WM_PAINT()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x4061b4
BOOL CClonkPropertiesDlg::OnInitDialog()
  {
  CDialog::OnInitDialog();

  // Fonts
  m_stcType.SetFont(&m_pApp->m_fntNormal);
  m_stcPromotion.SetFont(&m_pApp->m_fntNormal);
  m_stcRankName.SetFont(&m_pApp->m_fntNormal);
  m_edtName.SetFont(&m_pApp->m_fntNormal);
  m_btnOK.SetFont(&m_pApp->m_fntNormal);
  m_btnCancel.SetFont(&m_pApp->m_fntNormal);
  m_chkScale.SetFont(&m_pApp->m_fntNormal);
  m_chkHangle.SetFont(&m_pApp->m_fntNormal);
  m_chkDig.SetFont(&m_pApp->m_fntNormal);
  m_chkSwimDig.SetFont(&m_pApp->m_fntNormal);
  m_chkBuild.SetFont(&m_pApp->m_fntNormal);
  m_chkChop.SetFont(&m_pApp->m_fntNormal);
  m_edtRank.SetFont(&m_pApp->m_fntNormal);
  m_stcRankLabel.SetFont(&m_pApp->m_fntNormal);
  m_stcSkills.SetFont(&m_pApp->m_fntNormal);
  m_stcEnergy.SetFont(&m_pApp->m_fntNormal);
  m_stcBreath.SetFont(&m_pApp->m_fntNormal);
  m_stcWalk.SetFont(&m_pApp->m_fntNormal);
  m_stcJump.SetFont(&m_pApp->m_fntNormal);
  m_stcScale.SetFont(&m_pApp->m_fntNormal);
  m_stcHangle.SetFont(&m_pApp->m_fntNormal);
  m_stcDig.SetFont(&m_pApp->m_fntNormal);
  m_stcSwim.SetFont(&m_pApp->m_fntNormal);
  m_stcThrow.SetFont(&m_pApp->m_fntNormal);
  m_stcPush.SetFont(&m_pApp->m_fntNormal);
  m_stcFight.SetFont(&m_pApp->m_fntNormal);
  m_stcMagic.SetFont(&m_pApp->m_fntNormal);

  m_edtName.SetMargins(3,3);

  m_spnRank.SetRange(0,20);

  // Bar colours: a gradient from red to green
  m_barEnergy.m_clrBar=m_barEnergy.m_clrFocus=RGB(0xff,0x00,0x23);
  m_barBreath.m_clrBar=m_barBreath.m_clrFocus=RGB(0xeb,0x00,0x37);
  m_barWalk.m_clrBar=m_barWalk.m_clrFocus=RGB(0xd7,0x00,0x4b);
  m_barJump.m_clrBar=m_barJump.m_clrFocus=RGB(0xc3,0x00,0x5f);
  m_barScale.m_clrBar=m_barScale.m_clrFocus=RGB(0xaf,0x00,0x73);
  m_barHangle.m_clrBar=m_barHangle.m_clrFocus=RGB(0x9b,0x00,0x87);
  m_barDig.m_clrBar=m_barDig.m_clrFocus=RGB(0x87,0x00,0x9b);
  m_barSwim.m_clrBar=m_barSwim.m_clrFocus=RGB(0x73,0x00,0xaf);
  m_barThrow.m_clrBar=m_barThrow.m_clrFocus=RGB(0x5f,0x00,0xc3);
  m_barPush.m_clrBar=m_barPush.m_clrFocus=RGB(0x4b,0x00,0xd7);
  m_barFight.m_clrBar=m_barFight.m_clrFocus=RGB(0x37,0x00,0xeb);
  m_barMagic.m_clrBar=m_barMagic.m_clrFocus=RGB(0x23,0x00,0xff);

  // Below access level 4, skills and physicals cannot be edited
  if (m_pApp->m_iRegistered<4)
    {
    m_chkScale.EnableWindow(FALSE);
    m_chkHangle.EnableWindow(FALSE);
    m_chkDig.EnableWindow(FALSE);
    m_chkSwimDig.EnableWindow(FALSE);
    m_chkBuild.EnableWindow(FALSE);
    m_chkChop.EnableWindow(FALSE);
    m_barEnergy.EnableWindow(FALSE);
    m_barBreath.EnableWindow(FALSE);
    m_barWalk.EnableWindow(FALSE);
    m_barJump.EnableWindow(FALSE);
    m_barScale.EnableWindow(FALSE);
    m_barHangle.EnableWindow(FALSE);
    m_barDig.EnableWindow(FALSE);
    m_barSwim.EnableWindow(FALSE);
    m_barThrow.EnableWindow(FALSE);
    m_barPush.EnableWindow(FALSE);
    m_barFight.EnableWindow(FALSE);
    m_barMagic.EnableWindow(FALSE);
    m_stcRankLabel.ShowWindow(SW_HIDE);
    m_edtRank.ShowWindow(SW_HIDE);
    m_spnRank.ShowWindow(SW_HIDE);
    }

  return TRUE;
  }

// 4.07: 0x4066e4
BOOL CClonkPropertiesDlg::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x4066fa
BOOL CClonkPropertiesDlg::OnHelpInfo(HELPINFO* pHelpInfo)
  {
  m_pApp->WinHelp(pHelpInfo->iCtrlId,HELP_CONTEXTPOPUP);
  return TRUE;
  }

// 4.07: 0x406717
void CClonkPropertiesDlg::OnPaint()
  {
  CPaintDC dc(this); // device context for painting

  // Rank icon
  CRect rcIcon;
  m_ctlRankIcon.GetWindowRect(&rcIcon);
  ScreenToClient(&rcIcon);
  m_pApp->m_imlSmallIcons.Draw(&dc,m_iRank,rcIcon.TopLeft(),ILD_TRANSPARENT);

  // Do not call CDialog::OnPaint() for painting messages
  }
