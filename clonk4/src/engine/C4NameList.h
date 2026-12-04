/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A static list of strings and integer values, i.e. for material amounts */

/* 4.07: 10 names of 31 chars and 10 counts (sizeof 0x160). Stored as is in
   C4Scenario.c4b (Game.ClearMaterial, Landscape.Layers). */

#pragma once

#include <C4Id.h>

class C4NameList
  {
  public:
    C4NameList(); // 4.07: 0x41c5a0
  public:
    char Name[C4MaxNameList][C4MaxName+1];
    int32_t Count[C4MaxNameList];
  public:
    void Default(); // 4.07: 0x41c5b0
    // 4.07 Clonk4.exe: 0x41cb40 (frontend only; defined in src/frontend/FrontendEngine.cpp): sets the count of szName, or adds it in the first free slot
    BOOL Set(const char *szName, int iCount);
    // 4.07 Clonk4.exe: 0x41cbd0 (frontend only; defined in src/frontend/FrontendEngine.cpp): Default, then "Name[=Count]; ..." (missing counts take iDefValue)
    BOOL Read(const char *szSource, int iDefValue=0);
    // 4.07 Clonk4.exe: 0x41cce0 (frontend only; defined in src/frontend/FrontendEngine.cpp): "%s; " or "%s=%d; " for each name
    BOOL Write(char *szTarget, BOOL fValues=TRUE);
  };

CHECK_OFFSET(C4NameList, Name, 0x000);
CHECK_OFFSET(C4NameList, Count, 0x138);
CHECK_SIZE(C4NameList, 0x160);
