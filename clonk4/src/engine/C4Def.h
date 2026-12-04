/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Object definition */

/* 4.07: C4DefCore.c4b (0x774 bytes, core version 1.6) and ActMap.c4b (an
   array of C4ActionDef, 0x16c bytes each) in every *.c4d are binary struct
   dumps. Planet's DefCore.txt and ActMap.txt came later; their field names
   are used here where the 4.07 meaning matches.

   TODO: this file holds only the cores so far. The runtime classes C4Def
   (sizeof 0x814, C4Def::Load 0x40def0) and C4DefList come later. */

#pragma once

#include <C4Id.h>
#include <C4IDList.h>
#include <C4InfoCore.h>

class C4Group;

// C4Rect/C4Shape have members in base and derived class, so the cores are
// not "standard layout"; offsetof still gives the plain layout.
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif

#if __has_include(<C4Shape.h>)
#include <C4Shape.h>
#else
// TODO: C4Shape.h. Until it exists, the data part of C4Rect, C4TargetRect
// and C4Shape is declared here so that C4DefCore has its layout.
class C4Rect
  {
  public:
    int32_t x,y,Wdt,Hgt;
  };

class C4TargetRect: public C4Rect
  {
  public:
    int32_t tx,ty;
  };

class C4Shape: public C4Rect
  {
  public:
    int32_t FireTop;
    int32_t VtxNum;
    int32_t VtxX[C4D_MaxVertex];
    int32_t VtxY[C4D_MaxVertex];
    int32_t VtxCNAT[C4D_MaxVertex];
    int32_t VtxFriction[C4D_MaxVertex];
		int32_t ContactCNAT;
		int32_t ContactCount;
		int32_t AttachMat;
    int32_t VtxContactCNAT[C4D_MaxVertex];
    int32_t VtxContactMat[C4D_MaxVertex];
  };
#endif

CHECK_SIZE(C4Rect, 0x10);
CHECK_SIZE(C4TargetRect, 0x18);
CHECK_OFFSET(C4Shape, FireTop,        0x010);
CHECK_OFFSET(C4Shape, VtxNum,         0x014);
CHECK_OFFSET(C4Shape, VtxX,           0x018);
CHECK_OFFSET(C4Shape, VtxY,           0x090);
CHECK_OFFSET(C4Shape, VtxCNAT,        0x108);
CHECK_OFFSET(C4Shape, VtxFriction,    0x180);
CHECK_OFFSET(C4Shape, ContactCNAT,    0x1f8);
CHECK_OFFSET(C4Shape, ContactCount,   0x1fc);
CHECK_OFFSET(C4Shape, AttachMat,      0x200);
CHECK_OFFSET(C4Shape, VtxContactCNAT, 0x204);
CHECK_OFFSET(C4Shape, VtxContactMat,  0x27c);
CHECK_SIZE(C4Shape, 0x2f4);

// Category bits. 4.07 uses Planet's values (C4ObjectList sorts by
// Category & C4D_SortLimit); the data uses all of these. Planet's Goal,
// Environment, CrewMember and Rule bits do not occur in 4.07.
const DWORD C4D_None           =    0,
            C4D_All            =		~C4D_None,

            C4D_StaticBack     =    1<<0,
            C4D_Structure      =    1<<1,
            C4D_Vehicle        =    1<<2,
            C4D_Living         =    1<<3,
            C4D_Object         =		1<<4,

            C4D_SortLimit = C4D_StaticBack | C4D_Structure | C4D_Vehicle | C4D_Living | C4D_Object,

						C4D_SelectBuilding	 =	1<<7,
						C4D_SelectVehicle		 =	1<<8,
						C4D_SelectMaterial	 =	1<<9,
						C4D_SelectKnowledge	 =	1<<10,
						C4D_SelectHomebase	 =	1<<11,
						C4D_SelectAnimal		 =	1<<12,
						C4D_SelectNest			 =	1<<13,
						C4D_SelectInEarth		 =	1<<14,
						C4D_SelectVegetation =	1<<15,

						C4D_TradeLiving			 =	1<<16,
						C4D_Magic            =	1<<17;

const int ActIdle=-1;
const int ActHold=-2;

class C4ActionDef
  {
  public:
    char Name[C4D_MaxIDLen+1];
    char ProcedureName[C4D_MaxIDLen+1];
    int32_t Procedure; // Mapped by C4Def::Load (ResolveProcedure); -1 in the file
    int32_t Directions;
    int32_t Length;
		int32_t Delay;
    char NextActionName[C4D_MaxIDLen+1];
    int32_t NextAction; // 4.07: stored precompiled in the file (an ActMap index or ActHold)
    char InLiquidAction[C4D_MaxIDLen+1];
    int32_t FacetBase;
    C4TargetRect Facet;
		int32_t FacetTopFace;
    char StartCall[C4D_MaxIDLen+1];
    int32_t NoOtherAction;
    int32_t Disabled;
    int32_t DigFree;
    int32_t FacetTargetStretch; // 4.07?: set in one action of the data; not seen read yet
    char Sound[C4D_MaxIDLen+1];
		int32_t EnergyUsage;
		int32_t fbuf[25]; // Reserve; zero in all data. Planet's Reverse, EndCall and PhaseCall came later
	public:
		void ResolveProcedure();
  };

CHECK_OFFSET(C4ActionDef, Name,               0x000);
CHECK_OFFSET(C4ActionDef, ProcedureName,      0x01f);
CHECK_OFFSET(C4ActionDef, Procedure,          0x040);
CHECK_OFFSET(C4ActionDef, Directions,         0x044);
CHECK_OFFSET(C4ActionDef, Length,             0x048);
CHECK_OFFSET(C4ActionDef, Delay,              0x04c);
CHECK_OFFSET(C4ActionDef, NextActionName,     0x050);
CHECK_OFFSET(C4ActionDef, NextAction,         0x070);
CHECK_OFFSET(C4ActionDef, InLiquidAction,     0x074);
CHECK_OFFSET(C4ActionDef, FacetBase,          0x094);
CHECK_OFFSET(C4ActionDef, Facet,              0x098);
CHECK_OFFSET(C4ActionDef, FacetTopFace,       0x0b0);
CHECK_OFFSET(C4ActionDef, StartCall,          0x0b4);
CHECK_OFFSET(C4ActionDef, NoOtherAction,      0x0d4);
CHECK_OFFSET(C4ActionDef, Disabled,           0x0d8);
CHECK_OFFSET(C4ActionDef, DigFree,            0x0dc);
CHECK_OFFSET(C4ActionDef, FacetTargetStretch, 0x0e0);
CHECK_OFFSET(C4ActionDef, Sound,              0x0e4);
CHECK_OFFSET(C4ActionDef, EnergyUsage,        0x104);
CHECK_OFFSET(C4ActionDef, fbuf,               0x108);
CHECK_SIZE(C4ActionDef, 0x16c);

// Port: the ActMap.c4b part of C4Def::Load (0x40def0) on a memory buffer.
// Returns a new[] array (or NULL) and its length in rActNum.
C4ActionDef *LoadActMapFromBuffer(const BYTE *bpBuf, size_t iSize, int &rActNum);

class C4DefCore
  {
	public:
		C4DefCore();
  public:
		int32_t Ver1,Ver2; // Core version, 1.6
    C4ID id;
    char Name[C4D_MaxName+1];
		char Unknown0x2b[33]; // 4.07?: zero in all data; not seen read yet
		C4PhysicalInfo Physical;
    C4Shape Shape;
    C4Rect Entrance;
    C4Rect Collection;
    C4Rect PictureRect;
    C4TargetRect SolidMask;
    C4TargetRect TopFace;
    C4IDList Component;
    C4ID BurnTurnTo;
    C4ID BuildTurnTo;
    int32_t GrowthType;
    int32_t Basement;
    int32_t CanBeBase;
    int32_t CrewMember;
    int32_t Mass;
    int32_t Value;
    int32_t Exclusive;
    int32_t Category;
    int32_t Growth;
    int32_t Rebuyable;
    int32_t ContactIncinerate; // 0 off 1 high - 5 low
    int32_t BlastIncinerate; // 0 off 1 - x if > damage
    int32_t Constructable;
    int32_t Pushable; // 0 not 1 push 2 grab only
    int32_t Carryable;
    int32_t Rotateable;
    int32_t Chopable;
    int32_t Float;
    int32_t ColorByOwner;
    int32_t NoHorizontalMove;
    int32_t BorderBound;
    int32_t LiftTop;
    int32_t CollectionLimit; // 4.07: a flag (one item)
    int32_t GrabPutGet;
    int32_t ContainBlast;
    int32_t UprightAttach;
    int32_t ContactFunctionCalls;
    int32_t MaxUserSelect; // 4.07?: the engine never reads it; values (Clonk 5, objects 20) fit Planet's MaxUserSelect
    char TimerCall[C4D_MaxIDLen]; // 4.07: called every 35 frames (no Timer field)
		char ColorByMaterial[C4M_MaxName+1];
		int32_t Line;
		int32_t LineConnect;
		int32_t NoBurnDecay;
		int32_t IncompleteActivity;
		int32_t Placement;
		int32_t Prey;
		int32_t Edible; // 4.07?: the engine never reads it; set only for Bush (BUSH), where Planet's order has Edible
		int32_t rC4XVer1,rC4XVer2,rC4XVer3;
		int32_t Unknown0x60c; // 4.07?: zero in all data; the engine never reads it (Planet's order has BuildAtOnce here)
		int32_t AttractLightning;
		int32_t fbuf[88]; // Reserve; zero in all data
	public:
		void Default();
		BOOL Load(C4Group &hGroup);
		// Port: loads the core from a memory copy of C4DefCore.c4b (C4Def::Load's checks)
		BOOL LoadFromBuffer(const BYTE *bpBuf, size_t iSize);
		BOOL Valid();
  };

CHECK_OFFSET(C4DefCore, Ver1,                 0x000);
CHECK_OFFSET(C4DefCore, Ver2,                 0x004);
CHECK_OFFSET(C4DefCore, id,                   0x008);
CHECK_OFFSET(C4DefCore, Name,                 0x00c);
CHECK_OFFSET(C4DefCore, Unknown0x2b,          0x02b);
CHECK_OFFSET(C4DefCore, Physical,             0x04c);
CHECK_OFFSET(C4DefCore, Shape,                0x0f8);
CHECK_OFFSET(C4DefCore, Entrance,             0x3ec);
CHECK_OFFSET(C4DefCore, Collection,           0x3fc);
CHECK_OFFSET(C4DefCore, PictureRect,          0x40c);
CHECK_OFFSET(C4DefCore, SolidMask,            0x41c);
CHECK_OFFSET(C4DefCore, TopFace,              0x434);
CHECK_OFFSET(C4DefCore, Component,            0x44c);
CHECK_OFFSET(C4DefCore, BurnTurnTo,           0x53c);
CHECK_OFFSET(C4DefCore, BuildTurnTo,          0x540);
CHECK_OFFSET(C4DefCore, GrowthType,           0x544);
CHECK_OFFSET(C4DefCore, Basement,             0x548);
CHECK_OFFSET(C4DefCore, CanBeBase,            0x54c);
CHECK_OFFSET(C4DefCore, CrewMember,           0x550);
CHECK_OFFSET(C4DefCore, Mass,                 0x554);
CHECK_OFFSET(C4DefCore, Value,                0x558);
CHECK_OFFSET(C4DefCore, Exclusive,            0x55c);
CHECK_OFFSET(C4DefCore, Category,             0x560);
CHECK_OFFSET(C4DefCore, Growth,               0x564);
CHECK_OFFSET(C4DefCore, Rebuyable,            0x568);
CHECK_OFFSET(C4DefCore, ContactIncinerate,    0x56c);
CHECK_OFFSET(C4DefCore, BlastIncinerate,      0x570);
CHECK_OFFSET(C4DefCore, Constructable,        0x574);
CHECK_OFFSET(C4DefCore, Pushable,             0x578);
CHECK_OFFSET(C4DefCore, Carryable,            0x57c);
CHECK_OFFSET(C4DefCore, Rotateable,           0x580);
CHECK_OFFSET(C4DefCore, Chopable,             0x584);
CHECK_OFFSET(C4DefCore, Float,                0x588);
CHECK_OFFSET(C4DefCore, ColorByOwner,         0x58c);
CHECK_OFFSET(C4DefCore, NoHorizontalMove,     0x590);
CHECK_OFFSET(C4DefCore, BorderBound,          0x594);
CHECK_OFFSET(C4DefCore, LiftTop,              0x598);
CHECK_OFFSET(C4DefCore, CollectionLimit,      0x59c);
CHECK_OFFSET(C4DefCore, GrabPutGet,           0x5a0);
CHECK_OFFSET(C4DefCore, ContainBlast,         0x5a4);
CHECK_OFFSET(C4DefCore, UprightAttach,        0x5a8);
CHECK_OFFSET(C4DefCore, ContactFunctionCalls, 0x5ac);
CHECK_OFFSET(C4DefCore, MaxUserSelect,        0x5b0);
CHECK_OFFSET(C4DefCore, TimerCall,            0x5b4);
CHECK_OFFSET(C4DefCore, ColorByMaterial,      0x5d2);
CHECK_OFFSET(C4DefCore, Line,                 0x5e4);
CHECK_OFFSET(C4DefCore, LineConnect,          0x5e8);
CHECK_OFFSET(C4DefCore, NoBurnDecay,          0x5ec);
CHECK_OFFSET(C4DefCore, IncompleteActivity,   0x5f0);
CHECK_OFFSET(C4DefCore, Placement,            0x5f4);
CHECK_OFFSET(C4DefCore, Prey,                 0x5f8);
CHECK_OFFSET(C4DefCore, Edible,               0x5fc);
CHECK_OFFSET(C4DefCore, rC4XVer1,             0x600);
CHECK_OFFSET(C4DefCore, rC4XVer2,             0x604);
CHECK_OFFSET(C4DefCore, rC4XVer3,             0x608);
CHECK_OFFSET(C4DefCore, Unknown0x60c,         0x60c);
CHECK_OFFSET(C4DefCore, AttractLightning,     0x610);
CHECK_OFFSET(C4DefCore, fbuf,                 0x614);
CHECK_SIZE(C4DefCore, 0x774);

// Default Action Procedures (4.07: the 17 names in ProcedureName, 0x445cd8)

#define DFA_NONE    -1
#define DFA_WALK     0
#define DFA_FLIGHT   1
#define DFA_KNEEL    2
#define DFA_SCALE    3
#define DFA_HANGLE   4
#define DFA_DIG      5
#define DFA_SWIM     6
#define DFA_THROW    7
#define DFA_BRIDGE   8
#define DFA_BUILD    9
#define DFA_PUSH    10
#define DFA_CHOP    11
#define DFA_LIFT    12
#define DFA_FLOAT   13
#define DFA_ATTACH  14
#define DFA_FIGHT   15
#define DFA_CONNECT 16

const int C4D_MaxDFA = 17;

extern const char *ProcedureName[C4D_MaxDFA];

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
