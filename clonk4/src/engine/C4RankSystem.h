/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Rank list for players or crew members */

/* 4.07: Game.Rank (Game+0x411c, 0x450abc). The rank names live in the
   registry (Register\Rank%03d) and are written there from the default list
   on Init. Port: the registry becomes a config file with the same keys. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

// 4.07: sizeof 0x124
class C4RankSystem
  {
  public:
    C4RankSystem() { Default(); } // 4.07?: Game's constructor calls Default directly
  protected:
    char Register[256+1];         // +0x000 registry key (SCopyL max 0x100)
    char RankName[C4MaxName+1];   // +0x101 buffer returned by Name
    int32_t RankBase;             // +0x120 (default 1000)
  public:
    void Default(); // 4.07: 0x429060
    int Init(const char *szRegister, const char *szDefRanks, int iRankBase); // 4.07: 0x429080 (returns the number of ranks)
    const char *Name(int iRank); // 4.07: 0x429130 (NULL if none)
    int Experience(int iRank);   // 4.07: 0x429190 (pow(iRank,1.5)*RankBase)
    // 4.07 Clonk4.exe: 0x420f80 (frontend only; defined in src/frontend/FrontendEngine.cpp): if Register\Rank%03d (iRank) has no name
    // and szDefRankName is set and shorter than 31 chars, writes it there and
    // returns SetRegistryString's result; otherwise FALSE
    BOOL Check(int iRank, const char *szDefRankName);
  };
