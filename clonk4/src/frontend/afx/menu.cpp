/* Port: menus, the menu bar and popup menus (package A) */

/* Win32 menus on HMENU__ (afxwnd_impl.h): RT_MENU templates, the item
   functions, the Win95 menu bar of the desktop window (menu 156), popup
   menus ("#32768" windows) and the modal menu loop shared by the menu bar
   and TrackPopupMenu (mouse and keyboard, submenus, mnemonics,
   WM_INITMENU/WM_INITMENUPOPUP/WM_MENUSELECT, the chosen command posted as
   WM_COMMAND). Also MFC's CMenu. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

#include <algorithm>
#include <map>
#include <set>

//==================================================================================
// Menu objects
//==================================================================================

namespace
  {
  std::set<HMENU> &LiveMenus() { static std::set<HMENU> s; return s; }
  // Flags kept in AfxMenuItem::nFlags
  const UINT ItemFlagMask = MF_GRAYED | MF_DISABLED | MF_CHECKED | MF_POPUP | MF_SEPARATOR | MF_MENUBARBREAK
                          | MF_MENUBREAK | MF_OWNERDRAW | MF_BITMAP | MF_HELP | MF_DEFAULT;
  }

static HMENU NewMenu(BOOL fPopup)
  {
  HMENU hMenu = new HMENU__;
  hMenu->fPopup = fPopup;
  LiveMenus().insert(hMenu);
  return hMenu;
  }

HMENU CreateMenu()
  {
  return NewMenu(FALSE);
  }

HMENU CreatePopupMenu()
  {
  return NewMenu(TRUE);
  }

BOOL IsMenu(HMENU hMenu)
  {
  return hMenu && LiveMenus().count(hMenu) != 0;
  }

BOOL DestroyMenu(HMENU hMenu)
  {
  if (!IsMenu(hMenu)) return FALSE;
  LiveMenus().erase(hMenu);
  for (AfxMenuItem &item : hMenu->Items)
    if (item.nFlags & MF_POPUP) DestroyMenu((HMENU)item.nID);
  // Windows that still show it lose it
  for (HWND hWnd : AfxTopLevelWindows())
    if (hWnd->hMenu == hMenu) { hWnd->hMenu = NULL; hWnd->fNcPaint = TRUE; }
  delete hMenu;
  return TRUE;
  }

// The item for uId (MF_BYCOMMAND searches the submenus too)
static AfxMenuItem *FindItem(HMENU &hMenu, UINT uId, UINT uFlags, int *piPos = NULL)
  {
  if (!IsMenu(hMenu)) return NULL;
  if (uFlags & MF_BYPOSITION)
    {
    if (uId >= hMenu->Items.size()) return NULL;
    if (piPos) *piPos = (int)uId;
    return &hMenu->Items[uId];
    }
  for (size_t i = 0; i < hMenu->Items.size(); i++)
    {
    AfxMenuItem &item = hMenu->Items[i];
    if (item.nFlags & MF_POPUP)
      {
      HMENU hSub = (HMENU)item.nID;
      AfxMenuItem *pFound = FindItem(hSub, uId, uFlags, piPos);
      if (pFound) { hMenu = hSub; return pFound; }
      }
    else if ((UINT)item.nID == uId && !(item.nFlags & MF_SEPARATOR))
      {
      if (piPos) *piPos = (int)i;
      return &item;
      }
    }
  return NULL;
  }

static void MenuChanged(HMENU)
  {
  // A menu bar that shows it is drawn again
  for (HWND hWnd : AfxTopLevelWindows())
    if (hWnd->hMenu) { hWnd->fNcPaint = TRUE; AfxScreenChanged(); }
  }

static AfxMenuItem MakeItem(UINT uFlags, UINT_PTR uIDNewItem, LPCSTR lpNewItem)
  {
  AfxMenuItem item;
  item.nFlags = uFlags & ItemFlagMask;
  item.nID = uIDNewItem;
  if (!(uFlags & (MF_SEPARATOR | MF_BITMAP | MF_OWNERDRAW)) && lpNewItem) item.strText = lpNewItem;
  if (item.nFlags & MF_POPUP && IsMenu((HMENU)uIDNewItem)) ((HMENU)uIDNewItem)->fPopup = TRUE;
  return item;
  }

BOOL AppendMenu(HMENU hMenu, UINT uFlags, UINT_PTR uIDNewItem, LPCSTR lpNewItem)
  {
  if (!IsMenu(hMenu)) return FALSE;
  hMenu->Items.push_back(MakeItem(uFlags, uIDNewItem, lpNewItem));
  MenuChanged(hMenu);
  return TRUE;
  }

BOOL InsertMenu(HMENU hMenu, UINT uPosition, UINT uFlags, UINT_PTR uIDNewItem, LPCSTR lpNewItem)
  {
  if (!IsMenu(hMenu)) return FALSE;
  HMENU hTarget = hMenu;
  int iPos = -1;
  if ((uFlags & MF_BYPOSITION) && (uPosition == (UINT)-1 || uPosition >= hMenu->Items.size()))
    iPos = (int)hMenu->Items.size();
  else if (!FindItem(hTarget, uPosition, uFlags, &iPos)) return FALSE;
  hTarget->Items.insert(hTarget->Items.begin() + iPos, MakeItem(uFlags, uIDNewItem, lpNewItem));
  MenuChanged(hTarget);
  return TRUE;
  }

BOOL ModifyMenu(HMENU hMnu, UINT uPosition, UINT uFlags, UINT_PTR uIDNewItem, LPCSTR lpNewItem)
  {
  HMENU hTarget = hMnu;
  AfxMenuItem *pItem = FindItem(hTarget, uPosition, uFlags);
  if (!pItem) return FALSE;
  // A replaced submenu is destroyed
  if ((pItem->nFlags & MF_POPUP) && (!(uFlags & MF_POPUP) || (HMENU)uIDNewItem != (HMENU)pItem->nID))
    DestroyMenu((HMENU)pItem->nID);
  *pItem = MakeItem(uFlags, uIDNewItem, lpNewItem);
  MenuChanged(hTarget);
  return TRUE;
  }

static BOOL RemoveItem(HMENU hMenu, UINT uPosition, UINT uFlags, BOOL fDestroy)
  {
  HMENU hTarget = hMenu;
  int iPos = -1;
  AfxMenuItem *pItem = FindItem(hTarget, uPosition, uFlags, &iPos);
  if (!pItem) return FALSE;
  if (fDestroy && (pItem->nFlags & MF_POPUP)) DestroyMenu((HMENU)pItem->nID);
  hTarget->Items.erase(hTarget->Items.begin() + iPos);
  MenuChanged(hTarget);
  return TRUE;
  }

BOOL DeleteMenu(HMENU hMenu, UINT uPosition, UINT uFlags)
  {
  return RemoveItem(hMenu, uPosition, uFlags, TRUE);
  }

BOOL RemoveMenu(HMENU hMenu, UINT uPosition, UINT uFlags)
  {
  return RemoveItem(hMenu, uPosition, uFlags, FALSE);
  }

BOOL EnableMenuItem(HMENU hMenu, UINT uIDEnableItem, UINT uEnable)
  {
  HMENU hTarget = hMenu;
  AfxMenuItem *pItem = FindItem(hTarget, uIDEnableItem, uEnable);
  if (!pItem) return (BOOL)-1;
  UINT nOld = pItem->nFlags & (MF_GRAYED | MF_DISABLED);
  pItem->nFlags = (pItem->nFlags & ~(MF_GRAYED | MF_DISABLED)) | (uEnable & (MF_GRAYED | MF_DISABLED));
  if (nOld != (pItem->nFlags & (MF_GRAYED | MF_DISABLED))) MenuChanged(hTarget);
  return (BOOL)nOld;
  }

DWORD CheckMenuItem(HMENU hmenu, UINT uIDCheckItem, UINT uCheck)
  {
  HMENU hTarget = hmenu;
  AfxMenuItem *pItem = FindItem(hTarget, uIDCheckItem, uCheck);
  if (!pItem) return (DWORD)-1;
  DWORD dwOld = pItem->nFlags & MF_CHECKED;
  pItem->nFlags = (pItem->nFlags & ~MF_CHECKED) | (uCheck & MF_CHECKED);
  return dwOld;
  }

HMENU GetSubMenu(HMENU hMenu, int nPos)
  {
  if (!IsMenu(hMenu) || nPos < 0 || nPos >= (int)hMenu->Items.size()) return NULL;
  const AfxMenuItem &item = hMenu->Items[nPos];
  return (item.nFlags & MF_POPUP) ? (HMENU)item.nID : NULL;
  }

int GetMenuItemCount(HMENU hMenu)
  {
  if (!IsMenu(hMenu)) return -1;
  return (int)hMenu->Items.size();
  }

UINT GetMenuItemID(HMENU hMenu, int nPos)
  {
  if (!IsMenu(hMenu) || nPos < 0 || nPos >= (int)hMenu->Items.size()) return (UINT)-1;
  const AfxMenuItem &item = hMenu->Items[nPos];
  if (item.nFlags & MF_POPUP) return (UINT)-1;
  return (UINT)item.nID;
  }

UINT GetMenuState(HMENU hMenu, UINT uId, UINT uFlags)
  {
  HMENU hTarget = hMenu;
  AfxMenuItem *pItem = FindItem(hTarget, uId, uFlags);
  if (!pItem) return (UINT)-1;
  UINT nState = pItem->nFlags & (MF_GRAYED | MF_DISABLED | MF_CHECKED | MF_POPUP | MF_SEPARATOR | MF_MENUBARBREAK | MF_MENUBREAK | MF_OWNERDRAW | MF_BITMAP | MF_HELP | MF_DEFAULT);
  if (pItem->nFlags & MF_POPUP)
    {
    int nCount = GetMenuItemCount((HMENU)pItem->nID);
    return (UINT)MAKEWORD(nState & 0xFF, std::max(nCount, 0));
    }
  return nState;
  }

int GetMenuString(HMENU hMenu, UINT uIDItem, LPSTR lpString, int nMaxCount, UINT uFlag)
  {
  HMENU hTarget = hMenu;
  AfxMenuItem *pItem = FindItem(hTarget, uIDItem, uFlag);
  if (lpString && nMaxCount > 0) lpString[0] = 0;
  if (!pItem) return 0;
  int iLen = (int)pItem->strText.size();
  if (!lpString || nMaxCount <= 0) return iLen;
  iLen = std::min(iLen, nMaxCount - 1);
  memcpy(lpString, pItem->strText.data(), iLen);
  lpString[iLen] = 0;
  return iLen;
  }

//==================================================================================
// Menu templates
//==================================================================================

namespace
  {
  struct MenuReader
    {
    const BYTE *p, *pEnd;
    BOOL fError;
    WORD Word()
      {
      if (p + 2 > pEnd) { fError = TRUE; p = pEnd; return 0; }
      WORD w = (WORD)(p[0] | (p[1] << 8));
      p += 2;
      return w;
      }
    std::string String()
      {
      std::vector<WORD> w;
      for (;;) { WORD c = Word(); if (!c || fError) break; w.push_back(c); }
      return AfxWideToAnsi(w.data(), w.size());
      }
    };

  void ParseMenu(MenuReader &r, HMENU hMenu)
    {
    for (int iGuard = 0; iGuard < 1000 && !r.fError; iGuard++)
      {
      WORD wFlags = r.Word();
      AfxMenuItem item;
      if (wFlags & MF_POPUP)
        {
        item.strText = r.String();
        HMENU hSub = NewMenu(TRUE);
        ParseMenu(r, hSub);
        item.nID = (UINT_PTR)hSub;
        }
      else
        {
        item.nID = r.Word();
        item.strText = r.String();
        }
      item.nFlags = wFlags & ItemFlagMask & ~MF_END;
      // MENUITEM SEPARATOR is an empty item with id 0
      if (!(wFlags & MF_POPUP) && item.nID == 0 && item.strText.empty()) item.nFlags |= MF_SEPARATOR;
      hMenu->Items.push_back(item);
      if (wFlags & MF_END) break;
      }
    }
  }

HMENU LoadMenuIndirect(const void *lpMenuTemplate)
  {
  if (!lpMenuTemplate) return NULL;
  MenuReader r;
  r.p = (const BYTE*)lpMenuTemplate;
  r.pEnd = r.p + 0x100000;
  r.fError = FALSE;
  WORD wVersion = r.Word();
  WORD wOffset = r.Word();
  if (wVersion != 0) return NULL; // MENUEX_TEMPLATE is not used by the 1998 resources
  r.p += wOffset;
  HMENU hMenu = NewMenu(FALSE);
  ParseMenu(r, hMenu);
  return hMenu;
  }

HMENU LoadMenu(HINSTANCE hInstance, LPCSTR lpMenuName)
  {
  DWORD dwSize = 0;
  const BYTE *pData = AfxFindResourceData(hInstance, lpMenuName, RT_MENU, &dwSize);
  if (!pData) return NULL;
  MenuReader r;
  r.p = pData;
  r.pEnd = pData + dwSize;
  r.fError = FALSE;
  WORD wVersion = r.Word();
  WORD wOffset = r.Word();
  if (wVersion != 0) return NULL;
  r.p += wOffset;
  HMENU hMenu = NewMenu(FALSE);
  ParseMenu(r, hMenu);
  return hMenu;
  }

//==================================================================================
// Layout and drawing
//==================================================================================

namespace
  {
  const int MenuBarPadX = 6;       // text padding of a menu bar item
  const int PopupTextLeft = 18;    // check mark column
  const int PopupArrowWidth = 14;  // submenu arrow column
  const int PopupAccelGap = 12;
  const int SeparatorHeight = 8;

  std::string ItemLabel(const AfxMenuItem &item)
    {
    size_t n = item.strText.find('\t');
    return n == std::string::npos ? item.strText : item.strText.substr(0, n);
    }
  std::string ItemAccel(const AfxMenuItem &item)
    {
    size_t n = item.strText.find('\t');
    return n == std::string::npos ? std::string() : item.strText.substr(n + 1);
    }
  // Text width without the '&'s
  int TextWidth(const std::string &str, HFONT hFont)
    {
    std::string s;
    for (size_t i = 0; i < str.size(); i++)
      {
      if (str[i] == '&') { if (i + 1 < str.size() && str[i + 1] == '&') { s += '&'; i++; } continue; }
      s += str[i];
      }
    SIZE size = { 0, 0 };
    AfxTextExtent(hFont, s.c_str(), (int)s.size(), &size);
    return size.cx;
    }
  int ItemHeight()
    {
    SIZE size = { 0, 0 };
    AfxTextExtent(AfxGetDefaultGuiFont(FALSE), "Ay", 2, &size);
    return std::max<int>(size.cy + 4, 17);
    }
  }

// The menu bar items' rects in screen coordinates
static void MenuBarLayout(HWND hWnd, std::vector<RECT> &rects)
  {
  rects.clear();
  if (!AfxIsLiveWindow(hWnd) || !IsMenu(hWnd->hMenu)) return;
  AfxNCRects nc;
  AfxGetNCRects(hWnd, nc);
  HFONT hFont = AfxGetDefaultGuiFont(FALSE);
  int x = nc.rcMenu.left;
  for (const AfxMenuItem &item : hWnd->hMenu->Items)
    {
    int w = TextWidth(ItemLabel(item), hFont) + 2 * MenuBarPadX;
    RECT rc = { x, nc.rcMenu.top, x + w, nc.rcMenu.bottom - 1 };
    rects.push_back(rc);
    x += w;
    }
  }

int AfxMenuBarItemFromPoint(HWND hWnd, POINT ptScreen)
  {
  std::vector<RECT> rects;
  MenuBarLayout(hWnd, rects);
  for (size_t i = 0; i < rects.size(); i++)
    if (PtInRect(&rects[i], ptScreen)) return (int)i;
  return -1;
  }

int AfxMenuBarFindMnemonic(HWND hWnd, char ch)
  {
  if (!AfxIsLiveWindow(hWnd) || !IsMenu(hWnd->hMenu)) return -1;
  if (ch >= 'A' && ch <= 'Z') ch += 32;
  for (size_t i = 0; i < hWnd->hMenu->Items.size(); i++)
    if (AfxGetMnemonic(hWnd->hMenu->Items[i].strText.c_str()) == ch) return (int)i;
  return -1;
  }

// The menu bar item that the menu loop has open (drawn pressed)
static HWND g_hTrackBarWnd = NULL;
static int g_iTrackBarItem = -1;

static void DrawGrayedText(HDC hDC, const char *szText, RECT rc, UINT nFormat)
  {
  // Win95 embossed gray: white shadow, gray text
  RECT rcShadow = rc;
  OffsetRect(&rcShadow, 1, 1);
  SetTextColor(hDC, AfxSysColorRef(COLOR_3DHILIGHT));
  DrawText(hDC, szText, -1, &rcShadow, nFormat);
  SetTextColor(hDC, AfxSysColorRef(COLOR_GRAYTEXT));
  DrawText(hDC, szText, -1, &rc, nFormat);
  }

void AfxDrawMenuBar(HWND hWnd, HDC hWindowDC)
  {
  AfxNCRects nc;
  AfxGetNCRects(hWnd, nc);
  if (IsRectEmpty(&nc.rcMenu)) return;
  int ox = hWnd->rcWindow.left, oy = hWnd->rcWindow.top;
  RECT rcBar = nc.rcMenu;
  OffsetRect(&rcBar, -ox, -oy);
  AfxFillSysColor(hWindowDC, rcBar, COLOR_MENU);
  // Win95: a 3D face line below the bar
  std::vector<RECT> rects;
  MenuBarLayout(hWnd, rects);
  HGDIOBJ hOld = SelectObject(hWindowDC, AfxGetDefaultGuiFont(FALSE));
  SetBkMode(hWindowDC, TRANSPARENT);
  for (size_t i = 0; i < rects.size(); i++)
    {
    const AfxMenuItem &item = hWnd->hMenu->Items[i];
    RECT rc = rects[i];
    OffsetRect(&rc, -ox, -oy);
    BOOL fOpen = hWnd == g_hTrackBarWnd && (int)i == g_iTrackBarItem;
    if (fOpen) DrawEdge(hWindowDC, &rc, BDR_SUNKENOUTER, BF_RECT);
    RECT rcText = rc;
    if (fOpen) OffsetRect(&rcText, 1, 1);
    std::string strLabel = ItemLabel(item);
    UINT nFormat = DT_CENTER | DT_VCENTER | DT_SINGLELINE;
    if (item.nFlags & (MF_GRAYED | MF_DISABLED)) DrawGrayedText(hWindowDC, strLabel.c_str(), rcText, nFormat);
    else
      {
      SetTextColor(hWindowDC, AfxSysColorRef(COLOR_MENUTEXT));
      DrawText(hWindowDC, strLabel.c_str(), -1, &rcText, nFormat);
      }
    }
  SelectObject(hWindowDC, hOld);
  }

// Popup menu layout: item rects in client coordinates
static void PopupLayout(HMENU hMenu, std::vector<RECT> &rects, SIZE &sizeClient)
  {
  rects.clear();
  HFONT hFont = AfxGetDefaultGuiFont(FALSE);
  int iHeight = ItemHeight();
  int wLabel = 0, wAccel = 0;
  BOOL fArrow = FALSE;
  for (const AfxMenuItem &item : hMenu->Items)
    {
    if (item.nFlags & MF_SEPARATOR) continue;
    wLabel = std::max(wLabel, TextWidth(ItemLabel(item), hFont));
    std::string strAccel = ItemAccel(item);
    if (!strAccel.empty()) wAccel = std::max(wAccel, TextWidth(strAccel, hFont));
    if (item.nFlags & MF_POPUP) fArrow = TRUE;
    }
  int w = PopupTextLeft + wLabel + (wAccel ? PopupAccelGap + wAccel : 0) + PopupArrowWidth;
  (void)fArrow;
  int y = 0;
  for (const AfxMenuItem &item : hMenu->Items)
    {
    int h = (item.nFlags & MF_SEPARATOR) ? SeparatorHeight : iHeight;
    RECT rc = { 0, y, w, y + h };
    rects.push_back(rc);
    y += h;
    }
  sizeClient.cx = w;
  sizeClient.cy = y;
  }

static void DrawCheckMark(HDC hDC, int x, int y, COLORREF cr)
  {
  // The Win95 menu check mark, 7x7
  static const char *Mark[7] = { "......#", ".....##", "#...###", "##.###.", "#####..", ".###...", "..#...." };
  for (int iy = 0; iy < 7; iy++)
    for (int ix = 0; ix < 7; ix++)
      if (Mark[iy][ix] == '#') SetPixel(hDC, x + ix, y + iy, cr);
  }

static void DrawSubmenuArrow(HDC hDC, int x, int y, COLORREF cr)
  {
  // A right-pointing triangle, 4 wide, 7 high
  for (int i = 0; i < 4; i++)
    for (int j = i; j < 7 - i; j++) SetPixel(hDC, x + i, y + j, cr);
  }

//==================================================================================
// The menu loop
//==================================================================================

namespace
  {
  struct MenuLevel
    {
    HMENU hMenu;
    HWND hWnd;      // the "#32768" window
    int iSel;       // selected item, -1 none
    std::vector<RECT> Rects;
    };

  struct MenuTracker
    {
    HWND hOwner;
    UINT nFlags;
    BOOL fMenuBar;
    HMENU hBar;
    int iBarItem;
    std::vector<MenuLevel> Levels;
    BOOL fDone;
    UINT nResult;
    BOOL fNotify;
    BOOL fButtonUpSeen;     // the release of the click that opened the menu
    };

  MenuTracker *g_pTracker = NULL;

  MenuLevel *LevelOf(HWND hWnd)
    {
    if (!g_pTracker) return NULL;
    for (MenuLevel &lvl : g_pTracker->Levels) if (lvl.hWnd == hWnd) return &lvl;
    return NULL;
    }
  }

LRESULT CALLBACK AfxPopupMenuWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  switch (nMsg)
    {
    case WM_MOUSEACTIVATE:
      return MA_NOACTIVATE;
    case WM_ERASEBKGND:
      return 1;
    case WM_PAINT:
      {
      PAINTSTRUCT ps;
      HDC hDC = BeginPaint(hWnd, &ps);
      RECT rcClient;
      GetClientRect(hWnd, &rcClient);
      AfxFillSysColor(hDC, rcClient, COLOR_MENU);
      MenuLevel *pLevel = LevelOf(hWnd);
      if (pLevel && IsMenu(pLevel->hMenu))
        {
        HGDIOBJ hOld = SelectObject(hDC, AfxGetDefaultGuiFont(FALSE));
        SetBkMode(hDC, TRANSPARENT);
        for (size_t i = 0; i < pLevel->hMenu->Items.size() && i < pLevel->Rects.size(); i++)
          {
          const AfxMenuItem &item = pLevel->hMenu->Items[i];
          RECT rc = pLevel->Rects[i];
          if (item.nFlags & MF_SEPARATOR)
            {
            int y = (rc.top + rc.bottom) / 2 - 1;
            RECT rcLine = { rc.left + 1, y, rc.right - 1, y + 1 };
            AfxFillSysColor(hDC, rcLine, COLOR_3DSHADOW);
            OffsetRect(&rcLine, 0, 1);
            AfxFillSysColor(hDC, rcLine, COLOR_3DHILIGHT);
            continue;
            }
          BOOL fSel = (int)i == pLevel->iSel;
          BOOL fGray = (item.nFlags & (MF_GRAYED | MF_DISABLED)) != 0;
          if (fSel) AfxFillSysColor(hDC, rc, COLOR_HIGHLIGHT);
          COLORREF crText = AfxSysColorRef(fSel ? COLOR_HIGHLIGHTTEXT : COLOR_MENUTEXT);
          RECT rcText = rc;
          rcText.left += PopupTextLeft;
          rcText.right -= PopupArrowWidth;
          std::string strLabel = ItemLabel(item), strAccel = ItemAccel(item);
          UINT nFormat = DT_LEFT | DT_VCENTER | DT_SINGLELINE;
          if (fGray && !fSel) DrawGrayedText(hDC, strLabel.c_str(), rcText, nFormat);
          else
            {
            SetTextColor(hDC, fGray ? AfxSysColorRef(COLOR_GRAYTEXT) : crText);
            DrawText(hDC, strLabel.c_str(), -1, &rcText, nFormat);
            }
          if (!strAccel.empty())
            {
            SetTextColor(hDC, fGray ? AfxSysColorRef(COLOR_GRAYTEXT) : crText);
            DrawText(hDC, strAccel.c_str(), -1, &rcText, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
            }
          if (item.nFlags & MF_CHECKED)
            DrawCheckMark(hDC, rc.left + 6, (rc.top + rc.bottom) / 2 - 3, fGray ? AfxSysColorRef(COLOR_GRAYTEXT) : crText);
          if (item.nFlags & MF_POPUP)
            DrawSubmenuArrow(hDC, rc.right - 10, (rc.top + rc.bottom) / 2 - 3, fGray ? AfxSysColorRef(COLOR_GRAYTEXT) : crText);
          }
        SelectObject(hDC, hOld);
        }
      EndPaint(hWnd, &ps);
      return 0;
      }
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }

static void RegisterMenuClass()
  {
  if (AfxFindWndClass("#32768")) return;
  WNDCLASS wc;
  memset(&wc, 0, sizeof(wc));
  wc.style = CS_SAVEBITS | CS_DBLCLKS;
  wc.lpfnWndProc = AfxPopupMenuWndProc;
  wc.lpszClassName = "#32768";
  RegisterClass(&wc);
  }

static void SendMenuSelect(MenuTracker &t, HMENU hMenu, int iItem)
  {
  if (!t.fNotify || !AfxIsLiveWindow(t.hOwner)) return;
  if (!IsMenu(hMenu) || iItem < 0 || iItem >= (int)hMenu->Items.size())
    {
    SendMessage(t.hOwner, WM_MENUSELECT, MAKEWPARAM(0, 0xFFFF), 0);
    return;
    }
  const AfxMenuItem &item = hMenu->Items[iItem];
  UINT nItemFlags = (item.nFlags & (MF_GRAYED | MF_DISABLED | MF_CHECKED | MF_POPUP | MF_SEPARATOR)) | MF_HILITE;
  UINT nID = (item.nFlags & MF_POPUP) ? (UINT)iItem : (UINT)item.nID;
  SendMessage(t.hOwner, WM_MENUSELECT, MAKEWPARAM(nID, nItemFlags), (LPARAM)hMenu);
  }

static void InvalidateLevel(MenuLevel &lvl)
  {
  if (AfxIsLiveWindow(lvl.hWnd)) InvalidateRect(lvl.hWnd, NULL, TRUE);
  }

static void CloseLevelsFrom(MenuTracker &t, size_t iLevel)
  {
  while (t.Levels.size() > iLevel)
    {
    HWND hWnd = t.Levels.back().hWnd;
    t.Levels.pop_back();
    if (AfxIsLiveWindow(hWnd)) DestroyWindow(hWnd);
    }
  }

// Opens hMenu as a popup at a screen point (submenus: next to rcExclude)
static void OpenPopup(MenuTracker &t, HMENU hMenu, int x, int y, UINT nAlign, const RECT *prcParentItem)
  {
  if (!IsMenu(hMenu)) return;
  RegisterMenuClass();
  if (t.fNotify && AfxIsLiveWindow(t.hOwner))
    {
    // The index of the popup in its parent menu
    int iIndex = 0;
    if (!t.Levels.empty() && t.Levels.back().iSel >= 0) iIndex = t.Levels.back().iSel;
    else if (t.fMenuBar) iIndex = t.iBarItem;
    SendMessage(t.hOwner, WM_INITMENUPOPUP, (WPARAM)hMenu, MAKELPARAM(iIndex, FALSE));
    }
  if (!IsMenu(hMenu)) return;
  MenuLevel lvl;
  lvl.hMenu = hMenu;
  lvl.iSel = -1;
  SIZE sizeClient;
  PopupLayout(hMenu, lvl.Rects, sizeClient);
  RECT rcWindow = { 0, 0, sizeClient.cx, sizeClient.cy };
  AdjustWindowRectEx(&rcWindow, WS_POPUP | WS_DLGFRAME, FALSE, 0);
  int cx = rcWindow.right - rcWindow.left, cy = rcWindow.bottom - rcWindow.top;
  int cxScreen = GetSystemMetrics(SM_CXSCREEN), cyScreen = GetSystemMetrics(SM_CYSCREEN);
  if (nAlign & TPM_CENTERALIGN) x -= cx / 2;
  else if (nAlign & TPM_RIGHTALIGN) x -= cx;
  if (nAlign & TPM_VCENTERALIGN) y -= cy / 2;
  else if (nAlign & TPM_BOTTOMALIGN) y -= cy;
  if (x + cx > cxScreen)
    {
    // Submenus open to the left of their parent instead
    if (prcParentItem) x = prcParentItem->left - cx + 3;
    else x = cxScreen - cx;
    }
  if (y + cy > cyScreen) y = std::max(0, cyScreen - cy);
  if (x < 0) x = 0;
  if (y < 0) y = 0;
  lvl.hWnd = CreateWindowEx(WS_EX_TOOLWINDOW, "#32768", "", WS_POPUP | WS_DLGFRAME, x, y, cx, cy, t.hOwner, NULL, NULL, NULL);
  if (!lvl.hWnd) return;
  t.Levels.push_back(lvl);
  ShowWindow(lvl.hWnd, SW_SHOWNA);
  }

static RECT ItemScreenRect(const MenuLevel &lvl, int i)
  {
  RECT rc = lvl.Rects[i];
  OffsetRect(&rc, lvl.hWnd->rcClient.left, lvl.hWnd->rcClient.top);
  return rc;
  }

static void OpenBarItem(MenuTracker &t, int iItem)
  {
  std::vector<RECT> rects;
  MenuBarLayout(t.hOwner, rects);
  CloseLevelsFrom(t, 0);
  t.iBarItem = iItem;
  g_hTrackBarWnd = t.hOwner;
  g_iTrackBarItem = iItem;
  t.hOwner->fNcPaint = TRUE;
  AfxScreenChanged();
  if (iItem < 0 || iItem >= (int)rects.size()) return;
  SendMenuSelect(t, t.hBar, iItem);
  const AfxMenuItem &item = t.hBar->Items[iItem];
  if ((item.nFlags & MF_POPUP) && !(item.nFlags & (MF_GRAYED | MF_DISABLED)))
    OpenPopup(t, (HMENU)item.nID, rects[iItem].left, rects[iItem].bottom + 1, 0, NULL);
  }

static void SelectItem(MenuTracker &t, size_t iLevel, int iItem, BOOL fOpenSub)
  {
  if (iLevel >= t.Levels.size()) return;
  MenuLevel &lvl = t.Levels[iLevel];
  if (lvl.iSel != iItem)
    {
    CloseLevelsFrom(t, iLevel + 1);
    MenuLevel &lvl2 = t.Levels[iLevel];
    lvl2.iSel = iItem;
    InvalidateLevel(lvl2);
    SendMenuSelect(t, lvl2.hMenu, iItem);
    }
  if (iLevel >= t.Levels.size()) return;
  MenuLevel &lvl3 = t.Levels[iLevel];
  if (fOpenSub && iItem >= 0 && iItem < (int)lvl3.hMenu->Items.size() && t.Levels.size() == iLevel + 1)
    {
    const AfxMenuItem &item = lvl3.hMenu->Items[iItem];
    if ((item.nFlags & MF_POPUP) && !(item.nFlags & (MF_GRAYED | MF_DISABLED)))
      {
      RECT rc = ItemScreenRect(lvl3, iItem);
      RECT rcParent = lvl3.hWnd->rcWindow;
      OpenPopup(t, (HMENU)item.nID, rcParent.right - 3, rc.top - 3, 0, &rcParent);
      }
    }
  }

// Which level and item a screen point is on (topmost popup first)
static BOOL HitTest(MenuTracker &t, POINT pt, size_t &iLevel, int &iItem)
  {
  for (size_t l = t.Levels.size(); l-- > 0;)
    {
    MenuLevel &lvl = t.Levels[l];
    if (!AfxIsLiveWindow(lvl.hWnd) || !PtInRect(&lvl.hWnd->rcWindow, pt)) continue;
    iLevel = l;
    iItem = -1;
    for (size_t i = 0; i < lvl.Rects.size(); i++)
      {
      RECT rc = ItemScreenRect(lvl, (int)i);
      if (PtInRect(&rc, pt) && !(lvl.hMenu->Items[i].nFlags & MF_SEPARATOR)) { iItem = (int)i; break; }
      }
    return TRUE;
    }
  return FALSE;
  }

static void ExecuteItem(MenuTracker &t, size_t iLevel, int iItem)
  {
  if (iLevel >= t.Levels.size()) return;
  MenuLevel &lvl = t.Levels[iLevel];
  if (iItem < 0 || iItem >= (int)lvl.hMenu->Items.size()) return;
  const AfxMenuItem &item = lvl.hMenu->Items[iItem];
  if (item.nFlags & (MF_GRAYED | MF_DISABLED | MF_SEPARATOR)) return;
  if (item.nFlags & MF_POPUP)
    {
    SelectItem(t, iLevel, iItem, TRUE);
    if (t.Levels.size() > iLevel + 1) SelectItem(t, iLevel + 1, 0, FALSE);
    return;
    }
  t.nResult = (UINT)item.nID;
  t.fDone = TRUE;
  }

// The next selectable item (no separators), with wrap-around
static int NextItem(HMENU hMenu, int iFrom, int iDir)
  {
  int n = (int)hMenu->Items.size();
  if (!n) return -1;
  int i = iFrom;
  for (int k = 0; k < n; k++)
    {
    i = (i < 0) ? (iDir > 0 ? 0 : n - 1) : (i + iDir + n) % n;
    if (!(hMenu->Items[i].nFlags & MF_SEPARATOR)) return i;
    }
  return -1;
  }

static BOOL MenuFilter(MSG &msg, void *pData)
  {
  MenuTracker &t = *(MenuTracker*)pData;
  if (!AfxIsLiveWindow(t.hOwner) || t.Levels.empty()) { t.fDone = TRUE; return FALSE; }
  switch (msg.message)
    {
    case WM_MOUSEMOVE: case WM_NCMOUSEMOVE:
      {
      size_t iLevel; int iItem;
      if (HitTest(t, msg.pt, iLevel, iItem)) SelectItem(t, iLevel, iItem, TRUE);
      else if (t.fMenuBar)
        {
        int iBar = AfxMenuBarItemFromPoint(t.hOwner, msg.pt);
        if (iBar >= 0 && iBar != t.iBarItem) OpenBarItem(t, iBar);
        else if (!t.Levels.empty() && t.Levels.size() == 1) SelectItem(t, 0, -1, FALSE);
        }
      else if (t.Levels.size() == 1) SelectItem(t, 0, -1, FALSE);
      return TRUE;
      }
    case WM_LBUTTONDOWN: case WM_RBUTTONDOWN: case WM_NCLBUTTONDOWN: case WM_NCRBUTTONDOWN:
    case WM_LBUTTONDBLCLK: case WM_NCLBUTTONDBLCLK:
      {
      size_t iLevel; int iItem;
      if (HitTest(t, msg.pt, iLevel, iItem)) return TRUE;
      if (t.fMenuBar)
        {
        int iBar = AfxMenuBarItemFromPoint(t.hOwner, msg.pt);
        if (iBar >= 0)
          {
          // A click on the open item closes the menu
          if (iBar == t.iBarItem && t.fButtonUpSeen) { t.fDone = TRUE; t.nResult = 0; }
          else { OpenBarItem(t, iBar); t.fButtonUpSeen = FALSE; }
          return TRUE;
          }
        }
      // A click elsewhere cancels the menu
      t.fDone = TRUE;
      t.nResult = 0;
      return TRUE;
      }
    case WM_LBUTTONUP: case WM_RBUTTONUP: case WM_NCLBUTTONUP: case WM_NCRBUTTONUP:
      {
      BOOL fRight = msg.message == WM_RBUTTONUP || msg.message == WM_NCRBUTTONUP;
      size_t iLevel; int iItem;
      if (HitTest(t, msg.pt, iLevel, iItem))
        {
        if (iItem >= 0 && (!fRight || (t.nFlags & TPM_RIGHTBUTTON) || !t.fMenuBar))
          {
          const AfxMenuItem &item = t.Levels[iLevel].hMenu->Items[iItem];
          if (!(item.nFlags & MF_POPUP)) ExecuteItem(t, iLevel, iItem);
          }
        }
      t.fButtonUpSeen = TRUE;
      return TRUE;
      }
    case WM_KEYDOWN: case WM_SYSKEYDOWN:
      {
      MenuLevel &lvl = t.Levels.back();
      size_t iLevel = t.Levels.size() - 1;
      switch (msg.wParam)
        {
        case VK_UP: case VK_DOWN:
          SelectItem(t, iLevel, NextItem(lvl.hMenu, lvl.iSel, msg.wParam == VK_DOWN ? 1 : -1), FALSE);
          break;
        case VK_RIGHT:
          if (lvl.iSel >= 0 && (lvl.hMenu->Items[lvl.iSel].nFlags & MF_POPUP)) ExecuteItem(t, iLevel, lvl.iSel);
          else if (t.fMenuBar && IsMenu(t.hBar))
            {
            OpenBarItem(t, NextItem(t.hBar, t.iBarItem, 1));
            if (!t.Levels.empty()) SelectItem(t, 0, NextItem(t.Levels[0].hMenu, -1, 1), FALSE);
            }
          break;
        case VK_LEFT:
          if (t.Levels.size() > 1) CloseLevelsFrom(t, t.Levels.size() - 1);
          else if (t.fMenuBar && IsMenu(t.hBar))
            {
            OpenBarItem(t, NextItem(t.hBar, t.iBarItem, -1));
            if (!t.Levels.empty()) SelectItem(t, 0, NextItem(t.Levels[0].hMenu, -1, 1), FALSE);
            }
          break;
        case VK_RETURN:
          if (lvl.iSel >= 0) ExecuteItem(t, iLevel, lvl.iSel);
          break;
        case VK_ESCAPE:
          if (t.Levels.size() > 1) CloseLevelsFrom(t, t.Levels.size() - 1);
          else { t.fDone = TRUE; t.nResult = 0; }
          break;
        case VK_MENU: case VK_F10:
          t.fDone = TRUE;
          t.nResult = 0;
          break;
        }
      return TRUE;
      }
    case WM_KEYUP: case WM_SYSKEYUP:
      return TRUE;
    case WM_CHAR: case WM_SYSCHAR:
      {
      // A mnemonic of the open popup
      MenuLevel &lvl = t.Levels.back();
      char ch = (char)msg.wParam;
      if (ch >= 'A' && ch <= 'Z') ch += 32;
      for (size_t i = 0; i < lvl.hMenu->Items.size(); i++)
        if (AfxGetMnemonic(lvl.hMenu->Items[i].strText.c_str()) == ch)
          {
          SelectItem(t, t.Levels.size() - 1, (int)i, FALSE);
          ExecuteItem(t, t.Levels.size() - 1, (int)i);
          break;
          }
      return TRUE;
      }
    case WM_CANCELMODE:
      t.fDone = TRUE;
      t.nResult = 0;
      return TRUE;
    }
  if (msg.message >= WM_MOUSEFIRST && msg.message <= WM_MOUSELAST) return TRUE;
  return FALSE;
  }

static UINT TrackMenu(HMENU hMenu, UINT nFlags, int x, int y, HWND hWndOwner, BOOL fMenuBar, int iBarItem, BOOL fKeyboard)
  {
  if (!IsMenu(hMenu) || !AfxIsLiveWindow(hWndOwner) || g_pTracker) return 0;
  hWndOwner = fMenuBar ? hWndOwner : AfxTopLevel(hWndOwner);
  MenuTracker t;
  t.hOwner = hWndOwner;
  t.nFlags = nFlags;
  t.fMenuBar = fMenuBar;
  t.hBar = fMenuBar ? hMenu : NULL;
  t.iBarItem = -1;
  t.fDone = FALSE;
  t.nResult = 0;
  t.fNotify = !(nFlags & TPM_NONOTIFY);
  t.fButtonUpSeen = fKeyboard;
  g_pTracker = &t;
  if (t.fNotify)
    {
    SendMessage(hWndOwner, WM_ENTERMENULOOP, !fMenuBar, 0);
    SendMessage(hWndOwner, WM_INITMENU, (WPARAM)hMenu, 0);
    }
  if (fMenuBar) OpenBarItem(t, iBarItem);
  else OpenPopup(t, hMenu, x, y, nFlags, NULL);
  if (fKeyboard && !t.Levels.empty()) SelectItem(t, 0, NextItem(t.Levels[0].hMenu, -1, 1), FALSE);
  if (!t.Levels.empty())
    {
    HWND hCapture = t.Levels[0].hWnd;
    SetCapture(hCapture);
    AfxTrackLoop(MenuFilter, &t, &t.fDone);
    if (GetCapture() == hCapture) ReleaseCapture();
    }
  CloseLevelsFrom(t, 0);
  g_pTracker = NULL;
  if (AfxIsLiveWindow(g_hTrackBarWnd)) g_hTrackBarWnd->fNcPaint = TRUE;
  g_hTrackBarWnd = NULL;
  g_iTrackBarItem = -1;
  AfxScreenChanged();
  if (t.fNotify && AfxIsLiveWindow(hWndOwner))
    {
    SendMessage(hWndOwner, WM_MENUSELECT, MAKEWPARAM(0, 0xFFFF), 0);
    SendMessage(hWndOwner, WM_EXITMENULOOP, !fMenuBar, 0);
    }
  return t.nResult;
  }

UINT AfxTrackMenu(HMENU hMenu, UINT nFlags, int x, int y, HWND hWndOwner, BOOL fMenuBar)
  {
  int iBarItem = 0;
  if (fMenuBar)
    {
    POINT pt = { x, y };
    iBarItem = std::max(0, AfxMenuBarItemFromPoint(hWndOwner, pt));
    }
  return TrackMenu(hMenu, nFlags, x, y, hWndOwner, fMenuBar, iBarItem, FALSE);
  }

void AfxMenuBarTrack(HWND hWnd, int iItem, BOOL fKeyboard)
  {
  if (!AfxIsLiveWindow(hWnd) || !IsMenu(hWnd->hMenu)) return;
  UINT nID = TrackMenu(hWnd->hMenu, 0, 0, 0, hWnd, TRUE, iItem, fKeyboard);
  if (nID && AfxIsLiveWindow(hWnd)) PostMessage(hWnd, WM_COMMAND, nID, 0);
  }

BOOL TrackPopupMenu(HMENU hMenu, UINT uFlags, int x, int y, int, HWND hWnd, const RECT*)
  {
  if (!IsMenu(hMenu) || !AfxIsLiveWindow(hWnd)) return FALSE;
  UINT nID = AfxTrackMenu(hMenu, uFlags, x, y, hWnd, FALSE);
  if (uFlags & TPM_RETURNCMD) return (BOOL)nID;
  if (nID && AfxIsLiveWindow(hWnd)) PostMessage(hWnd, WM_COMMAND, nID, 0);
  return TRUE;
  }

//==================================================================================
// CMenu
//==================================================================================

namespace
  {
  std::map<HMENU, CMenu*> &PermMenuMap() { static std::map<HMENU, CMenu*> m; return m; }
  std::map<HMENU, CMenu*> &TempMenuMap() { static std::map<HMENU, CMenu*> m; return m; }
  }

CMenu *PASCAL CMenu::FromHandle(HMENU hMenu)
  {
  if (hMenu == NULL) return NULL;
  auto it = PermMenuMap().find(hMenu);
  if (it != PermMenuMap().end()) return it->second;
  it = TempMenuMap().find(hMenu);
  if (it != TempMenuMap().end()) return it->second;
  CMenu *pMenu = new CMenu;
  pMenu->m_hMenu = hMenu;
  TempMenuMap()[hMenu] = pMenu;
  return pMenu;
  }

void PASCAL CMenu::DeleteTempMap()
  {
  std::map<HMENU, CMenu*> m;
  m.swap(TempMenuMap());
  for (auto &it : m)
    {
    it.second->m_hMenu = NULL;
    delete it.second;
    }
  }

BOOL CMenu::Attach(HMENU hMenu)
  {
  if (hMenu == NULL) return FALSE;
  m_hMenu = hMenu;
  PermMenuMap()[hMenu] = this;
  return TRUE;
  }

HMENU CMenu::Detach()
  {
  HMENU hMenu = m_hMenu;
  if (hMenu != NULL)
    {
    auto it = PermMenuMap().find(hMenu);
    if (it != PermMenuMap().end() && it->second == this) PermMenuMap().erase(it);
    }
  m_hMenu = NULL;
  return hMenu;
  }

BOOL CMenu::LoadMenu(LPCTSTR lpszResourceName)
  {
  HINSTANCE hInst = AfxFindResourceHandle(lpszResourceName, RT_MENU);
  return Attach(::LoadMenu(hInst, lpszResourceName));
  }

BOOL CMenu::DestroyMenu()
  {
  if (m_hMenu == NULL) return FALSE;
  return ::DestroyMenu(Detach());
  }

BOOL CMenu::TrackPopupMenu(UINT nFlags, int x, int y, CWnd *pWnd, LPCRECT lpRect)
  {
  return ::TrackPopupMenu(m_hMenu, nFlags, x, y, 0, pWnd->GetSafeHwnd(), lpRect);
  }

int CMenu::GetMenuString(UINT nIDItem, CString &rString, UINT nFlags) const
  {
  // offer no buffer first
  int nStringLen = ::GetMenuString(m_hMenu, nIDItem, NULL, 0, nFlags);
  // use exact buffer length
  if (nStringLen > 0)
    {
    LPTSTR pstrString = rString.GetBufferSetLength(nStringLen + 1);
    ::GetMenuString(m_hMenu, nIDItem, pstrString, nStringLen + 1, nFlags);
    rString.ReleaseBuffer();
    }
  else rString.Empty();
  return nStringLen;
  }

void CMenu::DrawItem(LPDRAWITEMSTRUCT)
  {
  // Port: owner-drawn menus are not used
  }

void CMenu::MeasureItem(LPMEASUREITEMSTRUCT)
  {
  }

CMenu::~CMenu()
  {
  // A temporary or permanent object that still holds a menu
  if (m_hMenu)
    {
    auto it = TempMenuMap().find(m_hMenu);
    if (it != TempMenuMap().end() && it->second == this) { TempMenuMap().erase(it); return; }
    }
  DestroyMenu();
  }
