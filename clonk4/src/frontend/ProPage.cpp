/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CProPage: round options tab "Pro" */

#include "stdafx.h"
#include "ProPage.h"
#include "ClonkApp.h"
#include "FrontendGroup.h"
#include "FrontendUtil.h"

// 4.07: 0x40b552
CProPage::CProPage(CWnd* pParent /*=NULL*/)
  : CDialog(CProPage::IDD, pParent)
  {
  m_pApp=(CClonkApp*)AfxGetApp();
  m_pBackground=&m_pApp->m_dibTab; // 4.07: kept, but the page has no OnEraseBkgnd
  //{{AFX_DATA_INIT(CProPage)
  m_strLiquid = _T("");
  m_strPrecipitation = _T("");
  m_strSky = _T("");
  m_iVersion1 = 0;
  m_fAllowRoundOptions = TRUE;
  m_iVersion2 = 0;
  m_iVersion3 = 0;
  m_iMaxPlayer = 0;
  m_iLeftOpen = 0;
  m_iRightOpen = 0;
  m_fAutoScanSideOpen = TRUE;
  m_strRemoveLayers = _T("");
  m_strLayers = _T("");
  //}}AFX_DATA_INIT
  }

// 4.07: 0x40b6c2
CProPage::~CProPage()
  {
  }

// 4.07: 0x40b772
void CProPage::DoDataExchange(CDataExchange* pDX)
  {
  //{{AFX_DATA_MAP(CProPage)
  DDX_Control(pDX, IDC_PRO_FILES, m_lstFiles);
  DDX_Control(pDX, IDC_PRO_ICON, m_cbxIcon);
  DDX_Control(pDX, IDC_PRO_CLEAROBJECTS, m_lstRemoveObjects);
  DDX_Control(pDX, IDC_PRO_CREATEOBJECTS, m_lstCreateObjects);
  DDX_Text(pDX, IDC_PRO_LIQUID, m_strLiquid);
  DDV_MaxChars(pDX, m_strLiquid, 30);
  DDX_Text(pDX, IDC_PRO_PRECIPITATION, m_strPrecipitation);
  DDV_MaxChars(pDX, m_strPrecipitation, 15);
  DDX_Text(pDX, IDC_PRO_SKY, m_strSky);
  DDV_MaxChars(pDX, m_strSky, 100);
  DDX_Check(pDX, IDC_PRO_ENABLEROUNDOPTIONS, m_fAllowRoundOptions);
  DDX_Text(pDX, IDC_PRO_VERSION1, m_iVersion1);
  DDX_Text(pDX, IDC_PRO_VERSION2, m_iVersion2);
  DDX_Text(pDX, IDC_PRO_VERSION3, m_iVersion3);
  DDX_Text(pDX, IDC_PRO_MAXPLAYER, m_iMaxPlayer);
  DDX_Text(pDX, IDC_PRO_LEFTOPEN, m_iLeftOpen);
  DDX_Text(pDX, IDC_PRO_RIGHTOPEN, m_iRightOpen);
  DDX_Check(pDX, IDC_PRO_AUTOSCANSIDEOPEN, m_fAutoScanSideOpen);
  DDX_Text(pDX, IDC_PRO_CLEARMATERIAL, m_strRemoveLayers);
  DDX_Text(pDX, IDC_PRO_LAYERS, m_strLayers);
  //}}AFX_DATA_MAP
  }

// 4.07: map 0x4574d8
BEGIN_MESSAGE_MAP(CProPage, CDialog)
  //{{AFX_MSG_MAP(CProPage)
  ON_WM_SHOWWINDOW()
  ON_BN_CLICKED(IDC_PRO_ADDFILE, OnAdd)
  ON_BN_CLICKED(IDC_PRO_DELETEFILE, OnDelete)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x40b8d1
BOOL CProPage::OnInitDialog()
  {
  CDialog::OnInitDialog();
  // Goal lists
  m_lstCreateObjects.SendMessage(LB_SETITEMHEIGHT,0,(WORD)m_lstCreateObjects.m_iItemHeight);
  m_lstRemoveObjects.SendMessage(LB_SETITEMHEIGHT,0,(WORD)m_lstRemoveObjects.m_iItemHeight);
  m_lstCreateObjects.SendMessage(LB_SETCOLUMNWIDTH,32,0);
  m_lstRemoveObjects.SendMessage(LB_SETCOLUMNWIDTH,32,0);
  m_lstCreateObjects.m_dwCategory=C4D_SelectKnowledge;
  m_lstRemoveObjects.m_dwCategory=0xf600; // 4.07: home base, animals, nests, in earth, vegetation
  m_lstCreateObjects.m_strCaption=LoadResString(IDS_IDLIST_CREATEOBJECTS);
  m_lstRemoveObjects.m_strCaption=LoadResString(IDS_IDLIST_REMOVEOBJECTS);
  // An object kind may be removed down to count 0
  m_lstRemoveObjects.m_iMinCount=0;
  // Scenario icons
  m_cbxIcon.Init(IDB_SCENARIOICONS,0x10,0x10,8,false,-2);
  return TRUE;
  }

// 4.07: 0x40c2cc (the empty function shared by the pages)
void CProPage::OnOK()
  {
  }

// 4.07: 0x40c2cc
void CProPage::OnCancel()
  {
  }

// 4.07: 0x40b9d0
void CProPage::LoadScenario()
  {
  C4Scenario &rScenario=m_pApp->m_EditRound;
  // Goal lists
  m_lstCreateObjects.m_pIDList=&rScenario.Game.CreateObjects;
  rScenario.Game.CreateObjects.ConsolidateValids(m_pApp->m_Defs);
  m_lstCreateObjects.Refresh();
  m_lstRemoveObjects.m_pIDList=&rScenario.Game.ClearObjects;
  rScenario.Game.ClearObjects.ConsolidateValids(m_pApp->m_Defs);
  m_lstRemoveObjects.Refresh();
  // Material lists as text
  char szList[1000];
  rScenario.Game.ClearMaterial.Write(szList,TRUE);
  m_strRemoveLayers=szList;
  rScenario.Landscape.Layers.Write(szList,TRUE);
  m_strLayers=szList;
  // Icon
  m_cbxIcon.SendMessage(CB_SETCURSEL,rScenario.Head.Icon,0);
  // Files in the round group
  m_lstFiles.SendMessage(LB_RESETCONTENT,0,0);
  if (m_pApp->m_iUserMode>1)
    {
    C4FrontendGroup hGroup;
    if (!hGroup.Open(m_pApp->m_strTempPath+LoadResString(IDS_FILE_EDITROUNDTMP),FALSE))
      {
      // 4.07: hGroup.GetError() went to the empty 0x41051f (a removed log call)
      }
    char szFilename[256];
    while (hGroup.FindNextEntry("*.*",szFilename,NULL))
      m_lstFiles.SendMessage(LB_ADDSTRING,0,(LPARAM)szFilename);
    if (!hGroup.Close())
      {
      // 4.07: hGroup.GetError() went to the empty 0x41051f
      }
    }
  // Texts and values
  m_strSky=rScenario.Landscape.SkyDef;
  m_strLiquid=rScenario.Landscape.Liquid;
  m_strPrecipitation=rScenario.Weather.Precipitation;
  m_iVersion1=4;
  m_iVersion2=rScenario.Head.C4XVer2;
  m_iVersion3=rScenario.Head.C4XVer3;
  m_iMaxPlayer=rScenario.Head.MaxPlayer;
  m_fAllowRoundOptions=rScenario.Head.EnableRoundOptions;
  m_iLeftOpen=rScenario.Landscape.LeftOpen;
  m_iRightOpen=rScenario.Landscape.RightOpen;
  m_fAutoScanSideOpen=rScenario.Landscape.AutoScanSideOpen;
  UpdateData(FALSE);
  }

// 4.07: 0x40bc5f
void CProPage::SaveScenario()
  {
  C4Scenario &rScenario=m_pApp->m_EditRound;
  UpdateData(TRUE);
  lstrcpy(rScenario.Landscape.SkyDef,m_strSky);
  lstrcpy(rScenario.Landscape.Liquid,m_strLiquid);
  lstrcpy(rScenario.Weather.Precipitation,m_strPrecipitation);
  rScenario.Head.MaxPlayer=m_iMaxPlayer;
  rScenario.Head.EnableRoundOptions=m_fAllowRoundOptions;
  rScenario.Landscape.LeftOpen=m_iLeftOpen;
  rScenario.Landscape.RightOpen=m_iRightOpen;
  rScenario.Landscape.AutoScanSideOpen=m_fAutoScanSideOpen;
  rScenario.Landscape.Layers.Read(m_strLayers,5);
  // The engine version is always 4.x.x or higher (m_iVersion1 is not read)
  rScenario.Head.C4XVerMode=C4S_C4XVer_Minimum;
  rScenario.Head.C4XVer1=4;
  rScenario.Head.C4XVer2=m_iVersion2;
  rScenario.Head.C4XVer3=m_iVersion3;
  rScenario.Head.Icon=(int32_t)m_cbxIcon.SendMessage(CB_GETCURSEL,0,0);
  // Materials to remove only for the extended cooperative goal
  if ((rScenario.Game.Mode==C4S_Cooperative) && (rScenario.Game.CooperativeGoal==C4S_Extended))
    rScenario.Game.ClearMaterial.Read(m_strRemoveLayers,250);
  }

// 4.07: 0x40bd6a
void CProPage::OnShowWindow(BOOL bShow, UINT nStatus)
  {
  // 4.07: no Default() call
  if (bShow)
    {
    // The goal lists only with the extended goal of the Game page
    GetDlgItem(IDC_PRO_CREATEOBJECTS)->EnableWindow(m_pApp->m_fExtendedGoals);
    GetDlgItem(IDC_PRO_CLEAROBJECTS)->EnableWindow(m_pApp->m_fExtendedGoals);
    GetDlgItem(IDC_PRO_CLEARMATERIAL)->EnableWindow(m_pApp->m_fExtendedGoals);
    }
  }

// 4.07: 0x40bdd9
void CProPage::OnAdd()
  {
  CString strGroup=m_pApp->m_strTempPath+LoadResString(IDS_FILE_EDITROUNDTMP);
  CString strFilename=OpenFileDialog(LoadResString(IDS_FILTER_ALL));
  if (!strFilename.IsEmpty())
    {
    C4FrontendGroup hGroup;
    if (!hGroup.Open(strGroup,FALSE))
      { /* 4.07: hGroup.GetError() went to the empty 0x41051f */ }
    if (!hGroup.Add(strFilename))
      { /* 4.07: GetError to 0x41051f */ }
    if (!hGroup.Close())
      { /* 4.07: GetError to 0x41051f */ }
    m_lstFiles.SendMessage(LB_ADDSTRING,0,(LPARAM)(LPCTSTR)GetFileName(strFilename));
    }
  }

// 4.07: 0x40bf3f
void CProPage::OnDelete()
  {
  if (m_lstFiles.SendMessage(LB_GETCURSEL,0,0)!=LB_ERR)
    {
    CString strGroup=m_pApp->m_strTempPath+LoadResString(IDS_FILE_EDITROUNDTMP);
    C4FrontendGroup hGroup;
    CString strEntry;
    m_lstFiles.GetText((int)m_lstFiles.SendMessage(LB_GETCURSEL,0,0),strEntry);
    if (!hGroup.Open(strGroup,FALSE))
      { /* 4.07: hGroup.GetError() went to the empty 0x41051f */ }
    if (!hGroup.Delete(strEntry))
      { /* 4.07: GetError to 0x41051f */ }
    if (!hGroup.Close())
      { /* 4.07: GetError to 0x41051f */ }
    m_lstFiles.SendMessage(LB_DELETESTRING,m_lstFiles.SendMessage(LB_GETCURSEL,0,0),0);
    }
  }
