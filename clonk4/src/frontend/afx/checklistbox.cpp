/* Port: mini MFC for the Clonk 4 frontend: CCheckListBox (MFC winctrl3.cpp) */

/* Port: MFC 4.2's CCheckListBox: an owner-drawn list box with a check box
   in front of every item. The check state lives in an AFX_CHECK_DATA that
   replaces the item data; the list box messages are wrapped so the app
   still sees its own item data. The check box images are MFC's bitmap
   AFX_IDB_CHECKLISTBOX_95 (30996), which the language DLL carries; without
   it they are drawn with the Win95 check box. CProgramPage's "Show dialogs"
   list uses it. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <algorithm>

#ifndef CLBN_CHKCHANGE
#define CLBN_CHKCHANGE 40 // MFC afxwin.h: the check state of an item changed
#endif

struct AFX_CHECK_DATA
  {
  int m_nCheck;
  BOOL m_bEnabled;
  DWORD_PTR m_dwUserData;
  AFX_CHECK_DATA() { m_nCheck = 0; m_bEnabled = TRUE; m_dwUserData = 0; }
  };

// MFC's _AFX_CHECKLIST_STATE: the check box images (unchecked, checked, indeterminate)
struct AfxChecklistState
  {
  CBitmap m_bitmap;
  CSize m_sizeCheck;
  AfxChecklistState()
    {
    m_sizeCheck = CSize(13, 13);
    if (m_bitmap.LoadBitmap(AFX_IDB_CHECKLISTBOX_95))
      {
      BITMAP bm;
      m_bitmap.GetObject(sizeof(BITMAP), &bm);
      m_sizeCheck.cx = bm.bmWidth / 3;
      m_sizeCheck.cy = bm.bmHeight;
      }
    }
  };

static AfxChecklistState *GetChecklistState()
  {
  static AfxChecklistState *pState = NULL;
  if (!pState) pState = new AfxChecklistState;
  return pState;
  }

BEGIN_MESSAGE_MAP(CCheckListBox, CListBox)
  ON_WM_LBUTTONDOWN()
  ON_WM_KEYDOWN()
  ON_WM_CREATE()
  ON_WM_LBUTTONDBLCLK()
  ON_MESSAGE(WM_SETFONT, OnSetFont)
  ON_MESSAGE(LB_ADDSTRING, OnLBAddString)
  ON_MESSAGE(LB_FINDSTRING, OnLBFindString)
  ON_MESSAGE(LB_FINDSTRINGEXACT, OnLBFindStringExact)
  ON_MESSAGE(LB_GETITEMDATA, OnLBGetItemData)
  ON_MESSAGE(LB_GETTEXT, OnLBGetText)
  ON_MESSAGE(LB_INSERTSTRING, OnLBInsertString)
  ON_MESSAGE(LB_SELECTSTRING, OnLBSelectString)
  ON_MESSAGE(LB_SETITEMDATA, OnLBSetItemData)
  ON_MESSAGE(LB_SETITEMHEIGHT, OnLBSetItemHeight)
END_MESSAGE_MAP()

CCheckListBox::CCheckListBox()
  {
  m_cyText = 0;
  m_nStyle = 0;
  }

CCheckListBox::~CCheckListBox()
  {
  DestroyWindow();
  }

BOOL CCheckListBox::Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID)
  {
  if (!(dwStyle & LBS_OWNERDRAWVARIABLE)) dwStyle |= LBS_OWNERDRAWFIXED;
  return CListBox::Create(dwStyle, rect, pParentWnd, nID);
  }

void CCheckListBox::SetCheckStyle(UINT nStyle)
  {
  ASSERT(nStyle == 0 || nStyle == BS_CHECKBOX || nStyle == BS_AUTOCHECKBOX || nStyle == BS_AUTO3STATE || nStyle == BS_3STATE);
  m_nStyle = nStyle;
  }

// 4.07 lib: 0x4484ae
void CCheckListBox::SetCheck(int nIndex, int nCheck)
  {
  if (nCheck == 2)
    {
    if (m_nStyle == BS_CHECKBOX || m_nStyle == BS_AUTOCHECKBOX) return;
    }
  LRESULT lResult = DefWindowProc(LB_GETITEMDATA, nIndex, 0);
  if (lResult != LB_ERR)
    {
    AFX_CHECK_DATA *pState = (AFX_CHECK_DATA*)lResult;
    if (pState == NULL) pState = new AFX_CHECK_DATA;
    pState->m_nCheck = nCheck;
    VERIFY(DefWindowProc(LB_SETITEMDATA, nIndex, (LPARAM)pState) != LB_ERR);
    InvalidateCheck(nIndex);
    }
  }

// 4.07 lib: 0x448529
int CCheckListBox::GetCheck(int nIndex)
  {
  LRESULT lResult = DefWindowProc(LB_GETITEMDATA, nIndex, 0);
  if (lResult != LB_ERR)
    {
    AFX_CHECK_DATA *pState = (AFX_CHECK_DATA*)lResult;
    if (pState != NULL) return pState->m_nCheck;
    }
  return 0; // the default
  }

void CCheckListBox::Enable(int nIndex, BOOL bEnabled)
  {
  LRESULT lResult = DefWindowProc(LB_GETITEMDATA, nIndex, 0);
  if (lResult != LB_ERR)
    {
    AFX_CHECK_DATA *pState = (AFX_CHECK_DATA*)lResult;
    if (pState == NULL) pState = new AFX_CHECK_DATA;
    pState->m_bEnabled = bEnabled;
    VERIFY(DefWindowProc(LB_SETITEMDATA, nIndex, (LPARAM)pState) != LB_ERR);
    InvalidateItem(nIndex);
    }
  }

BOOL CCheckListBox::IsEnabled(int nIndex)
  {
  LRESULT lResult = DefWindowProc(LB_GETITEMDATA, nIndex, 0);
  if (lResult != LB_ERR)
    {
    AFX_CHECK_DATA *pState = (AFX_CHECK_DATA*)lResult;
    if (pState != NULL) return pState->m_bEnabled;
    }
  return TRUE; // the default
  }

CRect CCheckListBox::OnGetCheckPosition(CRect, CRect rectCheckBox)
  {
  return rectCheckBox;
  }

void CCheckListBox::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
  {
  // The default: the item's text (LBS_HASSTRINGS)
  CDC *pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
  if (((LONG)(lpDrawItemStruct->itemID) >= 0) && (lpDrawItemStruct->itemAction & (ODA_DRAWENTIRE | ODA_SELECT)))
    {
    int cyItem = GetItemHeight(lpDrawItemStruct->itemID);
    BOOL fDisabled = !IsWindowEnabled() || !IsEnabled(lpDrawItemStruct->itemID);
    COLORREF newTextColor = fDisabled ? RGB(0x80, 0x80, 0x80) : GetSysColor(COLOR_WINDOWTEXT); // light gray
    COLORREF oldTextColor = pDC->SetTextColor(newTextColor);
    COLORREF newBkColor = GetSysColor(COLOR_WINDOW);
    COLORREF oldBkColor = pDC->SetBkColor(newBkColor);
    if (newTextColor == newBkColor) newTextColor = RGB(0xC0, 0xC0, 0xC0); // dark gray
    if (!fDisabled && ((lpDrawItemStruct->itemState & ODS_SELECTED) != 0))
      {
      pDC->SetTextColor(GetSysColor(COLOR_HIGHLIGHTTEXT));
      pDC->SetBkColor(GetSysColor(COLOR_HIGHLIGHT));
      }
    if (m_cyText == 0) VERIFY(cyItem >= CalcMinimumItemHeight());
    CString strText;
    GetText(lpDrawItemStruct->itemID, strText);
    pDC->ExtTextOut(lpDrawItemStruct->rcItem.left, lpDrawItemStruct->rcItem.top + std::max(0, (cyItem - m_cyText) / 2),
                    ETO_OPAQUE, &(lpDrawItemStruct->rcItem), strText, NULL);
    pDC->SetTextColor(oldTextColor);
    pDC->SetBkColor(oldBkColor);
    }
  if ((lpDrawItemStruct->itemAction & ODA_FOCUS) != 0)
    pDC->DrawFocusRect(&(lpDrawItemStruct->rcItem));
  }

void CCheckListBox::MeasureItem(LPMEASUREITEMSTRUCT)
  {
  // Owner-draw variable check list boxes must override this
  ASSERT(FALSE);
  }

void CCheckListBox::DeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct)
  {
  CListBox::DeleteItem(lpDeleteItemStruct);
  }

void CCheckListBox::PreDrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
  {
  AfxChecklistState *pChecklistState = GetChecklistState();
  DRAWITEMSTRUCT drawItem;
  memcpy(&drawItem, lpDrawItemStruct, sizeof(DRAWITEMSTRUCT));
  if ((((LONG)drawItem.itemID) >= 0) && ((drawItem.itemAction & (ODA_DRAWENTIRE | ODA_SELECT)) != 0))
    {
    int cyItem = GetItemHeight(drawItem.itemID);
    CDC *pDC = CDC::FromHandle(drawItem.hDC);
    COLORREF newBkColor = GetSysColor(COLOR_WINDOW);
    BOOL fDisabled = !IsWindowEnabled() || !IsEnabled(drawItem.itemID);
    if ((drawItem.itemState & ODS_SELECTED) && !fDisabled) newBkColor = GetSysColor(COLOR_HIGHLIGHT);
    COLORREF oldBkColor = pDC->SetBkColor(newBkColor);
    int nCheck = GetCheck(drawItem.itemID);
    CRect rectCheck = drawItem.rcItem;
    rectCheck.left += 1;
    rectCheck.top += 1 + std::max(0, (cyItem - pChecklistState->m_sizeCheck.cy) / 2);
    rectCheck.right = rectCheck.left + pChecklistState->m_sizeCheck.cx;
    rectCheck.bottom = rectCheck.top + pChecklistState->m_sizeCheck.cy;
    CRect rectItem = drawItem.rcItem;
    rectItem.right = rectItem.left + pChecklistState->m_sizeCheck.cx + 2;
    CRect rectCheckBox = OnGetCheckPosition(rectItem, rectCheck);
    CBrush brush(newBkColor);
    pDC->FillRect(rectItem, &brush);
    CDC bitmapDC;
    if (pChecklistState->m_bitmap.GetSafeHandle() && bitmapDC.CreateCompatibleDC(pDC))
      {
      CBitmap *pOldBitmap = bitmapDC.SelectObject(&pChecklistState->m_bitmap);
      pDC->BitBlt(rectCheckBox.left, rectCheckBox.top, pChecklistState->m_sizeCheck.cx, pChecklistState->m_sizeCheck.cy,
                  &bitmapDC, pChecklistState->m_sizeCheck.cx * nCheck, 0, SRCCOPY);
      bitmapDC.SelectObject(pOldBitmap);
      }
    else
      {
      // Port: no MFC bitmap: the Win95 check box
      UINT nState = DFCS_BUTTONCHECK | (nCheck ? DFCS_CHECKED : 0) | (nCheck == 2 || fDisabled ? DFCS_INACTIVE : 0);
      AfxDrawCheckBox(drawItem.hDC, rectCheckBox, nState);
      }
    pDC->SetBkColor(oldBkColor);
    }
  if (drawItem.itemData != 0 && drawItem.itemData != (ULONG_PTR)LB_ERR)
    {
    AFX_CHECK_DATA *pState = (AFX_CHECK_DATA*)drawItem.itemData;
    drawItem.itemData = pState->m_dwUserData;
    }
  drawItem.rcItem.left = drawItem.rcItem.left + pChecklistState->m_sizeCheck.cx + 2;
  DrawItem(&drawItem);
  }

void CCheckListBox::PreMeasureItem(LPMEASUREITEMSTRUCT lpMeasureItemStruct)
  {
  int cyItem = CalcMinimumItemHeight();
  MEASUREITEMSTRUCT measureItem;
  memcpy(&measureItem, lpMeasureItemStruct, sizeof(MEASUREITEMSTRUCT));
  measureItem.itemHeight = cyItem;
  measureItem.itemWidth = (UINT)-1;
  // Owner-draw variable: the user's measurement, with the user's data
  if (GetStyle() & LBS_OWNERDRAWVARIABLE)
    {
    if (measureItem.itemData != 0)
      {
      AFX_CHECK_DATA *pState = (AFX_CHECK_DATA*)measureItem.itemData;
      measureItem.itemData = pState->m_dwUserData;
      }
    MeasureItem(&measureItem);
    }
  lpMeasureItemStruct->itemHeight = std::max(measureItem.itemHeight, (UINT)cyItem);
  lpMeasureItemStruct->itemWidth = measureItem.itemWidth;
  }

void CCheckListBox::PreDeleteItem(LPDELETEITEMSTRUCT lpDeleteItemStruct)
  {
  DELETEITEMSTRUCT deleteItem;
  memcpy(&deleteItem, lpDeleteItemStruct, sizeof(DELETEITEMSTRUCT));
  // The user's data goes to DeleteItem, the check data is freed
  if (deleteItem.itemData != 0 && deleteItem.itemData != (ULONG_PTR)LB_ERR)
    {
    AFX_CHECK_DATA *pState = (AFX_CHECK_DATA*)deleteItem.itemData;
    deleteItem.itemData = pState->m_dwUserData;
    delete pState;
    }
  DeleteItem(&deleteItem);
  }

BOOL CCheckListBox::OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pLResult)
  {
  switch (message)
    {
    case WM_DRAWITEM:
      PreDrawItem((LPDRAWITEMSTRUCT)lParam);
      break;
    case WM_MEASUREITEM:
      PreMeasureItem((LPMEASUREITEMSTRUCT)lParam);
      break;
    case WM_DELETEITEM:
      PreDeleteItem((LPDELETEITEMSTRUCT)lParam);
      break;
    default:
      return CListBox::OnChildNotify(message, wParam, lParam, pLResult);
    }
  return TRUE;
  }

BOOL CCheckListBox::PreCreateWindow(CREATESTRUCT &cs)
  {
  if (!CListBox::PreCreateWindow(cs)) return FALSE;
  if ((cs.style & (LBS_OWNERDRAWFIXED | LBS_OWNERDRAWVARIABLE)) == 0) cs.style |= LBS_OWNERDRAWFIXED;
  return TRUE;
  }

int CCheckListBox::CalcMinimumItemHeight()
  {
  int nResult = 1;
  AfxChecklistState *pChecklistState = GetChecklistState();
  if ((GetStyle() & (LBS_HASSTRINGS | LBS_OWNERDRAWFIXED)) == (LBS_HASSTRINGS | LBS_OWNERDRAWFIXED))
    {
    CClientDC dc(this);
    CFont *pOldFont = dc.SelectObject(GetFont());
    TEXTMETRIC tm;
    VERIFY(dc.GetTextMetrics(&tm));
    dc.SelectObject(pOldFont);
    m_cyText = tm.tmHeight;
    nResult = std::max((int)pChecklistState->m_sizeCheck.cy + 1, m_cyText);
    }
  else
    nResult = pChecklistState->m_sizeCheck.cy + 1;
  return nResult;
  }

void CCheckListBox::InvalidateCheck(int nIndex)
  {
  CRect rect;
  AfxChecklistState *pChecklistState = GetChecklistState();
  GetItemRect(nIndex, rect);
  rect.right = rect.left + pChecklistState->m_sizeCheck.cx + 2;
  InvalidateRect(rect, FALSE);
  }

void CCheckListBox::InvalidateItem(int nIndex)
  {
  CRect rect;
  GetItemRect(nIndex, rect);
  InvalidateRect(rect, FALSE);
  }

int CCheckListBox::CheckFromPoint(CPoint point, BOOL &bInCheck)
  {
  // Nothing hit so far
  bInCheck = FALSE;
  int nIndex = -1;
  AfxChecklistState *pChecklistState = GetChecklistState();
  if ((GetStyle() & LBS_OWNERDRAWFIXED) == LBS_OWNERDRAWFIXED)
    {
    // Owner draw fixed, single column
    int cyItem = GetItemHeight(0);
    if (cyItem > 0 && point.y < cyItem * GetCount())
      {
      nIndex = GetTopIndex() + point.y / cyItem;
      if (point.x < pChecklistState->m_sizeCheck.cx + 2) ++bInCheck;
      }
    }
  else
    {
    // Owner draw variable or multiple columns
    for (int i = GetTopIndex(); i < GetCount(); i++)
      {
      CRect itemRect;
      GetItemRect(i, &itemRect);
      if (itemRect.PtInRect(point))
        {
        nIndex = i;
        if (point.x < itemRect.left + pChecklistState->m_sizeCheck.cx + 2) ++bInCheck;
        break;
        }
      }
    }
  return nIndex;
  }

void CCheckListBox::OnLButtonDown(UINT nFlags, CPoint point)
  {
  SetFocus();
  // Where was the click?
  BOOL bInCheck;
  int nIndex = CheckFromPoint(point, bInCheck);
  // A disabled item eats the click
  if (!IsEnabled(nIndex)) return;
  if (m_nStyle != BS_CHECKBOX && m_nStyle != BS_3STATE)
    {
    // Toggle the check mark automatically if the check box was hit
    if (bInCheck)
      {
      CWnd *pParent = GetParent();
      int nModulo = (m_nStyle == BS_AUTO3STATE) ? 3 : 2;
      int nCheck = GetCheck(nIndex);
      nCheck = (nCheck == nModulo) ? nCheck - 1 : nCheck;
      SetCheck(nIndex, (nCheck + 1) % nModulo);
      InvalidateCheck(nIndex);
      CListBox::OnLButtonDown(nFlags, point);
      // Inform the parent
      pParent->SendMessage(WM_COMMAND, MAKEWPARAM(GetDlgCtrlID(), CLBN_CHKCHANGE), (LPARAM)m_hWnd);
      return;
      }
    }
  // The list box's own selection
  CListBox::OnLButtonDown(nFlags, point);
  }

void CCheckListBox::OnLButtonDblClk(UINT nFlags, CPoint point)
  {
  BOOL bInCheck;
  CheckFromPoint(point, bInCheck);
  if (bInCheck)
    {
    // A double click on the check box acts like a second click
    OnLButtonDown(nFlags, point);
    return;
    }
  CListBox::OnLButtonDblClk(nFlags, point);
  }

void CCheckListBox::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
  {
  if (nChar == VK_SPACE)
    {
    int nIndex = GetCaretIndex();
    CWnd *pParent = GetParent();
    if (nIndex != LB_ERR)
      {
      if (m_nStyle != BS_CHECKBOX && m_nStyle != BS_3STATE)
        {
        if ((GetStyle() & LBS_MULTIPLESEL) != 0)
          {
          if (IsEnabled(nIndex))
            {
            BOOL bSelected = GetSel(nIndex);
            if (bSelected)
              {
              int nModulo = (m_nStyle == BS_AUTO3STATE) ? 3 : 2;
              int nCheck = GetCheck(nIndex);
              nCheck = (nCheck == nModulo) ? nCheck - 1 : nCheck;
              SetCheck(nIndex, (nCheck + 1) % nModulo);
              // Inform the parent
              pParent->SendMessage(WM_COMMAND, MAKEWPARAM(GetDlgCtrlID(), CLBN_CHKCHANGE), (LPARAM)m_hWnd);
              }
            SetSel(nIndex, !bSelected);
            }
          else
            SetSel(nIndex, FALSE); // disabled items are not selected
          return;
          }
        else
          {
          // The space bar toggles the selected item's check
          if (IsEnabled(nIndex))
            {
            int nModulo = (m_nStyle == BS_AUTO3STATE) ? 3 : 2;
            int nCheck = GetCheck(nIndex);
            nCheck = (nCheck == nModulo) ? nCheck - 1 : nCheck;
            int nNewCheck = (nCheck + 1) % nModulo;
            SetCheck(nIndex, nNewCheck);
            InvalidateCheck(nIndex);
            if (GetStyle() & LBS_EXTENDEDSEL)
              {
              // Extended selection: the check goes to every selected item
              int nSelectedItems = GetSelCount();
              if (nSelectedItems > 0)
                {
                std::vector<int> Items(nSelectedItems);
                GetSelItems(nSelectedItems, Items.data());
                for (int i = 0; i < nSelectedItems; i++)
                  if (Items[i] != nIndex && IsEnabled(Items[i]))
                    {
                    SetCheck(Items[i], nNewCheck);
                    InvalidateCheck(Items[i]);
                    }
                }
              }
            // Inform the parent
            pParent->SendMessage(WM_COMMAND, MAKEWPARAM(GetDlgCtrlID(), CLBN_CHKCHANGE), (LPARAM)m_hWnd);
            }
          return;
          }
        }
      }
    }
  CListBox::OnKeyDown(nChar, nRepCnt, nFlags);
  }

int CCheckListBox::OnCreate(LPCREATESTRUCT lpCreateStruct)
  {
  if (CListBox::OnCreate(lpCreateStruct) == -1) return -1;
  if ((GetStyle() & (LBS_OWNERDRAWFIXED | LBS_HASSTRINGS)) == (LBS_OWNERDRAWFIXED | LBS_HASSTRINGS))
    SetItemHeight(0, CalcMinimumItemHeight());
  return 0;
  }

LRESULT CCheckListBox::OnSetFont(WPARAM, LPARAM)
  {
  Default();
  if ((GetStyle() & (LBS_OWNERDRAWFIXED | LBS_HASSTRINGS)) == (LBS_OWNERDRAWFIXED | LBS_HASSTRINGS))
    SetItemHeight(0, CalcMinimumItemHeight());
  return 0;
  }

LRESULT CCheckListBox::OnLBAddString(WPARAM wParam, LPARAM lParam)
  {
  AFX_CHECK_DATA *pState = NULL;
  if (!(GetStyle() & LBS_HASSTRINGS))
    {
    pState = new AFX_CHECK_DATA;
    pState->m_dwUserData = lParam;
    lParam = (LPARAM)pState;
    }
  LRESULT lResult = DefWindowProc(LB_ADDSTRING, wParam, lParam);
  if (lResult == LB_ERR && pState != NULL) delete pState;
  return lResult;
  }

LRESULT CCheckListBox::OnLBFindString(WPARAM wParam, LPARAM lParam)
  {
  if (GetStyle() & LBS_HASSTRINGS) return DefWindowProc(LB_FINDSTRING, wParam, lParam);
  int nIndex = (int)wParam;
  if (nIndex == -1) nIndex = 0;
  for (; nIndex < GetCount(); nIndex++)
    if ((DWORD_PTR)lParam == GetItemData(nIndex)) return nIndex;
  return LB_ERR;
  }

LRESULT CCheckListBox::OnLBFindStringExact(WPARAM wParam, LPARAM lParam)
  {
  if (GetStyle() & (LBS_HASSTRINGS | LBS_SORT)) return DefWindowProc(LB_FINDSTRINGEXACT, wParam, lParam);
  int nIndex = (int)wParam;
  if (nIndex == -1) nIndex = 0;
  for (; nIndex < GetCount(); nIndex++)
    if ((DWORD_PTR)lParam == GetItemData(nIndex)) return nIndex;
  return LB_ERR;
  }

LRESULT CCheckListBox::OnLBGetItemData(WPARAM wParam, LPARAM lParam)
  {
  LRESULT lResult = DefWindowProc(LB_GETITEMDATA, wParam, lParam);
  if (lResult != LB_ERR)
    {
    AFX_CHECK_DATA *pState = (AFX_CHECK_DATA*)lResult;
    if (pState == NULL) return 0; // default
    lResult = (LRESULT)pState->m_dwUserData;
    }
  return lResult;
  }

LRESULT CCheckListBox::OnLBGetText(WPARAM wParam, LPARAM lParam)
  {
  LRESULT lResult = DefWindowProc(LB_GETTEXT, wParam, lParam);
  if (GetStyle() & LBS_HASSTRINGS) return lResult;
  // Without strings LB_GETTEXT gives the item data
  if (lResult != LB_ERR)
    {
    AFX_CHECK_DATA *pState = *(AFX_CHECK_DATA**)lParam;
    if (pState != NULL) *(DWORD_PTR*)lParam = pState->m_dwUserData;
    }
  return lResult;
  }

LRESULT CCheckListBox::OnLBInsertString(WPARAM wParam, LPARAM lParam)
  {
  AFX_CHECK_DATA *pState = NULL;
  if (!(GetStyle() & LBS_HASSTRINGS))
    {
    pState = new AFX_CHECK_DATA;
    pState->m_dwUserData = lParam;
    lParam = (LPARAM)pState;
    }
  LRESULT lResult = DefWindowProc(LB_INSERTSTRING, wParam, lParam);
  if (lResult == LB_ERR && pState != NULL) delete pState;
  return lResult;
  }

LRESULT CCheckListBox::OnLBSelectString(WPARAM wParam, LPARAM lParam)
  {
  if (GetStyle() & LBS_HASSTRINGS) return DefWindowProc(LB_SELECTSTRING, wParam, lParam);
  int nIndex = (int)wParam;
  if (nIndex == -1) nIndex = 0;
  for (; nIndex < GetCount(); nIndex++)
    if ((DWORD_PTR)lParam == GetItemData(nIndex))
      {
      SetCurSel(nIndex);
      return nIndex;
      }
  return LB_ERR;
  }

LRESULT CCheckListBox::OnLBSetItemData(WPARAM wParam, LPARAM lParam)
  {
  LRESULT lResult = DefWindowProc(LB_GETITEMDATA, wParam, 0);
  if (lResult != LB_ERR)
    {
    AFX_CHECK_DATA *pState = (AFX_CHECK_DATA*)lResult;
    if (pState == NULL) pState = new AFX_CHECK_DATA;
    pState->m_dwUserData = lParam;
    lResult = DefWindowProc(LB_SETITEMDATA, wParam, (LPARAM)pState);
    if (lResult == LB_ERR) delete pState;
    }
  return lResult;
  }

LRESULT CCheckListBox::OnLBSetItemHeight(WPARAM wParam, LPARAM lParam)
  {
  int nHeight = std::max(CalcMinimumItemHeight(), (int)LOWORD(lParam));
  return DefWindowProc(LB_SETITEMHEIGHT, wParam, MAKELONG(nHeight, 0));
  }
