/* Port: the SDL2 back end of the input, sound and system package (DInputX,
   DSoundX, Midi, StdJoystick, StdRegistry, C4Engine). The 4.07 code calls
   these where it called Win32, DirectInput, DirectSound and MCI; the
   functions keep the Win32 semantics that the callers rely on.

   Owners: SdlEvents.cpp (event pump, window messages, timers, mouse,
   joystick, config path), SdlAudio.cpp (DirectSound buffers, the mixer,
   MIDI playback), main.cpp (main, PlatformDataPath). */

#pragma once

#include <Platform.h>
#include <StdWindows.h>

//------------------------------- Window messages ---------------------------------

typedef uintptr_t WPARAM;
typedef intptr_t  LPARAM;
typedef intptr_t  LRESULT;

// The messages the 4.07 window procedure handles (WinUser.h, MMSystem.h)
#define WM_DESTROY      0x0002
#define WM_ACTIVATEAPP  0x001C
#define WM_KEYDOWN      0x0100
#define WM_TIMER        0x0113
#define MM_MCINOTIFY    0x03B9

// The 4.07 window procedure (C4Engine.cpp, 4.07: 0x42eb80). The event pump
// calls it for every message it makes out of an SDL event.
LRESULT C4WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

// PostQuitMessage: the next PlatformPumpEvents returns FALSE.
void PlatformPostQuitMessage(int iExitCode);
// ShowCursor
void PlatformShowCursor(BOOL fShow);
// Port: the 4.07 loop spun on PeekMessage; this sleeps a millisecond
// while there is nothing to do.
void PlatformIdle();

//------------------------------------ Timers -------------------------------------

// SetTimer/KillTimer: WM_TIMER with wParam=uID every uElapse ms, delivered
// by PlatformPumpEvents. Returns uID, 0 on failure.
UINT PlatformSetTimer(UINT uID, UINT uElapse);
void PlatformKillTimer(UINT uID);
// timeSetEvent(uDelay, TIME_PERIODIC)/timeKillEvent: calls fnProc every
// uDelay ms from a timer thread, as the multimedia timer did. Returns 0 on
// failure.
UINT PlatformTimeSetEvent(UINT uDelay, void (*fnProc)());
void PlatformTimeKillEvent(UINT uID);

//------------------------------------ Mouse --------------------------------------

// DirectInput's buffered SysMouse device (dfDIMouse offsets).
#define DIMOFS_X       0x00
#define DIMOFS_Y       0x04
#define DIMOFS_BUTTON0 0x0C
#define DIMOFS_BUTTON1 0x0D
#define DIMOFS_BUTTON2 0x0E

BOOL PlatformMouseInit();  // starts buffering mouse events
void PlatformMouseClose();
void PlatformMouseAcquire(BOOL fAcquire);
// GetDeviceData with one element: FALSE when the buffer is empty.
BOOL PlatformMouseGetData(DWORD *pdwOfs, DWORD *pdwData);

//----------------------------------- Joystick ------------------------------------

// joyGetPosEx(id, JOY_RETURNX|JOY_RETURNY|JOY_RETURNBUTTONS|...): FALSE if
// there is no such joystick. Axes are 0..255 with 0x80 in the centre.
BOOL PlatformJoyGetPos(int iID, DWORD &dwXPos, DWORD &dwYPos, DWORD &dwButtons);

//------------------------------------- Paths -------------------------------------

// The directory for the config file (with a trailing separator): the env
// CLONK4_CONFIG_DIR, else SDL_GetPrefPath("RedWolf Design","Clonk 4").
const char *PlatformConfigPath();

//------------------------------------ Sound --------------------------------------

#define DSBSTATUS_PLAYING    0x00000001
#define DSBSTATUS_BUFFERLOST 0x00000002
#define DSBSTATUS_LOOPING    0x00000004

// DirectSoundCreate. Never fails for a missing audio device: then the
// buffers exist but are not heard (4.07 needed a sound card; the port must
// also run headless).
IDirectSound *PlatformDSCreate();
void PlatformDSRelease(IDirectSound *pDS);
// CreateSoundBuffer for a PCM format (WAVEFORMATEX as found in the file).
IDirectSoundBuffer *PlatformDSCreateBuffer(IDirectSound *pDS, const WAVEFORMATEX *pFormat, DWORD dwBytes);
// DuplicateSoundBuffer
IDirectSoundBuffer *PlatformDSDuplicateBuffer(IDirectSound *pDS, IDirectSoundBuffer *pOriginal);
// Lock, copy, Unlock
BOOL PlatformDSBufferWrite(IDirectSoundBuffer *pDSB, const BYTE *pbData, DWORD dwBytes);
void PlatformDSBufferRelease(IDirectSoundBuffer *pDSB);
BOOL PlatformDSBufferGetStatus(IDirectSoundBuffer *pDSB, DWORD *pdwStatus);
BOOL PlatformDSBufferPlay(IDirectSoundBuffer *pDSB, DWORD dwFlags);
BOOL PlatformDSBufferStop(IDirectSoundBuffer *pDSB);
BOOL PlatformDSBufferSetCurrentPosition(IDirectSoundBuffer *pDSB, DWORD dwPos);
// lVolume in hundredths of a decibel, -10000..0
BOOL PlatformDSBufferSetVolume(IDirectSoundBuffer *pDSB, LONG lVolume);

//------------------------------------- MIDI --------------------------------------

// MCI sequencer: plays the file once; when it ends, the pump sends
// MM_MCINOTIFY to the window procedure. FALSE if it cannot play.
BOOL PlatformMidiPlay(const char *szOSFilename);
// "close all"
void PlatformMidiStop();
// TRUE once, when the song that PlatformMidiPlay started has ended (the
// frontend's MCI "notify"; the engine gets MM_MCINOTIFY from the pump)
BOOL PlatformMidiEnded();
