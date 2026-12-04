/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Functions mapped by C4Script */

/* 4.07: the script function table C4ScriptFnMap (0x4463e0) has 149 entries
   {name, function}. C4Thread::ExecuteStatement looks the identifier up and
   calls the function cdecl with the thread and ten parameter values (unused
   ones are 0); each function reads as many as it needs. Constants such as
   COMD_Left or C4D_Living are functions too; identical ones were folded by
   the linker, so several table entries share one function.

   Ghidra found only 25 of the table's functions (the ones listed in
   names/Clonk.c4x.tsv); the others were read from the disassembly. All of
   them take the generic parameter list (C4FNPARS) here, so the table can
   call them without casts; the comment of each one gives its script
   parameters (par0, par1 ... in order). "pObj" parameters default to the
   calling object (cthr->cObj) where the comment does not say otherwise.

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

//------------------------------- Script functions (address order) -------------------------------

C4Value FnThis(C4FNPARS); // 4.07: 0x429500 () cObj
C4Value FnReturn(C4FNPARS); // 4.07: 0x429510 (iValue) sets Return
C4Value FnGoto(C4FNPARS); // 4.07: 0x429520 (iCounter) Game.ScriptCounter=iCounter, sets Return
C4Value Fn_if(C4FNPARS); // 4.07: 0x429540 (fCondition) sets NextStatementAdjacent; SkipNextStatement if !fCondition
C4Value FnChangeDef(C4FNPARS); // 4.07: 0x429560 (idNew, pObj)
C4Value FnExplode(C4FNPARS); // 4.07: 0x429590 (iLevel, pObj)
C4Value FnIncinerate(C4FNPARS); // 4.07: 0x4295c0 (pObj)
C4Value FnDeathAnnounce(C4FNPARS); // 4.07: 0x4295f0 () random death message (IDS 0x3f5+) above cObj if Config.AnnounceDeath
C4Value FnGrabContents(C4FNPARS); // 4.07: 0x429660 (pFrom) all contents of pFrom enter cObj
C4Value FnPunch(C4FNPARS); // 4.07: 0x4296b0 (pTarget, iStrength) ObjectComPunch
C4Value FnJump(C4FNPARS); // 4.07: 0x4296d0 () ObjectComJump
C4Value FnExit(C4FNPARS); // 4.07: 0x4296f0 (pObj, tx, ty, tr, txdir, tydir, trdir) tx,ty relative to cObj; tr -1 random; trdir tenths
C4Value FnSplit2Components(C4FNPARS); // 4.07: 0x4297e0 (pObj)
C4Value FnAssignRemoval(C4FNPARS); // 4.07: 0x429960 (pObj)
C4Value FnActivateMenu(C4FNPARS); // 4.07: 0x429990 (pObj, szMenu, iData) "Construction" or "Magic"
C4Value FnForcePosition(C4FNPARS); // 4.07: 0x429a00 (pObj, tx, ty)
C4Value FnDoCon(C4FNPARS); // 4.07: 0x429a20 (iPercent, pObj)
C4Value FnDoEnergy(C4FNPARS); // 4.07: 0x429a70 (iChange, pObj)
C4Value FnDoMagicEnergy(C4FNPARS); // 4.07: 0x429aa0 (iChange, pObj) units of 1000
C4Value FnSetEntrance(C4FNPARS); // 4.07: 0x429b40 (iStatus) cObj
C4Value FnSetRDir(C4FNPARS); // 4.07: 0x429b60 (iRDir) cObj, tenths
C4Value FnSetXDir(C4FNPARS); // 4.07: 0x429c10 (iXDir, pObj) tenths
C4Value FnSetR(C4FNPARS); // 4.07: 0x429cb0 (iR) cObj
C4Value FnSetAction(C4FNPARS); // 4.07: 0x429d00 (szAction, pTarget, pTarget2) cObj
C4Value FnObjectSetAction(C4FNPARS); // 4.07: 0x429d40 (pObj, szAction, pTarget)
C4Value FnSetComDir(C4FNPARS); // 4.07: 0x429d70 (iComDir, pObj)
C4Value FnSetDir(C4FNPARS); // 4.07: 0x429da0 (iDir, pObj)
C4Value FnSetCategory(C4FNPARS); // 4.07: 0x429dd0 (dwCategory, pObj)
C4Value FnSetAlive(C4FNPARS); // 4.07: 0x429e00 (fAlive) cObj
C4Value FnSetPhase(C4FNPARS); // 4.07: 0x429e20 (iPhase) cObj
C4Value FnSetCommand(C4FNPARS); // 4.07: 0x429e50 (pObj, szCommand, pTarget, iTx, iTy) "Exit", "None", "Follow", "Build", "MoveTo"
C4Value FnGetAction(C4FNPARS); // 4.07: 0x429f70 (pObj) ActMap name or "Idle"
C4Value FnGetActionTarget(C4FNPARS); // 4.07: 0x429fb0 (iIndex, pObj) 0 Target, 1 Target2
C4Value FnGetDir(C4FNPARS); // 4.07: 0x429fe0 (pObj)
C4Value FnGetPhase(C4FNPARS); // 4.07: 0x42a000 (pObj)
C4Value FnGetEnergy(C4FNPARS); // 4.07: 0x42a020 (pObj) percent of C4MaxPhysical
C4Value FnGetRDir(C4FNPARS); // 4.07: 0x42a060 (pObj) tenths
C4Value FnGetComDir(C4FNPARS); // 4.07: 0x42a090 (pObj)
C4Value FnGetX(C4FNPARS); // 4.07: 0x42a0b0 (pObj)
C4Value FnGetVertex(C4FNPARS); // 4.07: 0x42a0d0 (iIndex, fY, pObj)
C4Value FnGetY(C4FNPARS); // 4.07: 0x42a120 (pObj)
C4Value FnGetAlive(C4FNPARS); // 4.07: 0x42a140 (pObj)
C4Value FnGetOwner(C4FNPARS); // 4.07: 0x42a160 (pObj) -1 none
C4Value FnGetController(C4FNPARS); // 4.07: 0x42a180 (pObj) -1 none
C4Value FnGetCategory(C4FNPARS); // 4.07: 0x42a1a0 (pObj)
C4Value FnGetDamage(C4FNPARS); // 4.07: 0x42a1c0 () cObj
C4Value FnGetActTime(C4FNPARS); // 4.07: 0x42a1e0 () cObj
C4Value FnGetID(C4FNPARS); // 4.07: 0x42a1f0 (pObj) no cObj default
C4Value FnGetBase(C4FNPARS); // 4.07: 0x42a200 (pObj) -1 none
C4Value FnGetMenu(C4FNPARS); // 4.07: 0x42a220 (pObj) -1 none
C4Value FnContained(C4FNPARS); // 4.07: 0x42a240 (pObj)
C4Value FnContents(C4FNPARS); // 4.07: 0x42a260 (iIndex, pObj) skips attached objects
C4Value FnContentsCount(C4FNPARS); // 4.07: 0x42a2c0 (id, pObj)
C4Value FnFindContents(C4FNPARS); // 4.07: 0x42a2f0 (id, pObj)
C4Value FnFindOtherContents(C4FNPARS); // 4.07: 0x42a320 (id, pObj)
C4Value FnActIdle(C4FNPARS); // 4.07: 0x42a350 () cObj
C4Value FnCheckEnergyNeedChain(C4FNPARS); // 4.07: 0x42a370 (pObj)
C4Value FnEnergyCheck(C4FNPARS); // 4.07: 0x42a400 (iEnergy, pObj)
C4Value FnStuck(C4FNPARS); // 4.07: 0x42a450 (pObj)
C4Value FnInLiquid(C4FNPARS); // 4.07: 0x42a480 (pObj)
C4Value FnOnFire(C4FNPARS); // 4.07: 0x42a4b0 (pObj)
C4Value FnComponentAll(C4FNPARS); // 4.07: 0x42a4d0 (pObj, id) whether id is the only component of pObj's def
C4Value FnCreateObject(C4FNPARS); // 4.07: 0x42a540 (id, x, y, iOwner) relative to cObj, which also gives the owner
C4Value FnCreateConstruction(C4FNPARS); // 4.07: 0x42a590 (id, x, y, iOwner, iConPercent, fTerrain) relative to cObj, which also gives the owner
C4Value FnCreateContents(C4FNPARS); // 4.07: 0x42a610 (id, pObj)
C4Value FnFindObject(C4FNPARS); // 4.07: 0x42a640 (id, x, y, wdt, hgt, dwOCF, szAction, pActionTarget) relative to cObj unless the area is all 0; excludes cObj
C4Value FnFlameConsumeMaterial(C4FNPARS); // 4.07: 0x42a6c0 (x, y)
C4Value FnSmoke(C4FNPARS); // 4.07: 0x42a780 (x, y, iLevel)
C4Value FnBubble(C4FNPARS); // 4.07: 0x42a7c0 (x, y)
C4Value FnExtractLiquid(C4FNPARS); // 4.07: 0x42a810 (x, y)
C4Value FnInsertMaterial(C4FNPARS); // 4.07: 0x42a8c0 (iMat, x, y)
C4Value FnObjectInsertMaterial(C4FNPARS); // 4.07: 0x42a910 (iMat, pObj) into a barrel of pObj, else at its position
C4Value FnObjectExtractLiquid(C4FNPARS); // 4.07: 0x42a9f0 (pObj) from a filled barrel in pObj
C4Value FnGetMaterial(C4FNPARS); // 4.07: 0x42ab30 (x, y)
C4Value FnGBackSolid(C4FNPARS); // 4.07: 0x42aba0 (x, y)
C4Value FnExtractMaterialAmount(C4FNPARS); // 4.07: 0x42ac50 (x, y, iMat, iAmount)
C4Value FnSound(C4FNPARS); // 4.07: 0x42acf0 (szSound)
C4Value FnGameOver(C4FNPARS); // 4.07: 0x42ad10 ()
C4Value FnMessage(C4FNPARS); // 4.07: 0x42ad20 (szMessage) "Text$SpeechSound"
C4Value FnScriptGo(C4FNPARS); // 4.07: 0x42add0 (fGo) Game.ScriptTimer
C4Value FnCastPXS(C4FNPARS); // 4.07: 0x42ade0 (szMaterial, iAmount, iLevel) at cObj
C4Value FnCastObjects(C4FNPARS); // 4.07: 0x42ae30 (id, iAmount, iLevel, x, y) at cObj if any (x,y ignored)
C4Value FnMaterial(C4FNPARS); // 4.07: 0x42ae70 (szMaterial)
C4Value FnPlaceVegetation(C4FNPARS); // 4.07: 0x42ae90 (id, x, y, wdt, hgt, iGrowth)
C4Value FnPlayerInCom(C4FNPARS); // 4.07: 0x42aee0 (iPlr, iCom)
C4Value FnHostile(C4FNPARS); // 4.07: 0x42af00 (iPlr1, iPlr2)
C4Value FnSetPlrView(C4FNPARS); // 4.07: 0x42af20 (iPlr, pTarget)
C4Value FnSetPlrShowControl(C4FNPARS); // 4.07: 0x42af60 (iPlr, szControls) StringBitEval
C4Value FnSetPlrShowControlPos(C4FNPARS); // 4.07: 0x42afb0 (iPlr, iPos)
C4Value FnGetPlrView(C4FNPARS); // 4.07: 0x42aff0 (iPlr)
C4Value FnGetWealth(C4FNPARS); // 4.07: 0x42b020 (iPlr)
C4Value FnGetHiRank(C4FNPARS); // 4.07: 0x42b050 (iPlr)
C4Value FnGetCrew(C4FNPARS); // 4.07: 0x42b080 (iPlr, iIndex)
C4Value FnGetCursor(C4FNPARS); // 4.07: 0x42b0c0 (iPlr)
C4Value FnGetSelectCount(C4FNPARS); // 4.07: 0x42b0f0 (iPlr)
C4Value FnGetWind(C4FNPARS); // 4.07: 0x42b120 (x, y)
C4Value FnSetWind(C4FNPARS); // 4.07: 0x42b170 (iWind)
C4Value FnGetTemperature(C4FNPARS); // 4.07: 0x42b1c0 ()
C4Value FnLandscapeWidth(C4FNPARS); // 4.07: 0x42b1d0 ()
C4Value FnLandscapeHeight(C4FNPARS); // 4.07: 0x42b1e0 ()
C4Value FnLaunchLightning(C4FNPARS); // 4.07: 0x42b1f0 (x, y, xdir, xrange, ydir, yrange)
C4Value FnLaunchVolcano(C4FNPARS); // 4.07: 0x42b220 (x)
C4Value FnLaunchEarthquake(C4FNPARS); // 4.07: 0x42b290 (x, y)
C4Value FnShakeFree(C4FNPARS); // 4.07: 0x42b2e0 (x, y, rad)
C4Value FnDigFree(C4FNPARS); // 4.07: 0x42b300 (x, y, rad)
C4Value FnDigFreeRect(C4FNPARS); // 4.07: 0x42b320 (x, y, wdt, hgt)
C4Value FnNot(C4FNPARS); // 4.07: 0x42b350 (a)
C4Value FnOr(C4FNPARS); // 4.07: 0x42b360 (a, b, c, d, e)
C4Value FnAnd(C4FNPARS); // 4.07: 0x42b3a0 (a, b)
C4Value FnBitAnd(C4FNPARS); // 4.07: 0x42b3c0 (a, b)
C4Value FnEqual(C4FNPARS); // 4.07: 0x42b3d0 (a, b)
C4Value FnLessThan(C4FNPARS); // 4.07: 0x42b3e0 (a, b)
C4Value FnGreaterThan(C4FNPARS); // 4.07: 0x42b3f0 (a, b)
C4Value FnSum(C4FNPARS); // 4.07: 0x42b400 (a, b, c, d)
C4Value FnSub(C4FNPARS); // 4.07: 0x42b420 (a, b, c, d)
C4Value FnAbs(C4FNPARS); // 4.07: 0x42b440 (a)
C4Value FnMul(C4FNPARS); // 4.07: 0x42b450 (a, b)
C4Value FnDiv(C4FNPARS); // 4.07: 0x42b460 (a, b) 0 if b is 0
C4Value FnMin(C4FNPARS); // 4.07: 0x42b480 (a, b)
C4Value FnMax(C4FNPARS); // 4.07: 0x42b4a0 (a, b)
C4Value FnBoundBy(C4FNPARS); // 4.07: 0x42b4c0 (iValue, iMin, iMax)
C4Value FnSEqual(C4FNPARS); // 4.07: 0x42b4e0 (sz1, sz2)
C4Value FnRandom(C4FNPARS); // 4.07: 0x42b520 (iRange) rand()%iRange, 0 if iRange is 0
C4Value FnAssignVar(C4FNPARS); // 4.07: 0x42b540 (iIndex, iValue) Variable[0..9]
C4Value FnVar(C4FNPARS); // 4.07: 0x42b560 (iIndex)
C4Value FnPar(C4FNPARS); // 4.07: 0x42b580 (iIndex) Parameter[0..4]
C4Value FnCall(C4FNPARS); // 4.07: 0x42b5a0 (szFunction, par0..par4) cObj->Call
C4Value FnObjectCall(C4FNPARS); // 4.07: 0x42b5f0 (pObj, szFunction, par0..par4)
C4Value FnC4D_All(C4FNPARS); // 4.07: 0x42b640 () -1
C4Value FnC4D_Object(C4FNPARS); // 4.07: 0x42b650 () 16
C4Value FnCOMD_None(C4FNPARS); // 4.07: 0x42b660 () 0 (table: COMD_None, COMD_Stop, DIR_Left)
C4Value FnC4D_Structure(C4FNPARS); // 4.07: 0x42b670 () 2 (table: C4D_Structure, COMD_UpRight)
C4Value FnCOMD_Right(C4FNPARS); // 4.07: 0x42b680 () 3
C4Value FnCOMD_Down(C4FNPARS); // 4.07: 0x42b690 () 5
C4Value FnCOMD_DownLeft(C4FNPARS); // 4.07: 0x42b6a0 () 6
C4Value FnCOMD_Left(C4FNPARS); // 4.07: 0x42b6b0 () 7
C4Value FnC4D_Living(C4FNPARS); // 4.07: 0x42b6c0 () 8 (table: C4D_Living, COMD_UpLeft)
C4Value FnC4D_StaticBack(C4FNPARS); // 4.07: 0x42b6d0 () 1 (table: C4D_StaticBack, COMD_Up, DIR_Right)
C4Value FnOCF_Prey(C4FNPARS); // 4.07: 0x42b6e0 () OCF_Prey
C4Value FnOCF_Living(C4FNPARS); // 4.07: 0x42b6f0 () OCF_Living
C4Value FnC4D_Vehicle(C4FNPARS); // 4.07: 0x42b700 () 4 (table: C4D_Vehicle, COMD_DownRight, OCF_Grab)
