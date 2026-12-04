/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The "Players" tab of the main dialog: the player roster. */

#include "stdafx.h"
#include "resource.h"
#include "PlayerRosterPage.h"
#include "ClonkApp.h"
#include "PlayerSheet.h"
#include "MessageDlg.h"
#include "FrontendGroup.h"
#include "FrontendUtil.h"

#include <StdFile.h>

// 4.07: 0x4148d1
CPlayerRosterPage::CPlayerRosterPage()
  : CDialog(CPlayerRosterPage::IDD, NULL)
  {
  //{{AFX_DATA_INIT(CPlayerRosterPage)
  //}}AFX_DATA_INIT
  m_pApp=(CClonkApp*)AfxGetApp();
  m_iSelected=-1;
  m_imlState.Create(IDB_PLAYERSTATE,16,0,RGB(255,0,255));
  m_pBackground=&m_pApp->m_dibTab;
  m_iSortColumn=m_pApp->GetProfileInt(LoadResString(IDS_SECTION_PLAYERPAGE),"SortColumn",0);
  }

// 4.07: 0x414a09
CPlayerRosterPage::~CPlayerRosterPage()
  {
  m_pApp->WriteProfileInt(LoadResString(IDS_SECTION_PLAYERPAGE),"SortColumn",m_iSortColumn);
  }

// 4.07: 0x414ae4
void CPlayerRosterPage::DoDataExchange(CDataExchange* pDX)
  {
  CDialog::DoDataExchange(pDX);
  //{{AFX_DATA_MAP(CPlayerRosterPage)
  DDX_Control(pDX, IDC_PORTRAIT, m_ctlPortrait);
  DDX_Control(pDX, IDC_ROSTER_DELETE, m_btnDelete);
  DDX_Control(pDX, IDC_ROSTER_PROPERTIES, m_btnProperties);
  DDX_Control(pDX, IDC_ROSTER_PARTICIPATION, m_btnParticipation);
  DDX_Control(pDX, IDC_ROSTER_NEW, m_btnNew);
  DDX_Control(pDX, IDC_ROSTER_LIST, m_ctlPlayerList);
  //}}AFX_DATA_MAP
  }

BEGIN_MESSAGE_MAP(CPlayerRosterPage, CDialog)
  //{{AFX_MSG_MAP(CPlayerRosterPage)
  ON_WM_ERASEBKGND()
  ON_WM_PAINT()
  ON_WM_CONTEXTMENU()
  ON_BN_CLICKED(IDC_ROSTER_NEW, OnNew)
  ON_BN_CLICKED(IDC_ROSTER_DELETE, OnDelete)
  ON_BN_CLICKED(IDC_ROSTER_PROPERTIES, OnProperties)
  ON_BN_CLICKED(IDC_ROSTER_PARTICIPATION, OnParticipation)
  ON_NOTIFY(NM_DBLCLK, IDC_ROSTER_LIST, OnPlayerListDblClk)
  ON_NOTIFY(LVN_COLUMNCLICK, IDC_ROSTER_LIST, OnPlayerListColumnClick)
  ON_NOTIFY(LVN_ITEMCHANGED, IDC_ROSTER_LIST, OnPlayerListItemChanged)
  ON_NOTIFY(LVN_KEYDOWN, IDC_ROSTER_LIST, OnPlayerListKeyDown)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x414b63
BOOL CPlayerRosterPage::OnInitDialog()
  {
  CDialog::OnInitDialog();

  // Fonts
  m_ctlPlayerList.SetFont(&m_pApp->m_fntNormal);
  m_btnParticipation.SetFont(&m_pApp->m_fntNormal);
  m_btnProperties.SetFont(&m_pApp->m_fntNormal);
  m_btnNew.SetFont(&m_pApp->m_fntNormal);
  m_btnDelete.SetFont(&m_pApp->m_fntNormal);

  // Player list
  m_ctlPlayerList.SendMessage(LVM_SETEXTENDEDLISTVIEWSTYLE,0,LVS_EX_FULLROWSELECT | LVS_EX_HEADERDRAGDROP);
  m_ctlPlayerList.SetImageList(&m_imlState,LVSIL_STATE);
  m_ctlPlayerList.InsertColumn(0,LoadResString(IDS_COLUMN_NAME));
  m_ctlPlayerList.InsertColumn(1,LoadResString(IDS_COLUMN_RANK));
  m_ctlPlayerList.InsertColumn(2,LoadResString(IDS_COLUMN_SCORE));
  m_ctlPlayerList.InsertColumn(3,LoadResString(IDS_TAB_ROUNDS));
  m_ctlPlayerList.InsertColumn(4,LoadResString(IDS_COLUMN_WON));
  m_ctlPlayerList.InsertColumn(5,LoadResString(IDS_COLUMN_LOST));
  m_ctlPlayerList.InsertColumn(6,LoadResString(IDS_COLUMN_PLAYINGTIME));
  m_ctlPlayerList.InsertColumn(7,LoadResString(IDS_COLUMN_COMMENT));

  FillPlayerList();

  return TRUE;
  }

// 4.07: 0x414dd4
void CPlayerRosterPage::OnNew()
  {
  // No new players when running from CD
  if (m_pApp->m_bCDMode)
    { AfxMessageBox(IDS_MSG_CDNOPLAYERS,MB_ICONSTOP); return; }

  // New player entry
  m_pApp->m_Players.SetSize(m_pApp->m_Players.GetSize()+1);
  CPlayerInfo *pPlayer=&m_pApp->m_Players[m_pApp->m_Players.GetSize()-1];
  pPlayer->Default(&m_pApp->m_PlayerRanks);
  // A dummy name, so that the new entry does not collide with the name below
  lstrcpy(pPlayer->Name,"_TempDummyName");
  CString strName=LoadResString(IDS_NEWPLAYER_NAME);
  MakeValidFileName(strName);
  MakeUniquePlayerName(strName);
  lstrcpy(pPlayer->Name,strName);
  lstrcpy(pPlayer->Comment,LoadResString(IDS_NEWPLAYER_COMMENT));
  pPlayer->Rank=0;
  pPlayer->m_strFilename=m_pApp->m_strPlayerPath+CString(pPlayer->Name)+".c4p";

  // One clonk
  CClonkInfo ClonkInfo;
  ClonkInfo.Default(C4ID_Clonk,&((CClonkApp*)AfxGetApp())->m_Defs,((CClonkApp*)AfxGetApp())->m_strExePath+"Names.txt");
  ClonkInfo.Promote(1,m_pApp->m_ClonkRanks);
  ClonkInfo.Experience=m_pApp->m_ClonkRanks.Experience(1);
  pPlayer->m_Crew.Add(ClonkInfo);

  // Save
  m_iSelected=m_pApp->m_Players.GetSize()-1;
  m_pApp->m_Players[m_iSelected].Save("");

  // A random portrait from Graphics.c4g
  C4FrontendGroup hGroup,hGraphics;
  BYTE *bpPortrait=NULL; int iSize=0; // Port: initialized (4.07: garbage if LoadEntry fails)
  hGraphics.Open(m_pApp->m_strExePath+"Graphics.c4g");
  hGroup.Open(m_pApp->m_Players[m_iSelected].m_strFilename);
  hGraphics.LoadEntry( (rand()%2) ? "Portrait1.bmp" : "Portrait2.bmp", &bpPortrait, &iSize);
  hGroup.Add(LoadResString(IDS_FILE_PORTRAIT),bpPortrait,iSize);
  hGroup.Close();
  hGraphics.Close();
  delete [] bpPortrait;
  hGroup.Open(m_pApp->m_Players[m_iSelected].m_strFilename);
  m_pApp->m_Players[m_iSelected].m_dibPortrait.LoadFromGroup(hGroup,LoadResString(IDS_FILE_PORTRAIT));
  hGroup.Close();

  // Show, participate, edit
  FillPlayerList();
  OnParticipation();
  OnProperties();
  }

// 4.07: 0x41519a
void CPlayerRosterPage::OnDelete()
  {
  CMessageDlg dlgMessage(IDS_MSG_DELETEPLAYER,TRUE);
  if (dlgMessage.DoModal()==IDOK)
    {
    EraseItem(m_pApp->m_Players[m_iSelected].m_strFilename);
    m_pApp->m_Players.RemoveAt(m_iSelected);
    m_iSelected=-1;
    FillPlayerList();
    }
  }

// 4.07: 0x41522e
void CPlayerRosterPage::EditPlayer(CPlayerInfo *pPlayer, CWnd *pParentWnd)
  {
  // Find the entry
  int iPlayer=-1;
  for (int cnt=0; cnt<m_pApp->m_Players.GetSize(); cnt++)
    if (&m_pApp->m_Players[cnt]==pPlayer)
      { iPlayer=cnt; break; }
  // Edit it as if it were selected
  int iSelected=m_iSelected;
  m_iSelected=iPlayer;
  DoPlayerProperties(pParentWnd);
  m_iSelected=iSelected;
  }

// 4.07: 0x415277
void CPlayerRosterPage::OnProperties()
  {
  DoPlayerProperties(NULL);
  }

// 4.07: 0x41527f
void CPlayerRosterPage::DoPlayerProperties(CWnd *pParentWnd)
  {
  // No player editing when running from CD
  if (m_pApp->m_bCDMode)
    { AfxMessageBox(IDS_MSG_CDNOPLAYERS,MB_ICONSTOP); return; }

  CPlayerInfo *pPlayer=&m_pApp->m_Players[m_iSelected];

  // Player sheet
  CPlayerSheet dlgSheet(LoadResString(IDS_PLAYERPROPERTIES),pParentWnd,0);
  dlgSheet.m_psh.dwFlags|=PSH_NOAPPLYNOW;
  g_iSheetPlayer=m_iSelected;

  // Player page values
  CDib *pPortrait=&pPlayer->m_dibPortrait;
  dlgSheet.m_pagePlayer.m_pPortrait=pPortrait;
  dlgSheet.m_pagePlayer.m_strName=pPlayer->Name;
  dlgSheet.m_pagePlayer.m_iRank=pPlayer->Rank;
  dlgSheet.m_pagePlayer.m_iPrefColor=pPlayer->PrefColor;
  dlgSheet.m_pagePlayer.m_iPrefControl=pPlayer->PrefControl;
  dlgSheet.m_pagePlayer.m_iPrefPosition=pPlayer->PrefPosition;
  dlgSheet.m_pagePlayer.m_strRankName=pPlayer->RankName;
  dlgSheet.m_pagePlayer.m_strComment=pPlayer->Comment;
  dlgSheet.m_pagePlayer.m_strScore.Format("%i",pPlayer->Score);
  dlgSheet.m_pagePlayer.m_strRounds.Format("%i",pPlayer->Rounds);
  dlgSheet.m_pagePlayer.m_strRoundsWon.Format("%i",pPlayer->RoundsWon);
  dlgSheet.m_pagePlayer.m_strRoundsLost.Format("%i",pPlayer->RoundsLost);
  dlgSheet.m_pagePlayer.m_strPlayingTime=TimeString(pPlayer->TotalPlayingTime);

  // Back up the crew: the crew page edits it directly
  CClonkInfoArray Crew;
  Crew.Copy(pPlayer->m_Crew);

  if (dlgSheet.DoModal()==IDOK)
    {
    // Values
    pPlayer->Rank=dlgSheet.m_pagePlayer.m_iRank;
    pPlayer->PrefColor=dlgSheet.m_pagePlayer.m_iPrefColor;
    pPlayer->PrefControl=dlgSheet.m_pagePlayer.m_iPrefControl;
    pPlayer->PrefPosition=dlgSheet.m_pagePlayer.m_iPrefPosition;
    // Name
    MakeValidFileName(dlgSheet.m_pagePlayer.m_strName);
    if (dlgSheet.m_pagePlayer.m_strName!=pPlayer->Name)
      {
      MakeUniquePlayerName(dlgSheet.m_pagePlayer.m_strName);
      lstrcpy(pPlayer->Name,dlgSheet.m_pagePlayer.m_strName);
      }
    // Rename the file after the name
    CString strFilename=m_pApp->m_strPlayerPath+CString(pPlayer->Name)+".c4p";
    MoveFile(pPlayer->m_strFilename,strFilename);
    pPlayer->m_strFilename=strFilename;
    // Save
    m_pApp->m_Players[m_iSelected].Save(dlgSheet.m_pagePlayer.m_strPortrait);
    // Portrait
    if (dlgSheet.m_pagePlayer.m_strPortrait=="remove")
      pPortrait->Clear();
    else if (!dlgSheet.m_pagePlayer.m_strPortrait.IsEmpty())
      pPortrait->LoadFromFile(dlgSheet.m_pagePlayer.m_strPortrait);
    // Show
    FillPlayerList();
    }
  else
    {
    // Restore the crew
    pPlayer->m_Crew.Copy(Crew);
    }
  }

// 4.07: 0x4155d7
void CPlayerRosterPage::OnPlayerListDblClk(NMHDR* pNMHDR, LRESULT* pResult)
  {
  OnParticipation();
  *pResult = 0;
  }

// 4.07: 0x4155e6
void CPlayerRosterPage::OnParticipation()
  {
  if (m_iSelected>-1)
    {
    // Count participants
    int iParticipants=0;
    for (int cnt=0; cnt<m_pApp->m_Players.GetSize(); cnt++)
      if (m_pApp->m_Players[cnt].m_fParticipating)
        iParticipants++;
    // Toggle (at most four)
    CPlayerInfo *pPlayer=&m_pApp->m_Players[m_iSelected];
    if (!pPlayer->m_fParticipating && (iParticipants<4))
      pPlayer->m_fParticipating=TRUE;
    else
      pPlayer->m_fParticipating=FALSE;
    // State icon
    int iItem=m_ctlPlayerList.GetNextItem(-1,LVNI_SELECTED);
    m_ctlPlayerList.SetItem(iItem,0,LVIF_STATE,NULL,0,
                            pPlayer->m_fParticipating ? INDEXTOSTATEIMAGEMASK(2) : 0,
                            LVIS_STATEIMAGEMASK,0);
    m_ctlPlayerList.Update(iItem);
    }
  }

// 4.07: 0x4156af
void CPlayerRosterPage::OnPlayerListColumnClick(NMHDR* pNMHDR, LRESULT* pResult)
  {
  NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
  m_iSortColumn=pNMListView->iSubItem;
  m_ctlPlayerList.SortItems(ComparePlayers,m_iSortColumn);
  *pResult = 0;
  }

// 4.07: 0x4156da
int CALLBACK CPlayerRosterPage::ComparePlayers(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
  {
  CClonkApp *pApp=(CClonkApp*)AfxGetApp();
  CPlayerInfo *pPlayer1=&pApp->m_Players[(int)lParam1];
  CPlayerInfo *pPlayer2=&pApp->m_Players[(int)lParam2];
  int iValue1,iValue2;
  switch (lParamSort)
    {
    // Name, comment: alphabetically
    case 0: return lstrcmp(pPlayer1->Name,pPlayer2->Name);
    case 7: return lstrcmp(pPlayer1->Comment,pPlayer2->Comment);
    // Values: highest first
    case 2: iValue1=pPlayer1->Score; iValue2=pPlayer2->Score; break;
    case 3: iValue1=pPlayer1->Rounds; iValue2=pPlayer2->Rounds; break;
    case 4: iValue1=pPlayer1->RoundsWon; iValue2=pPlayer2->RoundsWon; break;
    case 5: iValue1=pPlayer1->RoundsLost; iValue2=pPlayer2->RoundsLost; break;
    case 6: iValue1=pPlayer1->TotalPlayingTime; iValue2=pPlayer2->TotalPlayingTime; break;
    // Rank (1) is not sorted
    default: return 0;
    }
  if (iValue1>iValue2) return -1;
  if (iValue1<iValue2) return +1;
  return 0;
  }

// 4.07: 0x415843
void CPlayerRosterPage::OnContextMenu(CWnd* pWnd, CPoint point)
  {
  if (pWnd==&m_ctlPlayerList)
    {
    CMenu menu;
    menu.LoadMenu(IDR_CONTEXTMENUS);
    CMenu *pPopup=menu.GetSubMenu(0);
    if (m_ctlPlayerList.GetSelectedCount()==0)
      {
      pPopup->EnableMenuItem(IDC_ROSTER_PARTICIPATION,MF_GRAYED);
      pPopup->EnableMenuItem(IDC_ROSTER_DELETE,MF_GRAYED);
      pPopup->EnableMenuItem(IDC_ROSTER_PROPERTIES,MF_GRAYED);
      }
    pPopup->TrackPopupMenu(TPM_RIGHTBUTTON,point.x,point.y,this);
    }
  }

// 4.07: 0x415910
void CPlayerRosterPage::OnPlayerListItemChanged(NMHDR* pNMHDR, LRESULT* pResult)
  {
  NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
  // Ignore an item that only loses the focus
  if ((pNMListView->uOldState!=LVIS_FOCUSED) || (pNMListView->uNewState!=0))
    {
    // Selection
    bool fSelected;
    int iItem=m_ctlPlayerList.GetNextItem(-1,LVNI_SELECTED);
    if (iItem>-1)
      { fSelected=true; m_iSelected=m_ctlPlayerList.GetItemData(iItem); }
    else
      { fSelected=false; m_iSelected=-1; }
    // Portrait
    CRect rect;
    m_ctlPortrait.GetWindowRect(rect);
    ScreenToClient(rect);
    InvalidateRect(rect);
    // Buttons
    m_btnDelete.EnableWindow(fSelected);
    m_btnParticipation.EnableWindow(fSelected);
    m_btnProperties.EnableWindow(fSelected);
    }
  *pResult = 0;
  }

// 4.07: 0x4159cc
void CPlayerRosterPage::FillPlayerList()
  {
  m_ctlPlayerList.DeleteAllItems();
  // Players
  for (int cnt=0; cnt<m_pApp->m_Players.GetSize(); cnt++)
    {
    SetPlayerListItem(cnt);
    // Reselect
    if (cnt==m_iSelected)
      {
      m_ctlPlayerList.SetItem(cnt,0,LVIF_STATE,NULL,0,LVIS_SELECTED | LVIS_FOCUSED,LVIS_SELECTED | LVIS_FOCUSED,0);
      m_ctlPlayerList.Update(cnt);
      }
    }
  // Sort
  m_ctlPlayerList.SortItems(ComparePlayers,m_iSortColumn);
  // Column widths
  int iWidth = m_pApp->m_bNarrowColumns ? LVSCW_AUTOSIZE : LVSCW_AUTOSIZE_USEHEADER;
  m_ctlPlayerList.SetColumnWidth(0,iWidth);
  m_ctlPlayerList.SetColumnWidth(1,iWidth);
  m_ctlPlayerList.SetColumnWidth(2,iWidth);
  m_ctlPlayerList.SetColumnWidth(3,iWidth);
  m_ctlPlayerList.SetColumnWidth(4,iWidth);
  m_ctlPlayerList.SetColumnWidth(5,iWidth);
  m_ctlPlayerList.SetColumnWidth(6,iWidth);
  m_ctlPlayerList.SetColumnWidth(7,iWidth);
  // Update selection, portrait and buttons
  NM_LISTVIEW nmListView; LRESULT lResult;
  memset(&nmListView,0,sizeof(nmListView));
  OnPlayerListItemChanged((NMHDR*)&nmListView,&lResult);
  }

// 4.07: 0x415aef
void CPlayerRosterPage::SetPlayerListItem(int iPlayer)
  {
  CPlayerInfo *pPlayer=&m_pApp->m_Players[iPlayer];

  // Item: name, participation state, player index
  LV_ITEM lvItem;
  memset(&lvItem,0,sizeof(lvItem));
  lvItem.mask=LVIF_TEXT | LVIF_STATE | LVIF_PARAM;
  lvItem.iItem=iPlayer;
  lvItem.stateMask=LVIS_STATEIMAGEMASK;
  lvItem.cchTextMax=C4MaxName;
  lvItem.pszText=pPlayer->Name;
  lvItem.lParam=iPlayer;
  lvItem.state = pPlayer->m_fParticipating ? INDEXTOSTATEIMAGEMASK(2) : 0;
  m_ctlPlayerList.InsertItem(&lvItem);

  // Sub items
  CString strText;
  m_ctlPlayerList.SetItem(iPlayer,1,LVIF_TEXT,pPlayer->RankName,0,0,0,0);
  strText.Format("%i",pPlayer->Score);
  m_ctlPlayerList.SetItem(iPlayer,2,LVIF_TEXT,strText,0,0,0,0);
  strText.Format("%i",pPlayer->Rounds);
  m_ctlPlayerList.SetItem(iPlayer,3,LVIF_TEXT,strText,0,0,0,0);
  strText.Format("%i",pPlayer->RoundsWon);
  m_ctlPlayerList.SetItem(iPlayer,4,LVIF_TEXT,strText,0,0,0,0);
  strText.Format("%i",pPlayer->RoundsLost);
  m_ctlPlayerList.SetItem(iPlayer,5,LVIF_TEXT,strText,0,0,0,0);
  m_ctlPlayerList.SetItem(iPlayer,6,LVIF_TEXT,TimeString(pPlayer->TotalPlayingTime),0,0,0,0);
  m_ctlPlayerList.SetItem(iPlayer,7,LVIF_TEXT,pPlayer->Comment,0,0,0,0);
  }

// 4.07: 0x415d03
void CPlayerRosterPage::OnPaint()
  {
  CPaintDC dc(this);
  // Portrait frame
  CRect rect;
  m_ctlPortrait.GetWindowRect(rect);
  ScreenToClient(rect);
  // Portrait of the selected player
  CDib *pPortrait=NULL;
  if (m_iSelected>-1) pPortrait=&m_pApp->m_Players[m_iSelected].m_dibPortrait;
  if (pPortrait && (pPortrait->m_pBMI!=NULL))
    pPortrait->Draw(dc.GetSafeHdc(),rect.left,rect.top,rect.Width(),rect.Height(),true);
  }

// 4.07: 0x415db8
BOOL CPlayerRosterPage::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x415dcb
void CPlayerRosterPage::MakeUniquePlayerName(CString &rName)
  {
  CString strSuffix;
  int iNumber=2;
  bool fFound;
  do
    {
    fFound=false;
    for (int cnt=0; cnt<m_pApp->m_Players.GetSize(); cnt++)
      if ((rName+strSuffix)==m_pApp->m_Players[cnt].Name)
        {
        strSuffix.Format(" (%i)",iNumber++);
        fFound=true;
        break;
        }
    }
  while (fFound);
  rName+=strSuffix;
  }

// 4.07: 0x415eaa
void CPlayerRosterPage::Refresh(bool bReload)
  {
  if (bReload) m_pApp->LoadPlayers();
  FillPlayerList();
  }

// 4.07: 0x415ec7
void CPlayerRosterPage::OnPlayerListKeyDown(NMHDR* pNMHDR, LRESULT* pResult)
  {
  LV_KEYDOWN* pLVKeyDow = (LV_KEYDOWN*)pNMHDR;
  // Alt+Enter: properties. 4.07: flags is the key message's HIWORD(lParam);
  // 0x2000 is KF_ALTDOWN.
  if (pLVKeyDow->wVKey==VK_RETURN)
    if (pLVKeyDow->flags & 0x2000)
      OnProperties();
  *pResult = 0;
  }
