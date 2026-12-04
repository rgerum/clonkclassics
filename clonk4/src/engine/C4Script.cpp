/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Functions mapped by C4Script */

/* 4.07: every table function gets the thread and ten values (C4FNPARS).
   Only 25 of them were split by Ghidra; the others are reconstructed from
   the disassembly of 0x429500..0x42b710. The table itself (C4ScriptFnMap)
   is in C4Globals.cpp.

   The calls that use the calling object fall back to cthr->cObj when the
   object parameter is 0; some take cObj only, a few take the parameter
   only (noted). Coordinates are relative to cObj when there is one. */

#include <C4Include.h>

// Planet's C4D_Power_Consumer line connect flag (C4DefCore::LineConnect)
static const int C4D_Power_Consumer = 32;

// Script value helpers. Port: C4Value is intptr_t; int results are stored
// sign-extended, so int and C4ID values compare as they did in 32 bit.
#define VALUE(x)   ((C4Value)(x))
#define INTVAL(x)  ((C4Value)(int)(x))
#define OBJPAR(x)  ((C4Object*)(x))
#define STRPAR(x)  ((const char*)(x))

// Inlined in 4.07 (Planet's GBackMat with PixCol2Mat and the material count check)
static int ScriptGBackMat(int x, int y)
	{
	BYTE byPix=C4Landscape::GetPix(x,y);
	if (byPix<GBM) return MNone;
	int iCol=byPix&(GBM_ColNum-1);
	if (iCol>Game.Material.Num*C4M_ColsPerMat-1) return MNone;
	return iCol/C4M_ColsPerMat;
	}

// Inlined in 4.07 (Planet's MatValid)
static BOOL ScriptMatValid(int mat)
	{
	return (mat>=0) && (mat<=Game.Material.Num-1);
	}

// 4.07: 0x429360
const char *FnStringPar(const char *szPar)
	{
	FnStringParBuffer[0]=0;
	if (!szPar) return FnStringParBuffer;
	if (szPar[0]=='"')
		{
		SCopyUntil(szPar+1,FnStringParBuffer,'"',500);
		return FnStringParBuffer;
		}
	SCopyL(szPar,FnStringParBuffer,500);
	return FnStringParBuffer;
	}

// 4.07: 0x4294d0
int StringBitEval(const char *szString)
  {
  int cnt,bitval,result;
  for (cnt=result=0,bitval=1; szString[cnt]; cnt++,bitval<<=1)
    if (szString[cnt]!='_')
      if (szString[cnt]!=' ')
        result|=bitval;
  return result;
  }

//------------------------------- Script functions -------------------------------

// 4.07: 0x429500
C4Value FnThis(C4FNPARS)
	{
	return VALUE(cthr->cObj);
	}

// 4.07: 0x429510
C4Value FnReturn(C4FNPARS)
	{
	cthr->Return=TRUE;
	return par0;
	}

// 4.07: 0x429520
C4Value FnGoto(C4FNPARS)
	{
	Game.ScriptCounter=(int)par0;
	cthr->Return=TRUE;
	return par0;
	}

// 4.07: 0x429540
C4Value Fn_if(C4FNPARS)
	{
	BOOL fCondition=(par0!=0);
	cthr->NextStatementAdjacent=TRUE;
	if (fCondition) return TRUE;
	cthr->SkipNextStatement=TRUE;
	return FALSE;
	}

// 4.07: 0x429560
C4Value FnChangeDef(C4FNPARS)
	{
	C4ID idNew=(C4ID)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	return pObj->ChangeDef(idNew);
	}

// 4.07: 0x429590
C4Value FnExplode(C4FNPARS)
	{
	int iLevel=(int)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	pObj->Explode(iLevel);
	return TRUE;
	}

// 4.07: 0x4295c0
C4Value FnIncinerate(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	pObj->Incinerate();
	return TRUE;
	}

// 4.07: 0x4295f0
C4Value FnDeathAnnounce(C4FNPARS)
	{
	if (!cthr->cObj) return FALSE;
	if (Game.Config.AnnounceDeath)
		{
		int iMessage=rand()%7;
		sprintf(ScriptMessageBuffer,LoadResStr(0x3f5+iMessage),cthr->cObj->GetName());
		GameMsgObject(ScriptMessageBuffer,cthr->cObj,3);
		}
	return TRUE;
	}

// 4.07: 0x429660
C4Value FnGrabContents(C4FNPARS)
	{
	C4Object *pFrom=OBJPAR(par0);
	if (!cthr->cObj) return FALSE;
	if (!pFrom) return FALSE;
	C4Object *cObj;
	while (cObj=pFrom->Contents.GetObject(0))
		cObj->Enter(cthr->cObj);
	return TRUE;
	}

// 4.07: 0x4296b0
C4Value FnPunch(C4FNPARS)
	{
	C4Object *pTarget=OBJPAR(par0); int iStrength=(int)par1;
	if (!cthr->cObj) return FALSE;
	return ObjectComPunch(cthr->cObj,pTarget,iStrength);
	}

// 4.07: 0x4296d0
C4Value FnJump(C4FNPARS)
	{
	if (!cthr->cObj) return FALSE;
	ObjectComJump(cthr->cObj);
	// 4.07?: returns what ObjectComJump returns (the result of
	// ObjectActionJump/ObjectActionDive); C4ObjectCom.h declares it void.
	// The original scripts only use Jump() as a statement.
	return TRUE;
	}

// 4.07: 0x4296f0
C4Value FnExit(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	int tx=(int)par1,ty=(int)par2,tr=(int)par3;
	int txdir=(int)par4,tydir=(int)par5,trdir=(int)par6;
	if (!pObj) return FALSE;
	if (cthr->cObj)
		{ tx+=cthr->cObj->x; ty+=cthr->cObj->y; }
	if (tr==-1) tr=rand()%360;
	ObjectComCancelAttach(pObj);
	return pObj->Exit(tx,ty+pObj->Shape.y,tr,itofix(txdir),itofix(tydir),ftofix(0.1*trdir));
	}

// 4.07: 0x4297e0
C4Value FnSplit2Components(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	C4Object *pThing,*pNew,*pContainer;
	int cnt,cnt2;
	if (!pObj) return FALSE;
	// Contents: into container or out
	pContainer=pObj->Contained;
	while (pThing=pObj->Contents.GetObject(0))
		if (pContainer) pThing->Enter(pContainer);
		else pThing->Exit(pThing->x,pThing->y);
	// Destroy the object: get it out of its container first
	if (pObj->Contained) pObj->Exit(pObj->x,pObj->y);
	// Components
	for (cnt=0; cnt<C4IDListSize; cnt++)
		if (pObj->Component.GetID(cnt))
		for (cnt2=0; cnt2<pObj->Component.GetCount(cnt); cnt2++)
			{
			// 4.07: the random values in this order
			FIXED fYDir=itofix(Rnd3());
			FIXED fXDir=itofix(Rnd3());
			int iR=rand()%360;
			FIXED fRDir=itofix(Rnd3());
			if (pNew=Game.CreateObject(pObj->Component.GetID(cnt),pObj->Owner,
																 pObj->x,pObj->y,iR,fXDir,fYDir,fRDir))
				{
				if (pObj->OnFire) pNew->Incinerate();
				if (pContainer) pNew->Enter(pContainer);
				}
			}
	pObj->AssignRemoval();
	return TRUE;
	}

// 4.07: 0x429960
C4Value FnAssignRemoval(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	pObj->AssignRemoval();
	return TRUE;
	}

// 4.07: 0x429990
C4Value FnActivateMenu(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0); const char *szMenu=STRPAR(par1); int iData=(int)par2;
	if (!pObj || !szMenu) return FALSE;
	if (SEqual(FnStringPar(szMenu),"Construction"))
		return pObj->ActivateMenu(C4MN_Construction,0,iData);
	if (SEqual(FnStringPar(szMenu),"Magic"))
		return pObj->ActivateMenu(C4MN_Magic,0,0);
	return FALSE;
	}

// 4.07: 0x429a00
C4Value FnForcePosition(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0); int tx=(int)par1,ty=(int)par2;
	if (!pObj) return FALSE;
	pObj->ForcePosition(tx,ty);
	return TRUE;
	}

// 4.07: 0x429a20
C4Value FnDoCon(C4FNPARS)
	{
	int iChange=(int)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	pObj->DoCon(iChange*FullCon/100);
	return TRUE;
	}

// 4.07: 0x429a70
C4Value FnDoEnergy(C4FNPARS)
	{
	int iChange=(int)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	pObj->DoEnergy(iChange);
	return TRUE;
	}

// 4.07: 0x429aa0
C4Value FnDoMagicEnergy(C4FNPARS)
	{
	int iChange=(int)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	// Physical modification factor
	iChange*=1000;
	// Maximum load
	if (iChange>0)
		if (pObj->MagicEnergy>=pObj->GetPhysical()->Magic)
			return FALSE;
	// Insufficient load
	if (iChange<0)
		if (pObj->MagicEnergy+iChange<0)
			return FALSE;
	// Change energy level
	pObj->MagicEnergy=BoundBy(pObj->MagicEnergy+iChange,0,pObj->GetPhysical()->Magic);
	return TRUE;
	}

/* FnDoMagicEnergy: 4.07 calls GetPhysical() once for the maximum check and
   once for the bound, and adds before bounding (the order of the checks of
   BoundBy: <0 first). */

// 4.07: 0x429b40
C4Value FnSetEntrance(C4FNPARS)
	{
	if (!cthr->cObj) return FALSE;
	cthr->cObj->EntranceStatus=(BYTE)par0;
	return TRUE;
	}

// 4.07: 0x429b60
C4Value FnSetRDir(C4FNPARS)
	{
	int nrdir=(int)par0;
	if (!cthr->cObj) return FALSE;
	cthr->cObj->rdir=ftofix(0.1*nrdir);
	cthr->cObj->Mobile=1;
	return TRUE;
	}

// 4.07: 0x429c10
C4Value FnSetXDir(C4FNPARS)
	{
	int nxdir=(int)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	pObj->xdir=ftofix(0.1*nxdir);
	pObj->Mobile=1;
	return TRUE;
	}

// 4.07: 0x429cb0
C4Value FnSetR(C4FNPARS)
	{
	int nr=(int)par0;
	if (!cthr->cObj) return FALSE;
	cthr->cObj->r=BoundBy(nr,0,359);
	cthr->cObj->fix_r=itofix(cthr->cObj->r);
	cthr->cObj->UpdateFace();
	return TRUE;
	}

// 4.07: 0x429d00
C4Value FnSetAction(C4FNPARS)
	{
	const char *szAction=STRPAR(par0); C4Object *pTarget=OBJPAR(par1),*pTarget2=OBJPAR(par2);
	if (!cthr->cObj) return FALSE;
	if (!szAction) return FALSE;
	cthr->cObj->Action.Target2=pTarget2;
	return cthr->cObj->SetActionByName(FnStringPar(szAction),pTarget);
	}

// 4.07: 0x429d40
C4Value FnObjectSetAction(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0); const char *szAction=STRPAR(par1); C4Object *pTarget=OBJPAR(par2);
	if (!szAction || !pObj) return FALSE;
	return pObj->SetActionByName(FnStringPar(szAction),pTarget);
	}

// 4.07: 0x429d70
C4Value FnSetComDir(C4FNPARS)
	{
	int ncomdir=(int)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	pObj->Action.ComDir=ncomdir;
	return TRUE;
	}

// 4.07: 0x429da0
C4Value FnSetDir(C4FNPARS)
	{
	int ndir=(int)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	pObj->SetDir(ndir);
	return TRUE;
	}

// 4.07: 0x429dd0
C4Value FnSetCategory(C4FNPARS)
	{
	DWORD dwCategory=(DWORD)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	pObj->Unsorted=TRUE;
	pObj->Category=dwCategory;
	pObj->SetOCF();
	return TRUE;
	}

// 4.07: 0x429e00
C4Value FnSetAlive(C4FNPARS)
	{
	if (!cthr->cObj) return FALSE;
	cthr->cObj->Alive=(int)par0;
	return TRUE;
	}

// 4.07: 0x429e20
C4Value FnSetPhase(C4FNPARS)
	{
	int iVal=(int)par0;
	if (!cthr->cObj) return FALSE;
	cthr->cObj->SetRedraw();
	cthr->cObj->Action.Phase=iVal;
	return TRUE;
	}

// 4.07: 0x429e50
C4Value FnSetCommand(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0); const char *szCommand=STRPAR(par1);
	C4Object *pTarget=OBJPAR(par2); int iTx=(int)par3,iTy=(int)par4;
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	if (!szCommand) return FALSE;
	// 4.07: every name is checked, no else
	if (SEqual(FnStringPar(szCommand),"Exit")) C4Object::SetCommand(pObj,C4CMD_Exit);
	if (SEqual(FnStringPar(szCommand),"None")) C4Object::ClearCommands(pObj);
	if (SEqual(FnStringPar(szCommand),"Follow")) C4Object::SetCommand(pObj,C4CMD_Follow,pTarget);
	if (SEqual(FnStringPar(szCommand),"Build")) C4Object::SetCommand(pObj,C4CMD_Build,pTarget);
	if (SEqual(FnStringPar(szCommand),"MoveTo")) C4Object::SetCommand(pObj,C4CMD_MoveTo,NULL,iTx,iTy);
	return TRUE;
	}

// 4.07: 0x429f70
C4Value FnGetAction(C4FNPARS)
	{
	// 4.07: the "Idle" literal of C4Action (0x4458e4)
	static const char *szIdle="Idle";
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	if (pObj->Action.Act<=ActIdle) return VALUE(szIdle);
	// The ActMap name itself, not a quoted literal (FnStringPar copies it as is)
	return VALUE(pObj->Def->ActMap[pObj->Action.Act].Name);
	}

// 4.07: 0x429fb0
C4Value FnGetActionTarget(C4FNPARS)
	{
	int iIndex=(int)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	if (iIndex==0) return VALUE(pObj->Action.Target);
	if (iIndex==1) return VALUE(pObj->Action.Target2);
	return 0;
	}

// 4.07: 0x429fe0
C4Value FnGetDir(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return pObj->Action.Dir;
	}

// 4.07: 0x42a000
C4Value FnGetPhase(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return pObj->Action.Phase;
	}

// 4.07: 0x42a020
C4Value FnGetEnergy(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return 100*pObj->Energy/C4MaxPhysical;
	}

// 4.07: 0x42a060
C4Value FnGetRDir(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return fixtoi(pObj->rdir*10);
	}

// 4.07: 0x42a090
C4Value FnGetComDir(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return pObj->Action.ComDir;
	}

// 4.07: 0x42a0b0
C4Value FnGetX(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return pObj->x;
	}

// 4.07: 0x42a0d0
C4Value FnGetVertex(C4FNPARS)
	{
	int iIndex=(int)par0; BOOL fY=(par1!=0); C4Object *pObj=OBJPAR(par2);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	if (pObj->Shape.VtxNum<1) return 0;
	iIndex=Min(iIndex,pObj->Shape.VtxNum-1);
	if (fY) return pObj->Shape.VtxY[iIndex];
	return pObj->Shape.VtxX[iIndex];
	}

/* FnGetVertex: 4.07 bounds the index only from above (a negative index reads
   before VtxX). */

// 4.07: 0x42a120
C4Value FnGetY(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return pObj->y;
	}

// 4.07: 0x42a140
C4Value FnGetAlive(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return pObj->Alive;
	}

// 4.07: 0x42a160
C4Value FnGetOwner(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return NO_OWNER;
	return pObj->Owner;
	}

// 4.07: 0x42a180
C4Value FnGetController(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return NO_OWNER;
	return pObj->Controller;
	}

// 4.07: 0x42a1a0
C4Value FnGetCategory(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return INTVAL(pObj->Category);
	}

// 4.07: 0x42a1c0
C4Value FnGetDamage(C4FNPARS)
	{
	// 4.07: the calling object only
	if (!cthr->cObj) return 0;
	return cthr->cObj->Damage;
	}

// 4.07: 0x42a1e0
C4Value FnGetActTime(C4FNPARS)
	{
	// 4.07: the calling object only
	if (!cthr->cObj) return 0;
	return cthr->cObj->Action.Time;
	}

// 4.07: 0x42a1f0
C4Value FnGetID(C4FNPARS)
	{
	// 4.07: no default to the calling object
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) return 0;
	return INTVAL(pObj->Def->id);
	}

// 4.07: 0x42a200
C4Value FnGetBase(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return -1;
	return pObj->Base;
	}

// 4.07: 0x42a220
C4Value FnGetMenu(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return -1;
	return pObj->Menu;
	}

// 4.07: 0x42a240
C4Value FnContained(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return VALUE(pObj->Contained);
	}

// 4.07: 0x42a260
C4Value FnContents(C4FNPARS)
	{
	int index=(int)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	// Attached objects (lines, flags) are skipped: the first other object
	// from the index on (4.07: this does not shift the later indices)
	C4Object *cobj;
	while (cobj=pObj->Contents.GetObject(index))
		{
		if (cobj->GetProcedure()!=DFA_ATTACH) return VALUE(cobj);
		index++;
		}
	return 0;
	}

// 4.07: 0x42a2c0
C4Value FnContentsCount(C4FNPARS)
	{
	C4ID id=(C4ID)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return pObj->Contents.ObjectCount(id);
	}

// 4.07: 0x42a2f0
C4Value FnFindContents(C4FNPARS)
	{
	C4ID c_id=(C4ID)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return VALUE(pObj->Contents.Find(c_id));
	}

// 4.07: 0x42a320
C4Value FnFindOtherContents(C4FNPARS)
	{
	C4ID c_id=(C4ID)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return VALUE(pObj->Contents.FindOther(c_id));
	}

// 4.07: 0x42a350
C4Value FnActIdle(C4FNPARS)
	{
	if (!cthr->cObj) return 0;
	if (cthr->cObj->Action.Act==ActIdle) return TRUE;
	return FALSE;
	}

// 4.07: 0x42a370
C4Value FnCheckEnergyNeedChain(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	C4ObjectList EnergyChainChecked;
	return CheckEnergyNeedChain(pObj,EnergyChainChecked);
	}

// 4.07: 0x42a400
C4Value FnEnergyCheck(C4FNPARS)
	{
	int energy=(int)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	if ( Game.C4S.Realism.StructuresNeedEnergy
	  && (pObj->Energy<energy)
		&& (pObj->Def->LineConnect & C4D_Power_Consumer) )
		{ pObj->NeedEnergy=1; return FALSE; }
	pObj->NeedEnergy=0;
	return TRUE;
	}

// 4.07: 0x42a450
C4Value FnStuck(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return pObj->Shape.CheckContact(pObj->x,pObj->y);
	}

// 4.07: 0x42a480
C4Value FnInLiquid(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return FALSE;
	return pObj->InLiquid;
	}

// 4.07: 0x42a4b0
C4Value FnOnFire(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return pObj->OnFire;
	}

// 4.07: 0x42a4d0
C4Value FnComponentAll(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0); C4ID c_id=(C4ID)par1;
	int cnt;
	if (!pObj) return FALSE;
	// 4.07: the definition's component list (Planet: GetComponents)
	C4IDList &Components=pObj->Def->Component;
	for (cnt=0; cnt<C4IDListSize; cnt++)
		if (Components.GetID(cnt))
			if (Components.GetID(cnt)!=c_id)
				if (Components.GetCount(cnt)>0)
					return FALSE;
	return TRUE;
	}

// 4.07: 0x42a540
C4Value FnCreateObject(C4FNPARS)
	{
	C4ID id=(C4ID)par0; int iXOffset=(int)par1,iYOffset=(int)par2,iOwner=(int)par3;
	// 4.07: the calling object's owner replaces iOwner
	if (cthr->cObj)
		{
		iXOffset+=cthr->cObj->x;
		iYOffset+=cthr->cObj->y;
		iOwner=cthr->cObj->Owner;
		}
	return VALUE(Game.CreateObject(id,iOwner,iXOffset,iYOffset,0,0,0,0));
	}

// 4.07: 0x42a590
C4Value FnCreateConstruction(C4FNPARS)
	{
	C4ID id=(C4ID)par0; int iXOffset=(int)par1,iYOffset=(int)par2,iOwner=(int)par3;
	int iCompletion=(int)par4; BOOL fTerrain=(BOOL)par5;
	// 4.07: the calling object's owner replaces iOwner
	if (cthr->cObj)
		{
		iXOffset+=cthr->cObj->x;
		iYOffset+=cthr->cObj->y;
		iOwner=cthr->cObj->Owner;
		}
	return VALUE(Game.CreateObjectConstruction(id,iOwner,iXOffset,iYOffset,iCompletion*FullCon/100,fTerrain));
	}

// 4.07: 0x42a610
C4Value FnCreateContents(C4FNPARS)
	{
	C4ID c_id=(C4ID)par0; C4Object *pObj=OBJPAR(par1);
	if (!pObj) pObj=cthr->cObj; if (!pObj) return 0;
	return VALUE(pObj->CreateContents(c_id));
	}

// 4.07: 0x42a640
C4Value FnFindObject(C4FNPARS)
	{
	C4ID id=(C4ID)par0; int iX=(int)par1,iY=(int)par2,iWidth=(int)par3,iHeight=(int)par4;
	DWORD ocf=(DWORD)par5; const char *szAction=STRPAR(par6); C4Object *pActionTarget=OBJPAR(par7);
	// Relative to the calling object, unless the area is all zero
	if (cthr->cObj)
		if (iX || iY || iWidth || iHeight)
			{ iX+=cthr->cObj->x; iY+=cthr->cObj->y; }
	// No OCF: any
	if (!ocf) ocf=OCF_All;
	// 4.07: an empty action name ("" from FnStringPar) for no action; the
	// calling object is excluded
	return VALUE(Game.FindObject(id,iX,iY,iWidth,iHeight,ocf,FnStringPar(szAction),pActionTarget,cthr->cObj));
	}

// 4.07: 0x42a6c0
C4Value FnFlameConsumeMaterial(C4FNPARS)
	{
	int x=(int)par0,y=(int)par1;
	if (cthr->cObj) { x+=cthr->cObj->x; y+=cthr->cObj->y; }
	int mat=ScriptGBackMat(x,y);
	if (!ScriptMatValid(mat)) return FALSE;
	if (!Game.Material.Map[mat].Inflammable) return FALSE;
	if (C4Landscape::ExtractMaterial(x,y)==MNone) return FALSE;
	return TRUE;
	}

// 4.07: 0x42a780
C4Value FnSmoke(C4FNPARS)
	{
	int tx=(int)par0,ty=(int)par1,level=(int)par2;
	if (cthr->cObj) { tx+=cthr->cObj->x; ty+=cthr->cObj->y; }
	Smoke(tx,ty,level);
	return TRUE;
	}

// 4.07: 0x42a7c0
C4Value FnBubble(C4FNPARS)
	{
	int tx=(int)par0,ty=(int)par1;
	if (cthr->cObj) { tx+=cthr->cObj->x; ty+=cthr->cObj->y; }
	BubbleOut(tx,ty);
	return TRUE;
	}

// 4.07: 0x42a810
C4Value FnExtractLiquid(C4FNPARS)
	{
	int x=(int)par0,y=(int)par1;
	if (cthr->cObj) { x+=cthr->cObj->x; y+=cthr->cObj->y; }
	// GBackLiquid (inlined MatDensity)
	int mat=ScriptGBackMat(x,y);
	int density=ScriptMatValid(mat) ? Game.Material.Map[mat].Density : 0;
	if (!Inside(density,C4M_Liquid,C4M_Solid-1)) return MNone;
	return C4Landscape::ExtractMaterial(x,y);
	}

// 4.07: 0x42a8c0
C4Value FnInsertMaterial(C4FNPARS)
	{
	int mat=(int)par0,x=(int)par1,y=(int)par2;
	if (cthr->cObj) { x+=cthr->cObj->x; y+=cthr->cObj->y; }
	return C4Landscape::InsertMaterial(mat,x,y);
	}

// 4.07: 0x42a910
C4Value FnObjectInsertMaterial(C4FNPARS)
	{
	int mat=(int)par0; C4Object *pObj=OBJPAR(par1);
	C4ID idBarrel=C4ID_None;
	C4Object *pBarrel;
	if (!pObj) return FALSE;
	if (mat==MNone) return FALSE;
	// Barrel type by material
	if (mat==Game.Material.Get("Water")) idBarrel=C4Id("WBRL");
	if (mat==Game.Material.Get("Acid")) idBarrel=C4Id("ABRL");
	if (mat==Game.Material.Get("Oil")) idBarrel=C4Id("OBRL");
	// Into a barrel of the object
	if (idBarrel)
		if (pBarrel=ObjectFindFillBarrel(pObj,idBarrel))
			{
			if (pBarrel->Def->id!=idBarrel) pBarrel->ChangeDef(idBarrel);
			// 4.07: the barrel fill level is kept in Action.ComDir (+0x5c)
			pBarrel->Action.ComDir++;
			return TRUE;
			}
	// Else into the landscape
	return C4Landscape::InsertMaterial(mat,pObj->x,pObj->y);
	}

// 4.07: 0x42a9f0
C4Value FnObjectExtractLiquid(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0);
	C4ObjectLink *clnk;
	C4Object *cobj;
	if (!pObj) return MNone;
	for (clnk=pObj->Contents.First; clnk && (cobj=clnk->Obj); clnk=clnk->Next)
		if (cobj->Status)
			{
			// 4.07: the barrel fill level is kept in Action.ComDir (+0x5c)
			if ((cobj->Def->id==C4Id("WBRL")) && (cobj->Action.ComDir>0))
				{
				if (--cobj->Action.ComDir<1) cobj->ChangeDef(C4Id("BARL"));
				return Game.Material.Get("Water");
				}
			if ((cobj->Def->id==C4Id("ABRL")) && (cobj->Action.ComDir>0))
				{
				if (--cobj->Action.ComDir<1) cobj->ChangeDef(C4Id("BARL"));
				return Game.Material.Get("Acid");
				}
			if ((cobj->Def->id==C4Id("OBRL")) && (cobj->Action.ComDir>0))
				{
				if (--cobj->Action.ComDir<1) cobj->ChangeDef(C4Id("BARL"));
				return Game.Material.Get("Oil");
				}
			}
	return MNone;
	}

// 4.07: 0x42ab30
C4Value FnGetMaterial(C4FNPARS)
	{
	int x=(int)par0,y=(int)par1;
	if (cthr->cObj) { x+=cthr->cObj->x; y+=cthr->cObj->y; }
	return ScriptGBackMat(x,y);
	}

// 4.07: 0x42aba0
C4Value FnGBackSolid(C4FNPARS)
	{
	int x=(int)par0,y=(int)par1;
	if (cthr->cObj) { x+=cthr->cObj->x; y+=cthr->cObj->y; }
	int mat=ScriptGBackMat(x,y);
	int density=ScriptMatValid(mat) ? Game.Material.Map[mat].Density : 0;
	return (density>=C4M_Solid);
	}

// 4.07: 0x42ac50
C4Value FnExtractMaterialAmount(C4FNPARS)
	{
	int x=(int)par0,y=(int)par1,mat=(int)par2,amount=(int)par3;
	if (cthr->cObj) { x+=cthr->cObj->x; y+=cthr->cObj->y; }
	int extracted=0;
	for (; extracted<amount; extracted++)
		{
		if (ScriptGBackMat(x,y)!=mat) return extracted;
		if (C4Landscape::ExtractMaterial(x,y)!=mat) return extracted;
		}
	return extracted;
	}

// 4.07: 0x42acf0
C4Value FnSound(C4FNPARS)
	{
	const char *szSound=STRPAR(par0);
	return SoundEffect(FnStringPar(szSound),0,100);
	}

// 4.07: 0x42ad10
C4Value FnGameOver(C4FNPARS)
	{
	return Game.GameOver=TRUE;
	}

// 4.07: 0x42ad20
C4Value FnMessage(C4FNPARS)
	{
	const char *szMessage=STRPAR(par0);
	char szBuf[504]; // 4.07: 0x1f8 bytes on the stack
	BOOL fSpoken=FALSE;
	if (!szMessage) return FALSE;
	// Speech: the second '$' segment is a sound name
	if (Game.Config.RXSpeech)
		if (SCopySegment(FnStringPar(szMessage),1,szBuf,'$',0))
			if (SoundEffect(szBuf,0,100))
				fSpoken=TRUE;
	// Text: without speech, or with subtitles
	if (Game.Config.RXSubtitles || !fSpoken)
		if (SCopySegment(FnStringPar(szMessage),0,szBuf,'$',0))
			GameMsgGlobal(szBuf,6);
	return TRUE;
	}

/* FnMessage: 4.07 copies the segments unbounded (iMaxL 0) into the 504 byte
   stack buffer; the string parameter itself is at most 500 characters. */

// 4.07: 0x42add0
C4Value FnScriptGo(C4FNPARS)
	{
	Game.ScriptTimer=(BOOL)par0;
	return TRUE;
	}

// 4.07: 0x42ade0
C4Value FnCastPXS(C4FNPARS)
	{
	const char *mat_name=STRPAR(par0); int amt=(int)par1,level=(int)par2;
	if (!cthr->cObj) return FALSE;
	C4PXSSystem::Cast(Game.Material.Get(FnStringPar(mat_name)),amt,cthr->cObj->x,cthr->cObj->y,level);
	return TRUE;
	}

// 4.07: 0x42ae30
C4Value FnCastObjects(C4FNPARS)
	{
	C4ID id=(C4ID)par0; int amount=(int)par1,level=(int)par2,tx=(int)par3,ty=(int)par4;
	// 4.07: at the calling object; tx,ty only without one
	if (cthr->cObj) { tx=cthr->cObj->x; ty=cthr->cObj->y; }
	CastObjects(id,amount,level,tx,ty);
	return TRUE;
	}

// 4.07: 0x42ae70
C4Value FnMaterial(C4FNPARS)
	{
	const char *mat_name=STRPAR(par0);
	return Game.Material.Get(FnStringPar(mat_name));
	}

// 4.07: 0x42ae90
C4Value FnPlaceVegetation(C4FNPARS)
	{
	C4ID id=(C4ID)par0; int iX=(int)par1,iY=(int)par2,iWdt=(int)par3,iHgt=(int)par4,iGrowth=(int)par5;
	if (cthr->cObj) { iX+=cthr->cObj->x; iY+=cthr->cObj->y; }
	return PlaceVegetation(id,iX,iY,iWdt,iHgt,iGrowth);
	}

// 4.07: 0x42aee0
C4Value FnPlayerInCom(C4FNPARS)
	{
	int iPlr=(int)par0; int iCom=(int)par1;
	C4Player::InCom(iPlr,(BYTE)iCom,-1);
	return TRUE;
	}

// 4.07: 0x42af00
C4Value FnHostile(C4FNPARS)
	{
	return Hostile((int)par0,(int)par1);
	}

// 4.07: 0x42af20
C4Value FnSetPlrView(C4FNPARS)
	{
	int iPlr=(int)par0; C4Object *pTarget=OBJPAR(par1);
	if (!ValidPlr(iPlr)) return FALSE;
	Game.Players[iPlr].SetViewMode(C4PVM_Target,pTarget);
	return TRUE;
	}

// 4.07: 0x42af60
C4Value FnSetPlrShowControl(C4FNPARS)
	{
	int iPlr=(int)par0; const char *szControls=STRPAR(par1);
	if (!ValidPlr(iPlr)) return FALSE;
	Game.Players[iPlr].ShowControl=StringBitEval(FnStringPar(szControls));
	return TRUE;
	}

// 4.07: 0x42afb0
C4Value FnSetPlrShowControlPos(C4FNPARS)
	{
	int iPlr=(int)par0; int iPos=(int)par1;
	if (!ValidPlr(iPlr)) return FALSE;
	Game.Players[iPlr].ShowControlPos=iPos;
	return TRUE;
	}

// 4.07: 0x42aff0
C4Value FnGetPlrView(C4FNPARS)
	{
	int iPlr=(int)par0;
	if (!ValidPlr(iPlr)) return 0;
	return Game.Players[iPlr].ViewMode;
	}

// 4.07: 0x42b020
C4Value FnGetWealth(C4FNPARS)
	{
	int iPlr=(int)par0;
	if (!ValidPlr(iPlr)) return 0;
	return Game.Players[iPlr].Wealth;
	}

// 4.07: 0x42b050
C4Value FnGetHiRank(C4FNPARS)
	{
	int iPlr=(int)par0;
	if (!ValidPlr(iPlr)) return 0;
	return VALUE(Game.Players[iPlr].GetHiRankActiveCrew());
	}

// 4.07: 0x42b080
C4Value FnGetCrew(C4FNPARS)
	{
	int iPlr=(int)par0; int index=(int)par1;
	if (!ValidPlr(iPlr)) return 0;
	return VALUE(Game.Players[iPlr].Crew.GetObject(index));
	}

// 4.07: 0x42b0c0
C4Value FnGetCursor(C4FNPARS)
	{
	int iPlr=(int)par0;
	if (!ValidPlr(iPlr)) return 0;
	return VALUE(Game.Players[iPlr].Cursor);
	}

// 4.07: 0x42b0f0
C4Value FnGetSelectCount(C4FNPARS)
	{
	int iPlr=(int)par0;
	if (!ValidPlr(iPlr)) return 0;
	return Game.Players[iPlr].SelectCount;
	}

// 4.07: 0x42b120
C4Value FnGetWind(C4FNPARS)
	{
	int x=(int)par0,y=(int)par1;
	if (cthr->cObj) { x+=cthr->cObj->x; y+=cthr->cObj->y; }
	return Game.Weather.GetWind(x,y);
	}

// 4.07: 0x42b170
C4Value FnSetWind(C4FNPARS)
	{
	int iWind=(int)par0;
	Game.Weather.Wind=BoundBy(iWind,-100,+100);
	Game.Weather.TargetWind=BoundBy(iWind,-100,+100);
	return TRUE;
	}

// 4.07: 0x42b1c0
C4Value FnGetTemperature(C4FNPARS)
	{
	return Game.Weather.GetTemperature();
	}

// 4.07: 0x42b1d0
C4Value FnLandscapeWidth(C4FNPARS)
	{
	return C4Landscape::Width;
	}

// 4.07: 0x42b1e0
C4Value FnLandscapeHeight(C4FNPARS)
	{
	return C4Landscape::Height;
	}

// 4.07: 0x42b1f0
C4Value FnLaunchLightning(C4FNPARS)
	{
	int x=(int)par0,y=(int)par1,xdir=(int)par2,xrange=(int)par3,ydir=(int)par4,yrange=(int)par5;
	// 4.07: absolute coordinates, launch type 1
	return Game.Weather.LaunchLightning(1,x,y,xdir,xrange,ydir,yrange);
	}

// 4.07: 0x42b220
C4Value FnLaunchVolcano(C4FNPARS)
	{
	int x=(int)par0;
	int iSize=rand()%10;
	iSize=BoundBy(15*C4Landscape::Height/500+iSize,10,60);
	return Game.Weather.LaunchVolcano(Game.Material.Get("Lava"),x,C4Landscape::Height-1,iSize);
	}

// 4.07: 0x42b290
C4Value FnLaunchEarthquake(C4FNPARS)
	{
	int x=(int)par0,y=(int)par1;
	// 4.07: the duration's random value comes first
	int iDuration=30+rand()%50;
	int iRadius=200+rand()%300;
	Game.Weather.Earthquake.Launch(x,y,iRadius,iDuration);
	return TRUE;
	}

// 4.07: 0x42b2e0
C4Value FnShakeFree(C4FNPARS)
	{
	C4Landscape::ShakeFree((int)par0,(int)par1,(int)par2);
	return TRUE;
	}

// 4.07: 0x42b300
C4Value FnDigFree(C4FNPARS)
	{
	C4Landscape::DigFree((int)par0,(int)par1,(int)par2,FALSE);
	return TRUE;
	}

// 4.07: 0x42b320
C4Value FnDigFreeRect(C4FNPARS)
	{
	// 4.07?: passes a fifth argument 0 (C4Landscape.h declares four)
	C4Landscape::DigFreeRect((int)par0,(int)par1,(int)par2,(int)par3);
	return TRUE;
	}

//------------------------------- Logic and arithmetics -------------------------------

// 4.07: 0x42b350
C4Value FnNot(C4FNPARS)
	{
	return !par0;
	}

// 4.07: 0x42b360
C4Value FnOr(C4FNPARS)
	{
	return (par0 || par1 || par2 || par3 || par4);
	}

// 4.07: 0x42b3a0
C4Value FnAnd(C4FNPARS)
	{
	return (par0 && par1);
	}

// 4.07: 0x42b3c0
C4Value FnBitAnd(C4FNPARS)
	{
	return INTVAL((int)par0 & (int)par1);
	}

// 4.07: 0x42b3d0
C4Value FnEqual(C4FNPARS)
	{
	return (par0==par1);
	}

// 4.07: 0x42b3e0
C4Value FnLessThan(C4FNPARS)
	{
	return ((int)par0<(int)par1);
	}

// 4.07: 0x42b3f0
C4Value FnGreaterThan(C4FNPARS)
	{
	return ((int)par0>(int)par1);
	}

// 4.07: 0x42b400
C4Value FnSum(C4FNPARS)
	{
	return INTVAL((int)par0+(int)par1+(int)par2+(int)par3);
	}

// 4.07: 0x42b420
C4Value FnSub(C4FNPARS)
	{
	return INTVAL((int)par0-(int)par1-(int)par2-(int)par3);
	}

// 4.07: 0x42b440
C4Value FnAbs(C4FNPARS)
	{
	return INTVAL(Abs((int)par0));
	}

// 4.07: 0x42b450
C4Value FnMul(C4FNPARS)
	{
	return INTVAL((int)par0*(int)par1);
	}

// 4.07: 0x42b460
C4Value FnDiv(C4FNPARS)
	{
	if (!(int)par1) return 0;
	return INTVAL((int)par0/(int)par1);
	}

// 4.07: 0x42b480
C4Value FnMin(C4FNPARS)
	{
	return Min((int)par0,(int)par1);
	}

// 4.07: 0x42b4a0
C4Value FnMax(C4FNPARS)
	{
	return Max((int)par0,(int)par1);
	}

// 4.07: 0x42b4c0
C4Value FnBoundBy(C4FNPARS)
	{
	return BoundBy((int)par0,(int)par1,(int)par2);
	}

// 4.07: 0x42b4e0
C4Value FnSEqual(C4FNPARS)
	{
	// The first string goes to the message buffer (FnStringPar has only one buffer)
	SCopy(FnStringPar(STRPAR(par0)),ScriptMessageBuffer);
	return SEqual(ScriptMessageBuffer,FnStringPar(STRPAR(par1)));
	}

// 4.07: 0x42b520
C4Value FnRandom(C4FNPARS)
	{
	int iRange=(int)par0;
	if (!iRange) return 0;
	return rand()%iRange;
	}

/* FnRandom: a negative range gives rand()%iRange, which is 0 or positive
   like in MSVC (C99 truncation). */

// 4.07: 0x42b540
C4Value FnAssignVar(C4FNPARS)
	{
	int iVarIndex=(int)par0;
	if (!Inside(iVarIndex,0,C4MaxVariable-1)) return 0;
	return cthr->Variable[iVarIndex]=par1;
	}

// 4.07: 0x42b560
C4Value FnVar(C4FNPARS)
	{
	int iVarIndex=(int)par0;
	if (!Inside(iVarIndex,0,C4MaxVariable-1)) return 0;
	return cthr->Variable[iVarIndex];
	}

// 4.07: 0x42b580
C4Value FnPar(C4FNPARS)
	{
	int iIndex=(int)par0;
	if (!Inside(iIndex,0,C4MaxParameter-1)) return 0;
	return cthr->Parameter[iIndex];
	}

// 4.07: 0x42b5a0
C4Value FnCall(C4FNPARS)
	{
	const char *szFunction=STRPAR(par0);
	if (!cthr->cObj) return 0;
	if (!szFunction) return 0;
	return cthr->cObj->Call(FnStringPar(szFunction),par1,par2,par3,par4,par5);
	}

// 4.07: 0x42b5f0
C4Value FnObjectCall(C4FNPARS)
	{
	C4Object *pObj=OBJPAR(par0); const char *szFunction=STRPAR(par1);
	if (!pObj || !szFunction) return 0;
	return pObj->Call(FnStringPar(szFunction),par2,par3,par4,par5,par6);
	}

/* FnCall/FnObjectCall: the function name lives in FnStringParBuffer while
   the called script runs; C4Object::Call copies it before that. */

//------------------------------- Constants -------------------------------

// 4.07: 0x42b640
C4Value FnC4D_All(C4FNPARS) { return INTVAL(C4D_All); }

// 4.07: 0x42b650
C4Value FnC4D_Object(C4FNPARS) { return C4D_Object; }

// 4.07: 0x42b660 (also COMD_Stop and DIR_Left)
C4Value FnCOMD_None(C4FNPARS) { return COMD_None; }

// 4.07: 0x42b670 (also COMD_UpRight)
C4Value FnC4D_Structure(C4FNPARS) { return C4D_Structure; }

// 4.07: 0x42b680
C4Value FnCOMD_Right(C4FNPARS) { return COMD_Right; }

// 4.07: 0x42b690
C4Value FnCOMD_Down(C4FNPARS) { return COMD_Down; }

// 4.07: 0x42b6a0
C4Value FnCOMD_DownLeft(C4FNPARS) { return COMD_DownLeft; }

// 4.07: 0x42b6b0
C4Value FnCOMD_Left(C4FNPARS) { return COMD_Left; }

// 4.07: 0x42b6c0 (also COMD_UpLeft)
C4Value FnC4D_Living(C4FNPARS) { return C4D_Living; }

// 4.07: 0x42b6d0 (also COMD_Up and DIR_Right)
C4Value FnC4D_StaticBack(C4FNPARS) { return C4D_StaticBack; }

// 4.07: 0x42b6e0
C4Value FnOCF_Prey(C4FNPARS) { return OCF_Prey; }

// 4.07: 0x42b6f0
C4Value FnOCF_Living(C4FNPARS) { return OCF_Living; }

// 4.07: 0x42b700 (also COMD_DownRight and OCF_Grab)
C4Value FnC4D_Vehicle(C4FNPARS) { return C4D_Vehicle; }

//------------------------------- Calling scripts -------------------------------

// 4.07: 0x42bae0
C4Value C4Object::Call(const char *szFunctionCall,
                       C4Value par0, C4Value par1, C4Value par2, C4Value par3, C4Value par4)
	{
	char szLabel[99+1+1+3]; // 4.07: 104 bytes
	const char *cpLabel;
	if (!Status || !Def || !Def->Script) return 0;
	ScriptCallCount++;
	// Find the label
	SCopyL(szFunctionCall,szLabel,99);
	SAppend(":",szLabel);
	if (!(cpLabel=SSearch(Def->Script,szLabel,TRUE))) return 0;
	// Execute
	C4Thread cthr(cpLabel,this);
	cthr.Parameter[0]=par0;
	cthr.Parameter[1]=par1;
	cthr.Parameter[2]=par2;
	cthr.Parameter[3]=par3;
	cthr.Parameter[4]=par4;
	return cthr.Execute();
	}

// 4.07: 0x42bc00
C4Value C4Game::ScriptCall(const char *szFunction,
                           C4Value par0, C4Value par1, C4Value par2, C4Value par3, C4Value par4)
	{
	char szLabel[99+1+1+3]; // 4.07: 104 bytes
	const char *cpLabel;
	if (!Script) return 0;
	ScriptCallCount++;
	// Find the label
	SCopyL(szFunction,szLabel,99);
	SAppend(":",szLabel);
	if (!(cpLabel=SSearch(Script,szLabel,TRUE))) return 0;
	// Execute
	C4Thread cthr(cpLabel,NULL);
	cthr.Parameter[0]=par0;
	cthr.Parameter[1]=par1;
	cthr.Parameter[2]=par2;
	cthr.Parameter[3]=par3;
	cthr.Parameter[4]=par4;
	return cthr.Execute();
	}
