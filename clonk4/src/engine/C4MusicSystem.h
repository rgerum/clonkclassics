/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Plays MIDI music from Music.c4g */

/* 4.07: no instance; the cdecl functions work on file-static globals, so
   they are static members here. Play extracts a random *.mid from
   Music.c4g to the temp path as Music.tmp and plays it with PlayMidi;
   the MCI notification (NotifySuccess) clears fPlaying so that Execute
   starts the next song. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

class C4MusicSystem
  {
  public:
    static BOOL Play(); // 4.07: 0x41fbd0
    static void NotifySuccess(); // 4.07: 0x41fc80
    static BOOL Init(); // 4.07: 0x41fc90 (opens Music.c4g and plays; 4.07? the return value is lost, C4Game::Init tests it)
    static void Clear(); // 4.07: 0x41fcc0
    static void Execute(); // 4.07: 0x41fcf0 (every 35 frames)
  };

extern C4Group MusicFile;     // 4.07: 0x494398 (static ctor 0x41fba0, dtor 0x41fbc0)
extern BOOL fMusicPlaying;    // 4.07: 0x4960d0

// Compiler-generated static construction of MusicFile.
void MusicFile_ctor(); // 4.07: 0x41fba0
void MusicFile_atexit(); // 4.07: 0x41fbb0 (registers the destructor 0x41fbc0)
