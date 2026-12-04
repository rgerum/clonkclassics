/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Holds crew member information */

/* 4.07: a C4ObjectInfoCore (*.c4o) plus a few runtime fields and the link
   to the next info of the player's crew (C4Player::CrewInfoList). 4.07 has
   no C4ObjectInfo member functions of its own; the list functions are in
   C4ObjectInfoList.h and C4Player. */

#pragma once

#include <C4InfoCore.h>

// 4.07: sizeof 0x1e8 (operator new in C4Player::CrewInfoAdd/CrewInfoNew)
class C4ObjectInfo: public C4ObjectInfoCore
  {
  public:
    // C4ObjectInfoCore: +0x000..+0x1d3
    BOOL WasInAction;   // +0x1d4 set when recruited (Evaluate counts Rounds)
    BOOL InAction;      // +0x1d8
    BOOL HasDied;       // +0x1dc (Evaluate counts DeathCount)
    int32_t ControlCount; // +0x1e0 counted in C4Object::DirectCom, experience every 5th
    C4ObjectInfo *Next; // +0x1e4
  };
