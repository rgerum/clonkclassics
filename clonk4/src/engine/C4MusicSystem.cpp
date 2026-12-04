/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Plays MIDI music from Music.c4g */

/* 4.07: no instance. Play picks a random *.mid from Music.c4g (SafeRandom,
   so the game's random sequence is untouched), extracts it to
   ~Music.tmp in the temp path and plays it with PlayMidi. When the song
   ends, the window procedure gets MM_MCINOTIFY and calls NotifySuccess;
   Execute then starts the next one. MusicFile and fMusicPlaying are
   defined in C4Globals.cpp. */

#include <C4Include.h>
#include <Midi.h>

// 4.07: 0x41fba0
void MusicFile_ctor()
  {
  // Port: the compiler-generated construction of MusicFile (C4Group ctor);
  // C4Globals.cpp's definition constructs it.
  }

// 4.07: 0x41fbb0
void MusicFile_atexit()
  {
  // Port: atexit(MusicFile destructor); the C++ runtime does it.
  }

// 4.07: 0x41fbd0
BOOL C4MusicSystem::Play()
  {
  char szSong[_MAX_PATH+1]; // 4.07: 0x104 byte local
  int iSong;
  // Count songs
  if (!(iSong=MusicFile.EntryCount("*.mid"))) return FALSE;
  // Pick a random one
  MusicFile.ResetSearch();
  for (iSong=SafeRandom(iSong); iSong>=0; iSong--)
    if (!MusicFile.FindNextEntry("*.mid",szSong)) return FALSE;
  // Extract to temp file and play
  if (!MusicFile.ExtractEntry(szSong,C4Config::AtTempPath("~Music.tmp"))) return FALSE;
  if (!PlayMidi(C4Config::AtTempPath("~Music.tmp"))) return FALSE;
  fMusicPlaying=TRUE;
  return TRUE;
  }

// 4.07: 0x41fc80
void C4MusicSystem::NotifySuccess()
  {
  fMusicPlaying=FALSE;
  }

// 4.07: 0x41fc90
BOOL C4MusicSystem::Init()
  {
  // Open music file
  if (!MusicFile.Open(C4Config::AtExePath("Music.c4g"))) return FALSE;
  // Play a song (tail call: Init returns Play's result)
  return Play();
  }

// 4.07: 0x41fcc0
void C4MusicSystem::Clear()
  {
  StopMidi();
  MusicFile.Close();
  EraseFile(C4Config::AtTempPath("~Music.tmp"));
  }

// 4.07: 0x41fcf0
void C4MusicSystem::Execute()
  {
  // Every 35 frames: next song if the last one has ended
  if (!iTick35)
    if (Game.Config.RXMusic)
      if (!fMusicPlaying)
        Play();
  }
