/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The frontend's sound: the button click (a WAVE resource played with
   PlaySound) and the looping frontend music (Frontend.mid from Music.c4g,
   played through MCI with notify; CMainDlg::OnMciNotify rewinds and plays
   it again).

   4.07: StopMidi (0x41b2dd, "stop all wait") is the Standard library's
   StopMidi (Midi.h, engine 0x405c40), linked into the frontend. Port: the
   MCI strings go to the engine's SDL MIDI functions (PlatformMidiPlay/
   PlatformMidiStop), PlaySound to SDL audio. */

#pragma once

#include "stdafx.h"
#include <Midi.h> // StopMidi

// 4.07: sizeof 8. Plays a WAVE resource; only when ShowDlgs/Sound FESamples
// (CClonkApp::m_bSamples) is set.
class CWaveSound
  {
  public:
    CWaveSound(); // 4.07: 0x41afb7 (its destructor is empty)
  public:
    HMODULE m_hModule; // +0x0 module of the WAVE resource
    LPCSTR m_szName;   // +0x4 MAKEINTRESOURCE(id); NULL until loaded
  public:
    BOOL Load(UINT nID, HMODULE hModule); // 4.07: 0x41afc1 (stores the resource id; CBitmapButtonEx loads WAVE 0x9d)
    // PlaySound(m_szName, m_hModule, SND_RESOURCE|SND_ASYNC|SND_NODEFAULT|SND_NOWAIT)
    BOOL Play(); // 4.07: 0x41afdd
  };

// 4.07: 0x472c40. Initializer 0x41bfdf (constructs, atexit(0x41bfff));
// 0x41bfff runs the empty destructor under the guard 0x472c38. Loaded by
// the first CBitmapButtonEx constructor (while m_szName is NULL).
extern CWaveSound g_ClickSound;

// 4.07: sizeof 8 (CMainDlg+0x35e8). MCI alias "music%i".
class CMidiMusic
  {
  public:
    CMidiMusic();  // 4.07: 0x41b00a (counts g_iMidiMusicCount up)
    ~CMidiMusic(); // 4.07: 0x41b020 (StopMidi, counter down)
  public:
    CString m_strAlias; // +0x0 "music%i"
    HWND m_hwndNotify;  // +0x4 MCI notify target: AfxGetApp()->m_pMainWnd
  public:
    // Extracts strEntry (Frontend.mid) from the group file strGroup (Music.c4g)
    // to TempPath+"~Music.tmp" (57491) with the frontend's C4Group, then
    // "open ... type sequencer alias music%i".
    BOOL Open(CString strGroup, CString strEntry); // 4.07: 0x41b055
    // If FEMusic (CClonkApp::m_bMusic): StopMidi, "play <alias> [notify]"
    BOOL Play(bool bNotify); // 4.07: 0x41b1fe
    BOOL Rewind(); // 4.07: 0x41b2f3 ("seek <alias> to start")
  };

extern int g_iMidiMusicCount; // 4.07: 0x472b28 (CMidiMusic instance counter, alias number)
