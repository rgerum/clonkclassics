/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Dynamic list to hold runtime player data */

/* 4.07 has no player list object: the players are the fixed array
   Game.Players[C4MaxPlayer] (C4Game.h), and these cdecl helpers walk it.
   The TSV files some of them under C4PlayerList. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

// 4.07: 0x4286e0
// 0<=iPlr<C4MaxPlayer and Game.Players[iPlr].Status.
BOOL ValidPlr(int iPlr);

// 4.07: 0x428710
// Both valid and either one has set hostility against the other.
BOOL Hostile(int iPlr1, int iPlr2);

// 4.07: 0x4286b0 4.07?: name invented
// Sets Game.Players[iPlr].UpdateDisplay if iPlr is valid.
void PlayerUpdateDisplay(int iPlr);

// 4.07: 0x40dcc0 (TSV: C4PlayerList::GetLocalByKbdSet)
// The player (among the first Game.StartupPlayerCount) whose Control is iKbdSet, or -1.
int GetLocalByKbdSet(int iKbdSet);

// Whether one of the first iPlayerCount players already has this value (C4Player::ScenarioInit).
BOOL PositionTaken(int iPosition, int iPlayerCount); // 4.07: 0x427db0 (TSV: C4PlayerList::PositionTaken)
BOOL ColorTaken(int iColor, int iPlayerCount);       // 4.07: 0x427df0 (TSV: C4PlayerList::ColorTaken)
BOOL ControlTaken(int iControl, int iPlayerCount);   // 4.07: 0x427e30 (TSV: C4PlayerList::ControlTaken)
