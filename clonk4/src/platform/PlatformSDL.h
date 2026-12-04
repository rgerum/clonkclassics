/* Port: the contract between the SDL2 back ends. In 4.07 the engine made a
   Win32 window (C4Engine/WinMain) and handed its HWND to DirectDraw,
   DirectInput and DirectSound. Here HWND is an opaque handle to the SDL
   window.

   Owners:
   - SdlVideo.cpp (graphics package): the window, the 8-bit surfaces and the
     palette, presenting the primary surface (PageFlip/Blt to primary).
   - SdlEvents.cpp, SdlAudio.cpp, main.cpp (input/sound/system package): the
     event pump, keyboard/joystick state for DInputX, the timer, audio for
     DSoundX/Midi, and main(), which replaces WinMain. */

#pragma once

#include <Platform.h>
#include <StdWindows.h>

// Graphics package: creates the main window (it is not yet shown in a
// display mode; InitDirectDraw sets the resolution). Returns NULL on failure.
HWND PlatformCreateMainWindow(const char *szTitle);
void PlatformDestroyMainWindow();

// Graphics package: sets the window icon (and on macOS the Dock icon) from
// icon group iIconId in the resources of hInst (LoadResourceModule), as
// 4.07's RegisterClassEx did with LoadIcon(hInst,MAKEINTRESOURCE(iIconId)).
void PlatformSetMainWindowIcon(HINSTANCE hInst, int iIconId);
// Graphics package: shows changes to the primary surface that are still
// waiting (drawing into the visible primary outside PageFlip is shown at
// most once per frame). The event pump calls it when it is idle, and with
// fRedraw on window events (resize, expose) to draw the picture again.
void PlatformVideoRefresh(BOOL fRedraw=FALSE);

// Input package: processes all pending SDL events. It updates the key and
// joystick state read by DInputX and forwards window and mouse events.
// Returns FALSE when the user closed the window (WM_QUIT).
BOOL PlatformPumpEvents();

// Input package: milliseconds since start (replaces timeGetTime).
DWORD PlatformGetTicks();

// Paths: the directory with the game data (original/ copies or
// CLONK4_DATA). The engine changes into it at start-up as 4.07 did into
// its install directory.
const char *PlatformDataPath();
