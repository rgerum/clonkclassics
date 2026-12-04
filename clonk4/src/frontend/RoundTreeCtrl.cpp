/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The round tree of the round selection: a right click selects the item
   under the cursor, so that the context menu acts on it. */

#include "stdafx.h"
#include "RoundTreeCtrl.h"

// 4.07: 0x41c54f
CRoundTreeCtrl::CRoundTreeCtrl()
  {
  }

// 4.07: 0x41c57d
CRoundTreeCtrl::~CRoundTreeCtrl()
  {
  }

BEGIN_MESSAGE_MAP(CRoundTreeCtrl, CTreeCtrl)
  //{{AFX_MSG_MAP(CRoundTreeCtrl)
  ON_WM_RBUTTONDOWN()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x41c58e
void CRoundTreeCtrl::OnRButtonDown(UINT nFlags, CPoint point)
  {
  UINT uFlags=TVHT_ONITEM;
  HTREEITEM hItem=HitTest(point,&uFlags);
  if (hItem) SelectItem(hItem);
  Default();
  }
