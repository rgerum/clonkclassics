/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Game configuration as stored in registry */

/* 4.07: C4Config is the first member of C4Game (Game.Config at 0x44c9a0),
   not Planet's separate global. It is loaded by hand from the registry
   (HKCU "Software\RedWolf Design\Clonk 4\" with the sections General,
   Graphics, Sound and Controls); Planet's CStdConfig value map came later.
   Port: the registry becomes a config file with the same key names. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

const int C4CFG_MaxUserName  = 0x33,  // 4.07: registry reads with these sizes
          C4CFG_MaxRegCode   = 0xb,
          C4CFG_MaxCodeList  = 0x1f5,
          C4CFG_MaxFontName  = 0x65,
          C4CFG_MaxPath      = 0x201;

// Resolution index (Config.Resolution): 0 320x200, 1 640x480, 2 800x600, 3 1024x768
const int C4CFG_Res320x200  = 0,
          C4CFG_Res640x480  = 1,
          C4CFG_Res800x600  = 2,
          C4CFG_Res1024x768 = 3;

// 4.07: sizeof 0xbe0 (ZeroMem in the constructor)
class C4Config
  {
  public:
    C4Config(); // 4.07: 0x40b8f0
  public:
    // General
    char UserName[C4CFG_MaxUserName];           // +0x000 General\UserName (Game+0 is passed as the registered name)
    char RegCode[C4CFG_MaxRegCode];             // +0x033 General\RegCode
    char AddOnRegCodes[C4CFG_MaxCodeList];      // +0x03e General\AddOnRegCodes
    char MissionPasswords[C4CFG_MaxCodeList];   // +0x233 General\MissionPasswords (the only value Save writes)
    char Language[3];                           // +0x428 General\Language ("DE" by default; "DE" loads no language DLL)
    // Graphics
    int32_t Resolution;                         // +0x42c Graphics\Resolution 0..3 (default 1)
    int32_t ResX, ResY;                         // +0x430, +0x434 derived from Resolution
    int32_t MergeSplitscreens;                  // +0x438
    int32_t TrackProjectiles;                   // +0x43c (Player::SetViewMode ignores target view without it)
    int32_t ShowEnergyShortage;                 // +0x440
    int32_t ShowBaseCommandOptions;             // +0x444
    int32_t AnnounceDeath;                      // +0x448 (FnDeathAnnounce)
    int32_t AnnounceStuck;                      // +0x44c
    int32_t AnnounceNoEntrance;                 // +0x450
    // Sound
    int32_t RXSound;                            // +0x454
    int32_t RXSoundLoops;                       // +0x458
    int32_t RXMusic;                            // +0x45c
    int32_t RXSpeech;                           // +0x460
    int32_t RXSubtitles;                        // +0x464 (default 0)
    // Font
    char RXFontName[C4CFG_MaxFontName];         // +0x468 General\RXFontName ("MS Sans Serif")
    int32_t RXFontSize;                         // +0x4d0 General\RXFontSize (10)
    // Controls
    WORD Keyboard[C4MaxKeyboardSet][C4MaxKey];  // +0x4d4 Controls\Kbd%dKey%d (virtual key codes; defaults DefaultKeyboard)
    int32_t Gamepad[C4MaxKeyboardSet][C4MaxKey];// +0x524 Controls\Pad%dKey%d (button number, -1 none; defaults DefaultGamepad)
    // Graphics (continued)
    int32_t LargeSkyDefs;                       // +0x5c4
    int32_t ColorAnimation;                     // +0x5c8
    int32_t LowFPS;                             // +0x5cc 4.07?: set to 25, not in the registry; ExecuteSecond sets the low-FPS flag (0x44c78c) when FPS <= LowFPS
    int32_t Smoke;                              // +0x5d0 Graphics\Smoke 0..2
    // General (continued)
    int32_t EnableAbort;                        // +0x5d4
    int32_t DebugMode;                          // +0x5d8
    // Paths
    char ExePath[C4CFG_MaxPath];                // +0x5dc from GetModuleFileName
    char TempPath[C4CFG_MaxPath];               // +0x7dd General\TempPath
    char LogPath[C4CFG_MaxPath];                // +0x9de General\LogPath
  public:
    void Load();     // 4.07: 0x40b910
    void Save();     // 4.07: 0x40beb0
    BOOL Registered(); // 4.07: 0x40bdf0 (RegCode == CalcRegistrationCode(UserName,"Monsterangriff"))
    // 4.07: cdecl; these build the path in AtPathFilename from Game.Config's paths
    static const char *AtExePath(const char *szFilename);  // 4.07: 0x40be20
    static const char *AtTempPath(const char *szFilename); // 4.07: 0x40be50
    static const char *AtLogPath(const char *szFilename);  // 4.07: 0x40be80
  protected:
    // 4.07: cdecl helpers: the registry root plus szSection, then ::GetRegistryDWord
    static BOOL GetRegistryDWord(const char *szSection, const char *szValueName, DWORD *lpdwValue); // 4.07: 0x40b850 (FALSE if the value is missing)
    static int LoadBoundedDWord(const char *szSection, const char *szValueName, int iDefault, int iMin, int iMax); // 4.07: 0x40b8b0 (registry DWORD bounded to iMin..iMax)
  };

extern char AtPathFilename[_MAX_PATH+1]; // 4.07: 0x44b5a8 4.07?: size
extern const WORD DefaultKeyboard[C4MaxKeyboardSet][C4MaxKey]; // 4.07: 0x445980
extern const int DefaultGamepad[C4MaxKey]; // 4.07: 0x4459d0

// 4.07: 0x4291c0
// The ten-digit code for a name and a secret key ("Monsterangriff" for the
// registration, the extension key for add-ons). Returns a static buffer, or
// NULL for an empty name or key.
const char *CalcRegistrationCode(const char *szName, const char *szKey);
extern char RegistrationCodeBuffer[11]; // 4.07: 0x49b720 (static buffer of CalcRegistrationCode) 4.07?: size
