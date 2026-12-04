/* Port: mini MFC for the Clonk 4 frontend: the tree view (SysTreeView32) */

/* Port: comctl32 4.71's tree view as the frontend uses it (the round
   selection tree of CRoundSelectPage/CRoundTreeCtrl): items with text,
   image and selected image, bold state and item data, expanding and
   collapsing with TVN_ITEMEXPANDING/TVN_ITEMEXPANDED, the caret selection
   with TVN_SELCHANGING/TVN_SELCHANGED, hit testing, sorting, buttons and
   dotted lines (TVS_HASBUTTONS/HASLINES/LINESATROOT). Drawn in the
   Windows 95 look. Label editing, drag images, check boxes and tool tips
   are not supported. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <algorithm>
#include <string>

// The tree item behind an HTREEITEM
struct _TREEITEM
  {
  _TREEITEM *pParent, *pFirstChild, *pNext, *pPrev;
  std::string strText;
  BOOL fTextCallback;
  int iImage, iSelectedImage;
  UINT nState;
  LPARAM lParam;
  int cChildren;     // TVIF_CHILDREN: 0/1/I_CHILDRENCALLBACK; -2 = from the children
  };

namespace
{

// TVN_GETDISPINFO (NMTVDISPINFO)
struct TVDispInfo
  {
  NMHDR hdr;
  TVITEM item;
  };

struct TVData
  {
  _TREEITEM Root;
  HTREEITEM hSel, hDrop;
  HIMAGELIST himl, himlState;
  HFONT hFont, hBoldFont;
  int iIndent;
  int iTop;        // first visible row
  int iScrollX;
  int iCount;
  BOOL fFocus, fInScroll;
  std::vector<HTREEITEM> Visible; // the expanded rows in order
  BOOL fDirty;
  TVData() : hSel(NULL), hDrop(NULL), himl(NULL), himlState(NULL), hFont(NULL), hBoldFont(NULL), iIndent(19),
             iTop(0), iScrollX(0), iCount(0), fFocus(FALSE), fInScroll(FALSE), fDirty(TRUE)
    {
    Root.pParent = Root.pFirstChild = Root.pNext = Root.pPrev = NULL;
    Root.fTextCallback = FALSE; Root.iImage = Root.iSelectedImage = 0;
    Root.nState = TVIS_EXPANDED; Root.lParam = 0; Root.cChildren = -2;
    }
  };

TVData *GetData(HWND hWnd)
  {
  TVData *pData = (TVData*)AfxGetCtrlData(hWnd);
  if (!pData) { pData = new TVData; AfxSetCtrlData(hWnd, pData); }
  return pData;
  }

DWORD Style(HWND hWnd) { return (DWORD)GetWindowLong(hWnd, GWL_STYLE); }
RECT Client(HWND hWnd) { RECT rc; GetClientRect(hWnd, &rc); return rc; }
AfxFont *Font(TVData *pData) { return AfxFontFromHandle(pData->hFont); }

HFONT BoldFont(TVData *pData)
  {
  if (!pData->hBoldFont)
    {
    LOGFONT lf = Font(pData)->lf;
    lf.lfWeight = FW_BOLD;
    pData->hBoldFont = CreateFontIndirect(&lf);
    }
  return pData->hBoldFont;
  }

SIZE ImageSize(HIMAGELIST himl)
  {
  SIZE sz = { 0, 0 };
  if (himl) { int cx, cy; ImageList_GetIconSize(himl, &cx, &cy); sz.cx = cx; sz.cy = cy; }
  return sz;
  }

int ItemHgt(TVData *pData)
  {
  int h = Font(pData)->iHeight + 2;
  if (pData->himl) h = std::max(std::max(h, (int)ImageSize(pData->himl).cy + 1), 16);
  return h;
  }

BOOL HasChildren(HTREEITEM h)
  {
  if (h->cChildren == I_CHILDRENCALLBACK) return TRUE;
  if (h->cChildren >= 0 && h->cChildren != -2) return h->cChildren > 0;
  return h->pFirstChild != NULL;
  }

int Level(HTREEITEM h)
  {
  int n = 0;
  for (HTREEITEM p = h->pParent; p && p->pParent; p = p->pParent) n++;
  return n;
  }

BOOL IsVisible(HTREEITEM h)
  {
  for (HTREEITEM p = h->pParent; p && p->pParent; p = p->pParent)
    if (!(p->nState & TVIS_EXPANDED)) return FALSE;
  return TRUE;
  }

void AddVisible(std::vector<HTREEITEM> &rList, HTREEITEM hParent)
  {
  for (HTREEITEM h = hParent->pFirstChild; h; h = h->pNext)
    {
    rList.push_back(h);
    if ((h->nState & TVIS_EXPANDED) && h->pFirstChild) AddVisible(rList, h);
    }
  }

std::vector<HTREEITEM> &VisibleList(TVData *pData)
  {
  if (pData->fDirty)
    {
    pData->Visible.clear();
    AddVisible(pData->Visible, &pData->Root);
    pData->fDirty = FALSE;
    }
  return pData->Visible;
  }

int RowOf(TVData *pData, HTREEITEM h)
  {
  std::vector<HTREEITEM> &v = VisibleList(pData);
  for (int i = 0; i < (int)v.size(); i++) if (v[i] == h) return i;
  return -1;
  }

BOOL ValidItem(TVData *pData, HTREEITEM h)
  {
  // Walks the tree; the app passes only handles it got from the control
  if (!h || h == TVI_ROOT || h == TVI_FIRST || h == TVI_LAST || h == TVI_SORT) return FALSE;
  return TRUE;
  }

std::string ItemText(HWND hWnd, HTREEITEM h)
  {
  if (!h->fTextCallback) return h->strText;
  char szBuf[260] = "";
  TVDispInfo di;
  memset(&di, 0, sizeof(di));
  di.item.mask = TVIF_TEXT | TVIF_HANDLE;
  di.item.hItem = h; di.item.state = h->nState; di.item.lParam = h->lParam;
  di.item.pszText = szBuf; di.item.cchTextMax = sizeof(szBuf);
  AfxSendNotify(hWnd, TVN_GETDISPINFO, &di.hdr);
  return di.item.pszText ? di.item.pszText : "";
  }

int ItemImage(HWND hWnd, HTREEITEM h, BOOL fSelected)
  {
  int i = fSelected ? h->iSelectedImage : h->iImage;
  if (i != I_IMAGECALLBACK) return i;
  TVDispInfo di;
  memset(&di, 0, sizeof(di));
  di.item.mask = (fSelected ? TVIF_SELECTEDIMAGE : TVIF_IMAGE) | TVIF_HANDLE;
  di.item.hItem = h; di.item.state = h->nState; di.item.lParam = h->lParam;
  AfxSendNotify(hWnd, TVN_GETDISPINFO, &di.hdr);
  return fSelected ? di.item.iSelectedImage : di.item.iImage;
  }

// The x of an item's level (before the state image / icon)
int ItemX(HWND hWnd, TVData *pData, HTREEITEM h)
  {
  DWORD dwStyle = Style(hWnd);
  int iLevel = Level(h);
  if ((dwStyle & TVS_LINESATROOT) && (dwStyle & (TVS_HASLINES | TVS_HASBUTTONS))) iLevel++;
  return iLevel * pData->iIndent - pData->iScrollX + 3;
  }

struct TVRects { RECT rcLine, rcButton, rcState, rcIcon, rcLabel; };

TVRects GetRects(HWND hWnd, TVData *pData, HTREEITEM h, int iRow)
  {
  TVRects r;
  int iHgt = ItemHgt(pData), y = (iRow - pData->iTop) * iHgt;
  RECT rc = Client(hWnd);
  r.rcLine = AfxRect(0, y, rc.right, y + iHgt);
  int x = ItemX(hWnd, pData, h);
  int bx = x - pData->iIndent / 2 - 1;
  r.rcButton = AfxRect(bx - 4, y + iHgt / 2 - 4, bx + 5, y + iHgt / 2 + 5);
  SIZE szState = ImageSize(pData->himlState), szImg = ImageSize(pData->himl);
  r.rcState = AfxRect(x, y, x + szState.cx, y + iHgt);
  x += szState.cx;
  r.rcIcon = AfxRect(x, y, x + szImg.cx, y + iHgt);
  if (szImg.cx) x += szImg.cx + 1;
  std::string s = ItemText(hWnd, h);
  AfxFont *pFont = AfxFontFromHandle((h->nState & TVIS_BOLD) ? BoldFont(pData) : pData->hFont);
  int tw = AfxFontTextWidth(pFont, s.c_str(), (int)s.size());
  r.rcLabel = AfxRect(x, y, x + tw + 4, y + iHgt);
  return r;
  }

int CountPerPage(HWND hWnd, TVData *pData)
  {
  return std::max(0, (int)Client(hWnd).bottom / ItemHgt(pData));
  }

void UpdateScroll(HWND hWnd, TVData *pData)
  {
  if (pData->fInScroll) return;
  pData->fInScroll = TRUE;
  int n = (int)VisibleList(pData).size(), iPage = CountPerPage(hWnd, pData);
  pData->iTop = std::max(0, std::min(pData->iTop, n - iPage));
  SCROLLINFO si;
  memset(&si, 0, sizeof(si));
  si.cbSize = sizeof(si);
  si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
  si.nMin = 0; si.nMax = n - 1; si.nPage = iPage; si.nPos = pData->iTop;
  SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
  // Horizontal: the widest visible row
  int iWdt = 0;
  std::vector<HTREEITEM> &v = VisibleList(pData);
  for (int i = 0; i < n; i++)
    {
    TVRects r = GetRects(hWnd, pData, v[i], i);
    iWdt = std::max(iWdt, (int)r.rcLabel.right + pData->iScrollX);
    }
  RECT rc = Client(hWnd);
  pData->iScrollX = std::max(0, std::min(pData->iScrollX, iWdt - (int)rc.right));
  si.nMin = 0; si.nMax = iWdt - 1; si.nPage = rc.right; si.nPos = pData->iScrollX;
  SetScrollInfo(hWnd, SB_HORZ, &si, TRUE);
  pData->fInScroll = FALSE;
  }

void Changed(HWND hWnd, TVData *pData)
  {
  pData->fDirty = TRUE;
  UpdateScroll(hWnd, pData);
  InvalidateRect(hWnd, NULL, TRUE);
  }

void FillItem(TVITEM &item, HTREEITEM h)
  {
  memset(&item, 0, sizeof(item));
  if (!h) return;
  item.mask = TVIF_HANDLE | TVIF_STATE | TVIF_PARAM | TVIF_IMAGE | TVIF_SELECTEDIMAGE;
  item.hItem = h; item.state = h->nState; item.stateMask = 0xffff; item.lParam = h->lParam;
  item.iImage = h->iImage; item.iSelectedImage = h->iSelectedImage;
  }

void EnsureVisible(HWND hWnd, TVData *pData, HTREEITEM h);

// Selects the caret item with the notifications; FALSE if refused
BOOL SelectCaret(HWND hWnd, TVData *pData, HTREEITEM h, UINT nAction)
  {
  if (h == pData->hSel) { if (h) EnsureVisible(hWnd, pData, h); return TRUE; }
  NMTREEVIEW nm;
  memset(&nm, 0, sizeof(nm));
  nm.action = nAction;
  FillItem(nm.itemOld, pData->hSel);
  FillItem(nm.itemNew, h);
  if (AfxSendNotify(hWnd, TVN_SELCHANGING, &nm.hdr)) return FALSE;
  HTREEITEM hOld = pData->hSel;
  if (hOld) hOld->nState &= ~TVIS_SELECTED;
  pData->hSel = h;
  if (h)
    {
    h->nState |= TVIS_SELECTED;
    // Make it visible: expand its parents
    for (HTREEITEM p = h->pParent; p && p->pParent; p = p->pParent) p->nState |= TVIS_EXPANDED | TVIS_EXPANDEDONCE;
    pData->fDirty = TRUE;
    EnsureVisible(hWnd, pData, h);
    }
  InvalidateRect(hWnd, NULL, TRUE);
  memset(&nm, 0, sizeof(nm));
  nm.action = nAction;
  FillItem(nm.itemOld, hOld);
  FillItem(nm.itemNew, h);
  AfxSendNotify(hWnd, TVN_SELCHANGED, &nm.hdr);
  return TRUE;
  }

void EnsureVisible(HWND hWnd, TVData *pData, HTREEITEM h)
  {
  BOOL fExpanded = FALSE;
  for (HTREEITEM p = h->pParent; p && p->pParent; p = p->pParent)
    if (!(p->nState & TVIS_EXPANDED)) { p->nState |= TVIS_EXPANDED | TVIS_EXPANDEDONCE; fExpanded = TRUE; }
  if (fExpanded) pData->fDirty = TRUE;
  int iRow = RowOf(pData, h), iPage = std::max(1, CountPerPage(hWnd, pData));
  if (iRow < 0) return;
  if (iRow < pData->iTop) pData->iTop = iRow;
  else if (iRow >= pData->iTop + iPage) pData->iTop = iRow - iPage + 1;
  Changed(hWnd, pData);
  }

BOOL Expand(HWND hWnd, TVData *pData, HTREEITEM h, UINT nCode, BOOL fNotify)
  {
  if (!ValidItem(pData, h)) return FALSE;
  UINT nAction = nCode & 3;
  BOOL fExpanded = (h->nState & TVIS_EXPANDED) != 0;
  if (nAction == TVE_TOGGLE) nAction = fExpanded ? TVE_COLLAPSE : TVE_EXPAND;
  if (nAction == TVE_EXPAND && fExpanded) return TRUE;
  if (nAction == TVE_COLLAPSE && !fExpanded && !(nCode & TVE_COLLAPSERESET)) return TRUE;
  if (nAction == TVE_EXPAND && !HasChildren(h)) return FALSE;
  NMTREEVIEW nm;
  if (fNotify)
    {
    memset(&nm, 0, sizeof(nm));
    nm.action = nAction;
    FillItem(nm.itemNew, h);
    if (AfxSendNotify(hWnd, TVN_ITEMEXPANDING, &nm.hdr)) return FALSE;
    }
  if (nAction == TVE_EXPAND) h->nState |= TVIS_EXPANDED | TVIS_EXPANDEDONCE;
  else
    {
    h->nState &= ~TVIS_EXPANDED;
    if (nCode & TVE_COLLAPSERESET) h->nState &= ~TVIS_EXPANDEDONCE;
    // A hidden selection moves to the collapsed item
    for (HTREEITEM p = pData->hSel ? pData->hSel->pParent : NULL; p; p = p->pParent)
      if (p == h) { pData->fDirty = TRUE; SelectCaret(hWnd, pData, h, TVC_UNKNOWN); break; }
    }
  Changed(hWnd, pData);
  if (fNotify)
    {
    memset(&nm, 0, sizeof(nm));
    nm.action = nAction;
    FillItem(nm.itemNew, h);
    AfxSendNotify(hWnd, TVN_ITEMEXPANDED, &nm.hdr);
    }
  return TRUE;
  }

void Unlink(HTREEITEM h)
  {
  if (h->pPrev) h->pPrev->pNext = h->pNext;
  else if (h->pParent) h->pParent->pFirstChild = h->pNext;
  if (h->pNext) h->pNext->pPrev = h->pPrev;
  h->pPrev = h->pNext = NULL;
  }

void LinkAfter(HTREEITEM hParent, HTREEITEM hAfter, HTREEITEM h)
  {
  h->pParent = hParent;
  if (!hAfter)
    {
    h->pPrev = NULL; h->pNext = hParent->pFirstChild;
    if (h->pNext) h->pNext->pPrev = h;
    hParent->pFirstChild = h;
    }
  else
    {
    h->pPrev = hAfter; h->pNext = hAfter->pNext;
    if (h->pNext) h->pNext->pPrev = h;
    hAfter->pNext = h;
    }
  }

void DeleteTree(HWND hWnd, TVData *pData, HTREEITEM h)
  {
  while (h->pFirstChild) DeleteTree(hWnd, pData, h->pFirstChild);
  NMTREEVIEW nm;
  memset(&nm, 0, sizeof(nm));
  FillItem(nm.itemOld, h);
  AfxSendNotify(hWnd, TVN_DELETEITEM, &nm.hdr);
  if (pData->hDrop == h) pData->hDrop = NULL;
  if (pData->hSel == h) pData->hSel = NULL;
  Unlink(h);
  delete h;
  pData->iCount--;
  }

BOOL SetItem(HWND hWnd, TVData *pData, const TVITEM *pItem)
  {
  if (!pItem || !ValidItem(pData, pItem->hItem)) return FALSE;
  HTREEITEM h = pItem->hItem;
  if (pItem->mask & TVIF_TEXT)
    {
    h->fTextCallback = pItem->pszText == LPSTR_TEXTCALLBACK;
    h->strText = (pItem->pszText && !h->fTextCallback) ? pItem->pszText : "";
    }
  if (pItem->mask & TVIF_IMAGE) h->iImage = pItem->iImage;
  if (pItem->mask & TVIF_SELECTEDIMAGE) h->iSelectedImage = pItem->iSelectedImage;
  if (pItem->mask & TVIF_PARAM) h->lParam = pItem->lParam;
  if (pItem->mask & TVIF_CHILDREN) h->cChildren = pItem->cChildren;
  if (pItem->mask & TVIF_STATE)
    {
    // TVIS_SELECTED goes through the selection, the rest is set directly
    UINT nMask = pItem->stateMask & ~TVIS_SELECTED;
    h->nState = (h->nState & ~nMask) | (pItem->state & nMask);
    if (pItem->stateMask & TVIS_SELECTED)
      {
      if ((pItem->state & TVIS_SELECTED) && pData->hSel != h) SelectCaret(hWnd, pData, h, TVC_UNKNOWN);
      else if (!(pItem->state & TVIS_SELECTED) && pData->hSel == h) { h->nState &= ~TVIS_SELECTED; pData->hSel = NULL; }
      }
    }
  Changed(hWnd, pData);
  return TRUE;
  }

BOOL GetItem(HWND hWnd, TVData *pData, TVITEM *pItem)
  {
  if (!pItem || !ValidItem(pData, pItem->hItem)) return FALSE;
  HTREEITEM h = pItem->hItem;
  if (pItem->mask & TVIF_TEXT)
    {
    if (h->fTextCallback) pItem->pszText = LPSTR_TEXTCALLBACK;
    else if (pItem->pszText && pItem->cchTextMax > 0) lstrcpyn(pItem->pszText, h->strText.c_str(), pItem->cchTextMax);
    }
  if (pItem->mask & TVIF_IMAGE) pItem->iImage = h->iImage;
  if (pItem->mask & TVIF_SELECTEDIMAGE) pItem->iSelectedImage = h->iSelectedImage;
  if (pItem->mask & TVIF_PARAM) pItem->lParam = h->lParam;
  if (pItem->mask & TVIF_STATE) pItem->state = h->nState & pItem->stateMask;
  if (pItem->mask & TVIF_CHILDREN)
    pItem->cChildren = (h->cChildren == -2) ? (h->pFirstChild ? 1 : 0) : h->cChildren;
  return TRUE;
  }

HTREEITEM InsertItem(HWND hWnd, TVData *pData, const TVINSERTSTRUCT *pIns)
  {
  if (!pIns) return NULL;
  HTREEITEM hParent = (pIns->hParent == TVI_ROOT || !pIns->hParent) ? &pData->Root : pIns->hParent;
  HTREEITEM h = new _TREEITEM;
  h->pParent = hParent; h->pFirstChild = h->pNext = h->pPrev = NULL;
  const TVITEM &item = pIns->item;
  h->fTextCallback = (item.mask & TVIF_TEXT) && item.pszText == LPSTR_TEXTCALLBACK;
  h->strText = ((item.mask & TVIF_TEXT) && item.pszText && !h->fTextCallback) ? item.pszText : "";
  h->iImage = (item.mask & TVIF_IMAGE) ? item.iImage : 0;
  h->iSelectedImage = (item.mask & TVIF_SELECTEDIMAGE) ? item.iSelectedImage : 0;
  h->lParam = (item.mask & TVIF_PARAM) ? item.lParam : 0;
  h->cChildren = (item.mask & TVIF_CHILDREN) ? item.cChildren : -2;
  h->nState = (item.mask & TVIF_STATE) ? (item.state & item.stateMask & ~TVIS_SELECTED) : 0;
  // Position
  HTREEITEM hAfter = pIns->hInsertAfter;
  HTREEITEM hPrev = NULL;
  if (hAfter == TVI_FIRST) hPrev = NULL;
  else if (hAfter == TVI_SORT)
    {
    for (HTREEITEM c = hParent->pFirstChild; c; c = c->pNext)
      {
      if (_stricmp(ItemText(hWnd, c).c_str(), ItemText(hWnd, h).c_str()) > 0) break;
      hPrev = c;
      }
    }
  else if (hAfter == TVI_LAST || !hAfter || hAfter->pParent != hParent)
    {
    for (HTREEITEM c = hParent->pFirstChild; c; c = c->pNext) hPrev = c;
    }
  else hPrev = hAfter;
  LinkAfter(hParent, hPrev, h);
  pData->iCount++;
  Changed(hWnd, pData);
  return h;
  }

HTREEITEM NextItem(HWND hWnd, TVData *pData, HTREEITEM h, UINT nCode)
  {
  switch (nCode)
    {
    case TVGN_ROOT: return pData->Root.pFirstChild;
    case TVGN_CARET: return pData->hSel;
    case TVGN_DROPHILITE: return pData->hDrop;
    case TVGN_FIRSTVISIBLE:
      {
      std::vector<HTREEITEM> &v = VisibleList(pData);
      return (pData->iTop < (int)v.size()) ? v[pData->iTop] : NULL;
      }
    case TVGN_CHILD: return (!h || h == TVI_ROOT) ? pData->Root.pFirstChild : h->pFirstChild;
    }
  if (!ValidItem(pData, h)) return NULL;
  switch (nCode)
    {
    case TVGN_NEXT: return h->pNext;
    case TVGN_PREVIOUS: return h->pPrev;
    case TVGN_PARENT: return (h->pParent == &pData->Root) ? NULL : h->pParent;
    case TVGN_NEXTVISIBLE:
    case TVGN_PREVIOUSVISIBLE:
      {
      int iRow = RowOf(pData, h);
      std::vector<HTREEITEM> &v = VisibleList(pData);
      if (iRow < 0) return NULL;
      iRow += (nCode == TVGN_NEXTVISIBLE) ? 1 : -1;
      return (iRow >= 0 && iRow < (int)v.size()) ? v[iRow] : NULL;
      }
    }
  return NULL;
  }

HTREEITEM HitTest(HWND hWnd, TVData *pData, POINT pt, UINT *pFlags)
  {
  RECT rc = Client(hWnd);
  UINT nFlags = 0;
  if (pt.y < 0) nFlags |= TVHT_ABOVE;
  if (pt.y >= rc.bottom) nFlags |= TVHT_BELOW;
  if (pt.x < 0) nFlags |= TVHT_TOLEFT;
  if (pt.x >= rc.right) nFlags |= TVHT_TORIGHT;
  if (nFlags) { if (pFlags) *pFlags = nFlags; return NULL; }
  std::vector<HTREEITEM> &v = VisibleList(pData);
  int iRow = pData->iTop + pt.y / ItemHgt(pData);
  if (iRow < 0 || iRow >= (int)v.size()) { if (pFlags) *pFlags = TVHT_NOWHERE; return NULL; }
  HTREEITEM h = v[iRow];
  TVRects r = GetRects(hWnd, pData, h, iRow);
  DWORD dwStyle = Style(hWnd);
  RECT rcBtn = r.rcButton; InflateRect(&rcBtn, 2, 2);
  if ((dwStyle & TVS_HASBUTTONS) && HasChildren(h) && PtInRect(&rcBtn, pt)
      && (Level(h) > 0 || (dwStyle & TVS_LINESATROOT))) nFlags = TVHT_ONITEMBUTTON;
  else if (pt.x >= r.rcLabel.left && pt.x < r.rcLabel.right) nFlags = TVHT_ONITEMLABEL;
  else if (pt.x >= r.rcIcon.left && pt.x < r.rcIcon.right) nFlags = TVHT_ONITEMICON;
  else if (pt.x >= r.rcState.left && pt.x < r.rcState.right) nFlags = TVHT_ONITEMSTATEICON;
  else if (pt.x < r.rcState.left) nFlags = TVHT_ONITEMINDENT;
  else nFlags = TVHT_ONITEMRIGHT;
  if (pFlags) *pFlags = nFlags;
  return h;
  }

// Dotted lines (every other pixel), in device coordinates
void DotLineH(HDC hDC, int x1, int x2, int y, COLORREF cr)
  {
  for (int x = x1; x < x2; x++) if (((x + y) & 1) == 0) SetPixel(hDC, x, y, cr);
  }
void DotLineV(HDC hDC, int x, int y1, int y2, COLORREF cr)
  {
  for (int y = y1; y < y2; y++) if (((x + y) & 1) == 0) SetPixel(hDC, x, y, cr);
  }

void Paint(HWND hWnd, HDC hDC, TVData *pData)
  {
  DWORD dwStyle = Style(hWnd);
  std::vector<HTREEITEM> &v = VisibleList(pData);
  int iHgt = ItemHgt(pData), iPage = CountPerPage(hWnd, pData) + 1;
  COLORREF crLine = GetSysColor(COLOR_BTNSHADOW);
  BOOL fRootLines = (dwStyle & TVS_LINESATROOT) != 0;
  SetBkMode(hDC, TRANSPARENT);
  for (int iRow = pData->iTop; iRow < (int)v.size() && iRow < pData->iTop + iPage; iRow++)
    {
    HTREEITEM h = v[iRow];
    TVRects r = GetRects(hWnd, pData, h, iRow);
    int y = r.rcLine.top, ym = y + iHgt / 2;
    int iLevel = Level(h);
    BOOL fLevelLines = iLevel > 0 || fRootLines;
    // Lines: vertical lines of the ancestors that have later siblings, and this item's connector
    if (dwStyle & TVS_HASLINES)
      {
      int bx = (r.rcButton.left + r.rcButton.right) / 2;
      if (fLevelLines)
        {
        DotLineH(hDC, bx, r.rcState.left - 1, ym, crLine);
        int yTop = (h->pPrev || h->pParent != &pData->Root) ? y : ym;
        DotLineV(hDC, bx, yTop, h->pNext ? y + iHgt : ym + 1, crLine);
        }
      int x = bx;
      for (HTREEITEM p = h->pParent; p && p->pParent; p = p->pParent)
        {
        x -= pData->iIndent;
        if (p->pNext && (Level(p) > 0 || fRootLines)) DotLineV(hDC, x, y, y + iHgt, crLine);
        }
      }
    // Button
    if ((dwStyle & TVS_HASBUTTONS) && HasChildren(h) && fLevelLines)
      {
      RECT b = r.rcButton;
      FillRect(hDC, &b, GetSysColorBrush(COLOR_WINDOW));
      FrameRect(hDC, &b, GetSysColorBrush(COLOR_BTNSHADOW));
      RECT m = AfxRect(b.left + 2, ym, b.right - 2, ym + 1);
      FillRect(hDC, &m, GetSysColorBrush(COLOR_WINDOWTEXT));
      if (!(h->nState & TVIS_EXPANDED))
        {
        int cx = (b.left + b.right) / 2;
        RECT p = AfxRect(cx, b.top + 2, cx + 1, b.bottom - 2);
        FillRect(hDC, &p, GetSysColorBrush(COLOR_WINDOWTEXT));
        }
      }
    // State image and icon
    int iState = (int)((h->nState & TVIS_STATEIMAGEMASK) >> 12);
    if (pData->himlState && iState > 0)
      ImageList_Draw(pData->himlState, iState - 1, hDC, r.rcState.left, y + (iHgt - ImageSize(pData->himlState).cy) / 2, ILD_TRANSPARENT);
    BOOL fSel = h == pData->hSel;
    if (pData->himl)
      {
      int iImg = ItemImage(hWnd, h, fSel);
      if (iImg >= 0)
        ImageList_Draw(pData->himl, iImg, hDC, r.rcIcon.left, y + (iHgt - ImageSize(pData->himl).cy) / 2,
                       ILD_TRANSPARENT | (h->nState & TVIS_OVERLAYMASK) | ((h->nState & TVIS_CUT) ? ILD_BLEND50 : 0));
      }
    // Label
    BOOL fHilite = (fSel && (pData->fFocus || (dwStyle & TVS_SHOWSELALWAYS)) && !pData->hDrop) || h == pData->hDrop;
    BOOL fActive = pData->fFocus || h == pData->hDrop;
    std::string s = ItemText(hWnd, h);
    if (fHilite)
      {
      SetBkColor(hDC, GetSysColor(fActive ? COLOR_HIGHLIGHT : COLOR_BTNFACE));
      ExtTextOut(hDC, 0, 0, ETO_OPAQUE, &r.rcLabel, NULL, 0, NULL);
      }
    SetTextColor(hDC, GetSysColor(fHilite && fActive ? COLOR_HIGHLIGHTTEXT : COLOR_WINDOWTEXT));
    SelectObject(hDC, (h->nState & TVIS_BOLD) ? (HGDIOBJ)BoldFont(pData) : (pData->hFont ? (HGDIOBJ)pData->hFont : GetStockObject(DEFAULT_GUI_FONT)));
    RECT rcText = AfxRect(r.rcLabel.left + 2, y, r.rcLabel.right, y + iHgt);
    DrawText(hDC, s.c_str(), -1, &rcText, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_NOCLIP);
    if (fSel && pData->fFocus) DrawFocusRect(hDC, &r.rcLabel);
    }
  }

void Scroll(HWND hWnd, TVData *pData, int iBar, int iCode, int iThumb)
  {
  SCROLLINFO si;
  memset(&si, 0, sizeof(si));
  si.cbSize = sizeof(si); si.fMask = SIF_ALL;
  GetScrollInfo(hWnd, iBar, &si);
  int iLine = (iBar == SB_VERT) ? 1 : pData->iIndent;
  int iPos = si.nPos;
  switch (iCode)
    {
    case SB_LINEUP: iPos -= iLine; break;
    case SB_LINEDOWN: iPos += iLine; break;
    case SB_PAGEUP: iPos -= std::max(1, (int)si.nPage); break;
    case SB_PAGEDOWN: iPos += std::max(1, (int)si.nPage); break;
    case SB_THUMBPOSITION: case SB_THUMBTRACK: iPos = iThumb; break;
    case SB_TOP: iPos = si.nMin; break;
    case SB_BOTTOM: iPos = si.nMax; break;
    default: return;
    }
  if (iBar == SB_VERT) pData->iTop = iPos; else pData->iScrollX = iPos;
  Changed(hWnd, pData);
  }

TVSORTCB *g_pSort;
HWND g_hSortWnd;

void SortChildren(HWND hWnd, TVData *pData, HTREEITEM hParent, TVSORTCB *pSort)
  {
  std::vector<HTREEITEM> Children;
  for (HTREEITEM c = hParent->pFirstChild; c; c = c->pNext) Children.push_back(c);
  TVSORTCB *pOld = g_pSort; HWND hOld = g_hSortWnd;
  g_pSort = pSort; g_hSortWnd = hWnd;
  std::stable_sort(Children.begin(), Children.end(), [](HTREEITEM a, HTREEITEM b)
    {
    if (g_pSort) return g_pSort->lpfnCompare(a->lParam, b->lParam, g_pSort->lParam) < 0;
    return _stricmp(ItemText(g_hSortWnd, a).c_str(), ItemText(g_hSortWnd, b).c_str()) < 0;
    });
  g_pSort = pOld; g_hSortWnd = hOld;
  hParent->pFirstChild = NULL;
  HTREEITEM hPrev = NULL;
  for (HTREEITEM c : Children) { c->pPrev = c->pNext = NULL; LinkAfter(hParent, hPrev, c); hPrev = c; }
  Changed(hWnd, pData);
  }

} // namespace

LRESULT CALLBACK AfxTreeViewProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  TVData *pData = GetData(hWnd);
  switch (nMsg)
    {
    case WM_NCCREATE:
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_DESTROY:
      while (pData->Root.pFirstChild) DeleteTree(hWnd, pData, pData->Root.pFirstChild);
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_NCDESTROY:
      while (pData->Root.pFirstChild)
        {
        // Without notifications at this point
        HTREEITEM h = pData->Root.pFirstChild;
        while (h->pFirstChild) h = h->pFirstChild;
        Unlink(h);
        delete h;
        }
      if (pData->hBoldFont) DeleteObject(pData->hBoldFont);
      delete pData;
      AfxSetCtrlData(hWnd, NULL);
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_SETFONT:
      pData->hFont = (HFONT)wParam;
      if (pData->hBoldFont) { DeleteObject(pData->hBoldFont); pData->hBoldFont = NULL; }
      Changed(hWnd, pData);
      return 0;
    case WM_GETFONT:
      return (LRESULT)pData->hFont;
    case WM_SIZE:
    case WM_STYLECHANGED:
      Changed(hWnd, pData);
      return 0;
    case WM_ERASEBKGND:
      {
      RECT rc = Client(hWnd);
      FillRect((HDC)wParam, &rc, GetSysColorBrush(COLOR_WINDOW));
      return TRUE;
      }
    case WM_PAINT:
      {
      if (wParam) { Paint(hWnd, (HDC)wParam, pData); return 0; }
      PAINTSTRUCT ps;
      HDC hDC = BeginPaint(hWnd, &ps);
      Paint(hWnd, hDC, pData);
      EndPaint(hWnd, &ps);
      return 0;
      }
    case WM_SETFOCUS:
    case WM_KILLFOCUS:
      pData->fFocus = nMsg == WM_SETFOCUS;
      InvalidateRect(hWnd, NULL, TRUE);
      AfxNotifyCode(hWnd, pData->fFocus ? NM_SETFOCUS : NM_KILLFOCUS);
      return 0;
    case WM_GETDLGCODE:
      return DLGC_WANTARROWS | DLGC_WANTCHARS;
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
      {
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      SetFocus(hWnd);
      UINT nFlags;
      HTREEITEM h = HitTest(hWnd, pData, pt, &nFlags);
      if (h && (nFlags & TVHT_ONITEMBUTTON)) { Expand(hWnd, pData, h, TVE_TOGGLE, TRUE); return 0; }
      if (h && (nFlags & (TVHT_ONITEMLABEL | TVHT_ONITEMICON | TVHT_ONITEMSTATEICON)))
        SelectCaret(hWnd, pData, h, TVC_BYMOUSE);
      if (nMsg == WM_LBUTTONDBLCLK)
        {
        if (!AfxNotifyCode(hWnd, NM_DBLCLK) && h && (nFlags & (TVHT_ONITEMLABEL | TVHT_ONITEMICON)))
          Expand(hWnd, pData, h, TVE_TOGGLE, TRUE);
        }
      else AfxNotifyCode(hWnd, NM_CLICK);
      return 0;
      }
    case WM_RBUTTONDOWN:
      SetFocus(hWnd);
      AfxNotifyCode(hWnd, NM_RCLICK);
      return 0;
    case WM_RBUTTONDBLCLK:
      AfxNotifyCode(hWnd, NM_RDBLCLK);
      return 0;
    case WM_KEYDOWN:
      {
      NMTVKEYDOWN nm;
      memset(&nm, 0, sizeof(nm));
      nm.wVKey = (WORD)wParam; nm.flags = (UINT)lParam;
      AfxSendNotify(hWnd, TVN_KEYDOWN, &nm.hdr);
      std::vector<HTREEITEM> &v = VisibleList(pData);
      if (v.empty()) return 0;
      HTREEITEM h = pData->hSel;
      int iRow = h ? RowOf(pData, h) : -1, iPage = std::max(1, CountPerPage(hWnd, pData) - 1);
      auto Go = [&](int i) { i = std::max(0, std::min(i, (int)v.size() - 1)); SelectCaret(hWnd, pData, VisibleList(pData)[i], TVC_BYKEYBOARD); };
      switch (wParam)
        {
        case VK_UP: Go(iRow < 0 ? 0 : iRow - 1); break;
        case VK_DOWN: Go(iRow + 1); break;
        case VK_HOME: Go(0); break;
        case VK_END: Go((int)v.size() - 1); break;
        case VK_PRIOR: Go(iRow - iPage); break;
        case VK_NEXT: Go(iRow + iPage); break;
        case VK_LEFT:
          if (!h) break;
          if ((h->nState & TVIS_EXPANDED) && HasChildren(h)) Expand(hWnd, pData, h, TVE_COLLAPSE, TRUE);
          else if (h->pParent && h->pParent != &pData->Root) SelectCaret(hWnd, pData, h->pParent, TVC_BYKEYBOARD);
          break;
        case VK_RIGHT:
          if (!h) break;
          if (!(h->nState & TVIS_EXPANDED) && HasChildren(h)) Expand(hWnd, pData, h, TVE_EXPAND, TRUE);
          else if (h->pFirstChild) SelectCaret(hWnd, pData, h->pFirstChild, TVC_BYKEYBOARD);
          break;
        case VK_ADD: if (h) Expand(hWnd, pData, h, TVE_EXPAND, TRUE); break;
        case VK_SUBTRACT: if (h) Expand(hWnd, pData, h, TVE_COLLAPSE, TRUE); break;
        case VK_MULTIPLY:
          if (h)
            {
            // Expand the whole branch
            std::vector<HTREEITEM> Stack(1, h);
            while (!Stack.empty())
              {
              HTREEITEM t = Stack.back(); Stack.pop_back();
              if (HasChildren(t)) Expand(hWnd, pData, t, TVE_EXPAND, TRUE);
              for (HTREEITEM c = t->pFirstChild; c; c = c->pNext) Stack.push_back(c);
              }
            }
          break;
        case VK_RETURN: AfxNotifyCode(hWnd, NM_RETURN); break;
        }
      return 0;
      }
    case WM_VSCROLL:
    case WM_HSCROLL:
      Scroll(hWnd, pData, nMsg == WM_VSCROLL ? SB_VERT : SB_HORZ, LOWORD(wParam), (short)HIWORD(wParam));
      return 0;
    case WM_MOUSEWHEEL:
      for (int k = 0; k < 3; k++) Scroll(hWnd, pData, SB_VERT, (short)HIWORD(wParam) > 0 ? SB_LINEUP : SB_LINEDOWN, 0);
      return 0;

    case TVM_INSERTITEM:
      return (LRESULT)InsertItem(hWnd, pData, (const TVINSERTSTRUCT*)lParam);
    case TVM_DELETEITEM:
      {
      HTREEITEM h = (HTREEITEM)lParam;
      if (h == TVI_ROOT || !h)
        {
        while (pData->Root.pFirstChild) DeleteTree(hWnd, pData, pData->Root.pFirstChild);
        pData->hSel = pData->hDrop = NULL;
        pData->iTop = pData->iScrollX = 0;
        }
      else
        {
        if (!ValidItem(pData, h)) return FALSE;
        // The selection moves on if it is in the deleted branch
        BOOL fSelInside = FALSE;
        for (HTREEITEM p = pData->hSel; p; p = p->pParent) if (p == h) { fSelInside = TRUE; break; }
        if (fSelInside)
          {
          HTREEITEM hNew = h->pNext ? h->pNext : (h->pPrev ? h->pPrev : (h->pParent != &pData->Root ? h->pParent : NULL));
          SelectCaret(hWnd, pData, hNew, TVC_UNKNOWN);
          }
        DeleteTree(hWnd, pData, h);
        }
      Changed(hWnd, pData);
      return TRUE;
      }
    case TVM_EXPAND:
      return Expand(hWnd, pData, (HTREEITEM)lParam, (UINT)wParam, TRUE);
    case TVM_GETITEMRECT:
      {
      RECT *prc = (RECT*)lParam;
      if (!prc) return FALSE;
      HTREEITEM h = *(HTREEITEM*)prc;
      if (!ValidItem(pData, h) || !IsVisible(h)) return FALSE;
      int iRow = RowOf(pData, h);
      if (iRow < 0) return FALSE;
      TVRects r = GetRects(hWnd, pData, h, iRow);
      *prc = wParam ? r.rcLabel : r.rcLine;
      return TRUE;
      }
    case TVM_GETCOUNT:
      return pData->iCount;
    case TVM_GETINDENT:
      return pData->iIndent;
    case TVM_SETINDENT:
      pData->iIndent = std::max((int)wParam, 6);
      Changed(hWnd, pData);
      return 0;
    case TVM_GETIMAGELIST:
      return (LRESULT)(wParam == TVSIL_STATE ? pData->himlState : pData->himl);
    case TVM_SETIMAGELIST:
      {
      HIMAGELIST &himl = (wParam == TVSIL_STATE) ? pData->himlState : pData->himl;
      HIMAGELIST himlOld = himl;
      himl = (HIMAGELIST)lParam;
      Changed(hWnd, pData);
      return (LRESULT)himlOld;
      }
    case TVM_GETNEXTITEM:
      return (LRESULT)NextItem(hWnd, pData, (HTREEITEM)lParam, (UINT)wParam);
    case TVM_SELECTITEM:
      {
      HTREEITEM h = (HTREEITEM)lParam;
      switch (wParam)
        {
        case TVGN_CARET: return SelectCaret(hWnd, pData, h, TVC_UNKNOWN);
        case TVGN_DROPHILITE:
          if (pData->hDrop) pData->hDrop->nState &= ~TVIS_DROPHILITED;
          pData->hDrop = h;
          if (h) h->nState |= TVIS_DROPHILITED;
          InvalidateRect(hWnd, NULL, TRUE);
          return TRUE;
        case TVGN_FIRSTVISIBLE:
          {
          if (!h) return FALSE;
          EnsureVisible(hWnd, pData, h);
          int iRow = RowOf(pData, h);
          if (iRow >= 0) pData->iTop = iRow;
          Changed(hWnd, pData);
          return TRUE;
          }
        }
      return FALSE;
      }
    case TVM_GETITEM:
      return GetItem(hWnd, pData, (TVITEM*)lParam);
    case TVM_SETITEM:
      return SetItem(hWnd, pData, (const TVITEM*)lParam);
    case TVM_EDITLABEL:
    case TVM_GETEDITCONTROL:
    case TVM_CREATEDRAGIMAGE:
    case TVM_ENDEDITLABELNOW:
      return 0;
    case TVM_GETVISIBLECOUNT:
      return CountPerPage(hWnd, pData);
    case TVM_HITTEST:
      {
      TVHITTESTINFO *pInfo = (TVHITTESTINFO*)lParam;
      if (!pInfo) return 0;
      pInfo->hItem = HitTest(hWnd, pData, pInfo->pt, &pInfo->flags);
      return (LRESULT)pInfo->hItem;
      }
    case TVM_SORTCHILDREN:
      {
      HTREEITEM h = (HTREEITEM)lParam;
      SortChildren(hWnd, pData, (!h || h == TVI_ROOT) ? &pData->Root : h, NULL);
      return TRUE;
      }
    case TVM_SORTCHILDRENCB:
      {
      TVSORTCB *pSort = (TVSORTCB*)lParam;
      if (!pSort || !pSort->lpfnCompare) return FALSE;
      HTREEITEM h = pSort->hParent;
      SortChildren(hWnd, pData, (!h || h == TVI_ROOT) ? &pData->Root : h, pSort);
      return TRUE;
      }
    case TVM_ENSUREVISIBLE:
      {
      HTREEITEM h = (HTREEITEM)lParam;
      if (!ValidItem(pData, h)) return FALSE;
      EnsureVisible(hWnd, pData, h);
      return TRUE;
      }
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }
