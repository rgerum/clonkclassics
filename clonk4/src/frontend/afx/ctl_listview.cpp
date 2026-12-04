/* Port: mini MFC for the Clonk 4 frontend: the list view (SysListView32) and its header (SysHeader32) */

/* Port: comctl32 4.71's list view as the frontend uses it: report view
   with a header (the player roster, the crew list, the definition list),
   icon, small icon and list views, item and sub item texts, the normal,
   small and state image lists, selection and focus with
   LVN_ITEMCHANGING/LVN_ITEMCHANGED, LVM_SORTITEMS, column auto sizing,
   LVN_COLUMNCLICK and LVN_KEYDOWN, LVS_EX_FULLROWSELECT/GRIDLINES.
   Drawn in the Windows 95 look. Label editing, drag images and owner data
   are not supported.

   The header is a child window of the list view that draws the list's
   columns (private messages below); it is not a general SysHeader32 (no
   HDM_* messages). */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <algorithm>
#include <string>

// Private messages between the list view and its header
#define AFXLV_GETDATA   (LVM_FIRST + 0xF0) // -> the list's LVData*
#define AFXLV_HDRCLICK  (LVM_FIRST + 0xF1) // wParam: column clicked
#define AFXLV_HDRRESIZE (LVM_FIRST + 0xF2) // wParam: column, lParam: new width

namespace
{

struct LVColumn
  {
  int fmt, cx, iSubItem;
  std::string strText;
  };

struct LVEntry
  {
  std::vector<std::string> Texts;  // per sub item
  std::vector<BOOL> Callback;      // LPSTR_TEXTCALLBACK per sub item
  int iImage;
  LPARAM lParam;
  UINT nState;
  int iIndent;
  POINT ptPos;                     // icon views: the cell's top left (view coordinates)
  BOOL fPosSet;
  };

struct LVData
  {
  std::vector<LVEntry> Items;
  std::vector<LVColumn> Columns;
  HIMAGELIST himl[3];
  COLORREF crBk, crText, crTextBk;
  HFONT hFont;
  DWORD dwExStyle;
  UINT nCallbackMask;
  HWND hHeader;
  int iTop;        // report/small: first visible row; list: first visible column
  int iScrollX;    // report: pixels
  int iScrollY;    // icon views: pixels
  int iFocus, iAnchor;
  BOOL fFocus;
  BOOL fInScroll;
  int iSortAscending;
  LVData() : crBk(GetSysColor(COLOR_WINDOW)), crText(GetSysColor(COLOR_WINDOWTEXT)), crTextBk(GetSysColor(COLOR_WINDOW)),
             hFont(NULL), dwExStyle(0), nCallbackMask(0), hHeader(NULL), iTop(0), iScrollX(0), iScrollY(0),
             iFocus(-1), iAnchor(-1), fFocus(FALSE), fInScroll(FALSE), iSortAscending(0)
    { himl[0] = himl[1] = himl[2] = NULL; }
  };

LVData *GetData(HWND hWnd)
  {
  LVData *pData = (LVData*)AfxGetCtrlData(hWnd);
  if (!pData) { pData = new LVData; AfxSetCtrlData(hWnd, pData); }
  return pData;
  }

DWORD Style(HWND hWnd) { return (DWORD)GetWindowLong(hWnd, GWL_STYLE); }
UINT View(HWND hWnd) { return Style(hWnd) & LVS_TYPEMASK; }
AfxFont *Font(LVData *pData) { return AfxFontFromHandle(pData->hFont); }

SIZE ImageSize(HIMAGELIST himl)
  {
  SIZE sz = { 0, 0 };
  if (himl) { int cx, cy; ImageList_GetIconSize(himl, &cx, &cy); sz.cx = cx; sz.cy = cy; }
  return sz;
  }

int HeaderHgt(HWND hWnd, LVData *pData)
  {
  if (View(hWnd) != LVS_REPORT || (Style(hWnd) & LVS_NOCOLUMNHEADER)) return 0;
  return Font(pData)->iHeight + 6;
  }

int RowHgt(LVData *pData)
  {
  int h = Font(pData)->iHeight + 3;
  h = std::max(h, (int)ImageSize(pData->himl[LVSIL_SMALL]).cy + 1);
  h = std::max(h, (int)ImageSize(pData->himl[LVSIL_STATE]).cy + 1);
  return h;
  }

RECT Client(HWND hWnd) { RECT rc; GetClientRect(hWnd, &rc); return rc; }

// Icon view cell spacing (LVM_GETITEMSPACING)
SIZE IconSpacing(LVData *pData)
  {
  SIZE sz = ImageSize(pData->himl[LVSIL_NORMAL]);
  SIZE s = { std::max(75, (int)sz.cx + 20), std::max(32, (int)sz.cy) + 6 + 2 * Font(pData)->iHeight + 4 };
  return s;
  }

// Text of an item or sub item, asking the parent for callback texts
std::string ItemText(HWND hWnd, LVData *pData, int i, int iSub)
  {
  if (i < 0 || i >= (int)pData->Items.size()) return "";
  LVEntry &e = pData->Items[i];
  BOOL fCallback = iSub < (int)e.Callback.size() && e.Callback[iSub];
  if (!fCallback) return iSub < (int)e.Texts.size() ? e.Texts[iSub] : "";
  char szBuf[260] = "";
  NMLVDISPINFO di;
  memset(&di, 0, sizeof(di));
  di.item.mask = LVIF_TEXT;
  di.item.iItem = i; di.item.iSubItem = iSub;
  di.item.lParam = e.lParam;
  di.item.pszText = szBuf; di.item.cchTextMax = sizeof(szBuf);
  AfxSendNotify(hWnd, LVN_GETDISPINFO, &di.hdr);
  return di.item.pszText ? di.item.pszText : "";
  }

int ItemImage(HWND hWnd, LVData *pData, int i)
  {
  LVEntry &e = pData->Items[i];
  if (e.iImage != I_IMAGECALLBACK) return e.iImage;
  NMLVDISPINFO di;
  memset(&di, 0, sizeof(di));
  di.item.mask = LVIF_IMAGE;
  di.item.iItem = i;
  di.item.lParam = e.lParam;
  AfxSendNotify(hWnd, LVN_GETDISPINFO, &di.hdr);
  return di.item.iImage;
  }

int TextWdt(LVData *pData, const std::string &s) { return AfxFontTextWidth(Font(pData), s.c_str(), (int)s.size()); }

int TotalColumnsWdt(LVData *pData)
  {
  int w = 0;
  for (LVColumn &c : pData->Columns) w += c.cx;
  return w;
  }

int ColumnX(LVData *pData, int iCol)
  {
  int x = 0;
  for (int c = 0; c < iCol && c < (int)pData->Columns.size(); c++) x += pData->Columns[c].cx;
  return x;
  }

// Width of a list/small icon cell
int ListCellWdt(HWND hWnd, LVData *pData)
  {
  int w = 0;
  for (size_t i = 0; i < pData->Items.size(); i++) w = std::max(w, TextWdt(pData, ItemText(hWnd, pData, (int)i, 0)));
  int wImg = ImageSize(pData->himl[LVSIL_SMALL]).cx + ImageSize(pData->himl[LVSIL_STATE]).cx;
  return std::min(std::max(w + wImg + 8, 40), 300);
  }

int RowsPerColumn(HWND hWnd, LVData *pData)
  {
  return std::max(1, (int)Client(hWnd).bottom / RowHgt(pData));
  }

int CountPerPage(HWND hWnd, LVData *pData)
  {
  RECT rc = Client(hWnd);
  switch (View(hWnd))
    {
    case LVS_REPORT: return std::max(0, (int)(rc.bottom - HeaderHgt(hWnd, pData)) / RowHgt(pData));
    case LVS_LIST: return RowsPerColumn(hWnd, pData) * std::max(1, (int)rc.right / ListCellWdt(hWnd, pData));
    }
  return (int)pData->Items.size();
  }

// Icon and small icon view: arranges the items in rows (LVS_ALIGNTOP)
void Arrange(HWND hWnd, LVData *pData, BOOL fAll)
  {
  UINT nView = View(hWnd);
  if (nView != LVS_ICON && nView != LVS_SMALLICON) return;
  SIZE szCell = (nView == LVS_ICON) ? IconSpacing(pData) : SIZE{ ListCellWdt(hWnd, pData), RowHgt(pData) };
  int iPerRow = std::max(1, (int)Client(hWnd).right / (int)szCell.cx);
  int n = 0;
  for (LVEntry &e : pData->Items)
    {
    if (fAll || !e.fPosSet || (Style(hWnd) & LVS_AUTOARRANGE))
      {
      e.ptPos.x = (n % iPerRow) * szCell.cx;
      e.ptPos.y = (n / iPerRow) * szCell.cy;
      }
    n++;
    }
  }

// The rectangles of an item in client coordinates
struct ItemRects { RECT rcBounds, rcState, rcIcon, rcLabel; };

ItemRects GetRects(HWND hWnd, LVData *pData, int i)
  {
  ItemRects r;
  AfxFont *pFont = Font(pData);
  UINT nView = View(hWnd);
  SIZE szState = ImageSize(pData->himl[LVSIL_STATE]);
  if (nView == LVS_ICON)
    {
    SIZE szCell = IconSpacing(pData), szImg = ImageSize(pData->himl[LVSIL_NORMAL]);
    if (!szImg.cx) { szImg.cx = szImg.cy = 32; }
    LVEntry &e = pData->Items[i];
    int x = e.ptPos.x, y = e.ptPos.y - pData->iScrollY;
    r.rcBounds = AfxRect(x, y, x + szCell.cx, y + szCell.cy);
    int ix = x + (szCell.cx - szImg.cx) / 2;
    r.rcIcon = AfxRect(ix, y + 2, ix + szImg.cx, y + 2 + szImg.cy);
    r.rcState = AfxRect(ix - szState.cx, r.rcIcon.bottom - szState.cy, ix, r.rcIcon.bottom);
    std::string s = ItemText(hWnd, pData, i, 0);
    RECT rcText = AfxRect(0, 0, szCell.cx - 4, 0);
    HDC hDC = CreateCompatibleDC(NULL);
    SelectObject(hDC, (HGDIOBJ)pFont);
    DrawText(hDC, s.c_str(), -1, &rcText, DT_CALCRECT | DT_WORDBREAK | DT_CENTER | DT_NOPREFIX | DT_EDITCONTROL);
    DeleteDC(hDC);
    int tw = std::min((int)rcText.right + 4, (int)szCell.cx), th = std::min((int)rcText.bottom, 2 * pFont->iHeight);
    int tx = x + (szCell.cx - tw) / 2;
    r.rcLabel = AfxRect(tx, r.rcIcon.bottom + 2, tx + tw, r.rcIcon.bottom + 2 + th + 2);
    return r;
    }
  int iRowHgt = RowHgt(pData);
  int x, y, w;
  if (nView == LVS_REPORT)
    {
    x = -pData->iScrollX;
    y = HeaderHgt(hWnd, pData) + (i - pData->iTop) * iRowHgt;
    w = TotalColumnsWdt(pData);
    }
  else if (nView == LVS_LIST)
    {
    int iRows = RowsPerColumn(hWnd, pData), cw = ListCellWdt(hWnd, pData);
    x = (i / iRows - pData->iTop) * cw;
    y = (i % iRows) * iRowHgt;
    w = cw;
    }
  else // LVS_SMALLICON
    {
    LVEntry &e = pData->Items[i];
    x = e.ptPos.x; y = e.ptPos.y - pData->iScrollY;
    w = ListCellWdt(hWnd, pData);
    }
  r.rcBounds = AfxRect(x, y, x + w, y + iRowHgt);
  int cx = x;
  if (nView == LVS_REPORT && pData->Items[i].iIndent > 0)
    cx += pData->Items[i].iIndent * std::max(16, (int)ImageSize(pData->himl[LVSIL_SMALL]).cx);
  r.rcState = AfxRect(cx, y, cx + szState.cx, y + iRowHgt);
  cx += szState.cx;
  SIZE szSmall = ImageSize(pData->himl[LVSIL_SMALL]);
  r.rcIcon = AfxRect(cx, y, cx + szSmall.cx, y + iRowHgt);
  cx += szSmall.cx;
  int iLabelEnd = (nView == LVS_REPORT) ? x + (pData->Columns.empty() ? w : pData->Columns[0].cx) : x + w;
  if (nView != LVS_REPORT)
    iLabelEnd = std::min(iLabelEnd, cx + TextWdt(pData, ItemText(hWnd, pData, i, 0)) + 6);
  r.rcLabel = AfxRect(cx, y, std::max(cx, iLabelEnd), y + iRowHgt);
  return r;
  }

void UpdateScroll(HWND hWnd, LVData *pData)
  {
  if (pData->fInScroll) return;
  pData->fInScroll = TRUE;
  DWORD dwStyle = Style(hWnd);
  RECT rc = Client(hWnd);
  SCROLLINFO si;
  memset(&si, 0, sizeof(si));
  si.cbSize = sizeof(si);
  si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
  int n = (int)pData->Items.size();
  if (dwStyle & LVS_NOSCROLL) { pData->fInScroll = FALSE; return; }
  switch (View(hWnd))
    {
    case LVS_REPORT:
      {
      int iPage = CountPerPage(hWnd, pData);
      pData->iTop = std::max(0, std::min(pData->iTop, n - iPage));
      si.nMin = 0; si.nMax = n - 1; si.nPage = std::max(iPage, 0); si.nPos = pData->iTop;
      SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
      int iTotal = TotalColumnsWdt(pData);
      rc = Client(hWnd);
      pData->iScrollX = std::max(0, std::min(pData->iScrollX, iTotal - (int)rc.right));
      si.nMin = 0; si.nMax = iTotal - 1; si.nPage = rc.right; si.nPos = pData->iScrollX;
      SetScrollInfo(hWnd, SB_HORZ, &si, TRUE);
      break;
      }
    case LVS_LIST:
      {
      int iRows = RowsPerColumn(hWnd, pData), iCols = (n + iRows - 1) / iRows;
      int iVisCols = std::max(1, (int)rc.right / ListCellWdt(hWnd, pData));
      pData->iTop = std::max(0, std::min(pData->iTop, iCols - iVisCols));
      si.nMin = 0; si.nMax = iCols - 1; si.nPage = iVisCols; si.nPos = pData->iTop;
      SetScrollInfo(hWnd, SB_HORZ, &si, TRUE);
      break;
      }
    default:
      {
      Arrange(hWnd, pData, FALSE);
      int iBottom = 0;
      for (size_t i = 0; i < pData->Items.size(); i++)
        iBottom = std::max(iBottom, (int)(pData->Items[i].ptPos.y + (View(hWnd) == LVS_ICON ? IconSpacing(pData).cy : RowHgt(pData))));
      pData->iScrollY = std::max(0, std::min(pData->iScrollY, iBottom - (int)rc.bottom));
      si.nMin = 0; si.nMax = iBottom - 1; si.nPage = rc.bottom; si.nPos = pData->iScrollY;
      SetScrollInfo(hWnd, SB_VERT, &si, TRUE);
      break;
      }
    }
  // The header spans the client width
  if (pData->hHeader)
    {
    rc = Client(hWnd);
    int iHdr = HeaderHgt(hWnd, pData);
    if (iHdr) { MoveWindow(pData->hHeader, 0, 0, rc.right, iHdr, TRUE); ShowWindow(pData->hHeader, SW_SHOW); }
    else ShowWindow(pData->hHeader, SW_HIDE);
    }
  pData->fInScroll = FALSE;
  }

void Changed(HWND hWnd, LVData *pData)
  {
  UpdateScroll(hWnd, pData);
  InvalidateRect(hWnd, NULL, TRUE);
  if (pData->hHeader) InvalidateRect(pData->hHeader, NULL, TRUE);
  }

// Sets an item's state with LVN_ITEMCHANGING/LVN_ITEMCHANGED; FALSE if refused
BOOL SetState(HWND hWnd, LVData *pData, int i, UINT nState, UINT nMask)
  {
  if (i < 0 || i >= (int)pData->Items.size()) return FALSE;
  LVEntry &e = pData->Items[i];
  UINT nNew = (e.nState & ~nMask) | (nState & nMask);
  if ((Style(hWnd) & LVS_SINGLESEL) && (nNew & LVIS_SELECTED) && !(e.nState & LVIS_SELECTED))
    for (size_t k = 0; k < pData->Items.size(); k++)
      if ((int)k != i && (pData->Items[k].nState & LVIS_SELECTED)) SetState(hWnd, pData, (int)k, 0, LVIS_SELECTED);
  if (nNew == e.nState) return TRUE;
  NMLISTVIEW nm;
  memset(&nm, 0, sizeof(nm));
  nm.iItem = i; nm.uChanged = LVIF_STATE; nm.uOldState = e.nState; nm.uNewState = nNew; nm.lParam = e.lParam;
  if (AfxSendNotify(hWnd, LVN_ITEMCHANGING, &nm.hdr)) return FALSE;
  if (i >= (int)pData->Items.size()) return FALSE;
  LVEntry &e2 = pData->Items[i];
  // One focused item
  if ((nNew & LVIS_FOCUSED) && !(e2.nState & LVIS_FOCUSED))
    {
    int iOld = pData->iFocus;
    pData->iFocus = i;
    if (iOld >= 0 && iOld != i && iOld < (int)pData->Items.size()) SetState(hWnd, pData, iOld, 0, LVIS_FOCUSED);
    }
  else if (!(nNew & LVIS_FOCUSED) && pData->iFocus == i) pData->iFocus = -1;
  nm.uOldState = e2.nState;
  e2.nState = nNew;
  InvalidateRect(hWnd, NULL, TRUE);
  memset(&nm.hdr, 0, sizeof(nm.hdr));
  AfxSendNotify(hWnd, LVN_ITEMCHANGED, &nm.hdr);
  return TRUE;
  }

void EnsureVisible(HWND hWnd, LVData *pData, int i)
  {
  if (i < 0 || i >= (int)pData->Items.size()) return;
  RECT rc = Client(hWnd);
  switch (View(hWnd))
    {
    case LVS_REPORT:
      {
      int iPage = std::max(1, CountPerPage(hWnd, pData));
      if (i < pData->iTop) pData->iTop = i;
      else if (i >= pData->iTop + iPage) pData->iTop = i - iPage + 1;
      break;
      }
    case LVS_LIST:
      {
      int iRows = RowsPerColumn(hWnd, pData), iVisCols = std::max(1, (int)rc.right / ListCellWdt(hWnd, pData));
      int iCol = i / iRows;
      if (iCol < pData->iTop) pData->iTop = iCol;
      else if (iCol >= pData->iTop + iVisCols) pData->iTop = iCol - iVisCols + 1;
      break;
      }
    default:
      {
      ItemRects r = GetRects(hWnd, pData, i);
      if (r.rcBounds.top < 0) pData->iScrollY += r.rcBounds.top;
      else if (r.rcBounds.bottom > rc.bottom) pData->iScrollY += r.rcBounds.bottom - rc.bottom;
      break;
      }
    }
  Changed(hWnd, pData);
  }

int HitTest(HWND hWnd, LVData *pData, POINT pt, UINT *pFlags)
  {
  if (pFlags) *pFlags = LVHT_NOWHERE;
  RECT rc = Client(hWnd);
  if (pt.y < HeaderHgt(hWnd, pData) || !PtInRect(&rc, pt))
    {
    if (pFlags)
      {
      if (pt.y < 0) *pFlags = LVHT_ABOVE;
      else if (pt.y >= rc.bottom) *pFlags = LVHT_BELOW;
      else if (pt.x < 0) *pFlags = LVHT_TOLEFT;
      else if (pt.x >= rc.right) *pFlags = LVHT_TORIGHT;
      }
    return -1;
    }
  BOOL fFullRow = View(hWnd) == LVS_REPORT && (pData->dwExStyle & LVS_EX_FULLROWSELECT);
  for (int i = 0; i < (int)pData->Items.size(); i++)
    {
    ItemRects r = GetRects(hWnd, pData, i);
    if (!PtInRect(&r.rcBounds, pt)) continue;
    UINT nFlags = 0;
    if (PtInRect(&r.rcState, pt) && r.rcState.right > r.rcState.left) nFlags = LVHT_ONITEMSTATEICON;
    else if (PtInRect(&r.rcIcon, pt) && r.rcIcon.right > r.rcIcon.left) nFlags = LVHT_ONITEMICON;
    else if (PtInRect(&r.rcLabel, pt)) nFlags = LVHT_ONITEMLABEL;
    else if (fFullRow) nFlags = LVHT_ONITEMLABEL;
    if (!nFlags) continue;
    if (pFlags) *pFlags = nFlags;
    return i;
    }
  return -1;
  }

int AutoWidth(HWND hWnd, LVData *pData, int iCol, BOOL fHeader)
  {
  if (iCol < 0 || iCol >= (int)pData->Columns.size()) return 0;
  int iSub = pData->Columns[iCol].iSubItem, w = 0;
  for (int i = 0; i < (int)pData->Items.size(); i++)
    {
    int tw = TextWdt(pData, ItemText(hWnd, pData, i, iSub)) + 12;
    if (iSub == 0) tw += ImageSize(pData->himl[LVSIL_SMALL]).cx + ImageSize(pData->himl[LVSIL_STATE]).cx;
    w = std::max(w, tw);
    }
  if (fHeader)
    {
    w = std::max(w, TextWdt(pData, pData->Columns[iCol].strText) + 12);
    // The last column fills the rest of the window
    if (iCol == (int)pData->Columns.size() - 1)
      w = std::max(w, (int)Client(hWnd).right - ColumnX(pData, iCol));
    }
  return w;
  }

void DrawItemImage(HIMAGELIST himl, int iImage, HDC hDC, const RECT &rc, UINT fStyle)
  {
  if (!himl || iImage < 0) return;
  SIZE sz = ImageSize(himl);
  ImageList_Draw(himl, iImage, hDC, rc.left, rc.top + (rc.bottom - rc.top - sz.cy) / 2, fStyle);
  }

void PaintItem(HWND hWnd, HDC hDC, LVData *pData, int i)
  {
  UINT nView = View(hWnd);
  DWORD dwStyle = Style(hWnd);
  LVEntry &e = pData->Items[i];
  ItemRects r = GetRects(hWnd, pData, i);
  BOOL fSel = (e.nState & LVIS_SELECTED) != 0;
  BOOL fShowSel = fSel && (pData->fFocus || (dwStyle & LVS_SHOWSELALWAYS));
  BOOL fDrop = (e.nState & LVIS_DROPHILITED) != 0;
  BOOL fHilite = fShowSel || fDrop;
  COLORREF crHilite = (pData->fFocus || fDrop) ? GetSysColor(COLOR_HIGHLIGHT) : GetSysColor(COLOR_BTNFACE);
  COLORREF crHiliteText = (pData->fFocus || fDrop) ? GetSysColor(COLOR_HIGHLIGHTTEXT) : GetSysColor(COLOR_WINDOWTEXT);
  UINT fImgStyle = ILD_TRANSPARENT | (e.nState & LVIS_OVERLAYMASK) | ((fHilite && pData->fFocus) || fDrop ? ILD_SELECTED : 0)
                 | ((e.nState & LVIS_CUT) ? ILD_BLEND50 : 0);
  // State image
  int iStateImg = (int)((e.nState & LVIS_STATEIMAGEMASK) >> 12);
  if (iStateImg > 0) DrawItemImage(pData->himl[LVSIL_STATE], iStateImg - 1, hDC, r.rcState, ILD_TRANSPARENT);
  int iImage = ItemImage(hWnd, pData, i);
  SetBkMode(hDC, TRANSPARENT);
  if (nView == LVS_ICON)
    {
    if (pData->himl[LVSIL_NORMAL]) DrawItemImage(pData->himl[LVSIL_NORMAL], iImage, hDC, r.rcIcon, fImgStyle);
    std::string s = ItemText(hWnd, pData, i, 0);
    RECT rcText = r.rcLabel;
    if (fHilite)
      {
      SetBkColor(hDC, crHilite);
      ExtTextOut(hDC, 0, 0, ETO_OPAQUE, &rcText, NULL, 0, NULL);
      }
    SetTextColor(hDC, fHilite ? crHiliteText : pData->crText);
    RECT rcDraw = AfxRect(rcText.left + 2, rcText.top + 1, rcText.right - 2, rcText.bottom - 1);
    DrawText(hDC, s.c_str(), -1, &rcDraw, DT_CENTER | DT_WORDBREAK | DT_NOPREFIX | DT_EDITCONTROL | DT_END_ELLIPSIS);
    if (pData->fFocus && i == pData->iFocus) DrawFocusRect(hDC, &rcText);
    return;
    }
  if (pData->himl[LVSIL_SMALL]) DrawItemImage(pData->himl[LVSIL_SMALL], iImage, hDC, r.rcIcon, fImgStyle);
  BOOL fFullRow = nView == LVS_REPORT && (pData->dwExStyle & LVS_EX_FULLROWSELECT);
  int iCols = (nView == LVS_REPORT) ? (int)pData->Columns.size() : 1;
  if (nView == LVS_REPORT && iCols == 0) return;
  RECT rcFocus = r.rcLabel;
  for (int c = 0; c < iCols; c++)
    {
    int iSub = (nView == LVS_REPORT) ? pData->Columns[c].iSubItem : 0;
    int fmt = (nView == LVS_REPORT) ? pData->Columns[c].fmt : LVCFMT_LEFT;
    std::string s = ItemText(hWnd, pData, i, iSub);
    RECT rcCell;
    if (c == 0) rcCell = r.rcLabel;
    else
      {
      int x = r.rcBounds.left + ColumnX(pData, c);
      rcCell = AfxRect(x, r.rcBounds.top, x + pData->Columns[c].cx, r.rcBounds.bottom);
      }
    int iPad = (c == 0) ? 2 : 6;
    RECT rcText = AfxRect(rcCell.left + iPad, rcCell.top, rcCell.right - iPad, rcCell.bottom);
    BOOL fCellHilite = fHilite && (c == 0 || fFullRow);
    if (fCellHilite)
      {
      RECT rcFill = rcCell;
      if (c == 0 && !fFullRow)
        {
        // Only behind the label text
        int tw = TextWdt(pData, s) + 4;
        rcFill.right = std::min((int)rcCell.right, (int)rcCell.left + tw);
        rcFocus = rcFill;
        }
      SetBkColor(hDC, crHilite);
      ExtTextOut(hDC, 0, 0, ETO_OPAQUE, &rcFill, NULL, 0, NULL);
      }
    else if (c == 0 && !fFullRow)
      rcFocus.right = std::min((int)rcCell.right, (int)rcCell.left + TextWdt(pData, s) + 4);
    SetTextColor(hDC, fCellHilite ? crHiliteText : pData->crText);
    UINT nFmt = DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS;
    if ((fmt & LVCFMT_JUSTIFYMASK) == LVCFMT_RIGHT) nFmt |= DT_RIGHT;
    else if ((fmt & LVCFMT_JUSTIFYMASK) == LVCFMT_CENTER) nFmt |= DT_CENTER;
    DrawText(hDC, s.c_str(), -1, &rcText, nFmt);
    }
  if (fFullRow)
    {
    rcFocus = r.rcBounds;
    rcFocus.left = r.rcLabel.left;
    }
  if (pData->fFocus && i == pData->iFocus) DrawFocusRect(hDC, &rcFocus);
  }

void Paint(HWND hWnd, HDC hDC, LVData *pData)
  {
  SelectObject(hDC, pData->hFont ? (HGDIOBJ)pData->hFont : GetStockObject(DEFAULT_GUI_FONT));
  RECT rc = Client(hWnd);
  int iHdr = HeaderHgt(hWnd, pData);
  IntersectClipRect(hDC, 0, iHdr, rc.right, rc.bottom);
  for (int i = 0; i < (int)pData->Items.size(); i++)
    {
    ItemRects r = GetRects(hWnd, pData, i);
    RECT rcInt;
    RECT rcVis = AfxRect(0, iHdr, rc.right, rc.bottom);
    if (!IntersectRect(&rcInt, &r.rcBounds, &rcVis) && !IntersectRect(&rcInt, &r.rcLabel, &rcVis)) continue;
    PaintItem(hWnd, hDC, pData, i);
    }
  // Grid lines
  if (View(hWnd) == LVS_REPORT && (pData->dwExStyle & LVS_EX_GRIDLINES))
    {
    HBRUSH hbr = GetSysColorBrush(COLOR_BTNFACE);
    int iRowHgt = RowHgt(pData);
    for (int y = iHdr + iRowHgt - 1; y < rc.bottom; y += iRowHgt)
      { RECT r = AfxRect(0, y, std::min((int)rc.right, TotalColumnsWdt(pData) - pData->iScrollX), y + 1); FillRect(hDC, &r, hbr); }
    for (int c = 1; c <= (int)pData->Columns.size(); c++)
      {
      int x = ColumnX(pData, c) - pData->iScrollX - 1;
      RECT r = AfxRect(x, iHdr, x + 1, rc.bottom); FillRect(hDC, &r, hbr);
      }
    }
  }

void Scroll(HWND hWnd, LVData *pData, int iBar, int iCode, int iThumb)
  {
  SCROLLINFO si;
  memset(&si, 0, sizeof(si));
  si.cbSize = sizeof(si); si.fMask = SIF_ALL;
  GetScrollInfo(hWnd, iBar, &si);
  int iLine = 1;
  UINT nView = View(hWnd);
  if ((nView == LVS_REPORT && iBar == SB_HORZ) || ((nView == LVS_ICON || nView == LVS_SMALLICON) && iBar == SB_VERT))
    iLine = (nView == LVS_REPORT) ? 8 : RowHgt(pData);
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
  if (nView == LVS_REPORT) { if (iBar == SB_VERT) pData->iTop = iPos; else pData->iScrollX = iPos; }
  else if (nView == LVS_LIST) pData->iTop = iPos;
  else pData->iScrollY = iPos;
  Changed(hWnd, pData);
  }

int NextItem(HWND hWnd, LVData *pData, int iStart, UINT nFlags)
  {
  int n = (int)pData->Items.size();
  UINT nStateMask = nFlags & (LVNI_FOCUSED | LVNI_SELECTED | LVNI_CUT | LVNI_DROPHILITED);
  auto Match = [&](int i) -> BOOL
    {
    UINT s = pData->Items[i].nState;
    if ((nFlags & LVNI_FOCUSED) && !(s & LVIS_FOCUSED)) return FALSE;
    if ((nFlags & LVNI_SELECTED) && !(s & LVIS_SELECTED)) return FALSE;
    if ((nFlags & LVNI_CUT) && !(s & LVIS_CUT)) return FALSE;
    if ((nFlags & LVNI_DROPHILITED) && !(s & LVIS_DROPHILITED)) return FALSE;
    return TRUE;
    };
  (void)nStateMask;
  if (nFlags & (LVNI_ABOVE | LVNI_TOLEFT))
    {
    for (int i = (iStart < 0 ? n : iStart) - 1; i >= 0; i--) if (Match(i)) return i;
    return -1;
    }
  for (int i = iStart + 1; i < n; i++) if (Match(i)) return i;
  return -1;
  }

void SelectOnly(HWND hWnd, LVData *pData, int i)
  {
  for (int k = 0; k < (int)pData->Items.size(); k++)
    if (k != i && (pData->Items[k].nState & LVIS_SELECTED)) SetState(hWnd, pData, k, 0, LVIS_SELECTED);
  if (i >= 0) SetState(hWnd, pData, i, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
  }

void ClickItem(HWND hWnd, LVData *pData, int i, UINT nKeys)
  {
  BOOL fMulti = !(Style(hWnd) & LVS_SINGLESEL);
  if (i < 0)
    {
    if (!(nKeys & (MK_CONTROL | MK_SHIFT)))
      for (int k = 0; k < (int)pData->Items.size(); k++)
        if (pData->Items[k].nState & LVIS_SELECTED) SetState(hWnd, pData, k, 0, LVIS_SELECTED);
    return;
    }
  if (fMulti && (nKeys & MK_SHIFT) && pData->iAnchor >= 0)
    {
    int a = std::min(pData->iAnchor, i), b = std::max(pData->iAnchor, i);
    for (int k = 0; k < (int)pData->Items.size(); k++)
      SetState(hWnd, pData, k, (k >= a && k <= b) ? LVIS_SELECTED : 0, LVIS_SELECTED);
    SetState(hWnd, pData, i, LVIS_FOCUSED, LVIS_FOCUSED);
    }
  else if (fMulti && (nKeys & MK_CONTROL))
    {
    SetState(hWnd, pData, i, (pData->Items[i].nState & LVIS_SELECTED) ^ LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
    pData->iAnchor = i;
    }
  else
    {
    SelectOnly(hWnd, pData, i);
    pData->iAnchor = i;
    }
  }

void KeyMove(HWND hWnd, LVData *pData, int iNew)
  {
  int n = (int)pData->Items.size();
  if (n == 0) return;
  iNew = std::max(0, std::min(iNew, n - 1));
  BOOL fShift = GetKeyState(VK_SHIFT) < 0, fCtrl = GetKeyState(VK_CONTROL) < 0;
  if (fCtrl) SetState(hWnd, pData, iNew, LVIS_FOCUSED, LVIS_FOCUSED);
  else ClickItem(hWnd, pData, iNew, fShift ? MK_SHIFT : 0);
  EnsureVisible(hWnd, pData, iNew);
  }

void SetText(LVEntry &e, int iSub, LPCSTR psz)
  {
  if (iSub < 0) return;
  if ((int)e.Texts.size() <= iSub) { e.Texts.resize(iSub + 1); e.Callback.resize(iSub + 1, FALSE); }
  if (psz == LPSTR_TEXTCALLBACK) { e.Callback[iSub] = TRUE; e.Texts[iSub].clear(); }
  else { e.Callback[iSub] = FALSE; e.Texts[iSub] = psz ? psz : ""; }
  }

BOOL SetItem(HWND hWnd, LVData *pData, const LVITEM *pItem)
  {
  if (!pItem || pItem->iItem < 0 || pItem->iItem >= (int)pData->Items.size()) return FALSE;
  LVEntry &e = pData->Items[pItem->iItem];
  if (pItem->iSubItem > 0)
    {
    // Sub items have only text
    if (pItem->mask & LVIF_TEXT) SetText(e, pItem->iSubItem, pItem->pszText);
    InvalidateRect(hWnd, NULL, TRUE);
    return TRUE;
    }
  if (pItem->mask & LVIF_TEXT) SetText(e, 0, pItem->pszText);
  if (pItem->mask & LVIF_IMAGE) e.iImage = pItem->iImage;
  if (pItem->mask & LVIF_PARAM) e.lParam = pItem->lParam;
  if (pItem->mask & LVIF_INDENT) e.iIndent = pItem->iIndent;
  if (pItem->mask & LVIF_STATE) SetState(hWnd, pData, pItem->iItem, pItem->state, pItem->stateMask);
  Changed(hWnd, pData);
  return TRUE;
  }

BOOL GetItem(HWND hWnd, LVData *pData, LVITEM *pItem)
  {
  if (!pItem || pItem->iItem < 0 || pItem->iItem >= (int)pData->Items.size()) return FALSE;
  LVEntry &e = pData->Items[pItem->iItem];
  if (pItem->mask & LVIF_TEXT)
    {
    BOOL fCallback = pItem->iSubItem < (int)e.Callback.size() && e.Callback[pItem->iSubItem];
    if (fCallback) pItem->pszText = LPSTR_TEXTCALLBACK;
    else if (pItem->pszText && pItem->cchTextMax > 0)
      lstrcpyn(pItem->pszText, pItem->iSubItem < (int)e.Texts.size() ? e.Texts[pItem->iSubItem].c_str() : "", pItem->cchTextMax);
    }
  if (pItem->iSubItem == 0)
    {
    if (pItem->mask & LVIF_IMAGE) pItem->iImage = e.iImage;
    if (pItem->mask & LVIF_PARAM) pItem->lParam = e.lParam;
    if (pItem->mask & LVIF_INDENT) pItem->iIndent = e.iIndent;
    if (pItem->mask & LVIF_STATE) pItem->state = e.nState & pItem->stateMask;
    }
  return TRUE;
  }

void DeleteItem(HWND hWnd, LVData *pData, int i, BOOL fNotify)
  {
  if (fNotify)
    {
    NMLISTVIEW nm;
    memset(&nm, 0, sizeof(nm));
    nm.iItem = i; nm.lParam = pData->Items[i].lParam;
    AfxSendNotify(hWnd, LVN_DELETEITEM, &nm.hdr);
    }
  if (i >= (int)pData->Items.size()) return;
  pData->Items.erase(pData->Items.begin() + i);
  if (pData->iFocus == i) pData->iFocus = -1; else if (pData->iFocus > i) pData->iFocus--;
  if (pData->iAnchor == i) pData->iAnchor = -1; else if (pData->iAnchor > i) pData->iAnchor--;
  }

LVData *g_pSortData;
PFNLVCOMPARE g_pfnSort;
LPARAM g_lSortParam;

} // namespace

//==================================================================================
// SysListView32
//==================================================================================

LRESULT CALLBACK AfxListViewProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  LVData *pData = GetData(hWnd);
  switch (nMsg)
    {
    case WM_NCCREATE:
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_CREATE:
      if (!(Style(hWnd) & LVS_NOCOLUMNHEADER))
        {
        pData->hHeader = CreateWindowEx(0, WC_HEADER, "", WS_CHILD | ((View(hWnd) == LVS_REPORT) ? WS_VISIBLE : 0),
                                        0, 0, Client(hWnd).right, HeaderHgt(hWnd, pData), hWnd, (HMENU)0,
                                        hWnd->hInstance, NULL);
        }
      UpdateScroll(hWnd, pData);
      return 0;
    case WM_NCDESTROY:
      delete pData;
      AfxSetCtrlData(hWnd, NULL);
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_DESTROY:
      {
      // LVN_DELETEALLITEMS, then the items
      NMLISTVIEW nm;
      memset(&nm, 0, sizeof(nm));
      nm.iItem = -1;
      BOOL fNoItemNotify = (BOOL)AfxSendNotify(hWnd, LVN_DELETEALLITEMS, &nm.hdr);
      while (!pData->Items.empty()) DeleteItem(hWnd, pData, (int)pData->Items.size() - 1, !fNoItemNotify);
      if (!(Style(hWnd) & LVS_SHAREIMAGELISTS))
        for (HIMAGELIST &himl : pData->himl) if (himl) { ImageList_Destroy(himl); himl = NULL; }
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
      }
    case WM_SETFONT:
      pData->hFont = (HFONT)wParam;
      if (pData->hHeader) SendMessage(pData->hHeader, WM_SETFONT, wParam, lParam);
      UpdateScroll(hWnd, pData);
      if (LOWORD(lParam)) InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case WM_GETFONT:
      return (LRESULT)pData->hFont;
    case WM_SIZE:
    case WM_STYLECHANGED:
      UpdateScroll(hWnd, pData);
      InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case WM_ERASEBKGND:
      if (pData->crBk != CLR_NONE)
        {
        RECT rc = Client(hWnd);
        HBRUSH hbr = CreateSolidBrush(pData->crBk);
        FillRect((HDC)wParam, &rc, hbr);
        DeleteObject(hbr);
        }
      return TRUE;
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
      if (pData->fFocus && pData->iFocus < 0 && !pData->Items.empty())
        SetState(hWnd, pData, 0, LVIS_FOCUSED, LVIS_FOCUSED);
      InvalidateRect(hWnd, NULL, TRUE);
      AfxNotifyCode(hWnd, pData->fFocus ? NM_SETFOCUS : NM_KILLFOCUS);
      return 0;
    case WM_GETDLGCODE:
      return DLGC_WANTARROWS | DLGC_WANTCHARS;
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
    case WM_RBUTTONDBLCLK:
      {
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      SetFocus(hWnd);
      int i = HitTest(hWnd, pData, pt, NULL);
      if (nMsg == WM_LBUTTONDOWN) ClickItem(hWnd, pData, i, (UINT)wParam);
      else if (nMsg == WM_RBUTTONDOWN && i >= 0 && !(pData->Items[i].nState & LVIS_SELECTED)) ClickItem(hWnd, pData, i, 0);
      UINT nCode = NM_CLICK;
      if (nMsg == WM_RBUTTONDOWN) nCode = NM_RCLICK;
      else if (nMsg == WM_LBUTTONDBLCLK) nCode = NM_DBLCLK;
      else if (nMsg == WM_RBUTTONDBLCLK) nCode = NM_RDBLCLK;
      AfxNotifyCode(hWnd, nCode);
      return 0;
      }
    case WM_SYSKEYDOWN:
      {
      // Alt+key: the parent hears of it (the roster and crew open the
      // properties on Alt+Enter), the rest is the default processing
      NMLVKEYDOWN nm;
      memset(&nm, 0, sizeof(nm));
      nm.wVKey = (WORD)wParam; nm.flags = HIWORD(lParam);
      AfxSendNotify(hWnd, LVN_KEYDOWN, &nm.hdr);
      break;
      }
    case WM_KEYDOWN:
      {
      NMLVKEYDOWN nm;
      memset(&nm, 0, sizeof(nm));
      // The flags are the key message's HIWORD(lParam) (KF_ALTDOWN ...)
      nm.wVKey = (WORD)wParam; nm.flags = HIWORD(lParam);
      AfxSendNotify(hWnd, LVN_KEYDOWN, &nm.hdr);
      int iCur = pData->iFocus, n = (int)pData->Items.size();
      int iPage = std::max(1, CountPerPage(hWnd, pData) - 1);
      UINT nView = View(hWnd);
      int iStepRow = 1;
      if (nView == LVS_ICON || nView == LVS_SMALLICON)
        {
        SIZE szCell = (nView == LVS_ICON) ? IconSpacing(pData) : SIZE{ ListCellWdt(hWnd, pData), RowHgt(pData) };
        iStepRow = std::max(1, (int)Client(hWnd).right / (int)szCell.cx);
        }
      int iRows = (nView == LVS_LIST) ? RowsPerColumn(hWnd, pData) : 1;
      switch (wParam)
        {
        case VK_UP: KeyMove(hWnd, pData, iCur < 0 ? 0 : iCur - (nView == LVS_REPORT || nView == LVS_LIST ? 1 : iStepRow)); break;
        case VK_DOWN: KeyMove(hWnd, pData, iCur < 0 ? 0 : iCur + (nView == LVS_REPORT || nView == LVS_LIST ? 1 : iStepRow)); break;
        case VK_LEFT: if (nView != LVS_REPORT) KeyMove(hWnd, pData, iCur - (nView == LVS_LIST ? iRows : 1)); else Scroll(hWnd, pData, SB_HORZ, SB_LINEUP, 0); break;
        case VK_RIGHT: if (nView != LVS_REPORT) KeyMove(hWnd, pData, iCur + (nView == LVS_LIST ? iRows : 1)); else Scroll(hWnd, pData, SB_HORZ, SB_LINEDOWN, 0); break;
        case VK_HOME: KeyMove(hWnd, pData, 0); break;
        case VK_END: KeyMove(hWnd, pData, n - 1); break;
        case VK_PRIOR: KeyMove(hWnd, pData, iCur - iPage); break;
        case VK_NEXT: KeyMove(hWnd, pData, iCur + iPage); break;
        case VK_SPACE: if (iCur >= 0) ClickItem(hWnd, pData, iCur, GetKeyState(VK_CONTROL) < 0 ? MK_CONTROL : 0); break;
        case VK_RETURN: AfxNotifyCode(hWnd, NM_RETURN); break;
        }
      return 0;
      }
    case WM_VSCROLL:
    case WM_HSCROLL:
      Scroll(hWnd, pData, nMsg == WM_VSCROLL ? SB_VERT : SB_HORZ, LOWORD(wParam), (short)HIWORD(wParam));
      return 0;
    case WM_MOUSEWHEEL:
      {
      int iDelta = (short)HIWORD(wParam);
      int iBar = View(hWnd) == LVS_LIST ? SB_HORZ : SB_VERT;
      for (int k = 0; k < 3; k++) Scroll(hWnd, pData, iBar, iDelta > 0 ? SB_LINEUP : SB_LINEDOWN, 0);
      return 0;
      }

    // The header
    case AFXLV_GETDATA:
      return (LRESULT)pData;
    case AFXLV_HDRCLICK:
      {
      NMLISTVIEW nm;
      memset(&nm, 0, sizeof(nm));
      nm.iItem = -1;
      nm.iSubItem = ((int)wParam < (int)pData->Columns.size()) ? pData->Columns[wParam].iSubItem : (int)wParam;
      AfxSendNotify(hWnd, LVN_COLUMNCLICK, &nm.hdr);
      return 0;
      }
    case AFXLV_HDRRESIZE:
      if ((int)wParam < (int)pData->Columns.size()) pData->Columns[wParam].cx = std::max(0, (int)lParam);
      Changed(hWnd, pData);
      return 0;

    // Attributes
    case LVM_GETBKCOLOR: return pData->crBk;
    case LVM_SETBKCOLOR: pData->crBk = (COLORREF)lParam; InvalidateRect(hWnd, NULL, TRUE); return TRUE;
    case LVM_GETTEXTCOLOR: return pData->crText;
    case LVM_SETTEXTCOLOR: pData->crText = (COLORREF)lParam; InvalidateRect(hWnd, NULL, TRUE); return TRUE;
    case LVM_GETTEXTBKCOLOR: return pData->crTextBk;
    case LVM_SETTEXTBKCOLOR: pData->crTextBk = (COLORREF)lParam; InvalidateRect(hWnd, NULL, TRUE); return TRUE;
    case LVM_GETIMAGELIST:
      return (wParam <= LVSIL_STATE) ? (LRESULT)pData->himl[wParam] : 0;
    case LVM_SETIMAGELIST:
      {
      if (wParam > LVSIL_STATE) return 0;
      HIMAGELIST himlOld = pData->himl[wParam];
      pData->himl[wParam] = (HIMAGELIST)lParam;
      Changed(hWnd, pData);
      return (LRESULT)himlOld;
      }
    case LVM_GETITEMCOUNT:
      return (LRESULT)pData->Items.size();
    case LVM_GETITEM:
      return GetItem(hWnd, pData, (LVITEM*)lParam);
    case LVM_SETITEM:
      return SetItem(hWnd, pData, (const LVITEM*)lParam);
    case LVM_INSERTITEM:
      {
      const LVITEM *pItem = (const LVITEM*)lParam;
      if (!pItem || pItem->iSubItem != 0) return -1;
      LVEntry e;
      e.iImage = 0; e.lParam = 0; e.nState = 0; e.iIndent = 0;
      e.ptPos.x = e.ptPos.y = 0; e.fPosSet = FALSE;
      e.Texts.resize(1); e.Callback.resize(1, FALSE);
      if (pItem->mask & LVIF_TEXT) SetText(e, 0, pItem->pszText);
      if (pItem->mask & LVIF_IMAGE) e.iImage = pItem->iImage;
      if (pItem->mask & LVIF_PARAM) e.lParam = pItem->lParam;
      if (pItem->mask & LVIF_INDENT) e.iIndent = pItem->iIndent;
      UINT nState = 0, nStateMask = 0;
      if (pItem->mask & LVIF_STATE) { nState = pItem->state; nStateMask = pItem->stateMask; }
      // Insertion point (sorted lists by text)
      int n = (int)pData->Items.size();
      int i = std::max(0, std::min(pItem->iItem, n));
      DWORD dwStyle = Style(hWnd);
      if (dwStyle & (LVS_SORTASCENDING | LVS_SORTDESCENDING))
        {
        BOOL fDesc = (dwStyle & LVS_SORTDESCENDING) != 0;
        i = 0;
        while (i < n)
          {
          int c = _stricmp(e.Texts[0].c_str(), pData->Items[i].Texts.empty() ? "" : pData->Items[i].Texts[0].c_str());
          if (fDesc ? c > 0 : c < 0) break;
          i++;
          }
        }
      pData->Items.insert(pData->Items.begin() + i, e);
      if (pData->iFocus >= i) pData->iFocus++;
      if (pData->iAnchor >= i) pData->iAnchor++;
      // The state goes through the notifications (except the image bits)
      pData->Items[i].nState = nState & nStateMask & ~(LVIS_SELECTED | LVIS_FOCUSED);
      NMLISTVIEW nm;
      memset(&nm, 0, sizeof(nm));
      nm.iItem = i; nm.lParam = e.lParam;
      AfxSendNotify(hWnd, LVN_INSERTITEM, &nm.hdr);
      if (nStateMask & (LVIS_SELECTED | LVIS_FOCUSED))
        SetState(hWnd, pData, i, nState, nStateMask & (LVIS_SELECTED | LVIS_FOCUSED));
      Changed(hWnd, pData);
      return i;
      }
    case LVM_DELETEITEM:
      {
      int i = (int)wParam;
      if (i < 0 || i >= (int)pData->Items.size()) return FALSE;
      DeleteItem(hWnd, pData, i, TRUE);
      Changed(hWnd, pData);
      return TRUE;
      }
    case LVM_DELETEALLITEMS:
      {
      NMLISTVIEW nm;
      memset(&nm, 0, sizeof(nm));
      nm.iItem = -1;
      BOOL fNoItemNotify = (BOOL)AfxSendNotify(hWnd, LVN_DELETEALLITEMS, &nm.hdr);
      while (!pData->Items.empty()) DeleteItem(hWnd, pData, (int)pData->Items.size() - 1, !fNoItemNotify);
      pData->iTop = pData->iScrollX = pData->iScrollY = 0;
      pData->iFocus = pData->iAnchor = -1;
      Changed(hWnd, pData);
      return TRUE;
      }
    case LVM_GETCALLBACKMASK:
      return pData->nCallbackMask;
    case LVM_SETCALLBACKMASK:
      pData->nCallbackMask = (UINT)wParam;
      return TRUE;
    case LVM_GETNEXTITEM:
      return NextItem(hWnd, pData, (int)(INT_PTR)wParam, LOWORD(lParam));
    case LVM_FINDITEM:
      {
      const LVFINDINFO *pInfo = (const LVFINDINFO*)lParam;
      if (!pInfo) return -1;
      int n = (int)pData->Items.size();
      for (int i = (int)(INT_PTR)wParam + 1; i < n; i++)
        {
        if ((pInfo->flags & LVFI_PARAM) && pData->Items[i].lParam == pInfo->lParam) return i;
        if ((pInfo->flags & LVFI_STRING) && pInfo->psz)
          {
          std::string s = ItemText(hWnd, pData, i, 0);
          if (pInfo->flags & LVFI_PARTIAL) { if (!_strnicmp(s.c_str(), pInfo->psz, strlen(pInfo->psz))) return i; }
          else if (!_stricmp(s.c_str(), pInfo->psz)) return i;
          }
        }
      return -1;
      }
    case LVM_GETITEMRECT:
      {
      RECT *prc = (RECT*)lParam;
      int i = (int)wParam;
      if (!prc || i < 0 || i >= (int)pData->Items.size()) return FALSE;
      ItemRects r = GetRects(hWnd, pData, i);
      switch (prc->left)
        {
        case LVIR_ICON: *prc = (View(hWnd) == LVS_ICON || pData->himl[LVSIL_SMALL]) ? r.rcIcon : r.rcState; break;
        case LVIR_LABEL: *prc = r.rcLabel; break;
        case LVIR_SELECTBOUNDS:
          {
          RECT rc = r.rcIcon; UnionRect(&rc, &rc, &r.rcLabel);
          if (View(hWnd) == LVS_REPORT && (pData->dwExStyle & LVS_EX_FULLROWSELECT)) rc = r.rcBounds;
          *prc = rc;
          break;
          }
        default:
          if (View(hWnd) == LVS_ICON) { RECT rc = r.rcIcon; UnionRect(&rc, &rc, &r.rcLabel); *prc = rc; }
          else *prc = r.rcBounds;
          break;
        }
      return TRUE;
      }
    case LVM_SETITEMPOSITION:
    case LVM_SETITEMPOSITION32:
      {
      int i = (int)wParam;
      if (i < 0 || i >= (int)pData->Items.size()) return FALSE;
      POINT pt;
      if (nMsg == LVM_SETITEMPOSITION) { pt.x = GET_X_LPARAM(lParam); pt.y = GET_Y_LPARAM(lParam); }
      else if (lParam) pt = *(POINT*)lParam; else return FALSE;
      pData->Items[i].ptPos = pt;
      pData->Items[i].fPosSet = TRUE;
      Changed(hWnd, pData);
      return TRUE;
      }
    case LVM_GETITEMPOSITION:
      {
      int i = (int)wParam;
      if (!lParam || i < 0 || i >= (int)pData->Items.size()) return FALSE;
      ItemRects r = GetRects(hWnd, pData, i);
      ((POINT*)lParam)->x = r.rcBounds.left;
      ((POINT*)lParam)->y = r.rcBounds.top;
      return TRUE;
      }
    case LVM_GETSTRINGWIDTH:
      return lParam ? TextWdt(pData, (const char*)lParam) : 0;
    case LVM_HITTEST:
      {
      LVHITTESTINFO *pInfo = (LVHITTESTINFO*)lParam;
      if (!pInfo) return -1;
      pInfo->iItem = HitTest(hWnd, pData, pInfo->pt, &pInfo->flags);
      return pInfo->iItem;
      }
    case LVM_ENSUREVISIBLE:
      EnsureVisible(hWnd, pData, (int)wParam);
      return TRUE;
    case LVM_SCROLL:
      {
      int dx = (int)(INT_PTR)wParam, dy = (int)lParam;
      switch (View(hWnd))
        {
        case LVS_REPORT: pData->iScrollX += dx; pData->iTop += dy / RowHgt(pData); break;
        case LVS_LIST: pData->iTop += dx / std::max(1, ListCellWdt(hWnd, pData)); break;
        default: pData->iScrollY += dy; break;
        }
      Changed(hWnd, pData);
      return TRUE;
      }
    case LVM_REDRAWITEMS:
    case LVM_UPDATE:
      InvalidateRect(hWnd, NULL, TRUE);
      return TRUE;
    case LVM_ARRANGE:
      Arrange(hWnd, pData, TRUE);
      Changed(hWnd, pData);
      return TRUE;
    case LVM_EDITLABEL:
    case LVM_GETEDITCONTROL:
    case LVM_CREATEDRAGIMAGE:
      return 0;
    case LVM_GETCOLUMN:
      {
      LVCOLUMN *pCol = (LVCOLUMN*)lParam;
      int c = (int)wParam;
      if (!pCol || c < 0 || c >= (int)pData->Columns.size()) return FALSE;
      LVColumn &col = pData->Columns[c];
      if (pCol->mask & LVCF_FMT) pCol->fmt = col.fmt;
      if (pCol->mask & LVCF_WIDTH) pCol->cx = col.cx;
      if ((pCol->mask & LVCF_TEXT) && pCol->pszText && pCol->cchTextMax > 0) lstrcpyn(pCol->pszText, col.strText.c_str(), pCol->cchTextMax);
      if (pCol->mask & LVCF_SUBITEM) pCol->iSubItem = col.iSubItem;
      return TRUE;
      }
    case LVM_SETCOLUMN:
      {
      const LVCOLUMN *pCol = (const LVCOLUMN*)lParam;
      int c = (int)wParam;
      if (!pCol || c < 0 || c >= (int)pData->Columns.size()) return FALSE;
      LVColumn &col = pData->Columns[c];
      if (pCol->mask & LVCF_FMT) col.fmt = pCol->fmt;
      if (pCol->mask & LVCF_WIDTH) col.cx = pCol->cx;
      if ((pCol->mask & LVCF_TEXT) && pCol->pszText) col.strText = pCol->pszText;
      if (pCol->mask & LVCF_SUBITEM) col.iSubItem = pCol->iSubItem;
      Changed(hWnd, pData);
      return TRUE;
      }
    case LVM_INSERTCOLUMN:
      {
      const LVCOLUMN *pCol = (const LVCOLUMN*)lParam;
      if (!pCol) return -1;
      int c = std::max(0, std::min((int)wParam, (int)pData->Columns.size()));
      LVColumn col;
      col.fmt = (pCol->mask & LVCF_FMT) ? pCol->fmt : LVCFMT_LEFT;
      if (c == 0) col.fmt = (col.fmt & ~LVCFMT_JUSTIFYMASK) | LVCFMT_LEFT; // the first column is always left aligned
      col.cx = (pCol->mask & LVCF_WIDTH) ? pCol->cx : 0;
      col.strText = ((pCol->mask & LVCF_TEXT) && pCol->pszText) ? pCol->pszText : "";
      col.iSubItem = (pCol->mask & LVCF_SUBITEM) ? pCol->iSubItem : c;
      pData->Columns.insert(pData->Columns.begin() + c, col);
      Changed(hWnd, pData);
      return c;
      }
    case LVM_DELETECOLUMN:
      {
      int c = (int)wParam;
      if (c < 0 || c >= (int)pData->Columns.size()) return FALSE;
      pData->Columns.erase(pData->Columns.begin() + c);
      Changed(hWnd, pData);
      return TRUE;
      }
    case LVM_GETCOLUMNWIDTH:
      {
      int c = (int)wParam;
      if (View(hWnd) == LVS_LIST) return ListCellWdt(hWnd, pData);
      if (c < 0 || c >= (int)pData->Columns.size()) return 0;
      return pData->Columns[c].cx;
      }
    case LVM_SETCOLUMNWIDTH:
      {
      int c = (int)wParam, cx = (short)LOWORD(lParam);
      if (c < 0 || c >= (int)pData->Columns.size()) return FALSE;
      if (cx == LVSCW_AUTOSIZE) cx = AutoWidth(hWnd, pData, c, FALSE);
      else if (cx == LVSCW_AUTOSIZE_USEHEADER) cx = AutoWidth(hWnd, pData, c, TRUE);
      pData->Columns[c].cx = std::max(cx, 0);
      Changed(hWnd, pData);
      return TRUE;
      }
    case LVM_GETHEADER:
      return (LRESULT)pData->hHeader;
    case LVM_GETVIEWRECT:
      {
      RECT *prc = (RECT*)lParam;
      if (!prc) return FALSE;
      RECT rc = AfxRect(0, 0, 0, 0);
      for (int i = 0; i < (int)pData->Items.size(); i++)
        {
        ItemRects r = GetRects(hWnd, pData, i);
        UnionRect(&rc, &rc, &r.rcBounds);
        }
      *prc = rc;
      return TRUE;
      }
    case LVM_GETTOPINDEX:
      return (View(hWnd) == LVS_REPORT) ? pData->iTop : (View(hWnd) == LVS_LIST ? pData->iTop * RowsPerColumn(hWnd, pData) : 0);
    case LVM_GETCOUNTPERPAGE:
      return CountPerPage(hWnd, pData);
    case LVM_GETORIGIN:
      if (!lParam) return FALSE;
      ((POINT*)lParam)->x = 0;
      ((POINT*)lParam)->y = (View(hWnd) == LVS_ICON || View(hWnd) == LVS_SMALLICON) ? pData->iScrollY : 0;
      return (View(hWnd) == LVS_ICON || View(hWnd) == LVS_SMALLICON);
    case LVM_SETITEMSTATE:
      {
      const LVITEM *pItem = (const LVITEM*)lParam;
      if (!pItem) return FALSE;
      int i = (int)(INT_PTR)wParam;
      if (i == -1)
        {
        for (int k = 0; k < (int)pData->Items.size(); k++) SetState(hWnd, pData, k, pItem->state, pItem->stateMask);
        return TRUE;
        }
      return SetState(hWnd, pData, i, pItem->state, pItem->stateMask);
      }
    case LVM_GETITEMSTATE:
      {
      int i = (int)wParam;
      if (i < 0 || i >= (int)pData->Items.size()) return 0;
      return pData->Items[i].nState & (UINT)lParam;
      }
    case LVM_GETITEMTEXT:
      {
      LVITEM *pItem = (LVITEM*)lParam;
      int i = (int)wParam;
      if (!pItem || !pItem->pszText || pItem->cchTextMax <= 0 || i < 0 || i >= (int)pData->Items.size()) return 0;
      std::string s = ItemText(hWnd, pData, i, pItem->iSubItem);
      lstrcpyn(pItem->pszText, s.c_str(), pItem->cchTextMax);
      return (LRESULT)strlen(pItem->pszText);
      }
    case LVM_SETITEMTEXT:
      {
      const LVITEM *pItem = (const LVITEM*)lParam;
      int i = (int)wParam;
      if (!pItem || i < 0 || i >= (int)pData->Items.size()) return FALSE;
      SetText(pData->Items[i], pItem->iSubItem, pItem->pszText);
      Changed(hWnd, pData);
      return TRUE;
      }
    case LVM_SETITEMCOUNT:
      pData->Items.reserve(wParam);
      return TRUE;
    case LVM_SORTITEMS:
      {
      PFNLVCOMPARE pfn = (PFNLVCOMPARE)lParam;
      if (!pfn) return FALSE;
      // Keep the focus/anchor on the same items
      int iFocusParamIdx = pData->iFocus, iAnchorIdx = pData->iAnchor;
      for (int k = 0; k < (int)pData->Items.size(); k++) pData->Items[k].iIndent = (pData->Items[k].iIndent & 0xffff) | (k << 16);
      LVData *pOld = g_pSortData; PFNLVCOMPARE pfnOld = g_pfnSort; LPARAM lOld = g_lSortParam;
      g_pSortData = pData; g_pfnSort = pfn; g_lSortParam = (LPARAM)wParam;
      std::stable_sort(pData->Items.begin(), pData->Items.end(),
                       [](const LVEntry &a, const LVEntry &b) { return g_pfnSort(a.lParam, b.lParam, g_lSortParam) < 0; });
      g_pSortData = pOld; g_pfnSort = pfnOld; g_lSortParam = lOld;
      for (int k = 0; k < (int)pData->Items.size(); k++)
        {
        int iOld = pData->Items[k].iIndent >> 16;
        pData->Items[k].iIndent &= 0xffff;
        if (iOld == iFocusParamIdx) pData->iFocus = k;
        if (iOld == iAnchorIdx) pData->iAnchor = k;
        }
      Arrange(hWnd, pData, TRUE);
      Changed(hWnd, pData);
      return TRUE;
      }
    case LVM_GETSELECTEDCOUNT:
      {
      int n = 0;
      for (LVEntry &e : pData->Items) if (e.nState & LVIS_SELECTED) n++;
      return n;
      }
    case LVM_GETITEMSPACING:
      {
      SIZE sz = wParam ? SIZE{ ListCellWdt(hWnd, pData), RowHgt(pData) } : IconSpacing(pData);
      return MAKELONG(sz.cx, sz.cy);
      }
    case LVM_SETICONSPACING:
      return MAKELONG(IconSpacing(pData).cx, IconSpacing(pData).cy);
    case LVM_SETEXTENDEDLISTVIEWSTYLE:
      {
      DWORD dwOld = pData->dwExStyle;
      DWORD dwMask = wParam ? (DWORD)wParam : 0xffffffff;
      pData->dwExStyle = (pData->dwExStyle & ~dwMask) | ((DWORD)lParam & dwMask);
      InvalidateRect(hWnd, NULL, TRUE);
      return dwOld;
      }
    case LVM_GETEXTENDEDLISTVIEWSTYLE:
      return pData->dwExStyle;
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }

//==================================================================================
// SysHeader32 (the list view's column header)
//==================================================================================

namespace
{

struct HdrData
  {
  HFONT hFont;
  int iPressed;      // column held down (-1)
  BOOL fPressedIn;   // the cursor is still on it
  int iResize;       // column being resized (-1)
  int iResizeStartX, iResizeStartWdt;
  HdrData() : hFont(NULL), iPressed(-1), fPressedIn(FALSE), iResize(-1), iResizeStartX(0), iResizeStartWdt(0) {}
  };

HdrData *GetHdr(HWND hWnd)
  {
  HdrData *pData = (HdrData*)AfxGetCtrlData(hWnd);
  if (!pData) { pData = new HdrData; AfxSetCtrlData(hWnd, pData); }
  return pData;
  }

LVData *HdrList(HWND hWnd)
  {
  HWND hParent = GetParent(hWnd);
  if (!hParent || !hParent->pClass || _stricmp(hParent->pClass->strName.c_str(), WC_LISTVIEW)) return NULL;
  return (LVData*)SendMessage(hParent, AFXLV_GETDATA, 0, 0);
  }

// The column at x (iBorder: the column whose right border is near x)
int HdrColumnAt(LVData *pList, int x, int *piBorder)
  {
  if (piBorder) *piBorder = -1;
  int cx = -pList->iScrollX;
  for (int c = 0; c < (int)pList->Columns.size(); c++)
    {
    int r = cx + pList->Columns[c].cx;
    if (piBorder && abs(x - r) <= 3) *piBorder = c;
    if (x >= cx && x < r) return c;
    cx = r;
    }
  return -1;
  }

void HdrPaint(HWND hWnd, HDC hDC, HdrData *pData)
  {
  RECT rc;
  GetClientRect(hWnd, &rc);
  FillRect(hDC, &rc, GetSysColorBrush(COLOR_BTNFACE));
  LVData *pList = HdrList(hWnd);
  HFONT hFont = pData->hFont ? pData->hFont : (pList ? pList->hFont : NULL);
  SelectObject(hDC, hFont ? (HGDIOBJ)hFont : GetStockObject(DEFAULT_GUI_FONT));
  SetBkMode(hDC, TRANSPARENT);
  SetTextColor(hDC, GetSysColor(COLOR_BTNTEXT));
  int x = pList ? -pList->iScrollX : 0;
  if (pList)
    for (int c = 0; c < (int)pList->Columns.size(); c++)
      {
      LVColumn &col = pList->Columns[c];
      RECT rcItem = AfxRect(x, 0, x + col.cx, rc.bottom);
      BOOL fDown = c == pData->iPressed && pData->fPressedIn;
      if (col.cx > 0)
        {
        RECT rcEdge = rcItem;
        if (fDown) DrawEdge(hDC, &rcEdge, BDR_SUNKENOUTER, BF_RECT | BF_FLAT);
        else DrawEdge(hDC, &rcEdge, EDGE_RAISED, BF_RECT | BF_SOFT);
        RECT rcText = AfxRect(rcItem.left + 6 + (fDown ? 1 : 0), rcItem.top + (fDown ? 1 : 0), rcItem.right - 6, rcItem.bottom - 1);
        UINT nFmt = DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS;
        if ((col.fmt & LVCFMT_JUSTIFYMASK) == LVCFMT_RIGHT) nFmt |= DT_RIGHT;
        else if ((col.fmt & LVCFMT_JUSTIFYMASK) == LVCFMT_CENTER) nFmt |= DT_CENTER;
        DrawText(hDC, col.strText.c_str(), -1, &rcText, nFmt);
        }
      x += col.cx;
      }
  // The empty part right of the columns is a raised button too
  if (x < rc.right)
    {
    RECT rcRest = AfxRect(x, 0, rc.right + 2, rc.bottom);
    DrawEdge(hDC, &rcRest, EDGE_RAISED, BF_RECT | BF_SOFT);
    }
  }

} // namespace

LRESULT CALLBACK AfxHeaderProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  HdrData *pData = GetHdr(hWnd);
  switch (nMsg)
    {
    case WM_NCCREATE:
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_NCDESTROY:
      delete pData;
      AfxSetCtrlData(hWnd, NULL);
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_SETFONT:
      pData->hFont = (HFONT)wParam;
      if (LOWORD(lParam)) InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case WM_GETFONT:
      return (LRESULT)pData->hFont;
    case WM_ERASEBKGND:
      return TRUE;
    case WM_PAINT:
      {
      if (wParam) { HdrPaint(hWnd, (HDC)wParam, pData); return 0; }
      PAINTSTRUCT ps;
      HDC hDC = BeginPaint(hWnd, &ps);
      HdrPaint(hWnd, hDC, pData);
      EndPaint(hWnd, &ps);
      return 0;
      }
    case WM_LBUTTONDOWN:
      {
      LVData *pList = HdrList(hWnd);
      if (!pList) return 0;
      int x = GET_X_LPARAM(lParam), iBorder;
      int c = HdrColumnAt(pList, x, &iBorder);
      if (iBorder >= 0)
        {
        pData->iResize = iBorder;
        pData->iResizeStartX = x;
        pData->iResizeStartWdt = pList->Columns[iBorder].cx;
        }
      else if (c >= 0)
        {
        pData->iPressed = c;
        pData->fPressedIn = TRUE;
        InvalidateRect(hWnd, NULL, TRUE);
        }
      SetCapture(hWnd);
      return 0;
      }
    case WM_MOUSEMOVE:
      {
      LVData *pList = HdrList(hWnd);
      if (!pList || GetCapture() != hWnd) return 0;
      int x = GET_X_LPARAM(lParam);
      if (pData->iResize >= 0)
        SendMessage(GetParent(hWnd), AFXLV_HDRRESIZE, pData->iResize, std::max(0, pData->iResizeStartWdt + x - pData->iResizeStartX));
      else if (pData->iPressed >= 0)
        {
        BOOL fIn = HdrColumnAt(pList, x, NULL) == pData->iPressed && GET_Y_LPARAM(lParam) >= 0;
        if (fIn != pData->fPressedIn) { pData->fPressedIn = fIn; InvalidateRect(hWnd, NULL, TRUE); }
        }
      return 0;
      }
    case WM_LBUTTONUP:
    case WM_CAPTURECHANGED:
      {
      if (nMsg == WM_LBUTTONUP && GetCapture() == hWnd) ReleaseCapture();
      int iClicked = (pData->iPressed >= 0 && pData->fPressedIn && nMsg == WM_LBUTTONUP) ? pData->iPressed : -1;
      pData->iPressed = -1; pData->fPressedIn = FALSE; pData->iResize = -1;
      InvalidateRect(hWnd, NULL, TRUE);
      if (iClicked >= 0) SendMessage(GetParent(hWnd), AFXLV_HDRCLICK, iClicked, 0);
      return 0;
      }
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }
