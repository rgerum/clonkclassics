/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CValueSlider: an owner-drawn slider on a subclassed static that edits a
   C4SVal of the scenario. A knob shows the standard value and, from the
   Advanced complexity on, a coloured band around it the random deviation
   (left drag: value, right drag: band). Every change is reported to the
   parent as WM_COMMAND(MAKEWPARAM(id, 7), hwnd), which the round option
   pages catch with ON_CONTROL(7, id, ...). Used on the Disasters,
   Environment, Landscape and Weather pages.

   4.07: vtable 0x4598c0, base CStatic (DDX_Control), sizeof 0x74. */

#pragma once

#include "stdafx.h"

// The notification code the custom controls send with WM_COMMAND
#define VSN_CHANGE 7 // 4.07: the literal 7 of ON_CONTROL(7, ...); also used by CIDListBox

class CValueSlider : public CStatic
  {
  public:
    CValueSlider(); // 4.07: 0x41915f
    virtual ~CValueSlider(); // 4.07: 0x4191e0 (scalar deleting 0x4191c4)

  // Attributes
  public:
    int m_iMin;            // +0x3c value minimum (0; LoadScenario copies C4SVal.Min)
    int m_iMax;            // +0x40 value maximum (100; C4SVal.Max)
    int m_iRndMin;         // +0x44 random minimum (0)
    int m_iRndMax;         // +0x48 random maximum (100)
    bool m_fRandom;        // +0x4c random band allowed (1); the pages turn it off on zoom, width, water
    COLORREF m_clrKnob;    // +0x50 knob colour (GetSysColor(COLOR_3DFACE); the pages set their own)
    COLORREF m_clrFocus;   // +0x54 knob colour when focused (COLOR_HIGHLIGHT)
    int m_iKnobHalfWidth;  // +0x58 (5)
    int m_iKnobPos;        // +0x5c knob position in pixels
    int m_iRndWidth;       // +0x60 random band half width in pixels
    CRect m_rcKnob;        // +0x64 the knob rect last invalidated

  // Operations
  public:
    int GetStd(); // 4.07: 0x4191f1 knob pixel -> ScaleValue(pos, knob, width-knob, Min, Max)
    int GetRnd(); // 4.07: 0x419225 band width -> RndMin..RndMax
    void SetStd(int iValue); // 4.07: 0x419254 value -> knob pixel, invalidate
    void SetRnd(int iValue); // 4.07: 0x4192ba value -> band width, invalidate

  // Overrides
    //{{AFX_VIRTUAL(CValueSlider)
  protected:
    virtual void PreSubclassWindow(); // 4.07: 0x419614 height = 2*knob, caches the client rect
    //}}AFX_VIRTUAL

  // Implementation
  public:
    //{{AFX_MSG(CValueSlider)
    afx_msg void OnPaint(); // 4.07: 0x41931b
    afx_msg void OnMouseMove(UINT nFlags, CPoint point); // 4.07: 0x419495 sends code 7
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point); // 4.07: 0x4195e2 also WM_RBUTTONDOWN: SetCapture + OnMouseMove
    // 4.07: 0x41960b WM_LBUTTONUP and WM_RBUTTONUP: ReleaseCapture. CBarCtrl's
    // WM_LBUTTONUP entry points here too (identical code folded).
    afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
    afx_msg void OnSetFocus(CWnd* pOldWnd); // 4.07: 0x41969b also WM_KILLFOCUS: invalidate the knob
    afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags); // 4.07: 0x4196ad arrows, sends code 7
    afx_msg UINT OnGetDlgCode(); // 4.07: 0x4197d3 DLGC_WANTARROWS
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4597b0 (base CWnd 0x45a510), GetMessageMap 0x4191eb
  };
