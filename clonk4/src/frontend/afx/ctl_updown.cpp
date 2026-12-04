/* Port: mini MFC for the Clonk 4 frontend: the up-down control (msctls_updown32) */

/* Port: comctl32 4.71's up-down control as the frontend's spin buttons use
   it (UDS_SETBUDDYINT|UDS_ALIGNRIGHT|UDS_AUTOBUDDY|UDS_ARROWKEYS, some with
   UDS_NOTHOUSANDS): the buddy is the previous sibling, the control sits at
   its right edge, clicks and the buddy's arrow keys change the position
   after UDN_DELTAPOS, the buddy shows the number, and the parent gets
   WM_VSCROLL/WM_HSCROLL with SB_THUMBPOSITION. Holding a button repeats
   with the acceleration table. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxgdi_impl.h"

#include <algorithm>
#include <map>
#include <string>

namespace
{

const UINT_PTR TimerRepeat = 1;
const int BuddyBorder = 2; // the control overlaps the buddy's edge

struct UpDownData
  {
  int iLower, iUpper, iPos, iBase;
  HWND hBuddy;
  std::vector<UDACCEL> Accel;
  int iPressed;        // 0 none, 1 up/right, -1 down/left
  BOOL fHot;           // the pressed button is under the cursor
  DWORD dwPressTime;
  BOOL fBuddyKeys;     // the buddy is subclassed for the arrow keys
  UpDownData() : iLower(100), iUpper(0), iPos(0), iBase(10), hBuddy(NULL), iPressed(0), fHot(FALSE),
                 dwPressTime(0), fBuddyKeys(FALSE)
    {
    UDACCEL Default[3] = { { 0, 1 }, { 2, 5 }, { 5, 20 } };
    Accel.assign(Default, Default + 3);
    }
  };

UpDownData *GetData(HWND hWnd)
  {
  UpDownData *pData = (UpDownData*)AfxGetCtrlData(hWnd);
  if (!pData) { pData = new UpDownData; AfxSetCtrlData(hWnd, pData); }
  return pData;
  }

// The buddies' original window procedures (UDS_ARROWKEYS)
struct BuddyHook { WNDPROC pfnOld; HWND hUpDown; };
std::map<HWND, BuddyHook> &BuddyHooks() { static auto *pMap = new std::map<HWND, BuddyHook>; return *pMap; }

BOOL IsHorz(HWND hWnd) { return (GetWindowLong(hWnd, GWL_STYLE) & UDS_HORZ) != 0; }

int Clamp(UpDownData *pData, int iPos)
  {
  int iMin = std::min(pData->iLower, pData->iUpper), iMax = std::max(pData->iLower, pData->iUpper);
  return std::max(iMin, std::min(iPos, iMax));
  }

std::string FormatPos(HWND hWnd, UpDownData *pData, int iPos)
  {
  char szBuf[40];
  if (pData->iBase == 16) { sprintf(szBuf, "0x%04X", iPos & 0xffff); return szBuf; }
  sprintf(szBuf, "%d", iPos);
  std::string str = szBuf;
  if (!(GetWindowLong(hWnd, GWL_STYLE) & UDS_NOTHOUSANDS))
    {
    // Thousands separators (US locale)
    size_t iStart = (str[0] == '-') ? 1 : 0;
    for (int i = (int)str.size() - 3; i > (int)iStart; i -= 3) str.insert(i, ",");
    }
  return str;
  }

void UpdateBuddy(HWND hWnd, UpDownData *pData)
  {
  if (!pData->hBuddy || !(GetWindowLong(hWnd, GWL_STYLE) & UDS_SETBUDDYINT)) return;
  SetWindowText(pData->hBuddy, FormatPos(hWnd, pData, pData->iPos).c_str());
  }

// The position from the buddy's text; FALSE if it is not a number
BOOL ReadBuddy(HWND hWnd, UpDownData *pData, int &rPos)
  {
  if (!pData->hBuddy || !(GetWindowLong(hWnd, GWL_STYLE) & UDS_SETBUDDYINT)) { rPos = pData->iPos; return TRUE; }
  char szBuf[64];
  GetWindowText(pData->hBuddy, szBuf, sizeof(szBuf));
  std::string str;
  for (char *p = szBuf; *p; p++) if (*p != ',' && *p != ' ') str += *p;
  if (str.empty()) return FALSE;
  char *pEnd;
  long l = (pData->iBase == 16) ? strtol(str.c_str(), &pEnd, 16) : strtol(str.c_str(), &pEnd, 10);
  if (*pEnd) return FALSE;
  rPos = (int)l;
  return TRUE;
  }

void SendScroll(HWND hWnd, UpDownData *pData, int iCode)
  {
  SendMessage(GetParent(hWnd), IsHorz(hWnd) ? WM_HSCROLL : WM_VSCROLL, MAKEWPARAM(iCode, (WORD)pData->iPos), (LPARAM)hWnd);
  }

// One step up (iDir 1) or down (-1), with the acceleration for the held time
void Step(HWND hWnd, UpDownData *pData, int iDir)
  {
  int iPos;
  if (ReadBuddy(hWnd, pData, iPos)) pData->iPos = iPos;
  // Acceleration
  int iInc = 1;
  if (pData->iPressed && !pData->Accel.empty())
    {
    DWORD dwSecs = (GetTickCount() - pData->dwPressTime) / 1000;
    for (const UDACCEL &a : pData->Accel) if (dwSecs >= a.nSec) iInc = a.nInc;
    }
  // Towards the upper limit is "up"
  int iDelta = iDir * iInc;
  if (pData->iLower > pData->iUpper) iDelta = -iDelta;
  NMUPDOWN nm;
  nm.iPos = pData->iPos;
  nm.iDelta = iDelta;
  if (AfxSendNotify(hWnd, UDN_DELTAPOS, &nm.hdr)) return;
  int iNew = pData->iPos + nm.iDelta;
  int iMin = std::min(pData->iLower, pData->iUpper), iMax = std::max(pData->iLower, pData->iUpper);
  if (iNew > iMax) iNew = (GetWindowLong(hWnd, GWL_STYLE) & UDS_WRAP) ? iMin : iMax;
  else if (iNew < iMin) iNew = (GetWindowLong(hWnd, GWL_STYLE) & UDS_WRAP) ? iMax : iMin;
  if (iNew == pData->iPos && !(GetWindowLong(hWnd, GWL_STYLE) & UDS_SETBUDDYINT)) return;
  pData->iPos = iNew;
  UpdateBuddy(hWnd, pData);
  SendScroll(hWnd, pData, SB_THUMBPOSITION);
  }

LRESULT CALLBACK BuddyProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  auto &Hooks = BuddyHooks();
  auto it = Hooks.find(hWnd);
  if (it == Hooks.end()) return DefWindowProc(hWnd, nMsg, wParam, lParam);
  BuddyHook Hook = it->second;
  if (nMsg == WM_KEYDOWN && (wParam == VK_UP || wParam == VK_DOWN) && IsWindow(Hook.hUpDown))
    {
    Step(Hook.hUpDown, GetData(Hook.hUpDown), wParam == VK_UP ? 1 : -1);
    SendScroll(Hook.hUpDown, GetData(Hook.hUpDown), SB_ENDSCROLL);
    return 0;
    }
  if (nMsg == WM_GETDLGCODE)
    return CallWindowProc(Hook.pfnOld, hWnd, nMsg, wParam, lParam) | DLGC_WANTARROWS;
  if (nMsg == WM_NCDESTROY) Hooks.erase(hWnd);
  return CallWindowProc(Hook.pfnOld, hWnd, nMsg, wParam, lParam);
  }

void UnhookBuddy(UpDownData *pData)
  {
  if (!pData->hBuddy || !pData->fBuddyKeys) return;
  auto &Hooks = BuddyHooks();
  auto it = Hooks.find(pData->hBuddy);
  // Only unhook when our procedure is still the buddy's current one
  if (it != Hooks.end() && (WNDPROC)GetWindowLongPtr(pData->hBuddy, GWL_WNDPROC) == BuddyProc)
    {
    SetWindowLongPtr(pData->hBuddy, GWL_WNDPROC, (LONG_PTR)it->second.pfnOld);
    Hooks.erase(it);
    }
  else if (it != Hooks.end()) it->second.hUpDown = NULL;
  pData->fBuddyKeys = FALSE;
  }

HWND SetBuddy(HWND hWnd, UpDownData *pData, HWND hBuddy)
  {
  HWND hOld = pData->hBuddy;
  UnhookBuddy(pData);
  pData->hBuddy = hBuddy;
  if (!hBuddy) return hOld;
  DWORD dwStyle = GetWindowLong(hWnd, GWL_STYLE);
  // Sit at the buddy's edge; the buddy gets narrower
  if (dwStyle & (UDS_ALIGNRIGHT | UDS_ALIGNLEFT))
    {
    RECT rcBuddy, rcSelf;
    GetWindowRect(hBuddy, &rcBuddy);
    GetWindowRect(hWnd, &rcSelf);
    HWND hParent = GetParent(hWnd);
    MapWindowPoints(NULL, hParent, (LPPOINT)&rcBuddy, 2);
    int w = rcSelf.right - rcSelf.left, h = rcBuddy.bottom - rcBuddy.top;
    int x;
    if (dwStyle & UDS_ALIGNRIGHT)
      {
      rcBuddy.right -= w - BuddyBorder;
      x = rcBuddy.right - BuddyBorder;
      }
    else
      {
      x = rcBuddy.left;
      rcBuddy.left += w - BuddyBorder;
      }
    SetWindowPos(hBuddy, NULL, rcBuddy.left, rcBuddy.top, rcBuddy.right - rcBuddy.left, h, SWP_NOZORDER | SWP_NOACTIVATE);
    SetWindowPos(hWnd, NULL, x, rcBuddy.top, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
    }
  // The buddy's arrow keys
  if (dwStyle & UDS_ARROWKEYS)
    {
    BuddyHook Hook;
    Hook.pfnOld = (WNDPROC)GetWindowLongPtr(hBuddy, GWL_WNDPROC);
    Hook.hUpDown = hWnd;
    if (Hook.pfnOld != BuddyProc)
      {
      BuddyHooks()[hBuddy] = Hook;
      SetWindowLongPtr(hBuddy, GWL_WNDPROC, (LONG_PTR)BuddyProc);
      }
    else BuddyHooks()[hBuddy].hUpDown = hWnd;
    pData->fBuddyKeys = TRUE;
    }
  return hOld;
  }

// The two buttons' rects (client coordinates): [0] up/right, [1] down/left
void ButtonRects(HWND hWnd, RECT Rects[2])
  {
  RECT rc;
  GetClientRect(hWnd, &rc);
  if (IsHorz(hWnd))
    {
    int iMid = rc.right / 2;
    Rects[1] = AfxRect(0, 0, iMid, rc.bottom);
    Rects[0] = AfxRect(iMid, 0, rc.right, rc.bottom);
    }
  else
    {
    int iMid = rc.bottom / 2;
    Rects[0] = AfxRect(0, 0, rc.right, iMid);
    Rects[1] = AfxRect(0, iMid, rc.right, rc.bottom);
    }
  }

void Paint(HWND hWnd, HDC hDC, UpDownData *pData)
  {
  RECT Rects[2];
  ButtonRects(hWnd, Rects);
  BOOL fEnabled = IsWindowEnabled(hWnd);
  for (int i = 0; i < 2; i++)
    {
    int iDir = (i == 0) ? 1 : -1;
    UINT nState = IsHorz(hWnd) ? (i == 0 ? DFCS_SCROLLRIGHT : DFCS_SCROLLLEFT) : (i == 0 ? DFCS_SCROLLUP : DFCS_SCROLLDOWN);
    if (pData->iPressed == iDir && pData->fHot) nState |= DFCS_PUSHED;
    // Win95 greys the arrows only when the control is disabled
    if (!fEnabled) nState |= DFCS_INACTIVE;
    DrawFrameControl(hDC, &Rects[i], DFC_SCROLL, nState);
    }
  }

int ButtonAt(HWND hWnd, POINT pt)
  {
  RECT Rects[2];
  ButtonRects(hWnd, Rects);
  if (PtInRect(&Rects[0], pt)) return 1;
  if (PtInRect(&Rects[1], pt)) return -1;
  return 0;
  }

} // namespace

LRESULT CALLBACK AfxUpDownProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  UpDownData *pData = GetData(hWnd);
  switch (nMsg)
    {
    case WM_NCCREATE:
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_CREATE:
      // UDS_AUTOBUDDY: the previous window in the z-order (the control created before)
      if (GetWindowLong(hWnd, GWL_STYLE) & UDS_AUTOBUDDY)
        if (HWND hParent = hWnd->pParent)
          {
          auto &Sibs = hParent->Children;
          auto it = std::find(Sibs.begin(), Sibs.end(), hWnd);
          if (it != Sibs.end()) { if (it != Sibs.begin()) SetBuddy(hWnd, pData, *(it - 1)); }
          // Not linked yet: the last control created
          else if (!Sibs.empty()) SetBuddy(hWnd, pData, Sibs.back());
          }
      return 0;
    case WM_NCDESTROY:
      UnhookBuddy(pData);
      delete pData;
      AfxSetCtrlData(hWnd, NULL);
      return DefWindowProc(hWnd, nMsg, wParam, lParam);
    case WM_ERASEBKGND:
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
    case WM_ENABLE:
      InvalidateRect(hWnd, NULL, FALSE);
      return 0;
    case WM_LBUTTONDOWN:
    case WM_LBUTTONDBLCLK:
      {
      POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
      int iDir = ButtonAt(hWnd, pt);
      if (!iDir) return 0;
      // The buddy keeps the focus (a buddy edit gets it)
      if (pData->hBuddy && GetFocus() != pData->hBuddy) SetFocus(pData->hBuddy);
      SetCapture(hWnd);
      pData->iPressed = iDir;
      pData->fHot = TRUE;
      pData->dwPressTime = GetTickCount();
      Step(hWnd, pData, iDir);
      InvalidateRect(hWnd, NULL, FALSE);
      SetTimer(hWnd, TimerRepeat, 400, NULL);
      return 0;
      }
    case WM_MOUSEMOVE:
      if (pData->iPressed)
        {
        POINT pt = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
        BOOL fHot = ButtonAt(hWnd, pt) == pData->iPressed;
        if (fHot != pData->fHot) { pData->fHot = fHot; InvalidateRect(hWnd, NULL, FALSE); }
        }
      return 0;
    case WM_TIMER:
      if (wParam == TimerRepeat && pData->iPressed)
        {
        SetTimer(hWnd, TimerRepeat, 100, NULL);
        if (pData->fHot) Step(hWnd, pData, pData->iPressed);
        }
      return 0;
    case WM_LBUTTONUP:
    case WM_CAPTURECHANGED:
      if (pData->iPressed)
        {
        pData->iPressed = 0;
        KillTimer(hWnd, TimerRepeat);
        if (nMsg == WM_LBUTTONUP && GetCapture() == hWnd) ReleaseCapture();
        InvalidateRect(hWnd, NULL, FALSE);
        SendScroll(hWnd, pData, SB_ENDSCROLL);
        }
      return 0;
    case WM_KEYDOWN:
      if ((GetWindowLong(hWnd, GWL_STYLE) & UDS_ARROWKEYS) && (wParam == VK_UP || wParam == VK_DOWN || wParam == VK_LEFT || wParam == VK_RIGHT))
        {
        Step(hWnd, pData, (wParam == VK_UP || wParam == VK_RIGHT) ? 1 : -1);
        SendScroll(hWnd, pData, SB_ENDSCROLL);
        return 0;
        }
      break;
    case UDM_SETRANGE:
      pData->iUpper = (short)LOWORD(lParam);
      pData->iLower = (short)HIWORD(lParam);
      pData->iPos = Clamp(pData, pData->iPos);
      InvalidateRect(hWnd, NULL, FALSE);
      return 0;
    case UDM_GETRANGE:
      return MAKELONG(pData->iUpper, pData->iLower);
    case UDM_SETPOS:
      {
      int iOld = pData->iPos;
      int iPos;
      if (ReadBuddy(hWnd, pData, iPos)) iOld = iPos;
      pData->iPos = Clamp(pData, (short)LOWORD(lParam));
      UpdateBuddy(hWnd, pData);
      InvalidateRect(hWnd, NULL, FALSE);
      return (short)iOld;
      }
    case UDM_GETPOS:
      {
      int iPos;
      if (!ReadBuddy(hWnd, pData, iPos)) return MAKELONG(pData->iPos, 1);
      pData->iPos = Clamp(pData, iPos);
      return MAKELONG(pData->iPos, iPos != pData->iPos ? 1 : 0);
      }
    case UDM_SETBUDDY:
      return (LRESULT)SetBuddy(hWnd, pData, (HWND)wParam);
    case UDM_GETBUDDY:
      return (LRESULT)pData->hBuddy;
    case UDM_SETACCEL:
      {
      if (!lParam || !wParam) return FALSE;
      const UDACCEL *pAccel = (const UDACCEL*)lParam;
      pData->Accel.assign(pAccel, pAccel + wParam);
      return TRUE;
      }
    case UDM_GETACCEL:
      {
      UINT n = (UINT)std::min<size_t>(wParam, pData->Accel.size());
      if (lParam) for (UINT i = 0; i < n; i++) ((UDACCEL*)lParam)[i] = pData->Accel[i];
      return pData->Accel.size();
      }
    case UDM_SETBASE:
      {
      int iOld = pData->iBase;
      if (wParam != 10 && wParam != 16) return 0;
      pData->iBase = (int)wParam;
      UpdateBuddy(hWnd, pData);
      return iOld;
      }
    case UDM_GETBASE:
      return pData->iBase;
    }
  return DefWindowProc(hWnd, nMsg, wParam, lParam);
  }
