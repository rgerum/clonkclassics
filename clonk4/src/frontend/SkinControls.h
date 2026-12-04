/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The skinned controls every dialog uses: owner-drawn push buttons with
   the button texture and a click sound, check boxes/radio buttons and
   statics with a transparent background (the tiled dialog backgrounds show
   through), and the owner-drawn main tab control.

   4.07: ON_WM_DRAWITEM_REFLECT in CBitmapButtonEx and CMainTabCtrl compiles
   to the vcall thunk 0x41c247 ("CBitmapButtonEx::OnDrawItemReflect" in the
   TSV), which calls the virtual DrawItem. CTransparentButton and
   CTransparentStatic share one CtlColor (COMDAT-folded, 0x41c28e). */

#pragma once

#include "stdafx.h"

class CDib;

// 4.07: sizeof 0x40, vtable 0x459d70. Owner-draw push button (BS_OWNERDRAW).
class CBitmapButtonEx : public CButton
  {
  public:
    // Loads g_ClickSound (WAVE 0x9d) if it is not loaded yet
    CBitmapButtonEx(); // 4.07: 0x41c01a
    virtual ~CBitmapButtonEx(); // 4.07: 0x41c092 (scalar deleting 0x41c076)
  public:
    CDib *m_pDib; // +0x3c &theApp.m_dibButton (bitmap 0x64)
  public:
    //{{AFX_VIRTUAL(CBitmapButtonEx)
    // Tiled skin, DrawEdge raised/sunken (text 1 px lower when pressed),
    // text with a white shadow (grey 0x888888 when disabled), focus rect
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct); // 4.07: 0x41c0a3
    //}}AFX_VIRTUAL
  protected:
    //{{AFX_MSG(CBitmapButtonEx)
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point); // 4.07: 0x41c22f (g_ClickSound.Play(), Default())
    //}}AFX_MSG
    // ON_WM_DRAWITEM_REFLECT -> DrawItem (thunk 0x41c247)
    DECLARE_MESSAGE_MAP() // 4.07: map 0x459d20, GetMessageMap 0x41c09d
  };

// 4.07: sizeof 0x3c, vtable 0x459e70. Check boxes and radio buttons.
class CTransparentButton : public CButton
  {
  public:
    CTransparentButton(); // 4.07: 0x41c24f
    virtual ~CTransparentButton(); // 4.07: 0x41c27d (scalar deleting 0x41c261)
  protected:
    //{{AFX_MSG(CTransparentButton)
    // ON_WM_CTLCOLOR_REFLECT: SetBkMode(TRANSPARENT), GetStockObject(NULL_BRUSH)
    afx_msg HBRUSH CtlColor(CDC *pDC, UINT nCtlColor); // 4.07: 0x41c28e
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x459e38, GetMessageMap 0x41c288
  };

// 4.07: sizeof 0x3c, vtable 0x459f70
class CTransparentStatic : public CStatic
  {
  public:
    CTransparentStatic(); // 4.07: 0x41c2a4
    virtual ~CTransparentStatic(); // 4.07: 0x41c2d2 (scalar deleting 0x41c2b6)
  protected:
    //{{AFX_MSG(CTransparentStatic)
    afx_msg HBRUSH CtlColor(CDC *pDC, UINT nCtlColor); // 4.07: 0x41c28e (folded with CTransparentButton::CtlColor)
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x459f38, GetMessageMap 0x41c2dd
  };

// 4.07: sizeof 0x40, vtable 0x45a080. The owner-draw (TCS_OWNERDRAWFIXED)
// tab control of CMainDlg.
class CMainTabCtrl : public CTabCtrl
  {
  public:
    CMainTabCtrl(); // 4.07: 0x41c2e3
    virtual ~CMainTabCtrl(); // 4.07: 0x41c33b (scalar deleting 0x41c31f)
  public:
    CDib *m_pDib; // +0x3c &theApp.m_dibTab (bitmap 0x66)
  public:
    //{{AFX_VIRTUAL(CMainTabCtrl)
    // Tab skin, centred text with a white shadow; the text is 1 px lower
    // with comctl32 versions above 4.00 (theApp.m_iComCtlVersion)
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct); // 4.07: 0x41c352
    //}}AFX_VIRTUAL
  protected:
    //{{AFX_MSG(CMainTabCtrl)
    afx_msg BOOL OnEraseBkgnd(CDC *pDC); // 4.07: 0x41c34c (returns TRUE; folded with CMapPreview::OnEraseBkgnd)
    //}}AFX_MSG
    // ON_WM_DRAWITEM_REFLECT -> DrawItem (thunk 0x41c247)
    DECLARE_MESSAGE_MAP() // 4.07: map 0x45a030, GetMessageMap 0x41c346
  };
