/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CIDListBox and CIDListHeader: the ID list editor of the round option pages */

#include "stdafx.h"
#include "IDListBox.h"
#include "ClonkApp.h"
#include "UnitSelectDlg.h"
#include "FrontendUtil.h"

#include <Standard.h>
#include <C4IDList.h>
#include <C4Def.h>

//-------------------------------------- CIDListBox ---------------------------------------

// 4.07: 0x419913
CIDListBox::CIDListBox()
  {
  m_pIDList=NULL; // 4.07?: not set by the constructor; the pages bind it in LoadScenario
  m_dwCategory=(DWORD)-1;
  m_fCounts=true;
  m_iMinCount=1;
  m_iItemHeight=0x30;
  }

// 4.07: 0x419982
CIDListBox::~CIDListBox()
  {
  }

// 4.07: map 0x459980
BEGIN_MESSAGE_MAP(CIDListBox, CListBox)
  //{{AFX_MSG_MAP(CIDListBox)
  ON_WM_KEYDOWN()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x4199bf
void CIDListBox::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
  {
  CDC *pDC=CDC::FromHandle(lpDrawItemStruct->hDC);
  CRect rcItem; ::CopyRect(&rcItem,&lpDrawItemStruct->rcItem);
  CString strCount;
  // 4.07: the count is formatted even for itemID -1 (itemData is then 0)
  strCount.Format("%ix",m_pIDList->GetCount((int)lpDrawItemStruct->itemData));
  SIZE szText;
  ::GetTextExtentPoint32(pDC->m_hAttribDC,strCount,strCount.GetLength(),&szText);
  int iTextX=(rcItem.right-rcItem.left)/2-szText.cx/2+rcItem.left;
  int iTextY=rcItem.bottom-szText.cy;
  pDC->SetBkMode(TRANSPARENT);
  CPoint ptIcon;
  if (!(lpDrawItemStruct->itemState & ODS_SELECTED))
    {
    if (lpDrawItemStruct->itemID==(UINT)-1)
      {
      pDC->FillSolidRect(&lpDrawItemStruct->rcItem,0xffffff);
      goto focus;
      }
    pDC->FillSolidRect(&lpDrawItemStruct->rcItem,0xffffff);
    ptIcon.x=rcItem.left; ptIcon.y=rcItem.top;
    int iImage=((CClonkApp*)AfxGetApp())->m_Defs.GetIndex(m_pIDList->GetID((int)lpDrawItemStruct->itemData));
    ImageList_Draw(((CClonkApp*)AfxGetApp())->m_Defs.m_imlPictures.m_hImageList,iImage,pDC->GetSafeHdc(),ptIcon.x,ptIcon.y,ILD_TRANSPARENT);
    pDC->SetTextColor(0);
    }
  else
    {
    if (!(lpDrawItemStruct->itemState & ODS_FOCUS))
      {
      pDC->FillSolidRect(&lpDrawItemStruct->rcItem,GetSysColor(COLOR_3DFACE));
      pDC->SetTextColor(0);
      }
    else
      {
      pDC->FillSolidRect(&lpDrawItemStruct->rcItem,GetSysColor(COLOR_HIGHLIGHT));
      pDC->SetTextColor(0xffffff);
      }
    ptIcon.x=rcItem.left; ptIcon.y=rcItem.top;
    int iImage=((CClonkApp*)AfxGetApp())->m_Defs.GetIndex(m_pIDList->GetID((int)lpDrawItemStruct->itemData));
    ImageList_Draw(((CClonkApp*)AfxGetApp())->m_Defs.m_imlPictures.m_hImageList,iImage,pDC->GetSafeHdc(),ptIcon.x,ptIcon.y,ILD_TRANSPARENT);
    }
  if (m_fCounts)
    pDC->TextOut(iTextX,iTextY,strCount,strCount.GetLength());
  // 4.07 bug: a selected empty item (itemID -1) is drawn and then wiped white
  if (lpDrawItemStruct->itemID==(UINT)-1)
    pDC->FillSolidRect(&lpDrawItemStruct->rcItem,0xffffff);
  focus:
  if (lpDrawItemStruct->itemState & ODS_FOCUS)
    ::DrawFocusRect(pDC->m_hDC,&rcItem);
  }

// 4.07: 0x419bd8
void CIDListBox::PreSubclassWindow()
  {
  // Height is one item plus the border
  CRect rcWnd;
  GetWindowRect(&rcWnd);
  rcWnd.bottom=rcWnd.top+m_iItemHeight+4;
  GetParent()->ScreenToClient(&rcWnd);
  MoveWindow(rcWnd.left,rcWnd.top,rcWnd.right-rcWnd.left,rcWnd.bottom-rcWnd.top,TRUE);
  // 4.07: no CListBox::PreSubclassWindow call
  }

// 4.07: 0x419c48
void CIDListBox::Refresh()
  {
  SendMessage(LB_RESETCONTENT,0,0);
  for (int cnt=0; cnt<C4IDListSize; cnt++)
    if (m_pIDList->GetID(cnt))
      {
      int iItem=(int)SendMessage(LB_ADDSTRING,0,(LPARAM)"");
      SendMessage(LB_SETITEMDATA,iItem,cnt);
      }
  }

// 4.07: 0x419c99
void CIDListBox::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
  {
  // 4.07: the list box index is used as the C4IDList index (Refresh skips
  // empty entries, so this holds only for a consolidated list)
  int iSel=(int)SendMessage(LB_GETCURSEL,0,0);
  CRect rcItem;
  SendMessage(LB_GETITEMRECT,iSel,(LPARAM)&rcItem);
  int iMaxCount=10;
  C4Def *pDef=((CClonkApp*)AfxGetApp())->m_Defs.ID2Def(m_pIDList->GetID(iSel));
  if (pDef) iMaxCount=pDef->MaxUserSelect;
  int iCount;
  switch (nChar)
    {
    case VK_DELETE:
      m_pIDList->SetCount(iSel,0);
      m_pIDList->DecreaseIDCount(m_pIDList->GetID(iSel),TRUE);
      Refresh();
      break;
    case VK_ADD:
      iCount=m_pIDList->GetCount(iSel);
      if (iCount+1<=iMaxCount) iCount++;
      if (!m_fCounts) iCount=0; // 4.07?: a list without counts gets count 0
      m_pIDList->SetCount(iSel,iCount);
      InvalidateRect(&rcItem);
      break;
    case VK_SUBTRACT:
      iCount=m_pIDList->GetCount(iSel)-1;
      m_pIDList->SetCount(iSel,Max(iCount,0));
      InvalidateRect(&rcItem);
      if (iCount<m_iMinCount)
        {
        m_pIDList->DecreaseIDCount(m_pIDList->GetID(iSel),TRUE);
        Refresh();
        }
      break;
    case VK_INSERT:
      {
      CUnitSelectDlg dlg;
      dlg.m_dwCategory=m_dwCategory;
      dlg.m_strCaption=m_strCaption;
      if (dlg.DoModal()==IDOK)
        {
        m_pIDList->Add(dlg.m_IDList);
        // Counts bounded by the definitions' MaxUserSelect
        for (int cnt=0; cnt<C4IDListSize; cnt++)
          if ((pDef=((CClonkApp*)AfxGetApp())->m_Defs.ID2Def(m_pIDList->id[cnt])))
            m_pIDList->Count[cnt]=Min(m_pIDList->Count[cnt],pDef->MaxUserSelect);
        m_pIDList->SortByCategory(((CClonkApp*)AfxGetApp())->m_Defs);
        Refresh();
        }
      }
      break;
    case VK_LEFT: case VK_UP:
      {
      int iNewSel;
      if ((int)SendMessage(LB_GETCURSEL,0,0)-1<1) iNewSel=0;
      else iNewSel=(int)SendMessage(LB_GETCURSEL,0,0)-1;
      SendMessage(LB_SETCURSEL,iNewSel,0);
      }
      break;
    case VK_RIGHT: case VK_DOWN:
      {
      int iNewSel;
      int iCurSel=(int)SendMessage(LB_GETCURSEL,0,0);
      if ((int)SendMessage(LB_GETCOUNT,0,0)-1<=iCurSel+1) iNewSel=(int)SendMessage(LB_GETCOUNT,0,0)-1;
      else iNewSel=(int)SendMessage(LB_GETCURSEL,0,0)+1;
      SendMessage(LB_SETCURSEL,iNewSel,0);
      }
      break;
    }
  // Every key is reported as a change
  GetParent()->SendMessage(WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(),VSN_CHANGE),(LPARAM)m_hWnd);
  }

//------------------------------------- CIDListHeader -------------------------------------

// 4.07: 0x472b08 (CRT initializer 0x419f4e: construct 0x419f58, atexit 0x419f62,
// destructor 0x419f6e)
CDib g_dibIDListButtons;

// 4.07: 0x419f89
CIDListHeader::CIDListHeader()
  {
  m_pListBox=NULL; // 4.07?: not set by the constructor
  m_iHeight=0x34;
  m_iWidth=0x17;
  if (!g_dibIDListButtons.m_pBMI)
    g_dibIDListButtons.LoadResource(IDB_IDLISTHEADER);
  }

// 4.07: 0x419fff
CIDListHeader::~CIDListHeader()
  {
  }

// 4.07: map 0x459a90
BEGIN_MESSAGE_MAP(CIDListHeader, CStatic)
  //{{AFX_MSG_MAP(CIDListHeader)
  ON_WM_PAINT()
  ON_WM_LBUTTONDOWN()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x41a010
void CIDListHeader::OnPaint()
  {
  CPaintDC dc(this);
  g_dibIDListButtons.Draw(dc.GetSafeHdc(),0,0,0,0,false);
  }

// 4.07: 0x41a05d
void CIDListHeader::OnLButtonDown(UINT nFlags, CPoint point)
  {
  // Upper third: +, middle third: -, lower third: add objects
  if (point.y<m_iHeight*0.33333334f)
    m_pListBox->OnKeyDown(VK_ADD,0,0);
  else if (point.y<m_iHeight*0.66666669f)
    m_pListBox->OnKeyDown(VK_SUBTRACT,0,0);
  else
    m_pListBox->OnKeyDown(VK_INSERT,0,0);
  }

// 4.07: 0x41a0ab
void CIDListHeader::PreSubclassWindow()
  {
  CRect rcWnd;
  GetWindowRect(&rcWnd);
  rcWnd.bottom=rcWnd.top+m_iHeight;
  rcWnd.right=rcWnd.left+m_iWidth;
  GetParent()->ScreenToClient(&rcWnd);
  MoveWindow(rcWnd.left,rcWnd.top,rcWnd.right-rcWnd.left,rcWnd.bottom-rcWnd.top,TRUE);
  // 4.07: no CStatic::PreSubclassWindow call
  }
