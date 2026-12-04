/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CBarCtrl: a horizontal value bar (energy, breath, walk, ...) on the
   "Clonk Properties" dialog (126). Left drag changes the value; a right
   double click doubles the maximum when the access level (app+0xc0) is
   above 3 (a developer cheat).

   4.07: vtable 0x456798, base CStatic, sizeof 0x58. */

#pragma once

#include "stdafx.h"

class CBarCtrl : public CStatic
  {
  public:
    CBarCtrl(); // 4.07: 0x4013d2
    virtual ~CBarCtrl(); // 4.07: 0x401448 (scalar deleting 0x40142c)

  // Attributes
  public:
    int m_iValue;          // +0x3c value (-1: unset)
    int m_iMin;            // +0x40 (0)
    int m_iMax;            // +0x44 (100)
    bool m_fHideBar;       // +0x48 no bar (a disabled skill)
    COLORREF m_clrBar;     // +0x4c bar colour
    COLORREF m_clrFocus;   // +0x50 bar colour when focused
    int m_iBarWidth;       // +0x54 bar width in pixels

  // Operations
  public:
    // 4.07: 0x40152d stores the value and maps it to pixels with
    // ScaleValue(value, min, max, 0, width); called by PreSubclassWindow and CCrewPage
    void SetValue(int iValue);

  // Overrides
    //{{AFX_VIRTUAL(CBarCtrl)
  protected:
    virtual void PreSubclassWindow(); // 4.07: 0x401579
    //}}AFX_VIRTUAL

  // Implementation
  public:
    //{{AFX_MSG(CBarCtrl)
    afx_msg void OnPaint(); // 4.07: 0x401459 white background, bar unless m_fHideBar
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point); // 4.07: 0x401593 SetCapture + OnMouseMove
    afx_msg void OnMouseMove(UINT nFlags, CPoint point); // 4.07: 0x4015bc value = ScaleValue(x, 0, width, min, max)
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point); // 4.07: 0x41960b (the map entry is CValueSlider::OnLButtonUp's folded code: ReleaseCapture)
    afx_msg void OnRButtonDblClk(UINT nFlags, CPoint point); // 4.07: 0x401619 cheat: max *= 2 if app+0xc0 > 3
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x456700, GetMessageMap 0x401453
  };
