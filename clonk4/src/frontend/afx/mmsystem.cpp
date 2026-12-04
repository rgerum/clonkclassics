/* Port: PlaySound and MCI of the mini MFC (package C) */

/* PlaySound: a RIFF WAVE (from a resource, memory or a file) played on the
   engine's SDL DirectSound layer (PlatformDS*, SdlAudio.cpp). As in Win32,
   one PlaySound sound plays at a time; a new one replaces it.

   mciSendString: the MCI command strings of the frontend's MIDI music
   (CMidiMusic) on the engine's MIDI player (PlatformMidiPlay/Stop):
     open <file> type sequencer alias <a>   (also "open sequencer!<file> alias <a>")
     play <a> [from 0] [notify]             starts the song from the beginning
     seek <a> to start                      (play always starts at the beginning)
     stop <a>|all [wait]
     close <a>|all [wait]
   "notify" posts MM_MCINOTIFY (MCI_NOTIFY_SUCCESSFUL) to the callback
   window when the song has ended. The engine's player reports the end
   through PlatformMidiPoll, which calls the engine's window procedure
   (C4MusicSystem::NotifySuccess clears fMusicPlaying); a timer polls it. */

#include "stdafx.h"
#include "afxwnd_impl.h"

#include <PlatformSystem.h>
#include <StdFile.h>
#include <C4MusicSystem.h>
#include <SDL.h>

#include <map>
#include <string>
#include <vector>
#include <cstring>

void PlatformMidiPoll(); // SdlAudio.cpp

//--------------------------------------- PlaySound -------------------------------

namespace
  {

  IDirectSound *SoundDS=NULL;
  // The buffer of each resource or memory image played so far (they stay
  // valid), and the buffer of a file sound
  std::map<const BYTE*,IDirectSoundBuffer*> SoundBuffers;
  IDirectSoundBuffer *SoundFileBuffer=NULL;
  IDirectSoundBuffer *SoundCurrent=NULL;

  DWORD GetLE32(const BYTE *p) { return p[0] | (p[1]<<8) | (p[2]<<16) | ((DWORD)p[3]<<24); }

  // A PCM buffer from a RIFF WAVE image
  IDirectSoundBuffer *CreateWaveBuffer(const BYTE *pData, DWORD dwSize)
    {
    if (!pData || dwSize<12 || memcmp(pData,"RIFF",4) || memcmp(pData+8,"WAVE",4)) return NULL;
    const BYTE *pFormat=NULL,*pSamples=NULL;
    DWORD dwSamples=0;
    for (DWORD dwPos=12; dwPos+8<=dwSize; )
      {
      DWORD dwChunk=GetLE32(pData+dwPos+4);
      if (dwChunk>dwSize-dwPos-8) dwChunk=dwSize-dwPos-8;
      if (!memcmp(pData+dwPos,"fmt ",4) && dwChunk>=16) pFormat=pData+dwPos+8;
      if (!memcmp(pData+dwPos,"data",4)) { pSamples=pData+dwPos+8; dwSamples=dwChunk; }
      dwPos+=8+dwChunk+(dwChunk&1);
      }
    if (!pFormat || !pSamples || !dwSamples) return NULL;
    if (!SoundDS) SoundDS=PlatformDSCreate();
    IDirectSoundBuffer *pBuffer=PlatformDSCreateBuffer(SoundDS,(const WAVEFORMATEX*)pFormat,dwSamples);
    if (pBuffer) PlatformDSBufferWrite(pBuffer,pSamples,dwSamples);
    return pBuffer;
    }

  BOOL SoundPlaying()
    {
    DWORD dwStatus=0;
    return SoundCurrent && PlatformDSBufferGetStatus(SoundCurrent,&dwStatus) && (dwStatus & DSBSTATUS_PLAYING);
    }

  void SoundStop()
    {
    if (SoundCurrent) PlatformDSBufferStop(SoundCurrent);
    SoundCurrent=NULL;
    }

  }

BOOL PlaySound(LPCSTR pszSound, HMODULE hmod, DWORD fdwSound)
  {
  // Stop
  if (!pszSound || (fdwSound & SND_PURGE)) { SoundStop(); return TRUE; }
  if ((fdwSound & SND_NOSTOP) && SoundPlaying()) return FALSE;
  // The sound
  IDirectSoundBuffer *pBuffer=NULL;
  if ((fdwSound & SND_RESOURCE)==SND_RESOURCE)
    {
    // A NULL module is the executable (Clonk4.exe), then the language DLL
    DWORD dwSize=0;
    const BYTE *pData=AfxFindResourceData(hmod ? (HINSTANCE)hmod : AfxGetInstanceHandle(),pszSound,"WAVE",&dwSize);
    if (!pData && !hmod) pData=AfxFindResourceData(AfxGetResourceHandle(),pszSound,"WAVE",&dwSize);
    if (!pData) return FALSE;
    if (!SoundBuffers.count(pData)) SoundBuffers[pData]=CreateWaveBuffer(pData,dwSize);
    pBuffer=SoundBuffers[pData];
    }
  else if (fdwSound & SND_MEMORY)
    {
    const BYTE *pData=(const BYTE*)pszSound;
    if (!SoundBuffers.count(pData)) SoundBuffers[pData]=CreateWaveBuffer(pData,8+GetLE32(pData+4));
    pBuffer=SoundBuffers[pData];
    }
  else
    {
    // A file (SND_FILENAME); system sound aliases are not available
    char szOSPath[StdOSMaxPath];
    FILE *fhFile=fopen(StdOSPath(pszSound,szOSPath),"rb");
    if (!fhFile) return FALSE;
    std::vector<BYTE> Data;
    BYTE Block[4096]; size_t iRead;
    while ((iRead=fread(Block,1,sizeof(Block),fhFile))>0) Data.insert(Data.end(),Block,Block+iRead);
    fclose(fhFile);
    SoundStop();
    if (SoundFileBuffer) { PlatformDSBufferRelease(SoundFileBuffer); SoundFileBuffer=NULL; }
    SoundFileBuffer=pBuffer=CreateWaveBuffer(Data.data(),(DWORD)Data.size());
    }
  if (!pBuffer) return FALSE;
  // Play it instead of the current one
  SoundStop();
  PlatformDSBufferSetCurrentPosition(pBuffer,0);
  PlatformDSBufferPlay(pBuffer,(fdwSound & SND_LOOP) ? 1 : 0); // DSBPLAY_LOOPING
  SoundCurrent=pBuffer;
  // Synchronous: wait for the end
  if (!(fdwSound & (SND_ASYNC|SND_LOOP)))
    while (SoundPlaying()) SDL_Delay(5);
  return TRUE;
  }

//-------------------------------------- MCI MIDI ---------------------------------

#define MCIERR_BASE                 256
#define MCIERR_INVALID_DEVICE_NAME  (MCIERR_BASE+7)
#define MCIERR_UNRECOGNIZED_COMMAND (MCIERR_BASE+5)
#define MCIERR_FILE_NOT_FOUND       (MCIERR_BASE+19)
#define MCIERR_DEVICE_OPEN          (MCIERR_BASE+9)

namespace
  {

  struct MciDevice
    {
    std::string File;  // OS path
    UINT nID;
    };

  std::map<std::string,MciDevice> MciDevices; // by alias (lower case)
  UINT MciNextID=1;
  // The song that is playing with notify
  std::string MciPlaying;
  HWND MciNotifyWnd=NULL;
  UINT_PTR MciTimer=0;

  std::string Lower(std::string str)
    {
    for (char &c : str) c=(char)tolower((unsigned char)c);
    return str;
    }

  // Splits a command string into words; quoted words keep their spaces
  void SplitWords(const char *szCommand, std::vector<std::string> &Words)
    {
    std::string strWord; BOOL fQuoted=FALSE, fHave=FALSE;
    for (const char *p=szCommand; *p; p++)
      {
      if (*p=='"') { fQuoted=!fQuoted; fHave=TRUE; continue; }
      if (!fQuoted && isspace((unsigned char)*p))
        { if (fHave) { Words.push_back(strWord); strWord.clear(); fHave=FALSE; } continue; }
      strWord+=*p; fHave=TRUE;
      }
    if (fHave) Words.push_back(strWord);
    }

  void MciStopNotify()
    {
    if (MciTimer) { KillTimer(NULL,MciTimer); MciTimer=0; }
    MciPlaying.clear();
    MciNotifyWnd=NULL;
    }

  // Polls the engine's MIDI player for the end of the song
  void CALLBACK MciTimerProc(HWND hWnd, UINT nMsg, UINT_PTR nIDEvent, DWORD dwTime)
    {
    if (MciPlaying.empty()) { MciStopNotify(); return; }
    BOOL fOldPlaying=fMusicPlaying;
    fMusicPlaying=TRUE;
    PlatformMidiPoll(); // C4WindowProc(MM_MCINOTIFY) clears fMusicPlaying when the song ended
    BOOL fEnded=!fMusicPlaying;
    fMusicPlaying=fOldPlaying;
    if (!fEnded) return;
    HWND hNotify=MciNotifyWnd;
    UINT nDeviceID=MciDevices.count(MciPlaying) ? MciDevices[MciPlaying].nID : 0;
    MciStopNotify();
    if (hNotify) PostMessage(hNotify,MM_MCINOTIFY,MCI_NOTIFY_SUCCESSFUL,nDeviceID);
    }

  }

MCIERROR mciSendString(LPCSTR lpstrCommand, LPSTR lpstrReturnString, UINT uReturnLength, HWND hwndCallback)
  {
  if (lpstrReturnString && uReturnLength) lpstrReturnString[0]=0;
  std::vector<std::string> Words;
  SplitWords(lpstrCommand ? lpstrCommand : "",Words);
  if (Words.size()<2) return MCIERR_UNRECOGNIZED_COMMAND;
  std::string strCommand=Lower(Words[0]);
  std::string strDevice=Words[1];
  BOOL fNotify=FALSE;
  for (size_t i=2; i<Words.size(); i++) if (Lower(Words[i])=="notify") fNotify=TRUE;

  if (strCommand=="open")
    {
    // "open sequencer!<file> alias a" or "open <file> type sequencer alias a"
    std::string strFile=strDevice;
    size_t iBang=strFile.find('!');
    if (iBang!=std::string::npos) strFile=strFile.substr(iBang+1);
    std::string strAlias=strFile;
    for (size_t i=2; i+1<Words.size(); i++) if (Lower(Words[i])=="alias") strAlias=Words[i+1];
    strAlias=Lower(strAlias);
    if (MciDevices.count(strAlias)) return MCIERR_DEVICE_OPEN;
    char szOSPath[StdOSMaxPath];
    StdOSPath(strFile.c_str(),szOSPath);
    if (!FileExists(szOSPath)) return MCIERR_FILE_NOT_FOUND;
    MciDevice Device; Device.File=szOSPath; Device.nID=MciNextID++;
    MciDevices[strAlias]=Device;
    if (lpstrReturnString && uReturnLength) SDL_snprintf(lpstrReturnString,uReturnLength,"%u",Device.nID);
    return 0;
    }

  std::string strAlias=Lower(strDevice);
  BOOL fAll=(strAlias=="all");
  if (!fAll && !MciDevices.count(strAlias)) return MCIERR_INVALID_DEVICE_NAME;

  if (strCommand=="play")
    {
    if (fAll) return MCIERR_INVALID_DEVICE_NAME;
    MciStopNotify();
    if (!PlatformMidiPlay(MciDevices[strAlias].File.c_str())) return MCIERR_FILE_NOT_FOUND;
    if (fNotify && hwndCallback)
      {
      MciPlaying=strAlias;
      MciNotifyWnd=hwndCallback;
      MciTimer=SetTimer(NULL,0,250,MciTimerProc);
      }
    return 0;
    }
  if (strCommand=="seek")
    // The engine's player always starts a song at the beginning
    return 0;
  if (strCommand=="stop" || strCommand=="close")
    {
    if (fAll || MciPlaying.empty() || MciPlaying==strAlias)
      {
      MciStopNotify();
      PlatformMidiStop();
      }
    if (strCommand=="close")
      {
      if (fAll) MciDevices.clear();
      else MciDevices.erase(strAlias);
      }
    return 0;
    }
  return MCIERR_UNRECOGNIZED_COMMAND;
  }

BOOL mciGetErrorString(MCIERROR mcierr, LPSTR pszText, UINT cchText)
  {
  if (!pszText || !cchText) return FALSE;
  const char *szText;
  switch (mcierr)
    {
    case 0: szText="The specified command was carried out."; break;
    case MCIERR_INVALID_DEVICE_NAME: szText="The specified device is not open or is not recognized by MCI."; break;
    case MCIERR_UNRECOGNIZED_COMMAND: szText="The driver cannot recognize the specified command."; break;
    case MCIERR_FILE_NOT_FOUND: szText="The specified file cannot be found."; break;
    case MCIERR_DEVICE_OPEN: szText="The device name is already being used as an alias by this application."; break;
    default: szText="Unknown MCI error."; break;
    }
  SDL_strlcpy(pszText,szText,cchText);
  return TRUE;
  }
