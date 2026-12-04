/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 3.0 Radikal Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

// RedWolf Design DSP-Direct Timer Sound System

// Version 1.0 April 1995
//         1.1 May   1996

// Original Source: Arthur Burda/DATA BECKER

// The method wrote every sample byte straight to the Sound Blaster DSP from
// a reprogrammed timer interrupt. It now plays through the platform layer
// just like the CT-VOICE method.

#include <standard.h>

#include "platform/platform.h"

extern BYTE PlayVOCBuffer(BYTE *vocbuf);

BYTE DSPPlaySound(BYTE *vocbuf) // For VOC Files in memory
  {
  return PlayVOCBuffer(vocbuf);
  }

BYTE DSPSoundCheck(void)
  {
  return PlatformSamplePlaying();
  }

BYTE InitDSPSound(unsigned *basea)
  {
  return 1;
  }

void DeInitDSPSound(void)
  {
  PlatformStopSample();
  }
