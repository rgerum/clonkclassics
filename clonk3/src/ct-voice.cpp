/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 3.0 Radikal Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

// RedWolf Design CT-VOICE Support System

// Version 1.0 May 1995 for CLONK A.P.E.
//         1.1 May 1996 for CLONK 3 Radikal

// The CT-VOICE.DRV Sound Blaster driver is replaced by the SDL audio output
// of the platform layer. VOC loading is unchanged.

#include <standard.h>
#include <stdfile.h>

#include "platform/platform.h"

//------------------------------ VOC playback --------------------------------

// Plays the first sample data block of a VOC file in memory.
BYTE PlayVOCBuffer(BYTE *vocbuf)
  {
  DWRD smplen,freq;
  if (!vocbuf) return 0;
  vocbuf+=vocbuf[20]+256*vocbuf[21]; // Header offset -> 1st Block
  if (*vocbuf!=1) return 0; // Not a new sample data block
  smplen=vocbuf[1]+256L*vocbuf[2]+65536L*vocbuf[3]-2; // block length-head
  freq=1000000L/(256-vocbuf[4]); // sample rate
  if (vocbuf[5]!=0) return 0; // Sample is packed!
  PlatformPlaySample(vocbuf+6,smplen,freq);
  return 1;
  }

BYTE LoadVOC(char *fname, BYTE **buf)
  {
  BYTE errv;
  DWRD size;

  if ((errv=InitBFI(fname))!=0) return 10+errv;

  size=BFIFileLength(); if (!Inside(size,1,50000)) { DeInitBFI(); return 2; }

  if (!(*buf=new BYTE [size])) { DeInitBFI(); return 1; }

  if ((errv=GetBFI(*buf,size))!=0) { delete [] *buf; return 10+errv; }

  if ((errv=DeInitBFI())!=0) { delete [] *buf; return 10+errv; }

  if (!SEqual((char*)*buf,"Creative")) { delete [] *buf; return 3; }

  return 0;

  } // Returns 0:NoError 1:InsufMem 2:SizeError 3:NotVOC 10+n:BFI-Error

void DestroyVOC(BYTE **buf)
  {
  delete [] *buf;
  *buf=NULL;
  }

// I N T E R F A C E /////////////////////////////////////////////////////////

char *CTVErrMsg(int errcode)
  {
  static char *ctverrmsg[8]={"Kein Fehler aufgetreten",
			     "Datei nicht gefunden",
			     "Nicht genug Speicher",
			     "Fehler beim Lesen der Datei",
			     "Datei ist kein CT-VOICE Treiber",
			     "Falsche CT-VOICE Treiberversion",
			     "Treiber I/O-Fehler",
			     "Treiber DMA-Fehler"
			    };
  static char unkerrmsg[50];

  if (Inside(errcode,0,7)) return ctverrmsg[errcode];
  sprintf(unkerrmsg,"Unbekannter Fehlercode %d",errcode);
  return unkerrmsg;
  }

BYTE InitCTVSound(char *ctvname, unsigned port, unsigned irq)
  {
  return 0;
  } // returns ErrMsg code

void CTVoiceStop(void)
  {
  PlatformStopSample();
  }

void DeInitCTVSound(void)
  {
  CTVoiceStop();
  }

void CTVPlaySound(BYTE *vocbuf)
  {
  PlayVOCBuffer(vocbuf);
  }

BYTE CTVSoundCheck(void)
  {
  return PlatformSamplePlaying();
  }

// BLASTER AUTODETECTION /////////////////////////////////////////////////////

BYTE AutodetectBlaster(unsigned *port, unsigned *irq, char *path)
  {
  *port=0x220; *irq=5;
  SCopy("SDL",path);
  return 1;
  }
