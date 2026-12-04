/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The skinned controls: CBitmapButtonEx (owner-drawn push button with the
   button texture and the click sound), CTransparentButton and
   CTransparentStatic (transparent background), CMainTabCtrl (owner-drawn
   tab control of the main dialog). */

#include "stdafx.h"
#include "SkinControls.h"
#include "ClonkApp.h"
#include "Dib.h"
#include "Sound.h"

//--------------------------------- CBitmapButtonEx -------------------------------

// 4.07: 0x41c01a
CBitmapButtonEx::CBitmapButtonEx()
  {
  m_pDib=&((CClonkApp*)AfxGetApp())->m_dibButton;
  // The first button loads the click sound
  if (!g_ClickSound.m_szName)
    g_ClickSound.Load(0x9d,NULL);
  }

// 4.07: 0x41c092
CBitmapButtonEx::~CBitmapButtonEx()
  {
  }

// 4.07: 0x459d20 (base CButton). ON_WM_DRAWITEM_REFLECT compiles to the
// vcall thunk 0x41c247, which calls the virtual DrawItem.
BEGIN_MESSAGE_MAP(CBitmapButtonEx, CButton)
  //{{AFX_MSG_MAP(CBitmapButtonEx)
  ON_WM_DRAWITEM_REFLECT()
  ON_WM_LBUTTONDOWN()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x41c0a3
void CBitmapButtonEx::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
  {
  CDC *pDC=CDC::FromHandle(lpDrawItemStruct->hDC);
  pDC->SetBkMode(TRANSPARENT);
  CRect rect; CopyRect(&rect,&lpDrawItemStruct->rcItem);
  // Text shadow and pressed text positions
  CRect rectShadow=rect; OffsetRect(&rectShadow,1,1);
  CRect rectPushed=rect; OffsetRect(&rectPushed,2,2);
  CString strText; GetWindowText(strText);
  COLORREF clrText=0x000000;
  if (lpDrawItemStruct->itemState & ODS_DISABLED) clrText=0x888888;
  // Skin: the top-left part of the button texture, unscaled
  m_pDib->Draw(pDC->GetSafeHdc(),0,0,0,0,false);
  if (!(lpDrawItemStruct->itemState & ODS_SELECTED))
    {
    ::DrawEdge(pDC->m_hDC,&rect,EDGE_RAISED,BF_RECT);
    pDC->SetTextColor(0xffffff);
    pDC->DrawText(strText,strText.GetLength(),&rectShadow,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    pDC->SetTextColor(clrText);
    pDC->DrawText(strText,strText.GetLength(),&rect,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    }
  else
    {
    // Pressed: sunken, the text one pixel lower
    ::DrawEdge(pDC->m_hDC,&rect,EDGE_SUNKEN,BF_RECT);
    pDC->SetTextColor(0xffffff);
    pDC->DrawText(strText,strText.GetLength(),&rectPushed,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    pDC->SetTextColor(clrText);
    pDC->DrawText(strText,strText.GetLength(),&rectShadow,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    }
  // Focus
  if (lpDrawItemStruct->itemState & ODS_FOCUS)
    {
    CRect rectFocus=rect;
    InflateRect(&rectFocus,-3,-3);
    ::DrawFocusRect(pDC->m_hDC,&rectFocus);
    }
  }

// 4.07: 0x41c22f
void CBitmapButtonEx::OnLButtonDown(UINT nFlags, CPoint point)
  {
  g_ClickSound.Play();
  Default();
  }

//-------------------------------- CTransparentButton -----------------------------

// 4.07: 0x41c24f
CTransparentButton::CTransparentButton()
  {
  }

// 4.07: 0x41c27d
CTransparentButton::~CTransparentButton()
  {
  }

// 4.07: 0x459e38 (base CButton)
BEGIN_MESSAGE_MAP(CTransparentButton, CButton)
  //{{AFX_MSG_MAP(CTransparentButton)
  ON_WM_CTLCOLOR_REFLECT()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x41c28e (COMDAT-folded with CTransparentStatic::CtlColor)
HBRUSH CTransparentButton::CtlColor(CDC *pDC, UINT nCtlColor)
  {
  pDC->SetBkMode(TRANSPARENT);
  return (HBRUSH)GetStockObject(NULL_BRUSH);
  }

//-------------------------------- CTransparentStatic -----------------------------

// 4.07: 0x41c2a4
CTransparentStatic::CTransparentStatic()
  {
  }

// 4.07: 0x41c2d2
CTransparentStatic::~CTransparentStatic()
  {
  }

// 4.07: 0x459f38 (base CStatic)
BEGIN_MESSAGE_MAP(CTransparentStatic, CStatic)
  //{{AFX_MSG_MAP(CTransparentStatic)
  ON_WM_CTLCOLOR_REFLECT()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x41c28e (COMDAT-folded with CTransparentButton::CtlColor)
HBRUSH CTransparentStatic::CtlColor(CDC *pDC, UINT nCtlColor)
  {
  pDC->SetBkMode(TRANSPARENT);
  return (HBRUSH)GetStockObject(NULL_BRUSH);
  }

//----------------------------------- CMainTabCtrl --------------------------------

// 4.07: 0x41c2e3
CMainTabCtrl::CMainTabCtrl()
  {
  m_pDib=&((CClonkApp*)AfxGetApp())->m_dibTab;
  }

// 4.07: 0x41c33b
CMainTabCtrl::~CMainTabCtrl()
  {
  }

// 4.07: 0x45a030 (base CTabCtrl)
BEGIN_MESSAGE_MAP(CMainTabCtrl, CTabCtrl)
  //{{AFX_MSG_MAP(CMainTabCtrl)
  ON_WM_DRAWITEM_REFLECT()
  ON_WM_ERASEBKGND()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x41c34c (folded with CMapPreview::OnEraseBkgnd)
BOOL CMainTabCtrl::OnEraseBkgnd(CDC *pDC)
  {
  return TRUE;
  }

// 4.07: 0x41c352
void CMainTabCtrl::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
  {
  CDC *pDC=CDC::FromHandle(lpDrawItemStruct->hDC);
  pDC->SetBkMode(TRANSPARENT);
  CRect rect; CopyRect(&rect,&lpDrawItemStruct->rcItem);
  CRect rectShadow=rect; OffsetRect(&rectShadow,1,1); // 4.07: computed, never used
  // The unselected tabs reach 2 px further down with newer comctl32s
  if ((((CClonkApp*)AfxGetApp())->m_iComCtlVersion>400) && !(lpDrawItemStruct->itemState & ODS_SELECTED))
    rect.bottom+=2;
  // Tab text
  char szText[100+1];
  TC_ITEM tci;
  tci.mask=TCIF_TEXT;
  tci.pszText=szText;
  tci.cchTextMax=100;
  ::SendMessage(m_hWnd,TCM_GETITEM,lpDrawItemStruct->itemID,(LPARAM)&tci);
  CSize size;
  { CString strText(szText); size=pDC->GetTextExtent(strText,strText.GetLength()); }
  size.cx/=2; size.cy/=2;
  int iX=(rect.left+rect.right)/2-size.cx;
  int iY=(rect.top+rect.bottom)/2-size.cy;
  if (!(lpDrawItemStruct->itemState & ODS_SELECTED))
    { if (((CClonkApp*)AfxGetApp())->m_iComCtlVersion>400) iY++; }
  else
    iY--;
  COLORREF clrText=0x000000;
  if (lpDrawItemStruct->itemState & ODS_DISABLED) clrText=0x888888;
  // Skin
  m_pDib->Draw(lpDrawItemStruct->hDC,rect.left,rect.top,rect.Width(),rect.Height(),false);
  // Text with a white shadow
  pDC->SetTextColor(0xffffff);
  { CString strText(szText); pDC->TextOut(iX+1,iY+1,strText,strText.GetLength()); }
  pDC->SetTextColor(clrText);
  { CString strText(szText); pDC->TextOut(iX,iY,strText,strText.GetLength()); }
  }
