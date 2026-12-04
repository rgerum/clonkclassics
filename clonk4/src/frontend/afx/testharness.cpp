/* Port: the frontend's test harness (CLONK4FE_TEST_SCRIPT) */

/* A script of commands that drive the frontend headless (afxwnd_impl.h
   "Test harness", docs/frontend/AFX.md):

     CLONK4FE_TEST_SCRIPT="wait:500ms;shot:main.bmp;click:120,80;wait:3f;key:Escape;quit"

   Commands are separated by ';' or line ends ("\;" is a literal ';'); a
   script that starts with '@' is read from that file, where lines starting
   with '#' are comments. The commands:
     click:X,Y  rclick:X,Y  dblclick:X,Y  move:X,Y   mouse at SDL window coordinates
     key:NAME   an SDL key name ("Return", "Escape", "Tab", "A", "F1" ...);
                "alt+F", "shift+Tab", "ctrl+A" hold the modifiers
     text:STRING (also type:STRING)  typed text (UTF-8)
     wait:Nms   wait:N   wait:Nf   milliseconds, or presented frames
     shot:FILE.bmp   a screenshot of the SDL window (24-bit BMP); relative
                     names are relative to the directory the frontend was
                     started in (PWD)
     log:TEXT   prints "[test] TEXT"
     dump       prints the tree of visible windows
     close      an SDL_QUIT event, as the window's close button or Cmd+Q
     quit       WM_CLOSE to every top-level window (top first), then exit(0)
   The commands run whenever the frontend waits for messages (also inside
   modal loops). Every command is logged as "[test] ..." on stdout.

   Relative paths (screenshots, @script, CLONK4FE_CONFIG, CLONK4_CONFIG_DIR)
   are relative to the directory the frontend was started in.

   Configuration for tests:
   - CLONK4_CONFIG_DIR: where Clonk4.ini (StdRegistry) and the lock files
     go. While a script runs and it is not set, the harness makes a fresh
     temporary directory, so that tests never read or change the user's
     settings.
   - CLONK4FE_CONFIG=FILE: copied to <config dir>/Clonk4.ini before the
     frontend starts (a defined configuration for a test).
   - CLONK4FE_TEST_TIMEOUT=SECONDS (default 120): the harness exits with
     code 1 when the script has not finished by then. */

#include "stdafx.h"
#include "afxwnd_impl.h"

#include <SDL.h>

#include <string>
#include <vector>
#include <sys/stat.h>
#include <unistd.h>

namespace
  {
  struct TestCommand
    {
    std::string strName, strArg;
    };

  struct TestState
    {
    BOOL fActive;
    std::vector<TestCommand> Commands;
    size_t iNext;
    // Waiting
    BOOL fWaiting;
    Uint32 dwWaitUntil;       // ticks (wait:ms)
    DWORD dwWaitFrame;        // frame count (wait:f)
    BOOL fWaitFrames;
    // Start directory for relative screenshot names
    std::string strStartDir;
    Uint32 dwStartTicks, dwTimeout;
    BOOL fQuitting;
    Uint32 dwQuitTicks;
    BOOL fInStep;
    // Modifiers of the last key command, released once the key was processed
    std::vector<SDL_Keycode> PendingModUps;
    } Test;

  void TestLog(const char *szFormat, ...)
    {
    va_list args;
    va_start(args, szFormat);
    printf("[test] ");
    vprintf(szFormat, args);
    printf("\n");
    fflush(stdout);
    va_end(args);
    }

  // Splits a script into commands at ';' and line ends
  void ParseScript(const std::string &strScript, std::vector<TestCommand> &Commands)
    {
    std::vector<std::string> Parts;
    std::string strCur;
    for (size_t i = 0; i < strScript.size(); i++)
      {
      char c = strScript[i];
      if (c == '\\' && i+1 < strScript.size() && strScript[i+1] == ';') { strCur += ';'; i++; continue; }
      if (c == ';' || c == '\n' || c == '\r') { Parts.push_back(strCur); strCur.clear(); continue; }
      strCur += c;
      }
    Parts.push_back(strCur);
    for (std::string strPart : Parts)
      {
      // trim
      while (!strPart.empty() && (strPart[0] == ' ' || strPart[0] == '\t')) strPart.erase(0, 1);
      while (!strPart.empty() && (strPart.back() == ' ' || strPart.back() == '\t')) strPart.pop_back();
      if (strPart.empty() || strPart[0] == '#') continue;
      TestCommand cmd;
      size_t iColon = strPart.find(':');
      if (iColon == std::string::npos) cmd.strName = strPart;
      else { cmd.strName = strPart.substr(0, iColon); cmd.strArg = strPart.substr(iColon+1); }
      for (char &c : cmd.strName) c = (char)tolower((unsigned char)c);
      Commands.push_back(cmd);
      }
    }

  BOOL ParsePoint(const std::string &strArg, int &x, int &y)
    {
    return sscanf(strArg.c_str(), "%d,%d", &x, &y) == 2;
    }

  // mkdir -p
  void MakeDirs(const std::string &strDir)
    {
    std::string strPath;
    for (size_t i = 0; i < strDir.size(); i++)
      {
      strPath += strDir[i];
      if ((strDir[i] == '/' && i > 0) || i+1 == strDir.size())
        mkdir(strPath.c_str(), 0777);
      }
    }

  BOOL CopyFileData(const char *szFrom, const char *szTo)
    {
    FILE *fhIn = fopen(szFrom, "rb");
    if (!fhIn) return FALSE;
    FILE *fhOut = fopen(szTo, "wb");
    if (!fhOut) { fclose(fhIn); return FALSE; }
    char buf[8192]; size_t n;
    while ((n = fread(buf, 1, sizeof(buf), fhIn)) > 0) fwrite(buf, 1, n, fhOut);
    fclose(fhIn);
    return fclose(fhOut) == 0;
    }

  // An SDL key name, with "alt+", "shift+" and "ctrl+" modifiers
  void InjectKey(const std::string &strName)
    {
    SDL_Keycode key = SDL_GetKeyFromName(strName.c_str());
    if (key != SDLK_UNKNOWN || strName.find('+') == std::string::npos || strName.size() < 2)
      {
      if (key == SDLK_UNKNOWN) { TestLog("unknown key: %s", strName.c_str()); return; }
      AfxInjectKey(key, TRUE);
      AfxInjectKey(key, FALSE);
      return;
      }
    // Modifiers
    std::vector<SDL_Keycode> Mods;
    std::string strRest = strName;
    size_t iPlus;
    while ((iPlus = strRest.find('+')) != std::string::npos && iPlus+1 < strRest.size())
      {
      std::string strMod = strRest.substr(0, iPlus);
      for (char &c : strMod) c = (char)tolower((unsigned char)c);
      if (strMod == "alt") Mods.push_back(SDLK_LALT);
      else if (strMod == "shift") Mods.push_back(SDLK_LSHIFT);
      else if (strMod == "ctrl" || strMod == "control") Mods.push_back(SDLK_LCTRL);
      else break;
      strRest = strRest.substr(iPlus+1);
      }
    key = SDL_GetKeyFromName(strRest.c_str());
    if (key == SDLK_UNKNOWN) { TestLog("unknown key: %s", strName.c_str()); return; }
    for (SDL_Keycode mod : Mods) AfxInjectKey(mod, TRUE);
    AfxInjectKey(key, TRUE);
    AfxInjectKey(key, FALSE);
    // The modifiers stay down until the key messages were processed (the
    // next step runs when the queue is empty): code like MFC's
    // CPropertySheet::PreTranslateMessage asks GetAsyncKeyState(VK_CONTROL)
    // while it handles the key
    for (size_t i = Mods.size(); i-- > 0; ) Test.PendingModUps.push_back(Mods[i]);
    }

  // The window tree (dump command): class, ID, style, rect, text
  void DumpWindow(HWND hWnd, int iDepth)
    {
    TestLog("%*s%p %s id=%d style=%08x%s%s (%d,%d,%d,%d) '%s'", iDepth*2, "", (void*)hWnd,
            hWnd->pClass ? hWnd->pClass->strName.c_str() : "?", (int)hWnd->nID, (unsigned)hWnd->dwStyle,
            (hWnd->dwStyle & WS_VISIBLE) ? "" : " hidden", (hWnd->dwStyle & WS_DISABLED) ? " disabled" : "",
            (int)hWnd->rcWindow.left, (int)hWnd->rcWindow.top, (int)hWnd->rcWindow.right, (int)hWnd->rcWindow.bottom,
            hWnd->strText.c_str());
    for (HWND hChild : hWnd->Children)
      if (hChild->dwStyle & WS_VISIBLE || iDepth < 1) DumpWindow(hChild, iDepth+1);
    }

  // A path relative to the start directory
  std::string StartPath(const char *szPath)
    {
    if (!szPath || szPath[0] == '/') return szPath ? szPath : "";
    return Test.strStartDir + "/" + szPath;
    }

  void TestExit(int iCode)
    {
    TestLog("exit %d", iCode);
    fflush(stdout);
    exit(iCode);
    }
  }

BOOL AfxTestInit()
  {
  Test.fActive = FALSE;
  Test.iNext = 0;
  Test.fWaiting = FALSE;
  Test.fQuitting = FALSE;
  Test.fInStep = FALSE;
  const char *szScript = getenv("CLONK4FE_TEST_SCRIPT");
  // The directory the frontend was started in: AfxPortMain changes into the
  // data directory first, the shell's PWD still names the start directory
  char szCwd[4096];
  const char *szPWD = getenv("PWD");
  if (szPWD && szPWD[0] == '/') Test.strStartDir = szPWD;
  else Test.strStartDir = getcwd(szCwd, sizeof(szCwd)) ? szCwd : ".";
  // A relative CLONK4_CONFIG_DIR means the start directory too (before
  // anything asked PlatformConfigPath)
  const char *szConfigDir = getenv("CLONK4_CONFIG_DIR");
  if (szConfigDir && *szConfigDir && szConfigDir[0] != '/')
    {
    setenv("CLONK4_CONFIG_DIR", StartPath(szConfigDir).c_str(), 1);
    szConfigDir = getenv("CLONK4_CONFIG_DIR");
    }
  // The configuration directory for tests: never the user's own settings
  if (szScript && *szScript && (!szConfigDir || !*szConfigDir))
    {
    std::string strTemplate = (getenv("TMPDIR") && *getenv("TMPDIR")) ? getenv("TMPDIR") : "/tmp";
    if (strTemplate.back() != '/') strTemplate += '/';
    strTemplate += "clonk4fe-test-XXXXXX";
    std::vector<char> szTemplate(strTemplate.begin(), strTemplate.end());
    szTemplate.push_back(0);
    if (mkdtemp(&szTemplate[0]))
      {
      setenv("CLONK4_CONFIG_DIR", &szTemplate[0], 1);
      szConfigDir = getenv("CLONK4_CONFIG_DIR");
      }
    }
  if (szConfigDir && *szConfigDir)
    MakeDirs(szConfigDir);
  // A preset Clonk4.ini
  const char *szConfig = getenv("CLONK4FE_CONFIG");
  if (szConfig && *szConfig && szConfigDir && *szConfigDir)
    {
    std::string strTarget = szConfigDir;
    if (strTarget.back() != '/') strTarget += '/';
    strTarget += "Clonk4.ini";
    if (!CopyFileData(StartPath(szConfig).c_str(), strTarget.c_str()))
      fprintf(stderr, "[test] cannot copy CLONK4FE_CONFIG %s to %s\n", szConfig, strTarget.c_str());
    }
  if (!szScript || !*szScript)
    return FALSE;
  std::string strScript = szScript;
  if (strScript[0] == '@')
    {
    FILE *fh = fopen(StartPath(strScript.c_str()+1).c_str(), "rb");
    if (!fh) { fprintf(stderr, "[test] cannot read script %s\n", strScript.c_str()+1); return FALSE; }
    strScript.clear();
    char buf[4096]; size_t n;
    while ((n = fread(buf, 1, sizeof(buf), fh)) > 0) strScript.append(buf, n);
    fclose(fh);
    }
  ParseScript(strScript, Test.Commands);
  Test.fActive = TRUE;
  Test.dwStartTicks = SDL_GetTicks();
  const char *szTimeout = getenv("CLONK4FE_TEST_TIMEOUT");
  Test.dwTimeout = (szTimeout && atoi(szTimeout) > 0) ? (Uint32)atoi(szTimeout) * 1000 : 120000;
  TestLog("script: %d commands, config %s", (int)Test.Commands.size(), szConfigDir ? szConfigDir : "(default)");
  return TRUE;
  }

BOOL AfxTestActive()
  {
  return Test.fActive;
  }

BOOL AfxTestStep()
  {
  if (!Test.fActive || Test.fInStep) return FALSE;
  Uint32 dwNow = SDL_GetTicks();
  // Timeout
  if (dwNow - Test.dwStartTicks > Test.dwTimeout)
    {
    TestLog("timeout after %u s (command %d of %d)", (unsigned)(Test.dwTimeout/1000), (int)Test.iNext, (int)Test.Commands.size());
    TestExit(1);
    }
  // quit: the windows were asked to close; the app did not end by itself
  if (Test.fQuitting)
    {
    if (dwNow - Test.dwQuitTicks > 2000) TestExit(0);
    return FALSE;
    }
  // Release the modifiers of the last key command
  if (!Test.PendingModUps.empty())
    {
    for (SDL_Keycode mod : Test.PendingModUps) AfxInjectKey(mod, FALSE);
    Test.PendingModUps.clear();
    return TRUE;
    }
  // Waiting
  if (Test.fWaiting)
    {
    if (Test.fWaitFrames)
      {
      // Frames are presented only when something changed: a still screen
      // counts a frame every 50 ms
      if (AfxGetFrameCount() < Test.dwWaitFrame && (Sint32)(dwNow - Test.dwWaitUntil) < 0) return FALSE;
      }
    else if ((Sint32)(dwNow - Test.dwWaitUntil) < 0)
      return FALSE;
    Test.fWaiting = FALSE;
    }
  Test.fInStep = TRUE;
  BOOL fInjected = FALSE;
  // Run commands until one injects input or waits
  while (!fInjected && !Test.fWaiting && Test.iNext < Test.Commands.size())
    {
    const TestCommand &cmd = Test.Commands[Test.iNext++];
    int x, y;
    if (cmd.strName == "click" || cmd.strName == "rclick" || cmd.strName == "dblclick" || cmd.strName == "move")
      {
      if (!ParsePoint(cmd.strArg, x, y)) { TestLog("bad point: %s:%s", cmd.strName.c_str(), cmd.strArg.c_str()); continue; }
      TestLog("%s %d,%d", cmd.strName.c_str(), x, y);
      AfxInjectMouse(WM_MOUSEMOVE, x, y);
      if (cmd.strName == "click")
        { AfxInjectMouse(WM_LBUTTONDOWN, x, y); AfxInjectMouse(WM_LBUTTONUP, x, y); }
      else if (cmd.strName == "rclick")
        { AfxInjectMouse(WM_RBUTTONDOWN, x, y); AfxInjectMouse(WM_RBUTTONUP, x, y); }
      else if (cmd.strName == "dblclick")
        {
        AfxInjectMouse(WM_LBUTTONDOWN, x, y); AfxInjectMouse(WM_LBUTTONUP, x, y);
        AfxInjectMouse(WM_LBUTTONDOWN, x, y); AfxInjectMouse(WM_LBUTTONUP, x, y);
        }
      fInjected = TRUE;
      }
    else if (cmd.strName == "key")
      {
      TestLog("key %s", cmd.strArg.c_str());
      InjectKey(cmd.strArg);
      fInjected = TRUE;
      }
    else if (cmd.strName == "text" || cmd.strName == "type")
      {
      TestLog("text %s", cmd.strArg.c_str());
      AfxInjectText(cmd.strArg.c_str());
      fInjected = TRUE;
      }
    else if (cmd.strName == "wait")
      {
      int iValue = atoi(cmd.strArg.c_str());
      Test.fWaiting = TRUE;
      if (!cmd.strArg.empty() && (cmd.strArg.back() == 'f' || cmd.strArg.back() == 'F'))
        {
        Test.fWaitFrames = TRUE;
        Test.dwWaitFrame = AfxGetFrameCount() + iValue;
        Test.dwWaitUntil = dwNow + 50 * iValue;
        }
      else
        {
        Test.fWaitFrames = FALSE;
        Test.dwWaitUntil = dwNow + iValue;
        }
      TestLog("wait %s", cmd.strArg.c_str());
      }
    else if (cmd.strName == "shot")
      {
      std::string strFile = StartPath(cmd.strArg.c_str());
      // Everything up to date on the screen first
      AfxPaintPending();
      AfxPresent(TRUE);
      if (AfxSaveScreenshot(strFile.c_str()))
        TestLog("shot %s", cmd.strArg.c_str());
      else
        TestLog("shot %s failed", cmd.strArg.c_str());
      }
    else if (cmd.strName == "close")
      {
      TestLog("close");
      SDL_Event ev;
      memset(&ev, 0, sizeof(ev));
      ev.type = SDL_QUIT;
      SDL_PushEvent(&ev);
      fInjected = TRUE;
      }
    else if (cmd.strName == "dump")
      {
      // The visible windows (and the hidden children of top-level windows)
      for (HWND hWnd : AfxTopLevelWindows())
        if (hWnd->dwStyle & WS_VISIBLE) DumpWindow(hWnd, 0);
      }
    else if (cmd.strName == "log")
      TestLog("%s", cmd.strArg.c_str());
    else if (cmd.strName == "quit")
      {
      TestLog("quit");
      Test.fQuitting = TRUE;
      Test.dwQuitTicks = dwNow;
      // WM_CLOSE to every top-level window, top first (modal dialogs end
      // with IDCANCEL, then the main dialog)
      std::vector<HWND> Windows = AfxTopLevelWindows();
      for (size_t i = Windows.size(); i-- > 0; )
        {
        HWND hWnd = Windows[i];
        // The window may be gone after closing an earlier one
        std::vector<HWND> &Current = AfxTopLevelWindows();
        BOOL fExists = FALSE;
        for (HWND h : Current) if (h == hWnd) fExists = TRUE;
        if (fExists && ::IsWindow(hWnd))
          ::PostMessage(hWnd, WM_CLOSE, 0, 0);
        }
      fInjected = TRUE;
      break;
      }
    else
      TestLog("unknown command: %s", cmd.strName.c_str());
    }
  Test.fInStep = FALSE;
  return fInjected;
  }
