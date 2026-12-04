/* Port: mini MFC for the Clonk 4 frontend: the hot key control (msctls_hotkey32) */

/* Port: comctl32 4.71's hot key control, used by the keyboard options page
   for the ten Clonk keys: it shows the key ("Num 4", "Ctrl + A", "None"),
   takes the next key pressed, applies HKM_SETRULES and sends EN_CHANGE.
   Return, Tab, Space, Delete, Escape and Backspace are left to the dialog
   (as comctl32 does). The key names come from GetKeyNameText (package A). */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <string>

namespace
{

struct HotKeyData
  {
  WORD wVK;        // the key
  WORD wMods;      // HOTKEYF_*
  WORD wCurMods;   // modifiers held while no key is set yet
  WORD wInvalid;   // HKCOMB_* (HKM_SETRULES)
  WORD wReplace;   // modifiers used instead of an invalid combination
  HFONT hFont;
  BOOL fFocus;
  HotKeyData() : wVK(0), wMods(0), wCurMods(0), wInvalid(0), wReplace(0), hFont(NULL), fFocus(FALSE) {}
  };

HotKeyData *GetData(HWND hWnd)
  {
  HotKeyData *pData = (HotKeyData*)AfxGetCtrlData(hWnd);
  if (!pData) { pData = new HotKeyData; AfxSetCtrlData(hWnd, pData); }
  return pData;
  }

// The extended keys (HOTKEYF_EXT; bit 24 of a key message's lParam)
BOOL IsExtendedKey(WORD wVK)
  {
  switch (wVK)
    {
    case VK_PRIOR: case VK_NEXT: case VK_END: case VK_HOME: case VK_LEFT: case VK_UP: case VK_RIGHT:
    case VK_DOWN: case VK_INSERT: case VK_DELETE: case VK_DIVIDE: case VK_LWIN: case VK_RWIN: case VK_APPS:
      return TRUE;
    }
  return FALSE;
  }

WORD CurrentMods()
  {
  WORD wMods = 0;
  if (GetKeyState(VK_SHIFT) < 0) wMods |= HOTKEYF_SHIFT;
  if (GetKeyState(VK_CONTROL) < 0) wMods |= HOTKEYF_CONTROL;
  if (GetKeyState(VK_MENU) < 0) wMods |= HOTKEYF_ALT;
  return wMods;
  }

WORD Combination(WORD wMods)
  {
  switch (wMods & (HOTKEYF_SHIFT | HOTKEYF_CONTROL | HOTKEYF_ALT))
    {
    case 0: return HKCOMB_NONE;
    case HOTKEYF_SHIFT: return HKCOMB_S;
    case HOTKEYF_CONTROL: return HKCOMB_C;
    case HOTKEYF_ALT: return HKCOMB_A;
    case HOTKEYF_SHIFT | HOTKEYF_CONTROL: return HKCOMB_SC;
    case HOTKEYF_SHIFT | HOTKEYF_ALT: return HKCOMB_SA;
    case HOTKEYF_CONTROL | HOTKEYF_ALT: return HKCOMB_CA;
    }
  return HKCOMB_SCA;
  }

std::string ModText(WORD wMods)
  {
  std::string str;
  if (wMods & HOTKEYF_CONTROL) str += "Ctrl + ";
  if (wMods & HOTKEYF_SHIFT) str += "Shift + ";
  if (wMods & HOTKEYF_ALT) str += "Alt + ";
  return str;
  }

std::string KeyText(HotKeyData *pData)
  {
  if (!pData->wVK) return pData->wCurMods ? ModText(pData->wCurMods) : std::string("None");
  return (LPCTSTR)AfxHotKeyName(pData->wVK, pData->wMods);
  }

void Paint(HWND hWnd, HDC hDC, HotKeyData *pData)
  {
  RECT rc;
  GetClientRect(hWnd, &rc);
  HBRUSH hbr = NULL;
  if (IsWindowEnabled(hWnd)) hbr = AfxGetCtlColorBrush(hWnd, hDC, CTLCOLOR_EDIT);
  if (!hbr || !IsWindowEnabled(hWnd))
    {
    hbr = GetSysColorBrush(IsWindowEnabled(hWnd) ? COLOR_WINDOW : COLOR_BTNFACE);
    SetBkColor(hDC, GetSysColor(IsWindowEnabled(hWnd) ? COLOR_WINDOW : COLOR_BTNFACE));
    SetTextColor(hDC, GetSysColor(IsWindowEnabled(hWnd) ? COLOR_WINDOWTEXT : COLOR_GRAYTEXT));
    }
  FillRect(hDC, &rc, hbr);
  SelectObject(hDC, pData->hFont ? (HGDIOBJ)pData->hFont : GetStockObject(DEFAULT_GUI_FONT));
  SetBkMode(hDC, TRANSPARENT);
  std::string str = KeyText(pData);
  AfxFont *pFont = AfxFontFromHandle(pData->hFont);
  int y = (rc.bottom - pFont->iHeight) / 2;
  if (y < 0) y = 0;
  TextOut(hDC, 1, y, str.c_str(), (int)str.size());
  if (pData->fFocus)
    {
    // The caret after the text
    int x = 1 + AfxFontTextWidth(pFont, str.c_str(), (int)str.size());
    RECT rcCaret = AfxRect(x, y, x + 1, y + pFont->iHeight);
    InvertRect(hDC, &rcCaret);
    }
  }

void Changed(HWND hWnd)
  {
  InvalidateRect(hWnd, NULL, TRUE);
  AfxSendCommand(hWnd, EN_CHANGE);
  }

} // namespace

CString AfxHotKeyName(WORD wVK, WORD wMods)
  {
  char szKey[64] = "";
  UINT nScan = MapVirtualKey(wVK, 0);
  LONG lParam = (LONG)((nScan & 0xff) << 16);
  if ((wMods & HOTKEYF_EXT) || IsExtendedKey(wVK)) lParam |= 1 << 24;
  if (!GetKeyNameText(lParam, szKey, sizeof(szKey)) || !szKey[0])
    sprintf(szKey, "#%d", wVK);
  return CString(ModText(wMods).c_str()) + szKey;
  }

LRESULT CALLBACK AfxHotKeyProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  HotKeyData *pData = GetData(hWnd);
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
      return TRUE; // WM_PAINT fills the background
    case WM_PAINT:
      {
      if (wParam) { Paint(hWnd, (HDC)wParam, pData); return 0; }
      PAINTSTRUCT ps;
      HDC hDC = BeginPaint(hWnd, &ps);
      Paint(hWnd, hDC, pData);
      EndPaint(hWnd, &ps);
      return 0;
      }
    case WM_ENABLE:
      InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case WM_GETDLGCODE:
      return DLGC_WANTCHARS | DLGC_WANTARROWS;
    case WM_SETFOCUS:
    case WM_KILLFOCUS:
      pData->fFocus = nMsg == WM_SETFOCUS;
      pData->wCurMods = 0;
      InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case WM_LBUTTONDOWN:
      SetFocus(hWnd);
      return 0;
    case WM_KEYDOWN:
    case WM_SYSKEYDOWN:
      {
      WORD wVK = (WORD)wParam;
      switch (wVK)
        {
        case VK_RETURN: case VK_TAB: case VK_SPACE: case VK_DELETE: case VK_ESCAPE: case VK_BACK:
          // Not keys for the control
          return DefWindowProc(hWnd, nMsg, wParam, lParam);
        case VK_SHIFT: case VK_CONTROL: case VK_MENU:
          {
          // A modifier alone: shown as "Ctrl + " until a key follows
          WORD wMods = CurrentMods();
          if (pData->wInvalid & Combination(wMods)) wMods = pData->wReplace;
          pData->wCurMods = wMods;
          pData->wVK = 0; pData->wMods = 0;
          Changed(hWnd);
          return 0;
          }
        }
      WORD wMods = CurrentMods();
      if (pData->wInvalid & Combination(wMods)) wMods = pData->wReplace;
      // As comctl32: an extended key (bit 24 of lParam: arrows, Ins, Del,
      // Home, End, Page Up/Down) gets HOTKEYF_EXT, which HKM_GETHOTKEY returns
      // in the high byte. 4.07 bug?: the keyboard page stores the whole word,
      // so the engine (C4Game::KeyDown) no longer matches such a key.
      if (lParam & (1 << 24)) wMods |= HOTKEYF_EXT;
      pData->wVK = wVK;
      pData->wMods = wMods;
      pData->wCurMods = 0;
      Changed(hWnd);
      return 0;
      }
    case WM_KEYUP:
    case WM_SYSKEYUP:
      if (!pData->wVK && pData->wCurMods)
        {
        pData->wCurMods = CurrentMods() & pData->wCurMods;
        InvalidateRect(hWnd, NULL, TRUE);
        }
      return 0;
    case WM_CHAR:
    case WM_SYSCHAR:
      return 0;
    case HKM_SETHOTKEY:
      pData->wVK = LOBYTE(LOWORD(wParam));
      pData->wMods = HIBYTE(LOWORD(wParam));
      pData->wCurMods = 0;
      InvalidateRect(hWnd, NULL, TRUE);
      return 0;
    case HKM_GETHOTKEY:
      return MAKEWORD(pData->wVK, pData->wMods);
    case HKM_SETRULES:
      pData->wInvalid = (WORD)wParam;
      pData->wReplace = LOWORD(lParam);
      return 0;
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }
