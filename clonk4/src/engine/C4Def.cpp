/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Object definition */

/* TODO: only the cores so far. C4Def (ctor 0x40ddf0, Load 0x40def0,
   ColorizeByMaterial 0x40e460) and C4DefList (0x40e4d0-0x40e8b0) come
   later. C4DefCore::Load and the ActMap loading below are the core parts
   of C4Def::Load. */

#include <C4Def.h>

#ifdef C4_HAVE_GROUP
#include <C4Group.h>
#endif

// 4.07: 0x445cd8
const char *ProcedureName[C4D_MaxDFA]={ "WALK",
																				"FLIGHT",
																				"KNEEL",
																				"SCALE",
																				"HANGLE",
																				"DIG",
																				"SWIM",
																				"THROW",
																				"BRIDGE",
																				"BUILD",
																				"PUSH",
																				"CHOP",
																				"LIFT",
																				"FLOAT",
																				"ATTACH",
																				"FIGHT",
																				"CONNECT" };

//-------------------------------- C4ActionDef ----------------------------------------------

// 4.07: 0x40dd40
// 4.07: a cdecl function taking the action; called by C4Def::Load for each
// action after reading ActMap.c4b. If several names matched, the last wins.
void C4ActionDef::ResolveProcedure()
	{
	Procedure=DFA_NONE;
	for (int cnt=0; cnt<C4D_MaxDFA; cnt++)
		if (SEqual(ProcedureName,::ProcedureName[cnt]))
			Procedure=cnt;
	}

// Port: the ActMap.c4b part of C4Def::Load (0x40def0) on a memory buffer.
// 4.07 there: AccessEntry("ActMap.c4b",&iSize); the size must be a multiple
// of sizeof(C4ActionDef); ActMap=new[iSize]; Read; ActNum=iSize/0x16c;
// ResolveProcedure for each action. NextAction is not mapped (it is stored
// as an index in the file).
C4ActionDef *LoadActMapFromBuffer(const BYTE *bpBuf, size_t iSize, int &rActNum)
	{
	C4ActionDef *pActMap;
	rActNum=0;
	if (!bpBuf) return NULL;
	if (iSize % sizeof(C4ActionDef)) return NULL;
	int iActNum = (int) (iSize / sizeof(C4ActionDef));
	if (!(pActMap = new C4ActionDef[iActNum ? iActNum : 1])) return NULL;
	memcpy(pActMap,bpBuf,iSize);
	rActNum=iActNum;
	for (int cnt=0; cnt<rActNum; cnt++)
		pActMap[cnt].ResolveProcedure();
	return pActMap;
	}

//-------------------------------- C4DefCore ----------------------------------------------

// 4.07: 0x40dd80
C4DefCore::C4DefCore()
	{
	Default();
	}

// 4.07: 0x40dda0
// 4.07 clears the whole core; Planet sets each field (and names it "Undefined").
void C4DefCore::Default()
	{
	ZeroMem(this,sizeof(C4DefCore));
	Ver1=1; Ver2=6;
	id=C4ID_None;
	SCopy("New Definition",Name);
	Shape.AttachMat=-1;
	}

// 4.07: part of C4Def::Load (0x40def0)
// 4.07 reads the core inline there; the function is reconstructed for the
// port. C4Def::Load copies the group's maker name before this.
BOOL C4DefCore::Load(C4Group &hGroup)
	{
#ifdef C4_HAVE_GROUP
	int iSize;
	if (!hGroup.AccessEntry("C4DefCore.c4b",&iSize)) return FALSE;
	if (iSize!=sizeof(C4DefCore)) return FALSE;
	if (!hGroup.Read(this,sizeof(C4DefCore))) return FALSE;
	if ((Ver1!=1) || (Ver2!=6)) return FALSE;
	return TRUE;
#else
	return FALSE; // TODO: C4Group
#endif
	}

// Port: the checks of Load on a memory buffer.
BOOL C4DefCore::LoadFromBuffer(const BYTE *bpBuf, size_t iSize)
	{
	if (!bpBuf || iSize!=sizeof(C4DefCore)) return FALSE;
	memcpy(this,bpBuf,sizeof(C4DefCore));
	return Valid();
	}

// Port: the version check of C4Def::Load (1.6).
BOOL C4DefCore::Valid()
	{
	return (Ver1==1) && (Ver2==6);
	}
