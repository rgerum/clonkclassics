/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Functions mapped by C4Script */

/* 4.07: the script function table C4ScriptFnMap (0x4463e0) has 149 entries
   {name, function}. C4Thread::ExecuteStatement looks the identifier up and
   calls the function cdecl with the thread and ten parameter values (unused
   ones are 0); each function reads as many as it needs. Constants such as
   COMD_Left or C4D_Living are functions too; identical ones were folded by
   the linker, so several table entries share one function.

   Ghidra found only 25 of the table's functions (the ones listed in
   names/Clonk.c4x.tsv); the rest have no function boundaries in the
   decompile. Those are declared below with the generic C4ScriptFnPtr
   parameter list (C4FNPARS) and their address from the table; their real
   parameters still have to be read from the disassembly (4.07?).

   Values: an integer, a C4ID, an object pointer, or a pointer to a string
   literal in the script text (at its opening quote; FnStringPar strips the
   quotes). Port: see C4Value in C4Thread.h. */

#pragma once

#include <C4Id.h>
#include <C4Thread.h>

// The parameter list the interpreter calls every table function with
#define C4FNPARS C4Thread *cthr, C4Value par0, C4Value par1, C4Value par2, C4Value par3, C4Value par4, C4Value par5, C4Value par6, C4Value par7, C4Value par8, C4Value par9

typedef C4Value (*C4ScriptFnPtr)(C4FNPARS);

struct C4ScriptFnDef
  {
  const char *Identifier;
  C4ScriptFnPtr Function;
  };

const int C4ScriptFnMapSize = 149;

extern C4ScriptFnDef C4ScriptFnMap[C4ScriptFnMapSize]; // 4.07: 0x4463e0

// 4.07: 0x429360
// Copies a string parameter without its quotes into a static buffer (FnStringParBuffer).
const char *FnStringPar(const char *szPar);
extern char FnStringParBuffer[500+1]; // 4.07: 0x49b730
// Message buffer of FnDeathAnnounce and the error output of C4Thread::Execute
extern char ScriptMessageBuffer[504]; // 4.07: 0x49b928 4.07?: size (up to 0x49bb20)

// 4.07: 0x4294d0
// Bit i is set for each character of szString that is neither '_' nor ' '.
int StringBitEval(const char *szString);

//------------------------------- Functions found by Ghidra -------------------------------

C4Value Fn_if(C4Thread *cthr, BOOL fCondition); // 4.07: 0x429540 (sets NextStatementAdjacent; SkipNextStatement if !fCondition)
C4Value FnDeathAnnounce(C4Thread *cthr); // 4.07: 0x4295f0 (random death message (IDS 0x3f5+) above cObj if Config.AnnounceDeath)
C4Value FnExit(C4Thread *cthr, C4Object *pObj, int tx, int ty, int tr, int txdir, int tydir, int trdir); // 4.07: 0x4296f0 (tx,ty relative to cObj; tr -1 random; txdir/tydir whole pixels, trdir tenths)
C4Value FnSetXDir(C4Thread *cthr, int nxdir, C4Object *pObj); // 4.07: 0x429c10 (tenths; pObj NULL: cObj)
C4Value FnSetAction(C4Thread *cthr, const char *szAction, C4Object *pTarget, C4Object *pTarget2); // 4.07: 0x429d00
C4Value FnSetPhase(C4Thread *cthr, int iVal); // 4.07: 0x429e20
C4Value FnGetVertex(C4Thread *cthr, int iIndex, BOOL fY, C4Object *pObj); // 4.07: 0x42a0d0
C4Value FnComponentAll(C4Thread *cthr, C4Object *pObj, C4ID c_id); // 4.07: 0x42a4d0 (whether c_id is pObj's only component)
C4Value FnSetPlrView(C4Thread *cthr, int iPlr, C4Object *pTarget); // 4.07: 0x42af20
C4Value FnSetPlrShowControl(C4Thread *cthr, int iPlr, const char *szControls); // 4.07: 0x42af60 (StringBitEval)
C4Value FnSetPlrShowControlPos(C4Thread *cthr, int iPlr, int iPos); // 4.07: 0x42afb0
C4Value FnGetPlrView(C4Thread *cthr, int iPlr); // 4.07: 0x42aff0
C4Value FnGetWealth(C4Thread *cthr, int iPlr); // 4.07: 0x42b020
C4Value FnGetHiRank(C4Thread *cthr, int iPlr); // 4.07: 0x42b050
C4Value FnGetCrew(C4Thread *cthr, int iPlr, int iIndex); // 4.07: 0x42b080
C4Value FnGetCursor(C4Thread *cthr, int iPlr); // 4.07: 0x42b0c0
C4Value FnGetSelectCount(C4Thread *cthr, int iPlr); // 4.07: 0x42b0f0
C4Value FnRandom(C4Thread *cthr, int iRange); // 4.07: 0x42b520 (rand()%iRange)
C4Value FnCall(C4Thread *cthr, const char *szFunction, C4Value par0, C4Value par1, C4Value par2, C4Value par3, C4Value par4); // 4.07: 0x42b5a0 (cObj->Call)
C4Value FnObjectCall(C4Thread *cthr, C4Object *pObj, const char *szFunction, C4Value par0, C4Value par1, C4Value par2, C4Value par3, C4Value par4); // 4.07: 0x42b5f0
C4Value FnCOMD_None(C4Thread *cthr); // 4.07: 0x42b660 (table: COMD_None, COMD_Stop, DIR_Left; returns 0)

//------------- Table functions without a decompile (parameters 4.07?) -------------

C4Value FnThis(C4FNPARS); // 4.07: 0x429500 (table: this)
C4Value FnReturn(C4FNPARS); // 4.07: 0x429510 (table: return)
C4Value FnGoto(C4FNPARS); // 4.07: 0x429520 (table: goto)
C4Value FnChangeDef(C4FNPARS); // 4.07: 0x429560
C4Value FnExplode(C4FNPARS); // 4.07: 0x429590
C4Value FnIncinerate(C4FNPARS); // 4.07: 0x4295c0
C4Value FnGrabContents(C4FNPARS); // 4.07: 0x429660
C4Value FnPunch(C4FNPARS); // 4.07: 0x4296b0
C4Value FnJump(C4FNPARS); // 4.07: 0x4296d0
C4Value FnSplit2Components(C4FNPARS); // 4.07: 0x4297e0
C4Value FnAssignRemoval(C4FNPARS); // 4.07: 0x429960
C4Value FnActivateMenu(C4FNPARS); // 4.07: 0x429990
C4Value FnForcePosition(C4FNPARS); // 4.07: 0x429a00
C4Value FnDoCon(C4FNPARS); // 4.07: 0x429a20
C4Value FnDoEnergy(C4FNPARS); // 4.07: 0x429a70
C4Value FnDoMagicEnergy(C4FNPARS); // 4.07: 0x429aa0
C4Value FnSetEntrance(C4FNPARS); // 4.07: 0x429b40
C4Value FnSetRDir(C4FNPARS); // 4.07: 0x429b60
C4Value FnSetR(C4FNPARS); // 4.07: 0x429cb0
C4Value FnObjectSetAction(C4FNPARS); // 4.07: 0x429d40
C4Value FnSetComDir(C4FNPARS); // 4.07: 0x429d70
C4Value FnSetDir(C4FNPARS); // 4.07: 0x429da0
C4Value FnSetCategory(C4FNPARS); // 4.07: 0x429dd0
C4Value FnSetAlive(C4FNPARS); // 4.07: 0x429e00
C4Value FnSetCommand(C4FNPARS); // 4.07: 0x429e50
C4Value FnGetAction(C4FNPARS); // 4.07: 0x429f70
C4Value FnGetActionTarget(C4FNPARS); // 4.07: 0x429fb0
C4Value FnGetDir(C4FNPARS); // 4.07: 0x429fe0
C4Value FnGetPhase(C4FNPARS); // 4.07: 0x42a000
C4Value FnGetEnergy(C4FNPARS); // 4.07: 0x42a020
C4Value FnGetRDir(C4FNPARS); // 4.07: 0x42a060
C4Value FnGetComDir(C4FNPARS); // 4.07: 0x42a090
C4Value FnGetX(C4FNPARS); // 4.07: 0x42a0b0
C4Value FnGetY(C4FNPARS); // 4.07: 0x42a120
C4Value FnGetAlive(C4FNPARS); // 4.07: 0x42a140
C4Value FnGetOwner(C4FNPARS); // 4.07: 0x42a160
C4Value FnGetController(C4FNPARS); // 4.07: 0x42a180
C4Value FnGetCategory(C4FNPARS); // 4.07: 0x42a1a0
C4Value FnGetDamage(C4FNPARS); // 4.07: 0x42a1c0
C4Value FnGetActTime(C4FNPARS); // 4.07: 0x42a1e0
C4Value FnGetID(C4FNPARS); // 4.07: 0x42a1f0
C4Value FnGetBase(C4FNPARS); // 4.07: 0x42a200
C4Value FnGetMenu(C4FNPARS); // 4.07: 0x42a220
C4Value FnContained(C4FNPARS); // 4.07: 0x42a240
C4Value FnContents(C4FNPARS); // 4.07: 0x42a260
C4Value FnContentsCount(C4FNPARS); // 4.07: 0x42a2c0
C4Value FnFindContents(C4FNPARS); // 4.07: 0x42a2f0
C4Value FnFindOtherContents(C4FNPARS); // 4.07: 0x42a320
C4Value FnActIdle(C4FNPARS); // 4.07: 0x42a350
C4Value FnCheckEnergyNeedChain(C4FNPARS); // 4.07: 0x42a370
C4Value FnEnergyCheck(C4FNPARS); // 4.07: 0x42a400
C4Value FnStuck(C4FNPARS); // 4.07: 0x42a450
C4Value FnInLiquid(C4FNPARS); // 4.07: 0x42a480
C4Value FnOnFire(C4FNPARS); // 4.07: 0x42a4b0
C4Value FnCreateObject(C4FNPARS); // 4.07: 0x42a540
C4Value FnCreateConstruction(C4FNPARS); // 4.07: 0x42a590
C4Value FnCreateContents(C4FNPARS); // 4.07: 0x42a610
C4Value FnFindObject(C4FNPARS); // 4.07: 0x42a640
C4Value FnFlameConsumeMaterial(C4FNPARS); // 4.07: 0x42a6c0
C4Value FnSmoke(C4FNPARS); // 4.07: 0x42a780
C4Value FnBubble(C4FNPARS); // 4.07: 0x42a7c0
C4Value FnExtractLiquid(C4FNPARS); // 4.07: 0x42a810
C4Value FnInsertMaterial(C4FNPARS); // 4.07: 0x42a8c0
C4Value FnObjectInsertMaterial(C4FNPARS); // 4.07: 0x42a910
C4Value FnObjectExtractLiquid(C4FNPARS); // 4.07: 0x42a9f0
C4Value FnGetMaterial(C4FNPARS); // 4.07: 0x42ab30
C4Value FnGBackSolid(C4FNPARS); // 4.07: 0x42aba0
C4Value FnExtractMaterialAmount(C4FNPARS); // 4.07: 0x42ac50
C4Value FnSound(C4FNPARS); // 4.07: 0x42acf0
C4Value FnGameOver(C4FNPARS); // 4.07: 0x42ad10
C4Value FnMessage(C4FNPARS); // 4.07: 0x42ad20
C4Value FnScriptGo(C4FNPARS); // 4.07: 0x42add0
C4Value FnCastPXS(C4FNPARS); // 4.07: 0x42ade0
C4Value FnCastObjects(C4FNPARS); // 4.07: 0x42ae30
C4Value FnMaterial(C4FNPARS); // 4.07: 0x42ae70
C4Value FnPlaceVegetation(C4FNPARS); // 4.07: 0x42ae90
C4Value FnPlayerInCom(C4FNPARS); // 4.07: 0x42aee0
C4Value FnHostile(C4FNPARS); // 4.07: 0x42af00
C4Value FnGetWind(C4FNPARS); // 4.07: 0x42b120
C4Value FnSetWind(C4FNPARS); // 4.07: 0x42b170
C4Value FnGetTemperature(C4FNPARS); // 4.07: 0x42b1c0
C4Value FnLandscapeWidth(C4FNPARS); // 4.07: 0x42b1d0
C4Value FnLandscapeHeight(C4FNPARS); // 4.07: 0x42b1e0
C4Value FnLaunchLightning(C4FNPARS); // 4.07: 0x42b1f0
C4Value FnLaunchVolcano(C4FNPARS); // 4.07: 0x42b220
C4Value FnLaunchEarthquake(C4FNPARS); // 4.07: 0x42b290
C4Value FnShakeFree(C4FNPARS); // 4.07: 0x42b2e0
C4Value FnDigFree(C4FNPARS); // 4.07: 0x42b300
C4Value FnDigFreeRect(C4FNPARS); // 4.07: 0x42b320
C4Value FnNot(C4FNPARS); // 4.07: 0x42b350
C4Value FnOr(C4FNPARS); // 4.07: 0x42b360
C4Value FnAnd(C4FNPARS); // 4.07: 0x42b3a0
C4Value FnBitAnd(C4FNPARS); // 4.07: 0x42b3c0
C4Value FnEqual(C4FNPARS); // 4.07: 0x42b3d0
C4Value FnLessThan(C4FNPARS); // 4.07: 0x42b3e0
C4Value FnGreaterThan(C4FNPARS); // 4.07: 0x42b3f0
C4Value FnSum(C4FNPARS); // 4.07: 0x42b400
C4Value FnSub(C4FNPARS); // 4.07: 0x42b420
C4Value FnAbs(C4FNPARS); // 4.07: 0x42b440
C4Value FnMul(C4FNPARS); // 4.07: 0x42b450
C4Value FnDiv(C4FNPARS); // 4.07: 0x42b460
C4Value FnMin(C4FNPARS); // 4.07: 0x42b480
C4Value FnMax(C4FNPARS); // 4.07: 0x42b4a0
C4Value FnBoundBy(C4FNPARS); // 4.07: 0x42b4c0
C4Value FnSEqual(C4FNPARS); // 4.07: 0x42b4e0
C4Value FnAssignVar(C4FNPARS); // 4.07: 0x42b540
C4Value FnVar(C4FNPARS); // 4.07: 0x42b560
C4Value FnPar(C4FNPARS); // 4.07: 0x42b580
C4Value FnC4D_All(C4FNPARS); // 4.07: 0x42b640
C4Value FnC4D_Object(C4FNPARS); // 4.07: 0x42b650
C4Value FnC4D_Structure(C4FNPARS); // 4.07: 0x42b670 (table: C4D_Structure, COMD_UpRight)
C4Value FnCOMD_Right(C4FNPARS); // 4.07: 0x42b680
C4Value FnCOMD_Down(C4FNPARS); // 4.07: 0x42b690
C4Value FnCOMD_DownLeft(C4FNPARS); // 4.07: 0x42b6a0
C4Value FnCOMD_Left(C4FNPARS); // 4.07: 0x42b6b0
C4Value FnC4D_Living(C4FNPARS); // 4.07: 0x42b6c0 (table: C4D_Living, COMD_UpLeft)
C4Value FnC4D_StaticBack(C4FNPARS); // 4.07: 0x42b6d0 (table: C4D_StaticBack, COMD_Up, DIR_Right)
C4Value FnOCF_Prey(C4FNPARS); // 4.07: 0x42b6e0
C4Value FnOCF_Living(C4FNPARS); // 4.07: 0x42b6f0
C4Value FnC4D_Vehicle(C4FNPARS); // 4.07: 0x42b700 (table: C4D_Vehicle, COMD_DownRight, OCF_Grab)
