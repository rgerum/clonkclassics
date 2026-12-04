/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The player properties sheet: page "Player" (name, rank, colour, control,
   side, portrait, statistics) and page "Crew" (the player's clonks).
   CPlayerRosterPage::DoPlayerProperties fills the player page, sets
   g_iSheetPlayer and runs the sheet. */

#include "stdafx.h"
#include "PlayerSheet.h"
#include "ClonkApp.h"
#include "ClonkPropertiesDlg.h"
#include "MessageDlg.h"
#include "FrontendUtil.h"

// 4.07: 0x469624
int g_iSheetPlayer = -1;

// 4.07: 0x41be4f an empty function that takes a CString by value (in the
// app module next to AfxGetApp; probably a debug message that was compiled
// out). 4.07?: its name is invented. Port: file-static here.
static void DebugMessage(CString strMessage)
  {
  }

/////////////////////////////////////////////////////////////////////////////
// CPlayerPage

// 4.07: 0x416165
CPlayerPage::CPlayerPage()
  : CPropertyPage(CPlayerPage::IDD)
  {
  m_pApp=(CClonkApp*)AfxGetApp();
  m_pBackground=&m_pApp->m_dibBackground;
  m_pPortrait=NULL;
  //{{AFX_DATA_INIT(CPlayerPage)
  m_iRank = 1;
  m_iPrefColor = -1;
  m_iPrefControl = -1;
  m_iPrefPosition = -1;
  //}}AFX_DATA_INIT
  }

// 4.07: 0x41647b
CPlayerPage::~CPlayerPage()
  {
  }

// 4.07: 0x416714
void CPlayerPage::DoDataExchange(CDataExchange* pDX)
  {
  CPropertyPage::DoDataExchange(pDX);
  //{{AFX_DATA_MAP(CPlayerPage)
  DDX_Control(pDX, IDC_PLAYER_POSITION1, m_btnSide1);
  DDX_Control(pDX, IDC_PLAYER_POSITION2, m_btnSide2);
  DDX_Control(pDX, IDC_PLAYER_POSITION3, m_btnSide3);
  DDX_Control(pDX, IDC_PLAYER_POSITION4, m_btnSide4);
  DDX_Control(pDX, IDC_PLAYER_RIGHT_LABEL, m_stc1310);
  DDX_Control(pDX, IDC_PLAYER_LEFT_LABEL, m_stc1309);
  DDX_Control(pDX, IDC_PLAYER_SIDE_LABEL, m_stc1311);
  DDX_Control(pDX, IDC_PLAYER_CONTROL_LABEL, m_stc1281);
  DDX_Control(pDX, IDC_PLAYER_COMMENT, m_stcComment);
  DDX_Control(pDX, IDC_PLAYER_SCORE, m_stcScore);
  DDX_Control(pDX, IDC_PLAYER_WON, m_stcRoundsWon);
  DDX_Control(pDX, IDC_PLAYER_ROUNDS, m_stcRounds);
  DDX_Control(pDX, IDC_PLAYER_LOST, m_stcRoundsLost);
  DDX_Control(pDX, IDC_PLAYER_RANKNAME, m_stcRankName);
  DDX_Control(pDX, IDC_PLAYER_TIME, m_stcPlayingTime);
  DDX_Control(pDX, IDC_PLAYER_SCORE_LABEL, m_stc1303);
  DDX_Control(pDX, IDC_PLAYER_WON_LABEL, m_stc1301);
  DDX_Control(pDX, IDC_PLAYER_ROUNDS_LABEL, m_stc1299);
  DDX_Control(pDX, IDC_PLAYER_LOST_LABEL, m_stc1297);
  DDX_Control(pDX, IDC_PLAYER_TIME_LABEL, m_stc1287);
  DDX_Control(pDX, IDC_PLAYER_COMMENT_LABEL, m_stc1278);
  DDX_Control(pDX, IDC_PLAYER_COLOR_LABEL, m_stc1277);
  DDX_Control(pDX, IDC_PLAYER_RANK_LABEL, m_stc1295);
  DDX_Control(pDX, IDC_PORTRAIT, m_ctlPortrait);
  DDX_Control(pDX, IDC_PLAYER_LOADPORTRAIT, m_btnLoadPortrait);
  DDX_Control(pDX, IDC_PLAYER_CLEARPORTRAIT, m_btnClearPortrait);
  DDX_Control(pDX, IDC_PLAYER_NAME, m_edtName);
  DDX_Control(pDX, IDC_PLAYER_RANK, m_edtRank);
  DDX_Control(pDX, IDC_PLAYER_COLOR, m_cbxColor);
  DDX_Control(pDX, IDC_PLAYER_CONTROL, m_cbxControl);
  DDX_Control(pDX, IDC_PLAYER_RANK_SPIN, m_spnRank);
  DDX_Text(pDX, IDC_PLAYER_RANK, m_iRank);
  DDX_CBIndex(pDX, IDC_PLAYER_COLOR, m_iPrefColor);
  DDX_Text(pDX, IDC_PLAYER_NAME, m_strName);
  DDV_MaxChars(pDX, m_strName, 30);
  DDX_Text(pDX, IDC_PLAYER_SCORE, m_strScore);
  DDX_Text(pDX, IDC_PLAYER_WON, m_strRoundsWon);
  DDX_Text(pDX, IDC_PLAYER_ROUNDS, m_strRounds);
  DDX_Text(pDX, IDC_PLAYER_LOST, m_strRoundsLost);
  DDX_Text(pDX, IDC_PLAYER_RANKNAME, m_strRankName);
  DDX_Text(pDX, IDC_PLAYER_TIME, m_strPlayingTime);
  DDX_Text(pDX, IDC_PLAYER_COMMENT, m_strComment);
  DDX_CBIndex(pDX, IDC_PLAYER_CONTROL, m_iPrefControl);
  DDX_Radio(pDX, IDC_PLAYER_POSITION1, m_iPrefPosition);
  //}}AFX_DATA_MAP
  }

BEGIN_MESSAGE_MAP(CPlayerPage, CPropertyPage)
  //{{AFX_MSG_MAP(CPlayerPage)
  ON_WM_ERASEBKGND()
  ON_WM_HELPINFO()
  ON_WM_PAINT()
  ON_BN_CLICKED(IDC_PLAYER_CLEARPORTRAIT, OnClearPortrait)
  ON_BN_CLICKED(IDC_PLAYER_LOADPORTRAIT, OnLoadPortrait)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x416a34
BOOL CPlayerPage::OnInitDialog()
  {
  CPropertyPage::OnInitDialog();

  // Fonts
  m_edtName.SetFont(&m_pApp->m_fntNormal);
  m_btnLoadPortrait.SetFont(&m_pApp->m_fntNormal);
  m_btnClearPortrait.SetFont(&m_pApp->m_fntNormal);
  m_stc1295.SetFont(&m_pApp->m_fntNormal);
  m_stcRankName.SetFont(&m_pApp->m_fntNormal);
  m_edtRank.SetFont(&m_pApp->m_fntNormal);
  m_stc1277.SetFont(&m_pApp->m_fntNormal);
  m_cbxColor.SetFont(&m_pApp->m_fntNormal);
  m_stc1281.SetFont(&m_pApp->m_fntNormal);
  m_cbxControl.SetFont(&m_pApp->m_fntNormal);
  m_stc1303.SetFont(&m_pApp->m_fntNormal);
  m_stcScore.SetFont(&m_pApp->m_fntNormal);
  m_stc1299.SetFont(&m_pApp->m_fntNormal);
  m_stcRounds.SetFont(&m_pApp->m_fntNormal);
  m_stc1301.SetFont(&m_pApp->m_fntNormal);
  m_stcRoundsWon.SetFont(&m_pApp->m_fntNormal);
  m_stc1297.SetFont(&m_pApp->m_fntNormal);
  m_stcRoundsLost.SetFont(&m_pApp->m_fntNormal);
  m_stc1278.SetFont(&m_pApp->m_fntNormal);
  m_stcComment.SetFont(&m_pApp->m_fntNormal);
  m_stc1287.SetFont(&m_pApp->m_fntNormal);
  m_stcPlayingTime.SetFont(&m_pApp->m_fntNormal);
  m_stc1311.SetFont(&m_pApp->m_fntNormal);
  m_stc1309.SetFont(&m_pApp->m_fntNormal);
  m_stc1310.SetFont(&m_pApp->m_fntNormal);

  m_edtName.SetMargins(3,3);

  m_spnRank.SetRange(0,100);

  // Colour flags and control icons (the items come from the dialog's DLGINIT)
  // 4.07?: cy/cx are passed as 0x30/0x24 for the 48x36 flags as well
  m_cbxColor.Init(IDB_COLORFLAGS,0x30,0x24,8,true,-2);
  m_cbxControl.Init(IDB_CONTROLICONS,0x50,0x24,8,true,-2);

  // Below access level 4 the rank cannot be edited
  if (m_pApp->m_iRegistered<4)
    {
    m_stc1295.ShowWindow(SW_HIDE);
    m_edtRank.ShowWindow(SW_HIDE);
    m_spnRank.ShowWindow(SW_HIDE);
    }

  return TRUE;
  }

// 4.07: 0x416dae
void CPlayerPage::OnLoadPortrait()
  {
  CString strFilename = OpenFileDialog(LoadResString(IDS_FILTER_BMP));
  if (!strFilename.IsEmpty())
    {
    m_strPortrait=strFilename;
    m_dibNewPortrait.LoadFromFile(m_strPortrait);
    }
  CRect rcPortrait;
  m_ctlPortrait.GetWindowRect(&rcPortrait);
  ScreenToClient(&rcPortrait);
  InvalidateRect(&rcPortrait);
  }

// 4.07: 0x416e63
void CPlayerPage::OnClearPortrait()
  {
  m_strPortrait="remove";
  m_dibNewPortrait.Clear();
  m_pPortrait=NULL;
  CRect rcPortrait;
  m_ctlPortrait.GetWindowRect(&rcPortrait);
  ScreenToClient(&rcPortrait);
  InvalidateRect(&rcPortrait);
  }

// 4.07: 0x416eca
BOOL CPlayerPage::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x416ee0
BOOL CPlayerPage::OnHelpInfo(HELPINFO* pHelpInfo)
  {
  m_pApp->WinHelp(pHelpInfo->iCtrlId,HELP_CONTEXTPOPUP);
  return TRUE;
  }

// 4.07: 0x416efd
void CPlayerPage::OnPaint()
  {
  CPaintDC dc(this); // device context for painting

  CRect rcPortrait;
  m_ctlPortrait.GetWindowRect(&rcPortrait);
  ScreenToClient(&rcPortrait);

  // The newly loaded portrait, else the player's current one
  if (m_dibNewPortrait.m_pBMI!=NULL)
    m_dibNewPortrait.Draw(dc.GetSafeHdc(),rcPortrait.left,rcPortrait.top,rcPortrait.Width(),rcPortrait.Height(),true);
  else if (m_pPortrait && (m_pPortrait->m_pBMI!=NULL))
    m_pPortrait->Draw(dc.GetSafeHdc(),rcPortrait.left,rcPortrait.top,rcPortrait.Width(),rcPortrait.Height(),true);

  // Do not call CPropertyPage::OnPaint() for painting messages
  }

/////////////////////////////////////////////////////////////////////////////
// CCrewPage

// 4.07: 0x413744
CCrewPage::CCrewPage()
  : CPropertyPage(CCrewPage::IDD)
  {
  //{{AFX_DATA_INIT(CCrewPage)
  //}}AFX_DATA_INIT
  m_pApp=(CClonkApp*)AfxGetApp();
  m_pBackground=&m_pApp->m_dibBackground;
  m_imlState.Create(IDB_CREWSTATE,16,0,RGB(255,0,255));
  m_iSortColumn=m_pApp->GetProfileInt(LoadResString(IDS_SECTION_PLAYERCREWPAGE),"SortColumn",0);
  }

// 4.07: 0x413861
CCrewPage::~CCrewPage()
  {
  m_pApp->WriteProfileInt(LoadResString(IDS_SECTION_PLAYERCREWPAGE),"SortColumn",m_iSortColumn);
  }

// 4.07: 0x41392a
void CCrewPage::DoDataExchange(CDataExchange* pDX)
  {
  CPropertyPage::DoDataExchange(pDX);
  //{{AFX_DATA_MAP(CCrewPage)
  DDX_Control(pDX, IDC_CREW_RECRUIT, m_btnRecruit);
  DDX_Control(pDX, IDC_CREW_PROPERTIES, m_btnProperties);
  DDX_Control(pDX, IDC_CREW_PARTICIPATION, m_btnParticipation);
  DDX_Control(pDX, IDC_CREW_RETIRE, m_btnRetire);
  DDX_Control(pDX, IDC_CREW_LIST, m_ctlCrewList);
  //}}AFX_DATA_MAP
  }

BEGIN_MESSAGE_MAP(CCrewPage, CPropertyPage)
  //{{AFX_MSG_MAP(CCrewPage)
  ON_WM_ERASEBKGND()
  ON_BN_CLICKED(IDC_CREW_PROPERTIES, OnProperties)
  ON_BN_CLICKED(IDC_CREW_RETIRE, OnRetire)
  ON_BN_CLICKED(IDC_CREW_PARTICIPATION, OnParticipation)
  ON_WM_HELPINFO()
  ON_BN_CLICKED(IDC_CREW_RECRUIT, OnRecruit)
  ON_NOTIFY(LVN_ITEMCHANGED, IDC_CREW_LIST, OnCrewListItemChanged)
  ON_NOTIFY(LVN_COLUMNCLICK, IDC_CREW_LIST, OnCrewListColumnClick)
  ON_WM_CONTEXTMENU()
  ON_NOTIFY(LVN_KEYDOWN, IDC_CREW_LIST, OnCrewListKeyDown)
  ON_NOTIFY(NM_DBLCLK, IDC_CREW_LIST, OnCrewListDblClk)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x413997
void CCrewPage::OnOK()
  {
  CPropertyPage::OnOK();
  }

// 4.07: 0x41399c
BOOL CCrewPage::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x4139b2
BOOL CCrewPage::OnInitDialog()
  {
  CPropertyPage::OnInitDialog();

  // Fonts
  m_ctlCrewList.SetFont(&m_pApp->m_fntNormal);
  m_btnRecruit.SetFont(&m_pApp->m_fntNormal);
  m_btnParticipation.SetFont(&m_pApp->m_fntNormal);
  m_btnProperties.SetFont(&m_pApp->m_fntNormal);
  m_btnRetire.SetFont(&m_pApp->m_fntNormal);

  ::SendMessage(m_ctlCrewList.m_hWnd,LVM_SETEXTENDEDLISTVIEWSTYLE,0,LVS_EX_HEADERDRAGDROP);

  // Image lists: rank icons, state icons
  m_ctlCrewList.SetImageList(&m_pApp->m_imlSmallIcons,LVSIL_NORMAL);
  m_ctlCrewList.SetImageList(&m_pApp->m_imlSmallIcons,LVSIL_SMALL);
  m_ctlCrewList.SetImageList(&m_imlState,LVSIL_STATE);

  // Columns
  m_ctlCrewList.InsertColumn(0,LoadResString(IDS_COLUMN_NAME),LVCFMT_LEFT,180,-1);
  m_ctlCrewList.InsertColumn(1,LoadResString(IDS_COLUMN_EXPERIENCE),LVCFMT_LEFT,180,-1);
  m_ctlCrewList.InsertColumn(2,LoadResString(IDS_TAB_ROUNDS),LVCFMT_LEFT,180,-1);
  m_ctlCrewList.InsertColumn(3,LoadResString(IDS_COLUMN_DEATHS),LVCFMT_LEFT,180,-1);

  FillCrewList();

  // Below access level 4 no clonks can be recruited
  if (m_pApp->m_iRegistered<4)
    m_btnRecruit.ShowWindow(SW_HIDE);

  return TRUE;
  }

// 4.07: 0x413bf7
void CCrewPage::FillCrewList()
  {
  m_ctlCrewList.SetRedraw(FALSE);
  m_ctlCrewList.DeleteAllItems();

  CClonkInfoArray &rCrew = m_pApp->m_Players[g_iSheetPlayer].m_Crew;

  LV_ITEM lvItem;
  memset(&lvItem,0,sizeof(lvItem));
  lvItem.mask=LVIF_TEXT|LVIF_IMAGE|LVIF_PARAM|LVIF_STATE;
  lvItem.stateMask=LVIS_STATEIMAGEMASK;
  lvItem.cchTextMax=30;

  for (int iClonk=0; iClonk<rCrew.GetSize(); iClonk++)
    {
    lvItem.iItem=iClonk;
    lvItem.pszText=rCrew[iClonk].Name;
    lvItem.state=rCrew[iClonk].Participation ? INDEXTOSTATEIMAGEMASK(3) : 0;
    lvItem.iImage=rCrew[iClonk].Rank;
    lvItem.lParam=iClonk;
    m_ctlCrewList.InsertItem(&lvItem);
    CString strText;
    strText.Format("%i",m_pApp->m_Players[g_iSheetPlayer].m_Crew[iClonk].Experience);
    m_ctlCrewList.SetItem(iClonk,1,LVIF_TEXT,strText,0,0,0,0);
    strText.Format("%i",m_pApp->m_Players[g_iSheetPlayer].m_Crew[iClonk].Rounds);
    m_ctlCrewList.SetItem(iClonk,2,LVIF_TEXT,strText,0,0,0,0);
    strText.Format("%i",m_pApp->m_Players[g_iSheetPlayer].m_Crew[iClonk].DeathCount);
    m_ctlCrewList.SetItem(iClonk,3,LVIF_TEXT,strText,0,0,0,0);
    }

  m_ctlCrewList.SortItems(CompareClonks,m_iSortColumn);

  int iWidth = m_pApp->m_bNarrowColumns ? LVSCW_AUTOSIZE : LVSCW_AUTOSIZE_USEHEADER;
  m_ctlCrewList.SetColumnWidth(0,iWidth);
  m_ctlCrewList.SetColumnWidth(1,iWidth);
  m_ctlCrewList.SetColumnWidth(2,iWidth);
  m_ctlCrewList.SetColumnWidth(3,iWidth);

  m_ctlCrewList.SetRedraw(TRUE);

  // Update the buttons
  NM_LISTVIEW nmListView; memset(&nmListView,0,sizeof(nmListView));
  LRESULT lResult;
  OnCrewListItemChanged((NMHDR*)&nmListView,&lResult);
  }

// 4.07: 0x413ea2
void CCrewPage::OnProperties()
  {
  int iItem = m_ctlCrewList.GetNextItem(-1,LVNI_SELECTED);
  CClonkInfo &rClonk = m_pApp->m_Players[g_iSheetPlayer].m_Crew[(int)m_ctlCrewList.GetItemData(iItem)];

  C4Def *pDef = m_pApp->m_Defs.ID2Def(rClonk.id);
  bool fNextRank = false;
  if (m_pApp->m_ClonkRanks.Name(rClonk.Rank+1)) fNextRank=true;

  CClonkPropertiesDlg dlg;
  char *szName = rClonk.Name;
  dlg.m_strName=szName;
  dlg.m_iRank=rClonk.Rank;
  dlg.m_strRankName=rClonk.RankName;
  dlg.m_strType.Format(IDS_CLONK_TYPEEXPERIENCE,
                       (LPCTSTR)(pDef ? CString(pDef->Name) : LoadResString(IDS_CLONK_NODUTY)),
                       rClonk.Experience);
  if (fNextRank)
    dlg.m_strPromotion.Format(IDS_CLONK_PROMOTIONAT,
                              m_pApp->m_ClonkRanks.Name(rClonk.Rank+1),
                              m_pApp->m_ClonkRanks.Experience(rClonk.Rank+1));
  else
    dlg.m_strPromotion.Format(IDS_CLONK_NOPROMOTION);

  dlg.m_fCanScale=rClonk.Physical.CanScale;
  dlg.m_fCanHangle=rClonk.Physical.CanHangle;
  dlg.m_fCanDig=rClonk.Physical.CanDig;
  dlg.m_fCanSwimDig=rClonk.Physical.CanSwimDig;
  dlg.m_fCanConstruct=rClonk.Physical.CanConstruct;
  dlg.m_fCanChop=rClonk.Physical.CanChop;
  dlg.m_barEnergy.SetValue(rClonk.Physical.Energy);
  dlg.m_barBreath.SetValue(rClonk.Physical.Breath);
  dlg.m_barWalk.SetValue(rClonk.Physical.Walk);
  dlg.m_barJump.SetValue(rClonk.Physical.Jump);
  dlg.m_barScale.SetValue(rClonk.Physical.Scale);
  dlg.m_barHangle.SetValue(rClonk.Physical.Hangle);
  dlg.m_barDig.SetValue(rClonk.Physical.Dig);
  dlg.m_barSwim.SetValue(rClonk.Physical.Swim);
  dlg.m_barThrow.SetValue(rClonk.Physical.Throw);
  dlg.m_barPush.SetValue(rClonk.Physical.Push);
  dlg.m_barFight.SetValue(rClonk.Physical.Fight);
  dlg.m_barMagic.SetValue(rClonk.Physical.Magic);
  // A skill the clonk does not have greys its bar
  if (!rClonk.Physical.CanScale) dlg.m_barScale.m_fHideBar=true;
  if (!rClonk.Physical.CanHangle) dlg.m_barHangle.m_fHideBar=true;
  if (!rClonk.Physical.CanDig) dlg.m_barDig.m_fHideBar=true;

  if (dlg.DoModal()==IDOK)
    {
    // 4.07 bug: only the name is taken back; rank, skills and physicals
    // changed in the dialog are dropped.
    MakeValidFileName(dlg.m_strName);
    if (dlg.m_strName!=szName)
      {
      MakeUniqueClonkName(dlg.m_strName);
      lstrcpy(szName,dlg.m_strName);
      }
    FillCrewList();
    }
  }

// 4.07: 0x4141d1
void CCrewPage::OnRetire()
  {
  CClonkInfoArray &rCrew = m_pApp->m_Players[g_iSheetPlayer].m_Crew;
  CMessageDlg dlg(IDS_MSG_RETIRECLONKS,TRUE);
  if (dlg.DoModal()==IDOK)
    {
    // Mark the selected clonks
    int iItem=-1;
    while ((iItem=m_ctlCrewList.GetNextItem(iItem,LVNI_SELECTED))!=-1)
      rCrew[(int)m_ctlCrewList.GetItemData(iItem)].m_bRetired=1;
    // Remove them
    for (int iClonk=0; iClonk<rCrew.GetSize(); iClonk++)
      if (rCrew[iClonk].m_bRetired)
        { rCrew.RemoveAt(iClonk); iClonk--; }
    FillCrewList();
    }
  }

// 4.07: 0x4142d5
void CCrewPage::OnCrewListDblClk(NMHDR* pNMHDR, LRESULT* pResult)
  {
  OnParticipation();
  *pResult = 0;
  }

// 4.07: 0x4142e4
void CCrewPage::OnParticipation()
  {
  int iItem=-1;
  while ((iItem=m_ctlCrewList.GetNextItem(iItem,LVNI_SELECTED))!=-1)
    {
    CClonkInfo &rClonk = m_pApp->m_Players[g_iSheetPlayer].m_Crew[(int)m_ctlCrewList.GetItemData(iItem)];
    rClonk.Participation=!rClonk.Participation;
    m_ctlCrewList.SetItem(iItem,0,LVIF_STATE,NULL,0,
                          rClonk.Participation ? INDEXTOSTATEIMAGEMASK(3) : 0,
                          LVIS_STATEIMAGEMASK,0);
    m_ctlCrewList.Update(iItem);
    }
  }

// 4.07: 0x414383
void CCrewPage::OnRecruit()
  {
  CClonkInfo ciNew;
  ciNew.Default(C4ID_Clonk,&((CClonkApp*)AfxGetApp())->m_Defs,((CClonkApp*)AfxGetApp())->m_strExePath+"Names.txt");
  // 4.07?: the name from Names.txt is overwritten right away
  CString strName = LoadResString(IDS_NEWBIE);
  MakeUniqueClonkName(strName);
  lstrcpy(ciNew.Name,strName);
  m_pApp->m_Players[g_iSheetPlayer].m_Crew.Add(ciNew);
  FillCrewList();
  }

// 4.07: 0x414464
BOOL CCrewPage::OnHelpInfo(HELPINFO* pHelpInfo)
  {
  m_pApp->WinHelp(pHelpInfo->iCtrlId,HELP_CONTEXTPOPUP);
  return TRUE;
  }

// 4.07: 0x414481
void CCrewPage::MakeUniqueClonkName(CString &rName)
  {
  CString strAppend;
  int iCount=2;
  bool fFound;
  do
    {
    fFound=false;
    for (int iClonk=0; iClonk<m_pApp->m_Players[g_iSheetPlayer].m_Crew.GetSize(); iClonk++)
      if (rName+strAppend == m_pApp->m_Players[g_iSheetPlayer].m_Crew[iClonk].Name)
        {
        strAppend.Format(" %i",iCount++);
        fFound=true;
        break;
        }
    }
  while (fFound);
  rName+=strAppend;
  }

// 4.07: 0x41458e
void CCrewPage::OnCrewListItemChanged(NMHDR* pNMHDR, LRESULT* pResult)
  {
  int iItem = m_ctlCrewList.GetNextItem(-1,LVNI_SELECTED);
  // 4.07?: the item data of the selection is read but not used
  if (iItem!=-1) m_ctlCrewList.GetItemData(iItem);
  switch (m_ctlCrewList.GetSelectedCount())
    {
    case 0:
      m_btnRetire.EnableWindow(FALSE);
      m_btnProperties.EnableWindow(FALSE);
      break;
    case 1:
      m_btnRetire.EnableWindow(TRUE);
      m_btnProperties.EnableWindow(TRUE);
      break;
    default:
      m_btnRetire.EnableWindow(TRUE);
      m_btnProperties.EnableWindow(FALSE);
      break;
    }
  *pResult = 0;
  }

// 4.07: 0x414608
void CCrewPage::OnContextMenu(CWnd* pWnd, CPoint point)
  {
  if (pWnd->GetDlgCtrlID()==IDC_CREW_LIST)
    {
    CMenu menu;
    menu.LoadMenu(IDR_CONTEXTMENUS);
    CMenu *pPopup = menu.GetSubMenu(2);
    switch (m_ctlCrewList.GetSelectedCount())
      {
      case 0:
        pPopup->EnableMenuItem(IDC_CREW_PARTICIPATION,MF_GRAYED);
        pPopup->EnableMenuItem(IDC_CREW_RETIRE,MF_GRAYED);
        pPopup->EnableMenuItem(IDC_CREW_PROPERTIES,MF_GRAYED);
        break;
      case 1:
        break;
      default:
        pPopup->EnableMenuItem(IDC_CREW_PROPERTIES,MF_GRAYED);
        break;
      }
    pPopup->TrackPopupMenu(TPM_RIGHTBUTTON,point.x,point.y,this,NULL);
    }
  }

// 4.07: 0x4146ef
void CCrewPage::OnCrewListColumnClick(NMHDR* pNMHDR, LRESULT* pResult)
  {
  NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
  m_iSortColumn=pNMListView->iSubItem;
  m_ctlCrewList.SortItems(CompareClonks,m_iSortColumn);
  *pResult = 0;
  }

// 4.07: 0x41471d
int CALLBACK CCrewPage::CompareClonks(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
  {
  CClonkApp *pApp = (CClonkApp*)AfxGetApp();
  CClonkInfo *pClonk1 = &pApp->m_Players[g_iSheetPlayer].m_Crew[(int)lParam1];
  CClonkInfo *pClonk2 = &pApp->m_Players[g_iSheetPlayer].m_Crew[(int)lParam2];
  int iValue1,iValue2;
  switch (lParamSort)
    {
    case 0: // Name
      return lstrcmp(pClonk1->Name,pClonk2->Name);
    case 1: // Experience
      iValue1=pClonk1->Experience; iValue2=pClonk2->Experience; break;
    case 2: // Rounds
      iValue1=pClonk1->Rounds; iValue2=pClonk2->Rounds; break;
    case 3: // Deaths
      iValue1=pClonk1->DeathCount; iValue2=pClonk2->DeathCount; break;
    default:
      DebugMessage("Sortieren nach dieser Spalte");
      return 0;
    }
  // Descending
  if (iValue1>iValue2) return -1;
  if (iValue1<iValue2) return 1;
  return 0;
  }

// 4.07: 0x41484b
void CCrewPage::OnCrewListKeyDown(NMHDR* pNMHDR, LRESULT* pResult)
  {
  LV_KEYDOWN* pLVKeyDow = (LV_KEYDOWN*)pNMHDR;
  // Alt+Enter (KF_ALTDOWN in the key flags)
  if ((pLVKeyDow->wVKey==VK_RETURN) && (pLVKeyDow->flags & 0x2000))
    OnProperties();
  *pResult = 0;
  }

/////////////////////////////////////////////////////////////////////////////
// CPlayerSheet

// 4.07: 0x416fa9
CPlayerSheet::CPlayerSheet(LPCTSTR pszCaption, CWnd* pParentWnd, UINT iSelectPage)
  : CPropertySheet(pszCaption, pParentWnd, iSelectPage)
  {
  AddPage(&m_pagePlayer);
  AddPage(&m_pageCrew);
  m_imlTabs.Create(IDB_TABICONS,16,0,RGB(255,0,255));
  }

// 4.07: 0x41705a
CPlayerSheet::~CPlayerSheet()
  {
  }

BEGIN_MESSAGE_MAP(CPlayerSheet, CPropertySheet)
  //{{AFX_MSG_MAP(CPlayerSheet)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x4170bf
BOOL CPlayerSheet::OnInitDialog()
  {
  CPropertySheet::OnInitDialog();

  CClonkApp *pApp = (CClonkApp*)AfxGetApp();

  ModifyStyleEx(0,WS_EX_CONTEXTHELP);

  // Tab icons
  if (pApp->m_iComCtlVersion>400)
    {
    CTabCtrl *pTabCtrl = GetTabControl();
    pTabCtrl->SetImageList(&m_imlTabs);
    TC_ITEM tcItem;
    tcItem.mask=TCIF_IMAGE;
    tcItem.iImage=7; pTabCtrl->SetItem(0,&tcItem);
    tcItem.iImage=9; pTabCtrl->SetItem(1,&tcItem);
    }

  // Fonts
  if (pApp->m_iComCtlVersion>400)
    {
    GetTabControl()->SetFont(&pApp->m_fntNormal);
    GetDlgItem(IDOK)->SetFont(&pApp->m_fntNormal);
    GetDlgItem(IDCANCEL)->SetFont(&pApp->m_fntNormal);
    }

  SetActivePage(0);

  return TRUE;
  }
