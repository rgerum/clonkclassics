/* Port: the LISTBOX window class and the combo box drop-down (package A) */

/* Single, multiple and extended selection, sorting (LBS_SORT, by
   WM_COMPAREITEM for owner-drawn lists without strings), owner-drawn
   fixed and variable lists (WM_MEASUREITEM, WM_DRAWITEM, WM_DELETEITEM),
   multi-column lists, tab stops, the vertical scroll bar, keyboard and
   mouse, LBS_WANTKEYBOARDINPUT and the LB_ messages. "ComboLBox" is the
   same list in a popup window that a combo box drops down: it draws and
   notifies on behalf of the combo box. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

#include <algorithm>

namespace
  {
  struct LBItem
    {
    std::string strText;
    DWORD_PTR dwData;
    BOOL fSel;
    int iHeight;
    };

  struct ListData
    {
    std::vector<LBItem> Items;
    int iTop;           // the first visible item
    int iCaret;         // the focus item
    int iAnchor;        // extended selection anchor
    int iCurSel;        // single selection
    int iItemHeight;
    int iColumnWidth;
    int iHorzExtent;
    std::vector<int> TabStops; // dialog units
    BOOL fFocus;
    BOOL fCapture;
    HWND hCombo;        // ComboLBox: the combo box it belongs to
    BOOL fNoRedraw;
    };

  ListData *Data(HWND hWnd) { return (ListData*)AfxGetCtrlData(hWnd); }
  DWORD Style(HWND hWnd) { return hWnd->dwStyle; }
  BOOL IsOwnerDraw(HWND hWnd) { return (Style(hWnd) & (LBS_OWNERDRAWFIXED | LBS_OWNERDRAWVARIABLE)) != 0; }
  BOOL HasStrings(HWND hWnd) { return !IsOwnerDraw(hWnd) || (Style(hWnd) & LBS_HASSTRINGS); }
  BOOL IsMultiSel(HWND hWnd) { return (Style(hWnd) & (LBS_MULTIPLESEL | LBS_EXTENDEDSEL)) != 0; }
  BOOL IsVariable(HWND hWnd) { return (Style(hWnd) & LBS_OWNERDRAWVARIABLE) != 0; }
  BOOL IsMultiColumn(HWND hWnd) { return (Style(hWnd) & LBS_MULTICOLUMN) != 0; }
  }

//==================================================================================
// Owner (combo box drop-downs notify for their combo box)
//==================================================================================

static HWND NotifyParent(HWND hWnd)
  {
  ListData *pData = Data(hWnd);
  if (pData->hCombo && AfxIsLiveWindow(pData->hCombo)) return pData->hCombo->pParent;
  return hWnd->pParent ? hWnd->pParent : hWnd->pOwner;
  }

static UINT NotifyID(HWND hWnd)
  {
  ListData *pData = Data(hWnd);
  if (pData->hCombo && AfxIsLiveWindow(pData->hCombo)) return (UINT)pData->hCombo->nID;
  return (UINT)hWnd->nID;
  }

static HWND NotifyItemWnd(HWND hWnd)
  {
  ListData *pData = Data(hWnd);
  if (pData->hCombo && AfxIsLiveWindow(pData->hCombo)) return pData->hCombo;
  return hWnd;
  }

static UINT ODType(HWND hWnd)
  {
  return Data(hWnd)->hCombo ? ODT_COMBOBOX : ODT_LISTBOX;
  }

// LBN_ notifications: to the parent (with LBS_NOTIFY), or to the combo box
static void Notify(HWND hWnd, UINT nCode)
  {
  ListData *pData = Data(hWnd);
  if (pData->hCombo)
    {
    if (AfxIsLiveWindow(pData->hCombo))
      SendMessage(pData->hCombo, WM_COMMAND, MAKEWPARAM(hWnd->nID, nCode), (LPARAM)hWnd);
    return;
    }
  if (!(Style(hWnd) & LBS_NOTIFY)) return;
  AfxSendCommand(hWnd, nCode);
  }

//==================================================================================
// Geometry
//==================================================================================

static int ItemHeight(HWND hWnd, int i)
  {
  ListData *pData = Data(hWnd);
  if (IsVariable(hWnd) && i >= 0 && i < (int)pData->Items.size()) return pData->Items[i].iHeight;
  return pData->iItemHeight;
  }

static int ClientHeight(HWND hWnd)
  {
  RECT rc;
  GetClientRect(hWnd, &rc);
  return rc.bottom - rc.top;
  }

static int ClientWidth(HWND hWnd)
  {
  RECT rc;
  GetClientRect(hWnd, &rc);
  return rc.right - rc.left;
  }

static int RowsPerColumn(HWND hWnd)
  {
  return std::max(1, ClientHeight(hWnd) / std::max(Data(hWnd)->iItemHeight, 1));
  }

// Items that are fully visible from iTop
static int VisibleCount(HWND hWnd)
  {
  ListData *pData = Data(hWnd);
  if (IsMultiColumn(hWnd))
    return RowsPerColumn(hWnd) * std::max(1, ClientWidth(hWnd) / std::max(pData->iColumnWidth, 1));
  if (!IsVariable(hWnd)) return std::max(1, ClientHeight(hWnd) / std::max(pData->iItemHeight, 1));
  int h = ClientHeight(hWnd), n = 0, y = 0;
  for (int i = pData->iTop; i < (int)pData->Items.size(); i++)
    {
    y += ItemHeight(hWnd, i);
    if (y > h) break;
    n++;
    }
  return std::max(n, 1);
  }

static BOOL ItemRect(HWND hWnd, int i, RECT &rc)
  {
  ListData *pData = Data(hWnd);
  SetRectEmpty(&rc);
  if (i < 0 || i >= (int)pData->Items.size()) return FALSE;
  if (IsMultiColumn(hWnd))
    {
    int iRows = RowsPerColumn(hWnd);
    int iCol = (i - pData->iTop) >= 0 ? (i - pData->iTop) / iRows : -1 - (pData->iTop - i - 1) / iRows;
    int iRow = ((i - pData->iTop) % iRows + iRows) % iRows;
    SetRect(&rc, iCol * pData->iColumnWidth, iRow * pData->iItemHeight, (iCol + 1) * pData->iColumnWidth, (iRow + 1) * pData->iItemHeight);
    return TRUE;
    }
  int y = 0;
  if (i >= pData->iTop) for (int k = pData->iTop; k < i; k++) y += ItemHeight(hWnd, k);
  else for (int k = i; k < pData->iTop; k++) y -= ItemHeight(hWnd, k);
  SetRect(&rc, 0, y, ClientWidth(hWnd), y + ItemHeight(hWnd, i));
  return TRUE;
  }

static int ItemFromPoint(HWND hWnd, POINT pt, BOOL *pfOutside)
  {
  ListData *pData = Data(hWnd);
  int n = (int)pData->Items.size();
  if (pfOutside) *pfOutside = FALSE;
  if (!n) { if (pfOutside) *pfOutside = TRUE; return 0; }
  if (IsMultiColumn(hWnd))
    {
    int iRows = RowsPerColumn(hWnd);
    int iCol = std::max(0, (int)pt.x) / std::max(pData->iColumnWidth, 1);
    int iRow = std::max(0, std::min((int)pt.y / std::max(pData->iItemHeight, 1), iRows - 1));
    int i = pData->iTop + iCol * iRows + iRow;
    if (i >= n) { if (pfOutside) *pfOutside = TRUE; i = n - 1; }
    return i;
    }
  if (pt.y < 0) { if (pfOutside) *pfOutside = TRUE; return std::max(0, pData->iTop - 1); }
  int y = 0;
  for (int i = pData->iTop; i < n; i++)
    {
    y += ItemHeight(hWnd, i);
    if (pt.y < y) return i;
    }
  if (pfOutside) *pfOutside = TRUE;
  return n - 1;
  }

static void UpdateScrollBar(HWND hWnd)
  {
  ListData *pData = Data(hWnd);
  if (IsMultiColumn(hWnd))
    {
    if (!(Style(hWnd) & WS_HSCROLL)) return;
    int iRows = RowsPerColumn(hWnd);
    SCROLLINFO si = { sizeof(si), SIF_RANGE | SIF_PAGE | SIF_POS, 0, 0, 0, 0, 0 };
    si.nMax = std::max(0, ((int)pData->Items.size() + iRows - 1) / iRows - 1);
    si.nPage = (UINT)std::max(1, ClientWidth(hWnd) / std::max(pData->iColumnWidth, 1));
    si.nPos = pData->iTop / iRows;
    if (Style(hWnd) & LBS_DISABLENOSCROLL) si.fMask |= SIF_DISABLENOSCROLL;
    SetScrollInfo(hWnd, SB_HORZ, &si, TRUE);
    return;
    }
  if (!(Style(hWnd) & WS_VSCROLL) && !(hWnd->pClass && AfxStrEqualNoCase(hWnd->pClass->strName.c_str(), "ComboLBox"))) return;
  SCROLLINFO si = { sizeof(si), SIF_RANGE | SIF_PAGE | SIF_POS, 0, 0, 0, 0, 0 };
  si.nMax = std::max(0, (int)pData->Items.size() - 1);
  si.nPage = (UINT)VisibleCount(hWnd);
  si.nPos = pData->iTop;
  if (Style(hWnd) & LBS_DISABLENOSCROLL) si.fMask |= SIF_DISABLENOSCROLL;
  SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
  }

static void Redraw(HWND hWnd)
  {
  if (Data(hWnd)->fNoRedraw) return;
  InvalidateRect(hWnd, NULL, TRUE);
  }

static void SetTop(HWND hWnd, int iTop)
  {
  ListData *pData = Data(hWnd);
  int n = (int)pData->Items.size();
  int iMaxTop = 0;
  if (IsMultiColumn(hWnd))
    {
    int iRows = RowsPerColumn(hWnd);
    iTop = (std::max(0, iTop) / iRows) * iRows;
    iMaxTop = std::max(0, n - 1) / iRows * iRows;
    }
  else
    {
    // The last page ends with the last item
    int h = ClientHeight(hWnd), y = 0;
    iMaxTop = n;
    while (iMaxTop > 0 && y + ItemHeight(hWnd, iMaxTop - 1) <= h) { y += ItemHeight(hWnd, iMaxTop - 1); iMaxTop--; }
    }
  iTop = std::max(0, std::min(iTop, iMaxTop));
  if (iTop == pData->iTop) return;
  pData->iTop = iTop;
  UpdateScrollBar(hWnd);
  Redraw(hWnd);
  }

static void EnsureVisible(HWND hWnd, int i)
  {
  ListData *pData = Data(hWnd);
  if (i < 0 || i >= (int)pData->Items.size()) return;
  if (i < pData->iTop) { SetTop(hWnd, i); return; }
  if (IsMultiColumn(hWnd))
    {
    int nVis = VisibleCount(hWnd), iRows = RowsPerColumn(hWnd);
    if (i >= pData->iTop + nVis) SetTop(hWnd, (i / iRows) * iRows - nVis + iRows);
    return;
    }
  // Scroll until the item is fully visible
  int h = ClientHeight(hWnd);
  for (int iGuard = 0; iGuard < 100000; iGuard++)
    {
    int y = 0;
    for (int k = pData->iTop; k <= i; k++) y += ItemHeight(hWnd, k);
    if (y <= h || pData->iTop >= i) break;
    pData->iTop++;
    }
  UpdateScrollBar(hWnd);
  Redraw(hWnd);
  }

// Shows or hides the vertical scroll bar as the item count needs it
static void CheckScrollBar(HWND hWnd)
  {
  UpdateScrollBar(hWnd);
  }

//==================================================================================
// Items
//==================================================================================

static void MeasureItem(HWND hWnd, int i)
  {
  ListData *pData = Data(hWnd);
  MEASUREITEMSTRUCT mis;
  mis.CtlType = ODType(hWnd);
  mis.CtlID = NotifyID(hWnd);
  mis.itemID = (UINT)i;
  mis.itemWidth = (UINT)ClientWidth(hWnd);
  mis.itemHeight = (UINT)pData->iItemHeight;
  mis.itemData = (i >= 0 && i < (int)pData->Items.size()) ? pData->Items[i].dwData : 0;
  HWND hParent = NotifyParent(hWnd);
  if (hParent) SendMessage(hParent, WM_MEASUREITEM, mis.CtlID, (LPARAM)&mis);
  if (i >= 0 && i < (int)pData->Items.size()) pData->Items[i].iHeight = std::max<int>((int)mis.itemHeight, 1);
  else pData->iItemHeight = std::max<int>((int)mis.itemHeight, 1);
  }

static int CompareItems(HWND hWnd, const LBItem &a, int iIndexA, const LBItem &b, int iIndexB)
  {
  if (HasStrings(hWnd)) return lstrcmpi(a.strText.c_str(), b.strText.c_str());
  COMPAREITEMSTRUCT cis;
  cis.CtlType = ODType(hWnd);
  cis.CtlID = NotifyID(hWnd);
  cis.hwndItem = NotifyItemWnd(hWnd);
  cis.itemID1 = (UINT)iIndexA;
  cis.itemData1 = a.dwData;
  cis.itemID2 = (UINT)iIndexB;
  cis.itemData2 = b.dwData;
  cis.dwLocaleId = 0;
  HWND hParent = NotifyParent(hWnd);
  return hParent ? (int)SendMessage(hParent, WM_COMPAREITEM, cis.CtlID, (LPARAM)&cis) : 0;
  }

static int InsertItem(HWND hWnd, int iIndex, LPARAM lParam, BOOL fSorted)
  {
  ListData *pData = Data(hWnd);
  LBItem item;
  item.fSel = FALSE;
  item.iHeight = pData->iItemHeight;
  if (HasStrings(hWnd))
    {
    item.strText = lParam ? (const char*)lParam : "";
    item.dwData = 0;
    }
  else item.dwData = (DWORD_PTR)lParam;
  int n = (int)pData->Items.size();
  if (fSorted && (Style(hWnd) & LBS_SORT))
    {
    iIndex = n;
    for (int i = 0; i < n; i++)
      if (CompareItems(hWnd, item, -1, pData->Items[i], i) < 0) { iIndex = i; break; }
    }
  else if (iIndex < 0 || iIndex > n) iIndex = n;
  pData->Items.insert(pData->Items.begin() + iIndex, item);
  // Indexes after the new item move on
  if (pData->iCurSel >= iIndex) pData->iCurSel++;
  if (pData->iCaret >= iIndex && n > 0) pData->iCaret++;
  if (pData->iAnchor >= iIndex && n > 0) pData->iAnchor++;
  if (IsVariable(hWnd)) MeasureItem(hWnd, iIndex);
  CheckScrollBar(hWnd);
  Redraw(hWnd);
  return iIndex;
  }

static void DeleteItemNotify(HWND hWnd, int i)
  {
  ListData *pData = Data(hWnd);
  if (!IsOwnerDraw(hWnd) && !(Style(hWnd) & LBS_HASSTRINGS) && !pData->hCombo) return;
  if (!IsOwnerDraw(hWnd)) return;
  DELETEITEMSTRUCT dis;
  dis.CtlType = ODType(hWnd);
  dis.CtlID = NotifyID(hWnd);
  dis.itemID = (UINT)i;
  dis.hwndItem = NotifyItemWnd(hWnd);
  dis.itemData = pData->Items[i].dwData;
  HWND hParent = NotifyParent(hWnd);
  if (hParent) SendMessage(hParent, WM_DELETEITEM, dis.CtlID, (LPARAM)&dis);
  }

static int DeleteItem(HWND hWnd, int i)
  {
  ListData *pData = Data(hWnd);
  if (i < 0 || i >= (int)pData->Items.size()) return LB_ERR;
  DeleteItemNotify(hWnd, i);
  if (!AfxIsLiveWindow(hWnd)) return LB_ERR;
  pData->Items.erase(pData->Items.begin() + i);
  if (pData->iCurSel == i) pData->iCurSel = -1;
  else if (pData->iCurSel > i) pData->iCurSel--;
  if (pData->iCaret > i || pData->iCaret >= (int)pData->Items.size()) pData->iCaret = std::max(0, pData->iCaret - 1);
  if (pData->iAnchor > i) pData->iAnchor--;
  if (pData->iTop > 0 && pData->iTop >= (int)pData->Items.size()) pData->iTop = std::max(0, (int)pData->Items.size() - 1);
  CheckScrollBar(hWnd);
  SetTop(hWnd, pData->iTop);
  Redraw(hWnd);
  return (int)pData->Items.size();
  }

static void ResetContent(HWND hWnd)
  {
  ListData *pData = Data(hWnd);
  for (int i = (int)pData->Items.size() - 1; i >= 0; i--) DeleteItemNotify(hWnd, i);
  if (!AfxIsLiveWindow(hWnd)) return;
  pData->Items.clear();
  pData->iTop = 0;
  pData->iCaret = 0;
  pData->iAnchor = 0;
  pData->iCurSel = -1;
  CheckScrollBar(hWnd);
  Redraw(hWnd);
  }

// LB_FINDSTRING (prefix) and LB_FINDSTRINGEXACT, case-insensitive, after iStart, wrapping
static int FindString(HWND hWnd, int iStart, LPCSTR lpsz, BOOL fExact)
  {
  ListData *pData = Data(hWnd);
  int n = (int)pData->Items.size();
  if (!n) return LB_ERR;
  if (iStart < -1 || iStart >= n) iStart = -1;
  for (int k = 1; k <= n; k++)
    {
    int i = (iStart + k) % n;
    const LBItem &item = pData->Items[i];
    if (!HasStrings(hWnd))
      {
      // Owner-drawn without strings: the item data is compared
      if (item.dwData == (DWORD_PTR)lpsz) return i;
      continue;
      }
    if (!lpsz) continue;
    if (fExact) { if (AfxStrEqualNoCase(item.strText.c_str(), lpsz)) return i; }
    else
      {
      size_t nLen = strlen(lpsz);
      if (item.strText.size() >= nLen)
        {
        std::string prefix = item.strText.substr(0, nLen);
        if (AfxStrEqualNoCase(prefix.c_str(), lpsz)) return i;
        }
      }
    }
  return LB_ERR;
  }

//==================================================================================
// Selection
//==================================================================================

static void SetCurSel(HWND hWnd, int i)
  {
  ListData *pData = Data(hWnd);
  if (i >= (int)pData->Items.size()) i = -1;
  if (pData->iCurSel == i) return;
  pData->iCurSel = i;
  if (i >= 0) { pData->iCaret = i; pData->iAnchor = i; }
  Redraw(hWnd);
  }

static void SelectRange(HWND hWnd, int iFrom, int iTo, BOOL fSel)
  {
  ListData *pData = Data(hWnd);
  if (iFrom > iTo) std::swap(iFrom, iTo);
  for (int i = std::max(iFrom, 0); i <= iTo && i < (int)pData->Items.size(); i++) pData->Items[i].fSel = fSel;
  Redraw(hWnd);
  }

static BOOL IsSelected(HWND hWnd, int i)
  {
  ListData *pData = Data(hWnd);
  if (i < 0 || i >= (int)pData->Items.size()) return FALSE;
  return IsMultiSel(hWnd) ? pData->Items[i].fSel : i == pData->iCurSel;
  }

// A click or key on item i: the selection as the style wants it
static void ClickItem(HWND hWnd, int i, BOOL fShift, BOOL fCtrl, BOOL fToggle)
  {
  ListData *pData = Data(hWnd);
  if (i < 0 || i >= (int)pData->Items.size()) return;
  if (Style(hWnd) & LBS_NOSEL)
    {
    // Nothing is selected; the focus rect moves
    pData->iCaret = i;
    Redraw(hWnd);
    return;
    }
  if (!IsMultiSel(hWnd))
    {
    if (pData->iCurSel != i)
      {
      SetCurSel(hWnd, i);
      Notify(hWnd, LBN_SELCHANGE);
      }
    pData->iCaret = i;
    return;
    }
  if (Style(hWnd) & LBS_MULTIPLESEL)
    {
    if (fToggle) { pData->Items[i].fSel = !pData->Items[i].fSel; Notify(hWnd, LBN_SELCHANGE); }
    pData->iCaret = i;
    Redraw(hWnd);
    return;
    }
  // LBS_EXTENDEDSEL
  if (fShift)
    {
    if (!fCtrl) for (LBItem &item : pData->Items) item.fSel = FALSE;
    SelectRange(hWnd, pData->iAnchor, i, TRUE);
    }
  else if (fCtrl)
    {
    if (fToggle) pData->Items[i].fSel = !pData->Items[i].fSel;
    pData->iAnchor = i;
    }
  else
    {
    for (LBItem &item : pData->Items) item.fSel = FALSE;
    pData->Items[i].fSel = TRUE;
    pData->iAnchor = i;
    }
  pData->iCaret = i;
  Redraw(hWnd);
  Notify(hWnd, LBN_SELCHANGE);
  }

//==================================================================================
// Painting
//==================================================================================

static void DrawItemText(HWND hWnd, HDC hDC, const LBItem &item, const RECT &rc)
  {
  ListData *pData = Data(hWnd);
  RECT rcText = rc;
  rcText.left += 2;
  if ((Style(hWnd) & LBS_USETABSTOPS) && item.strText.find('\t') != std::string::npos)
    {
    // Tab stops in dialog units (default every 8 characters = 32 units)
    std::vector<int> stops;
    if (pData->TabStops.empty()) for (int k = 1; k < 32; k++) stops.push_back(k * 32);
    else if (pData->TabStops.size() == 1) for (int k = 1; k < 32; k++) stops.push_back(k * pData->TabStops[0]);
    else stops = pData->TabStops;
    int x = rcText.left;
    size_t iPos = 0, iTab = 0;
    for (;;)
      {
      size_t iEnd = item.strText.find('\t', iPos);
      std::string part = item.strText.substr(iPos, iEnd == std::string::npos ? std::string::npos : iEnd - iPos);
      AfxDrawTextLine(hDC, x, rc.top, part.c_str(), (int)part.size(), &rc);
      if (iEnd == std::string::npos) break;
      // The next tab stop after the text
      SIZE size = { 0, 0 };
      AfxTextExtent(AfxWindowFont(hWnd), part.c_str(), (int)part.size(), &size);
      int xEnd = x + size.cx;
      while (iTab < stops.size() && rcText.left + stops[iTab] * AFX_DLGBASEX / 4 <= xEnd) iTab++;
      x = iTab < stops.size() ? rcText.left + stops[iTab] * AFX_DLGBASEX / 4 : xEnd + 8;
      iPos = iEnd + 1;
      }
    return;
    }
  AfxDrawTextLine(hDC, rcText.left, rc.top, item.strText.c_str(), (int)item.strText.size(), &rc);
  }

static void PaintItem(HWND hWnd, HDC hDC, int i, const RECT &rc, UINT nAction)
  {
  ListData *pData = Data(hWnd);
  const LBItem &item = pData->Items[i];
  BOOL fSel = IsSelected(hWnd, i);
  BOOL fFocus = pData->fFocus && i == pData->iCaret;
  if (pData->hCombo && !pData->fFocus) fFocus = FALSE;
  if (IsOwnerDraw(hWnd))
    {
    DRAWITEMSTRUCT dis;
    dis.CtlType = ODType(hWnd);
    dis.CtlID = NotifyID(hWnd);
    dis.itemID = (UINT)i;
    dis.itemAction = nAction;
    dis.itemState = (fSel ? ODS_SELECTED : 0) | (fFocus ? ODS_FOCUS : 0) | ((Style(hWnd) & WS_DISABLED) ? ODS_DISABLED : 0);
    dis.hwndItem = NotifyItemWnd(hWnd);
    dis.hDC = hDC;
    dis.rcItem = rc;
    dis.itemData = item.dwData;
    HWND hParent = NotifyParent(hWnd);
    if (hParent) SendMessage(hParent, WM_DRAWITEM, dis.CtlID, (LPARAM)&dis);
    return;
    }
  COLORREF crText = GetTextColor(hDC);
  if (fSel)
    {
    AfxFillSysColor(hDC, rc, COLOR_HIGHLIGHT);
    SetTextColor(hDC, AfxSysColorRef(COLOR_HIGHLIGHTTEXT));
    }
  else if (Style(hWnd) & WS_DISABLED) SetTextColor(hDC, AfxSysColorRef(COLOR_GRAYTEXT));
  DrawItemText(hWnd, hDC, item, rc);
  SetTextColor(hDC, crText);
  if (fFocus) DrawFocusRect(hDC, &rc);
  }

static void Paint(HWND hWnd, HDC hDC)
  {
  ListData *pData = Data(hWnd);
  RECT rcClient;
  GetClientRect(hWnd, &rcClient);
  HBRUSH hbr;
  if (pData->hCombo)
    {
    // The drop-down asks for the colours of its combo box
    HWND hParent = NotifyParent(hWnd);
    hbr = hParent ? (HBRUSH)SendMessage(hParent, WM_CTLCOLORLISTBOX, (WPARAM)hDC, (LPARAM)hWnd) : NULL;
    if (!hbr) hbr = (HBRUSH)DefWindowProc(hWnd, WM_CTLCOLORLISTBOX, (WPARAM)hDC, (LPARAM)hWnd);
    }
  else hbr = AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_LISTBOX);
  if (hbr) FillRect(hDC, &rcClient, hbr);
  HGDIOBJ hOld = SelectObject(hDC, AfxWindowFont(pData->hCombo ? pData->hCombo : hWnd));
  int iOldMode = SetBkMode(hDC, TRANSPARENT);
  for (int i = pData->iTop; i < (int)pData->Items.size(); i++)
    {
    RECT rc;
    ItemRect(hWnd, i, rc);
    if (rc.top >= rcClient.bottom) { if (!IsMultiColumn(hWnd)) break; }
    if (rc.left >= rcClient.right) break;
    PaintItem(hWnd, hDC, i, rc, ODA_DRAWENTIRE);
    if (!AfxIsLiveWindow(hWnd)) return;
    }
  // An empty list with the focus shows the focus rect on the first item
  if (pData->Items.empty() && pData->fFocus && !IsOwnerDraw(hWnd))
    {
    RECT rc = { 0, 0, rcClient.right, pData->iItemHeight };
    DrawFocusRect(hDC, &rc);
    }
  SetBkMode(hDC, iOldMode);
  SelectObject(hDC, hOld);
  }

//==================================================================================
// Keyboard
//==================================================================================

static void KeyDown(HWND hWnd, UINT nVK)
  {
  ListData *pData = Data(hWnd);
  int n = (int)pData->Items.size();
  if (Style(hWnd) & LBS_WANTKEYBOARDINPUT)
    {
    HWND hParent = NotifyParent(hWnd);
    if (hParent)
      {
      LRESULT l = SendMessage(hParent, WM_VKEYTOITEM, MAKEWPARAM(nVK, pData->iCaret), (LPARAM)hWnd);
      if (!AfxIsLiveWindow(hWnd)) return;
      if (l == -2) return;
      if (l >= 0) { ClickItem(hWnd, (int)l, FALSE, FALSE, FALSE); EnsureVisible(hWnd, (int)l); return; }
      }
    }
  if (!n) return;
  int iCur = IsMultiSel(hWnd) ? pData->iCaret : (pData->iCurSel >= 0 ? pData->iCurSel : pData->iCaret);
  int iNew = iCur;
  int nVis = VisibleCount(hWnd);
  int iRows = IsMultiColumn(hWnd) ? RowsPerColumn(hWnd) : 1;
  switch (nVK)
    {
    case VK_UP: iNew = iCur - 1; break;
    case VK_DOWN: iNew = iCur + 1; break;
    case VK_LEFT: iNew = IsMultiColumn(hWnd) ? iCur - iRows : iCur - 1; break;
    case VK_RIGHT: iNew = IsMultiColumn(hWnd) ? iCur + iRows : iCur + 1; break;
    case VK_PRIOR: iNew = iCur - std::max(nVis - 1, 1); break;
    case VK_NEXT: iNew = iCur + std::max(nVis - 1, 1); break;
    case VK_HOME: iNew = 0; break;
    case VK_END: iNew = n - 1; break;
    case VK_SPACE:
      if (IsMultiSel(hWnd)) ClickItem(hWnd, pData->iCaret, FALSE, (Style(hWnd) & LBS_EXTENDEDSEL) != 0, TRUE);
      return;
    default:
      return;
    }
  iNew = std::max(0, std::min(iNew, n - 1));
  BOOL fShift = GetKeyState(VK_SHIFT) < 0, fCtrl = GetKeyState(VK_CONTROL) < 0;
  if (Style(hWnd) & LBS_MULTIPLESEL) { pData->iCaret = iNew; Redraw(hWnd); }
  else if ((Style(hWnd) & LBS_EXTENDEDSEL) && fCtrl && !fShift) { pData->iCaret = iNew; Redraw(hWnd); }
  else ClickItem(hWnd, iNew, fShift, fCtrl, FALSE);
  EnsureVisible(hWnd, iNew);
  }

static void CharKey(HWND hWnd, BYTE ch)
  {
  ListData *pData = Data(hWnd);
  if (Style(hWnd) & LBS_WANTKEYBOARDINPUT)
    {
    HWND hParent = NotifyParent(hWnd);
    if (hParent)
      {
      LRESULT l = SendMessage(hParent, WM_CHARTOITEM, MAKEWPARAM(ch, pData->iCaret), (LPARAM)hWnd);
      if (!AfxIsLiveWindow(hWnd)) return;
      if (l == -2) return;
      if (l >= 0) { ClickItem(hWnd, (int)l, FALSE, FALSE, FALSE); EnsureVisible(hWnd, (int)l); return; }
      }
    }
  if (!HasStrings(hWnd) || ch < 32) return;
  // The next item that starts with the character
  char sz[2] = { (char)ch, 0 };
  int i = FindString(hWnd, IsMultiSel(hWnd) ? pData->iCaret : pData->iCurSel, sz, FALSE);
  if (i >= 0)
    {
    ClickItem(hWnd, i, FALSE, FALSE, FALSE);
    EnsureVisible(hWnd, i);
    }
  }

//==================================================================================
// The window procedure
//==================================================================================

// The combo box drop-down: hot tracking and closing (ctl_combobox.cpp)
LRESULT AfxComboDropDownMouse(HWND hCombo, HWND hList, UINT nMsg, POINT ptScreen);

static LRESULT ListBoxProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  ListData *pData = Data(hWnd);
  if (!pData && nMsg != WM_NCCREATE) return DefWindowProc(hWnd, nMsg, wParam, lParam);
  switch (nMsg)
    {
    case WM_NCCREATE:
      {
      pData = new ListData;
      pData->iTop = 0;
      pData->iCaret = 0;
      pData->iAnchor = 0;
      pData->iCurSel = -1;
      pData->iItemHeight = 13;
      pData->iColumnWidth = 64;
      pData->iHorzExtent = 0;
      pData->fFocus = FALSE;
      pData->fCapture = FALSE;
      pData->hCombo = NULL;
      pData->fNoRedraw = (hWnd->dwStyle & LBS_NOREDRAW) != 0;
      AfxSetCtrlData(hWnd, pData);
      // Windows 4 applications: WS_BORDER becomes a sunken client edge
      if ((hWnd->dwStyle & WS_BORDER) && (hWnd->dwStyle & WS_CHILD))
        {
        SetWindowLong(hWnd, GWL_STYLE, (LONG)(hWnd->dwStyle & ~WS_BORDER));
        SetWindowLong(hWnd, GWL_EXSTYLE, (LONG)(hWnd->dwExStyle | WS_EX_CLIENTEDGE));
        }
      // LBS_OWNERDRAWVARIABLE excludes multiple columns
      if (IsVariable(hWnd)) hWnd->dwStyle &= ~LBS_MULTICOLUMN;
      return TRUE;
      }
    case WM_CREATE:
      {
      SIZE size = { 0, 0 };
      AfxTextExtent(AfxWindowFont(hWnd), "Ay", 2, &size);
      pData->iItemHeight = std::max<int>(size.cy, 1);
      // (the combo box measures the items of its list itself)
      if ((Style(hWnd) & LBS_OWNERDRAWFIXED) && !pData->hCombo) MeasureItem(hWnd, -1);
      CheckScrollBar(hWnd);
      return 0;
      }
    case WM_NCDESTROY:
      if (AfxIsLiveWindow(hWnd)) ResetContent(hWnd);
      delete pData;
      AfxSetCtrlData(hWnd, NULL);
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_SIZE:
      // Integral height: the list shows whole items
      if (!(Style(hWnd) & LBS_NOINTEGRALHEIGHT) && !IsVariable(hWnd) && (Style(hWnd) & WS_CHILD) && pData->iItemHeight > 0)
        {
        int h = ClientHeight(hWnd);
        int iRest = h % pData->iItemHeight;
        if (iRest && h > pData->iItemHeight)
          {
          RECT rcW = hWnd->rcWindow;
          SetWindowPos(hWnd, NULL, 0, 0, rcW.right - rcW.left, rcW.bottom - rcW.top - iRest, SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
          return 0;
          }
        }
      CheckScrollBar(hWnd);
      SetTop(hWnd, pData->iTop);
      return 0;
    case WM_SETFONT:
      {
      DefWindowProc(hWnd, nMsg, wParam, lParam);
      if (!IsOwnerDraw(hWnd))
        {
        SIZE size = { 0, 0 };
        AfxTextExtent(AfxWindowFont(hWnd), "Ay", 2, &size);
        pData->iItemHeight = std::max<int>(size.cy, 1);
        }
      if (LOWORD(lParam)) Redraw(hWnd);
      return 0;
      }
    case WM_SETREDRAW:
      pData->fNoRedraw = !wParam;
      if (wParam) { CheckScrollBar(hWnd); InvalidateRect(hWnd, NULL, TRUE); }
      return 0;
    case WM_GETDLGCODE:
      return DLGC_WANTARROWS | DLGC_WANTCHARS;
    case WM_ERASEBKGND:
      return 1;
    case WM_PAINT:
      {
      PAINTSTRUCT ps;
      HDC hDC = BeginPaint(hWnd, &ps);
      if (hDC) Paint(hWnd, hDC);
      if (AfxIsLiveWindow(hWnd)) EndPaint(hWnd, &ps);
      return 0;
      }
    case WM_ENABLE:
      Redraw(hWnd);
      return 0;
    case WM_SETFOCUS:
      pData->fFocus = TRUE;
      Redraw(hWnd);
      Notify(hWnd, LBN_SETFOCUS);
      return 0;
    case WM_KILLFOCUS:
      pData->fFocus = FALSE;
      Redraw(hWnd);
      Notify(hWnd, LBN_KILLFOCUS);
      return 0;
    case WM_LBUTTONDOWN:
      {
      if (pData->hCombo)
        {
        POINT pt = { GET_X_LPARAM(lParam) + hWnd->rcClient.left, GET_Y_LPARAM(lParam) + hWnd->rcClient.top };
        return AfxComboDropDownMouse(pData->hCombo, hWnd, nMsg, pt);
        }
      if (GetFocus() != hWnd) SetFocus(hWnd);
      if (!AfxIsLiveWindow(hWnd)) return 0;
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      BOOL fOutside;
      int i = ItemFromPoint(hWnd, pt, &fOutside);
      if (!pData->Items.empty() && !fOutside)
        {
        ClickItem(hWnd, i, (wParam & MK_SHIFT) != 0, (wParam & MK_CONTROL) != 0, TRUE);
        EnsureVisible(hWnd, i);
        }
      pData->fCapture = TRUE;
      SetCapture(hWnd);
      return 0;
      }
    case WM_MOUSEMOVE:
      {
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      if (pData->hCombo)
        {
        POINT ptScreen = { pt.x + hWnd->rcClient.left, pt.y + hWnd->rcClient.top };
        return AfxComboDropDownMouse(pData->hCombo, hWnd, nMsg, ptScreen);
        }
      if (!pData->fCapture || GetCapture() != hWnd || pData->Items.empty()) return 0;
      // Dragging selects; outside the list it scrolls
      int h = ClientHeight(hWnd);
      if (pt.y < 0 && pData->iTop > 0) SetTop(hWnd, pData->iTop - 1);
      else if (pt.y >= h) SetTop(hWnd, pData->iTop + 1);
      BOOL fOutside;
      int i = ItemFromPoint(hWnd, pt, &fOutside);
      if (Style(hWnd) & LBS_MULTIPLESEL) return 0;
      if (Style(hWnd) & LBS_EXTENDEDSEL)
        {
        if (i != pData->iCaret) ClickItem(hWnd, i, TRUE, FALSE, FALSE);
        }
      else if (i != pData->iCurSel) ClickItem(hWnd, i, FALSE, FALSE, FALSE);
      EnsureVisible(hWnd, i);
      return 0;
      }
    case WM_LBUTTONUP:
      if (pData->hCombo)
        {
        POINT pt = { GET_X_LPARAM(lParam) + hWnd->rcClient.left, GET_Y_LPARAM(lParam) + hWnd->rcClient.top };
        return AfxComboDropDownMouse(pData->hCombo, hWnd, nMsg, pt);
        }
      if (pData->fCapture)
        {
        pData->fCapture = FALSE;
        if (GetCapture() == hWnd) ReleaseCapture();
        }
      return 0;
    case WM_LBUTTONDBLCLK:
      {
      if (pData->hCombo) return ListBoxProc(hWnd, WM_LBUTTONDOWN, wParam, lParam);
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      BOOL fOutside;
      ItemFromPoint(hWnd, pt, &fOutside);
      if (!fOutside && !pData->Items.empty()) Notify(hWnd, LBN_DBLCLK);
      return 0;
      }
    case WM_CAPTURECHANGED:
      pData->fCapture = FALSE;
      if (pData->hCombo) AfxComboDropDownMouse(pData->hCombo, hWnd, nMsg, POINT{ 0, 0 });
      return 0;
    case WM_KEYDOWN:
      KeyDown(hWnd, (UINT)wParam);
      return 0;
    case WM_CHAR:
      CharKey(hWnd, (BYTE)wParam);
      return 0;
    case WM_VSCROLL: case WM_HSCROLL:
      {
      int iStep = (nMsg == WM_HSCROLL && IsMultiColumn(hWnd)) ? RowsPerColumn(hWnd) : 1;
      int nVis = VisibleCount(hWnd);
      switch (LOWORD(wParam))
        {
        case SB_LINEUP: SetTop(hWnd, pData->iTop - iStep); break;
        case SB_LINEDOWN: SetTop(hWnd, pData->iTop + iStep); break;
        case SB_PAGEUP: SetTop(hWnd, pData->iTop - std::max(nVis - iStep, iStep)); break;
        case SB_PAGEDOWN: SetTop(hWnd, pData->iTop + std::max(nVis - iStep, iStep)); break;
        case SB_TOP: SetTop(hWnd, 0); break;
        case SB_BOTTOM: SetTop(hWnd, (int)pData->Items.size()); break;
        case SB_THUMBTRACK: case SB_THUMBPOSITION:
          {
          SCROLLINFO *psi = AfxGetScrollInfoPtr(hWnd, nMsg == WM_HSCROLL ? SB_HORZ : SB_VERT);
          int iPos = LOWORD(wParam) == SB_THUMBTRACK && psi ? psi->nTrackPos : (int)(short)HIWORD(wParam);
          SetTop(hWnd, iPos * iStep);
          break;
          }
        }
      return 0;
      }
    case WM_MOUSEWHEEL:
      SetTop(hWnd, pData->iTop - 3 * (short)HIWORD(wParam) / 120);
      return 0;

    // LB_ messages
    case LB_ADDSTRING:
      return InsertItem(hWnd, -1, lParam, TRUE);
    case LB_INSERTSTRING:
      return InsertItem(hWnd, (int)(INT_PTR)wParam, lParam, FALSE);
    case LB_DELETESTRING:
      return DeleteItem(hWnd, (int)(INT_PTR)wParam);
    case LB_RESETCONTENT:
      ResetContent(hWnd);
      return 0;
    case LB_GETCOUNT:
      return (LRESULT)pData->Items.size();
    case LB_SETCURSEL:
      {
      if (IsMultiSel(hWnd)) return LB_ERR;
      int i = (int)(INT_PTR)wParam;
      if (i < -1 || i >= (int)pData->Items.size()) { SetCurSel(hWnd, -1); return i == -1 ? 0 : LB_ERR; }
      SetCurSel(hWnd, i);
      if (i >= 0) EnsureVisible(hWnd, i);
      return i;
      }
    case LB_GETCURSEL:
      if (IsMultiSel(hWnd)) return pData->iCaret < (int)pData->Items.size() ? pData->iCaret : LB_ERR;
      return pData->iCurSel;
    case LB_SETSEL:
      {
      if (!IsMultiSel(hWnd)) return LB_ERR;
      int i = (int)lParam;
      if (i == -1) { SelectRange(hWnd, 0, (int)pData->Items.size() - 1, (BOOL)wParam); return 0; }
      if (i < 0 || i >= (int)pData->Items.size()) return LB_ERR;
      pData->Items[i].fSel = (BOOL)wParam;
      if (wParam) { pData->iCaret = i; pData->iAnchor = i; }
      Redraw(hWnd);
      return 0;
      }
    case LB_GETSEL:
      {
      int i = (int)(INT_PTR)wParam;
      if (i < 0 || i >= (int)pData->Items.size()) return LB_ERR;
      return IsSelected(hWnd, i) ? 1 : 0;
      }
    case LB_GETSELCOUNT:
      {
      if (!IsMultiSel(hWnd)) return LB_ERR;
      int n = 0;
      for (const LBItem &item : pData->Items) if (item.fSel) n++;
      return n;
      }
    case LB_GETSELITEMS:
      {
      if (!IsMultiSel(hWnd)) return LB_ERR;
      int *p = (int*)lParam, n = 0;
      for (int i = 0; i < (int)pData->Items.size() && n < (int)wParam; i++)
        if (pData->Items[i].fSel) p[n++] = i;
      return n;
      }
    case LB_SELITEMRANGE:
      if (!IsMultiSel(hWnd)) return LB_ERR;
      SelectRange(hWnd, LOWORD(lParam), HIWORD(lParam), (BOOL)wParam);
      return 0;
    case LB_SELITEMRANGEEX:
      {
      if (!IsMultiSel(hWnd)) return LB_ERR;
      int a = (int)(INT_PTR)wParam, b = (int)lParam;
      if (a <= b) SelectRange(hWnd, a, b, TRUE);
      else SelectRange(hWnd, b, a, FALSE);
      return 0;
      }
    case LB_GETTEXT:
      {
      int i = (int)(INT_PTR)wParam;
      if (i < 0 || i >= (int)pData->Items.size()) return LB_ERR;
      if (!HasStrings(hWnd))
        {
        // Owner-drawn without strings: the item data
        if (lParam) memcpy((void*)lParam, &pData->Items[i].dwData, sizeof(DWORD));
        return sizeof(DWORD);
        }
      const std::string &s = pData->Items[i].strText;
      if (lParam) memcpy((char*)lParam, s.c_str(), s.size() + 1);
      return (LRESULT)s.size();
      }
    case LB_GETTEXTLEN:
      {
      int i = (int)(INT_PTR)wParam;
      if (i < 0 || i >= (int)pData->Items.size()) return LB_ERR;
      return HasStrings(hWnd) ? (LRESULT)pData->Items[i].strText.size() : (LRESULT)sizeof(DWORD);
      }
    case LB_FINDSTRING:
      return FindString(hWnd, (int)(INT_PTR)wParam, (LPCSTR)lParam, FALSE);
    case LB_FINDSTRINGEXACT:
      return FindString(hWnd, (int)(INT_PTR)wParam, (LPCSTR)lParam, TRUE);
    case LB_SELECTSTRING:
      {
      int i = FindString(hWnd, (int)(INT_PTR)wParam, (LPCSTR)lParam, FALSE);
      if (i < 0) return LB_ERR;
      if (IsMultiSel(hWnd)) { pData->Items[i].fSel = TRUE; pData->iCaret = i; Redraw(hWnd); }
      else SetCurSel(hWnd, i);
      EnsureVisible(hWnd, i);
      return i;
      }
    case LB_GETTOPINDEX:
      return pData->iTop;
    case LB_SETTOPINDEX:
      {
      int i = (int)(INT_PTR)wParam;
      if (i < 0 || (i >= (int)pData->Items.size() && i > 0)) return LB_ERR;
      SetTop(hWnd, i);
      return 0;
      }
    case LB_GETITEMDATA:
      {
      int i = (int)(INT_PTR)wParam;
      if (i < 0 || i >= (int)pData->Items.size()) return LB_ERR;
      return (LRESULT)pData->Items[i].dwData;
      }
    case LB_SETITEMDATA:
      {
      int i = (int)(INT_PTR)wParam;
      if (i < 0 || i >= (int)pData->Items.size()) return LB_ERR;
      pData->Items[i].dwData = (DWORD_PTR)lParam;
      return 0;
      }
    case LB_GETITEMRECT:
      {
      int i = (int)(INT_PTR)wParam;
      if (!lParam) return LB_ERR;
      if (i < 0 || (i >= (int)pData->Items.size() && !(i == 0 && pData->Items.empty()))) return LB_ERR;
      if (pData->Items.empty()) { SetRect((RECT*)lParam, 0, 0, ClientWidth(hWnd), pData->iItemHeight); return 1; }
      ItemRect(hWnd, i, *(RECT*)lParam);
      return 1;
      }
    case LB_SETITEMHEIGHT:
      {
      int h = std::max(1, (int)LOWORD(lParam));
      if (h > 255) return LB_ERR;
      int i = (int)(INT_PTR)wParam;
      if (IsVariable(hWnd))
        {
        if (i < 0 || i >= (int)pData->Items.size()) return LB_ERR;
        pData->Items[i].iHeight = h;
        }
      else pData->iItemHeight = h;
      CheckScrollBar(hWnd);
      Redraw(hWnd);
      return 0;
      }
    case LB_GETITEMHEIGHT:
      return ItemHeight(hWnd, (int)(INT_PTR)wParam);
    case LB_SETCARETINDEX:
      {
      int i = (int)(INT_PTR)wParam;
      if (i < 0 || i >= (int)pData->Items.size()) return LB_ERR;
      pData->iCaret = i;
      if (!LOWORD(lParam)) EnsureVisible(hWnd, i);
      Redraw(hWnd);
      return 0;
      }
    case LB_GETCARETINDEX:
      return pData->iCaret;
    case LB_SETANCHORINDEX:
      pData->iAnchor = (int)(INT_PTR)wParam;
      return 0;
    case LB_GETANCHORINDEX:
      return pData->iAnchor;
    case LB_SETTABSTOPS:
      {
      pData->TabStops.clear();
      const int *p = (const int*)lParam;
      for (int i = 0; p && i < (int)wParam; i++) pData->TabStops.push_back(p[i]);
      Redraw(hWnd);
      return TRUE;
      }
    case LB_SETCOLUMNWIDTH:
      pData->iColumnWidth = std::max(1, (int)wParam);
      Redraw(hWnd);
      return 0;
    case LB_GETHORIZONTALEXTENT:
      return pData->iHorzExtent;
    case LB_SETHORIZONTALEXTENT:
      pData->iHorzExtent = (int)wParam;
      return 0;
    case LB_ITEMFROMPOINT:
      {
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      BOOL fOutside;
      int i = ItemFromPoint(hWnd, pt, &fOutside);
      return MAKELONG(i, fOutside ? 1 : 0);
      }
    case LB_DIR: case LB_ADDFILE:
      return LB_ERR; // Port: not used by the frontend
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }

LRESULT CALLBACK AfxListBoxWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  return ListBoxProc(hWnd, nMsg, wParam, lParam);
  }

// "ComboLBox": the list of a combo box (WM_CREATE's lpCreateParams is the combo box)
LRESULT CALLBACK AfxComboLBoxWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  switch (nMsg)
    {
    case WM_CREATE:
      {
      CREATESTRUCT *pcs = (CREATESTRUCT*)lParam;
      ListData *pData = Data(hWnd);
      if (pData && pcs) pData->hCombo = (HWND)pcs->lpCreateParams;
      break;
      }
    case WM_MOUSEACTIVATE:
      return MA_NOACTIVATE;
    case WM_GETDLGCODE:
      return DLGC_WANTARROWS | DLGC_WANTCHARS;
    }
  return ListBoxProc(hWnd, nMsg, wParam, lParam);
  }

// For the combo box: draw one item of its list into a DC (the selection field)
void AfxListBoxDrawItem(HWND hList, HDC hDC, int i, const RECT &rc, BOOL fSelected)
  {
  ListData *pData = Data(hList);
  if (!pData || i < 0 || i >= (int)pData->Items.size()) return;
  const LBItem &item = pData->Items[i];
  COLORREF crText = GetTextColor(hDC);
  if (fSelected)
    {
    AfxFillSysColor(hDC, rc, COLOR_HIGHLIGHT);
    SetTextColor(hDC, AfxSysColorRef(COLOR_HIGHLIGHTTEXT));
    }
  DrawItemText(hList, hDC, item, rc);
  SetTextColor(hDC, crText);
  }

// For the combo box: the height a list needs for its items
int AfxListBoxItemsHeight(HWND hList, int iMaxItems)
  {
  ListData *pData = Data(hList);
  if (!pData) return 0;
  int h = 0;
  for (int i = 0; i < (int)pData->Items.size() && i < iMaxItems; i++) h += ItemHeight(hList, i);
  return h;
  }

// For the combo box: the drop-down's focus look (its hot item) and scrolling
void AfxListBoxSetFocusLook(HWND hList, BOOL fFocus)
  {
  ListData *pData = Data(hList);
  if (!pData) return;
  pData->fFocus = fFocus;
  InvalidateRect(hList, NULL, TRUE);
  }

void AfxListBoxEnsureVisible(HWND hList, int i)
  {
  if (Data(hList)) EnsureVisible(hList, i);
  }

int AfxListBoxItemFromPoint(HWND hList, POINT ptClient, BOOL *pfOutside)
  {
  if (!Data(hList)) { if (pfOutside) *pfOutside = TRUE; return -1; }
  return ItemFromPoint(hList, ptClient, pfOutside);
  }
