/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The round tree of the round selection: a CTreeCtrl that selects the item
   under the cursor on a right click, so the context menu acts on it. */

#pragma once

#include "stdafx.h"

// 4.07: vtable 0x45a180, sizeof 0x3c (no members)
class CRoundTreeCtrl : public CTreeCtrl
  {
  public:
    CRoundTreeCtrl(); // 4.07: 0x41c54f
    virtual ~CRoundTreeCtrl(); // 4.07: 0x41c57d (scalar deleting 0x41c561)
  protected:
    //{{AFX_MSG(CRoundTreeCtrl)
    afx_msg void OnRButtonDown(UINT nFlags, CPoint point); // 4.07: 0x41c58e TVM_SELECTITEM TVGN_CARET, Default()
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x45a148, GetMessageMap 0x41c588
  };
