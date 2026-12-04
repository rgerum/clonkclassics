/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CIconComboBox: an owner-draw drop-down list that shows only images of an
   image list (item i draws image i). Used for the scenario icon (CProPage,
   1384) and the player colour/control combos (CPlayerPage 1276, 1280).

   4.07: vtable 0x457760, base CComboBox, sizeof 0x48. The message map
   0x457740 has no entries. The scalar deleting destructor of the plain
   CComboBox (0x40ce6e) was emitted in this file too (inline constructor). */

#pragma once

#include "stdafx.h"

class CIconComboBox : public CComboBox
  {
  public:
    CIconComboBox(); // 4.07: 0x40cc84
    virtual ~CIconComboBox(); // 4.07: 0x40cce4 (scalar deleting 0x40ccc8)

  // Attributes
  public:
    CImageList m_ImageList; // +0x3c the images
    int m_iItemHeight;      // +0x44 item height (0x10)

  // Operations
  public:
    // 4.07: 0x40cd79 nBpp 4: CImageList::Create(MAKEINTRESOURCE(nIDBitmap), cx, 0, magenta);
    // nBpp > 7: LoadImageListResource. Sets CB_SETITEMHEIGHT (list and edit) to
    // cx, adds one item per image unless bNoItems, selects nSel unless -2.
    // 4.07?: the second parameter is only passed on to the 8-bit loader (cy).
    void Init(UINT nIDBitmap, int cy, int cx, int nBpp, bool bNoItems, int nSel);

  // Overrides
    //{{AFX_VIRTUAL(CIconComboBox)
  public:
    virtual void DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct); // 4.07: 0x40cd21 ImageList_Draw of the item index
    virtual void MeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct); // 4.07: 0x40cd6c
    //}}AFX_VIRTUAL

  // Implementation
  protected:
    //{{AFX_MSG(CIconComboBox)
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x457740 (empty), GetMessageMap 0x40cd1b
  };
