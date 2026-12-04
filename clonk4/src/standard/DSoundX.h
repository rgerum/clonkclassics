/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A wrapper to DirectSound - derived from DXSDK samples */

/* 4.07: the same functions as Planet's DSoundX.cpp, without
   DSndObjGetVolume. Port: implemented with SDL audio. */

#pragma once

#include <Platform.h>
#include <StdWindows.h>

#define DSBPLAY_LOOPING 0x00000001

// 4.07: LocalAlloc(LPTR, 0x10+4*iConcurrent)
struct CSoundObject
  {
  BYTE *pbWaveData;               // +0x00
  DWORD cbWaveSize;               // +0x04
  int iAlloc;                     // +0x08
  int iCurrent;                   // +0x0c
  IDirectSoundBuffer *Buffers[1]; // +0x10 [iAlloc]
  };

extern LPDIRECTSOUND lpDS; // 4.07: 0x44ad2c

// 4.07: 0x402980 4.07? Planet's hWnd parameter; the decompile lost it (SetCooperativeLevel DSSCL_NORMAL)
BOOL InitDirectSound(HWND hwnd);
// 4.07: 0x4029c0
void DeInitDirectSound();
// 4.07: 0x4029e0 RIFF/WAVE parser
BOOL DSGetWaveResource(BYTE *pvRes, WAVEFORMATEX **ppWaveHeader, BYTE **ppbWaveData, DWORD *pcbWaveSize);
// 4.07: 0x402ad0
BOOL DSFillSoundBuffer(IDirectSoundBuffer *pDSB, BYTE *pbWaveData, DWORD cbWaveSize);
// 4.07: 0x402b90
IDirectSoundBuffer *DSLoadSoundBuffer(IDirectSound *pDS, BYTE *bpWaveBuf);
// 4.07: 0x402c40
CSoundObject *DSndObjCreate(BYTE *bpWaveBuf, int iConcurrent = 1);
// 4.07: 0x402d20
void DSndObjDestroy(CSoundObject *pSO);
// 4.07: 0x402d60
IDirectSoundBuffer *DSndObjGetFreeBuffer(CSoundObject *pSO);
// 4.07: 0x402e20
BOOL DSndObjPlay(CSoundObject *pSO, DWORD dwPlayFlags);
// 4.07: 0x402e70
BOOL DSndObjPlaying(CSoundObject *pSO);
// 4.07: 0x402ed0
BOOL DSndObjSetVolume(CSoundObject *pSO, LONG lVolume);
// 4.07: 0x402f20
BOOL DSndObjStop(CSoundObject *pSO);
