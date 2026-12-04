/* Port: the standard window classes and MFC's control classes (package A) */

/* Registers "Button", "Static", "Edit", "ListBox", "ComboBox",
   "ComboLBox", "ScrollBar", "#32770", "#32768" and "AfxWnd" (the window
   procedures are in ctl_*.cpp, dlgcore.cpp and menu.cpp), MFC's
   AfxRegisterWndClass, and CStatic, CButton, CListBox, CComboBox and CEdit
   (CScrollBar is in ctl_scrollbar.cpp) with MFC 4.2's reflection of
   owner-draw messages to the control objects. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

//==================================================================================
// Class registration
//==================================================================================

static void Register(const char *szName, WNDPROC pfnProc, UINT nStyle, HCURSOR hCursor, HBRUSH hbr, int cbWndExtra = 0)
  {
  if (AfxFindWndClass(szName)) return;
  WNDCLASS wc;
  memset(&wc, 0, sizeof(wc));
  wc.style = nStyle;
  wc.lpfnWndProc = pfnProc;
  wc.cbWndExtra = cbWndExtra;
  wc.hCursor = hCursor;
  wc.hbrBackground = hbr;
  wc.lpszClassName = szName;
  RegisterClass(&wc);
  }

void AfxRegisterStandardClasses()
  {
  HCURSOR hArrow = LoadCursor(NULL, IDC_ARROW);
  HCURSOR hIBeam = LoadCursor(NULL, IDC_IBEAM);
  Register("Button", AfxButtonWndProc, CS_DBLCLKS | CS_PARENTDC | CS_HREDRAW | CS_VREDRAW, hArrow, NULL);
  Register("Static", AfxStaticWndProc, CS_DBLCLKS | CS_PARENTDC, hArrow, NULL);
  Register("Edit", AfxEditWndProc, CS_DBLCLKS | CS_PARENTDC, hIBeam, NULL);
  Register("ListBox", AfxListBoxWndProc, CS_DBLCLKS | CS_PARENTDC, hArrow, NULL);
  Register("ComboBox", AfxComboBoxWndProc, CS_DBLCLKS | CS_PARENTDC | CS_HREDRAW | CS_VREDRAW, hArrow, NULL);
  Register("ComboLBox", AfxComboLBoxWndProc, CS_DBLCLKS | CS_SAVEBITS, hArrow, NULL);
  Register("ScrollBar", AfxScrollBarWndProc, CS_DBLCLKS | CS_PARENTDC | CS_HREDRAW | CS_VREDRAW, hArrow, NULL);
  // Dialogs: DLGWINDOWEXTRA bytes of window data
  Register("#32770", AfxDefDlgWndProc, CS_DBLCLKS | CS_SAVEBITS, hArrow, NULL, 30);
  Register("#32768", AfxPopupMenuWndProc, CS_DBLCLKS | CS_SAVEBITS, hArrow, NULL);
  // MFC's default class (_afxWnd)
  Register("AfxWnd", DefWindowProc, CS_DBLCLKS | CS_HREDRAW | CS_VREDRAW, hArrow, NULL);
  }

LPCTSTR AFXAPI AfxRegisterWndClass(UINT nClassStyle, HCURSOR hCursor, HBRUSH hbrBackground, HICON hIcon)
  {
  // Returns a temporary string name for the class
  static char szName[96];
  HINSTANCE hInst = AfxGetInstanceHandle();
  // generate a synthetic name for this class
  if (hCursor == NULL && hbrBackground == NULL && hIcon == NULL)
    snprintf(szName, sizeof(szName), "Afx:%lx:%x", (unsigned long)(UINT_PTR)hInst, nClassStyle);
  else
    snprintf(szName, sizeof(szName), "Afx:%lx:%x:%lx:%lx:%lx", (unsigned long)(UINT_PTR)hInst, nClassStyle,
             (unsigned long)(UINT_PTR)hCursor, (unsigned long)(UINT_PTR)hbrBackground, (unsigned long)(UINT_PTR)hIcon);
  // see if the class already exists
  WNDCLASS wndcls;
  if (::GetClassInfo(hInst, szName, &wndcls)) return szName;
  // otherwise we need to register a new class
  memset(&wndcls, 0, sizeof(wndcls));
  wndcls.style = nClassStyle;
  wndcls.lpfnWndProc = DefWindowProc;
  wndcls.hInstance = hInst;
  wndcls.hIcon = hIcon;
  wndcls.hCursor = hCursor;
  wndcls.hbrBackground = hbrBackground;
  wndcls.lpszClassName = szName;
  ::RegisterClass(&wndcls);
  return szName;
  }

//==================================================================================
// CStatic
//==================================================================================

BOOL CStatic::Create(LPCTSTR lpszText, DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID)
  {
  CWnd *pWnd = this;
  return pWnd->Create("STATIC", lpszText, dwStyle, rect, pParentWnd, nID);
  }

CStatic::~CStatic()
  {
  DestroyWindow();
  }

BOOL CStatic::OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult)
  {
  return CWnd::OnChildNotify(message, wParam, lParam, pResult);
  }

//==================================================================================
// CButton
//==================================================================================

BOOL CButton::Create(LPCTSTR lpszCaption, DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID)
  {
  CWnd *pWnd = this;
  return pWnd->Create("BUTTON", lpszCaption, dwStyle, rect, pParentWnd, nID);
  }

CButton::~CButton()
  {
  DestroyWindow();
  }

void CButton::DrawItem(LPDRAWITEMSTRUCT)
  {
  // MFC asserts: owner-drawn buttons must override DrawItem
  }

BOOL CButton::OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult)
  {
  if (message != WM_DRAWITEM) return CWnd::OnChildNotify(message, wParam, lParam, pResult);
  DrawItem((LPDRAWITEMSTRUCT)lParam);
  return TRUE;
  }

//==================================================================================
// CListBox
//==================================================================================

BOOL CListBox::Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID)
  {
  CWnd *pWnd = this;
  return pWnd->Create("LISTBOX", NULL, dwStyle, rect, pParentWnd, nID);
  }

CListBox::~CListBox()
  {
  DestroyWindow();
  }

void CListBox::GetText(int nIndex, CString &rString) const
  {
  int nLen = GetTextLen(nIndex);
  if (nLen < 0) { rString.Empty(); return; }
  GetText(nIndex, rString.GetBufferSetLength(nLen));
  rString.ReleaseBuffer();
  }

UINT CListBox::ItemFromPoint(CPoint pt, BOOL &bOutside) const
  {
  DWORD dw = (DWORD)::SendMessage(m_hWnd, LB_ITEMFROMPOINT, 0, MAKELPARAM(pt.x, pt.y));
  bOutside = !!HIWORD(dw);
  return LOWORD(dw);
  }

void CListBox::DrawItem(LPDRAWITEMSTRUCT)
  {
  }

void CListBox::MeasureItem(LPMEASUREITEMSTRUCT)
  {
  }

int CListBox::CompareItem(LPCOMPAREITEMSTRUCT)
  {
  return 0;
  }

void CListBox::DeleteItem(LPDELETEITEMSTRUCT)
  {
  // default to nothing
  }

int CListBox::VKeyToItem(UINT, UINT)
  {
  return -1; // default - perform default action
  }

int CListBox::CharToItem(UINT, UINT)
  {
  return -1; // default - perform default action
  }

BOOL CListBox::OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult)
  {
  switch (message)
    {
    case WM_DRAWITEM:
      DrawItem((LPDRAWITEMSTRUCT)lParam);
      break;
    case WM_MEASUREITEM:
      MeasureItem((LPMEASUREITEMSTRUCT)lParam);
      break;
    case WM_COMPAREITEM:
      {
      LRESULT l = CompareItem((LPCOMPAREITEMSTRUCT)lParam);
      if (pResult) *pResult = l;
      break;
      }
    case WM_DELETEITEM:
      DeleteItem((LPDELETEITEMSTRUCT)lParam);
      break;
    case WM_VKEYTOITEM:
      {
      LRESULT l = VKeyToItem(LOWORD(wParam), HIWORD(wParam));
      if (pResult) *pResult = l;
      break;
      }
    case WM_CHARTOITEM:
      {
      LRESULT l = CharToItem(LOWORD(wParam), HIWORD(wParam));
      if (pResult) *pResult = l;
      break;
      }
    default:
      return CWnd::OnChildNotify(message, wParam, lParam, pResult);
    }
  return TRUE;
  }

//==================================================================================
// CComboBox
//==================================================================================

BOOL CComboBox::Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID)
  {
  CWnd *pWnd = this;
  return pWnd->Create("COMBOBOX", NULL, dwStyle, rect, pParentWnd, nID);
  }

CComboBox::~CComboBox()
  {
  DestroyWindow();
  }

void CComboBox::GetLBText(int nIndex, CString &rString) const
  {
  int nLen = GetLBTextLen(nIndex);
  if (nLen < 0) { rString.Empty(); return; }
  GetLBText(nIndex, rString.GetBufferSetLength(nLen));
  rString.ReleaseBuffer();
  }

void CComboBox::DrawItem(LPDRAWITEMSTRUCT)
  {
  }

void CComboBox::MeasureItem(LPMEASUREITEMSTRUCT)
  {
  }

int CComboBox::CompareItem(LPCOMPAREITEMSTRUCT)
  {
  return 0;
  }

void CComboBox::DeleteItem(LPDELETEITEMSTRUCT)
  {
  // default to nothing
  }

BOOL CComboBox::OnChildNotify(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult)
  {
  switch (message)
    {
    case WM_DRAWITEM:
      DrawItem((LPDRAWITEMSTRUCT)lParam);
      break;
    case WM_MEASUREITEM:
      MeasureItem((LPMEASUREITEMSTRUCT)lParam);
      break;
    case WM_COMPAREITEM:
      {
      LRESULT l = CompareItem((LPCOMPAREITEMSTRUCT)lParam);
      if (pResult) *pResult = l;
      break;
      }
    case WM_DELETEITEM:
      DeleteItem((LPDELETEITEMSTRUCT)lParam);
      break;
    default:
      return CWnd::OnChildNotify(message, wParam, lParam, pResult);
    }
  return TRUE;
  }

//==================================================================================
// CEdit
//==================================================================================

#ifndef EM_SETPASSWORDCHAR
#define EM_SETPASSWORDCHAR 0x00CC
#endif

BOOL CEdit::Create(DWORD dwStyle, const RECT &rect, CWnd *pParentWnd, UINT nID)
  {
  CWnd *pWnd = this;
  return pWnd->Create("EDIT", NULL, dwStyle, rect, pParentWnd, nID);
  }

CEdit::~CEdit()
  {
  DestroyWindow();
  }

void CEdit::SetPasswordChar(TCHAR ch)
  {
  ::SendMessage(m_hWnd, EM_SETPASSWORDCHAR, (BYTE)ch, 0);
  }
