/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Core component of a scenario file */

/* 4.07: C4Scenario.c4b is a binary dump of C4Scenario (0x3500 bytes, core
   version 1.6); Planet's text Scenario.txt came later. Planet's section
   classes keep the 4.07 field order, but 4.07 has no C4SDefinitions or
   C4SEnvironment, and each section ends in a reserve area that Default
   clears. */

#pragma once

#include <C4Id.h>
#include <C4IDList.h>
#include <C4NameList.h>

class C4Group;
class C4DefList;

class C4SVal
  {
  public:
    C4SVal(); // 4.07: 0x41c5c0
  public:
    int32_t Std,Rnd,Min,Max;
  public:
    void Set(int std=0, int rnd=0, int min=0, int max=100); // 4.07: 0x41c5e0
    int Evaluate(); // 4.07: 0x41c600
		int GetPercent(); // 4.07: 0x41c640
  };

CHECK_OFFSET(C4SVal, Std, 0x0);
CHECK_OFFSET(C4SVal, Rnd, 0x4);
CHECK_OFFSET(C4SVal, Min, 0x8);
CHECK_OFFSET(C4SVal, Max, 0xc);
CHECK_SIZE(C4SVal, 0x10);

// C4SHead::C4XVerMode (4.07 only; the name is invented)
const int C4S_C4XVer_Any     = 0,
          C4S_C4XVer_Exact   = 1, // Only C4XVer1.C4XVer2 C4XVer3 may run it
          C4S_C4XVer_Minimum = 2; // C4XVer1.C4XVer2 C4XVer3 or higher

class C4SHead
  {
  public:
		int32_t Ver1,Ver2; // Core version, 1.6
    char Title[C4MaxTitle+1];
		char MissionAccess[C4MaxName+1]; // Needs this entry in the player's mission access list (NoMissionAccess)
		char AddOnKey[C4MaxName+1]; // 4.07: registration-key name of an add-on; needs a key computed from the registered name (IsUnregisteredExtension). Name invented
    int32_t EnableRoundOptions;
		int32_t Unknown0x24c; // 4.07?: Default sets 0; zero in all data; the engine never reads it
    int32_t Icon;
		int32_t Replay; // 4.07: a recorded demo that only starts in replay mode (CloseRecord sets 1; Planet has NoInitialize here)
		int32_t EnableUnregisteredAccess;
		int32_t MaxPlayer;
		int32_t C4XVerMode; // 4.07: C4S_C4XVer_*; OpenScenario checks C4XVer1-3 by it
		int32_t C4XVer1,C4XVer2,C4XVer3;
		int32_t fbuf[43]; // Reserve, cleared by Default
  public:
    void Default(); // 4.07: 0x41caa0
		BOOL NoMissionAccess(const char *szMissionAccess); // 4.07: 0x41cb10
		BOOL IsUnregisteredExtension(const char *szRegName, const char *szKeyList); // 4.07: 0x41cbc0
  };

CHECK_OFFSET(C4SHead, Ver1,                     0x000);
CHECK_OFFSET(C4SHead, Ver2,                     0x004);
CHECK_OFFSET(C4SHead, Title,                    0x008);
CHECK_OFFSET(C4SHead, MissionAccess,            0x209);
CHECK_OFFSET(C4SHead, AddOnKey,                 0x228);
CHECK_OFFSET(C4SHead, EnableRoundOptions,       0x248);
CHECK_OFFSET(C4SHead, Unknown0x24c,             0x24c);
CHECK_OFFSET(C4SHead, Icon,                     0x250);
CHECK_OFFSET(C4SHead, Replay,                   0x254);
CHECK_OFFSET(C4SHead, EnableUnregisteredAccess, 0x258);
CHECK_OFFSET(C4SHead, MaxPlayer,                0x25c);
CHECK_OFFSET(C4SHead, C4XVerMode,               0x260);
CHECK_OFFSET(C4SHead, C4XVer1,                  0x264);
CHECK_OFFSET(C4SHead, C4XVer2,                  0x268);
CHECK_OFFSET(C4SHead, C4XVer3,                  0x26c);
CHECK_OFFSET(C4SHead, fbuf,                     0x270);
CHECK_SIZE(C4SHead, 0x31c);

class C4SGame
  {
  public:
		int32_t Mode;
    int32_t Elimination;
    int32_t EnableRemoveFlag;
		int32_t EnableSurrender;
		int32_t AverageScore; // 4.07?: if set, every player's round score is the average value gain of all players (C4Player::Evaluate). Name invented; Default sets 1
		int32_t fbuf[49]; // Reserve, cleared by Default
    // Player winning - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    int32_t ValueGain; // If nonzero and value gain is equal or higher
    // Cooperative game over - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
		C4IDList CreateObjects; // If all these objects exist
    C4IDList ClearObjects; // If fewer than these objects exist
    C4NameList ClearMaterial; // If less than these materials exist
		int32_t CooperativeGoal; // Master selection for Frontend
		int32_t fbuf2[99]; // Reserve, cleared by Default
  public:
    void Default(); // 4.07: 0x41cc90
		// 4.07 Clonk4.exe: 0x41d2f0 (frontend only; defined in src/frontend/FrontendEngine.cpp): ValueGain=0, CreateObjects, ClearObjects, ClearMaterial cleared
		void ClearCooperativeGoals();
		// 4.07: 0x41ccf0 (returns 0; the same COMDAT-folded stub serves as C4SLandscape::GetDifficulty)
		int GetDifficulty();
  };

CHECK_OFFSET(C4SGame, Mode,             0x000);
CHECK_OFFSET(C4SGame, Elimination,      0x004);
CHECK_OFFSET(C4SGame, EnableRemoveFlag, 0x008);
CHECK_OFFSET(C4SGame, EnableSurrender,  0x00c);
CHECK_OFFSET(C4SGame, AverageScore,     0x010);
CHECK_OFFSET(C4SGame, fbuf,             0x014);
CHECK_OFFSET(C4SGame, ValueGain,        0x0d8);
CHECK_OFFSET(C4SGame, CreateObjects,    0x0dc);
CHECK_OFFSET(C4SGame, ClearObjects,     0x1cc);
CHECK_OFFSET(C4SGame, ClearMaterial,    0x2bc);
CHECK_OFFSET(C4SGame, CooperativeGoal,  0x41c);
CHECK_OFFSET(C4SGame, fbuf2,            0x420);
CHECK_SIZE(C4SGame, 0x5ac);

// Game mode

const int C4S_Cooperative		= 0,
					C4S_Melee					= 1;

// Player elimination

const int C4S_KillTheCaptain = 0,
          C4S_EliminateCrew  = 1,
          C4S_CaptureTheFlag = 2;

// Cooperative goals

const int C4S_NoGoal			= 0,
					C4S_Goldmine		= 1,
					C4S_Monsterkill = 2,
					C4S_ValueGain		= 3,
					C4S_Extended    = 4;

class C4SPlrStart
  {
  public:
    C4SVal Crew; // Number of ready crew (Planet: obsolete)
    C4SVal Wealth;
    int32_t PositionX,PositionY;
    C4IDList ReadyBase;
    C4IDList ReadyVehic;
    C4IDList ReadyMaterial;
    C4IDList BuildKnowledge;
    C4IDList HomeBaseMaterial;
    C4IDList HomeBaseProduction;
		C4IDList Magic;
		int32_t fbuf[40]; // Reserve, cleared by Default
  public:
    void Default(); // 4.07: 0x41cd00
		int GetDifficulty(C4DefList &rDefs); // 4.07: 0x41cd50
		// 4.07 Clonk4.exe: 0x41d370 (frontend only; defined in src/frontend/FrontendEngine.cpp): compares copies with PositionX/Y
		// zeroed (operator== with MemEqual over 0x758 bytes, inline)
		bool EquipmentEqual(C4SPlrStart &rhs);
  };

CHECK_OFFSET(C4SPlrStart, Crew,               0x000);
CHECK_OFFSET(C4SPlrStart, Wealth,             0x010);
CHECK_OFFSET(C4SPlrStart, PositionX,          0x020);
CHECK_OFFSET(C4SPlrStart, PositionY,          0x024);
CHECK_OFFSET(C4SPlrStart, ReadyBase,          0x028);
CHECK_OFFSET(C4SPlrStart, ReadyVehic,         0x118);
CHECK_OFFSET(C4SPlrStart, ReadyMaterial,      0x208);
CHECK_OFFSET(C4SPlrStart, BuildKnowledge,     0x2f8);
CHECK_OFFSET(C4SPlrStart, HomeBaseMaterial,   0x3e8);
CHECK_OFFSET(C4SPlrStart, HomeBaseProduction, 0x4d8);
CHECK_OFFSET(C4SPlrStart, Magic,              0x5c8);
CHECK_OFFSET(C4SPlrStart, fbuf,               0x6b8);
CHECK_SIZE(C4SPlrStart, 0x758);

class C4SLandscape
  {
  public:
    C4SVal VegLevel;
    C4IDList Vegetation;
    C4SVal InEarthLevel;
    C4IDList InEarth;
    int32_t BottomOpen,TopOpen;
    int32_t LeftOpen,RightOpen;
    int32_t AutoScanSideOpen;
    char SkyDef[C4MaxDefString+1];
    int32_t SkyDefFade[6];
    // Dynamic map
    C4SVal MapWdt,MapHgt,MapZoom;
    C4SVal Amplitude,Phase,Period,Random;
    C4SVal LiquidLevel;
    int32_t MapPlayerExtend;
    C4NameList Layers;
		char Liquid[C4M_MaxDefName+1];
		int32_t fbuf[92]; // Reserve (0x170 bytes); Default clears 0x180 bytes from here, see C4Scenario::Default
  public:
    void Default(); // 4.07: 0x41ce30
		void GetMapSize(int &rWdt, int &rHgt, int iPlayerNum); // 4.07: 0x41cf40
  };

CHECK_OFFSET(C4SLandscape, VegLevel,         0x000);
CHECK_OFFSET(C4SLandscape, Vegetation,       0x010);
CHECK_OFFSET(C4SLandscape, InEarthLevel,     0x100);
CHECK_OFFSET(C4SLandscape, InEarth,          0x110);
CHECK_OFFSET(C4SLandscape, BottomOpen,       0x200);
CHECK_OFFSET(C4SLandscape, TopOpen,          0x204);
CHECK_OFFSET(C4SLandscape, LeftOpen,         0x208);
CHECK_OFFSET(C4SLandscape, RightOpen,        0x20c);
CHECK_OFFSET(C4SLandscape, AutoScanSideOpen, 0x210);
CHECK_OFFSET(C4SLandscape, SkyDef,           0x214);
CHECK_OFFSET(C4SLandscape, SkyDefFade,       0x27c);
CHECK_OFFSET(C4SLandscape, MapWdt,           0x294);
CHECK_OFFSET(C4SLandscape, MapHgt,           0x2a4);
CHECK_OFFSET(C4SLandscape, MapZoom,          0x2b4);
CHECK_OFFSET(C4SLandscape, Amplitude,        0x2c4);
CHECK_OFFSET(C4SLandscape, Phase,            0x2d4);
CHECK_OFFSET(C4SLandscape, Period,           0x2e4);
CHECK_OFFSET(C4SLandscape, Random,           0x2f4);
CHECK_OFFSET(C4SLandscape, LiquidLevel,      0x304);
CHECK_OFFSET(C4SLandscape, MapPlayerExtend,  0x314);
CHECK_OFFSET(C4SLandscape, Layers,           0x318);
CHECK_OFFSET(C4SLandscape, Liquid,           0x478);
CHECK_OFFSET(C4SLandscape, fbuf,             0x498);
CHECK_SIZE(C4SLandscape, 0x608);

class C4SWeather
  {
  public:
    C4SVal Climate;
    C4SVal StartSeason,YearSpeed;
    C4SVal Rain,Lightning,Wind;
		char Precipitation[C4M_MaxName+1];
		int32_t fbuf[100]; // Reserve, cleared by Default
  public:
    void Default(); // 4.07: 0x41cf90
		int GetDifficulty(); // 4.07: 0x41d000
  };

CHECK_OFFSET(C4SWeather, Climate,       0x00);
CHECK_OFFSET(C4SWeather, StartSeason,   0x10);
CHECK_OFFSET(C4SWeather, YearSpeed,     0x20);
CHECK_OFFSET(C4SWeather, Rain,          0x30);
CHECK_OFFSET(C4SWeather, Lightning,     0x40);
CHECK_OFFSET(C4SWeather, Wind,          0x50);
CHECK_OFFSET(C4SWeather, Precipitation, 0x60);
CHECK_OFFSET(C4SWeather, fbuf,          0x70);
CHECK_SIZE(C4SWeather, 0x200);

class C4SAnimals
  {
  public:
    C4IDList FreeLife;
		C4IDList EarthNest;
		int32_t fbuf[100]; // Reserve, cleared by Default
  public:
    void Default(); // 4.07: 0x41d0e0
		int GetDifficulty(C4DefList &rDefs); // 4.07: 0x41d100
  };

CHECK_OFFSET(C4SAnimals, FreeLife,  0x000);
CHECK_OFFSET(C4SAnimals, EarthNest, 0x0f0);
CHECK_OFFSET(C4SAnimals, fbuf,      0x1e0);
CHECK_SIZE(C4SAnimals, 0x370);

class C4SDisasters
  {
  public:
    C4SVal Volcano;
    C4SVal Earthquake;
    C4SVal Meteorite;
		int32_t fbuf[100]; // Reserve, cleared by Default
  public:
    void Default(); // 4.07: 0x41d230
		int GetDifficulty(); // 4.07: 0x41d250
  };

CHECK_OFFSET(C4SDisasters, Volcano,    0x00);
CHECK_OFFSET(C4SDisasters, Earthquake, 0x10);
CHECK_OFFSET(C4SDisasters, Meteorite,  0x20);
CHECK_OFFSET(C4SDisasters, fbuf,       0x30);
CHECK_SIZE(C4SDisasters, 0x1c0);

class C4SRealism
  {
  public:
    int32_t ConstructionNeedsMaterial;
		int32_t MassAffectsPushing; // 4.07: pushing force is divided by the pushed object's mass (C4Object::Push). Name invented
    int32_t StructuresNeedEnergy;
		int32_t StructuresSnowIn; // 4.07: if 0, structures dig free Snow and FlyAshes inside their shape (C4Object::Execute). Name invented
		int32_t fbuf[100]; // Reserve, cleared by Default
  public:
    void Default(); // 4.07: 0x41d130
		int GetDifficulty(); // 4.07: 0x41d160
  };

CHECK_OFFSET(C4SRealism, ConstructionNeedsMaterial, 0x00);
CHECK_OFFSET(C4SRealism, MassAffectsPushing,        0x04);
CHECK_OFFSET(C4SRealism, StructuresNeedEnergy,      0x08);
CHECK_OFFSET(C4SRealism, StructuresSnowIn,          0x0c);
CHECK_OFFSET(C4SRealism, fbuf,                      0x10);
CHECK_SIZE(C4SRealism, 0x1a0);

class C4Scenario
  {
  public:
    C4Scenario(); // 4.07: 0x41c670
  public:
    C4SHead					Head;
    C4SGame					Game;
    C4SPlrStart			PlrStart[C4S_MaxPlayer];
    C4SLandscape		Landscape;
    C4SAnimals			Animals;
    C4SWeather			Weather;
    C4SDisasters		Disasters;
    C4SRealism			Realism;
  public:
    void Default(); // 4.07: 0x41c820
    BOOL Load(C4Group &hGroup); // 4.07: 0x41ca10
		BOOL Save(C4Group &hGroup); // 4.07: 0x41ca80
		// Port: loads the core from a memory copy of C4Scenario.c4b (Load's checks)
		BOOL LoadFromBuffer(const BYTE *bpBuf, size_t iSize);
		BOOL Valid();
		// 4.07 only: difficulty rating 0..100 of one player's start (iPlayer
		// 0..3) or of all four (other values), for the frontend's scenario list
		int GetDifficulty(int iPlayer, C4DefList &rDefs); // 4.07: 0x41c890
  };

CHECK_OFFSET(C4Scenario, Head,      0x0000);
CHECK_OFFSET(C4Scenario, Game,      0x031c);
CHECK_OFFSET(C4Scenario, PlrStart,  0x08c8);
CHECK_OFFSET(C4Scenario, Landscape, 0x2628);
CHECK_OFFSET(C4Scenario, Animals,   0x2c30);
CHECK_OFFSET(C4Scenario, Weather,   0x2fa0);
CHECK_OFFSET(C4Scenario, Disasters, 0x31a0);
CHECK_OFFSET(C4Scenario, Realism,   0x3360);
CHECK_SIZE(C4Scenario, 0x3500);

// 4.07 only: helpers of C4Scenario::GetDifficulty. The parameter types
// are read from the stack use (an int, a double weight, two sums). 4.07?
void AddWeightedRating(int iRating, double dWeight, int *ipSum, int *ipWeightSum); // 4.07: 0x41bfb0
int RatingPercent(int iSum, int iWeightSum); // 4.07: 0x41bfe0
