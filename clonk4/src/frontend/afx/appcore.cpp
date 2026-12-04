/* Port: CWinThread, CWinApp and the program start of MFC (package A) */

/* MFC 4.2's application object and message pump (AfxWinMain, AfxWinInit,
   CWinThread::Run/PumpMessage/PreTranslateMessage/OnIdle), the module
   state, the wait cursor, and WinHelp (Port: there is no help viewer).
   The profile functions of CWinApp and SetRegistryKey are package F's
   (registry.cpp), AfxFindResourceHandle too (kernel.cpp). */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

//==================================================================================
// Module state and globals
//==================================================================================

// Zero-initialized before the global CWinApp is constructed
static AFX_MODULE_STATE g_ModuleState;

AFX_MODULE_STATE *AFXAPI AfxGetModuleState()
  {
  return &g_ModuleState;
  }

CWinThread *AFXAPI AfxGetThread()
  {
  // One thread: the application
  return AfxGetApp();
  }

CWnd *AFXAPI AfxGetMainWnd()
  {
  CWinThread *pThread = AfxGetThread();
  return pThread != NULL ? pThread->GetMainWnd() : NULL;
  }

// AfxFindResourceHandle: package F (kernel.cpp)

void AFXAPI AfxEnableControlContainer()
  {
  // Port: no OLE controls
  }

BOOL AFXAPI AfxInitRichEdit()
  {
  // Port: the RICHEDIT class is the frontend's own (package B)
  return TRUE;
  }

// Port: there is no WinHelp; it opens nothing
BOOL WinHelp(HWND, LPCSTR lpszHelp, UINT uCommand, ULONG_PTR dwData)
  {
  if (uCommand != HELP_QUIT)
    fprintf(stderr, "[afx] WinHelp(%s, %u, %lu): no help viewer\n", lpszHelp ? lpszHelp : "", uCommand, (unsigned long)dwData);
  return TRUE;
  }

//==================================================================================
// CWinThread
//==================================================================================

CWinThread::CWinThread()
  {
  m_pMainWnd = NULL;
  m_pActiveWnd = NULL;
  m_bAutoDelete = TRUE;
  m_hThread = NULL;
  m_nThreadID = 0;
  memset(&m_msgCur, 0, sizeof(m_msgCur));
  m_ptCursorLast = CPoint(0, 0);
  m_nMsgLast = 0;
  }

CWinThread::~CWinThread()
  {
  }

BOOL CWinThread::PostThreadMessage(UINT message, WPARAM wParam, LPARAM lParam)
  {
  AfxPostMessage(NULL, message, wParam, lParam);
  return TRUE;
  }

BOOL CWinThread::InitInstance()
  {
  return FALSE; // by default don't enter run loop
  }

int CWinThread::Run()
  {
  // for tracking the idle time state
  BOOL bIdle = TRUE;
  LONG lIdleCount = 0;
  // acquire and dispatch messages until a WM_QUIT message is received.
  for (;;)
    {
    // phase1: check to see if we can do idle work
    while (bIdle && !::PeekMessage(&m_msgCur, NULL, 0, 0, PM_NOREMOVE))
      {
      // call OnIdle while in bIdle state
      if (!OnIdle(lIdleCount++)) bIdle = FALSE; // assume "no idle" state
      }
    // phase2: pump messages while available
    do
      {
      // pump message, but quit on WM_QUIT
      if (!PumpMessage()) return ExitInstance();
      // reset "no idle" state after pumping "normal" message
      if (IsIdleMessage(&m_msgCur))
        {
        bIdle = TRUE;
        lIdleCount = 0;
        }
      }
    while (::PeekMessage(&m_msgCur, NULL, 0, 0, PM_NOREMOVE));
    }
  }

// CWnd::WalkPreTranslateTree: from the target window up to hWndStop
static BOOL WalkPreTranslateTree(HWND hWndStop, MSG *pMsg)
  {
  for (HWND hWnd = pMsg->hwnd; hWnd != NULL; hWnd = ::GetParent(hWnd))
    {
    CWnd *pWnd = CWnd::FromHandlePermanent(hWnd);
    if (pWnd != NULL)
      {
      // target window is a C++ window
      if (pWnd->PreTranslateMessage(pMsg)) return TRUE; // trapped by target window (eg: accelerators)
      }
    // got to hWndStop window without interest
    if (hWnd == hWndStop) break;
    }
  return FALSE; // no special processing
  }

BOOL CWinThread::PreTranslateMessage(MSG *pMsg)
  {
  // walk from target to main window
  CWnd *pMainWnd = AfxGetMainWnd();
  if (WalkPreTranslateTree(pMainWnd->GetSafeHwnd(), pMsg)) return TRUE;
  // in case of modeless dialogs, last chance route through main window's accelerators
  if (pMainWnd != NULL && pMainWnd->m_hWnd != NULL && pMsg->hwnd != NULL)
    {
    CWnd *pWnd = CWnd::FromHandle(pMsg->hwnd);
    if (pWnd->GetTopLevelParent() != pMainWnd) return pMainWnd->PreTranslateMessage(pMsg);
    }
  return FALSE; // no special processing
  }

BOOL CWinThread::PumpMessage()
  {
  if (!::GetMessage(&m_msgCur, NULL, 0, 0)) return FALSE;
  // process this message
  if (m_msgCur.message != WM_KICKIDLE && !PreTranslateMessage(&m_msgCur))
    {
    ::TranslateMessage(&m_msgCur);
    ::DispatchMessage(&m_msgCur);
    }
  return TRUE;
  }

BOOL CWinThread::OnIdle(LONG lCount)
  {
  if (lCount <= 0)
    {
    // send WM_IDLEUPDATECMDUI to the main window
    CWnd *pMainWnd = m_pMainWnd;
    if (pMainWnd != NULL && pMainWnd->m_hWnd != NULL && pMainWnd->IsWindowVisible())
      {
      AfxCallWndProc(pMainWnd, pMainWnd->m_hWnd, WM_IDLEUPDATECMDUI, (WPARAM)TRUE, 0);
      pMainWnd->SendMessageToDescendants(WM_IDLEUPDATECMDUI, (WPARAM)TRUE, 0, TRUE, TRUE);
      }
    }
  else if (lCount >= 0)
    {
    // free temp maps
    CWnd::DeleteTempMap();
    CMenu::DeleteTempMap();
    CDC::DeleteTempMap();
    CGdiObject::DeleteTempMap();
    CImageList::DeleteTempMap();
    }
  return lCount < 0; // nothing more to do if lCount >= 0
  }

BOOL CWinThread::IsIdleMessage(MSG *pMsg)
  {
  // Return FALSE if the message just dispatched should _not_ cause OnIdle to be run
  if (pMsg->message == WM_MOUSEMOVE || pMsg->message == WM_NCMOUSEMOVE)
    {
    // mouse move at same position as last mouse move?
    if (m_ptCursorLast == pMsg->pt && pMsg->message == m_nMsgLast) return FALSE;
    m_ptCursorLast = pMsg->pt; // remember for next time
    m_nMsgLast = pMsg->message;
    return TRUE;
    }
  // WM_PAINT and WM_SYSTIMER (caret blink)
  return pMsg->message != WM_PAINT && pMsg->message != 0x0118;
  }

int CWinThread::ExitInstance()
  {
  return (int)m_msgCur.wParam;
  }

LRESULT CWinThread::ProcessWndProcException(CException*, const MSG*)
  {
  // Port: no exceptions
  return 0;
  }

BOOL CWinThread::ProcessMessageFilter(int, LPMSG)
  {
  return FALSE; // no help mode
  }

CWnd *CWinThread::GetMainWnd()
  {
  if (m_pActiveWnd != NULL) return m_pActiveWnd; // probably in-place active
  return m_pMainWnd;
  }

void CWinThread::Delete()
  {
  // delete thread if it is auto-deleting
  if (m_bAutoDelete) delete this;
  }

//==================================================================================
// CWinApp
//==================================================================================

CWinApp::CWinApp(LPCTSTR lpszAppName)
  {
  m_pszAppName = lpszAppName ? strdup(lpszAppName) : NULL;
  // initialize CWinThread and CWinApp state
  AfxGetModuleState()->m_pCurrentWinApp = this;
  // in non-running state until WinMain
  m_hInstance = NULL;
  m_hPrevInstance = NULL;
  m_lpCmdLine = NULL;
  m_nCmdShow = 0;
  m_pszHelpFilePath = NULL;
  m_pszProfileName = NULL;
  m_pszRegistryKey = NULL;
  m_pszExeName = NULL;
  m_pDocManager = NULL;
  // initialize wait cursor state
  m_nWaitCursorCount = 0;
  m_hcurWaitCursorRestore = NULL;
  m_dwPromptContext = 0;
  // other initialization
  m_bHelpMode = FALSE;
  }

CWinApp::~CWinApp()
  {
  AFX_MODULE_STATE *pModuleState = AfxGetModuleState();
  if (pModuleState->m_lpszCurrentAppName == m_pszAppName) pModuleState->m_lpszCurrentAppName = NULL;
  if (pModuleState->m_pCurrentWinApp == this) pModuleState->m_pCurrentWinApp = NULL;
  // free various strings allocated with strdup
  free((void*)m_pszAppName);
  free((void*)m_pszRegistryKey);
  free((void*)m_pszExeName);
  free((void*)m_pszProfileName);
  free((void*)m_pszHelpFilePath);
  }

HCURSOR CWinApp::LoadCursor(LPCTSTR lpszResourceName) const
  {
  return ::LoadCursor(AfxFindResourceHandle(lpszResourceName, RT_GROUP_CURSOR), lpszResourceName);
  }

HCURSOR CWinApp::LoadCursor(UINT nIDResource) const
  {
  return ::LoadCursor(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_GROUP_CURSOR), MAKEINTRESOURCE(nIDResource));
  }

HICON CWinApp::LoadIcon(LPCTSTR lpszResourceName) const
  {
  return ::LoadIcon(AfxFindResourceHandle(lpszResourceName, RT_GROUP_ICON), lpszResourceName);
  }

HICON CWinApp::LoadIcon(UINT nIDResource) const
  {
  return ::LoadIcon(AfxFindResourceHandle(MAKEINTRESOURCE(nIDResource), RT_GROUP_ICON), MAKEINTRESOURCE(nIDResource));
  }

BOOL CWinApp::InitApplication()
  {
  return TRUE;
  }

BOOL CWinApp::SaveAllModified()
  {
  return TRUE; // no documents
  }

void CWinApp::AddToRecentFileList(LPCTSTR)
  {
  // Port: no MRU list
  }

void *CWinApp::OpenDocumentFile(LPCTSTR)
  {
  return NULL; // no documents
  }

void CWinApp::DoWaitCursor(int nCode)
  {
  // 0 => restore, 1=> begin, -1=> end
  m_nWaitCursorCount += nCode;
  if (m_nWaitCursorCount > 0)
    {
    HCURSOR hcurPrev = ::SetCursor(::LoadCursor(NULL, IDC_WAIT));
    if (nCode > 0 && m_nWaitCursorCount == 1) m_hcurWaitCursorRestore = hcurPrev;
    }
  else
    {
    // turn everything off
    m_nWaitCursorCount = 0; // prevent underflow
    ::SetCursor(m_hcurWaitCursorRestore);
    }
  AfxUpdateCursor();
  }

BOOL CWinApp::OnDDECommand(LPTSTR)
  {
  return FALSE; // Port: no DDE
  }

void CWinApp::WinHelp(DWORD_PTR dwData, UINT nCmd)
  {
  // Port: no help viewer
  CWnd *pMainWnd = AfxGetMainWnd();
  ::WinHelp(pMainWnd->GetSafeHwnd(), m_pszHelpFilePath, nCmd, dwData);
  }

BOOL CWinApp::InitInstance()
  {
  return TRUE;
  }

int CWinApp::ExitInstance()
  {
  return (int)m_msgCur.wParam; // returns the value from PostQuitMessage
  }

int CWinApp::Run()
  {
  return CWinThread::Run();
  }

BOOL CWinApp::OnIdle(LONG lCount)
  {
  if (lCount <= 0) CWinThread::OnIdle(lCount);
  else if (lCount == 1) CWinThread::OnIdle(lCount);
  return lCount < 1; // more to do if lCount < 1
  }

void CWinApp::OnAppExit()
  {
  // same as double-clicking on main window close box
  if (m_pMainWnd != NULL) m_pMainWnd->SendMessage(WM_CLOSE);
  }

void CWinApp::OnHelp()
  {
  // Port: no help viewer
  if (m_dwPromptContext != 0) WinHelp(m_dwPromptContext);
  else WinHelp(0L, HELP_CONTENTS);
  }

void CWinApp::OnHelpIndex()
  {
  WinHelp(0L, HELP_INDEX);
  }

void CWinApp::OnHelpFinder()
  {
  WinHelp(0L, HELP_FINDER);
  }

void CWinApp::OnHelpUsing()
  {
  WinHelp(0L, HELP_HELPONHELP);
  }

void CWinApp::OnContextHelp()
  {
  // Port: no help mode
  }

// SetRegistryKey: package F (registry.cpp), with the profile functions

void CWinApp::LoadStdProfileSettings(UINT)
  {
  // Port: no MRU list and no print preview settings
  }

void CWinApp::SetDialogBkColor(COLORREF clrCtlBk, COLORREF clrCtlText)
  {
  AfxSetDialogBkColor(clrCtlBk, clrCtlText);
  }

BEGIN_MESSAGE_MAP(CWinApp, CCmdTarget)
  ON_COMMAND(ID_APP_EXIT, OnAppExit)
END_MESSAGE_MAP()

//==================================================================================
// Start and end
//==================================================================================

// CWinApp::SetCurrentHandles: the exe name, the app name (AFX_IDS_APP_TITLE),
// the help file and the profile name
static void SetCurrentHandles(CWinApp *pApp)
  {
  char szBuff[_MAX_PATH];
  if (!::GetModuleFileName(pApp->m_hInstance, szBuff, _MAX_PATH)) strcpy(szBuff, "Clonk4.exe");
  char *lpszExt = strrchr(szBuff, '.');
  if (!lpszExt) lpszExt = szBuff + strlen(szBuff);
  *lpszExt = 0; // no suffix
  const char *szFile = strrchr(szBuff, '\\');
  if (!szFile) szFile = strrchr(szBuff, '/');
  szFile = szFile ? szFile + 1 : szBuff;
  char szExeName[_MAX_PATH];
  strncpy(szExeName, szFile, sizeof(szExeName) - 5);
  szExeName[sizeof(szExeName) - 5] = 0;
  if (pApp->m_pszExeName == NULL) pApp->m_pszExeName = strdup(szExeName); // save non-localized name
  // m_pszAppName is the name used to present to the user
  if (pApp->m_pszAppName == NULL)
    {
    char szTitle[256];
    if (::LoadString(AfxGetResourceHandle(), AFX_IDS_APP_TITLE, szTitle, sizeof(szTitle)) != 0) pApp->m_pszAppName = strdup(szTitle);
    else pApp->m_pszAppName = strdup(pApp->m_pszExeName);
    }
  AfxGetModuleState()->m_lpszCurrentAppName = pApp->m_pszAppName;
  // get path of .HLP file
  if (pApp->m_pszHelpFilePath == NULL)
    {
    strcpy(lpszExt, ".HLP");
    pApp->m_pszHelpFilePath = strdup(szBuff);
    *lpszExt = 0;
    }
  if (pApp->m_pszProfileName == NULL)
    {
    strcat(szExeName, ".INI");
    pApp->m_pszProfileName = strdup(szExeName);
    }
  }

BOOL AFXAPI AfxWinInit(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow)
  {
  // set resource handles
  AFX_MODULE_STATE *pModuleState = AfxGetModuleState();
  pModuleState->m_hCurrentInstanceHandle = hInstance;
  pModuleState->m_hCurrentResourceHandle = hInstance;
  // Port: the window classes of USER and comctl32
  AfxRegisterStandardClasses();
  AfxRegisterCommonControls();
  // fill in the initial state for the application
  CWinApp *pApp = AfxGetApp();
  if (pApp != NULL)
    {
    pApp->m_hInstance = hInstance;
    pApp->m_hPrevInstance = hPrevInstance;
    pApp->m_lpCmdLine = lpCmdLine;
    pApp->m_nCmdShow = nCmdShow;
    SetCurrentHandles(pApp);
    }
  return TRUE;
  }

int AFXAPI AfxWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPTSTR lpCmdLine, int nCmdShow)
  {
  int nReturnCode = -1;
  CWinThread *pThread = AfxGetThread();
  CWinApp *pApp = AfxGetApp();
  // AFX internal initialization
  if (!AfxWinInit(hInstance, hPrevInstance, lpCmdLine, nCmdShow)) goto InitFailure;
  // App global initializations (rare)
  if (pApp != NULL && !pApp->InitApplication()) goto InitFailure;
  if (!pThread) goto InitFailure;
  // Perform specific initializations
  if (!pThread->InitInstance())
    {
    if (pThread->m_pMainWnd != NULL) pThread->m_pMainWnd->DestroyWindow();
    nReturnCode = pThread->ExitInstance();
    goto InitFailure;
    }
  nReturnCode = pThread->Run();
InitFailure:
  AfxWinTerm();
  return nReturnCode;
  }

void AFXAPI AfxWinTerm()
  {
  // Port: the windows that are left go, then the temporary objects
  std::vector<HWND> v = AfxTopLevelWindows();
  for (auto it = v.rbegin(); it != v.rend(); ++it)
    if (AfxIsLiveWindow(*it)) DestroyWindow(*it);
  CWnd::DeleteTempMap();
  CMenu::DeleteTempMap();
  CDC::DeleteTempMap();
  CGdiObject::DeleteTempMap();
  CImageList::DeleteTempMap();
  }
