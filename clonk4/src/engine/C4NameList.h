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
  };

CHECK_OFFSET(C4NameList, Name, 0x000);
CHECK_OFFSET(C4NameList, Count, 0x138);
CHECK_SIZE(C4NameList, 0x160);
