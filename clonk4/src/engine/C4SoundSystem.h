/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Handles the sound bank and plays effects using DSoundX */

/* 4.07: the sound system has no instance. Its functions are cdecl and work
   on file-static globals (the Sound.c4g group and a linked list of loaded
   effects), so they are static members here. Effects are loaded on demand
   from Sound.c4g or the scenario file and unloaded when they have not been
   used for a while (Execute). */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

struct CSoundObject; // DSoundX.h

const int C4MaxSoundName = 100;

const int SoundUnloadTime = 60, SoundMaxUnloadSize = 100000; // C4SoundSystem::Execute: unload after 60-60*Length/100000 seconds

// 4.07: sizeof 0x80 (operator new in AddEffect; the ctor zeroes 0x80 bytes)
class C4SoundEffect
  {
  public:
    C4SoundEffect(); // 4.07: 0x42cd50
  public:
    char Name[C4MaxSoundName+1]; // +0x00 (with extension)
    int UsageTime;               // +0x68 Game.Time of the last use
    int WaveSize;                // +0x6c
    BYTE *WaveBuffer;            // +0x70
    CSoundObject *DSObj;         // +0x74
    int LoopLevel;               // +0x78 number of looping requests (Play(1) adds, Play(-1) removes)
    C4SoundEffect *Next;         // +0x7c
  public:
    void Clear(); // 4.07: 0x42cd90
    BOOL Load(const char *szFileName, C4Group &hGroup); // 4.07: 0x42cde0
    void Play(int iMode); // 4.07: 0x42ce80 (0 once, 1 add a loop, -1 remove a loop)
    BOOL Stop(); // 4.07: 0x42cf10
    BOOL Playing(); // 4.07: 0x42cf30
    void SetVolume(int iVolume); // 4.07: 0x42cf40 (0..100)
  };

class C4SoundSystem
  {
  public:
    static BOOL EffectInBank(const char *szSound); // 4.07: 0x42cfb0
    static C4SoundEffect *AddEffect(const char *szSound); // 4.07: 0x42d020 (Sound.c4g first, then the scenario file)
    static C4SoundEffect *GetEffect(const char *szSound); // 4.07: 0x42d100 ('*' becomes a random digit)
    static BOOL Init(); // 4.07: 0x42d2e0 (opens Sound.c4g)
    static void Clear(); // 4.07: 0x42d310
    static void Execute(); // 4.07: 0x42d350
  };

extern C4Group SoundFile;            // 4.07: 0x49bb20 (static ctor 0x42cf80, dtor 0x42cfa0)
extern int SoundEffectCount;         // 4.07: 0x49d858 (counted by Execute)
extern int SoundEffectBytes;         // 4.07: 0x49d85c (counted by Execute)
extern C4SoundEffect *FirstSound;    // 4.07: 0x49d860

BOOL SoundEffect(const char *szSound, int iLoop=0, int iVolume=100); // 4.07: 0x42d220
BOOL SoundLevel(const char *szSound, int iLevel); // 4.07: 0x42d260 (a looping sound at volume iLevel; 0 stops it)

// Compiler-generated static construction of SoundFile.
void SoundGroup_static_init(); // 4.07: 0x42cf80
void SoundGroup_static_atexit(); // 4.07: 0x42cf90 (registers the destructor 0x42cfa0)
