/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CIDListBox: an owner-draw, multi-column list box that edits a C4IDList
   (object ID -> count) of the scenario as a row of definition icons with
   counts. Insert opens CUnitSelectDlg and merges the chosen IDs, Delete
   removes, numpad +/- change the count; every change goes to the parent as
   WM_COMMAND(MAKEWPARAM(id, 7), hwnd) (ON_CONTROL(7, ...) in the pages).

   CIDListHeader: the small +/-/add button strip (bitmap 0x7c) next to each
   list. A click forwards VK_ADD, VK_SUBTRACT or VK_INSERT to the list's
   OnKeyDown.

   4.07: CIDListBox vtable 0x4599b8 (base CListBox), sizeof 0x54;
   CIDListHeader vtable 0x459ae8 (base CStatic), sizeof 0x48. */

#pragma once

#include "stdafx.h"
#include "Dib.h"
#include "ValueSlider.h" // VSN_CHANGE, the notification code 7

class C4IDList;

class CIDListBox : public CListBox
  {
  public:
    CIDListBox(); // 4.07: 0x419913
    virtual ~CIDListBox(); // 4.07: 0x419982 (scalar deleting 0x419966)

  // Attributes
  public:
    C4IDList *m_pIDList;   // +0x3c the list being edited (points into the app's C4Scenario)
    DWORD m_dwCategory;    // +0x40 C4D_Select* category for CUnitSelectDlg (-1: all)
    CString m_strCaption;  // +0x44 appended to the selection dialog's title
    bool m_fCounts;        // +0x48 show counts ("%ix") and allow counting (1)
    int m_iMinCount;       // +0x4c an entry whose count drops below this is removed (1)
    int m_iItemHeight;     // +0x50 (0x30); the pages send LB_SETITEMHEIGHT with it

  // Operations
  public:
    void Refresh(); // 4.07: 0x419c48 LB_RESETCONTENT, one item per non-zero ID (max 30), item data = index

  // Overrides
    //{{AFX_VIRTUAL(CIDListBox)
  public:
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct); // 4.07: 0x4199bf def icon (app+0x1d4), "%ix", selection colours
  protected:
    virtual void PreSubclassWindow(); // 4.07: 0x419bd8 height = item height + 4
    //}}AFX_VIRTUAL

  // Implementation
  public:
    // Public: CIDListHeader::OnLButtonDown and the pages' OnContextMenu call it
    // directly with VK_INSERT / VK_DELETE / VK_ADD / VK_SUBTRACT.
    //{{AFX_MSG(CIDListBox)
    // 4.07: 0x419c99 Insert: CUnitSelectDlg (category, caption), merge with counts
    // bounded by C4DefCore.MaxUserSelect (def+0x5b0), then C4IDList::SortByCategory
    // (0x41ca90); Delete: remove; numpad +/-: count +-1; arrows move. Sends code 7.
    afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x459980, GetMessageMap 0x4199b9
  };

class CIDListHeader : public CStatic
  {
  public:
    CIDListHeader(); // 4.07: 0x419f89 (loads bitmap 0x7c into g_dibIDListButtons)
    virtual ~CIDListHeader(); // 4.07: 0x419fff (scalar deleting 0x419fe3)

  // Attributes
  public:
    CIDListBox *m_pListBox; // +0x3c set by the page's OnInitDialog
    int m_iHeight;          // +0x40 (0x34)
    int m_iWidth;           // +0x44 (0x17)

  // Overrides
    //{{AFX_VIRTUAL(CIDListHeader)
  protected:
    virtual void PreSubclassWindow(); // 4.07: 0x41a0ab resizes to m_iWidth x m_iHeight
    //}}AFX_VIRTUAL

  // Implementation
  public:
    //{{AFX_MSG(CIDListHeader)
    afx_msg void OnPaint(); // 4.07: 0x41a010 draws g_dibIDListButtons
    // 4.07: 0x41a05d top part -> list OnKeyDown(VK_ADD), middle VK_SUBTRACT, bottom VK_INSERT
    afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x459a90, GetMessageMap 0x41a00a
  };

// 4.07: 0x472b08, the button strip bitmap (0x7c) shared by all CIDListHeader
// (a file-level CDib in 1998). Constructed by the CRT initializer 0x419f4e
// (0x419f58 constructs, 0x419f62 registers the atexit destructor 0x419f6e,
// which is guarded by bit 0 of 0x472b00).
extern CDib g_dibIDListButtons;
