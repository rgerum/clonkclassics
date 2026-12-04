/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CValueSlider: the owner-drawn slider of the round option pages */

#include "stdafx.h"
#include "ValueSlider.h"
#include "ClonkApp.h"
#include "FrontendUtil.h"

#include <Standard.h>

// 4.07: 0x41915f
CValueSlider::CValueSlider()
  {
  m_iKnobHalfWidth=5;
  m_iKnobPos=5;
  m_iRndWidth=0;
  m_iMin=0; m_iMax=100;
  m_iRndMin=0; m_iRndMax=100;
  m_fRandom=true;
  m_clrKnob=GetSysColor(COLOR_3DFACE);
  m_clrFocus=GetSysColor(COLOR_HIGHLIGHT);
  }

// 4.07: 0x4191e0
CValueSlider::~CValueSlider()
  {
  }

// 4.07: map 0x4597b0
BEGIN_MESSAGE_MAP(CValueSlider, CStatic)
  //{{AFX_MSG_MAP(CValueSlider)
  ON_WM_PAINT()
  ON_WM_MOUSEMOVE()
  ON_WM_LBUTTONDOWN()
  ON_WM_LBUTTONUP()
  ON_WM_KEYDOWN()
  // 4.07: WM_KILLFOCUS, WM_RBUTTONDOWN and WM_RBUTTONUP share the handlers of
  // WM_SETFOCUS, WM_LBUTTONDOWN and WM_LBUTTONUP
  { WM_KILLFOCUS, 0, 0, 0, AfxSig_vW, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(CWnd*), &ThisClass::OnSetFocus) },
  { WM_RBUTTONDOWN, 0, 0, 0, AfxSig_vwp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CPoint), &ThisClass::OnLButtonDown) },
  ON_WM_SETFOCUS()
  { WM_RBUTTONUP, 0, 0, 0, AfxSig_vwp, AFX_MSG_FN(void (AFX_MSG_CALL CWnd::*)(UINT, CPoint), &ThisClass::OnLButtonUp) },
  ON_WM_GETDLGCODE()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x4191f1
int CValueSlider::GetStd()
  {
  CRect rcClient; GetClientRect(&rcClient);
  return ScaleValue(m_iKnobPos,m_iKnobHalfWidth,rcClient.right-m_iKnobHalfWidth,m_iMin,m_iMax);
  }

// 4.07: 0x419225
int CValueSlider::GetRnd()
  {
  CRect rcClient; GetClientRect(&rcClient);
  return ScaleValue(m_iRndWidth,0,rcClient.right,m_iRndMin,m_iRndMax);
  }

// 4.07: 0x419254
void CValueSlider::SetStd(int iValue)
  {
  iValue=BoundBy(iValue,m_iMin,m_iMax);
  CRect rcClient; GetClientRect(&rcClient);
  m_iKnobPos=ScaleValue(iValue,m_iMin,m_iMax,m_iKnobHalfWidth,rcClient.right-m_iKnobHalfWidth);
  m_rcKnob=rcClient;
  InvalidateRect(&m_rcKnob);
  }

// 4.07: 0x4192ba
void CValueSlider::SetRnd(int iValue)
  {
  iValue=BoundBy(iValue,m_iRndMin,m_iRndMax);
  CRect rcClient; GetClientRect(&rcClient);
  m_iRndWidth=ScaleValue(iValue,m_iRndMin,m_iRndMax,0,rcClient.right);
  m_rcKnob=rcClient;
  InvalidateRect(&m_rcKnob);
  }

// 4.07: 0x41931b
void CValueSlider::OnPaint()
  {
  CPaintDC dc(this);
  CRect rcClient,rcKnob,rcRandom;
  GetClientRect(&rcClient);
  rcKnob.SetRect(m_iKnobPos-m_iKnobHalfWidth,0,m_iKnobHalfWidth+m_iKnobPos,rcClient.bottom);
  int iRight=rcKnob.right+m_iRndWidth;
  if (iRight>=rcClient.right-3) iRight=rcClient.right-3;
  int iLeft=rcKnob.left-m_iRndWidth;
  if (iLeft<4) iLeft=3;
  rcRandom.SetRect(iLeft,rcKnob.top+3,iRight,rcKnob.bottom-3);
  COLORREF clrBack=0xffffff;
  if (!IsWindowEnabled()) clrBack=GetSysColor(COLOR_3DFACE);
  COLORREF clrKnob=m_clrKnob;
  if (GetFocus()==this) clrKnob=m_clrFocus;
  dc.FillSolidRect(&rcClient,clrBack);
  ::DrawEdge(dc.m_hDC,&rcClient,EDGE_SUNKEN,BF_RECT);
  if (IsWindowEnabled())
    {
    // The random band only from the Advanced complexity on
    if (((CClonkApp*)AfxGetApp())->m_iUserMode>0)
      dc.FillSolidRect(&rcRandom,clrKnob);
    dc.FillSolidRect(&rcKnob,clrKnob);
    ::DrawEdge(dc.m_hDC,&rcKnob,EDGE_RAISED,BF_RECT);
    ::InflateRect(&rcKnob,-1,-1);
    if (GetFocus()==this)
      ::DrawFocusRect(dc.m_hDC,&rcKnob);
    }
  }

// 4.07: 0x419495
void CValueSlider::OnMouseMove(UINT nFlags, CPoint point)
  {
  CRect rcClient;
  if (nFlags & MK_LBUTTON)
    {
    // Left drag: the value
    SetFocus();
    GetClientRect(&rcClient);
    m_iRndWidth=0;
    m_iKnobPos=BoundBy(point.x,m_iKnobHalfWidth,rcClient.right-m_iKnobHalfWidth);
    InvalidateRect(&m_rcKnob);
    }
  else
    {
    if (!(nFlags & MK_RBUTTON)) return;
    // Right drag: the random band (from Advanced on)
    if (((CClonkApp*)AfxGetApp())->m_iUserMode<1) return;
    if (!m_fRandom) return;
    SetFocus();
    if (point.x>m_iKnobPos+m_iKnobHalfWidth)
      m_iRndWidth=point.x-m_iKnobHalfWidth-m_iKnobPos;
    else if (point.x<m_iKnobPos-m_iKnobHalfWidth)
      m_iRndWidth=m_iKnobPos-m_iKnobHalfWidth-point.x;
    else
      m_iRndWidth=0;
    GetClientRect(&rcClient);
    m_iRndWidth=BoundBy(m_iRndWidth,0,rcClient.right);
    InvalidateRect(&m_rcKnob);
    }
  m_rcKnob.SetRect(m_iKnobPos-m_iRndWidth-m_iKnobHalfWidth,0,m_iKnobPos+m_iRndWidth+m_iKnobHalfWidth,rcClient.bottom);
  InvalidateRect(&m_rcKnob);
  GetParent()->SendMessage(WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(),VSN_CHANGE),(LPARAM)m_hWnd);
  }

// 4.07: 0x4195e2
void CValueSlider::OnLButtonDown(UINT nFlags, CPoint point)
  {
  SetCapture();
  OnMouseMove(nFlags,point);
  }

// 4.07: 0x41960b
void CValueSlider::OnLButtonUp(UINT nFlags, CPoint point)
  {
  ReleaseCapture();
  }

// 4.07: 0x419614
void CValueSlider::PreSubclassWindow()
  {
  // Height is twice the knob half width
  CRect rcWnd;
  GetWindowRect(&rcWnd);
  GetParent()->ScreenToClient(&rcWnd);
  rcWnd.bottom=rcWnd.top+m_iKnobHalfWidth*2;
  MoveWindow(rcWnd.left,rcWnd.top,rcWnd.right-rcWnd.left,rcWnd.bottom-rcWnd.top,TRUE);
  CRect rcClient; GetClientRect(&rcClient);
  m_rcKnob=rcClient;
  CStatic::PreSubclassWindow();
  }

// 4.07: 0x41969b
void CValueSlider::OnSetFocus(CWnd* pOldWnd)
  {
  InvalidateRect(&m_rcKnob);
  }

// 4.07: 0x4196ad
void CValueSlider::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
  {
  bool fChanged=false;
  switch (nChar)
    {
    case VK_LEFT:
      m_iKnobPos-=2; m_iRndWidth=0; fChanged=true;
      break;
    case VK_RIGHT:
      m_iKnobPos+=2; m_iRndWidth=0; fChanged=true;
      break;
    case VK_UP:
      if (((CClonkApp*)AfxGetApp())->m_iUserMode<1) return;
      if (!m_fRandom) return;
      m_iRndWidth+=2; fChanged=true;
      break;
    case VK_DOWN:
      if (((CClonkApp*)AfxGetApp())->m_iUserMode<1) return;
      if (!m_fRandom) return;
      m_iRndWidth-=2; fChanged=true;
      break;
    }
  if (fChanged)
    {
    CRect rcClient; GetClientRect(&rcClient);
    m_iKnobPos=BoundBy(m_iKnobPos,m_iKnobHalfWidth,rcClient.right-m_iKnobHalfWidth);
    m_iRndWidth=BoundBy(m_iRndWidth,0,rcClient.right);
    InvalidateRect(&m_rcKnob);
    m_rcKnob.SetRect(m_iKnobPos-m_iRndWidth-m_iKnobHalfWidth,0,m_iKnobHalfWidth+m_iKnobPos+m_iRndWidth,rcClient.bottom);
    InvalidateRect(&m_rcKnob);
    GetParent()->SendMessage(WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(),VSN_CHANGE),(LPARAM)m_hWnd);
    }
  }

// 4.07: 0x4197d3
UINT CValueSlider::OnGetDlgCode()
  {
  return DLGC_WANTARROWS;
  }
