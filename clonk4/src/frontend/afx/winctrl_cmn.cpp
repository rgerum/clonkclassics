/* Port: mini MFC for the Clonk 4 frontend: the common control classes (MFC winctrl2.cpp) */

/* Port: InitCommonControls registers the port's comctl32 window classes
   (ctl_*.cpp); the MFC wrappers CTabCtrl, CListCtrl, CTreeCtrl,
   CSpinButtonCtrl, CHotKeyCtrl and CRichEditCtrl are MFC 4.2's out-of-line
   members (most of their interface is inline in afxcmn.h). */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

// RichEdit 1.0 messages and options that afxwin32.h leaves out
#ifndef EM_GETLIMITTEXT_RE
#define EM_GETLIMITTEXT_RE (WM_USER + 37)
#endif
#ifndef ECOOP_OR
#define ECOOP_OR      0x0002
#define ECOOP_AND     0x0003
#define ECO_READONLY  0x00000800
#endif

//==================================================================================
// Registration
//==================================================================================

void AfxRegisterCommonControls()
  {
  static BOOL fRegistered = FALSE;
  if (fRegistered) return;
  fRegistered = TRUE;
  struct { LPCSTR szName; WNDPROC pfnProc; LPCSTR szCursor; } Classes[] = {
    { WC_TABCONTROL, AfxTabCtrlProc, IDC_ARROW },
    { WC_LISTVIEW, AfxListViewProc, IDC_ARROW },
    { WC_HEADER, AfxHeaderProc, IDC_ARROW },
    { WC_TREEVIEW, AfxTreeViewProc, IDC_ARROW },
    { UPDOWN_CLASS, AfxUpDownProc, IDC_ARROW },
    { HOTKEY_CLASS, AfxHotKeyProc, IDC_ARROW },
    { RICHEDIT_CLASS, AfxRichEditProc, IDC_IBEAM },
    };
  for (auto &c : Classes)
    {
    WNDCLASS wc;
    memset(&wc, 0, sizeof(wc));
    wc.style = CS_DBLCLKS | CS_GLOBALCLASS | CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = c.pfnProc;
    wc.hCursor = LoadCursor(NULL, c.szCursor);
    wc.lpszClassName = c.szName;
    RegisterClass(&wc);
    }
  }

void InitCommonControls()
  {
  AfxRegisterCommonControls();
  }

BOOL InitCommonControlsEx(const INITCOMMONCONTROLSEX *picce)
  {
  AfxRegisterCommonControls();
  return TRUE;
  }

//==================================================================================
// CTabCtrl
//==================================================================================

BOOL CTabCtrl::Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID)
  {
  InitCommonControls();
  return CWnd::Create(WC_TABCONTROL, NULL, dwStyle, rect, pParentWnd, nID);
  }

BOOL CTabCtrl::InsertItem(int nItem, LPCTSTR lpszItem)
  {
  TC_ITEM item;
  memset(&item, 0, sizeof(item));
  item.mask = TCIF_TEXT;
  item.pszText = (LPTSTR)lpszItem;
  return InsertItem(nItem, &item);
  }

BOOL CTabCtrl::InsertItem(int nItem, LPCTSTR lpszItem, int nImage)
  {
  TC_ITEM item;
  memset(&item, 0, sizeof(item));
  item.mask = TCIF_TEXT | TCIF_IMAGE;
  item.pszText = (LPTSTR)lpszItem;
  item.iImage = nImage;
  return InsertItem(nItem, &item);
  }

void CTabCtrl::DrawItem(LPDRAWITEMSTRUCT)
  {
  // Owner-drawn tab controls must override this
  ASSERT(FALSE);
  }

BOOL CTabCtrl::OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult)
  {
  if (message != WM_DRAWITEM) return CWnd::OnChildNotify(message, wParam, lParam, pResult);
  DrawItem((LPDRAWITEMSTRUCT)lParam);
  return TRUE;
  }

// 4.07 lib: 0x42ad39
CTabCtrl::~CTabCtrl()
  {
  DestroyWindow();
  }

//==================================================================================
// CListCtrl
//==================================================================================

BEGIN_MESSAGE_MAP(CListCtrl, CWnd)
  ON_WM_NCDESTROY()
END_MESSAGE_MAP()

BOOL CListCtrl::Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID)
  {
  InitCommonControls();
  return CWnd::Create(WC_LISTVIEW, NULL, dwStyle, rect, pParentWnd, nID);
  }

// 4.07 lib: 0x42aa3c
BOOL CListCtrl::SetItem(int nItem, int nSubItem, UINT nMask, LPCTSTR lpszItem, int nImage,
                        UINT nState, UINT nStateMask, LPARAM lParam)
  {
  LV_ITEM lvi;
  memset(&lvi, 0, sizeof(lvi));
  lvi.mask = nMask;
  lvi.iItem = nItem;
  lvi.iSubItem = nSubItem;
  lvi.stateMask = nStateMask;
  lvi.state = nState;
  lvi.pszText = (LPTSTR)lpszItem;
  lvi.iImage = nImage;
  lvi.lParam = lParam;
  return (BOOL)::SendMessage(m_hWnd, LVM_SETITEM, 0, (LPARAM)&lvi);
  }

BOOL CListCtrl::SetItemState(int nItem, UINT nState, UINT nMask)
  {
  LV_ITEM lvi;
  memset(&lvi, 0, sizeof(lvi));
  lvi.stateMask = nMask;
  lvi.state = nState;
  return (BOOL)::SendMessage(m_hWnd, LVM_SETITEMSTATE, nItem, (LPARAM)&lvi);
  }

CString CListCtrl::GetItemText(int nItem, int nSubItem) const
  {
  LV_ITEM lvi;
  memset(&lvi, 0, sizeof(LV_ITEM));
  lvi.iSubItem = nSubItem;
  CString str;
  int nLen = 128;
  int nRes;
  do
    {
    nLen *= 2;
    lvi.cchTextMax = nLen;
    lvi.pszText = str.GetBufferSetLength(nLen);
    nRes = (int)::SendMessage(m_hWnd, LVM_GETITEMTEXT, (WPARAM)nItem, (LPARAM)&lvi);
    }
  while (nRes == nLen - 1);
  str.ReleaseBuffer();
  return str;
  }

int CListCtrl::GetItemText(int nItem, int nSubItem, LPTSTR lpszText, int nLen) const
  {
  LV_ITEM lvi;
  memset(&lvi, 0, sizeof(LV_ITEM));
  lvi.iSubItem = nSubItem;
  lvi.cchTextMax = nLen;
  lvi.pszText = lpszText;
  return (int)::SendMessage(m_hWnd, LVM_GETITEMTEXT, (WPARAM)nItem, (LPARAM)&lvi);
  }

BOOL CListCtrl::SetItemText(int nItem, int nSubItem, LPCTSTR lpszText)
  {
  LV_ITEM lvi;
  memset(&lvi, 0, sizeof(LV_ITEM));
  lvi.iSubItem = nSubItem;
  lvi.pszText = (LPTSTR)lpszText;
  return (BOOL)::SendMessage(m_hWnd, LVM_SETITEMTEXT, nItem, (LPARAM)&lvi);
  }

// 4.07 lib: 0x42aa8a
DWORD_PTR CListCtrl::GetItemData(int nItem) const
  {
  LV_ITEM lvi;
  memset(&lvi, 0, sizeof(LV_ITEM));
  lvi.iItem = nItem;
  lvi.mask = LVIF_PARAM;
  ::SendMessage(m_hWnd, LVM_GETITEM, 0, (LPARAM)&lvi);
  return (DWORD_PTR)lvi.lParam;
  }

int CListCtrl::InsertItem(UINT nMask, int nItem, LPCTSTR lpszItem, UINT nState, UINT nStateMask, int nImage, LPARAM lParam)
  {
  LV_ITEM item;
  memset(&item, 0, sizeof(item));
  item.mask = nMask;
  item.iItem = nItem;
  item.iSubItem = 0;
  item.pszText = (LPTSTR)lpszItem;
  item.state = nState;
  item.stateMask = nStateMask;
  item.iImage = nImage;
  item.lParam = lParam;
  return CListCtrl::InsertItem(&item);
  }

// 4.07 lib: 0x42a9e9
int CListCtrl::InsertColumn(int nCol, LPCTSTR lpszColumnHeading, int nFormat, int nWidth, int nSubItem)
  {
  LV_COLUMN column;
  memset(&column, 0, sizeof(column));
  column.mask = LVCF_TEXT | LVCF_FMT;
  column.pszText = (LPTSTR)lpszColumnHeading;
  column.fmt = nFormat;
  if (nWidth != -1) { column.mask |= LVCF_WIDTH; column.cx = nWidth; }
  if (nSubItem != -1) { column.mask |= LVCF_SUBITEM; column.iSubItem = nSubItem; }
  return CListCtrl::InsertColumn(nCol, &column);
  }

int CListCtrl::HitTest(CPoint pt, UINT *pFlags) const
  {
  LV_HITTESTINFO hti;
  memset(&hti, 0, sizeof(hti));
  hti.pt = pt;
  int nRes = (int)::SendMessage(m_hWnd, LVM_HITTEST, 0, (LPARAM)&hti);
  if (pFlags != NULL) *pFlags = hti.flags;
  return nRes;
  }

CImageList *CListCtrl::CreateDragImage(int nItem, LPPOINT lpPoint)
  {
  HIMAGELIST hImageList = (HIMAGELIST)::SendMessage(m_hWnd, LVM_CREATEDRAGIMAGE, nItem, (LPARAM)lpPoint);
  if (hImageList == NULL) return NULL;
  CImageList *pImageList = new CImageList;
  VERIFY(pImageList->Attach(hImageList));
  return pImageList;
  }

void CListCtrl::DrawItem(LPDRAWITEMSTRUCT)
  {
  // LVS_OWNERDRAWFIXED list views must override this
  ASSERT(FALSE);
  }

BOOL CListCtrl::OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult)
  {
  if (message != WM_DRAWITEM) return CWnd::OnChildNotify(message, wParam, lParam, pResult);
  DrawItem((LPDRAWITEMSTRUCT)lParam);
  return TRUE;
  }

void CListCtrl::RemoveImageList(int nImageList)
  {
  // Image lists that belong to a CImageList are not destroyed with the control
  HIMAGELIST h = (HIMAGELIST)SendMessage(LVM_GETIMAGELIST, (WPARAM)nImageList);
  if (CImageList::FromHandlePermanent(h) != NULL)
    SendMessage(LVM_SETIMAGELIST, (WPARAM)nImageList, 0);
  }

void CListCtrl::OnNcDestroy()
  {
  // Without LVS_SHAREIMAGELISTS the list view destroys its image lists
  if (!(GetStyle() & LVS_SHAREIMAGELISTS))
    {
    RemoveImageList(LVSIL_NORMAL);
    RemoveImageList(LVSIL_SMALL);
    RemoveImageList(LVSIL_STATE);
    }
  CWnd::OnNcDestroy();
  }

// 4.07 lib: 0x42a9b1
CListCtrl::~CListCtrl()
  {
  DestroyWindow();
  }

//==================================================================================
// CTreeCtrl
//==================================================================================

BEGIN_MESSAGE_MAP(CTreeCtrl, CWnd)
  ON_WM_DESTROY()
END_MESSAGE_MAP()

BOOL CTreeCtrl::Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID)
  {
  InitCommonControls();
  return CWnd::Create(WC_TREEVIEW, NULL, dwStyle, rect, pParentWnd, nID);
  }

CString CTreeCtrl::GetItemText(HTREEITEM hItem) const
  {
  TV_ITEM item;
  memset(&item, 0, sizeof(item));
  item.hItem = hItem;
  item.mask = TVIF_TEXT;
  CString str;
  int nLen = 128;
  int nRes;
  do
    {
    nLen *= 2;
    item.pszText = str.GetBufferSetLength(nLen);
    item.pszText[0] = 0;
    item.cchTextMax = nLen;
    ::SendMessage(m_hWnd, TVM_GETITEM, 0, (LPARAM)&item);
    nRes = lstrlen(item.pszText);
    }
  while (nRes == nLen - 1);
  str.ReleaseBuffer();
  return str;
  }

BOOL CTreeCtrl::GetItemImage(HTREEITEM hItem, int &nImage, int &nSelectedImage) const
  {
  TV_ITEM item;
  memset(&item, 0, sizeof(item));
  item.hItem = hItem;
  item.mask = TVIF_IMAGE | TVIF_SELECTEDIMAGE;
  BOOL bRes = (BOOL)::SendMessage(m_hWnd, TVM_GETITEM, 0, (LPARAM)&item);
  if (bRes)
    {
    nImage = item.iImage;
    nSelectedImage = item.iSelectedImage;
    }
  return bRes;
  }

UINT CTreeCtrl::GetItemState(HTREEITEM hItem, UINT nStateMask) const
  {
  TV_ITEM item;
  memset(&item, 0, sizeof(item));
  item.hItem = hItem;
  item.mask = TVIF_STATE;
  item.stateMask = nStateMask;
  item.state = 0;
  ::SendMessage(m_hWnd, TVM_GETITEM, 0, (LPARAM)&item);
  return item.state;
  }

// 4.07 lib: 0x42ab68
DWORD_PTR CTreeCtrl::GetItemData(HTREEITEM hItem) const
  {
  TV_ITEM item;
  memset(&item, 0, sizeof(item));
  item.hItem = hItem;
  item.mask = TVIF_PARAM;
  ::SendMessage(m_hWnd, TVM_GETITEM, 0, (LPARAM)&item);
  return (DWORD_PTR)item.lParam;
  }

BOOL CTreeCtrl::ItemHasChildren(HTREEITEM hItem) const
  {
  TV_ITEM item;
  memset(&item, 0, sizeof(item));
  item.hItem = hItem;
  item.mask = TVIF_CHILDREN;
  ::SendMessage(m_hWnd, TVM_GETITEM, 0, (LPARAM)&item);
  return item.cChildren;
  }

// 4.07 lib: 0x42ab96
BOOL CTreeCtrl::SetItem(HTREEITEM hItem, UINT nMask, LPCTSTR lpszItem, int nImage, int nSelectedImage,
                        UINT nState, UINT nStateMask, LPARAM lParam)
  {
  TV_ITEM item;
  memset(&item, 0, sizeof(item));
  item.hItem = hItem;
  item.mask = nMask;
  item.pszText = (LPTSTR)lpszItem;
  item.iImage = nImage;
  item.iSelectedImage = nSelectedImage;
  item.state = nState;
  item.stateMask = nStateMask;
  item.lParam = lParam;
  return (BOOL)::SendMessage(m_hWnd, TVM_SETITEM, 0, (LPARAM)&item);
  }

// 4.07 lib: 0x42abe4
HTREEITEM CTreeCtrl::InsertItem(UINT nMask, LPCTSTR lpszItem, int nImage, int nSelectedImage, UINT nState, UINT nStateMask,
                                LPARAM lParam, HTREEITEM hParent, HTREEITEM hInsertAfter)
  {
  TV_INSERTSTRUCT tvis;
  memset(&tvis, 0, sizeof(tvis));
  tvis.hParent = hParent;
  tvis.hInsertAfter = hInsertAfter;
  tvis.item.mask = nMask;
  tvis.item.pszText = (LPTSTR)lpszItem;
  tvis.item.iImage = nImage;
  tvis.item.iSelectedImage = nSelectedImage;
  tvis.item.state = nState;
  tvis.item.stateMask = nStateMask;
  tvis.item.lParam = lParam;
  return (HTREEITEM)::SendMessage(m_hWnd, TVM_INSERTITEM, 0, (LPARAM)&tvis);
  }

// 4.07 lib: 0x42ac38
HTREEITEM CTreeCtrl::HitTest(CPoint pt, UINT *pFlags) const
  {
  TV_HITTESTINFO hti;
  memset(&hti, 0, sizeof(hti));
  hti.pt = pt;
  HTREEITEM h = (HTREEITEM)::SendMessage(m_hWnd, TVM_HITTEST, 0, (LPARAM)&hti);
  if (pFlags != NULL) *pFlags = hti.flags;
  return h;
  }

CImageList *CTreeCtrl::CreateDragImage(HTREEITEM hItem)
  {
  HIMAGELIST hImageList = (HIMAGELIST)::SendMessage(m_hWnd, TVM_CREATEDRAGIMAGE, 0, (LPARAM)hItem);
  if (hImageList == NULL) return NULL;
  CImageList *pImageList = new CImageList;
  VERIFY(pImageList->Attach(hImageList));
  return pImageList;
  }

void CTreeCtrl::RemoveImageList(int nImageList)
  {
  HIMAGELIST h = (HIMAGELIST)SendMessage(TVM_GETIMAGELIST, (WPARAM)nImageList);
  if (CImageList::FromHandlePermanent(h) != NULL)
    SendMessage(TVM_SETIMAGELIST, (WPARAM)nImageList, 0);
  }

void CTreeCtrl::OnDestroy()
  {
  RemoveImageList(TVSIL_NORMAL);
  RemoveImageList(TVSIL_STATE);
  CWnd::OnDestroy();
  }

// 4.07 lib: 0x42ab30
CTreeCtrl::~CTreeCtrl()
  {
  DestroyWindow();
  }

//==================================================================================
// CSpinButtonCtrl, CHotKeyCtrl
//==================================================================================

BOOL CSpinButtonCtrl::Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID)
  {
  InitCommonControls();
  return CWnd::Create(UPDOWN_CLASS, NULL, dwStyle, rect, pParentWnd, nID);
  }

void CSpinButtonCtrl::GetRange(int &lower, int &upper) const
  {
  DWORD dw = (DWORD)::SendMessage(m_hWnd, UDM_GETRANGE, 0, 0);
  lower = (int)(short)HIWORD(dw);
  upper = (int)(short)LOWORD(dw);
  }

// 4.07 lib: 0x42acc3
CSpinButtonCtrl::~CSpinButtonCtrl()
  {
  DestroyWindow();
  }

BOOL CHotKeyCtrl::Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID)
  {
  InitCommonControls();
  return CWnd::Create(HOTKEY_CLASS, NULL, dwStyle, rect, pParentWnd, nID);
  }

// 4.07 lib: 0x42acfb
CHotKeyCtrl::~CHotKeyCtrl()
  {
  DestroyWindow();
  }

//==================================================================================
// CRichEditCtrl
//==================================================================================

BOOL CRichEditCtrl::Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID)
  {
  // Port: RichEd32.dll is the port's RICHEDIT class (AfxInitRichEdit is package A's)
  AfxInitRichEdit();
  AfxRegisterCommonControls();
  return CWnd::Create(RICHEDIT_CLASS, NULL, dwStyle, rect, pParentWnd, nID);
  }

void CRichEditCtrl::GetSel(long &nStartChar, long &nEndChar) const
  {
  CHARRANGE cr;
  cr.cpMin = cr.cpMax = 0;
  ::SendMessage(m_hWnd, EM_EXGETSEL, 0, (LPARAM)&cr);
  nStartChar = cr.cpMin;
  nEndChar = cr.cpMax;
  }

long CRichEditCtrl::GetLimitText() const
  {
  return (long)::SendMessage(m_hWnd, EM_GETLIMITTEXT_RE, 0, 0);
  }

DWORD CRichEditCtrl::GetDefaultCharFormat(CHARFORMAT &cf) const
  {
  cf.cbSize = sizeof(CHARFORMAT);
  return (DWORD)::SendMessage(m_hWnd, EM_GETCHARFORMAT, 0, (LPARAM)&cf);
  }

DWORD CRichEditCtrl::GetSelectionCharFormat(CHARFORMAT &cf) const
  {
  cf.cbSize = sizeof(CHARFORMAT);
  return (DWORD)::SendMessage(m_hWnd, EM_GETCHARFORMAT, 1, (LPARAM)&cf);
  }

DWORD CRichEditCtrl::GetParaFormat(PARAFORMAT &pf) const
  {
  pf.cbSize = sizeof(PARAFORMAT);
  return (DWORD)::SendMessage(m_hWnd, EM_GETPARAFORMAT, 0, (LPARAM)&pf);
  }

CString CRichEditCtrl::GetSelText() const
  {
  CHARRANGE cr;
  cr.cpMin = cr.cpMax = 0;
  ::SendMessage(m_hWnd, EM_EXGETSEL, 0, (LPARAM)&cr);
  std::vector<char> Buffer((cr.cpMax - cr.cpMin + 1) * 2 + 1, 0);
  ::SendMessage(m_hWnd, EM_GETSELTEXT, 0, (LPARAM)Buffer.data());
  return CString(Buffer.data());
  }

BOOL CRichEditCtrl::SetDefaultCharFormat(CHARFORMAT &cf)
  {
  cf.cbSize = sizeof(CHARFORMAT);
  return (BOOL)::SendMessage(m_hWnd, EM_SETCHARFORMAT, 0, (LPARAM)&cf);
  }

// 4.07 lib: 0x42b73a
BOOL CRichEditCtrl::SetSelectionCharFormat(CHARFORMAT &cf)
  {
  cf.cbSize = sizeof(CHARFORMAT);
  return (BOOL)::SendMessage(m_hWnd, EM_SETCHARFORMAT, SCF_SELECTION, (LPARAM)&cf);
  }

BOOL CRichEditCtrl::SetWordCharFormat(CHARFORMAT &cf)
  {
  cf.cbSize = sizeof(CHARFORMAT);
  return (BOOL)::SendMessage(m_hWnd, EM_SETCHARFORMAT, SCF_SELECTION | SCF_WORD, (LPARAM)&cf);
  }

BOOL CRichEditCtrl::SetParaFormat(PARAFORMAT &pf)
  {
  pf.cbSize = sizeof(PARAFORMAT);
  return (BOOL)::SendMessage(m_hWnd, EM_SETPARAFORMAT, 0, (LPARAM)&pf);
  }

BOOL CRichEditCtrl::SetReadOnly(BOOL bReadOnly)
  {
  return (BOOL)::SendMessage(m_hWnd, EM_SETOPTIONS, bReadOnly ? ECOOP_OR : ECOOP_AND, bReadOnly ? ECO_READONLY : ~ECO_READONLY);
  }

// 4.07 lib: 0x42b711
void CRichEditCtrl::SetSel(long nStartChar, long nEndChar)
  {
  CHARRANGE cr;
  cr.cpMin = nStartChar;
  cr.cpMax = nEndChar;
  ::SendMessage(m_hWnd, EM_EXSETSEL, 0, (LPARAM)&cr);
  }

// 4.07 lib: 0x42addc
CRichEditCtrl::~CRichEditCtrl()
  {
  DestroyWindow();
  }
