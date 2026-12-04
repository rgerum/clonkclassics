/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CBarCtrl: the value bars of the "Clonk Properties" dialog */

#include "stdafx.h"
#include "BarCtrl.h"
#include "ClonkApp.h"
#include "FrontendUtil.h"

#include <Standard.h>

// 4.07: 0x4013d2
CBarCtrl::CBarCtrl()
  {
  m_iValue=-1;
  m_iMin=0;
  m_iMax=100;
  m_iBarWidth=0;
  m_fHideBar=false;
  m_clrBar=GetSysColor(COLOR_3DFACE);
  m_clrFocus=GetSysColor(COLOR_HIGHLIGHT);
  }

// 4.07: 0x401448
CBarCtrl::~CBarCtrl()
  {
  }

// 4.07: map 0x456700
BEGIN_MESSAGE_MAP(CBarCtrl, CStatic)
  //{{AFX_MSG_MAP(CBarCtrl)
  ON_WM_PAINT()
  ON_WM_LBUTTONDOWN()
  ON_WM_MOUSEMOVE()
  ON_WM_LBUTTONUP()
  ON_WM_RBUTTONDBLCLK()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x401459
void CBarCtrl::OnPaint()
  {
  CPaintDC dc(this);
  CRect rcClient,rcBar;
  GetClientRect(&rcClient);
  dc.FillSolidRect(&rcClient,0xffffff);
  COLORREF clrBar=m_clrBar;
  if (GetFocus()==this) clrBar=m_clrFocus;
  rcBar.SetRect(1,1,BoundBy(m_iBarWidth+1,6,rcClient.right-1),rcClient.bottom-1);
  if (!m_fHideBar && m_iValue>0)
    {
    dc.FillSolidRect(&rcBar,clrBar);
    ::DrawEdge(dc.m_hDC,&rcBar,EDGE_RAISED,BF_RECT);
    }
  }

// 4.07: 0x40152d
void CBarCtrl::SetValue(int iValue)
  {
  m_iValue=iValue;
  if (m_hWnd)
    {
    CRect rcClient; GetClientRect(&rcClient);
    m_iBarWidth=ScaleValue(m_iValue,m_iMin,m_iMax,0,rcClient.right);
    Invalidate();
    }
  }

// 4.07: 0x401579
void CBarCtrl::PreSubclassWindow()
  {
  if (m_iValue>-1) SetValue(m_iValue);
  CStatic::PreSubclassWindow();
  }

// 4.07: 0x401593
void CBarCtrl::OnLButtonDown(UINT nFlags, CPoint point)
  {
  SetCapture();
  OnMouseMove(nFlags,point);
  }

// 4.07: 0x4015bc
void CBarCtrl::OnMouseMove(UINT nFlags, CPoint point)
  {
  if (nFlags & MK_LBUTTON)
    {
    SetFocus();
    CRect rcClient; GetClientRect(&rcClient);
    m_iBarWidth=BoundBy(point.x,0,rcClient.right);
    m_iValue=ScaleValue(m_iBarWidth,0,rcClient.right,m_iMin,m_iMax);
    Invalidate();
    }
  }

// 4.07: 0x41960b (the map entry points to CValueSlider::OnLButtonUp, identical
// code folded by the linker)
void CBarCtrl::OnLButtonUp(UINT nFlags, CPoint point)
  {
  ReleaseCapture();
  }

// 4.07: 0x401619
void CBarCtrl::OnRButtonDblClk(UINT nFlags, CPoint point)
  {
  // Developer cheat: double the maximum
  if (((CClonkApp*)AfxGetApp())->m_iRegistered>3)
    {
    m_iMax*=2;
    CRect rcClient; GetClientRect(&rcClient);
    m_iBarWidth=ScaleValue(m_iValue,m_iMin,m_iMax,0,rcClient.right);
    Invalidate();
    }
  }
