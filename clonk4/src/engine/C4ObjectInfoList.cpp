/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Dynamic list for crew member info */

/* 4.07: a player's crew infos are the chain C4Player::CrewInfoList (linked
   by C4ObjectInfo::Next, new ones at the head). The list functions are
   __thiscall on the C4Player or cdecl on the player number. */

#include <C4Include.h>

// 4.07: 0x426c60
BOOL NameExists(int iPlayer, const char *szName)
	{
	C4ObjectInfo *cinf;
	for (cinf=Game.Players[iPlayer].CrewInfoList; cinf; cinf=cinf->Next)
		if (SEqual(szName,cinf->Name))
			return TRUE;
	return FALSE;
	}

// 4.07: 0x426cb0
void MakeValidName(int iPlayer, char *szName)
	{
	int iLen=SLen(szName);
	int iCount=2;
	while (NameExists(iPlayer,szName))
		{
		sprintf(OSTR," %d",iCount);
		SCopy(OSTR,szName+Min(iLen,C4MaxName-SLen(OSTR)));
		iCount++;
		}
	}

// 4.07: 0x426e30 (TSV: C4ObjectInfoList::GetIdle)
C4ObjectInfo *C4Player::CrewInfoGetIdle(C4ID c_id)
	{
	C4ObjectInfo *cinf,*hiexp=NULL;
	// Highest experience idle crew info of that id (c_id 0: any id).
	// 4.07: no NativeCrew check for any id
	for (cinf=CrewInfoList; cinf; cinf=cinf->Next)
		if (!c_id || (cinf->id==c_id))
			if (Game.Defs.ID2Def(cinf->id))
				if (cinf->Participation && !cinf->InAction && !cinf->HasDied)
					if (!hiexp || (cinf->Experience>hiexp->Experience))
						hiexp=cinf;
	// Recruit (inlined)
	if (hiexp)
		{
		hiexp->WasInAction=TRUE;
		hiexp->InAction=TRUE;
		}
	return hiexp;
	}

// 4.07: 0x426ec0 (TSV: C4ObjectInfoList::Add)
C4ObjectInfo *C4Player::CrewInfoAdd(C4ObjectInfoCore *pCore)
	{
	C4ObjectInfo *pInfo;
	if (!(pInfo=new C4ObjectInfo)) return NULL;
	// Copy the core, clear the runtime fields
	*((C4ObjectInfoCore*)pInfo)=*pCore;
	pInfo->WasInAction=FALSE;
	pInfo->InAction=FALSE;
	pInfo->HasDied=FALSE;
	pInfo->ControlCount=0;
	// Link at the head
	pInfo->Next=CrewInfoList;
	CrewInfoList=pInfo;
	return pInfo;
	}

// 4.07: 0x426f70 (TSV: C4ObjectInfoList::New)
C4ObjectInfo *C4Player::CrewInfoNew(C4ID c_id)
	{
	C4ObjectInfo *pInfo;
	if (!(pInfo=new C4ObjectInfo)) return NULL;
	// Default core with a name from Names.txt
	pInfo->Default(c_id,&Game.Defs,C4Config::AtExePath("Names.txt"));
	// Unique name in the crew
	MakeValidName(Number,pInfo->Name);
	// Runtime fields
	pInfo->WasInAction=FALSE;
	pInfo->InAction=FALSE;
	pInfo->HasDied=FALSE;
	// 4.07 bug: ControlCount is left uninitialized. Port: 0
	pInfo->ControlCount=0;
	// Link at the head
	pInfo->Next=CrewInfoList;
	CrewInfoList=pInfo;
	return pInfo;
	}
