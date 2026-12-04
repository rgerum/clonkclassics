/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Lots of handler functions for object action */

/* 4.07: all cdecl free functions, as in Planet. Differences: no pThing
   parameters (the first contents object is always used), the menus pass a
   menu index instead of an id (ObjectComActivate, ObjectComGet,
   SellFromBase, Buy2Base, ObjectComMagic, ObjectComConstruct), and the
   construction, bridge, magic and line handling are 4.07-only code here.
   The COM_/CON_/COMD_ constants are in C4Constants.h. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>
#include <C4Id.h>
#include <Fixed.h>

// CON_* (key index) to COM_*: {CursorLeft,CursorToggle,CursorRight,Throw,Up,
// Dig,Left,Down,Right,PlayerMenu}. Planet's Control2Com() keeps it as a
// static; 4.07 indexes it directly (C4Game::KeyDown 0x40dcf0).
extern BYTE Con2Com[C4MaxKey]; // 4.07: 0x445c30

// Control name for the control display ("Left", "DigDouble" ...)
// 4.07: 0x40c140
const char *ComName(int iCom);
// 4.07: 0x40d9d0 (no fMultiline; Left/Throw->MenuLeft, Right/Dig->MenuRight, Up->MenuEnter, Down->MenuClose)
int Com2MenuCom(int iCom);

// Planet's C4Player::ObjectCom/ObjectCommand; in 4.07 cdecl functions on the player index.
// 4.07: 0x40d7c0 (TSV: C4Player::ObjectCom)
BOOL PlayerObjectCom(int iPlr, BYTE byCom, int iData); // iData goes to C4Object::DirectCom (C4Player::DirectCom passes -1)
// Throw and Jump go (as AddCommand) to all selected crew near the cursor, the others (SetCommand) to all selected crew but pTarget.
// 4.07: 0x40d850 (TSV: C4Player::ObjectCommand)
BOOL PlayerObjectCommand(int iPlr, int iCommand, C4Object *pTarget, int iTx, int iTy);

// 4.07: 0x4231e0
BOOL ObjectActionWalk(C4Object *cObj);
// 4.07: 0x423210
BOOL ObjectActionStand(C4Object *cObj);
// 4.07: 0x423230 (4.07: no return value)
BOOL ObjectActionJump(C4Object *cObj, FIXED xdir, FIXED ydir); // returns SetActionByName's result (eax)
// 4.07: 0x423270 (4.07: no return value)
BOOL ObjectActionDive(C4Object *cObj, FIXED xdir, FIXED ydir); // returns SetActionByName's result (eax)
// 4.07: 0x4232b0
BOOL ObjectActionTumble(C4Object *cObj, int dir, FIXED xdir, FIXED ydir);
// 4.07: 0x4232f0
BOOL ObjectActionGetPunched(C4Object *cObj, FIXED xdir, FIXED ydir);
// 4.07: 0x423320
BOOL ObjectActionKneel(C4Object *cObj);
// 4.07: 0x423350
BOOL ObjectActionFlat(C4Object *cObj, int dir);
// 4.07: 0x423390
BOOL ObjectActionScale(C4Object *cObj, int dir, int comdir);
// 4.07: 0x4233e0
BOOL ObjectActionHangle(C4Object *cObj, int dir, int comdir);
// 4.07: 0x423430 (throws the first contents object)
BOOL ObjectActionThrow(C4Object *cObj);
// 4.07: 0x423520
BOOL ObjectActionDig(C4Object *cObj, int iComDir);
// 4.07-only: needs LOAM or METL in the contents (consumed), bridge material in Action.Data
// 4.07: 0x423550
BOOL ObjectActionBridge(C4Object *cObj, int iComDir);
// 4.07: 0x423600
BOOL ObjectActionBuild(C4Object *cObj, C4Object *pTarget);
// 4.07: 0x423620
BOOL ObjectActionPush(C4Object *cObj, C4Object *pTarget);
// 4.07: 0x423640
BOOL ObjectActionFight(C4Object *cObj, C4Object *pTarget);
// 4.07: 0x423660
BOOL ObjectActionChop(C4Object *cObj, C4Object *pTarget);
// 4.07: one range for x and y (Planet: CheckCornerScale/CornerScaleOkay with iRangeX, iRangeY)
// 4.07: 0x423680
BOOL CornerScaleOkay(C4Object *cObj, int iRange);
// 4.07: 0x4236c0
BOOL ObjectActionCornerScale(C4Object *cObj);

// 4.07: 0x4237b0
BOOL ObjectComMovement(C4Object *cObj, int iComDir);
// 4.07: 0x4237e0
void ObjectComStop(C4Object *cObj);
// 4.07: 0x423800
BOOL ObjectComGrab(C4Object *cObj, C4Object *pTarget);
// 4.07: 0x423860
BOOL ObjectComUnGrab(C4Object *cObj);
// 4.07: 0x4238e0
BOOL ObjectComJump(C4Object *cObj); // the result of ObjectActionJump/ObjectActionDive
// 4.07: 0x423a20
void ObjectComLetGo(C4Object *cObj, int xdirf);
// 4.07: 0x423a40
BOOL ObjectComEnter(C4Object *cObj);
// 4.07: 0x423aa0
BOOL ObjectComUp(C4Object *cObj);
// 4.07: 0x423b10
BOOL ObjectComDig(C4Object *cObj);
// 4.07-only: continues an incomplete id in pContainer or creates one there, then builds it
// 4.07: 0x423b90
BOOL ObjectComBuildInContainer(C4Object *pContainer, C4ID id);
// 4.07-only: construction menu choice (index into the player's Knowledge by dwCategory)
// 4.07: 0x423c20
BOOL ObjectComConstruct(C4Object *cObj, int iIndex, DWORD dwCategory);
// Creates a line object of idType from pFrom to pTo (vertex 0/1, Action.Target/Target2)
// 4.07: 0x423d00
C4Object *CreateLine(C4ID idType, int iOwner, C4Object *pFrom, C4Object *pTo);
// 4.07: 0x423da0
BOOL ObjectComLineConstruction(C4Object *cObj);
// 4.07: 0x424290
void ObjectComDigDouble(C4Object *cObj);
// 4.07: 0x4244b0
BOOL ObjectComDownDouble(C4Object *cObj);
// 4.07: 0x424530 (puts the first contents object)
BOOL ObjectComPut(C4Object *cObj, C4Object *pTarget);
// 4.07: 0x424620 (throws the first contents object)
BOOL ObjectComThrow(C4Object *cObj);
// 4.07: 0x4246a0 (drops the first contents object)
BOOL ObjectComDrop(C4Object *cObj);
// 4.07: 0x4247b0
BOOL ObjectComChop(C4Object *cObj, C4Object *pTarget);
// 4.07: 0x424830
BOOL ObjectComBuild(C4Object *cObj, C4Object *pTarget);
// 4.07: 0x424870 (puts, or opens the activate (6) or get (3) menu)
BOOL ObjectComPutTake(C4Object *cObj, C4Object *pTarget);
// 4.07-only: get menu choice; takes object #iIndex from the grabbed Action.Target
// 4.07: 0x4248e0
BOOL ObjectComGet(C4Object *cObj, int iIndex);
// 4.07: menu index into the container's contents (Planet: id and pThing)
// 4.07: 0x424980
BOOL ObjectComActivate(C4Object *cObj, int iIndex);
// 4.07: 0x424a50 (4.07 also drains the puncher's energy by iPunch/5)
BOOL ObjectComPunch(C4Object *cObj, C4Object *pTarget, int iPunch=0);
// 4.07: 0x424b70
BOOL ObjectComCancelAttach(C4Object *cObj);
// 4.07-only: casts spell #iIndex of the player's Magic list
// 4.07: 0x424ba0
BOOL ObjectComMagic(C4Object *cObj, int iIndex);

// 4.07: shows the reasons at (iX,iY-25), not on an object
// 4.07: 0x40bee0
BOOL ConstructionCheck(C4ID id, int iX, int iY);
// 4.07: 0x40c0c0 (no pByObj)
BOOL CreateConstructionSite(int ctx, int cty, C4ID csid, int iOwner);

// 4.07: iIndex selects among pBase's contents of category 0x10017 (menu 5)
// 4.07: 0x40c6b0
BOOL SellFromBase(int iPlr, C4Object *pBase, int iIndex);
// 4.07: iIndex into the base owner's HomeBaseMaterial (menu 4)
// 4.07: 0x40c810
BOOL Buy2Base(int iPlr, C4Object *pBase, int iIndex);

// 4.07: 0x427900
BOOL CreatePowerConnection(C4Object *fbase, C4Object *tbase);
// 4.07: 0x4293b0
BOOL CheckEnergyNeedChain(C4Object *pObj, C4ObjectList &rEnergyChainChecked);
// A contained barrel of idType with fill < 200, else any contained BARL
// 4.07: 0x429450
C4Object *ObjectFindFillBarrel(C4Object *cObj, C4ID idType);
