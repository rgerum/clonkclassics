/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Main program entry point and engine start-up (Planet: C4Engine,
   C4Application and C4WinMain) */

/* 4.07: WinMain creates the 'Clonk 4 Engine' window and then calls
   ExecuteApplication whenever the message queue is empty. The game is
   paced by a 28 ms periodic multimedia timer whose callback sets GameGo;
   C4Game::Execute runs a frame only when it is set. The window procedure
   feeds key presses into C4Game::KeyDown, handles Esc (abort query), the
   game over message, the one-second WM_TIMER (C4Game::Sec1Timer) and the
   end of a song (MM_MCINOTIFY). The globals are defined in C4Globals.cpp.

   Port: the Win32 calls go to src/platform (PlatformSystem.h). main()
   (src/platform/main.cpp) calls WinMain; the SDL event pump calls
   C4WindowProc for the messages it makes from SDL events. */

#include <C4Include.h>
#include <DInputX.h>
#include <DSoundX.h>
#include <StdResStr.h>
#include <PlatformSDL.h>
#include <PlatformSystem.h>

static BOOL AppActive;  // 4.07: 0x49d86c (wParam of the last WM_ACTIVATEAPP; written, never read)
static WORD AbortKey;   // 4.07: 0x49d87c (the confirm key of the abort message)

// 4.07: 0x42e930 the critical timer's callback (not a TSV function)
static void CriticalTimerProc()
  {
  C4Game::SetGameGo();
  }

// 4.07: 0x42e940
BOOL C4Engine::SetCriticalTimer()
  {
  // Port: timeBeginPeriod(28) cannot fail
  CriticalTimerPeriod=TRUE;
  CriticalTimerID=PlatformTimeSetEvent(C4CriticalTimerDelay,&CriticalTimerProc); // timeSetEvent(28,28,proc,0,TIME_PERIODIC)
  return (CriticalTimerID!=0);
  }

// 4.07: 0x42e980
void C4Engine::CloseCriticalTimer()
  {
  if (CriticalTimerID) PlatformTimeKillEvent(CriticalTimerID);
  // Port: timeEndPeriod(28) if CriticalTimerPeriod
  }

// 4.07: 0x42e9b0
BOOL C4Engine::Init(HINSTANCE hInst, HWND hWnd, const char *szCmdLine)
  {
  // Fresh log
  EraseFile(C4Config::AtLogPath("Clonk4.log")); // Port: DeleteFile
  Log("RedWolf Design Clonk Engine");
  sprintf(OSTR,"Version: %d.%d%d",4,0,7);
  Log(OSTR);
  // Config
  Game.Config.Load();
  // Language module
  if (!SEqualNoCase(Game.Config.Language,"DE"))
    {
    sprintf(OSTR,"C4XLng%s.dll",Game.Config.Language);
    if (!(hLanguageModule=LoadResourceModule(C4Config::AtExePath(OSTR)))) // Port: LoadLibrary
      { SAppend(" Sprachmodul nicht gefunden.",OSTR); Log(OSTR); }
    else
      SetStringResource(hLanguageModule);
    }
  // One-second timer (WM_TIMER 1)
  if (!PlatformSetTimer(1,1000)) return FALSE; // Port: SetTimer(hWnd,1,1000,NULL)
  // Critical timer
  if (!SetCriticalTimer()) return FALSE;
  // DirectDraw
  if (!InitDirectDraw(hWnd,Game.Config.ResX,Game.Config.ResY)) return FALSE;
  if (Game.Config.RXFontName[0])
    InitFont(Game.Config.RXFontName,Game.Config.RXFontSize);
  // DirectInput
  if (!InitDirectInput(hInst,hWnd,Game.Config.ResX,Game.Config.ResY)) return FALSE;
  // DirectSound
  if (Game.Config.RXSound)
    if (!InitDirectSound(hWnd)) return FALSE;
  // Game
  return Game.Init(szCmdLine) ? TRUE : FALSE;
  }

// 4.07: 0x42eb30
void C4Engine::Clear()
  {
  Game.Clear();
  DeInitDirectSound();
  DeInitDirectInput();
  DeInitDirectDraw();
  CloseCriticalTimer();
  CloseLog(C4Config::AtLogPath("Clonk4.log"));
  Game.Config.Save();
  if (hLanguageModule) FreeResourceModule(hLanguageModule); // Port: FreeLibrary
  }

// 4.07: 0x42eb80 the window procedure (not a TSV function)
LRESULT C4WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
  {
  switch (uMsg)
    {
    case WM_DESTROY:
      C4Engine::Clear();
      PlatformPostQuitMessage(0);
      return 0;

    case WM_ACTIVATEAPP:
      AppActive=(BOOL)wParam;
      DirectInputSyncAcquire((BOOL)wParam);
      // Redraw a waiting message
      if (AppState==C4AS_AbortQuery)
        C4GraphicsSystem::ShowFullscreenMessage(LoadResStr(0x1770));
      if (AppState==C4AS_GameOver)
        C4GraphicsSystem::ShowFullscreenMessage(LoadResStr(0x1771));
      return 0;

    case WM_KEYDOWN:
      switch (AppState)
        {
        // Abort query: the confirm key ends the round, any other resumes
        case C4AS_AbortQuery:
          if (wParam==(WPARAM)(AbortKey & 0xffff))
            {
            if (Game.Record)
              { Game.RecordCommand("GameOver();"); Game.RecordCommand(NULL); }
            AppState=C4AS_Quit;
            Log(LoadResStr(0xbd5));
            WinMainExitCode=1;
            return 0;
            }
          AppState=C4AS_Running;
          return 0;
        // Game over message: any key quits
        case C4AS_GameOver:
          AppState=C4AS_Quit;
          return 0;
        default:
          // Esc: abort query
          if (wParam==0x1b) // VK_ESCAPE
            {
            if (Game.Config.EnableAbort)
              {
              // The character after '(' ('Y' in "Abort round? (Y/N)"), sign
              // extended to 16 bits (movsbw); it is compared with the virtual
              // key code, which is the capital letter
              AbortKey=(WORD)(short)C4GraphicsSystem::ShowFullscreenMessage(LoadResStr(0x1770));
              AppState=C4AS_AbortQuery;
              return 0;
              }
            return 0;
            }
          // Player controls (not while replaying)
          if (Game.Replay) return 0;
          C4Game::KeyDown((WORD)wParam);
          return 0;
        }

    case WM_TIMER:
      if (wParam==1) C4Game::Sec1Timer();
      return 0;

    case MM_MCINOTIFY:
      C4MusicSystem::NotifySuccess();
      return 0;
    }
  // Port: DefWindowProc
  return 0;
  }

// 4.07: 0x42e760
int WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, char *szCmdLine, int iCmdShow)
  {
  if (!InitApplication(hInst,iCmdShow,szCmdLine)) return 0;
  // Port: while (TRUE) { while (!PeekMessage(...)) ExecuteApplication();
  // if (!GetMessage(...)) break; TranslateMessage; DispatchMessage; }
  // The pump dispatches all pending messages to C4WindowProc; then the
  // queue is empty and ExecuteApplication runs.
  while (TRUE)
    {
    if (!PlatformPumpEvents()) break;
    ExecuteApplication();
    // Port: no busy wait while no frame is due
    if (!GameGo) PlatformIdle();
    }
  return WinMainExitCode;
  }

// 4.07: 0x42e7f0
BOOL InitApplication(HINSTANCE hInst, int iCmdShow, const char *szCmdLine)
  {
  // Port: RegisterClassEx('Clonk4Window', CS_DBLCLKS, the icon 0x65) and
  // CreateWindowEx(WS_EX_TOPMOST,'Clonk4Window','Clonk 4 Engine',WS_POPUP|WS_VISIBLE,...)
  HWND hWnd=PlatformCreateMainWindow("Clonk 4 Engine");
  hMainWindow=hWnd;
  if (!hWnd) return FALSE;
  PlatformSetMainWindowIcon(hInst,0x65);
  SetStringResource(hInst);
  // Port: ShowWindow(hWnd,iCmdShow), UpdateWindow, SetFocus
  PlatformShowCursor(FALSE);
  if (!C4Engine::Init(hInst,hWnd,szCmdLine))
    {
    C4Engine::Clear();
    return FALSE;
    }
  AppState=C4AS_Running;
  return TRUE;
  }

// 4.07: 0x42ed40
void ExecuteApplication()
  {
  switch (AppState)
    {
    case C4AS_None:
      break;
    case C4AS_Running:
      DirectInputCritical();
      // Execute the game; it returns TRUE when the round is over
      if (Game.Execute())
        {
        if (Game.Record)
          { Game.RecordCommand("GameOver();"); Game.RecordCommand(NULL); }
        C4GraphicsSystem::ShowFullscreenMessage(LoadResStr(0x1771));
        Log(LoadResStr(0xbd9));
        AppState=C4AS_GameOver;
        }
      break;
    case C4AS_Quit:
      C4Engine::Clear();
      PlatformPostQuitMessage(0);
      break;
    }
  }
