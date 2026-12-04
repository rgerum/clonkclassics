/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Play midis using mci */

/* Port: the MCI sequencer is replaced by PlatformMidiPlay/PlatformMidiStop
   (src/platform/SdlAudio.cpp). The end-of-song notification still reaches
   the window procedure as MM_MCINOTIFY. */

#include <Standard.h>
#include <StdFile.h>
#include <Midi.h>
#include <PlatformSystem.h>

// 4.07: 0x405bc0
BOOL PlayMidi(const char *sFileName)
  {
  char buf[256];
  sprintf(buf, "open %s type sequencer alias C4MUSIC", sFileName);
  // Port: mciSendString("close all",NULL,0,NULL)
  PlatformMidiStop();
  // Port: mciSendString(buf,...) and mciSendString("play C4MUSIC from 0
  // notify",NULL,0,hMainWindow) are one call; buf only documents the command.
  char szOSPath[StdOSMaxPath];
  if (!PlatformMidiPlay(StdOSPath(sFileName,szOSPath)))
    return FALSE;
  return TRUE;
  }

// 4.07: 0x405c40
BOOL StopMidi()
  {
  // Port: mciSendString("close all",NULL,0,NULL)
  PlatformMidiStop();
  return TRUE;
  }
