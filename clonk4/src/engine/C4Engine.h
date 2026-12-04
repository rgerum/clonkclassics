/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Main program entry point and engine start-up (Planet: C4Engine,
   C4Application and C4WinMain) */

/* 4.07: WinMain registers the window class 'Clonk4Window', creates the
   'Clonk 4 Engine' window and then calls ExecuteApplication whenever the
   message queue is empty. Each call runs one C4Game::Execute; the game
   itself is paced by a 28 ms multimedia timer (SetCriticalTimer) whose
   callback (0x42e930, not a separate TSV function) sets Game's GameGo flag.
   The window procedure (0x42eb80) forwards key presses to C4Game::KeyDown
   and handles the 1-second timer (C4Game::Sec1Timer) and MCI notification.
   C4Engine has no instance: its functions are cdecl and use the globals
   below, so they are static members here.

   Port: WinMain and the window procedure are replaced by the SDL main loop
   in src/platform; they keep their 4.07 roles. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>
#include <StdDDraw.h> // Port: HWND, HINSTANCE, HMODULE

// Application run state (AppState)
const int C4AS_None     = 0,
          C4AS_Running  = 1, // ExecuteApplication runs the game
          C4AS_Quit     = 2, // clear the engine and quit
          C4AS_AbortQuery = 3, // Esc pressed: abort message shown, waiting for the confirm key
          C4AS_GameOver = 4; // game over message shown, waiting for the player

const int C4CriticalTimerDelay = 28; // ms (timeBeginPeriod/timeSetEvent 0x1c)

class C4Engine
  {
  public:
    static BOOL SetCriticalTimer(); // 4.07: 0x42e940
    static void CloseCriticalTimer(); // 4.07: 0x42e980
    // 4.07: deletes the old log, loads the config, loads the language DLL,
    // starts the timers, DirectDraw, DirectInput, DirectSound and
    // C4Game::Init(szCmdLine).
    static BOOL Init(HINSTANCE hInst, HWND hWnd, const char *szCmdLine); // 4.07: 0x42e9b0
    static void Clear(); // 4.07: 0x42eb30
  };

extern int WinMainExitCode;     // 4.07: 0x447050 (WinMain's return value)
extern HWND hMainWindow;        // 4.07: 0x49d864 (also the PlayMidi notification target)
extern int AppState;            // 4.07: 0x49d868 (C4AS_*)
extern HMODULE hLanguageModule; // 4.07: 0x49d870 (C4XLng%s.dll; not loaded for "DE")
extern UINT CriticalTimerID;    // 4.07: 0x49d874 (timeSetEvent)
extern BOOL CriticalTimerPeriod;// 4.07: 0x49d878 (timeBeginPeriod succeeded)
// 0x49d86c (WM_ACTIVATEAPP's wParam) and 0x49d87c (the confirm key of the
// abort message) are file statics of C4Engine.cpp.

int WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, char *szCmdLine, int iCmdShow); // 4.07: 0x42e760
BOOL InitApplication(HINSTANCE hInst, int iCmdShow, const char *szCmdLine); // 4.07: 0x42e7f0
void ExecuteApplication(); // 4.07: 0x42ed40
