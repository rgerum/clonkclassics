/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Structures for object and player info components */

/* 4.07: the cores are binary struct dumps, not Planet's text cores:
   C4Player.c4b (C4PlayerInfoCore, version 0.9) in each player file and one
   *.c4o (C4ObjectInfoCore, version 0.7) per crew member in it. Planet's
   field lists match the 4.07 layouts; fields that Planet added later sit
   in what are still the fbuf reserve areas in 4.07. */

#pragma once

#include <C4Id.h>

class C4Group;
class C4DefList;
class C4RankSystem;

const int C4MaxPhysical = 100000;

class C4PhysicalInfo
  {
  public:
    int32_t Energy;
		int32_t Breath;
    int32_t Walk;
		int32_t Jump;
		int32_t Scale;
		int32_t Hangle;
		int32_t Dig;
		int32_t Swim;
    int32_t Throw;
		int32_t Push;
		int32_t Fight;
		int32_t Magic;
    int32_t CanScale;
		int32_t CanHangle;
    int32_t CanDig;
		int32_t CanConstruct;
		int32_t CanChop;
    int32_t CanSwimDig;
		int32_t CorrosionResist;
		int32_t BreatheWater;
		int32_t Float;
		int32_t fbuf[22];
	public:
		void PromotionUpdate(int iRank); // 4.07: 0x41d3b0
  };

CHECK_OFFSET(C4PhysicalInfo, Energy,          0x00);
CHECK_OFFSET(C4PhysicalInfo, Breath,          0x04);
CHECK_OFFSET(C4PhysicalInfo, Walk,            0x08);
CHECK_OFFSET(C4PhysicalInfo, Jump,            0x0c);
CHECK_OFFSET(C4PhysicalInfo, Throw,           0x20);
CHECK_OFFSET(C4PhysicalInfo, Fight,           0x28);
CHECK_OFFSET(C4PhysicalInfo, Magic,           0x2c);
CHECK_OFFSET(C4PhysicalInfo, CanScale,        0x30);
CHECK_OFFSET(C4PhysicalInfo, CanHangle,       0x34);
CHECK_OFFSET(C4PhysicalInfo, CanDig,          0x38);
CHECK_OFFSET(C4PhysicalInfo, CanConstruct,    0x3c);
CHECK_OFFSET(C4PhysicalInfo, CanChop,         0x40);
CHECK_OFFSET(C4PhysicalInfo, CorrosionResist, 0x48);
CHECK_OFFSET(C4PhysicalInfo, BreatheWater,    0x4c);
CHECK_SIZE(C4PhysicalInfo, 0xac);

class C4ObjectInfoCore
  {
  public:
    C4ObjectInfoCore(); // 4.07: 0x41d430
  public:
    int32_t Ver1,Ver2;
    C4ID id;
    char Name[C4MaxName+1];
    int32_t Participation;
    int32_t Rank;
    char RankName[C4MaxName+1];
    int32_t Experience,Rounds;
    int32_t DeathCount;
    int32_t fbuf[50]; // Always zero in 4.07 (Default clears it); Planet's TypeName, Birthday and TotalPlayingTime came later
    C4PhysicalInfo Physical;
  public:
    void Default(C4ID n_id, C4DefList *pDefs, const char *cpNames); // 4.07: 0x41d460
		void Promote(int iRank, C4RankSystem &rRanks); // 4.07: 0x41d580
    BOOL LoadNext(C4Group &hGroup); // 4.07: 0x41d510
    BOOL Add(C4Group &hGroup); // 4.07: 0x41d5c0
		// Port: loads the core from a memory copy of a *.c4o file (LoadNext's checks)
		BOOL LoadFromBuffer(const BYTE *bpBuf, size_t iSize);
		BOOL Valid();
  };

CHECK_OFFSET(C4ObjectInfoCore, Ver1,          0x000);
CHECK_OFFSET(C4ObjectInfoCore, Ver2,          0x004);
CHECK_OFFSET(C4ObjectInfoCore, id,            0x008);
CHECK_OFFSET(C4ObjectInfoCore, Name,          0x00c);
CHECK_OFFSET(C4ObjectInfoCore, Participation, 0x02c);
CHECK_OFFSET(C4ObjectInfoCore, Rank,          0x030);
CHECK_OFFSET(C4ObjectInfoCore, RankName,      0x034);
CHECK_OFFSET(C4ObjectInfoCore, Experience,    0x054);
CHECK_OFFSET(C4ObjectInfoCore, Rounds,        0x058);
CHECK_OFFSET(C4ObjectInfoCore, DeathCount,    0x05c);
CHECK_OFFSET(C4ObjectInfoCore, fbuf,          0x060);
CHECK_OFFSET(C4ObjectInfoCore, Physical,      0x128);
CHECK_SIZE(C4ObjectInfoCore, 0x1d4);

class C4RoundResult
  {
	public:
		C4RoundResult(); // 4.07: 0x41d610
  public:
    char Title[C4MaxTitle+1];
    time32_t Date;
    int32_t Duration;
    int32_t Won;
    int32_t Score,FinalScore,TotalScore;
		int32_t Bonus;
		int32_t Level;
		int32_t fbuf[10];
	public:
		void Default(); // 4.07: 0x41d620
  };

CHECK_OFFSET(C4RoundResult, Title,      0x000);
CHECK_OFFSET(C4RoundResult, Date,       0x204);
CHECK_OFFSET(C4RoundResult, Duration,   0x208);
CHECK_OFFSET(C4RoundResult, Won,        0x20c);
CHECK_OFFSET(C4RoundResult, Score,      0x210);
CHECK_OFFSET(C4RoundResult, FinalScore, 0x214);
CHECK_OFFSET(C4RoundResult, TotalScore, 0x218);
CHECK_OFFSET(C4RoundResult, Bonus,      0x21c);
CHECK_OFFSET(C4RoundResult, Level,      0x220);
CHECK_SIZE(C4RoundResult, 0x24c);

class C4PlayerInfoCore
  {
  public:
    C4PlayerInfoCore(); // 4.07: 0x41d2f0
  public:
    // Version
    int32_t Ver1,Ver2;
    // Player Info
    char Name[C4MaxName+1];
    char Comment[C4MaxComment+1];
    int32_t Rank;
    char RankName[C4MaxName+1];
    int32_t Score;
    int32_t Rounds,RoundsWon,RoundsLost;
    int32_t TotalPlayingTime;
    int32_t fbuf[50]; // Always zero in 4.07; Planet's AutomaticReanimation and PrefMouse came later
    C4RoundResult LastRound;
    // Preferences
    int32_t PrefColor;
    int32_t PrefControl;
    int32_t PrefPosition;
  public:
    BOOL Load(C4Group &hGroup); // 4.07: 0x41d320
		BOOL Save(C4Group &hGroup); // 4.07: 0x41d390
		// 4.07 Clonk4.exe: 0x41d720 (frontend only; defined in src/frontend/FrontendEngine.cpp): zeroes the core, Ver1/Ver2 0/9, Name "Neuling", Rank 0 and its name from
		// pRanks->Name(0) (pRanks must be set; 4.07 does not check it)
		void Default(C4RankSystem *pRanks);
		// 4.07 Clonk4.exe: 0x41d820 (frontend only; defined in src/frontend/FrontendEngine.cpp): Rank = iRank, RankName = rRanks.Name(iRank)
		void Promote(int iRank, C4RankSystem &rRanks);
		// 4.07 Clonk4.exe: 0x41d850 (frontend only; defined in src/frontend/FrontendEngine.cpp): Promote(Rank+1) if Score >= rRanks.Experience(Rank+1)
		BOOL CheckPromotion(C4RankSystem &rRanks);
		// Port: loads the core from a memory copy of C4Player.c4b (Load's checks)
		BOOL LoadFromBuffer(const BYTE *bpBuf, size_t iSize);
		BOOL Valid();
  };

CHECK_OFFSET(C4PlayerInfoCore, Ver1,             0x000);
CHECK_OFFSET(C4PlayerInfoCore, Ver2,             0x004);
CHECK_OFFSET(C4PlayerInfoCore, Name,             0x008);
CHECK_OFFSET(C4PlayerInfoCore, Comment,          0x027);
CHECK_OFFSET(C4PlayerInfoCore, Rank,             0x08c);
CHECK_OFFSET(C4PlayerInfoCore, RankName,         0x090);
CHECK_OFFSET(C4PlayerInfoCore, Score,            0x0b0);
CHECK_OFFSET(C4PlayerInfoCore, Rounds,           0x0b4);
CHECK_OFFSET(C4PlayerInfoCore, RoundsWon,        0x0b8);
CHECK_OFFSET(C4PlayerInfoCore, RoundsLost,       0x0bc);
CHECK_OFFSET(C4PlayerInfoCore, TotalPlayingTime, 0x0c0);
CHECK_OFFSET(C4PlayerInfoCore, fbuf,             0x0c4);
CHECK_OFFSET(C4PlayerInfoCore, LastRound,        0x18c);
CHECK_OFFSET(C4PlayerInfoCore, PrefColor,        0x3d8);
CHECK_OFFSET(C4PlayerInfoCore, PrefControl,      0x3dc);
CHECK_OFFSET(C4PlayerInfoCore, PrefPosition,     0x3e0);
CHECK_SIZE(C4PlayerInfoCore, 0x3e4);

// 4.07: 0x41c010
const char *GetAName(const char *szNameFile);
extern char GetANameBuffer[C4MaxName+1]; // 4.07: 0x494340 (static buffer of GetAName)
