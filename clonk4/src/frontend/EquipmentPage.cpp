/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CEquipmentPage: round options tab "Equipment" */

#include "stdafx.h"
#include "EquipmentPage.h"
#include "ClonkApp.h"
#include "MessageDlg.h"
#include "FrontendUtil.h"

#include <C4Def.h>

// 4.07: 0x407989
CEquipmentPage::CEquipmentPage(CWnd* pParent /*=NULL*/)
  : CDialog(CEquipmentPage::IDD, pParent)
  {
  //{{AFX_DATA_INIT(CEquipmentPage)
  //}}AFX_DATA_INIT
  m_pApp=(CClonkApp*)AfxGetApp();
  m_iPlayer=0;
  m_pBackground=&m_pApp->m_dibTab;
  }

// 4.07: 0x407c4f
CEquipmentPage::~CEquipmentPage()
  {
  }

// 4.07: 0x407e94
void CEquipmentPage::DoDataExchange(CDataExchange* pDX)
  {
  //{{AFX_DATA_MAP(CEquipmentPage)
  DDX_Control(pDX, IDC_EQUIP_STARTY_LABEL, m_stcStartY);
  DDX_Control(pDX, IDC_EQUIP_STARTX_LABEL, m_stcStartX);
  DDX_Control(pDX, IDC_EQUIP_STARTY, m_edtStartY);
  DDX_Control(pDX, IDC_EQUIP_STARTX, m_edtStartX);
  DDX_Control(pDX, IDC_EQUIP_VEHICLES_HEADER, m_hdrVehicles);
  DDX_Control(pDX, IDC_EQUIP_BUILDINGS_HEADER, m_hdrBuildings);
  DDX_Control(pDX, IDC_EQUIP_WEALTH_SPIN, m_spnWealth);
  DDX_Control(pDX, IDC_EQUIP_CREW_SPIN, m_spnCrew);
  DDX_Control(pDX, IDC_EQUIP_VEHICLES_LABEL, m_stcVehicles);
  DDX_Control(pDX, IDC_EQUIP_VEHICLES, m_lstVehicles);
  DDX_Control(pDX, IDC_EQUIP_BUILDINGS_LABEL, m_stcBuildings);
  DDX_Control(pDX, IDC_EQUIP_BUILDINGS, m_lstBuildings);
  DDX_Control(pDX, IDC_EQUIP_WEALTH_ICON, m_stcWealthIcon);
  DDX_Control(pDX, IDC_EQUIP_CREW_ICON, m_stcCrewIcon);
  DDX_Control(pDX, IDC_EQUIP_SETTINGSFOR_LABEL, m_stcSettingsFor);
  DDX_Control(pDX, IDC_EQUIP_CREW_LABEL, m_stcCrew);
  DDX_Control(pDX, IDC_EQUIP_WEALTH_LABEL, m_stcWealth);
  DDX_Control(pDX, IDC_EQUIP_ALLPLAYERS, m_btnAllPlayers);
  DDX_Control(pDX, IDC_EQUIP_PLAYER1, m_btnPlayer1);
  DDX_Control(pDX, IDC_EQUIP_PLAYER2, m_btnPlayer2);
  DDX_Control(pDX, IDC_EQUIP_PLAYER3, m_btnPlayer3);
  DDX_Control(pDX, IDC_EQUIP_PLAYER4, m_btnPlayer4);
  DDX_Control(pDX, IDC_EQUIP_CREW, m_edtCrew);
  DDX_Control(pDX, IDC_EQUIP_WEALTH, m_edtWealth);
  DDX_Control(pDX, IDC_EQUIP_MATERIAL_LABEL, m_stcEquipment);
  DDX_Control(pDX, IDC_EQUIP_PRODUCABLE_LABEL, m_stcProducable);
  DDX_Control(pDX, IDC_EQUIP_PURCHASABLE_HEADER, m_hdrPurchasable);
  DDX_Control(pDX, IDC_EQUIP_RESUPPLY_LABEL, m_stcResupply);
  DDX_Control(pDX, IDC_EQUIP_PURCHASABLE_LABEL, m_stcPurchasable);
  DDX_Control(pDX, IDC_EQUIP_RESUPPLY, m_lstResupply);
  DDX_Control(pDX, IDC_EQUIP_PURCHASABLE, m_lstPurchasable);
  DDX_Control(pDX, IDC_EQUIP_PRODUCABLE_HEADER, m_hdrProducable);
  DDX_Control(pDX, IDC_EQUIP_MATERIAL_HEADER, m_hdrEquipment);
  DDX_Control(pDX, IDC_EQUIP_RESUPPLY_HEADER, m_hdrResupply);
  DDX_Control(pDX, IDC_EQUIP_MATERIAL, m_lstEquipment);
  DDX_Control(pDX, IDC_EQUIP_PRODUCABLE, m_lstProducable);
  //}}AFX_DATA_MAP
  }

// 4.07: map 0x456d70
BEGIN_MESSAGE_MAP(CEquipmentPage, CDialog)
  //{{AFX_MSG_MAP(CEquipmentPage)
  ON_WM_ERASEBKGND()
  ON_EN_KILLFOCUS(IDC_EQUIP_CREW, OnKillFocusCrew)
  ON_EN_KILLFOCUS(IDC_EQUIP_WEALTH, OnKillFocusWealth)
  ON_NOTIFY(UDN_DELTAPOS, IDC_EQUIP_CREW_SPIN, OnDeltaPosCrew)
  ON_NOTIFY(UDN_DELTAPOS, IDC_EQUIP_WEALTH_SPIN, OnDeltaPosWealth)
  ON_WM_PAINT()
  ON_WM_CONTEXTMENU()
  ON_CONTROL(VSN_CHANGE, IDC_EQUIP_BUILDINGS, OnChangeBuildings)
  ON_CONTROL(VSN_CHANGE, IDC_EQUIP_VEHICLES, OnChangeVehicles)
  ON_CONTROL(VSN_CHANGE, IDC_EQUIP_MATERIAL, OnChangeEquipment)
  ON_CONTROL(VSN_CHANGE, IDC_EQUIP_PRODUCABLE, OnChangeProducable)
  ON_CONTROL(VSN_CHANGE, IDC_EQUIP_PURCHASABLE, OnChangePurchasable)
  ON_CONTROL(VSN_CHANGE, IDC_EQUIP_RESUPPLY, OnChangeResupply)
  ON_EN_KILLFOCUS(IDC_EQUIP_STARTX, OnKillFocusStartX)
  ON_EN_KILLFOCUS(IDC_EQUIP_STARTY, OnKillFocusStartY)
  ON_COMMAND_RANGE(IDC_EQUIP_PLAYER1, IDC_EQUIP_ALLPLAYERS, OnPlayerSelect)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x40812c
BOOL CEquipmentPage::OnInitDialog()
  {
  CDialog::OnInitDialog();
  // Fonts
  m_stcSettingsFor.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcCrew.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcWealth.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_edtCrew.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_edtWealth.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcStartX.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcStartY.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_edtStartX.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_edtStartY.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnPlayer1.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnPlayer2.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnPlayer3.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnPlayer4.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnAllPlayers.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcBuildings.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcVehicles.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcEquipment.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcProducable.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcPurchasable.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcResupply.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_lstBuildings.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_lstVehicles.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_lstEquipment.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_lstProducable.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_lstPurchasable.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_lstResupply.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  // Edit margins
  m_edtCrew.SendMessage(EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELONG(3,3));
  m_edtWealth.SendMessage(EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELONG(3,3));
  m_edtStartX.SendMessage(EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELONG(3,3));
  m_edtStartY.SendMessage(EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELONG(3,3));
  // List item sizes (4.07: the purchasable list takes the resupply list's item height)
  m_lstBuildings.SendMessage(LB_SETITEMHEIGHT,0,(WORD)m_lstBuildings.m_iItemHeight);
  m_lstVehicles.SendMessage(LB_SETITEMHEIGHT,0,(WORD)m_lstVehicles.m_iItemHeight);
  m_lstEquipment.SendMessage(LB_SETITEMHEIGHT,0,(WORD)m_lstEquipment.m_iItemHeight);
  m_lstProducable.SendMessage(LB_SETITEMHEIGHT,0,(WORD)m_lstProducable.m_iItemHeight);
  m_lstPurchasable.SendMessage(LB_SETITEMHEIGHT,0,(WORD)m_lstResupply.m_iItemHeight);
  m_lstResupply.SendMessage(LB_SETITEMHEIGHT,0,(WORD)m_lstResupply.m_iItemHeight);
  m_lstBuildings.SendMessage(LB_SETCOLUMNWIDTH,32,0);
  m_lstVehicles.SendMessage(LB_SETCOLUMNWIDTH,32,0);
  m_lstEquipment.SendMessage(LB_SETCOLUMNWIDTH,32,0);
  m_lstProducable.SendMessage(LB_SETCOLUMNWIDTH,32,0);
  m_lstPurchasable.SendMessage(LB_SETCOLUMNWIDTH,32,0);
  m_lstResupply.SendMessage(LB_SETCOLUMNWIDTH,32,0);
  // Knowledge has no counts
  m_lstProducable.m_fCounts=false;
  // Categories and captions for the selection dialog
  m_lstPurchasable.m_dwCategory=C4D_SelectHomebase;
  m_lstResupply.m_dwCategory=C4D_SelectHomebase;
  m_lstBuildings.m_dwCategory=C4D_SelectBuilding;
  m_lstVehicles.m_dwCategory=C4D_SelectVehicle;
  m_lstEquipment.m_dwCategory=C4D_SelectMaterial;
  m_lstProducable.m_dwCategory=C4D_SelectKnowledge;
  m_lstBuildings.m_strCaption=LoadResString(IDS_IDLIST_BUILDINGS);
  m_lstVehicles.m_strCaption=LoadResString(IDS_IDLIST_VEHICLES);
  m_lstEquipment.m_strCaption=LoadResString(IDS_IDLIST_MATERIAL);
  m_lstProducable.m_strCaption=LoadResString(IDS_IDLIST_KNOWLEDGE);
  m_lstPurchasable.m_strCaption=LoadResString(IDS_IDLIST_HOMEBASEMATERIAL);
  m_lstResupply.m_strCaption=LoadResString(IDS_IDLIST_HOMEBASEPRODUCTION);
  // Headers
  m_hdrBuildings.m_pListBox=&m_lstBuildings;
  m_hdrVehicles.m_pListBox=&m_lstVehicles;
  m_hdrEquipment.m_pListBox=&m_lstEquipment;
  m_hdrProducable.m_pListBox=&m_lstProducable;
  m_hdrPurchasable.m_pListBox=&m_lstPurchasable;
  m_hdrResupply.m_pListBox=&m_lstResupply;
  return TRUE;
  }

// 4.07: 0x40c2cc (the empty function shared by the pages)
void CEquipmentPage::OnOK()
  {
  }

// 4.07: 0x40c2cc
void CEquipmentPage::OnCancel()
  {
  }

// 4.07: 0x408700
BOOL CEquipmentPage::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x408716
void CEquipmentPage::OnPaint()
  {
  CPaintDC dc(this);
  CRect rect;
  m_stcCrewIcon.GetWindowRect(&rect); ScreenToClient(&rect);
  ImageList_Draw(m_pApp->m_imlIcons.m_hImageList,1,dc.GetSafeHdc(),rect.left,rect.top,ILD_TRANSPARENT);
  m_stcWealthIcon.GetWindowRect(&rect); ScreenToClient(&rect);
  ImageList_Draw(m_pApp->m_imlIcons.m_hImageList,2,dc.GetSafeHdc(),rect.left,rect.top,ILD_TRANSPARENT);
  }

// 4.07: 0x4087ec
void CEquipmentPage::SelectPlayer(int iPlayer)
  {
  CheckRadioButton(IDC_EQUIP_PLAYER1,IDC_EQUIP_ALLPLAYERS,IDC_EQUIP_PLAYER1+iPlayer);
  if (iPlayer==4)
    {
    // All players: show the first
    ShowPlayer(0);
    m_iPlayer=4;
    }
  else
    // 4.07 bug: m_iPlayer is not set here; after a round in "All players"
    // mode, LoadScenario shows player 1 while edits still go to all four
    ShowPlayer(iPlayer);
  }

// 4.07: 0x40882d
void CEquipmentPage::OnPlayerSelect(UINT nID)
  {
  C4Scenario &rScenario=m_pApp->m_EditRound;
  // Only the radio that became checked
  if (!GetDlgItem(nID)->SendMessage(BM_GETCHECK,0,0)) return;
  int iPrevPlayer=m_iPlayer;
  m_iPlayer=nID-IDC_EQUIP_PLAYER1;
  if (m_iPlayer!=4)
    {
    ShowPlayer(m_iPlayer);
    return;
    }
  // All players: the shown settings are copied to all four after a confirmation
  CMessageDlg dlg(IDS_MSG_SETTINGSALLPLAYERS,TRUE);
  if (dlg.DoModal()==IDOK)
    {
    OnKillFocusCrew();
    OnKillFocusWealth();
    for (int iPlr=0; iPlr<C4S_MaxPlayer; iPlr++)
      {
      rScenario.PlrStart[iPlr].ReadyBase=*m_lstBuildings.m_pIDList;
      rScenario.PlrStart[iPlr].ReadyVehic=*m_lstVehicles.m_pIDList;
      rScenario.PlrStart[iPlr].ReadyMaterial=*m_lstEquipment.m_pIDList;
      rScenario.PlrStart[iPlr].BuildKnowledge=*m_lstProducable.m_pIDList;
      rScenario.PlrStart[iPlr].HomeBaseMaterial=*m_lstPurchasable.m_pIDList;
      rScenario.PlrStart[iPlr].HomeBaseProduction=*m_lstResupply.m_pIDList;
      }
    }
  else
    {
    CheckRadioButton(IDC_EQUIP_PLAYER1,IDC_EQUIP_ALLPLAYERS,IDC_EQUIP_PLAYER1+iPrevPlayer);
    m_iPlayer=iPrevPlayer;
    }
  }

// 4.07: 0x408986
void CEquipmentPage::ShowPlayer(int iPlayer)
  {
  C4Scenario &rScenario=m_pApp->m_EditRound;
  CString strValue;
  strValue.Format("%i",m_iCrew[iPlayer]);
  m_edtCrew.SetWindowText(strValue);
  strValue.Format("%i",m_iWealth[iPlayer]);
  m_edtWealth.SetWindowText(strValue);
  strValue.Format("%i",m_iStartX[iPlayer]);
  m_edtStartX.SetWindowText(strValue);
  strValue.Format("%i",m_iStartY[iPlayer]);
  m_edtStartY.SetWindowText(strValue);
  C4SPlrStart &rPlrStart=rScenario.PlrStart[iPlayer];
  m_lstVehicles.m_pIDList=&rPlrStart.ReadyVehic;
  m_lstEquipment.m_pIDList=&rPlrStart.ReadyMaterial;
  m_lstProducable.m_pIDList=&rPlrStart.BuildKnowledge;
  m_lstBuildings.m_pIDList=&rPlrStart.ReadyBase;
  m_lstResupply.m_pIDList=&rPlrStart.HomeBaseProduction;
  m_lstPurchasable.m_pIDList=&rPlrStart.HomeBaseMaterial;
  rPlrStart.ReadyBase.ConsolidateValids(m_pApp->m_Defs);
  m_lstVehicles.m_pIDList->ConsolidateValids(m_pApp->m_Defs);
  m_lstEquipment.m_pIDList->ConsolidateValids(m_pApp->m_Defs);
  m_lstProducable.m_pIDList->ConsolidateValids(m_pApp->m_Defs);
  m_lstPurchasable.m_pIDList->ConsolidateValids(m_pApp->m_Defs);
  m_lstResupply.m_pIDList->ConsolidateValids(m_pApp->m_Defs);
  m_lstBuildings.Refresh();
  m_lstVehicles.Refresh();
  m_lstEquipment.Refresh();
  m_lstProducable.Refresh();
  m_lstPurchasable.Refresh();
  m_lstResupply.Refresh();
  }

// 4.07: 0x408b69
void CEquipmentPage::OnKillFocusCrew()
  {
  C4SVal &rCrew=m_pApp->m_EditRound.PlrStart[0].Crew;
  int iValue=BoundEditValue(&m_edtCrew,rCrew.Min,rCrew.Max);
  if (m_iPlayer<4)
    m_iCrew[m_iPlayer]=iValue;
  else
    m_iCrew[0]=m_iCrew[1]=m_iCrew[2]=m_iCrew[3]=iValue;
  }

// 4.07: 0x408baf
void CEquipmentPage::OnKillFocusWealth()
  {
  C4SVal &rWealth=m_pApp->m_EditRound.PlrStart[0].Wealth;
  int iValue=BoundEditValue(&m_edtWealth,rWealth.Min,rWealth.Max);
  if (m_iPlayer<4)
    m_iWealth[m_iPlayer]=iValue;
  else
    m_iWealth[0]=m_iWealth[1]=m_iWealth[2]=m_iWealth[3]=iValue;
  }

// 4.07: 0x408bf5
void CEquipmentPage::OnKillFocusStartX()
  {
  // A start position only for single players
  if (m_iPlayer<4)
    m_iStartX[m_iPlayer]=BoundEditValue(&m_edtStartX,-1,1000);
  }

// 4.07: 0x408c2a
void CEquipmentPage::OnKillFocusStartY()
  {
  if (m_iPlayer<4)
    m_iStartY[m_iPlayer]=BoundEditValue(&m_edtStartY,-1,1000);
  }

// 4.07: 0x408c5f
void CEquipmentPage::OnContextMenu(CWnd* pWnd, CPoint point)
  {
  CIDListBox *pList=(CIDListBox*)pWnd;
  if ( (pList==&m_lstBuildings) || (pList==&m_lstVehicles)
    || (pList==&m_lstEquipment) || (pList==&m_lstProducable)
    || (pList==&m_lstPurchasable) || (pList==&m_lstResupply) )
    {
    CMenu menu;
    menu.LoadMenu(IDR_CONTEXTMENUS);
    CMenu *pPopup=menu.GetSubMenu(3);
    // Select the item under the cursor
    CPoint ptClient=point;
    pList->ScreenToClient(&ptClient);
    BOOL bOutside;
    UINT nItem=pList->ItemFromPoint(ptClient,bOutside);
    pList->SendMessage(LB_SETCURSEL,nItem,0);
    pList->SetFocus();
    if (pList->SendMessage(LB_GETCURSEL,0,0)==LB_ERR)
      {
      ::EnableMenuItem(pPopup->m_hMenu,ID_UNITLIST_INCREASE,MF_GRAYED);
      ::EnableMenuItem(pPopup->m_hMenu,ID_UNITLIST_DECREASE,MF_GRAYED);
      ::EnableMenuItem(pPopup->m_hMenu,ID_UNITLIST_DELETE,MF_GRAYED);
      }
    int iData=(int)pList->SendMessage(LB_GETITEMDATA,pList->SendMessage(LB_GETCURSEL,0,0),0);
    C4Def *pDef=m_pApp->m_Defs.ID2Def(pList->m_pIDList->GetID(iData));
    CString strIncrease("+ ");
    CString strDecrease("-  ");
    if (pDef)
      {
      strIncrease+=pDef->Name;
      strDecrease+=pDef->Name;
      ::ModifyMenu(pPopup->m_hMenu,ID_UNITLIST_INCREASE,MF_STRING,ID_UNITLIST_INCREASE,strIncrease);
      ::ModifyMenu(pPopup->m_hMenu,ID_UNITLIST_DECREASE,MF_STRING,ID_UNITLIST_DECREASE,strDecrease);
      }
    // The command goes to the list as a key
    switch (pPopup->TrackPopupMenu(TPM_RIGHTBUTTON|TPM_NONOTIFY|TPM_RETURNCMD,point.x,point.y,this))
      {
      case ID_UNITLIST_ADD: pList->OnKeyDown(VK_INSERT,0,0); break;
      case ID_UNITLIST_DELETE: pList->OnKeyDown(VK_DELETE,0,0); break;
      case ID_UNITLIST_DECREASE: pList->OnKeyDown(VK_SUBTRACT,0,0); break;
      case ID_UNITLIST_INCREASE: pList->OnKeyDown(VK_ADD,0,0); break;
      }
    menu.DestroyMenu();
    }
  }

// 4.07: 0x408e94
void CEquipmentPage::OnDeltaPosCrew(NMHDR* pNMHDR, LRESULT* pResult)
  {
  // 4.07: UDN_DELTAPOS comes before the spin changes the edit, so this
  // bounds the old text
  OnKillFocusCrew();
  *pResult=0;
  }

// 4.07: 0x408ea3
void CEquipmentPage::OnDeltaPosWealth(NMHDR* pNMHDR, LRESULT* pResult)
  {
  OnKillFocusWealth();
  *pResult=0;
  }

// 4.07: 0x408eb2
void CEquipmentPage::OnChangeBuildings()
  {
  if (m_iPlayer==4)
    for (int iPlr=0; iPlr<C4S_MaxPlayer; iPlr++)
      m_pApp->m_EditRound.PlrStart[iPlr].ReadyBase=*m_lstBuildings.m_pIDList;
  }

// 4.07: 0x408eea
void CEquipmentPage::OnChangeVehicles()
  {
  if (m_iPlayer==4)
    for (int iPlr=0; iPlr<C4S_MaxPlayer; iPlr++)
      m_pApp->m_EditRound.PlrStart[iPlr].ReadyVehic=*m_lstVehicles.m_pIDList;
  }

// 4.07: 0x408f22
void CEquipmentPage::OnChangeEquipment()
  {
  if (m_iPlayer==4)
    for (int iPlr=0; iPlr<C4S_MaxPlayer; iPlr++)
      m_pApp->m_EditRound.PlrStart[iPlr].ReadyMaterial=*m_lstEquipment.m_pIDList;
  }

// 4.07: 0x408f5a
void CEquipmentPage::OnChangeProducable()
  {
  if (m_iPlayer==4)
    for (int iPlr=0; iPlr<C4S_MaxPlayer; iPlr++)
      m_pApp->m_EditRound.PlrStart[iPlr].BuildKnowledge=*m_lstProducable.m_pIDList;
  }

// 4.07: 0x408f92
void CEquipmentPage::OnChangePurchasable()
  {
  if (m_iPlayer==4)
    for (int iPlr=0; iPlr<C4S_MaxPlayer; iPlr++)
      m_pApp->m_EditRound.PlrStart[iPlr].HomeBaseMaterial=*m_lstPurchasable.m_pIDList;
  }

// 4.07: 0x408fca
void CEquipmentPage::OnChangeResupply()
  {
  if (m_iPlayer==4)
    for (int iPlr=0; iPlr<C4S_MaxPlayer; iPlr++)
      m_pApp->m_EditRound.PlrStart[iPlr].HomeBaseProduction=*m_lstResupply.m_pIDList;
  }

// 4.07: 0x409002
void CEquipmentPage::LoadScenario()
  {
  C4Scenario &rScenario=m_pApp->m_EditRound;
  m_spnCrew.SendMessage(UDM_SETRANGE,0,MAKELONG(rScenario.PlrStart[0].Crew.Max,rScenario.PlrStart[0].Crew.Min));
  m_spnWealth.SendMessage(UDM_SETRANGE,0,MAKELONG(rScenario.PlrStart[0].Wealth.Max,rScenario.PlrStart[0].Wealth.Min));
  for (int iPlr=0; iPlr<C4S_MaxPlayer; iPlr++)
    {
    m_iCrew[iPlr]=rScenario.PlrStart[iPlr].Crew.Std;
    m_iWealth[iPlr]=rScenario.PlrStart[iPlr].Wealth.Std;
    m_iStartX[iPlr]=rScenario.PlrStart[iPlr].PositionX;
    m_iStartY[iPlr]=rScenario.PlrStart[iPlr].PositionY;
    }
  // All players if their equipment is the same
  int iPlayer;
  if ( rScenario.PlrStart[0].EquipmentEqual(rScenario.PlrStart[1])
    && rScenario.PlrStart[1].EquipmentEqual(rScenario.PlrStart[2])
    && rScenario.PlrStart[2].EquipmentEqual(rScenario.PlrStart[3]) )
    iPlayer=4;
  else
    iPlayer=0;
  SelectPlayer(iPlayer);
  UpdateComplexity();
  }

// 4.07: 0x4090e5
void CEquipmentPage::SaveScenario()
  {
  // The ID lists are edited in place
  C4Scenario &rScenario=m_pApp->m_EditRound;
  for (int iPlr=0; iPlr<C4S_MaxPlayer; iPlr++)
    {
    rScenario.PlrStart[iPlr].Crew.Std=m_iCrew[iPlr];
    rScenario.PlrStart[iPlr].Wealth.Std=m_iWealth[iPlr];
    rScenario.PlrStart[iPlr].PositionX=m_iStartX[iPlr];
    rScenario.PlrStart[iPlr].PositionY=m_iStartY[iPlr];
    }
  }

// 4.07: 0x409124
void CEquipmentPage::UpdateComplexity()
  {
  // Home base and knowledge from Advanced on
  int nShow = (m_pApp->m_iUserMode<1) ? SW_HIDE : SW_SHOW;
  m_stcEquipment.ShowWindow(nShow);
  m_stcProducable.ShowWindow(nShow);
  m_hdrPurchasable.ShowWindow(nShow);
  m_stcResupply.ShowWindow(nShow);
  m_stcPurchasable.ShowWindow(nShow);
  m_lstResupply.ShowWindow(nShow);
  m_lstPurchasable.ShowWindow(nShow);
  m_hdrProducable.ShowWindow(nShow);
  m_hdrEquipment.ShowWindow(nShow);
  m_hdrResupply.ShowWindow(nShow);
  m_lstEquipment.ShowWindow(nShow);
  m_lstProducable.ShowWindow(nShow);
  // Start position in Pro
  nShow = (m_pApp->m_iUserMode<2) ? SW_HIDE : SW_SHOW;
  m_edtStartX.ShowWindow(nShow);
  m_edtStartY.ShowWindow(nShow);
  m_stcStartX.ShowWindow(nShow);
  m_stcStartY.ShowWindow(nShow);
  }
