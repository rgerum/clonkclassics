/* Port: messages and MFC's message dispatch (package A) */

/* The Win32 message queue with its semantics (AFX.md "Messages"):
   SendMessage calls the window procedure, PostMessage queues, and
   GetMessage/PeekMessage generate WM_TIMER and paint when the queue is
   empty, then present the screen and wait for SDL input. Also the nested
   loops (modal dialogs, menus, drags) and, on top of it, MFC 4.2's
   CCmdTarget/CWnd: the handle maps, AfxWndProc, the message map search
   and dispatch (OnWndMsg, OnCmdMsg), reflection and CWnd::RunModalLoop. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

#include <SDL.h>

#include <algorithm>
#include <deque>
#include <map>

//==================================================================================
// The queue
//==================================================================================

namespace
  {
  std::deque<MSG> &Queue() { static std::deque<MSG> q; return q; }
  MSG g_msgLast;          // the last message GetMessage/PeekMessage returned
  BOOL g_fQuitPosted = FALSE;
  int g_iQuitCode = 0;
  HWND g_hLockout = NULL;

  struct AfxTimer
    {
    HWND hWnd;
    UINT_PTR nID;
    UINT nElapse;
    TIMERPROC pfnProc;
    DWORD dwNext;
    };
  std::vector<AfxTimer> &Timers() { static std::vector<AfxTimer> v; return v; }
  UINT_PTR g_nNextTimerID = 0x7000;
  }

HWND &AfxLockoutNotifyWindow()
  {
  return g_hLockout;
  }

BOOL AfxQueueEmpty()
  {
  return Queue().empty() && !g_fQuitPosted;
  }

void AfxRemoveMessagesFor(HWND hWnd)
  {
  std::deque<MSG> &q = Queue();
  q.erase(std::remove_if(q.begin(), q.end(), [hWnd](const MSG &m) { return m.hwnd == hWnd; }), q.end());
  }

void AfxRemovePendingMouseMove(HWND)
  {
  // Only the last queued input: a move after a click is kept
  std::deque<MSG> &q = Queue();
  if (!q.empty() && AfxIsRawInput(q.back()) && q.back().wParam == WM_MOUSEMOVE && q.back().message == WM_AFX_PORT_FIRST + 1)
    q.pop_back();
  }

void AfxPostRawInput(UINT nKind, WPARAM wParam, LPARAM lParam, POINT pt)
  {
  MSG msg;
  msg.hwnd = NULL;
  msg.message = nKind;
  msg.wParam = wParam;
  msg.lParam = lParam;
  msg.time = GetTickCount();
  msg.pt = pt;
  Queue().push_back(msg);
  }

static void FillMsg(MSG &msg, HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  msg.hwnd = hWnd;
  msg.message = nMsg;
  msg.wParam = wParam;
  msg.lParam = lParam;
  msg.time = GetTickCount();
  GetCursorPos(&msg.pt);
  }

void AfxPostMessage(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  MSG msg;
  FillMsg(msg, hWnd, nMsg, wParam, lParam);
  Queue().push_back(msg);
  }

BOOL PostMessage(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
  {
  if (hWnd && !AfxIsLiveWindow(hWnd)) return FALSE;
  AfxPostMessage(hWnd, Msg, wParam, lParam);
  return TRUE;
  }

void PostQuitMessage(int nExitCode)
  {
  g_fQuitPosted = TRUE;
  g_iQuitCode = nExitCode;
  }

LRESULT SendMessage(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
  {
  if (!AfxIsLiveWindow(hWnd) || !hWnd->pfnWndProc) return 0;
  return hWnd->pfnWndProc(hWnd, Msg, wParam, lParam);
  }

LRESULT CallWindowProc(WNDPROC lpPrevWndFunc, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
  {
  if (!lpPrevWndFunc) return DefWindowProc(hWnd, Msg, wParam, lParam);
  return lpPrevWndFunc(hWnd, Msg, wParam, lParam);
  }

BOOL InSendMessage()
  {
  return FALSE;
  }

DWORD GetMessageTime()
  {
  return g_msgLast.time;
  }

DWORD GetMessagePos()
  {
  return (DWORD)MAKELONG((WORD)(short)g_msgLast.pt.x, (WORD)(short)g_msgLast.pt.y);
  }

static BOOL MatchesFilter(const MSG &msg, HWND hWnd, UINT nMin, UINT nMax)
  {
  if (hWnd && msg.hwnd != hWnd && !IsChild(hWnd, msg.hwnd)) return FALSE;
  if (nMin == 0 && nMax == 0) return TRUE;
  return msg.message >= nMin && msg.message <= nMax;
  }

// Takes the first matching message from the queue
static BOOL FindMessage(LPMSG lpMsg, HWND hWnd, UINT nMin, UINT nMax, BOOL fRemove)
  {
  std::deque<MSG> &q = Queue();
  for (size_t i = 0; i < q.size(); i++)
    {
    if (AfxIsRawInput(q[i]))
      {
      // Raw input gets its window now (this may send messages)
      MSG msg = q[i];
      q.erase(q.begin() + i);
      BOOL fKeep = AfxResolveRawInput(msg);
      if (!fKeep) { i = (size_t)-1; continue; }
      q.insert(q.begin() + std::min(i, q.size()), msg);
      i = (size_t)-1; // the queue may have changed: scan again
      continue;
      }
    if (!MatchesFilter(q[i], hWnd, nMin, nMax)) continue;
    *lpMsg = q[i];
    if (fRemove)
      {
      q.erase(q.begin() + i);
      AfxKeyStateFromMsg(*lpMsg);
      }
    g_msgLast = *lpMsg;
    return TRUE;
    }
  // WM_QUIT comes when the queue is empty
  if (g_fQuitPosted && q.empty())
    {
    FillMsg(*lpMsg, NULL, WM_QUIT, (WPARAM)g_iQuitCode, 0);
    if (fRemove) g_fQuitPosted = FALSE;
    g_msgLast = *lpMsg;
    return TRUE;
    }
  return FALSE;
  }

// The idle pass of the queue: timers, paints, presentation
static void IdlePass()
  {
  AfxProcessTimers();
  if (!Queue().empty()) return;
  AfxPaintPending();
  AfxPresent();
  }

BOOL PeekMessage(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax, UINT wRemoveMsg)
  {
  if (!lpMsg) return FALSE;
  BOOL fRemove = (wRemoveMsg & PM_REMOVE) != 0;
  if (FindMessage(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, fRemove)) return TRUE;
  AfxPumpEvents(FALSE);
  if (FindMessage(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, fRemove)) return TRUE;
  IdlePass();
  return FindMessage(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, fRemove);
  }

BOOL GetMessage(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax)
  {
  if (!lpMsg) return FALSE;
  for (;;)
    {
    if (FindMessage(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, TRUE)) break;
    AfxPumpEvents(FALSE);
    if (FindMessage(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, TRUE)) break;
    IdlePass();
    if (FindMessage(lpMsg, hWnd, wMsgFilterMin, wMsgFilterMax, TRUE)) break;
    // Nothing to do: wait for input or the next timer
    if (!AfxPumpEvents(TRUE) && !g_fQuitPosted) PostQuitMessage(0);
    }
  return lpMsg->message != WM_QUIT;
  }

BOOL WaitMessage()
  {
  MSG msg;
  while (!PeekMessage(&msg, NULL, 0, 0, PM_NOREMOVE))
    if (!AfxPumpEvents(TRUE)) break;
  return TRUE;
  }

// Characters from keys (SDL text input gives the printable ones)
BOOL TranslateMessage(const MSG *lpMsg)
  {
  if (!lpMsg) return FALSE;
  MSG msg = *lpMsg;
  if (msg.message == WM_KEYDOWN)
    {
    int ch = 0;
    BOOL fCtrl = GetKeyState(VK_CONTROL) < 0, fAlt = GetKeyState(VK_MENU) < 0;
    switch (msg.wParam)
      {
      case VK_BACK: ch = 8; break;
      case VK_TAB: ch = 9; break;
      case VK_RETURN: ch = 13; break;
      case VK_ESCAPE: ch = 27; break;
      default:
        if (fCtrl && !fAlt && msg.wParam >= 'A' && msg.wParam <= 'Z') ch = (int)msg.wParam - 'A' + 1;
      }
    if (!ch) return FALSE;
    msg.message = WM_CHAR;
    msg.wParam = (WPARAM)ch;
    Queue().push_front(msg);
    return TRUE;
    }
  if (msg.message == WM_SYSKEYDOWN)
    {
    int ch = 0;
    if (msg.wParam >= 'A' && msg.wParam <= 'Z') ch = (int)msg.wParam - 'A' + 'a';
    else if (msg.wParam >= '0' && msg.wParam <= '9') ch = (int)msg.wParam;
    else if (msg.wParam == VK_SPACE) ch = ' ';
    if (!ch) return FALSE;
    msg.message = WM_SYSCHAR;
    msg.wParam = (WPARAM)ch;
    Queue().push_front(msg);
    return TRUE;
    }
  return FALSE;
  }

LRESULT DispatchMessage(const MSG *lpMsg)
  {
  if (!lpMsg) return 0;
  if (lpMsg->message == WM_TIMER && lpMsg->lParam)
    {
    ((TIMERPROC)lpMsg->lParam)(lpMsg->hwnd, WM_TIMER, (UINT_PTR)lpMsg->wParam, GetTickCount());
    return 0;
    }
  if (!AfxIsLiveWindow(lpMsg->hwnd)) return 0;
  if (lpMsg->message == WM_PAINT)
    {
    AfxPaintWindow(lpMsg->hwnd);
    return 0;
    }
  return CallWindowProc(lpMsg->hwnd->pfnWndProc, lpMsg->hwnd, lpMsg->message, lpMsg->wParam, lpMsg->lParam);
  }

//==================================================================================
// Timers
//==================================================================================

UINT_PTR SetTimer(HWND hWnd, UINT_PTR nIDEvent, UINT uElapse, TIMERPROC lpTimerFunc)
  {
  if (hWnd && !AfxIsLiveWindow(hWnd)) return 0;
  if (uElapse < 10) uElapse = 10; // USER_TIMER_MINIMUM
  if (!hWnd) nIDEvent = ++g_nNextTimerID;
  for (AfxTimer &t : Timers())
    if (t.hWnd == hWnd && t.nID == nIDEvent)
      {
      // Replacing a timer restarts it
      t.nElapse = uElapse;
      t.pfnProc = lpTimerFunc;
      t.dwNext = GetTickCount() + uElapse;
      return nIDEvent ? nIDEvent : 1;
      }
  AfxTimer t = { hWnd, nIDEvent, uElapse, lpTimerFunc, GetTickCount() + uElapse };
  Timers().push_back(t);
  return nIDEvent ? nIDEvent : 1;
  }

BOOL KillTimer(HWND hWnd, UINT_PTR uIDEvent)
  {
  std::vector<AfxTimer> &v = Timers();
  size_t n = v.size();
  v.erase(std::remove_if(v.begin(), v.end(), [&](const AfxTimer &t) { return t.hWnd == hWnd && t.nID == uIDEvent; }), v.end());
  // Pending WM_TIMERs of the timer go too
  std::deque<MSG> &q = Queue();
  q.erase(std::remove_if(q.begin(), q.end(), [&](const MSG &m) { return m.message == WM_TIMER && m.hwnd == hWnd && m.wParam == uIDEvent; }), q.end());
  return v.size() != n;
  }

void AfxKillTimersFor(HWND hWnd)
  {
  std::vector<AfxTimer> &v = Timers();
  v.erase(std::remove_if(v.begin(), v.end(), [hWnd](const AfxTimer &t) { return t.hWnd == hWnd; }), v.end());
  }

DWORD GetTickCount()
  {
  return (DWORD)SDL_GetTicks();
  }

void AfxProcessTimers()
  {
  DWORD dwNow = GetTickCount();
  std::deque<MSG> &q = Queue();
  for (AfxTimer &t : Timers())
    {
    if ((int)(dwNow - t.dwNext) < 0) continue;
    t.dwNext = dwNow + t.nElapse;
    // Win32 coalesces: one WM_TIMER per timer in the queue
    BOOL fPending = FALSE;
    for (const MSG &m : q)
      if (m.message == WM_TIMER && m.hwnd == t.hWnd && m.wParam == t.nID) { fPending = TRUE; break; }
    if (!fPending) AfxPostMessage(t.hWnd, WM_TIMER, t.nID, (LPARAM)t.pfnProc);
    }
  }

int AfxNextTimerDelay()
  {
  if (Timers().empty()) return -1;
  DWORD dwNow = GetTickCount();
  int iMin = INT_MAX;
  for (const AfxTimer &t : Timers())
    iMin = std::min(iMin, std::max(0, (int)(t.dwNext - dwNow)));
  return iMin;
  }

//==================================================================================
// Nested loops
//==================================================================================

void AfxTrackLoop(AfxTrackFilter pfnFilter, void *pData, BOOL *pfDone)
  {
  while (!*pfDone)
    {
    MSG msg;
    if (!GetMessage(&msg, NULL, 0, 0))
      {
      PostQuitMessage((int)msg.wParam);
      break;
      }
    if (pfnFilter && pfnFilter(msg, pData)) continue;
    TranslateMessage(&msg);
    DispatchMessage(&msg);
    }
  }

INT_PTR AfxRunModalLoop(HWND hDlg)
  {
  if (!AfxIsLiveWindow(hDlg)) return -1;
  HWND hOwner = hDlg->pOwner;
  AfxDlgData *pData = AfxGetDlgData(hDlg);
  // The owner is disabled while the dialog runs
  if (hOwner && IsWindowEnabled(hOwner))
    {
    EnableWindow(hOwner, FALSE);
    if (pData) pData->fOwnerDisabled = TRUE;
    }
  if (!(hDlg->dwStyle & WS_VISIBLE) && !hDlg->fEndDialog)
    {
    ShowWindow(hDlg, SW_SHOWNORMAL);
    UpdateWindow(hDlg);
    }
  while (AfxIsLiveWindow(hDlg) && !hDlg->fEndDialog)
    {
    MSG msg;
    if (!GetMessage(&msg, NULL, 0, 0))
      {
      PostQuitMessage((int)msg.wParam);
      break;
      }
    if (!IsDialogMessage(hDlg, &msg))
      {
      TranslateMessage(&msg);
      DispatchMessage(&msg);
      }
    }
  INT_PTR nResult = AfxIsLiveWindow(hDlg) ? hDlg->iDlgResult : -1;
  if (AfxIsLiveWindow(hDlg))
    {
    pData = AfxGetDlgData(hDlg);
    if (pData && pData->fOwnerDisabled && AfxIsLiveWindow(hOwner))
      {
      EnableWindow(hOwner, TRUE);
      pData->fOwnerDisabled = FALSE;
      }
    if (AfxIsLiveWindow(hOwner) && (GetActiveWindow() == hDlg || !GetActiveWindow())) SetActiveWindow(hOwner);
    DestroyWindow(hDlg);
    }
  else if (AfxIsLiveWindow(hOwner)) EnableWindow(hOwner, TRUE);
  return nResult;
  }

//==================================================================================
// CCmdTarget
//==================================================================================

CCmdTarget::CCmdTarget()
  {
  m_dwRef = 1;
  }

CCmdTarget::~CCmdTarget()
  {
  }

void CCmdTarget::BeginWaitCursor()
  {
  AfxGetApp()->DoWaitCursor(1);
  }

void CCmdTarget::EndWaitCursor()
  {
  AfxGetApp()->DoWaitCursor(-1);
  }

void CCmdTarget::RestoreWaitCursor()
  {
  AfxGetApp()->DoWaitCursor(0);
  }

void CCmdTarget::OnFinalRelease()
  {
  delete this;
  }

const AFX_MSGMAP *PASCAL CCmdTarget::GetThisMessageMap()
  {
  static const AFX_MSGMAP_ENTRY _messageEntries[] = { { 0, 0, 0, 0, AfxSig_end, (AFX_PMSG)0 } };
  static const AFX_MSGMAP messageMap = { NULL, &_messageEntries[0] };
  return &messageMap;
  }

const AFX_MSGMAP *CCmdTarget::GetMessageMap() const
  {
  return GetThisMessageMap();
  }

static inline const AFX_MSGMAP *BaseMap(const AFX_MSGMAP *pMap)
  {
  return pMap->pfnGetBaseMap ? pMap->pfnGetBaseMap() : NULL;
  }

const AFX_MSGMAP_ENTRY *AFXAPI AfxFindMessageEntry(const AFX_MSGMAP_ENTRY *lpEntry, UINT nMsg, UINT nCode, UINT nID)
  {
  for (; lpEntry->nSig != AfxSig_end; lpEntry++)
    if (lpEntry->nMessage == nMsg && lpEntry->nCode == nCode && nID >= lpEntry->nID && nID <= lpEntry->nLastID)
      return lpEntry;
  return NULL;
  }

// MFC's _AfxDispatchCmdMsg
static BOOL DispatchCmdMsg(CCmdTarget *pTarget, UINT nID, int nCode, AFX_PMSG pfn, void *pExtra, UINT_PTR nSig, AFX_CMDHANDLERINFO *pHandlerInfo)
  {
  MessageMapFunctions mmf;
  mmf.pfn = pfn;
  BOOL bResult = TRUE;
  if (pHandlerInfo != NULL)
    {
    // just fill in the information, don't do it
    pHandlerInfo->pTarget = pTarget;
    pHandlerInfo->pmf = mmf.pfn;
    return TRUE;
    }
  switch (nSig)
    {
    case AfxSig_vv: (pTarget->*mmf.pfn_COMMAND)(); break;
    case AfxSig_bv: bResult = (pTarget->*mmf.pfn_bCOMMAND)(); break;
    case AfxSig_vw: (pTarget->*mmf.pfn_COMMAND_RANGE)(nID); break;
    case AfxSig_bw: bResult = (pTarget->*mmf.pfn_COMMAND_EX)(nID); break;
    case AfxSig_vNMHDRpl:
      {
      AFX_NOTIFY *pNotify = (AFX_NOTIFY*)pExtra;
      (pTarget->*mmf.pfn_NOTIFY)(pNotify->pNMHDR, pNotify->pResult);
      break;
      }
    case AfxSig_bNMHDRpl:
      {
      AFX_NOTIFY *pNotify = (AFX_NOTIFY*)pExtra;
      bResult = (pTarget->*mmf.pfn_bNOTIFY)(pNotify->pNMHDR, pNotify->pResult);
      break;
      }
    case AfxSig_vwNMHDRpl:
      {
      AFX_NOTIFY *pNotify = (AFX_NOTIFY*)pExtra;
      (pTarget->*mmf.pfn_NOTIFY_RANGE)(nID, pNotify->pNMHDR, pNotify->pResult);
      break;
      }
    case AfxSig_bwNMHDRpl:
      {
      AFX_NOTIFY *pNotify = (AFX_NOTIFY*)pExtra;
      bResult = (pTarget->*mmf.pfn_NOTIFY_EX)(nID, pNotify->pNMHDR, pNotify->pResult);
      break;
      }
    case AfxSig_cmdui:
      {
      // ON_UPDATE_COMMAND_UI
      CCmdUI *pCmdUI = (CCmdUI*)pExtra;
      typedef void (AFX_MSG_CALL CCmdTarget::*PFNUI)(CCmdUI*);
      (pTarget->*(PFNUI)mmf.pfn)(pCmdUI);
      bResult = !pCmdUI->m_bContinueRouting;
      pCmdUI->m_bContinueRouting = FALSE;
      break;
      }
    default:
      bResult = FALSE;
      break;
    }
  return bResult;
  }

BOOL CCmdTarget::OnCmdMsg(UINT nID, int nCode, void *pExtra, AFX_CMDHANDLERINFO *pHandlerInfo)
  {
  // determine the message number and code (packed into nCode)
  UINT nMsg = 0;
  if ((UINT)nCode != CN_UPDATE_COMMAND_UI)
    {
    nMsg = HIWORD(nCode);
    nCode = LOWORD(nCode);
    }
  // for backward compatibility HIWORD(nCode)==0 is WM_COMMAND
  if (nMsg == 0) nMsg = WM_COMMAND;
  // look through message map to see if it applies to us
  for (const AFX_MSGMAP *pMessageMap = GetMessageMap(); pMessageMap != NULL; pMessageMap = BaseMap(pMessageMap))
    {
    const AFX_MSGMAP_ENTRY *lpEntry = AfxFindMessageEntry(pMessageMap->lpEntries, nMsg, (UINT)nCode, nID);
    if (lpEntry != NULL)
      return DispatchCmdMsg(this, nID, nCode, lpEntry->pfn, pExtra, lpEntry->nSig, pHandlerInfo);
    }
  return FALSE;
  }

//==================================================================================
// CCmdUI, CWaitCursor
//==================================================================================

CCmdUI::CCmdUI()
  {
  m_nID = 0;
  m_nIndex = 0;
  m_pMenu = NULL;
  m_pSubMenu = NULL;
  m_pOther = NULL;
  m_bEnableChanged = FALSE;
  m_bContinueRouting = FALSE;
  m_nIndexMax = 0;
  m_pParentMenu = NULL;
  }

void CCmdUI::Enable(BOOL bOn)
  {
  if (m_pMenu != NULL)
    {
    if (m_pSubMenu != NULL) return; // don't change popup menus indirectly
    m_pMenu->EnableMenuItem(m_nIndex, MF_BYPOSITION | (bOn ? MF_ENABLED : (MF_DISABLED | MF_GRAYED)));
    }
  else if (m_pOther != NULL)
    {
    // if control has the focus, move the focus before disabling
    if (!bOn && (::GetFocus() == m_pOther->m_hWnd))
      m_pOther->GetParent()->SendMessage(WM_NEXTDLGCTL, 0, FALSE);
    m_pOther->EnableWindow(bOn);
    }
  m_bEnableChanged = TRUE;
  }

void CCmdUI::SetCheck(int nCheck)
  {
  if (m_pMenu != NULL)
    {
    if (m_pSubMenu != NULL) return;
    m_pMenu->CheckMenuItem(m_nIndex, MF_BYPOSITION | (nCheck ? MF_CHECKED : MF_UNCHECKED));
    }
  else if (m_pOther != NULL)
    {
    if (m_pOther->SendMessage(WM_GETDLGCODE) & DLGC_BUTTON)
      m_pOther->SendMessage(BM_SETCHECK, nCheck);
    }
  }

void CCmdUI::SetRadio(BOOL bOn)
  {
  SetCheck(bOn ? 1 : 0);
  }

void CCmdUI::SetText(LPCTSTR lpszText)
  {
  if (m_pMenu != NULL)
    {
    if (m_pSubMenu != NULL) return;
    UINT nState = m_pMenu->GetMenuState(m_nIndex, MF_BYPOSITION);
    nState &= ~(MF_BITMAP | MF_OWNERDRAW | MF_SEPARATOR);
    m_pMenu->ModifyMenu(m_nIndex, MF_BYPOSITION | MF_STRING | nState, m_nID, lpszText);
    }
  else if (m_pOther != NULL)
    m_pOther->SetWindowText(lpszText);
  }

BOOL CCmdUI::DoUpdate(CCmdTarget *pTarget, BOOL bDisableIfNoHndler)
  {
  if (m_nID == 0 || LOWORD(m_nID) == 0xFFFF) return TRUE; // ignore invalid IDs
  m_bEnableChanged = FALSE;
  BOOL bResult = pTarget->OnCmdMsg(m_nID, (int)CN_UPDATE_COMMAND_UI, this, NULL);
  if (bDisableIfNoHndler && !m_bEnableChanged)
    {
    AFX_CMDHANDLERINFO info;
    info.pTarget = NULL;
    BOOL bHandler = pTarget->OnCmdMsg(m_nID, CN_COMMAND, this, &info);
    Enable(bHandler);
    }
  return bResult;
  }

CWaitCursor::CWaitCursor()
  {
  AfxGetApp()->BeginWaitCursor();
  }

CWaitCursor::~CWaitCursor()
  {
  AfxGetApp()->EndWaitCursor();
  }

void CWaitCursor::Restore()
  {
  AfxGetApp()->RestoreWaitCursor();
  }

//==================================================================================
// CWnd: handle maps
//==================================================================================

namespace
  {
  std::map<HWND, CWnd*> &TempWndMap() { static std::map<HWND, CWnd*> m; return m; }
  MSG g_lastSentMsg;
  }

MSG &AfxLastSentMsg()
  {
  return g_lastSentMsg;
  }

MSG *AfxGetCurrentMsg()
  {
  return &g_lastSentMsg;
  }

CWnd::CWnd()
  {
  m_hWnd = NULL;
  m_hWndOwner = NULL;
  m_nFlags = 0;
  m_pfnSuper = NULL;
  m_nModalResult = 0;
  m_pDropTarget = NULL;
  m_pCtrlCont = NULL;
  m_pCtrlSite = NULL;
  }

CWnd::~CWnd()
  {
  if (m_hWnd != NULL && AfxIsLiveWindow(m_hWnd) && m_hWnd->pCWnd == this)
    DestroyWindow();
  // A temporary object may still be listed
  if (m_hWnd != NULL)
    {
    auto it = TempWndMap().find(m_hWnd);
    if (it != TempWndMap().end() && it->second == this) TempWndMap().erase(it);
    }
  }

CWnd *PASCAL CWnd::FromHandlePermanent(HWND hWnd)
  {
  if (!AfxIsLiveWindow(hWnd)) return NULL;
  return hWnd->pCWnd;
  }

CWnd *PASCAL CWnd::FromHandle(HWND hWnd)
  {
  if (hWnd == NULL) return NULL;
  CWnd *pWnd = FromHandlePermanent(hWnd);
  if (pWnd) return pWnd;
  auto it = TempWndMap().find(hWnd);
  if (it != TempWndMap().end()) return it->second;
  // A temporary object, deleted at idle time
  pWnd = new CWnd;
  pWnd->m_hWnd = hWnd;
  TempWndMap()[hWnd] = pWnd;
  return pWnd;
  }

// Temporary objects of destroyed windows wait here for the idle time
static std::vector<CWnd*> &TempWndGraveyard() { static std::vector<CWnd*> v; return v; }

void AfxForgetTempWnd(HWND hWnd)
  {
  auto it = TempWndMap().find(hWnd);
  if (it == TempWndMap().end()) return;
  it->second->m_hWnd = NULL;
  TempWndGraveyard().push_back(it->second);
  TempWndMap().erase(it);
  }

void PASCAL CWnd::DeleteTempMap()
  {
  std::map<HWND, CWnd*> m;
  m.swap(TempWndMap());
  for (auto &it : m)
    {
    it.second->m_hWnd = NULL;
    delete it.second;
    }
  std::vector<CWnd*> v;
  v.swap(TempWndGraveyard());
  for (CWnd *pWnd : v) delete pWnd;
  }

BOOL CWnd::Attach(HWND hWndNew)
  {
  if (hWndNew == NULL || !AfxIsLiveWindow(hWndNew)) return FALSE;
  // A temporary object for the window becomes stale
  auto it = TempWndMap().find(hWndNew);
  if (it != TempWndMap().end() && it->second != this)
    {
    it->second->m_hWnd = NULL;
    delete it->second;
    TempWndMap().erase(hWndNew);
    }
  hWndNew->pCWnd = this;
  m_hWnd = hWndNew;
  return TRUE;
  }

HWND CWnd::Detach()
  {
  HWND hWnd = m_hWnd;
  if (hWnd != NULL)
    {
    if (AfxIsLiveWindow(hWnd) && hWnd->pCWnd == this) hWnd->pCWnd = NULL;
    m_hWnd = NULL;
    }
  return hWnd;
  }

void CWnd::PreSubclassWindow()
  {
  // no default processing
  }

BOOL CWnd::SubclassWindow(HWND hWnd)
  {
  if (!AfxIsLiveWindow(hWnd)) return FALSE;
  if (hWnd->pCWnd && hWnd->pCWnd != this) return FALSE; // Port: MFC asserts
  if (!Attach(hWnd)) return FALSE;
  // allow any other subclassing to occur
  PreSubclassWindow();
  // now hook into the AFX WndProc
  WNDPROC *lplpfn = GetSuperWndProcAddr();
  WNDPROC oldWndProc = (WNDPROC)::SetWindowLongPtr(hWnd, GWL_WNDPROC, (LONG_PTR)AfxGetAfxWndProc());
  if (oldWndProc != AfxGetAfxWndProc() && *lplpfn == NULL) *lplpfn = oldWndProc;
  return TRUE;
  }

BOOL CWnd::SubclassDlgItem(UINT nID, CWnd *pParent)
  {
  HWND hWndControl = ::GetDlgItem(pParent->m_hWnd, nID);
  if (hWndControl != NULL) return SubclassWindow(hWndControl);
  return FALSE;
  }

HWND CWnd::UnsubclassWindow()
  {
  WNDPROC *lplpfn = GetSuperWndProcAddr();
  ::SetWindowLongPtr(m_hWnd, GWL_WNDPROC, (LONG_PTR)*lplpfn);
  *lplpfn = NULL;
  return Detach();
  }

WNDPROC *CWnd::GetSuperWndProcAddr()
  {
  // MFC 4: instance data, so that the previous WNDPROC can be anything
  return &m_pfnSuper;
  }

//==================================================================================
// CWnd: window tree and attributes
//==================================================================================

CWnd *PASCAL CWnd::GetSafeOwner(CWnd *pParent, HWND *pWndTop)
  {
  // get window to start with
  HWND hParent = pParent->GetSafeHwnd();
  HWND hWnd = hParent;
  if (hWnd == NULL) hWnd = AfxGetMainWnd()->GetSafeHwnd();
  // a popup window cannot be owned by a child window
  while (hWnd != NULL && (::GetWindowLong(hWnd, GWL_STYLE) & WS_CHILD))
    hWnd = ::GetParent(hWnd);
  // determine toplevel window to disable as well
  HWND hWndTop = hWnd, hWndTemp = hWnd;
  for (;;)
    {
    if (hWndTemp == NULL) break;
    hWndTop = hWndTemp;
    hWndTemp = ::GetParent(hWndTop);
    }
  // get last active popup of first non-child that was found
  if (hParent == NULL && hWnd != NULL) hWnd = ::GetLastActivePopup(hWnd);
  // disable and store top level parent window if specified
  if (pWndTop != NULL)
    {
    if (hWndTop != NULL && ::IsWindowEnabled(hWndTop) && hWndTop != hWnd)
      {
      *pWndTop = hWndTop;
      ::EnableWindow(hWndTop, FALSE);
      }
    else *pWndTop = NULL;
    }
  return CWnd::FromHandle(hWnd);
  }

CWnd *CWnd::GetTopLevelParent() const
  {
  if (GetSafeHwnd() == NULL) return NULL;
  HWND hWndParent = m_hWnd, hWndT;
  while ((hWndT = ::GetParent(hWndParent)) != NULL) hWndParent = hWndT;
  return CWnd::FromHandle(hWndParent);
  }

CWnd *CWnd::GetTopLevelOwner() const
  {
  if (GetSafeHwnd() == NULL) return NULL;
  HWND hWndOwner = m_hWnd, hWndT;
  while ((hWndT = ::GetWindow(hWndOwner, GW_OWNER)) != NULL) hWndOwner = hWndT;
  return CWnd::FromHandle(hWndOwner);
  }

static BOOL ModifyStyleImpl(HWND hWnd, int nStyleOffset, DWORD dwRemove, DWORD dwAdd, UINT nFlags)
  {
  DWORD dwStyle = (DWORD)::GetWindowLong(hWnd, nStyleOffset);
  DWORD dwNewStyle = (dwStyle & ~dwRemove) | dwAdd;
  if (dwStyle == dwNewStyle) return FALSE;
  ::SetWindowLong(hWnd, nStyleOffset, (LONG)dwNewStyle);
  if (nFlags != 0)
    ::SetWindowPos(hWnd, NULL, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | nFlags);
  return TRUE;
  }

BOOL CWnd::ModifyStyle(DWORD dwRemove, DWORD dwAdd, UINT nFlags)
  {
  return ModifyStyleImpl(m_hWnd, GWL_STYLE, dwRemove, dwAdd, nFlags);
  }

BOOL CWnd::ModifyStyleEx(DWORD dwRemove, DWORD dwAdd, UINT nFlags)
  {
  return ModifyStyleImpl(m_hWnd, GWL_EXSTYLE, dwRemove, dwAdd, nFlags);
  }

void CWnd::SetWindowText(LPCTSTR lpszString)
  {
  ::SetWindowText(m_hWnd, lpszString);
  }

void CWnd::GetWindowText(CString &rString) const
  {
  int nLen = ::GetWindowTextLength(m_hWnd);
  ::GetWindowText(m_hWnd, rString.GetBufferSetLength(nLen), nLen + 1);
  rString.ReleaseBuffer();
  }

void CWnd::MoveWindow(int x, int y, int nWidth, int nHeight, BOOL bRepaint)
  {
  ::MoveWindow(m_hWnd, x, y, nWidth, nHeight, bRepaint);
  }

BOOL CWnd::ShowWindow(int nCmdShow)
  {
  return ::ShowWindow(m_hWnd, nCmdShow);
  }

BOOL CWnd::IsWindowEnabled() const
  {
  return ::IsWindowEnabled(m_hWnd);
  }

BOOL CWnd::EnableWindow(BOOL bEnable)
  {
  return ::EnableWindow(m_hWnd, bEnable);
  }

CWnd *CWnd::SetFocus()
  {
  return CWnd::FromHandle(::SetFocus(m_hWnd));
  }

void CWnd::CenterWindow(CWnd *pAlternateOwner)
  {
  // determine owner window to center against
  DWORD dwStyle = GetStyle();
  HWND hWndCenter = pAlternateOwner->GetSafeHwnd();
  if (pAlternateOwner == NULL)
    {
    if (dwStyle & WS_CHILD) hWndCenter = ::GetParent(m_hWnd);
    else hWndCenter = ::GetWindow(m_hWnd, GW_OWNER);
    }
  // get coordinates of the window relative to its parent
  CRect rcDlg;
  GetWindowRect(&rcDlg);
  CRect rcArea;
  CRect rcCenter;
  HWND hWndParent;
  if (!(dwStyle & WS_CHILD))
    {
    // don't center against invisible or minimized windows
    if (hWndCenter != NULL)
      {
      DWORD dwStyleCenter = (DWORD)::GetWindowLong(hWndCenter, GWL_STYLE);
      if (!(dwStyleCenter & WS_VISIBLE) || (dwStyleCenter & WS_MINIMIZE)) hWndCenter = NULL;
      }
    // center within screen coordinates
    rcArea.SetRect(0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN));
    if (hWndCenter == NULL) rcCenter = rcArea;
    else ::GetWindowRect(hWndCenter, &rcCenter);
    }
  else
    {
    // center within parent client coordinates
    hWndParent = ::GetParent(m_hWnd);
    ::GetClientRect(hWndParent, &rcArea);
    ::GetClientRect(hWndCenter, &rcCenter);
    ::MapWindowPoints(hWndCenter, hWndParent, (POINT*)&rcCenter, 2);
    }
  // find dialog's upper left based on rcCenter
  int xLeft = (rcCenter.left + rcCenter.right) / 2 - rcDlg.Width() / 2;
  int yTop = (rcCenter.top + rcCenter.bottom) / 2 - rcDlg.Height() / 2;
  // if the dialog is outside the screen, move it inside
  if (xLeft < rcArea.left) xLeft = rcArea.left;
  else if (xLeft + rcDlg.Width() > rcArea.right) xLeft = rcArea.right - rcDlg.Width();
  if (yTop < rcArea.top) yTop = rcArea.top;
  else if (yTop + rcDlg.Height() > rcArea.bottom) yTop = rcArea.bottom - rcDlg.Height();
  // map screen coordinates to child coordinates
  SetWindowPos(NULL, xLeft, yTop, -1, -1, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
  }

//==================================================================================
// CWnd: dialog items
//==================================================================================

void CWnd::CheckRadioButton(int nIDFirstButton, int nIDLastButton, int nIDCheckButton)
  {
  ::CheckRadioButton(m_hWnd, nIDFirstButton, nIDLastButton, nIDCheckButton);
  }

int CWnd::GetCheckedRadioButton(int nIDFirstButton, int nIDLastButton)
  {
  for (int nID = nIDFirstButton; nID <= nIDLastButton; nID++)
    if (IsDlgButtonChecked(nID)) return nID; // id that matched
  return 0; // invalid ID
  }

CWnd *CWnd::GetDlgItem(int nID) const
  {
  return CWnd::FromHandle(::GetDlgItem(m_hWnd, nID));
  }

int CWnd::GetDlgItemText(int nID, CString &rString) const
  {
  rString = "";
  HWND hWnd = ::GetDlgItem(m_hWnd, nID);
  if (hWnd != NULL)
    {
    int nLen = ::GetWindowTextLength(hWnd);
    ::GetWindowText(hWnd, rString.GetBufferSetLength(nLen), nLen + 1);
    rString.ReleaseBuffer();
    }
  return rString.GetLength();
  }

int CWnd::GetDlgCtrlID() const
  {
  return ::GetDlgCtrlID(m_hWnd);
  }

static void SendToDescendants(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam, BOOL bDeep, BOOL bOnlyPerm)
  {
  // walk through HWNDs to avoid creating temporary CWnd objects
  for (HWND hWndChild = ::GetTopWindow(hWnd); hWndChild != NULL; hWndChild = ::GetWindow(hWndChild, GW_HWNDNEXT))
    {
    if (bOnlyPerm)
      {
      CWnd *pWnd = CWnd::FromHandlePermanent(hWndChild);
      if (pWnd != NULL) AfxCallWndProc(pWnd, pWnd->m_hWnd, message, wParam, lParam);
      }
    else ::SendMessage(hWndChild, message, wParam, lParam);
    if (!AfxIsLiveWindow(hWndChild)) break;
    if (bDeep && ::GetTopWindow(hWndChild) != NULL)
      SendToDescendants(hWndChild, message, wParam, lParam, bDeep, bOnlyPerm);
    }
  }

void CWnd::SendMessageToDescendants(UINT message, WPARAM wParam, LPARAM lParam, BOOL bDeep, BOOL bOnlyPerm)
  {
  SendToDescendants(m_hWnd, message, wParam, lParam, bDeep, bOnlyPerm);
  }

const MSG *PASCAL CWnd::GetCurrentMessage()
  {
  static MSG msgCur;
  msgCur = g_lastSentMsg;
  msgCur.time = ::GetMessageTime();
  DWORD dwPos = ::GetMessagePos();
  msgCur.pt.x = (short)LOWORD(dwPos);
  msgCur.pt.y = (short)HIWORD(dwPos);
  return &msgCur;
  }

int CWnd::MessageBox(LPCTSTR lpszText, LPCTSTR lpszCaption, UINT nType)
  {
  if (lpszCaption == NULL) lpszCaption = AfxGetAppName();
  return ::MessageBox(GetSafeHwnd(), lpszText, lpszCaption, nType);
  }

//==================================================================================
// CWnd: creation and destruction
//==================================================================================

BOOL CWnd::PreCreateWindow(CREATESTRUCT &cs)
  {
  if (cs.lpszClass == NULL) cs.lpszClass = "AfxWnd";
  return TRUE;
  }

BOOL CWnd::CreateEx(DWORD dwExStyle, LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle,
                    int x, int y, int nWidth, int nHeight, HWND hWndParent, HMENU nIDorHMenu, LPVOID lpParam)
  {
  // allow modification of several common create parameters
  CREATESTRUCT cs;
  cs.dwExStyle = dwExStyle;
  cs.lpszClass = lpszClassName;
  cs.lpszName = lpszWindowName;
  cs.style = (LONG)dwStyle;
  cs.x = x;
  cs.y = y;
  cs.cx = nWidth;
  cs.cy = nHeight;
  cs.hwndParent = hWndParent;
  cs.hMenu = nIDorHMenu;
  cs.hInstance = AfxGetInstanceHandle();
  cs.lpCreateParams = lpParam;
  if (!PreCreateWindow(cs))
    {
    PostNcDestroy();
    return FALSE;
    }
  AfxHookWindowCreate(this);
  HWND hWnd = ::CreateWindowEx(cs.dwExStyle, cs.lpszClass, cs.lpszName, (DWORD)cs.style, cs.x, cs.y, cs.cx, cs.cy,
                               cs.hwndParent, cs.hMenu, cs.hInstance, cs.lpCreateParams);
  if (!AfxUnhookWindowCreate()) PostNcDestroy(); // cleanup if CreateWindowEx fails too soon
  if (hWnd == NULL) return FALSE;
  return TRUE;
  }

BOOL CWnd::CreateEx(DWORD dwExStyle, LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle,
                    const RECT &rect, CWnd *pParentWnd, UINT nID, LPVOID lpParam)
  {
  return CreateEx(dwExStyle, lpszClassName, lpszWindowName, dwStyle, rect.left, rect.top,
                  rect.right - rect.left, rect.bottom - rect.top, pParentWnd->GetSafeHwnd(), (HMENU)(UINT_PTR)nID, lpParam);
  }

BOOL CWnd::Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle,
                  const RECT &rect, CWnd *pParentWnd, UINT nID, void *pContext)
  {
  // can't use for desktop or pop-up windows (use CreateEx instead)
  return CreateEx(0, lpszClassName, lpszWindowName, dwStyle | WS_CHILD, rect.left, rect.top,
                  rect.right - rect.left, rect.bottom - rect.top, pParentWnd->GetSafeHwnd(), (HMENU)(UINT_PTR)nID, (LPVOID)pContext);
  }

BOOL CWnd::DestroyWindow()
  {
  if (m_hWnd == NULL) return FALSE;
  CWnd *pWnd = FromHandlePermanent(m_hWnd);
  BOOL bResult = ::DestroyWindow(m_hWnd);
  // Note that 'this' may have been deleted at this point.
  if (pWnd == NULL) Detach(); // a temporary object
  return bResult;
  }

void CWnd::OnNcDestroy()
  {
  // cleanup main and active windows
  CWinThread *pThread = AfxGetThread();
  if (pThread != NULL)
    {
    if (pThread->m_pMainWnd == this)
      {
      // shut down current thread if possible
      PostQuitMessage(0);
      pThread->m_pMainWnd = NULL;
      }
    if (pThread->m_pActiveWnd == this) pThread->m_pActiveWnd = NULL;
    }
  // call default, unsubclass, and detach from the map
  WNDPROC pfnWndProc = (WNDPROC)::GetWindowLongPtr(m_hWnd, GWL_WNDPROC);
  Default();
  if ((WNDPROC)::GetWindowLongPtr(m_hWnd, GWL_WNDPROC) == pfnWndProc)
    {
    WNDPROC pfnSuper = *GetSuperWndProcAddr();
    if (pfnSuper != NULL) ::SetWindowLongPtr(m_hWnd, GWL_WNDPROC, (LONG_PTR)pfnSuper);
    }
  Detach();
  // call special post-cleanup routine
  PostNcDestroy();
  }

void CWnd::PostNcDestroy()
  {
  // default to nothing
  }

void CWnd::CalcWindowRect(LPRECT lpClientRect, UINT nAdjustType)
  {
  DWORD dwExStyle = GetExStyle();
  if (nAdjustType == 0) dwExStyle &= ~WS_EX_CLIENTEDGE;
  ::AdjustWindowRectEx(lpClientRect, GetStyle(), FALSE, dwExStyle);
  }

int CWnd::OnToolHitTest(CPoint, void*) const
  {
  return -1; // Port: no tool tips
  }

CScrollBar *CWnd::GetScrollBarCtrl(int) const
  {
  return NULL; // no special scrollers supported
  }

void CWnd::WinHelp(DWORD_PTR dwData, UINT nCmd)
  {
  CWinApp *pApp = AfxGetApp();
  ::WinHelp(m_hWnd, pApp ? pApp->m_pszHelpFilePath : NULL, nCmd, dwData);
  }

BOOL CWnd::CheckAutoCenter()
  {
  return TRUE;
  }

BOOL CWnd::IsFrameWnd() const
  {
  return FALSE;
  }

void CWnd::DoDataExchange(CDataExchange*)
  {
  // default does nothing
  }

void CWnd::BeginModalState()
  {
  ::EnableWindow(m_hWnd, FALSE);
  }

void CWnd::EndModalState()
  {
  ::EnableWindow(m_hWnd, TRUE);
  }

BOOL CWnd::PreTranslateMessage(MSG*)
  {
  // Port: no tool tips; no default processing
  return FALSE;
  }

void CWnd::OnSysColorChange()
  {
  Default();
  }

BOOL CWnd::OnHelpInfo(HELPINFO*)
  {
  if (!(GetStyle() & WS_CHILD))
    {
    CWnd *pMainWnd = AfxGetMainWnd();
    if (pMainWnd != NULL && GetKeyState(VK_SHIFT) >= 0 && GetKeyState(VK_CONTROL) >= 0 && GetKeyState(VK_MENU) >= 0)
      {
      pMainWnd->SendMessage(WM_COMMAND, ID_HELP);
      return TRUE;
      }
    }
  return (BOOL)Default();
  }

//==================================================================================
// CWnd: modal loop
//==================================================================================

BOOL CWnd::ContinueModal()
  {
  return (m_nFlags & WF_CONTINUEMODAL) != 0;
  }

void CWnd::EndModalLoop(int nResult)
  {
  // this result will be returned from CWnd::RunModalLoop
  m_nModalResult = nResult;
  // make sure a message goes through to exit the modal loop
  if (m_nFlags & WF_CONTINUEMODAL)
    {
    m_nFlags &= ~WF_CONTINUEMODAL;
    PostMessage(WM_NULL);
    }
  }

int CWnd::RunModalLoop(DWORD dwFlags)
  {
  // for tracking the idle time state
  BOOL bIdle = TRUE;
  LONG lIdleCount = 0;
  BOOL bShowIdle = (dwFlags & MLF_SHOWONIDLE) && !(GetStyle() & WS_VISIBLE);
  HWND hWndParent = ::GetParent(m_hWnd);
  m_nFlags |= (WF_MODALLOOP | WF_CONTINUEMODAL);
  CWinThread *pThread = AfxGetThread();
  MSG *pMsg = &pThread->m_msgCur;
  HWND hWndSelf = m_hWnd;

  // acquire and dispatch messages until the modal state is done
  for (;;)
    {
    // phase1: check to see if we can do idle work
    while (bIdle && !::PeekMessage(pMsg, NULL, 0, 0, PM_NOREMOVE))
      {
      // send WM_ENTERIDLE to the parent
      if (!(dwFlags & MLF_NOIDLEMSG) && hWndParent != NULL && lIdleCount == 0)
        ::SendMessage(hWndParent, WM_ENTERIDLE, MSGF_DIALOGBOX, (LPARAM)m_hWnd);
      if ((dwFlags & MLF_SHOWONIDLE) && !(GetStyle() & WS_VISIBLE))
        {
        ShowWindow(SW_SHOWNORMAL);
        UpdateWindow();
        }
      if (!ContinueModal()) goto ExitModal;
      // call OnIdle while in bIdle state
      if (!(dwFlags & MLF_NOKICKIDLE) && !SendMessage(WM_KICKIDLE, MSGF_DIALOGBOX, lIdleCount++))
        {
        // stop idle processing next time
        bIdle = FALSE;
        }
      }

    // phase2: pump messages while available
    do
      {
      // pump message, but quit on WM_QUIT
      if (!pThread->PumpMessage())
        {
        PostQuitMessage(0);
        return -1;
        }
      // show the window when certain special messages rec'd
      if (bShowIdle && (pMsg->message == 0x118 || pMsg->message == WM_SYSKEYDOWN))
        {
        if (AfxIsLiveWindow(hWndSelf)) { ShowWindow(SW_SHOWNORMAL); UpdateWindow(); }
        bShowIdle = FALSE;
        }
      if (!ContinueModal()) goto ExitModal;
      // reset "no idle" state after pumping "normal" message
      if (pThread->IsIdleMessage(pMsg))
        {
        bIdle = TRUE;
        lIdleCount = 0;
        }
      }
    while (::PeekMessage(pMsg, NULL, 0, 0, PM_NOREMOVE));
    }

ExitModal:
  m_nFlags &= ~(WF_MODALLOOP | WF_CONTINUEMODAL);
  return m_nModalResult;
  }

//==================================================================================
// CWnd: message dispatch
//==================================================================================

WNDPROC AFXAPI AfxGetAfxWndProc()
  {
  return &AfxWndProc;
  }

LRESULT CALLBACK AfxWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  CWnd *pWnd = CWnd::FromHandlePermanent(hWnd);
  if (pWnd == NULL) return ::DefWindowProc(hWnd, nMsg, wParam, lParam);
  return AfxCallWndProc(pWnd, hWnd, nMsg, wParam, lParam);
  }

LRESULT AFXAPI AfxCallWndProc(CWnd *pWnd, HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  MSG oldState = g_lastSentMsg; // save for nesting
  g_lastSentMsg.hwnd = hWnd;
  g_lastSentMsg.message = nMsg;
  g_lastSentMsg.wParam = wParam;
  g_lastSentMsg.lParam = lParam;

  // special case for WM_INITDIALOG: MFC centers dialogs that did not
  // place or show themselves (_AfxPreInitDialog/_AfxPostInitDialog)
  CRect rectOld;
  DWORD dwStyle = 0;
  if (nMsg == WM_INITDIALOG)
    {
    pWnd->GetWindowRect(&rectOld);
    dwStyle = pWnd->GetStyle();
    }

  // delegate to object's WindowProc
  LRESULT lResult = pWnd->WindowProc(nMsg, wParam, lParam);

  if (nMsg == WM_INITDIALOG && AfxIsLiveWindow(hWnd) && hWnd->pCWnd == pWnd)
    {
    do
      {
      // must be hidden to start with
      if (dwStyle & WS_VISIBLE) break;
      // must not be visible after WM_INITDIALOG
      if (pWnd->GetStyle() & (WS_VISIBLE | WS_CHILD)) break;
      // must not move during WM_INITDIALOG
      CRect rect;
      pWnd->GetWindowRect(&rect);
      if (rectOld.left != rect.left || rectOld.top != rect.top) break;
      // must be unowned or owner disabled
      CWnd *pParent = pWnd->GetWindow(GW_OWNER);
      if (pParent != NULL && pParent->IsWindowEnabled()) break;
      if (!pWnd->CheckAutoCenter()) break;
      // center modal dialog boxes/message boxes
      pWnd->CenterWindow();
      }
    while (0);
    }

  g_lastSentMsg = oldState;
  return lResult;
  }

LRESULT CWnd::WindowProc(UINT message, WPARAM wParam, LPARAM lParam)
  {
  // OnWndMsg does most of the work, except for DefWindowProc call
  LRESULT lResult = 0;
  if (!OnWndMsg(message, wParam, lParam, &lResult))
    lResult = DefWindowProc(message, wParam, lParam);
  return lResult;
  }

LRESULT CWnd::DefWindowProc(UINT nMsg, WPARAM wParam, LPARAM lParam)
  {
  if (m_pfnSuper != NULL) return ::CallWindowProc(m_pfnSuper, m_hWnd, nMsg, wParam, lParam);
  WNDPROC pfnWndProc;
  if ((pfnWndProc = *GetSuperWndProcAddr()) == NULL) return ::DefWindowProc(m_hWnd, nMsg, wParam, lParam);
  return ::CallWindowProc(pfnWndProc, m_hWnd, nMsg, wParam, lParam);
  }

LRESULT CWnd::Default()
  {
  // call DefWindowProc with the last message
  MSG msg = g_lastSentMsg;
  return DefWindowProc(msg.message, msg.wParam, msg.lParam);
  }

// A control that the CTLCOLOR family is about (MFC's AFX_CTLCOLOR dispatch)
static HBRUSH DispatchCtlColor(CWnd *pThis, MessageMapFunctions mmf, const AFX_CTLCOLOR *pCtl)
  {
  CDC dcTemp;
  dcTemp.m_hDC = pCtl->hDC;
  dcTemp.m_hAttribDC = pCtl->hDC;
  CWnd wndTemp;
  wndTemp.m_hWnd = pCtl->hWnd;
  // if not coming from a permanent window, use stack temporary
  CWnd *pWnd = CWnd::FromHandlePermanent(wndTemp.m_hWnd);
  if (pWnd == NULL) pWnd = &wndTemp;
  HBRUSH hbr = (pThis->*mmf.pfn_hDWw)(&dcTemp, pWnd, pCtl->nCtlType);
  // fast detach of temporary objects
  dcTemp.m_hDC = NULL;
  dcTemp.m_hAttribDC = NULL;
  wndTemp.m_hWnd = NULL;
  return hbr;
  }

BOOL CWnd::OnWndMsg(UINT message, WPARAM wParam, LPARAM lParam, LRESULT *pResult)
  {
  LRESULT lResult = 0;

  // special case for commands
  if (message == WM_COMMAND)
    {
    if (OnCommand(wParam, lParam))
      {
      lResult = 1;
      goto LReturnTrue;
      }
    return FALSE;
    }

  // special case for notifies
  if (message == WM_NOTIFY)
    {
    NMHDR *pNMHDR = (NMHDR*)lParam;
    if (pNMHDR->hwndFrom != NULL && OnNotify(wParam, lParam, &lResult)) goto LReturnTrue;
    return FALSE;
    }

  {
  // the WM_CTLCOLORxxx messages are WM_CTLCOLOR in the message maps
  AFX_CTLCOLOR ctl;
  UINT nMapMsg = message;
  LPARAM lMapParam = lParam;
  if (message >= WM_CTLCOLORMSGBOX && message <= WM_CTLCOLORSTATIC)
    {
    ctl.hDC = (HDC)wParam;
    ctl.hWnd = (HWND)lParam;
    ctl.nCtlType = message - WM_CTLCOLORMSGBOX;
    nMapMsg = WM_CTLCOLOR;
    lMapParam = (LPARAM)&ctl;
    }

  const AFX_MSGMAP_ENTRY *lpEntry = NULL;
  for (const AFX_MSGMAP *pMessageMap = GetMessageMap(); pMessageMap != NULL; pMessageMap = BaseMap(pMessageMap))
    if ((lpEntry = AfxFindMessageEntry(pMessageMap->lpEntries, nMapMsg, 0, 0)) != NULL) break;
  if (lpEntry == NULL) return FALSE;

  MessageMapFunctions mmf;
  mmf.pfn = lpEntry->pfn;
  lParam = lMapParam;
  switch (lpEntry->nSig)
    {
    case AfxSig_bD:
      lResult = (this->*mmf.pfn_bD)(CDC::FromHandle((HDC)wParam));
      break;
    case AfxSig_bb: // AfxSig_bb, AfxSig_bw, AfxSig_bh
      lResult = (this->*mmf.pfn_bb)((BOOL)wParam);
      break;
    case AfxSig_bWww: // really AfxSig_bWiw
      lResult = (this->*mmf.pfn_bWww)(CWnd::FromHandle((HWND)wParam), (short)LOWORD(lParam), HIWORD(lParam));
      break;
    case AfxSig_bHELPINFO:
      lResult = (this->*mmf.pfn_bHELPINFO)((HELPINFO*)lParam);
      break;
    case AfxSig_hDWw:
      // special case for OnCtlColor to avoid too many temporary objects
      lResult = (LRESULT)DispatchCtlColor(this, mmf, (AFX_CTLCOLOR*)lParam);
      break;
    case AfxSig_hDw:
      {
      // special case for CtlColor to avoid too many temporary objects
      AFX_CTLCOLOR *pCtl = (AFX_CTLCOLOR*)lParam;
      CDC dcTemp;
      dcTemp.m_hDC = pCtl->hDC;
      dcTemp.m_hAttribDC = pCtl->hDC;
      UINT nCtlType = pCtl->nCtlType;
      HBRUSH hbr = (this->*mmf.pfn_hDw)(&dcTemp, nCtlType);
      dcTemp.m_hDC = NULL;
      dcTemp.m_hAttribDC = NULL;
      lResult = (LRESULT)hbr;
      break;
      }
    case AfxSig_iwWw:
      lResult = (this->*mmf.pfn_iwWw)(LOWORD(wParam), CWnd::FromHandle((HWND)lParam), HIWORD(wParam));
      break;
    case AfxSig_iww:
      lResult = (this->*mmf.pfn_iww)(LOWORD(wParam), HIWORD(wParam));
      break;
    case AfxSig_iWww: // really AfxSig_iWiw
      lResult = (this->*mmf.pfn_iWww)(CWnd::FromHandle((HWND)wParam), (short)LOWORD(lParam), HIWORD(lParam));
      break;
    case AfxSig_is:
      lResult = (this->*mmf.pfn_is)((LPTSTR)lParam);
      break;
    case AfxSig_lwl:
      lResult = (this->*mmf.pfn_lwl)(wParam, lParam);
      break;
    case AfxSig_lwwM:
      lResult = (this->*mmf.pfn_lwwM)((UINT)LOWORD(wParam), (UINT)HIWORD(wParam), (CMenu*)CMenu::FromHandle((HMENU)lParam));
      break;
    case AfxSig_vv:
      (this->*mmf.pfn_vv)();
      break;
    case AfxSig_vw: // AfxSig_vb, AfxSig_vh
      (this->*mmf.pfn_vw)((UINT)wParam);
      break;
    case AfxSig_vww:
      (this->*mmf.pfn_vww)((UINT)wParam, (UINT)lParam);
      break;
    case AfxSig_vvii:
      (this->*mmf.pfn_vvii)((short)LOWORD(lParam), (short)HIWORD(lParam));
      break;
    case AfxSig_vwww:
      (this->*mmf.pfn_vwww)((UINT)wParam, LOWORD(lParam), HIWORD(lParam));
      break;
    case AfxSig_vwii:
      (this->*mmf.pfn_vwii)((UINT)wParam, LOWORD(lParam), HIWORD(lParam));
      break;
    case AfxSig_vwl:
      (this->*mmf.pfn_vwl)(wParam, lParam);
      break;
    case AfxSig_vbWW:
      (this->*mmf.pfn_vbWW)(m_hWnd == (HWND)lParam, CWnd::FromHandle((HWND)lParam), CWnd::FromHandle((HWND)wParam));
      break;
    case AfxSig_vD:
      (this->*mmf.pfn_vD)(CDC::FromHandle((HDC)wParam));
      break;
    case AfxSig_vM:
      (this->*mmf.pfn_vM)(CMenu::FromHandle((HMENU)wParam));
      break;
    case AfxSig_vMwb:
      (this->*mmf.pfn_vMwb)(CMenu::FromHandle((HMENU)wParam), LOWORD(lParam), (BOOL)HIWORD(lParam));
      break;
    case AfxSig_vW:
      (this->*mmf.pfn_vW)(CWnd::FromHandle((HWND)wParam));
      break;
    case AfxSig_vWww:
      (this->*mmf.pfn_vWww)(CWnd::FromHandle((HWND)wParam), LOWORD(lParam), HIWORD(lParam));
      break;
    case AfxSig_vWp:
      {
      CPoint point((DWORD)lParam);
      (this->*mmf.pfn_vWp)(CWnd::FromHandle((HWND)wParam), point);
      break;
      }
    case AfxSig_vWh:
      (this->*mmf.pfn_vWh)(CWnd::FromHandle((HWND)wParam), (HANDLE)lParam);
      break;
    case AfxSig_vwW:
      (this->*mmf.pfn_vwW)((UINT)wParam, CWnd::FromHandle((HWND)lParam));
      break;
    case AfxSig_vwWb:
      (this->*mmf.pfn_vwWb)((UINT)(LOWORD(wParam)), CWnd::FromHandle((HWND)lParam), (BOOL)HIWORD(wParam));
      break;
    case AfxSig_vwwW:
      (this->*mmf.pfn_vwwW)(LOWORD(wParam), HIWORD(wParam), (CWnd*)CWnd::FromHandle((HWND)lParam));
      break;
    case AfxSig_vwwx:
      (this->*mmf.pfn_vwwx)((UINT)wParam, (UINT)lParam);
      break;
    case AfxSig_vs:
      (this->*mmf.pfn_vs)((LPTSTR)lParam);
      break;
    case AfxSig_vOWNER:
      (this->*mmf.pfn_vOWNER)((int)wParam, (LPTSTR)lParam);
      lResult = TRUE;
      break;
    case AfxSig_iis:
      lResult = (this->*mmf.pfn_iis)((int)wParam, (LPTSTR)lParam);
      break;
    case AfxSig_wp:
      {
      CPoint point((DWORD)lParam);
      lResult = (this->*mmf.pfn_wp)(point);
      break;
      }
    case AfxSig_wv: // AfxSig_bv, AfxSig_wv
      lResult = (this->*mmf.pfn_wv)();
      break;
    case AfxSig_vPOS:
      (this->*mmf.pfn_vPOS)((WINDOWPOS*)lParam);
      break;
    case AfxSig_vwp:
      {
      CPoint point((DWORD)lParam);
      (this->*mmf.pfn_vwp)((UINT)wParam, point);
      break;
      }
    case AfxSig_vwSIZING:
      (this->*mmf.pfn_vwl)(wParam, lParam);
      lResult = TRUE;
      break;
    case AfxSig_vwwh:
      (this->*mmf.pfn_vwwh)(LOWORD(wParam), HIWORD(wParam), (HANDLE)lParam);
      break;
    default:
      return FALSE;
    }
  }

LReturnTrue:
  if (pResult != NULL) *pResult = lResult;
  return TRUE;
  }

// CTestCmdUI: does a command still route to an enabled handler?
namespace
  {
  class CTestCmdUI : public CCmdUI
    {
    public:
      CTestCmdUI() { m_bEnabled = TRUE; }
      virtual void Enable(BOOL bOn) { m_bEnabled = bOn; m_bEnableChanged = TRUE; }
      virtual void SetCheck(int) {}
      virtual void SetRadio(BOOL) {}
      virtual void SetText(LPCTSTR) {}
      BOOL m_bEnabled;
    };
  }

BOOL CWnd::OnCommand(WPARAM wParam, LPARAM lParam)
  {
  UINT nID = LOWORD(wParam);
  HWND hWndCtrl = (HWND)lParam;
  int nCode = HIWORD(wParam);
  // default routing for command messages (through closure table)
  if (hWndCtrl == NULL)
    {
    // zero IDs for normal commands are not allowed
    if (nID == 0) return FALSE;
    // make sure command has not become disabled before routing
    CTestCmdUI state;
    state.m_nID = nID;
    OnCmdMsg(nID, (int)CN_UPDATE_COMMAND_UI, &state, NULL);
    if (!state.m_bEnabled) return TRUE;
    // menu or accelerator
    nCode = CN_COMMAND;
    }
  else
    {
    // control notification
    if (g_hLockout == m_hWnd) return TRUE; // locked out - ignore control notification
    // reflect notification to child window control
    if (ReflectLastMsg(hWndCtrl)) return TRUE; // eaten by child
    // zero IDs for normal commands are not allowed
    if (nID == 0) return FALSE;
    }
  return OnCmdMsg(nID, nCode, NULL, NULL);
  }

BOOL CWnd::OnNotify(WPARAM, LPARAM lParam, LRESULT *pResult)
  {
  NMHDR *pNMHDR = (NMHDR*)lParam;
  HWND hWndCtrl = pNMHDR->hwndFrom;
  // get the child ID from the window itself
  UINT nID = (UINT)::GetDlgCtrlID(hWndCtrl);
  int nCode = (int)pNMHDR->code;
  if (g_hLockout == m_hWnd) return TRUE; // locked out - ignore control notification
  // reflect notification to child window control
  if (ReflectLastMsg(hWndCtrl, pResult)) return TRUE; // eaten by child
  AFX_NOTIFY notify;
  notify.pResult = pResult;
  notify.pNMHDR = pNMHDR;
  return OnCmdMsg(nID, MAKELONG(nCode, WM_NOTIFY), &notify, NULL);
  }

BOOL CWnd::OnCmdMsg(UINT nID, int nCode, void *pExtra, AFX_CMDHANDLERINFO *pHandlerInfo)
  {
  return CCmdTarget::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
  }

BOOL PASCAL CWnd::ReflectLastMsg(HWND hWndChild, LRESULT *pResult)
  {
  CWnd *pWnd = CWnd::FromHandlePermanent(hWndChild);
  if (pWnd == NULL) return FALSE;
  // only OLE controls and permanent windows will get reflected msgs
  return pWnd->SendChildNotifyLastMsg(pResult);
  }

BOOL CWnd::SendChildNotifyLastMsg(LRESULT *pResult)
  {
  return OnChildNotify(g_lastSentMsg.message, g_lastSentMsg.wParam, g_lastSentMsg.lParam, pResult);
  }

BOOL CWnd::OnChildNotify(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT *pResult)
  {
  return ReflectChildNotify(uMsg, wParam, lParam, pResult);
  }

BOOL CWnd::ReflectChildNotify(UINT uMsg, WPARAM wParam, LPARAM lParam, LRESULT *pResult)
  {
  // Note: reflected messages are send directly to CWnd::OnWndMsg and
  // CWnd::OnCmdMsg for speed and because these messages are not routed by
  // normal OnCmdMsg routing (they are only dispatched)
  switch (uMsg)
    {
    // normal messages (just wParam, lParam through OnWndMsg)
    case WM_HSCROLL: case WM_VSCROLL: case WM_PARENTNOTIFY: case WM_DRAWITEM: case WM_MEASUREITEM:
    case WM_DELETEITEM: case WM_VKEYTOITEM: case WM_CHARTOITEM: case WM_COMPAREITEM:
      // reflect the message through the message map as WM_REFLECT_BASE+uMsg
      return CWnd::OnWndMsg(WM_REFLECT_BASE + uMsg, wParam, lParam, pResult);

    // special case for WM_COMMAND
    case WM_COMMAND:
      {
      // reflect the message through the message map as OCM_COMMAND
      int nCode = HIWORD(wParam);
      if (CWnd::OnCmdMsg(0, MAKELONG(nCode, WM_REFLECT_BASE + WM_COMMAND), NULL, NULL))
        {
        if (pResult != NULL) *pResult = 1;
        return TRUE;
        }
      break;
      }

    // special case for WM_NOTIFY
    case WM_NOTIFY:
      {
      // reflect the message through the message map as OCM_NOTIFY
      NMHDR *pNMHDR = (NMHDR*)lParam;
      int nCode = (int)pNMHDR->code;
      AFX_NOTIFY notify;
      notify.pResult = pResult;
      notify.pNMHDR = pNMHDR;
      return CWnd::OnCmdMsg(0, MAKELONG(nCode, WM_REFLECT_BASE + WM_NOTIFY), &notify, NULL);
      }

    // other special cases (WM_CTLCOLOR family)
    default:
      if (uMsg >= WM_CTLCOLORMSGBOX && uMsg <= WM_CTLCOLORSTATIC)
        {
        // fill in special struct for compatiblity with 16-bit WM_CTLCOLOR
        AFX_CTLCOLOR ctl;
        ctl.hDC = (HDC)wParam;
        ctl.nCtlType = uMsg - WM_CTLCOLORMSGBOX;
        ctl.hWnd = m_hWnd;
        // reflect the message through the message map as OCM_CTLCOLOR
        LRESULT lResult = 0;
        BOOL bResult = CWnd::OnWndMsg(WM_REFLECT_BASE + WM_CTLCOLOR, 0, (LPARAM)&ctl, &lResult);
        if ((HBRUSH)lResult == NULL) bResult = FALSE;
        if (bResult && pResult) *pResult = lResult;
        return bResult;
        }
      break;
    }
  return FALSE; // let the parent handle it
  }

HBRUSH CWnd::OnCtlColor(CDC*, CWnd *pWnd, UINT)
  {
  LRESULT lResult;
  if (pWnd->SendChildNotifyLastMsg(&lResult)) return (HBRUSH)lResult; // eat it
  return (HBRUSH)Default();
  }

void CWnd::OnDrawItem(int, LPDRAWITEMSTRUCT lpDrawItemStruct)
  {
  if (lpDrawItemStruct->CtlType == ODT_MENU)
    {
    // Port: owner-drawn menus are not used
    }
  else if (ReflectLastMsg(lpDrawItemStruct->hwndItem)) return; // eat it
  // not handled - do default
  Default();
  }

void CWnd::OnMeasureItem(int, LPMEASUREITEMSTRUCT lpMeasureItemStruct)
  {
  if (lpMeasureItemStruct->CtlType != ODT_MENU)
    {
    CWnd *pChild = GetDlgItem((int)lpMeasureItemStruct->CtlID);
    if (pChild != NULL && pChild->SendChildNotifyLastMsg()) return; // eaten by child
    }
  // not handled - do default
  Default();
  }

void CWnd::OnDeleteItem(int, LPDELETEITEMSTRUCT lpDeleteItemStruct)
  {
  if (ReflectLastMsg(lpDeleteItemStruct->hwndItem)) return; // eat it
  // not handled - do default
  Default();
  }

int CWnd::OnCompareItem(int, LPCOMPAREITEMSTRUCT lpCompareItemStruct)
  {
  LRESULT lResult;
  if (ReflectLastMsg(lpCompareItemStruct->hwndItem, &lResult)) return (int)lResult; // eat it
  // not handled - do default
  return (int)Default();
  }

BOOL PASCAL CWnd::GrayCtlColor(HDC hDC, HWND hWnd, UINT nCtlColor, HBRUSH hbrGray, COLORREF clrText)
  {
  if (hDC == NULL) return FALSE;
  if (hbrGray == NULL || nCtlColor == CTLCOLOR_EDIT || nCtlColor == CTLCOLOR_MSGBOX || nCtlColor == CTLCOLOR_SCROLLBAR)
    return FALSE;
  if (nCtlColor == CTLCOLOR_LISTBOX)
    {
    // only handle requests to draw the space between edit and drop button
    // in a drop-down combo (not a drop-down list)
    if (!AfxIsLiveWindow(hWnd) || !AfxStrEqualNoCase(hWnd->pClass->strName.c_str(), "ComboBox")
        || (hWnd->dwStyle & 0x0F) != CBS_DROPDOWN)
      return FALSE;
    }
  // set background color and return handle to brush
  LOGBRUSH logbrush;
  ::GetObject(hbrGray, sizeof(LOGBRUSH), (LPVOID)&logbrush);
  ::SetBkColor(hDC, logbrush.lbColor);
  if (clrText == (COLORREF)-1) clrText = AfxSysColorRef(COLOR_WINDOWTEXT); // normal text
  ::SetTextColor(hDC, clrText);
  return TRUE;
  }

// CWnd's own message map (MFC 4.2, the entries the port implements)
BEGIN_MESSAGE_MAP(CWnd, CCmdTarget)
  ON_WM_DRAWITEM()
  ON_WM_MEASUREITEM()
  ON_WM_CTLCOLOR()
  ON_WM_COMPAREITEM()
  ON_WM_DELETEITEM()
  ON_WM_NCDESTROY()
  ON_WM_SYSCOLORCHANGE()
  ON_WM_HELPINFO()
END_MESSAGE_MAP()
