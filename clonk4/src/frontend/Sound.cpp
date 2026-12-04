/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The button click (CWaveSound, g_ClickSound) and the looping frontend
   music (CMidiMusic). Port: PlaySound and mciSendString are the mini MFC's
   (afx/mmsystem.cpp). */

#include "stdafx.h"
#include "Sound.h"
#include "resource.h"
#include "ClonkApp.h"
#include "FrontendGroup.h"
#include "FrontendUtil.h"

//------------------------------------ CWaveSound ---------------------------------

// 4.07: 0x472c40. Initializer 0x41bfdf; the destructor 0x41bfff is empty.
CWaveSound g_ClickSound;

// 4.07: 0x41afb7
CWaveSound::CWaveSound()
  {
  m_hModule=NULL;
  m_szName=NULL;
  }

// 4.07: 0x41afc1
BOOL CWaveSound::Load(UINT nID, HMODULE hModule)
  {
  // 4.07 bug: the module is never stored; with hModule NULL the result of
  // AfxGetApp() is dropped as well. PlaySound then reads the WAVE from the
  // executable (NULL module).
  if (!hModule) AfxGetApp();
  m_szName=MAKEINTRESOURCE(nID);
  return TRUE;
  }

// 4.07: 0x41afdd
BOOL CWaveSound::Play()
  {
  if (!((CClonkApp*)AfxGetApp())->m_bSamples) return TRUE;
  return (PlaySound(m_szName,m_hModule,SND_RESOURCE|SND_ASYNC|SND_NODEFAULT|SND_NOWAIT)==TRUE);
  }

//------------------------------------ CMidiMusic ---------------------------------

// 4.07: 0x472b28
int g_iMidiMusicCount=0;

// 4.07: 0x41b00a
CMidiMusic::CMidiMusic()
  {
  m_hwndNotify=NULL;
  g_iMidiMusicCount++;
  }

// 4.07: 0x41b020
CMidiMusic::~CMidiMusic()
  {
  // 4.07: the frontend's StopMidi (0x41b2dd) sends "stop all wait"; the
  // port uses the Standard library's (Midi.h), which stops the MIDI player
  // and leaves the MCI aliases of afx/mmsystem.cpp alone, as "stop" did.
  StopMidi();
  g_iMidiMusicCount--;
  }

// 4.07: 0x41b055
BOOL CMidiMusic::Open(CString strGroup, CString strEntry)
  {
  // Extract the song to a temporary file
  CString strTempFile=((CClonkApp*)AfxGetApp())->m_strTempPath+LoadResString(IDS_FILE_MUSICTMP);
  DeleteFile(strTempFile);
  C4FrontendGroup hGroup;
  if (!hGroup.Open(strGroup)) return FALSE;
  if (!hGroup.ExtractEntry(strEntry,strTempFile))
    { hGroup.Close(); return FALSE; }
  hGroup.Close();
  // Open it with MCI
  m_strAlias.Format("music%i",g_iMidiMusicCount);
  return (mciSendString("open sequencer!"+strTempFile+" alias "+m_strAlias,NULL,0,NULL)==0);
  }

// 4.07: 0x41b1fe
BOOL CMidiMusic::Play(bool bNotify)
  {
  if (!((CClonkApp*)AfxGetApp())->m_bMusic) return TRUE;
  StopMidi();
  m_hwndNotify=AfxGetApp()->GetMainWnd()->GetSafeHwnd();
  if (bNotify)
    return (mciSendString("play "+m_strAlias+" notify",NULL,0,m_hwndNotify)==0);
  return (mciSendString("play "+m_strAlias,NULL,0,NULL)==0);
  }

// 4.07: 0x41b2f3
BOOL CMidiMusic::Rewind()
  {
  return (mciSendString("seek "+m_strAlias+" to start",NULL,0,NULL)==0);
  }
