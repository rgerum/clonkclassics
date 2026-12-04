/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A wrapper to DirectSound - derived from DXSDK samples */

/* Port: the DirectSound object and its buffers are implemented by the SDL
   mixer in src/platform/SdlAudio.cpp (PlatformDS*). The call structure,
   the buffer flags and the return values stay as in 4.07. lpDS is defined
   in C4Globals.cpp. */

#include <Standard.h>
#include <DSoundX.h>
#include <PlatformSystem.h>

#define mmioFOURCC(ch0, ch1, ch2, ch3) \
  ((DWORD)(BYTE)(ch0) | ((DWORD)(BYTE)(ch1) << 8) | ((DWORD)(BYTE)(ch2) << 16) | ((DWORD)(BYTE)(ch3) << 24))

const DWORD SizeOfWAVEFORMAT = 14; // sizeof(WAVEFORMAT)

// 4.07: 0x402980
BOOL InitDirectSound(HWND hwnd)
  {
  // Port: DirectSoundCreate(NULL,&lpDS,NULL); SetCooperativeLevel(hwnd,DSSCL_NORMAL)
  // cannot fail separately.
  if (!(lpDS = PlatformDSCreate()))
    return FALSE;
  return TRUE;
  }

// 4.07: 0x4029c0
void DeInitDirectSound()
  {
  if (lpDS)
    {
    PlatformDSRelease(lpDS);
    lpDS = NULL;
    }
  }

// Port: the chunk walk reads 32-bit words from the (unaligned) file buffer
static inline DWORD DSReadDWord(const DWORD *pdw)
  {
  DWORD dw; memcpy(&dw,pdw,sizeof(dw)); return dw;
  }

// 4.07: 0x4029e0
BOOL DSGetWaveResource(BYTE *pvRes, WAVEFORMATEX **ppWaveHeader, BYTE **ppbWaveData, DWORD *pcbWaveSize)
  {
  DWORD *pdw;
  DWORD *pdwEnd;
  DWORD dwRiff;
  DWORD dwType;
  DWORD dwLength;

  if (ppWaveHeader) *ppWaveHeader = NULL;
  if (ppbWaveData)  *ppbWaveData = NULL;
  if (pcbWaveSize)  *pcbWaveSize = 0;

  pdw = (DWORD *)pvRes;
  dwRiff = DSReadDWord(pdw++);
  dwLength = DSReadDWord(pdw++);
  dwType = DSReadDWord(pdw++);

  if (dwRiff != mmioFOURCC('R', 'I', 'F', 'F')) goto exit;
  if (dwType != mmioFOURCC('W', 'A', 'V', 'E')) goto exit;
  pdwEnd = (DWORD *)((BYTE *)pdw + dwLength-4);

  // 4.07: the loop condition is tested before the first chunk as well
  while (pdw < pdwEnd)
    {
    dwType = DSReadDWord(pdw++);
    dwLength = DSReadDWord(pdw++);
    switch (dwType)
      {
      case mmioFOURCC('f', 'm', 't', ' '):
        if (ppWaveHeader && !*ppWaveHeader)
          {
          if (dwLength < SizeOfWAVEFORMAT) goto exit;
          *ppWaveHeader = (WAVEFORMATEX *)pdw;
          if ((!ppbWaveData || *ppbWaveData) && (!pcbWaveSize || *pcbWaveSize))
            { return TRUE; }
          }
        break;
      case mmioFOURCC('d', 'a', 't', 'a'):
        if ((ppbWaveData && !*ppbWaveData) || (pcbWaveSize && !*pcbWaveSize))
          {
          if (ppbWaveData) *ppbWaveData = (BYTE *)pdw;
          if (pcbWaveSize) *pcbWaveSize = dwLength;
          if (!ppWaveHeader || *ppWaveHeader) return TRUE;
          }
        break;
      }
    pdw = (DWORD *)((BYTE *)pdw + ((dwLength+1)&~1));
    }

exit:
  return FALSE;
  }

// 4.07: 0x402ad0
BOOL DSFillSoundBuffer(IDirectSoundBuffer *pDSB, BYTE *pbWaveData, DWORD cbWaveSize)
  {
  if (pDSB && pbWaveData && cbWaveSize)
    {
    // Port: Lock(0,cbWaveSize,...), two CopyMemory, Unlock
    if (PlatformDSBufferWrite(pDSB, pbWaveData, cbWaveSize))
      return TRUE;
    }
  return FALSE;
  }

// 4.07: 0x402b90
IDirectSoundBuffer *DSLoadSoundBuffer(IDirectSound *pDS, BYTE *bpWaveBuf)
  {
  IDirectSoundBuffer *pDSB = NULL;
  WAVEFORMATEX *lpwfxFormat; DWORD dwBufferBytes; // Port: DSBUFFERDESC dsBD = {0};
  BYTE *pbWaveData;
  if (DSGetWaveResource(bpWaveBuf, &lpwfxFormat, &pbWaveData, &dwBufferBytes))
    {
    // dsBD.dwSize = sizeof(dsBD) (0x14);
    // dsBD.dwFlags = DSBCAPS_STATIC | DSBCAPS_CTRLFREQUENCY | DSBCAPS_CTRLPAN
    //              | DSBCAPS_CTRLVOLUME | DSBCAPS_GETCURRENTPOSITION2 (0x100e2);
    if (!(pDSB = PlatformDSCreateBuffer(pDS, lpwfxFormat, dwBufferBytes)))
      return NULL;
    if (!DSFillSoundBuffer(pDSB, pbWaveData, dwBufferBytes))
      { PlatformDSBufferRelease(pDSB); return NULL; }
    }
  return pDSB;
  }

// 4.07: 0x402c40
CSoundObject *DSndObjCreate(BYTE *bpWaveBuf, int iConcurrent)
  {
  CSoundObject *pSO = NULL;
  WAVEFORMATEX *pWaveHeader;
  BYTE *pbData;
  DWORD cbData;

  IDirectSound *pDS = lpDS;

  if (DSGetWaveResource(bpWaveBuf, &pWaveHeader, &pbData, &cbData))
    {
    // Minimum one concurrent buffer
    if (iConcurrent < 1) iConcurrent = 1;

    // Allocate sound object + buffer space (Port: LocalAlloc(LPTR,0x10+4*n))
    if ((pSO = (CSoundObject *)calloc(1, sizeof(CSoundObject) +
            (iConcurrent-1) * sizeof(IDirectSoundBuffer *))) != NULL)
      {
      int i;
      pSO->iAlloc = iConcurrent;
      pSO->pbWaveData = pbData;
      pSO->cbWaveSize = cbData;
      pSO->Buffers[0] = DSLoadSoundBuffer(pDS, bpWaveBuf);
      // Load buffers
      for (i=1; i<pSO->iAlloc; i++)
        {
        if (!(pSO->Buffers[i] = PlatformDSDuplicateBuffer(pDS, pSO->Buffers[0])))
          {
          pSO->Buffers[i] = DSLoadSoundBuffer(pDS, bpWaveBuf);
          if (!pSO->Buffers[i]) { DSndObjDestroy(pSO); pSO = NULL; break; }
          }
        }
      }

    }

  // Return sound object
  return pSO;
  }

// 4.07: 0x402d20
void DSndObjDestroy(CSoundObject *pSO)
  {
  if (!pSO) return;

  int i;
  for (i=0; i<pSO->iAlloc; i++)
    {
    if (pSO->Buffers[i])
      {
      PlatformDSBufferRelease(pSO->Buffers[i]);
      pSO->Buffers[i] = NULL;
      }
    }

  free(pSO); // Port: LocalFree
  }

// 4.07: 0x402d60
IDirectSoundBuffer *DSndObjGetFreeBuffer(CSoundObject *pSO)
  {
  IDirectSoundBuffer *pDSB;

  if (pSO == NULL) return NULL;

  // Check current buffer
  if (pDSB = pSO->Buffers[pSO->iCurrent])
    {
    BOOL hres;
    DWORD dwStatus;

    hres = PlatformDSBufferGetStatus(pDSB, &dwStatus);
    if (!hres) dwStatus = 0;

    // Buffer is playing
    if ((dwStatus & DSBSTATUS_PLAYING) == DSBSTATUS_PLAYING)
      {
      // More buffers available, try next one
      if (pSO->iAlloc > 1)
        {
        if (++pSO->iCurrent >= pSO->iAlloc) pSO->iCurrent = 0;
        pDSB = pSO->Buffers[pSO->iCurrent];
        hres = PlatformDSBufferGetStatus(pDSB, &dwStatus);
        // Next buffer is playing too: stop and rewind it
        if (hres && (dwStatus & DSBSTATUS_PLAYING) == DSBSTATUS_PLAYING)
          {
          PlatformDSBufferStop(pDSB);
          PlatformDSBufferSetCurrentPosition(pDSB, 0);
          }
        }
      // Only one buffer available
      else
        {
        pDSB = NULL;
        }
      }

    // Buffer was lost
    if (pDSB && (dwStatus & DSBSTATUS_BUFFERLOST))
      {
      // Try restore (Port: Restore() always succeeds)
      if (!DSFillSoundBuffer(pDSB, pSO->pbWaveData, pSO->cbWaveSize))
        {
        // Restore failed
        pDSB = NULL;
        }
      }

    }

  // Return current, non-playing buffer, or NULL if failure
  return pDSB;
  }

// 4.07: 0x402e20
BOOL DSndObjPlay(CSoundObject *pSO, DWORD dwPlayFlags)
  {
  BOOL result = FALSE;

  if (!pSO)  return FALSE;

  if ( !(dwPlayFlags & DSBPLAY_LOOPING) || (pSO->iAlloc==1) )
    {
    // Get free buffer, play that
    IDirectSoundBuffer *pDSB = DSndObjGetFreeBuffer(pSO);
    if (pDSB)
      result = PlatformDSBufferPlay(pDSB, dwPlayFlags);
    }

  return result;
  }

// 4.07: 0x402e70
BOOL DSndObjPlaying(CSoundObject *pSO)
  {
  BOOL result,fPlaying=FALSE;
  DWORD dwStatus;
  int i;
  if (pSO)
    for (i=0; i<pSO->iAlloc; i++)
      {
      result=PlatformDSBufferGetStatus(pSO->Buffers[i], &dwStatus);
      if (!result) dwStatus=0;
      if ((dwStatus & DSBSTATUS_PLAYING) == DSBSTATUS_PLAYING)
        fPlaying=TRUE;
      }
  return fPlaying;
  }

// 4.07: 0x402ed0
BOOL DSndObjSetVolume(CSoundObject *pSO, LONG lVolume)
  {
  BOOL result,fSuccess=TRUE;
  if (pSO)
    for (int i=0; i<pSO->iAlloc; i++)
      {
      result=PlatformDSBufferSetVolume(pSO->Buffers[i], lVolume);
      if (!result) fSuccess=FALSE;
      }
  return fSuccess;
  }

// 4.07: 0x402f20
BOOL DSndObjStop(CSoundObject *pSO)
  {
  int i;
  if (!pSO) return FALSE;
  for (i=0; i<pSO->iAlloc; i++)
    {
    PlatformDSBufferStop(pSO->Buffers[i]);
    PlatformDSBufferSetCurrentPosition(pSO->Buffers[i], 0);
    }
  return TRUE;
  }
