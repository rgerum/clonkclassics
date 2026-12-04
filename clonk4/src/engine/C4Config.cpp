/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Game configuration as stored in registry */

/* 4.07: loaded value by value from HKCU "Software\RedWolf Design\Clonk 4\"
   (Planet's CStdConfig value map came later). Only the mission passwords
   are ever written back. Port: the registry is a file (StdRegistry.cpp).
   AtPathFilename, RegistrationCodeBuffer, DefaultKeyboard and
   DefaultGamepad are defined in C4Globals.cpp. */

#include <C4Include.h>
#include <StdRegistry.h>
#include <PlatformSDL.h>

static const char *C4CFG_RegistryRoot = "Software\\RedWolf Design\\Clonk 4\\";
static const char *C4CFG_RegistryGeneral = "Software\\RedWolf Design\\Clonk 4\\General";

// 4.07: 0x40b8f0
C4Config::C4Config()
  {
  ZeroMem(this,sizeof(C4Config)); // 4.07: 0xbe0
  }

// 4.07: 0x40b850
BOOL C4Config::GetRegistryDWord(const char *szSection, const char *szValueName, DWORD *lpdwValue)
  {
  char szSubKey[100+1]; // 4.07: 0x68 byte local
  DWORD dwValue;
  SCopy(C4CFG_RegistryRoot,szSubKey);
  SAppend(szSection,szSubKey);
  if (!::GetRegistryDWord(szSubKey,szValueName,&dwValue)) return FALSE;
  *lpdwValue=dwValue;
  return TRUE;
  }

// 4.07: 0x40b8b0
int C4Config::LoadBoundedDWord(const char *szSection, const char *szValueName, int iDefault, int iMin, int iMax)
  {
  DWORD dwValue=(DWORD)iDefault;
  GetRegistryDWord(szSection,szValueName,&dwValue);
  int iValue=(int)dwValue;
  if (iValue<iMin) return iMin;
  if (iValue>iMax) return iMax;
  return iValue;
  }

// 4.07: 0x40b910
void C4Config::Load()
  {
  int cnt,cnt2;
  DWORD dwValue;

  // General
  GetRegistryString(C4CFG_RegistryGeneral,"RegCode",RegCode,C4CFG_MaxRegCode);
  GetRegistryString(C4CFG_RegistryGeneral,"UserName",UserName,C4CFG_MaxUserName);
  GetRegistryString(C4CFG_RegistryGeneral,"AddOnRegCodes",AddOnRegCodes,C4CFG_MaxCodeList);
  GetRegistryString(C4CFG_RegistryGeneral,"MissionPasswords",MissionPasswords,C4CFG_MaxCodeList);
  GetRegistryString(C4CFG_RegistryGeneral,"Language",Language,3);
  if (!Language[0]) SCopy("DE",Language);

  // Graphics
  Resolution=LoadBoundedDWord("Graphics","Resolution",1,0,3);
  switch (Resolution)
    {
    case C4CFG_Res320x200:  ResX=320;  ResY=200; break;
    case C4CFG_Res640x480:  ResX=640;  ResY=480; break;
    case C4CFG_Res800x600:  ResX=800;  ResY=600; break;
    case C4CFG_Res1024x768: ResX=1024; ResY=768; break;
    }
  MergeSplitscreens=LoadBoundedDWord("Graphics","MergeSplitscreens",1,0,1);
  TrackProjectiles=LoadBoundedDWord("Graphics","TrackProjectiles",1,0,1);
  ShowEnergyShortage=LoadBoundedDWord("Graphics","ShowEnergyShortage",1,0,1);
  ShowBaseCommandOptions=LoadBoundedDWord("Graphics","ShowBaseCommandOptions",1,0,1);
  LargeSkyDefs=LoadBoundedDWord("Graphics","LargeSkyDefs",1,0,1);
  ColorAnimation=LoadBoundedDWord("Graphics","ColorAnimation",1,0,1);
  AnnounceDeath=LoadBoundedDWord("Graphics","AnnounceDeath",1,0,1);
  AnnounceStuck=LoadBoundedDWord("Graphics","AnnounceStuck",1,0,1);
  AnnounceNoEntrance=LoadBoundedDWord("Graphics","AnnounceNoEntrance",1,0,1);

  // Font
  RXFontSize=10;
  SCopy("MS Sans Serif",RXFontName);
  GetRegistryString(C4CFG_RegistryGeneral,"RXFontName",RXFontName,C4CFG_MaxFontName);
  dwValue=(DWORD)RXFontSize;
  if (GetRegistryDWord("General","RXFontSize",&dwValue)) RXFontSize=(int)dwValue;

  // Controls
  for (cnt=0; cnt<C4MaxKeyboardSet; cnt++)
    for (cnt2=0; cnt2<C4MaxKey; cnt2++)
      {
      Keyboard[cnt][cnt2]=DefaultKeyboard[cnt][cnt2];
      sprintf(OSTR,"Kbd%dKey%d",cnt+1,cnt2+1);
      if (GetRegistryDWord("Controls",OSTR,&dwValue))
        Keyboard[cnt][cnt2]=(WORD)dwValue;
      }
  for (cnt=0; cnt<C4MaxKeyboardSet; cnt++)
    for (cnt2=0; cnt2<C4MaxKey; cnt2++)
      {
      Gamepad[cnt][cnt2]=DefaultGamepad[cnt2];
      sprintf(OSTR,"Pad%dKey%d",cnt+1,cnt2+1);
      if (GetRegistryDWord("Controls",OSTR,&dwValue))
        Gamepad[cnt][cnt2]=(int)dwValue;
      }

  // Graphics
  LowFPS=25;
  Smoke=LoadBoundedDWord("Graphics","Smoke",1,0,2);

  // Sound
  RXSound=LoadBoundedDWord("Sound","RXSound",1,0,1);
  RXSoundLoops=LoadBoundedDWord("Sound","RXSoundLoops",1,0,1);
  RXMusic=LoadBoundedDWord("Sound","RXMusic",1,0,1);
  RXSpeech=LoadBoundedDWord("Sound","RXSpeech",1,0,1);
  RXSubtitles=LoadBoundedDWord("Sound","RXSubtitles",0,0,1);

  // General
  EnableAbort=LoadBoundedDWord("General","EnableAbort",1,0,1);
  DebugMode=LoadBoundedDWord("General","DebugMode",0,0,1);

  // Paths
  GetRegistryString(C4CFG_RegistryGeneral,"TempPath",TempPath,C4CFG_MaxPath);
  SReplaceChar(TempPath,'/',Backslash); // Port: the engine's '\\' form
  if (TempPath[0]) AppendBackslash(TempPath);
  GetRegistryString(C4CFG_RegistryGeneral,"LogPath",LogPath,C4CFG_MaxPath);
  SReplaceChar(LogPath,'/',Backslash); // Port: the engine's '\\' form
  if (LogPath[0]) AppendBackslash(LogPath);
  // Port: GetModuleFileName(NULL,ExePath,0x200), TruncateFilename,
  // AppendBackslash. The engine's data directory takes the place of the
  // executable's; it is kept in the 4.07 '\\' form.
  SCopyL(PlatformDataPath(),ExePath,0x200-1);
  if (ExePath[0])
    {
    SReplaceChar(ExePath,'/',Backslash);
    AppendBackslash(ExePath);
    }
  }

// 4.07: 0x40bdf0
BOOL C4Config::Registered()
  {
  return SEqual(RegCode,CalcRegistrationCode(UserName,"Monsterangriff"));
  }

// 4.07: 0x40be20
const char *C4Config::AtExePath(const char *szFilename)
  {
  SCopy(Game.Config.ExePath,AtPathFilename);
  SAppend(szFilename,AtPathFilename);
  return AtPathFilename;
  }

// 4.07: 0x40be50
const char *C4Config::AtTempPath(const char *szFilename)
  {
  SCopy(Game.Config.TempPath,AtPathFilename);
  SAppend(szFilename,AtPathFilename);
  return AtPathFilename;
  }

// 4.07: 0x40be80
const char *C4Config::AtLogPath(const char *szFilename)
  {
  SCopy(Game.Config.LogPath,AtPathFilename);
  SAppend(szFilename,AtPathFilename);
  return AtPathFilename;
  }

// 4.07: 0x40beb0
void C4Config::Save()
  {
  if (MissionPasswords[0])
    SetRegistryString(C4CFG_RegistryGeneral,"MissionPasswords",MissionPasswords);
  }

// CalcRegistrationCode (0x4291c0) is in C4RankSystem.cpp, where 4.07 placed it.
