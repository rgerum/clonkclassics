/* Port: mini MFC for the Clonk 4 frontend: the tab control (SysTabControl32) */

/* Port: comctl32 4.71's tab control as the frontend uses it: tabs on top,
   single or multiple rows, text and image list icons, owner draw
   (TCS_OWNERDRAWFIXED sends WM_DRAWITEM with ODT_TAB to the parent, which
   CMainTabCtrl answers), TCM_ADJUSTRECT for the pages, TCN_SELCHANGING/
   TCN_SELCHANGE. Drawn in the Windows 95 look. A single row that does not
   fit is clipped (no scroll arrows). */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <algorithm>
#include <string>

namespace
{

struct TabItem
  {
  std::string strText;
  int iImage;
  LPARAM lParam;
  DWORD dwState;
  RECT rc;   // the unselected tab's rect (client coordinates)
  int iRow;  // 0 = the row next to the body
  };

struct TabData
  {
  std::vector<TabItem> Items;
  int iCurSel, iCurFocus;
  HIMAGELIST himl;
  HFONT hFont;
  int iFixedWdt, iFixedHgt; // TCM_SETITEMSIZE (0 = automatic)
  int iPadX, iPadY;         // TCM_SETPADDING
  int iItemHgt, iRows;
  BOOL fFocus;
  TabData() : iCurSel(-1), iCurFocus(-1), himl(NULL), hFont(NULL), iFixedWdt(0), iFixedHgt(0),
              iPadX(6), iPadY(3), iItemHgt(18), iRows(1), fFocus(FALSE) {}
  };

const int TabRaise = 2;    // the selected tab is this much higher and wider
const int TabBorder = 2;   // the body's raised edge
const int TabMargin = 2;   // display area inside the edge

TabData *GetData(HWND hWnd)
  {
  TabData *pData = (TabData*)AfxGetCtrlData(hWnd);
  if (!pData) { pData = new TabData; AfxSetCtrlData(hWnd, pData); }
  return pData;
  }

int ClientWdt(HWND hWnd) { RECT rc; GetClientRect(hWnd, &rc); return rc.right; }

// The top of the body (below the tab rows)
int BodyTop(TabData *pData) { return TabRaise + pData->iRows * pData->iItemHgt; }

void Layout(HWND hWnd, TabData *pData)
  {
  DWORD dwStyle = GetWindowLong(hWnd, GWL_STYLE);
  AfxFont *pFont = AfxFontFromHandle(pData->hFont);
  int cxImage = 0, cyImage = 0;
  if (pData->himl) ImageList_GetIconSize(pData->himl, &cxImage, &cyImage);
  // Item height
  if (pData->iFixedHgt) pData->iItemHgt = pData->iFixedHgt;
  else pData->iItemHgt = std::max(pFont->iHeight, cyImage) + 2 * pData->iPadY - 1;
  // Item widths
  int iMaxWdt = 0;
  std::vector<int> Wdts;
  for (TabItem &Item : pData->Items)
    {
    int w = AfxFontTextWidth(pFont, Item.strText.c_str(), (int)Item.strText.size()) + 2 * pData->iPadX;
    if (pData->himl && Item.iImage >= 0) w += cxImage + pData->iPadX / 2;
    Wdts.push_back(w);
    iMaxWdt = std::max(iMaxWdt, w);
    }
  if (dwStyle & TCS_FIXEDWIDTH)
    for (int &w : Wdts) w = pData->iFixedWdt ? pData->iFixedWdt : iMaxWdt;
  else if (pData->iFixedWdt && (dwStyle & TCS_OWNERDRAWFIXED))
    for (int &w : Wdts) w = pData->iFixedWdt;
  // Rows (left to right, wrapping with TCS_MULTILINE)
  int iAvail = ClientWdt(hWnd) - 2 * TabRaise;
  std::vector<int> RowOf(Wdts.size(), 0);
  int iRow = 0, x = 0;
  for (size_t i = 0; i < Wdts.size(); i++)
    {
    if ((dwStyle & TCS_MULTILINE) && x > 0 && x + Wdts[i] > iAvail) { iRow++; x = 0; }
    RowOf[i] = iRow;
    x += Wdts[i];
    }
  pData->iRows = iRow + 1;
  // The row of the selected tab moves next to the body (row 0 is drawn lowest)
  int iSelRow = (pData->iCurSel >= 0 && pData->iCurSel < (int)RowOf.size()) ? RowOf[pData->iCurSel] : 0;
  int iRows = pData->iRows;
  std::vector<int> XPos(iRows, TabRaise);
  for (size_t i = 0; i < Wdts.size(); i++)
    {
    int r = RowOf[i];
    // Visual row: the selected row is 0, the others keep their order above it
    int iVisual = (r - iSelRow + iRows) % iRows;
    TabItem &Item = pData->Items[i];
    Item.iRow = iVisual;
    int iTop = TabRaise + (iRows - 1 - iVisual) * pData->iItemHgt;
    Item.rc = AfxRect(XPos[r], iTop, XPos[r] + Wdts[i], iTop + pData->iItemHgt);
    XPos[r] += Wdts[i];
    }
  // Multi-line rows are stretched to the full width
  if ((dwStyle & TCS_MULTILINE) && iRows > 1 && !(dwStyle & TCS_RAGGEDRIGHT))
    for (int r = 0; r < iRows; r++)
      {
      int iUsed = XPos[r] - TabRaise, iExtra = iAvail - iUsed, n = 0;
      for (size_t i = 0; i < Wdts.size(); i++) if (RowOf[i] == r) n++;
      if (n == 0 || iExtra <= 0) continue;
      int k = 0, iShift = 0;
      for (size_t i = 0; i < Wdts.size(); i++)
        if (RowOf[i] == r)
          {
          int iAdd = iExtra * (k + 1) / n - iExtra * k / n;
          pData->Items[i].rc.left += iShift;
          iShift += iAdd;
          pData->Items[i].rc.right += iShift;
          k++;
          }
      }
  }

RECT SelectedRect(TabData *pData, int i)
  {
  RECT rc = pData->Items[i].rc;
  if (i == pData->iCurSel) { rc.left -= TabRaise; rc.right += TabRaise; rc.top -= TabRaise; rc.bottom += 1; }
  return rc;
  }

int HitTest(TabData *pData, POINT pt)
  {
  // The selected tab is on top of its neighbours
  if (pData->iCurSel >= 0 && pData->iCurSel < (int)pData->Items.size())
    {
    RECT rc = SelectedRect(pData, pData->iCurSel);
    if (PtInRect(&rc, pt)) return pData->iCurSel;
    }
  for (size_t i = 0; i < pData->Items.size(); i++)
    if (PtInRect(&pData->Items[i].rc, pt)) return (int)i;
  return -1;
  }

void DrawTab(HWND hWnd, HDC hDC, TabData *pData, int i)
  {
  DWORD dwStyle = GetWindowLong(hWnd, GWL_STYLE);
  BOOL fSel = i == pData->iCurSel;
  RECT rc = SelectedRect(pData, i);
  TabItem &Item = pData->Items[i];
  // Face
  RECT rcFace = AfxRect(rc.left + 1, rc.top + 1, rc.right - 1, rc.bottom);
  FillRect(hDC, &rcFace, GetSysColorBrush(COLOR_BTNFACE));
  // Frame: white left and top with cut corners, dark right side
  HBRUSH hbrLight = GetSysColorBrush(COLOR_BTNHIGHLIGHT), hbrShadow = GetSysColorBrush(COLOR_BTNSHADOW), hbrDark = GetSysColorBrush(COLOR_3DDKSHADOW);
  RECT r;
  r = AfxRect(rc.left, rc.top + 2, rc.left + 1, rc.bottom); FillRect(hDC, &r, hbrLight);
  r = AfxRect(rc.left + 1, rc.top + 1, rc.left + 2, rc.top + 2); FillRect(hDC, &r, hbrLight);
  r = AfxRect(rc.left + 2, rc.top, rc.right - 2, rc.top + 1); FillRect(hDC, &r, hbrLight);
  r = AfxRect(rc.right - 2, rc.top + 1, rc.right - 1, rc.top + 2); FillRect(hDC, &r, hbrDark);
  r = AfxRect(rc.right - 1, rc.top + 2, rc.right, rc.bottom); FillRect(hDC, &r, hbrDark);
  r = AfxRect(rc.right - 2, rc.top + 2, rc.right - 1, rc.bottom); FillRect(hDC, &r, hbrShadow);
  // Contents
  RECT rcItem = AfxRect(rc.left + 2, rc.top + 2, rc.right - 2, rc.bottom - (fSel ? 1 : 0));
  if (dwStyle & TCS_OWNERDRAWFIXED)
    {
    DRAWITEMSTRUCT dis;
    dis.CtlType = ODT_TAB;
    dis.CtlID = AfxCtrlID(hWnd);
    dis.itemID = i;
    dis.itemAction = ODA_DRAWENTIRE;
    dis.itemState = (fSel ? ODS_SELECTED : 0) | (IsWindowEnabled(hWnd) ? 0 : ODS_DISABLED)
                  | (fSel && pData->fFocus ? ODS_FOCUS : 0);
    dis.hwndItem = hWnd;
    dis.hDC = hDC;
    dis.rcItem = rcItem;
    dis.itemData = (ULONG_PTR)Item.lParam;
    int iSaved = SaveDC(hDC);
    SendMessage(GetParent(hWnd), WM_DRAWITEM, dis.CtlID, (LPARAM)&dis);
    RestoreDC(hDC, iSaved);
    return;
    }
  AfxFont *pFont = AfxFontFromHandle(pData->hFont);
  int cxImage = 0, cyImage = 0;
  BOOL fImage = pData->himl && Item.iImage >= 0;
  if (fImage) ImageList_GetIconSize(pData->himl, &cxImage, &cyImage);
  int iTextWdt = AfxFontTextWidth(pFont, Item.strText.c_str(), (int)Item.strText.size());
  int iContent = iTextWdt + (fImage ? cxImage + pData->iPadX / 2 : 0);
  int x = (rcItem.left + rcItem.right - iContent) / 2;
  int y = rcItem.top + (rcItem.bottom - rcItem.top - pFont->iHeight) / 2 + pFont->iHeight / 2;
  if (fImage)
    {
    ImageList_Draw(pData->himl, Item.iImage, hDC, x, y - cyImage / 2, ILD_TRANSPARENT);
    x += cxImage + pData->iPadX / 2;
    }
  SelectObject(hDC, pData->hFont ? (HGDIOBJ)pData->hFont : GetStockObject(DEFAULT_GUI_FONT));
  SetBkMode(hDC, TRANSPARENT);
  SetTextColor(hDC, GetSysColor(IsWindowEnabled(hWnd) ? COLOR_BTNTEXT : COLOR_GRAYTEXT));
  RECT rcText = AfxRect(x, y - pFont->iHeight / 2, x + iTextWdt, y - pFont->iHeight / 2 + pFont->iHeight);
  DrawText(hDC, Item.strText.c_str(), -1, &rcText, DT_SINGLELINE | DT_NOCLIP);
  if (fSel && pData->fFocus)
    {
    RECT rcFocus = rcText;
    InflateRect(&rcFocus, 2, 1);
    DrawFocusRect(hDC, &rcFocus);
    }
  }

void Paint(HWND hWnd, HDC hDC, TabData *pData)
  {
  Layout(hWnd, pData);
  RECT rcClient;
  GetClientRect(hWnd, &rcClient);
  // The body: a raised edge below the tabs
  RECT rcBody = AfxRect(0, BodyTop(pData), rcClient.right, rcClient.bottom);
  DrawEdge(hDC, &rcBody, EDGE_RAISED, BF_RECT | BF_SOFT);
  // Tabs from the top row down; the selected tab last
  for (int iRow = pData->iRows - 1; iRow >= 0; iRow--)
    for (size_t i = 0; i < pData->Items.size(); i++)
      if (pData->Items[i].iRow == iRow && (int)i != pData->iCurSel) DrawTab(hWnd, hDC, pData, (int)i);
  if (pData->iCurSel >= 0 && pData->iCurSel < (int)pData->Items.size())
    {
    DrawTab(hWnd, hDC, pData, pData->iCurSel);
    // Open the body's top edge under the selected tab
    RECT rc = SelectedRect(pData, pData->iCurSel);
    RECT r = AfxRect(rc.left + 1, BodyTop(pData), rc.right - 2, BodyTop(pData) + 2);
    FillRect(hDC, &r, GetSysColorBrush(COLOR_BTNFACE));
    }
  }

void SetCurSel(HWND hWnd, TabData *pData, int iSel, BOOL fNotify)
  {
  if (iSel < 0 || iSel >= (int)pData->Items.size() || iSel == pData->iCurSel) return;
  if (fNotify)
    {
    NMHDR nm;
    if (AfxSendNotify(hWnd, TCN_SELCHANGING, &nm)) return;
    }
  pData->iCurSel = pData->iCurFocus = iSel;
  InvalidateRect(hWnd, NULL, TRUE);
  if (fNotify)
    {
    NMHDR nm;
    AfxSendNotify(hWnd, TCN_SELCHANGE, &nm);
    }
  }

BOOL SetItem(TabItem &Item, const TCITEM *pItem)
  {
  if (!pItem) return FALSE;
  if (pItem->mask & TCIF_TEXT) Item.strText = pItem->pszText ? pItem->pszText : "";
  if (pItem->mask & TCIF_IMAGE) Item.iImage = pItem->iImage;
  if (pItem->mask & TCIF_PARAM) Item.lParam = pItem->lParam;
  return TRUE;
  }

} // namespace

LRESULT CALLBACK AfxTabCtrlProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  TabData *pData = GetData(hWnd);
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
      {
      RECT rc;
      GetClientRect(hWnd, &rc);
      HRGN hRgn = CreateRectRgnIndirect(&rc);
      // Port: WS_CLIPSIBLINGS (the property sheet's tab control): the
      // window system does not clip siblings, so the pages above the tab
      // control are left out here
      if ((GetWindowLong(hWnd, GWL_STYLE) & WS_CLIPSIBLINGS) && hWnd->pParent)
        for (HWND hSib : hWnd->pParent->Children)
          {
          if (hSib == hWnd) break;
          if (!IsWindowVisible(hSib)) continue;
          RECT rcSib;
          GetWindowRect(hSib, &rcSib);
          MapWindowPoints(NULL, hWnd, (LPPOINT)&rcSib, 2);
          HRGN hSibRgn = CreateRectRgnIndirect(&rcSib);
          CombineRgn(hRgn, hRgn, hSibRgn, RGN_DIFF);
          DeleteObject(hSibRgn);
          }
      if (AfxRgn *pRgn = (AfxRgn*)AfxGdiLookup(hRgn))
        for (const RECT &r : pRgn->Rects) FillRect((HDC)wParam, &r, GetSysColorBrush(COLOR_BTNFACE));
      DeleteObject(hRgn);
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
    case WM_SIZE:
    case WM_STYLECHANGED:
      Layout(hWnd, pData);
      InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case WM_SETFOCUS:
    case WM_KILLFOCUS:
      pData->fFocus = nMsg == WM_SETFOCUS;
      InvalidateRect(hWnd, NULL, FALSE);
      AfxNotifyCode(hWnd, nMsg == WM_SETFOCUS ? NM_SETFOCUS : NM_KILLFOCUS);
      return 0;
    case WM_GETDLGCODE:
      return DLGC_WANTARROWS | DLGC_WANTCHARS;
    case WM_LBUTTONDOWN:
    case WM_RBUTTONDOWN:
      {
      Layout(hWnd, pData);
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      int i = HitTest(pData, pt);
      if (nMsg == WM_RBUTTONDOWN) { AfxNotifyCode(hWnd, NM_RCLICK); return 0; }
      DWORD dwStyle = GetWindowLong(hWnd, GWL_STYLE);
      if (!(dwStyle & TCS_FOCUSNEVER) && i >= 0) SetFocus(hWnd);
      if (i >= 0) SetCurSel(hWnd, pData, i, TRUE);
      AfxNotifyCode(hWnd, NM_CLICK);
      return 0;
      }
    case WM_KEYDOWN:
      {
      NMTCKEYDOWN nm;
      nm.wVKey = (WORD)wParam;
      nm.flags = (UINT)lParam;
      AfxSendNotify(hWnd, TCN_KEYDOWN, &nm.hdr);
      if (wParam == VK_LEFT) SetCurSel(hWnd, pData, pData->iCurSel - 1, TRUE);
      else if (wParam == VK_RIGHT) SetCurSel(hWnd, pData, pData->iCurSel + 1, TRUE);
      return 0;
      }
    case TCM_GETIMAGELIST:
      return (LRESULT)pData->himl;
    case TCM_SETIMAGELIST:
      {
      HIMAGELIST himlOld = pData->himl;
      pData->himl = (HIMAGELIST)lParam;
      InvalidateRect(hWnd, NULL, TRUE);
      return (LRESULT)himlOld;
      }
    case TCM_GETITEMCOUNT:
      return (LRESULT)pData->Items.size();
    case TCM_GETITEM:
      {
      TCITEM *pItem = (TCITEM*)lParam;
      int i = (int)wParam;
      if (!pItem || i < 0 || i >= (int)pData->Items.size()) return FALSE;
      TabItem &Item = pData->Items[i];
      if ((pItem->mask & TCIF_TEXT) && pItem->pszText && pItem->cchTextMax > 0)
        lstrcpyn(pItem->pszText, Item.strText.c_str(), pItem->cchTextMax);
      if (pItem->mask & TCIF_IMAGE) pItem->iImage = Item.iImage;
      if (pItem->mask & TCIF_PARAM) pItem->lParam = Item.lParam;
      pItem->dwState = Item.dwState;
      return TRUE;
      }
    case TCM_SETITEM:
      {
      int i = (int)wParam;
      if (i < 0 || i >= (int)pData->Items.size()) return FALSE;
      BOOL fResult = SetItem(pData->Items[i], (const TCITEM*)lParam);
      InvalidateRect(hWnd, NULL, TRUE);
      return fResult;
      }
    case TCM_INSERTITEM:
      {
      const TCITEM *pItem = (const TCITEM*)lParam;
      if (!pItem) return -1;
      TabItem Item;
      Item.iImage = -1; Item.lParam = 0; Item.dwState = 0; Item.iRow = 0;
      SetRectEmpty(&Item.rc);
      SetItem(Item, pItem);
      int i = std::max(0, std::min((int)wParam, (int)pData->Items.size()));
      pData->Items.insert(pData->Items.begin() + i, Item);
      if (pData->iCurSel >= i) pData->iCurSel++;
      if (pData->iCurSel < 0) pData->iCurSel = 0;
      if (pData->iCurFocus < 0) pData->iCurFocus = pData->iCurSel;
      Layout(hWnd, pData);
      InvalidateRect(hWnd, NULL, TRUE);
      return i;
      }
    case TCM_DELETEITEM:
      {
      int i = (int)wParam;
      if (i < 0 || i >= (int)pData->Items.size()) return FALSE;
      pData->Items.erase(pData->Items.begin() + i);
      if (pData->iCurSel == i) pData->iCurSel = -1;
      else if (pData->iCurSel > i) pData->iCurSel--;
      pData->iCurFocus = pData->iCurSel;
      Layout(hWnd, pData);
      InvalidateRect(hWnd, NULL, TRUE);
      return TRUE;
      }
    case TCM_DELETEALLITEMS:
      pData->Items.clear();
      pData->iCurSel = pData->iCurFocus = -1;
      InvalidateRect(hWnd, NULL, TRUE);
      return TRUE;
    case TCM_GETITEMRECT:
      {
      int i = (int)wParam;
      Layout(hWnd, pData);
      if (!lParam || i < 0 || i >= (int)pData->Items.size()) return FALSE;
      *(RECT*)lParam = pData->Items[i].rc;
      return TRUE;
      }
    case TCM_GETCURSEL:
      return pData->iCurSel;
    case TCM_SETCURSEL:
      {
      int iOld = pData->iCurSel;
      int i = (int)wParam;
      if (i < 0 || i >= (int)pData->Items.size()) return -1;
      SetCurSel(hWnd, pData, i, FALSE);
      return iOld;
      }
    case TCM_GETCURFOCUS:
      return pData->iCurFocus;
    case TCM_SETCURFOCUS:
      SetCurSel(hWnd, pData, (int)wParam, TRUE);
      return 0;
    case TCM_HITTEST:
      {
      TCHITTESTINFO *pInfo = (TCHITTESTINFO*)lParam;
      if (!pInfo) return -1;
      Layout(hWnd, pData);
      int i = HitTest(pData, pInfo->pt);
      pInfo->flags = (i >= 0) ? TCHT_ONITEM : TCHT_NOWHERE;
      return i;
      }
    case TCM_SETITEMEXTRA:
      return TRUE;
    case TCM_ADJUSTRECT:
      {
      RECT *prc = (RECT*)lParam;
      if (!prc) return 0;
      Layout(hWnd, pData);
      int iTop = BodyTop(pData) + TabBorder + TabMargin, iSide = TabBorder + TabMargin;
      if (wParam)
        { prc->left -= iSide; prc->right += iSide; prc->bottom += iSide; prc->top -= iTop; }
      else
        { prc->left += iSide; prc->right -= iSide; prc->bottom -= iSide; prc->top += iTop; }
      return 0;
      }
    case TCM_SETITEMSIZE:
      {
      LRESULT lOld = MAKELONG(pData->iFixedWdt, pData->iFixedHgt);
      pData->iFixedWdt = LOWORD(lParam);
      pData->iFixedHgt = HIWORD(lParam);
      Layout(hWnd, pData);
      InvalidateRect(hWnd, NULL, TRUE);
      return lOld;
      }
    case TCM_REMOVEIMAGE:
      {
      int iImage = (int)wParam;
      if (pData->himl) ImageList_Remove(pData->himl, iImage);
      for (TabItem &Item : pData->Items)
        {
        if (Item.iImage == iImage) Item.iImage = -1;
        else if (Item.iImage > iImage) Item.iImage--;
        }
      InvalidateRect(hWnd, NULL, TRUE);
      return 0;
      }
    case TCM_SETPADDING:
      pData->iPadX = LOWORD(lParam);
      pData->iPadY = HIWORD(lParam);
      return 0;
    case TCM_GETROWCOUNT:
      Layout(hWnd, pData);
      return pData->iRows;
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }
