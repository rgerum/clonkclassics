/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CIconComboBox: an owner-draw combo box of image list pictures */

#include "stdafx.h"
#include "IconComboBox.h"
#include "FrontendUtil.h"

// 4.07: 0x40cc84
CIconComboBox::CIconComboBox()
  {
  m_iItemHeight=0x10;
  }

// 4.07: 0x40cce4
CIconComboBox::~CIconComboBox()
  {
  }

// 4.07: map 0x457740 (empty)
BEGIN_MESSAGE_MAP(CIconComboBox, CComboBox)
  //{{AFX_MSG_MAP(CIconComboBox)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x40cd21
void CIconComboBox::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
  {
  if (!m_ImageList.m_hImageList) return;
  CDC *pDC=CDC::FromHandle(lpDrawItemStruct->hDC);
  UINT fStyle=(lpDrawItemStruct->itemState & ODS_SELECTED) ? ILD_FOCUS : ILD_TRANSPARENT;
  ImageList_Draw(m_ImageList.m_hImageList,lpDrawItemStruct->itemID,pDC->GetSafeHdc(),
                 lpDrawItemStruct->rcItem.left,lpDrawItemStruct->rcItem.top,fStyle);
  }

// 4.07: 0x40cd6c
void CIconComboBox::MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
  {
  lpMeasureItemStruct->itemHeight=m_iItemHeight;
  }

// 4.07: 0x40cd79
void CIconComboBox::Init(UINT nIDBitmap, int cy, int cx, int nBpp, bool bNoItems, int nSel)
  {
  m_iItemHeight=cx;
  if (nBpp==4)
    m_ImageList.Create(MAKEINTRESOURCE(nIDBitmap),cx,0,RGB(255,0,255));
  else if (nBpp>7)
    LoadImageListResource(nIDBitmap,&m_ImageList,cy,cx);
  SendMessage(CB_SETITEMHEIGHT,(WPARAM)-1,(WORD)m_iItemHeight);
  SendMessage(CB_SETITEMHEIGHT,0,(WORD)m_iItemHeight);
  if (!bNoItems)
    {
    CString strItem;
    for (int cnt=0; cnt<ImageList_GetImageCount(m_ImageList.m_hImageList); cnt++)
      {
      strItem.Format("%i",cnt);
      SendMessage(CB_ADDSTRING,0,(LPARAM)(LPCTSTR)strItem);
      }
    }
  if (nSel!=-2)
    SendMessage(CB_SETCURSEL,nSel,0);
  }
