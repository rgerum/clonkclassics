/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Dynamic list to hold runtime player data */

/* 4.07: the players are the fixed array Game.Players[C4MaxPlayer]; these
   cdecl helpers walk it. */

#include <C4Include.h>

// 4.07: 0x40dcc0 (TSV: C4PlayerList::GetLocalByKbdSet)
int GetLocalByKbdSet(int iKbdSet)
	{
	int cnt;
	for (cnt=0; cnt<Game.StartupPlayerCount; cnt++)
		if (Game.Players[cnt].Control==iKbdSet)
			return cnt;
	return -1;
	}

// 4.07: 0x427db0 (TSV: C4PlayerList::PositionTaken)
BOOL PositionTaken(int iPosition, int iPlayerCount)
	{
	int cnt;
	for (cnt=0; cnt<iPlayerCount; cnt++)
		if (Game.Players[cnt].Position==iPosition)
			return TRUE;
	return FALSE;
	}

// 4.07: 0x427df0 (TSV: C4PlayerList::ColorTaken)
BOOL ColorTaken(int iColor, int iPlayerCount)
	{
	int cnt;
	for (cnt=0; cnt<iPlayerCount; cnt++)
		if (Game.Players[cnt].Color==iColor)
			return TRUE;
	return FALSE;
	}

// 4.07: 0x427e30 (TSV: C4PlayerList::ControlTaken)
BOOL ControlTaken(int iControl, int iPlayerCount)
	{
	int cnt;
	for (cnt=0; cnt<iPlayerCount; cnt++)
		if (Game.Players[cnt].Control==iControl)
			return TRUE;
	return FALSE;
	}

// 4.07: 0x4286b0 4.07?: name invented
void PlayerUpdateDisplay(int iPlr)
	{
	if (ValidPlr(iPlr))
		Game.Players[iPlr].UpdateDisplay=1;
	}

// 4.07: 0x4286e0
BOOL ValidPlr(int iPlr)
	{
	if (!Inside(iPlr,0,C4MaxPlayer-1)) return FALSE;
	if (!Game.Players[iPlr].Status) return FALSE;
	return TRUE;
	}

// 4.07: 0x428710
BOOL Hostile(int iPlr1, int iPlr2)
	{
	if (!ValidPlr(iPlr1) || !ValidPlr(iPlr2)) return FALSE;
	if (Game.Players[iPlr1].Hostility[iPlr2] || Game.Players[iPlr2].Hostility[iPlr1])
		return TRUE;
	return FALSE;
	}
