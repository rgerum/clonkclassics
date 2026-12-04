/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* That which fills the world with life */

/* 4.07: C4Object has no virtual methods, no id (it reads Def->id), no
   Number, Timer, Local variables or audibility, and its menu is an integer
   (Menu/MenuSelect/MenuData, see C4Menu.h) instead of a C4Menu. The
   constructor does Planet's Default() and Init() in one. The 4.07-only
   Redraw flags support the dirty-rectangle drawing of C4Viewport.

   Several functions that the TSV files under C4Object:: are cdecl in 4.07
   and get the object as their first parameter (ClearCommands, AddCommand,
   SetCommand, CallControl, ContainedControl, DirectCom, DrawLine,
   BuyEnergy, AutoSellContents). They are static members here.

   C4Object offsets below are from docs/structs/0041ec00-structs.md and the
   constructor (0x41fd20). */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>
#include <C4Id.h>
#include <C4IDList.h>
#include <C4Shape.h>
#include <C4Facet.h>
#include <C4ObjectList.h>
#include <Fixed.h>
#include <C4Thread.h> // C4Value

// 4.07: sizeof 0x44 (C4Object+0x54 .. +0x97). 4.07 keeps no action name in
// the object: the byte at +0x40 is t_attach (ExecAction sets CNAT bits in
// it, DoMovement passes it to C4Shape::Attach), not Name.
class C4Action
  {
  public:
    // 4.07: 0x408810 (Default inlined)
    C4Action();
  public:
    int Act;               // +0x00 (ActMap index, ActIdle = -1)
    int Dir;               // +0x04
    int ComDir;            // +0x08
    int Time;              // +0x0c
    int Data;              // +0x10 (dig request, bridge material, barrel fill...)
    C4Object *Target;      // +0x14
    C4Object *Target2;     // +0x18
    int Phase;             // +0x1c
    int PhaseDelay;        // +0x20
    C4Facet Facet;         // +0x24
    int FacetX,FacetY;     // +0x38 +0x3c
    BYTE t_attach;         // +0x40 (CNAT bits)
  };

// 4.07: sizeof 0x520 (operator new(0x520) in C4Game::NewObject)
class C4Object
  {
  public:
    // 4.07: 0x41fd20 (Planet's Default() and Init() fused)
    C4Object(C4Def *ndef, int owner, C4ObjectInfo *info,
             int nx, int ny, int nr,
             FIXED nxdir, FIXED nydir, FIXED nrdir);
    // 4.07: 0x41ffc0
    ~C4Object();
  public:
    BYTE Status;           // +0x000 (0 = removed)
    C4Def *Def;            // +0x004
    BYTE RemovalDelay;     // +0x008 (=2 in AssignRemoval; deleted at 0)
    int Owner;             // +0x00c
    int Controller;        // +0x010
    C4ObjectInfo *Info;    // +0x014
    BYTE Unsorted;         // +0x018 (set in ChangeDef; ExecObjects resorts)
    DWORD Category;        // +0x01c (=Def->Category)
    BYTE Mobile;           // +0x020
    int x,y,r;             // +0x024 +0x028 +0x02c
    FIXED fix_x,fix_y,fix_r; // +0x030 +0x034 +0x038
    FIXED xdir,ydir,rdir;  // +0x03c +0x040 +0x044
    int motion_x,motion_y; // +0x048 +0x04c
    BYTE t_contact;        // +0x050 (=Shape.ContactCNAT)
    C4Action Action;       // +0x054
    C4Command *Command;    // +0x098 (list head)
    BYTE Select;           // +0x09c
    int NoCollectDelay;    // +0x0a0
    int Menu;              // +0x0a4 (4.07 menu type 0..11, 0 = none; see C4Menu.h)
    int MenuSelect;        // +0x0a8
    int MenuData;          // +0x0ac (e.g. a category)
    C4Shape Shape;         // +0x0b0
    BOOL MaskPut;          // +0x3a4
    int MaskPutMotion;     // +0x3a8
    DWORD OCF;             // +0x3ac
    int Base;              // +0x3b0 (-1 = none)
    int Con;               // +0x3b4 (FullCon = 100000)
    int Mass;              // +0x3b8
    int Damage;            // +0x3bc
    int Energy;            // +0x3c0
    int MagicEnergy;       // +0x3c4 (shown /1000)
    int Alive;             // +0x3c8
    int Breath;            // +0x3cc
    int FirePhase;         // +0x3d0
    BYTE OnFire;           // +0x3d4
    int InMat;             // +0x3d8 (MNone = -1)
    BYTE InLiquid;         // +0x3dc
    BYTE EntranceStatus;   // +0x3dd 4.07?: C4Command::Enter only activates the entrance when it is 0
    BYTE NeedEnergy;       // +0x3de (ExecAction: Energy < ActMap EnergyUsage)
    C4Object *Contained;   // +0x3e0
    C4ObjectList Contents; // +0x3e4
    C4IDList Component;    // +0x3f0 (copied from Def->Component)
    int Color;             // +0x4e0
    C4Facet BaseFace;      // +0x4e4
    C4Facet TopFace;       // +0x4f8
    SURFACE cBitmap;       // +0x50c
    SURFACE cSolidMask;    // +0x510
    BYTE Redraw[2];        // +0x514 4.07-only: drawn flag per back buffer page (index 0x4932d4)
    BYTE ViewportDrawn[2][4]; // +0x516 4.07-only: [page][viewport] drawn flags
    BYTE StatusRedraw;     // +0x51e 4.07-only: status panel refresh (menus, contents, energy)
  public:
    // Actions (C4Object.cpp)
    // 4.07: 0x408860 (no pTarget2/fStartCall; StartCall is always made)
    BOOL SetAction(int iAct, C4Object *pTarget=NULL);
    // 4.07: 0x408a60
    BOOL SetActionByName(const char *szActName, C4Object *pTarget=NULL);
    // 4.07: 0x408b00
    void SetDir(int tdir);
    // 4.07: 0x408b50
    int GetProcedure();
    // 4.07: 0x408c30
    void ContactAction();
    // 4.07: 0x409470
    void ExecAction();
    // Commands (C4Command.cpp)
    // 4.07: 0x40a9c0 (cdecl)
    static void ClearCommands(C4Object *cObj);
    // 4.07: 0x40aa00 (cdecl; deletes from the head up to and including pUntil)
    static void ClearCommand(C4Object *cObj, C4Command *pUntil);
    // 4.07: 0x40aa40 (cdecl; pushes to the front)
    static BOOL AddCommand(C4Object *cObj, int iCommand, C4Object *pTarget=NULL, int iTx=0, int iTy=0, int iTimer=0);
    // 4.07: 0x40aae0 (cdecl; ClearCommands, AddCommand, "Command" call)
    static void SetCommand(C4Object *cObj, int iCommand, C4Object *pTarget=NULL, int iTx=0, int iTy=0);
    // Control (C4ObjectCom.cpp)
    // 4.07: 0x40c260 (cdecl; "Control%s" call, returns the call result)
    static C4Value CallControl(C4Object *cObj, BYTE byCom, C4Value iData=0); // Port: C4Value (4.07: int), DirectCom passes an object
    // 4.07: 0x40c2b0 (cdecl; "Contained%s" call on cObj)
    static C4Value ContainedControl(C4Object *cObj, BYTE byCom, C4Value iData=0); // Port: C4Value (4.07: int), DirectCom passes an object
    // 4.07: 0x40ccf0 (cdecl; menu handling for menu types 1..11, then contained/regular coms;
    // iData is passed by PlayerObjectCom, but 4.07 never reads it)
    static void DirectCom(C4Object *cObj, BYTE byCom, int iData);
    // Drawing (C4Object.cpp; draws into the current viewport, see C4Viewport.h)
    // 4.07: 0x41ab80 (cdecl)
    static void DrawLine(C4Object *cObj);
    // 4.07: 0x41abf0
    void Draw();
    // 4.07: 0x41b560
    void DrawTopFace();
    // Movement (C4Movement.cpp)
    // 4.07: 0x41eda0 (always returns TRUE in 4.07)
    BOOL Contact(int cnat);
    // 4.07: 0x41edf0
    void DoMotion(int mx, int my);
    // 4.07: 0x41ee30
    void TargetBounds(int &ctco, int limit_low, int limit_hi, int cnat_low, int cnat_hi);
    // 4.07: 0x41ee70
    int ContactCheck(int atx, int aty);
    // 4.07: 0x41eed0
    void DoMovement();
    // 4.07: 0x41f7b0
    void Stabilize();
    // 4.07: 0x41f840
    void CopyMotion(C4Object *from);
    // 4.07: 0x41f880
    void ForcePosition(int tx, int ty);
    // 4.07: 0x41f8d0
    BOOL ExecMovement();
    // Object (C4Object.cpp)
    // 4.07: 0x420040
    void AssignRemoval();
    // 4.07: 0x4200e0 (4.07-only: clears Redraw[page])
    void SetRedraw();
    // 4.07: 0x4200f0 (4.07-only: sets Redraw[page], clears StatusRedraw)
    void ClearRedraw();
    // 4.07: 0x420110
    void UpdateShape();
    // 4.07: 0x420240
    void RecheckSolidMask();
    // 4.07: 0x4202d0
    void DestroySolidMask();
    // 4.07: 0x420300 (uses Def->SolidMask directly)
    void PutSolidMask();
    // 4.07: 0x420510 (no fCauseInstability; always checks instability)
    void RemoveSolidMask();
    // 4.07: 0x420670
    void UpdateSolidMask();
    // 4.07: 0x4206d0
    void UpdateFace();
    // 4.07: 0x420b90
    void UpdateMass();
    // 4.07: 0x420c30
    void ComponentConCutoff();
    // 4.07: 0x420c90
    void ComponentConGain();
    // 4.07: 0x420cf0
    void SetOCF();
    // 4.07: 0x421020
    BOOL ExecFire();
    // 4.07: 0x421260 (cdecl; called with the base building, Contained)
    static void BuyEnergy(C4Object *cObj);
    // 4.07: 0x4212c0
    BOOL ExecLife();
    // 4.07: 0x4217b0 (cdecl)
    static void AutoSellContents(C4Object *cObj);
    // 4.07: 0x4218f0
    void ExecBase();
    // 4.07: 0x421ab0 (4.07-only: closes menus that no longer fit the procedure)
    void ExecMenu();
    // 4.07: 0x421b80
    void Execute();
    // 4.07: 0x421bc0
    BOOL At(int ctx, int cty, DWORD &ocf);
    // 4.07: 0x421d10
    void AssignDeath();
    // 4.07: 0x421df0
    BOOL ChangeDef(C4ID idNew);
    // 4.07: 0x421eb0 (no iCausedBy)
    BOOL Incinerate();
    // 4.07: 0x421fd0
    BOOL Extinguish();
    // 4.07: 0x422010 (no iCausedBy)
    void DoDamage(int iLevel);
    // 4.07: 0x422040
    void DoEnergy(int iChange);
    // 4.07: 0x4220c0 (no iCausedBy)
    void Blast(int iLevel);
    // 4.07: 0x422120 (no fInitial)
    void DoCon(int iChange);
    // 4.07: 0x422320
    void DoExperience(int change);
    // 4.07: 0x422390 (no fCalls)
    BOOL Exit(int iX=0, int iY=0, int iR=0, FIXED iXDir=0, FIXED iYDir=0, FIXED iRDir=0);
    // 4.07: 0x422470 (no fCalls)
    BOOL Enter(C4Object *pTarget);
    // 4.07: 0x422520
    void Fling(FIXED txdir, FIXED tydir);
    // 4.07: 0x422560 (no by_obj)
    BOOL ActivateEntrance(int by_plr);
    // 4.07: 0x422650
    void Explode(int iLevel);
    // 4.07: 0x422680 (takes the builder's Contents instead of the builder)
    BOOL Build(int iLevel, C4ObjectList *pBuilderContents);
    // 4.07: 0x4229b0 (no pByObject)
    BOOL Chop();
    // 4.07: 0x4229f0
    BOOL Push(FIXED txdir, FIXED dforce, BOOL fStraighten);
    // 4.07: 0x422c20
    BOOL Lift(FIXED tydir, FIXED dforce);
    // 4.07: 0x422da0
    C4Object* CreateContents(C4ID n_id);
    // 4.07: 0x422df0
    BOOL CreateContentsByList(C4IDList &idlist);
    // 4.07: 0x422e60 (sets Menu/MenuSelect/MenuData only)
    BOOL ActivateMenu(int iMenu, int iMenuSelect=0, int iMenuData=0);
    // 4.07: 0x422ea0
    void CloseMenu();
    // 4.07: 0x422eb0
    BYTE GetArea(int &aX, int &aY, int &aWdt, int &aHgt);
    // 4.07: 0x422f00
    BYTE GetEntranceArea(int &aX, int &aY, int &aWdt, int &aHgt);
    // 4.07: 0x422fa0
    FIXED GetSpeed();
    // 4.07: 0x422fc0
    const char *GetName();
    // 4.07: 0x422fd0
    int GetValue();
    // 4.07: 0x4230a0
    C4PhysicalInfo *GetPhysical();
    // 4.07: 0x4230c0
    BOOL Promote(int torank, BOOL exception=FALSE);
    // 4.07: 0x423160
    void ClearPointers(C4Object *ptr);
    // Script (C4Script.cpp)
    // 4.07: 0x42bae0 (runs label "name:" of Def->Script; returns the result)
    C4Value Call(const char *szFunctionCall, C4Value par0=0, C4Value par1=0, C4Value par2=0, C4Value par3=0, C4Value par4=0); // Port: C4Value (4.07: int) so pointer parameters survive on 64-bit
  };

// Action helpers (C4Object.cpp, file statics in Planet)
// 4.07: 0x408b80
void NoAttachAction(C4Object *cObj);
// 4.07: 0x409120
void Towards(int &val, int target, int step);
// 4.07: 0x409160
void DoBridge(C4Object *clk);
// 4.07: 0x409270
void DoGravity(C4Object *cobj, BOOL fFloatFriction=TRUE);
// 4.07: 0x4093d0
void StopActionDelayCommand(C4Object *cobj);
// 4.07: 0x409400 (works on the shape, as in Planet)
BOOL ReduceLineSegments(C4Shape &rShape);
// 4.07: 0x4201c0 (Def/object face surfaces: recreated when the size changed)
BOOL RecheckSurface(SURFACE &sfcSurface, int iWdt, int iHgt);

extern int SolidMaskPutCount; // 4.07: 0x44c98c 4.07?: incremented by PutSolidMask; shown in the debug statistics
