/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Dynamic list for crew member info */

/* 4.07 has no C4ObjectInfoList object. A player's crew infos are a plain
   chain of C4ObjectInfo (C4Player::CrewInfoList, linked by Next). The
   functions the TSV files under C4ObjectInfoList are either __thiscall on
   the C4Player (declared there as CrewInfoGetIdle, CrewInfoAdd, CrewInfoNew)
   or cdecl on the player number (here). */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

// 4.07: 0x426c60 (TSV: C4ObjectInfoList::NameExists)
// Whether a crew info of player iPlayer already has this name.
BOOL NameExists(int iPlayer, const char *szName);

// 4.07: 0x426cb0 (TSV: C4ObjectInfoList::MakeValidName)
// Appends " 2", " 3"... (within C4MaxName) until the name is unique in iPlayer's crew.
void MakeValidName(int iPlayer, char *szName);
