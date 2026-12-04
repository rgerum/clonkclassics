/* Port: DirectSound and the MCI sequencer on SDL2.

   Sound: every DirectSound buffer keeps its PCM data (8 or 16 bit, mono or
   stereo, any rate) and is mixed by a small SDL audio callback, with the
   DirectSound volume (hundredths of a decibel). 4.07 sets no pan or
   frequency. Without an audio device the buffers still exist and report
   playing for their length, so the engine runs as with a sound card.

   MIDI: SDL2 has no MIDI synthesizer. On macOS, the system's MusicPlayer
   (AudioToolbox, loaded at run time, so no link dependency) plays the
   song; elsewhere, and with the dummy/disk audio drivers, playback is a
   silent stub: PlayMidi succeeds and the song never ends, so the music
   system does not pick another one. */

#include <Platform.h>
#include <PlatformSDL.h>
#include <PlatformSystem.h>
#include <C4Engine.h>

#include <SDL.h>
#include <cmath>
#include <vector>
#include <algorithm>

//------------------------------------ Sound --------------------------------------

struct IDirectSound
  {
  SDL_AudioDeviceID Device; // 0: no audio device (silent)
  int Frequency;
  };

struct IDirectSoundBuffer
  {
  int Channels, Bits, Rate, BlockAlign;
  std::vector<BYTE> Data;
  uint64_t Position;   // in frames, 32.32 fixed point
  BOOL Playing, Looping;
  float Gain;
  Uint32 StartTicks;   // silent device: when Play started
  };

static IDirectSound *AudioDS = NULL;
static std::vector<IDirectSoundBuffer*> AudioBuffers;

static void AudioLock()   { if (AudioDS && AudioDS->Device) SDL_LockAudioDevice(AudioDS->Device); }
static void AudioUnlock() { if (AudioDS && AudioDS->Device) SDL_UnlockAudioDevice(AudioDS->Device); }

static inline int BufferFrames(const IDirectSoundBuffer *pB)
  {
  return pB->BlockAlign ? (int)(pB->Data.size()/pB->BlockAlign) : 0;
  }

static void SDLCALL AudioCallback(void *pUser, Uint8 *pStream, int iLen)
  {
  IDirectSound *pDS = (IDirectSound*) pUser;
  int iFrames = iLen/4; // S16 stereo
  static std::vector<int32_t> Mix;
  Mix.assign(iFrames*2,0);
  for (IDirectSoundBuffer *pB : AudioBuffers)
    {
    if (!pB->Playing) continue;
    int iSrcFrames=BufferFrames(pB);
    if (!iSrcFrames) { pB->Playing=FALSE; continue; }
    uint64_t step=((uint64_t)pB->Rate<<32)/pDS->Frequency;
    int32_t gain=(int32_t)(pB->Gain*256.0f);
    for (int i=0; i<iFrames; i++)
      {
      uint64_t frame=pB->Position>>32;
      if (frame>=(uint64_t)iSrcFrames)
        {
        if (!pB->Looping) { pB->Playing=FALSE; pB->Position=0; break; }
        pB->Position-=(uint64_t)iSrcFrames<<32;
        frame=pB->Position>>32;
        if (frame>=(uint64_t)iSrcFrames) { pB->Position=0; frame=0; }
        }
      const BYTE *p=&pB->Data[frame*pB->BlockAlign];
      int l,r;
      if (pB->Bits==8)
        { l=((int)p[0]-128)<<8; r=(pB->Channels>1) ? (((int)p[1]-128)<<8) : l; }
      else
        { int16_t s0,s1; memcpy(&s0,p,2); l=s0; if (pB->Channels>1) { memcpy(&s1,p+2,2); r=s1; } else r=l; }
      Mix[2*i]+=(l*gain)>>8;
      Mix[2*i+1]+=(r*gain)>>8;
      pB->Position+=step;
      }
    }
  int16_t *pOut=(int16_t*)pStream;
  for (int i=0; i<iFrames*2; i++)
    pOut[i]=(int16_t)std::max(-32768,std::min(32767,(int)Mix[i]));
  }

IDirectSound *PlatformDSCreate()
  {
  if (AudioDS) return AudioDS;
  IDirectSound *pDS=new IDirectSound;
  pDS->Device=0; pDS->Frequency=22050;
  if (SDL_InitSubSystem(SDL_INIT_AUDIO)==0)
    {
    SDL_AudioSpec want,have;
    SDL_zero(want);
    want.freq=44100; want.format=AUDIO_S16SYS; want.channels=2; want.samples=1024;
    want.callback=AudioCallback; want.userdata=pDS;
    pDS->Device=SDL_OpenAudioDevice(NULL,0,&want,&have,SDL_AUDIO_ALLOW_FREQUENCY_CHANGE);
    if (pDS->Device) pDS->Frequency=have.freq;
    else SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
  AudioDS=pDS;
  if (pDS->Device) SDL_PauseAudioDevice(pDS->Device,0);
  return pDS;
  }

void PlatformDSRelease(IDirectSound *pDS)
  {
  if (!pDS || pDS!=AudioDS) return;
  if (pDS->Device)
    {
    SDL_CloseAudioDevice(pDS->Device);
    SDL_QuitSubSystem(SDL_INIT_AUDIO);
    }
  // Buffers that outlive the device stay valid, but are not heard
  for (IDirectSoundBuffer *pB : AudioBuffers) pB->Playing=FALSE;
  AudioDS=NULL;
  delete pDS;
  }

IDirectSoundBuffer *PlatformDSCreateBuffer(IDirectSound *pDS, const WAVEFORMATEX *pFormat, DWORD dwBytes)
  {
  if (!pDS || !pFormat || !dwBytes) return NULL;
  // WAVEFORMATEX: wFormatTag, nChannels, nSamplesPerSec, nAvgBytesPerSec,
  // nBlockAlign, wBitsPerSample (the last one is in PCMWAVEFORMAT)
  const BYTE *p=(const BYTE*)pFormat;
  WORD wFormatTag,nChannels,nBlockAlign,wBitsPerSample; DWORD nSamplesPerSec;
  memcpy(&wFormatTag,p,2); memcpy(&nChannels,p+2,2); memcpy(&nSamplesPerSec,p+4,4);
  memcpy(&nBlockAlign,p+12,2); memcpy(&wBitsPerSample,p+14,2);
  // DirectSound buffers take PCM only
  if (wFormatTag!=1) return NULL;
  if (nChannels<1 || nChannels>2) return NULL;
  if (wBitsPerSample!=8 && wBitsPerSample!=16) return NULL;
  if (!nSamplesPerSec) return NULL;
  IDirectSoundBuffer *pB=new IDirectSoundBuffer;
  pB->Channels=nChannels; pB->Bits=wBitsPerSample; pB->Rate=nSamplesPerSec;
  pB->BlockAlign=nChannels*wBitsPerSample/8;
  pB->Data.assign(dwBytes,(wBitsPerSample==8) ? 0x80 : 0);
  pB->Position=0; pB->Playing=FALSE; pB->Looping=FALSE; pB->Gain=1.0f; pB->StartTicks=0;
  AudioLock();
  AudioBuffers.push_back(pB);
  AudioUnlock();
  return pB;
  }

IDirectSoundBuffer *PlatformDSDuplicateBuffer(IDirectSound *pDS, IDirectSoundBuffer *pOriginal)
  {
  if (!pDS || !pOriginal) return NULL;
  IDirectSoundBuffer *pB=new IDirectSoundBuffer(*pOriginal);
  pB->Position=0; pB->Playing=FALSE; pB->Looping=FALSE;
  AudioLock();
  AudioBuffers.push_back(pB);
  AudioUnlock();
  return pB;
  }

BOOL PlatformDSBufferWrite(IDirectSoundBuffer *pDSB, const BYTE *pbData, DWORD dwBytes)
  {
  if (!pDSB || !pbData) return FALSE;
  AudioLock();
  memcpy(pDSB->Data.data(),pbData,std::min<size_t>(dwBytes,pDSB->Data.size()));
  AudioUnlock();
  return TRUE;
  }

void PlatformDSBufferRelease(IDirectSoundBuffer *pDSB)
  {
  if (!pDSB) return;
  AudioLock();
  AudioBuffers.erase(std::remove(AudioBuffers.begin(),AudioBuffers.end(),pDSB),AudioBuffers.end());
  AudioUnlock();
  delete pDSB;
  }

BOOL PlatformDSBufferGetStatus(IDirectSoundBuffer *pDSB, DWORD *pdwStatus)
  {
  if (!pDSB || !pdwStatus) return FALSE;
  AudioLock();
  // Silent: a sound plays for its length
  if ((!AudioDS || !AudioDS->Device) && pDSB->Playing && !pDSB->Looping && pDSB->Rate)
    if (SDL_GetTicks()-pDSB->StartTicks >= (Uint32)((uint64_t)BufferFrames(pDSB)*1000/pDSB->Rate))
      { pDSB->Playing=FALSE; pDSB->Position=0; }
  DWORD dwStatus=0;
  if (pDSB->Playing) dwStatus|=DSBSTATUS_PLAYING;
  if (pDSB->Playing && pDSB->Looping) dwStatus|=DSBSTATUS_LOOPING;
  AudioUnlock();
  *pdwStatus=dwStatus;
  return TRUE;
  }

BOOL PlatformDSBufferPlay(IDirectSoundBuffer *pDSB, DWORD dwFlags)
  {
  if (!pDSB) return FALSE;
  AudioLock();
  pDSB->Looping=(dwFlags & 1) ? TRUE : FALSE; // DSBPLAY_LOOPING
  pDSB->Playing=TRUE;
  pDSB->StartTicks=SDL_GetTicks();
  AudioUnlock();
  return TRUE;
  }

BOOL PlatformDSBufferStop(IDirectSoundBuffer *pDSB)
  {
  if (!pDSB) return FALSE;
  AudioLock();
  pDSB->Playing=FALSE;
  AudioUnlock();
  return TRUE;
  }

BOOL PlatformDSBufferSetCurrentPosition(IDirectSoundBuffer *pDSB, DWORD dwPos)
  {
  if (!pDSB) return FALSE;
  AudioLock();
  pDSB->Position=pDSB->BlockAlign ? ((uint64_t)(dwPos/pDSB->BlockAlign)<<32) : 0;
  AudioUnlock();
  return TRUE;
  }

BOOL PlatformDSBufferSetVolume(IDirectSoundBuffer *pDSB, LONG lVolume)
  {
  if (!pDSB) return FALSE;
  if (lVolume>0 || lVolume<-10000) return FALSE; // DSERR_INVALIDPARAM
  AudioLock();
  pDSB->Gain=(lVolume<=-10000) ? 0.0f : (float)pow(10.0,lVolume/2000.0);
  AudioUnlock();
  return TRUE;
  }

//------------------------------------- MIDI --------------------------------------

// Silent playback for the dummy and disk drivers (headless runs)
static BOOL MidiSilentDriver()
  {
  const char *szDriver=getenv("SDL_AUDIODRIVER");
  if (szDriver && (!SDL_strcasecmp(szDriver,"dummy") || !SDL_strcasecmp(szDriver,"disk"))) return TRUE;
  if (AudioDS && !AudioDS->Device) return TRUE;
  return FALSE;
  }

#ifdef __APPLE__

#include <AudioToolbox/MusicPlayer.h>
#include <CoreFoundation/CoreFoundation.h>
#include <dlfcn.h>

namespace
  {
  struct
    {
    BOOL Tried, Loaded;
    decltype(&NewMusicPlayer) fnNewMusicPlayer;
    decltype(&DisposeMusicPlayer) fnDisposeMusicPlayer;
    decltype(&NewMusicSequence) fnNewMusicSequence;
    decltype(&DisposeMusicSequence) fnDisposeMusicSequence;
    decltype(&MusicSequenceFileLoad) fnMusicSequenceFileLoad;
    decltype(&MusicSequenceGetTrackCount) fnMusicSequenceGetTrackCount;
    decltype(&MusicSequenceGetIndTrack) fnMusicSequenceGetIndTrack;
    decltype(&MusicTrackGetProperty) fnMusicTrackGetProperty;
    decltype(&MusicPlayerSetSequence) fnMusicPlayerSetSequence;
    decltype(&MusicPlayerPreroll) fnMusicPlayerPreroll;
    decltype(&MusicPlayerStart) fnMusicPlayerStart;
    decltype(&MusicPlayerStop) fnMusicPlayerStop;
    decltype(&MusicPlayerGetTime) fnMusicPlayerGetTime;
    decltype(&CFURLCreateFromFileSystemRepresentation) fnCFURLCreateFromFileSystemRepresentation;
    decltype(&CFRelease) fnCFRelease;
    } AT;

  MusicPlayer MidiPlayer=NULL;
  MusicSequence MidiSequence=NULL;
  MusicTimeStamp MidiLength=0;

  BOOL LoadAudioToolbox()
    {
    if (AT.Tried) return AT.Loaded;
    AT.Tried=TRUE;
    void *hAT=dlopen("/System/Library/Frameworks/AudioToolbox.framework/AudioToolbox",RTLD_LAZY);
    void *hCF=dlopen("/System/Library/Frameworks/CoreFoundation.framework/CoreFoundation",RTLD_LAZY);
    if (!hAT || !hCF) return FALSE;
#define C4_DLSYM(lib,name) if (!(AT.fn##name=(decltype(AT.fn##name))dlsym(lib,#name))) return FALSE;
    C4_DLSYM(hAT,NewMusicPlayer) C4_DLSYM(hAT,DisposeMusicPlayer)
    C4_DLSYM(hAT,NewMusicSequence) C4_DLSYM(hAT,DisposeMusicSequence)
    C4_DLSYM(hAT,MusicSequenceFileLoad) C4_DLSYM(hAT,MusicSequenceGetTrackCount)
    C4_DLSYM(hAT,MusicSequenceGetIndTrack) C4_DLSYM(hAT,MusicTrackGetProperty)
    C4_DLSYM(hAT,MusicPlayerSetSequence) C4_DLSYM(hAT,MusicPlayerPreroll)
    C4_DLSYM(hAT,MusicPlayerStart) C4_DLSYM(hAT,MusicPlayerStop)
    C4_DLSYM(hAT,MusicPlayerGetTime)
    C4_DLSYM(hCF,CFURLCreateFromFileSystemRepresentation) C4_DLSYM(hCF,CFRelease)
#undef C4_DLSYM
    AT.Loaded=TRUE;
    return TRUE;
    }

  void MidiClose()
    {
    if (MidiPlayer) { AT.fnMusicPlayerStop(MidiPlayer); AT.fnDisposeMusicPlayer(MidiPlayer); MidiPlayer=NULL; }
    if (MidiSequence) { AT.fnDisposeMusicSequence(MidiSequence); MidiSequence=NULL; }
    MidiLength=0;
    }

  BOOL MidiOpenAndPlay(const char *szOSFilename)
    {
    if (!LoadAudioToolbox()) return FALSE;
    CFURLRef url=AT.fnCFURLCreateFromFileSystemRepresentation(NULL,(const UInt8*)szOSFilename,strlen(szOSFilename),false);
    if (!url) return FALSE;
    BOOL fOkay = (AT.fnNewMusicSequence(&MidiSequence)==noErr)
              && (AT.fnMusicSequenceFileLoad(MidiSequence,url,kMusicSequenceFile_MIDIType,0)==noErr);
    AT.fnCFRelease(url);
    if (!fOkay) { MidiClose(); return FALSE; }
    // Song length: the longest track
    UInt32 nTracks=0;
    AT.fnMusicSequenceGetTrackCount(MidiSequence,&nTracks);
    for (UInt32 i=0; i<nTracks; i++)
      {
      MusicTrack track; MusicTimeStamp len=0; UInt32 size=sizeof(len);
      if (AT.fnMusicSequenceGetIndTrack(MidiSequence,i,&track)==noErr)
        if (AT.fnMusicTrackGetProperty(track,kSequenceTrackProperty_TrackLength,&len,&size)==noErr)
          MidiLength=std::max(MidiLength,len);
      }
    if ( (AT.fnNewMusicPlayer(&MidiPlayer)!=noErr)
      || (AT.fnMusicPlayerSetSequence(MidiPlayer,MidiSequence)!=noErr)
      || (AT.fnMusicPlayerPreroll(MidiPlayer)!=noErr)
      || (AT.fnMusicPlayerStart(MidiPlayer)!=noErr) )
      { MidiClose(); return FALSE; }
    return TRUE;
    }

  // TRUE once when the song has ended
  BOOL MidiEnded()
    {
    if (!MidiPlayer) return FALSE;
    MusicTimeStamp now=0;
    if (AT.fnMusicPlayerGetTime(MidiPlayer,&now)!=noErr) return FALSE;
    if (now<MidiLength) return FALSE;
    MidiClose();
    return TRUE;
    }
  }

BOOL PlatformMidiPlay(const char *szOSFilename)
  {
  MidiClose();
  if (MidiSilentDriver()) return TRUE;
  return MidiOpenAndPlay(szOSFilename);
  }

void PlatformMidiStop()
  {
  if (AT.Loaded) MidiClose();
  }

BOOL PlatformMidiEnded()
  {
  return AT.Loaded && MidiEnded();
  }

void PlatformMidiPoll()
  {
  // The MCI notification for "play ... notify"
  if (PlatformMidiEnded())
    C4WindowProc(hMainWindow,MM_MCINOTIFY,1,0); // MCI_NOTIFY_SUCCESSFUL
  }

#else // !__APPLE__

BOOL PlatformMidiPlay(const char *szOSFilename)
  {
  // Port: no MIDI synthesizer; silent, and the song never ends
  MidiSilentDriver();
  return TRUE;
  }

void PlatformMidiStop()
  {
  }

BOOL PlatformMidiEnded()
  {
  return FALSE;
  }

void PlatformMidiPoll()
  {
  }

#endif
