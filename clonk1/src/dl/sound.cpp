/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Sound effects (replaces SOUND.CPP and the CT-VOICE.DRV driver).

   CLONK.SND holds raw Creative Voice data blocks as they were handed to
   the Sound Blaster driver. Like the original only one sound plays at a
   time: a new sound is dropped while another one is still playing. */

#include "platform.h"

#include <vector>

#include <SDL.h>

BYTE SDON=0;

static SDL_AudioDeviceID Device=0;
static int DeviceRate=44100;

BYTE InitSound(const char *, WORD, WORD)
  {
  SDL_AudioSpec want,have;
  if (SDL_InitSubSystem(SDL_INIT_AUDIO)!=0) return 0;
  SDL_zero(want);
  want.freq=44100;
  want.format=AUDIO_S16SYS;
  want.channels=1;
  want.samples=1024;
  Device=SDL_OpenAudioDevice(nullptr,0,&want,&have,SDL_AUDIO_ALLOW_FREQUENCY_CHANGE);
  if (!Device) return 0;
  DeviceRate=have.freq;
  SDL_PauseAudioDevice(Device,0);
  SDON=1;
  return 1;
  }

void CloseCTDriver(void)
  {
  if (Device) SDL_CloseAudioDevice(Device);
  Device=0;
  SDON=0;
  }

int SoundBusy(void)
  {
  return SDON && (SDL_GetQueuedAudioSize(Device)>0);
  }

void DestroyVOC(VOCTYPE *vptr)
  {
  free(vptr->start);
  vptr->start=nullptr;
  vptr->size=0;
  }

// Append 8 bit unsigned samples at the given rate, resampled linearly.
static void AddSamples(std::vector<Sint16> &out, const BYTE *data, size_t num, double rate)
  {
  if (!num || (rate<=0)) return;
  double step=rate/DeviceRate;
  for (double pos=0; pos<num-1; pos+=step)
    {
    size_t idx=(size_t) pos;
    double frac=pos-idx;
    double smp=data[idx]*(1-frac)+data[idx+1]*frac;
    out.push_back((Sint16) ((smp-128)*200));
    }
  }

void DoSound(VOCTYPE voc)
  {
  if (!voc.start || !SDON || SoundBusy()) return;
  const BYTE *ptr=(const BYTE*) voc.start, *end=ptr+voc.size;
  std::vector<Sint16> out;
  double rate=11025, xrate=0;
  while (ptr+4<=end)
    {
    BYTE type=ptr[0];
    if (type==0) break; // terminator
    size_t len=ptr[1] | (ptr[2]<<8) | (ptr[3]<<16);
    const BYTE *blk=ptr+4;
    if (blk+len>end) len=end-blk;
    switch (type)
      {
      case 1: // sound data
        if (len<2) break;
        rate=xrate ? xrate : 1000000.0/(256-blk[0]);
        xrate=0;
        if (blk[1]==0) AddSamples(out,blk+2,len-2,rate);
        break;
      case 2: // continuation
        AddSamples(out,blk,len,rate);
        break;
      case 3: // silence
        if (len>=3) out.insert(out.end(),(size_t) (((blk[0] | (blk[1]<<8))+1)*DeviceRate/(1000000.0/(256-blk[2]))),0);
        break;
      case 8: // extended: high precision sample rate for the next block
        if (len>=4) xrate=256000000.0/(65536-(blk[0] | (blk[1]<<8)))/(blk[3] ? 2 : 1);
        break;
      }
    ptr=blk+len;
    }
  if (!out.empty()) SDL_QueueAudio(Device,out.data(),(Uint32) (out.size()*sizeof(Sint16)));
  }
