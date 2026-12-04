/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CUnitSelectDlg: dialog 153 "Objects", picks object definitions for an ID list */

#include "stdafx.h"
#include "UnitSelectDlg.h"
#include "ClonkApp.h"
#include "FrontendUtil.h"

#include <C4Def.h>

// 4.07: 0x472b1c, the sort direction of CompareItems (1 or -1)
static int g_iSortDirection;

// 4.07: 0x41a120
CUnitSelectDlg::CUnitSelectDlg(CWnd* pParent /*=NULL*/)
  : CDialog(CUnitSelectDlg::IDD, pParent)
  {
  m_pApp=(CClonkApp*)AfxGetApp();
  m_dwCategory=(DWORD)-1;
  m_IDList.Default();
  m_pBackground=&m_pApp->m_dibBackground;
  m_iSortColumn=m_pApp->GetProfileInt("UnitSelectDlg","SortColumn",0);
  g_iSortDirection=1;
  m_iViewMode=m_pApp->GetProfileInt("UnitSelectDlg","ViewMode",0);
  }

// 4.07: 0x41a254
CUnitSelectDlg::~CUnitSelectDlg()
  {
  m_pApp->WriteProfileInt("UnitSelectDlg","SortColumn",m_iSortColumn);
  m_pApp->WriteProfileInt("UnitSelectDlg","ViewMode",m_iViewMode);
  }

// 4.07: 0x41a329
void CUnitSelectDlg::DoDataExchange(CDataExchange* pDX)
  {
  //{{AFX_DATA_MAP(CUnitSelectDlg)
  DDX_Control(pDX, IDC_UNITS_ICONS, m_btnIcons);
  DDX_Control(pDX, IDC_UNITS_DETAILS, m_btnDetails);
  DDX_Control(pDX, IDC_UNITS_VIEW_LABEL, m_stcView);
  DDX_Control(pDX, IDC_UNITS_LIST, m_ctlList);
  DDX_Control(pDX, IDOK, m_btnOK);
  DDX_Control(pDX, IDCANCEL, m_btnCancel);
  DDX_Radio(pDX, IDC_UNITS_ICONS, m_iViewMode);
  //}}AFX_DATA_MAP
  }

// 4.07: map 0x459ba8
BEGIN_MESSAGE_MAP(CUnitSelectDlg, CDialog)
  //{{AFX_MSG_MAP(CUnitSelectDlg)
  ON_WM_ERASEBKGND()
  ON_NOTIFY(NM_DBLCLK, IDC_UNITS_LIST, OnListDblClk)
  ON_NOTIFY(LVN_COLUMNCLICK, IDC_UNITS_LIST, OnListColumnClick)
  ON_BN_CLICKED(IDC_UNITS_ICONS, OnViewMode)
  ON_BN_CLICKED(IDC_UNITS_DETAILS, OnViewMode)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x41a3b3
BOOL CUnitSelectDlg::OnInitDialog()
  {
  CDialog::OnInitDialog();
  // Fonts
  m_btnOK.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnCancel.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcView.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnIcons.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnDetails.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_ctlList.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_ctlList.SendMessage(LVM_SETEXTENDEDLISTVIEWSTYLE,0,LVS_EX_HEADERDRAGDROP);
  // Caption
  CString strTitle;
  GetWindowText(strTitle);
  strTitle+=": "+m_strCaption;
  SetWindowText(strTitle);
  // Image lists
  m_ctlList.SetImageList(&m_pApp->m_Defs.m_imlPictures,LVSIL_NORMAL);
  m_ctlList.SetImageList(&m_pApp->m_Defs.m_imlPictures,LVSIL_SMALL);
  // Columns
  m_ctlList.InsertColumn(0,LoadResString(IDS_COLUMN_NAME),LVCFMT_LEFT,-1,-1);
  m_ctlList.InsertColumn(1,LoadResString(IDS_COLUMN_VALUE),LVCFMT_LEFT,-1,-1);
  m_ctlList.InsertColumn(2,LoadResString(IDS_COLUMN_DESCRIPTION),LVCFMT_LEFT,-1,-1);
  // One item per definition of the category
  C4Def *pDef;
  for (int cnt=0; (pDef=m_pApp->m_Defs.GetDef(cnt,m_dwCategory)); cnt++)
    {
    LV_ITEM lvItem;
    memset(&lvItem,0,sizeof(lvItem));
    lvItem.iItem=cnt;
    lvItem.mask=LVIF_TEXT|LVIF_IMAGE|LVIF_PARAM;
    lvItem.cchTextMax=0x1f;
    lvItem.pszText=pDef->Name;
    lvItem.iImage=m_pApp->m_Defs.GetIndex(pDef->id);
    lvItem.lParam=pDef->id;
    int iItem=(int)m_ctlList.SendMessage(LVM_INSERTITEM,0,(LPARAM)&lvItem);
    CString strValue;
    strValue.Format("%i",pDef->Value);
    m_ctlList.SetItem(iItem,1,LVIF_TEXT,strValue,0,0,0,0);
    m_ctlList.SetItem(iItem,2,LVIF_TEXT,pDef->Desc,0,0,0,0);
    }
  UpdateViewMode();
  return TRUE;
  }

// 4.07: 0x41a6fe
BOOL CUnitSelectDlg::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x41a714
void CUnitSelectDlg::OnOK()
  {
  int iItem=-1;
  while ((iItem=(int)m_ctlList.SendMessage(LVM_GETNEXTITEM,iItem,LVNI_SELECTED))!=-1)
    m_IDList.IncreaseIDCount((C4ID)m_ctlList.GetItemData(iItem),TRUE);
  CDialog::OnOK();
  }

// 4.07: 0x41a759
void CUnitSelectDlg::OnListDblClk(NMHDR* pNMHDR, LRESULT* pResult)
  {
  if ((int)m_ctlList.SendMessage(LVM_GETNEXTITEM,(WPARAM)-1,LVNI_SELECTED)>=0)
    OnOK();
  *pResult=0;
  }

// 4.07: 0x41a78b
void CUnitSelectDlg::OnViewMode()
  {
  m_iViewMode=GetCheckedRadioButton(IDC_UNITS_ICONS,IDC_UNITS_DETAILS)-IDC_UNITS_ICONS;
  UpdateViewMode();
  }

// 4.07: 0x41a7b1
void CUnitSelectDlg::UpdateViewMode()
  {
  m_ctlList.SendMessage(WM_SETREDRAW,FALSE,0);
  DWORD dwStyle=::GetWindowLong(m_ctlList.GetSafeHwnd(),GWL_STYLE);
  switch (m_iViewMode)
    {
    case 0: ::SetWindowLong(m_ctlList.GetSafeHwnd(),GWL_STYLE,dwStyle & ~LVS_TYPEMASK); break; // LVS_ICON
    case 1: ::SetWindowLong(m_ctlList.GetSafeHwnd(),GWL_STYLE,(dwStyle & ~LVS_SMALLICON) | LVS_REPORT); break;
    }
  m_ctlList.SendMessage(LVM_SORTITEMS,m_iSortColumn,(LPARAM)&CompareItems);
  m_ctlList.SendMessage(LVM_ARRANGE,LVA_DEFAULT,0);
  if (m_iViewMode==1)
    {
    // Narrow columns: fit the contents; else also fit the header
    LPARAM lWidth=(WORD)(m_pApp->m_bNarrowColumns ? LVSCW_AUTOSIZE : LVSCW_AUTOSIZE_USEHEADER);
    m_ctlList.SendMessage(LVM_SETCOLUMNWIDTH,0,lWidth);
    m_ctlList.SendMessage(LVM_SETCOLUMNWIDTH,1,lWidth);
    m_ctlList.SendMessage(LVM_SETCOLUMNWIDTH,2,lWidth);
    }
  m_ctlList.SendMessage(WM_SETREDRAW,TRUE,0);
  ::InvalidateRect(m_ctlList.m_hWnd,NULL,TRUE);
  }

// 4.07: 0x41a8ad
void CUnitSelectDlg::OnListColumnClick(NMHDR* pNMHDR, LRESULT* pResult)
  {
  NM_LISTVIEW* pNMListView = (NM_LISTVIEW*)pNMHDR;
  g_iSortDirection=-g_iSortDirection;
  m_iSortColumn=pNMListView->iSubItem;
  m_ctlList.SendMessage(LVM_SORTITEMS,m_iSortColumn,(LPARAM)&CompareItems);
  *pResult=0;
  }

// 4.07: 0x41a8e7
int CALLBACK CUnitSelectDlg::CompareItems(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort)
  {
  CClonkApp *pApp=(CClonkApp*)AfxGetApp();
  C4Def *pDef1=pApp->m_Defs.ID2Def((C4ID)lParam1);
  C4Def *pDef2=pApp->m_Defs.ID2Def((C4ID)lParam2);
  switch (lParamSort)
    {
    case 0: // Name
      return lstrcmp(pDef1->Name,pDef2->Name)*g_iSortDirection;
    case 1: // Value, descending
      if (pDef2->Value<pDef1->Value) return -g_iSortDirection;
      return (pDef1->Value!=pDef2->Value) ? g_iSortDirection : 0;
    }
  return 0;
  }
