/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Handles the sound bank and plays effects using DSoundX */

/* 4.07: no instance; the effects are a linked list (FirstSound) loaded on
   demand from Sound.c4g or the scenario file. SoundFile, FirstSound and
   the statistics are defined in C4Globals.cpp. */

#include <C4Include.h>
#include <DSoundX.h>

// 4.07: 0x42cd50
C4SoundEffect::C4SoundEffect()
  {
  ZeroMem(this,sizeof(C4SoundEffect)); // 4.07: 0x80
  Name[0]=0;
  WaveBuffer=NULL;
  DSObj=NULL;
  Next=NULL;
  UsageTime=GameTime;
  }

// 4.07: 0x42cd90
void C4SoundEffect::Clear()
  {
  if (DSObj) DSndObjStop(DSObj);
  Name[0]=0;
  UsageTime=GameTime;
  if (DSObj) DSndObjDestroy(DSObj); DSObj=NULL;
  if (WaveBuffer) delete [] WaveBuffer; WaveBuffer=NULL;
  }

// 4.07: 0x42cde0
BOOL C4SoundEffect::Load(const char *szFileName, C4Group &hGroup)
  {
  // Sound check
  if (!Game.Config.RXSound) return FALSE;
  Clear();
  // Locate sound in file
  if (!hGroup.AccessEntry(szFileName,&WaveSize)) return FALSE;
  // Allocate wave buffer, load sound, create sound object
  if ( !(WaveBuffer = new BYTE [WaveSize])
    || !hGroup.Read(WaveBuffer,WaveSize)
    || !(DSObj = DSndObjCreate(WaveBuffer,1)) )
      { Clear(); return FALSE; }
  // Set name
  SCopyL(szFileName,Name,C4MaxSoundName);
  // Set usage time
  UsageTime=GameTime;
  return TRUE;
  }

// 4.07: 0x42ce80
void C4SoundEffect::Play(int iMode)
  {
  UsageTime=GameTime;
  // Sound check
  if (!Game.Config.RXSound) return;
  switch (iMode)
    {
    // Remove a loop request
    case -1:
      if (LoopLevel==1) DSndObjStop(DSObj);
      if (LoopLevel>0) LoopLevel--;
      break;
    // Single sound effect (not while looping)
    case 0:
      if (LoopLevel==0) DSndObjPlay(DSObj,0);
      break;
    // Add a loop request
    case +1:
      if (!Game.Config.RXSoundLoops) break;
      if (LoopLevel==0) DSndObjPlay(DSObj,DSBPLAY_LOOPING);
      LoopLevel++;
      break;
    }
  }

// 4.07: 0x42cf10
BOOL C4SoundEffect::Stop()
  {
  // Sound check
  if (!Game.Config.RXSound) return FALSE;
  // Stop sound
  LoopLevel=0;
  return DSndObjStop(DSObj);
  }

// 4.07: 0x42cf30
BOOL C4SoundEffect::Playing()
  {
  return DSndObjPlaying(DSObj);
  }

// 4.07: 0x42cf40
void C4SoundEffect::SetVolume(int iVolume)
  {
  iVolume=BoundBy(iVolume,0,100);
  DSndObjSetVolume(DSObj,(iVolume-100)*25); // 0 DB / -25 DB
  }

// 4.07: 0x42cf80
void SoundGroup_static_init()
  {
  // Port: the compiler-generated construction of SoundFile (C4Group ctor);
  // C4Globals.cpp's definition constructs it.
  }

// 4.07: 0x42cf90
void SoundGroup_static_atexit()
  {
  // Port: atexit(SoundFile destructor); the C++ runtime does it.
  }

// 4.07: 0x42cfb0
BOOL C4SoundSystem::EffectInBank(const char *szSound)
  {
  C4SoundEffect *pSfx;
  char szName[C4MaxSoundName+4]; // 4.07: 0x68 byte local
  // Compose name (with extension)
  SCopyL(szSound,szName,C4MaxSoundName-4);
  SAppend(".wav",szName);
  // Search bank
  for (pSfx=FirstSound; pSfx; pSfx=pSfx->Next)
    if (SEqual(szName,pSfx->Name))
      return TRUE;
  return FALSE;
  }

// 4.07: 0x42d020
C4SoundEffect* C4SoundSystem::AddEffect(const char *szSound)
  {
  C4SoundEffect *nsfx;
  // Allocate new bank entry
  if (!( nsfx=new C4SoundEffect )) return NULL;
  // Load sound to entry
  if (!nsfx->Load(szSound,SoundFile))
    if (!nsfx->Load(szSound,Game.ScenarioFile))
      { nsfx->Clear(); delete nsfx; return NULL; }
  // Add sound to bank
  nsfx->Next=FirstSound;
  FirstSound=nsfx;
  return nsfx;
  }

// 4.07: 0x42d100
C4SoundEffect* C4SoundSystem::GetEffect(const char *szSound)
  {
  C4SoundEffect *pSfx;
  char szName[C4MaxSoundName+4]; // 4.07: 0x68 byte local
  int iNumber;
  // Compose name (with extension)
  SCopyL(szSound,szName,C4MaxSoundName-4);
  SAppend(".wav",szName);
  // Random variation: '*' becomes a digit 1..count (at most 9)
  if (SCharCount('*',szName))
    {
    if (!(iNumber=SoundFile.EntryCount(szName)))
      if (!(iNumber=Game.ScenarioFile.EntryCount(szName)))
        return NULL;
    iNumber=BoundBy(SafeRandom(iNumber)+1,1,9);
    SReplaceChar(szName,'*','0'+iNumber);
    }
  // Find bank entry
  for (pSfx=FirstSound; pSfx; pSfx=pSfx->Next)
    if (SEqual(szName,pSfx->Name))
      break;
  // Not in bank, try add
  if (!pSfx)
    if (!(pSfx = AddEffect(szName)))
      return NULL;
  return pSfx;
  }

// 4.07: 0x42d220
BOOL SoundEffect(const char *szSound, int iLoop, int iVolume)
  {
  if (Game.Config.RXSound)
    {
    C4SoundEffect *csfx;
    if (!(csfx=C4SoundSystem::GetEffect(szSound))) return FALSE;
    csfx->SetVolume(iVolume);
    csfx->Play(iLoop);
    }
  return TRUE;
  }

// 4.07: 0x42d260
BOOL SoundLevel(const char *szSound, int iLevel)
  {
  if (Game.Config.RXSound)
    {
    C4SoundEffect *csfx;
    // Stop a loaded sound
    if (!iLevel)
      if (C4SoundSystem::EffectInBank(szSound))
        {
        if (!(csfx=C4SoundSystem::GetEffect(szSound))) return FALSE;
        csfx->Stop();
        return TRUE;
        }
    // 4.07: level 0 for a sound that is not loaded yet loads and loops it
    // at volume 0
    if (!(csfx=C4SoundSystem::GetEffect(szSound))) return FALSE;
    csfx->SetVolume(iLevel);
    if (!csfx->Playing()) csfx->Play(+1);
    }
  return TRUE;
  }

// 4.07: 0x42d2e0
BOOL C4SoundSystem::Init()
  {
  // Open sound file
  return SoundFile.Open(C4Config::AtExePath("Sound.c4g"));
  }

// 4.07: 0x42d310
void C4SoundSystem::Clear()
  {
  // Clear sound bank
  C4SoundEffect *csfx,*next;
  for (csfx=FirstSound; csfx; csfx=next)
    { next=csfx->Next; csfx->Clear(); delete csfx; }
  FirstSound=NULL;
  // Close sound file
  SoundFile.Close();
  }

// 4.07: 0x42d350
void C4SoundSystem::Execute()
  {
  // Sound effect statistics & unload check
  C4SoundEffect *csfx,*next=NULL,*prev=NULL;
  SoundEffectBytes=0;
  SoundEffectCount=0;
  for (csfx=FirstSound; csfx; csfx=next)
    {
    next=csfx->Next;
    SoundEffectCount++;
    SoundEffectBytes+=csfx->WaveSize;
    // Unload check
    if ( (GameTime-csfx->UsageTime > SoundUnloadTime-SoundUnloadTime*csfx->WaveSize/SoundMaxUnloadSize)
      && !csfx->Playing() )
      {
      if (prev) prev->Next=next;
      else FirstSound=next;
      csfx->Clear(); delete csfx;
      }
    else
      prev=csfx;
    }
  }
