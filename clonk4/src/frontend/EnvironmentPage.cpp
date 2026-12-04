/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CEnvironmentPage: round options tab "Animals" / "Environment" */

#include "stdafx.h"
#include "EnvironmentPage.h"
#include "ClonkApp.h"
#include "FrontendUtil.h"

#include <C4Def.h>

// 4.07: 0x406dbf
CEnvironmentPage::CEnvironmentPage(CWnd* pParent /*=NULL*/)
  : CDialog(CEnvironmentPage::IDD, pParent)
  {
  //{{AFX_DATA_INIT(CEnvironmentPage)
  //}}AFX_DATA_INIT
  m_pApp=(CClonkApp*)AfxGetApp();
  m_pBackground=&m_pApp->m_dibTab;
  }

// 4.07: 0x406f17
CEnvironmentPage::~CEnvironmentPage()
  {
  }

// 4.07: 0x407030
void CEnvironmentPage::DoDataExchange(CDataExchange* pDX)
  {
  //{{AFX_DATA_MAP(CEnvironmentPage)
  DDX_Control(pDX, IDC_ENV_INEARTHLEVEL, m_sldInEarthLevel);
  DDX_Control(pDX, IDC_ENV_VEGLEVEL, m_sldVegetationLevel);
  DDX_Control(pDX, IDC_ENV_VEGLEVEL_LABEL, m_stcVegetationLevel);
  DDX_Control(pDX, IDC_ENV_INEARTHLEVEL_LABEL, m_stcInEarthLevel);
  DDX_Control(pDX, IDC_ENV_ANIMALS_LABEL, m_stcAnimals);
  DDX_Control(pDX, IDC_ENV_NESTS_LABEL, m_stcNests);
  DDX_Control(pDX, IDC_ENV_VEGETATION_LABEL, m_stcVegetation);
  DDX_Control(pDX, IDC_ENV_INEARTH_LABEL, m_stcInEarth);
  DDX_Control(pDX, IDC_ENV_ANIMALS_HEADER, m_hdrAnimals);
  DDX_Control(pDX, IDC_ENV_ANIMALS, m_lstAnimals);
  DDX_Control(pDX, IDC_ENV_NESTS_HEADER, m_hdrNests);
  DDX_Control(pDX, IDC_ENV_NESTS, m_lstNests);
  DDX_Control(pDX, IDC_ENV_VEGETATION_HEADER, m_hdrVegetation);
  DDX_Control(pDX, IDC_ENV_VEGETATION, m_lstVegetation);
  DDX_Control(pDX, IDC_ENV_INEARTH_HEADER, m_hdrInEarth);
  DDX_Control(pDX, IDC_ENV_INEARTH, m_lstInEarth);
  //}}AFX_DATA_MAP
  }

// 4.07: map 0x456c48
BEGIN_MESSAGE_MAP(CEnvironmentPage, CDialog)
  //{{AFX_MSG_MAP(CEnvironmentPage)
  ON_WM_ERASEBKGND()
  ON_WM_CONTEXTMENU()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x407160
BOOL CEnvironmentPage::OnInitDialog()
  {
  CDialog::OnInitDialog();
  // Fonts
  m_stcAnimals.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcNests.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcVegetation.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcInEarth.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcVegetationLevel.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcInEarthLevel.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_lstAnimals.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_lstNests.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_lstVegetation.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_lstInEarth.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  // List item sizes
  m_lstAnimals.SendMessage(LB_SETITEMHEIGHT,0,(WORD)m_lstAnimals.m_iItemHeight);
  m_lstAnimals.SendMessage(LB_SETCOLUMNWIDTH,32,0);
  m_lstNests.SendMessage(LB_SETITEMHEIGHT,0,(WORD)m_lstNests.m_iItemHeight);
  m_lstNests.SendMessage(LB_SETCOLUMNWIDTH,32,0);
  m_lstVegetation.SendMessage(LB_SETITEMHEIGHT,0,(WORD)m_lstVegetation.m_iItemHeight);
  m_lstVegetation.SendMessage(LB_SETCOLUMNWIDTH,32,0);
  m_lstInEarth.SendMessage(LB_SETITEMHEIGHT,0,(WORD)m_lstInEarth.m_iItemHeight);
  m_lstInEarth.SendMessage(LB_SETCOLUMNWIDTH,32,0);
  // Categories and captions for the selection dialog
  m_lstAnimals.m_dwCategory=C4D_SelectAnimal;
  m_lstAnimals.m_strCaption=LoadResString(IDS_IDLIST_ANIMALS);
  m_lstNests.m_dwCategory=C4D_SelectNest;
  m_lstNests.m_strCaption=LoadResString(IDS_IDLIST_NESTS);
  m_lstVegetation.m_dwCategory=C4D_SelectVegetation;
  m_lstVegetation.m_strCaption=LoadResString(IDS_IDLIST_VEGETATION);
  m_lstInEarth.m_dwCategory=C4D_SelectInEarth;
  m_lstInEarth.m_strCaption=LoadResString(IDS_IDLIST_INEARTH);
  // Headers
  m_hdrAnimals.m_pListBox=&m_lstAnimals;
  m_hdrNests.m_pListBox=&m_lstNests;
  m_hdrVegetation.m_pListBox=&m_lstVegetation;
  m_hdrInEarth.m_pListBox=&m_lstInEarth;
  return TRUE;
  }

// 4.07: 0x40c2cc (the empty function shared by the pages)
void CEnvironmentPage::OnOK()
  {
  }

// 4.07: 0x40c2cc
void CEnvironmentPage::OnCancel()
  {
  }

// 4.07: 0x407462
BOOL CEnvironmentPage::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x407478
void CEnvironmentPage::OnContextMenu(CWnd* pWnd, CPoint point)
  {
  CIDListBox *pList=(CIDListBox*)pWnd;
  if ( (pList==&m_lstAnimals) || (pList==&m_lstNests)
    || (pList==&m_lstVegetation) || (pList==&m_lstInEarth) )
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

// 4.07: 0x407699
void CEnvironmentPage::LoadScenario()
  {
  C4Scenario &rScenario=m_pApp->m_EditRound;
  // ID lists
  m_lstAnimals.m_pIDList=&rScenario.Animals.FreeLife;
  rScenario.Animals.FreeLife.ConsolidateValids(m_pApp->m_Defs);
  m_lstAnimals.Refresh();
  m_lstNests.m_pIDList=&rScenario.Animals.EarthNest;
  rScenario.Animals.EarthNest.ConsolidateValids(m_pApp->m_Defs);
  m_lstNests.Refresh();
  m_lstVegetation.m_pIDList=&rScenario.Landscape.Vegetation;
  rScenario.Landscape.Vegetation.ConsolidateValids(m_pApp->m_Defs);
  m_lstVegetation.Refresh();
  m_lstInEarth.m_pIDList=&rScenario.Landscape.InEarth;
  rScenario.Landscape.InEarth.ConsolidateValids(m_pApp->m_Defs);
  m_lstInEarth.Refresh();
  // Levels
  m_sldVegetationLevel.m_iMin=rScenario.Landscape.VegLevel.Min;
  m_sldVegetationLevel.m_iMax=rScenario.Landscape.VegLevel.Max;
  m_sldInEarthLevel.m_iMin=rScenario.Landscape.InEarthLevel.Min;
  m_sldInEarthLevel.m_iMax=rScenario.Landscape.InEarthLevel.Max;
  m_sldVegetationLevel.SetStd(rScenario.Landscape.VegLevel.Std);
  m_sldVegetationLevel.SetRnd(rScenario.Landscape.VegLevel.Rnd);
  m_sldInEarthLevel.SetStd(rScenario.Landscape.InEarthLevel.Std);
  m_sldInEarthLevel.SetRnd(rScenario.Landscape.InEarthLevel.Rnd);
  UpdateComplexity();
  }

// 4.07: 0x4077b3
void CEnvironmentPage::SaveScenario()
  {
  C4Scenario &rScenario=m_pApp->m_EditRound;
  // 4.07: the lists point into the scenario, so these copies change nothing
  rScenario.Animals.FreeLife=*m_lstAnimals.m_pIDList;
  rScenario.Animals.EarthNest=*m_lstNests.m_pIDList;
  rScenario.Landscape.Vegetation=*m_lstVegetation.m_pIDList;
  rScenario.Landscape.InEarth=*m_lstInEarth.m_pIDList;
  rScenario.Landscape.VegLevel.Std=m_sldVegetationLevel.GetStd();
  rScenario.Landscape.VegLevel.Rnd=m_sldVegetationLevel.GetRnd();
  rScenario.Landscape.InEarthLevel.Std=m_sldInEarthLevel.GetStd();
  rScenario.Landscape.InEarthLevel.Rnd=m_sldInEarthLevel.GetRnd();
  }

// 4.07: 0x40784a
void CEnvironmentPage::UpdateComplexity()
  {
  // Nests from Advanced on
  int nShow = (m_pApp->m_iUserMode<1) ? SW_HIDE : SW_SHOW;
  m_stcNests.ShowWindow(nShow);
  m_lstNests.ShowWindow(nShow);
  m_hdrNests.ShowWindow(nShow);
  // Vegetation and objects in earth in Pro
  nShow = (m_pApp->m_iUserMode<2) ? SW_HIDE : SW_SHOW;
  m_stcVegetation.ShowWindow(nShow);
  m_stcVegetationLevel.ShowWindow(nShow);
  m_lstVegetation.ShowWindow(nShow);
  m_hdrVegetation.ShowWindow(nShow);
  m_sldVegetationLevel.ShowWindow(nShow);
  m_stcInEarth.ShowWindow(nShow);
  m_stcInEarthLevel.ShowWindow(nShow);
  m_lstInEarth.ShowWindow(nShow);
  m_hdrInEarth.ShowWindow(nShow);
  m_sldInEarthLevel.ShowWindow(nShow);
  }
