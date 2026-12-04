/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Object definition */

/* 4.07: C4DefCore.c4b (0x774 bytes, core version 1.6) and ActMap.c4b (an
   array of C4ActionDef, 0x16c bytes each) in every *.c4d are binary struct
   dumps. Planet's DefCore.txt and ActMap.txt came later; their field names
   are used here where the 4.07 meaning matches.

   C4Def (sizeof 0x814) adds the graphics, script and action map; C4DefList
   is a single linked list (Game.Defs at 0x44d580). */

#pragma once

#include <C4Prototypes.h>
#include <C4Id.h>
#include <C4IDList.h>
#include <C4InfoCore.h>
#include <C4Facet.h>
#include <C4Shape.h>

class C4Group;

// C4DefCore embeds C4Rect/C4Shape (members in base and derived class), so it
// is not "standard layout"; offsetof still gives the plain layout.
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif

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

// Grab (C4DefCore::GrabPutGet), border (BorderBound), line types (Line)
// and line connections (LineConnect): Planet's values, which the 4.07
// code and data use.
const DWORD C4D_Grab_Put = 1,
            C4D_Grab_Get = 2,

            C4D_Border_Sides  = 1,
            C4D_Border_Top    = 2,
            C4D_Border_Bottom = 4,

            C4D_Line_Power  = 1,
            C4D_Line_Source = 2,
            C4D_Line_Drain  = 3,

            C4D_Power_Input     =  1,
            C4D_Power_Output    =  2,
            C4D_Liquid_Input    =  4,
            C4D_Liquid_Output   =  8,
            C4D_Power_Generator = 16,
            C4D_Power_Consumer  = 32,
            C4D_Liquid_Pump     = 64;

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
		void ResolveProcedure(); // 4.07: 0x40dd40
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
		C4DefCore(); // 4.07: 0x40dd80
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
		void Default(); // 4.07: 0x40dda0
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

//------------------------------- Runtime definition ---------------------------------------

// Load flags (C4Def::Load). 4.07 tests 1, 2, 4, 8, 0x10, 0x20 and 0x40 with
// Planet's meanings; 0x40 only sets C4Def::LoadFlag40.
const DWORD C4D_Load_None      =  0,
            C4D_Load_Picture   =  1,
            C4D_Load_Bitmap    =  2,
            C4D_Load_Script    =  4,
            C4D_Load_Desc      =  8,
            C4D_Load_ActMap    = 16,
            C4D_Load_Image     = 32,
            C4D_Load_Flag40    = 64; // 4.07?: Planet's C4D_Load_Sounds; the frontend uses it for temporary defs (C4DefList::RemoveTemporary)

// 4.07: sizeof 0x814 (operator new in C4DefList::Load)
class C4Def: public C4DefCore
  {
  friend class C4DefList;
  public:
    C4Def(); // 4.07: 0x40ddf0
  public:
    HBITMAP Picture;               // +0x774 (ReadDDBSection of the PictureRect, flag Picture)
    HBITMAP Image;                 // +0x778 (32x32 image, flag Image)
    SURFACE Bitmap[C4MaxColor];    // +0x77c Graphics.bmp; [1..3] are duplicates color-shifted for each player color
    C4Facet MainFace[C4MaxColor];  // +0x78c (stride 0x14): whole Bitmap[n], Shape.Wdt x Shape.Hgt
    char *Script;                  // +0x7dc C4Script.c text (the 4.07 script is plain text; no C4ScriptHost)
    char *Desc;                    // +0x7e0 Desc%s.txt
    int ActNum;                    // +0x7e4
    C4ActionDef *ActMap;           // +0x7e8 (stride 0x16c)
    char Maker[C4MaxName+1];       // +0x7ec (the group's maker)
  protected:
    C4Def *Next;                   // +0x80c
  public:
    BOOL LoadFlag40;               // +0x810 4.07?: set if dwLoadWhat & 0x40; the engine never reads it, the frontend's RemoveTemporary (Clonk4.exe 0x420db0) does
  public:
    void Clear(); // 4.07: 0x40de60
    // 4.07: opens szName as a child of hGroup. The parameter order is read
    // from the stack use (Ghidra lost the parameters). 4.07?
    BOOL Load(C4Group &hGroup, const char *szName, DWORD dwLoadWhat, const char *szLanguage); // 4.07: 0x40def0
    BOOL ColorizeByMaterial(C4MaterialMap &rMats, BYTE bGBM); // 4.07: 0x40e460
  };

// 4.07: sizeof 4 (Game.Defs, Game+0xbe0)
class C4DefList
  {
  public:
    C4DefList(); // 4.07: 0x40e4d0
  protected:
    C4Def *FirstDef; // +0x0
  public:
    // 4.07: both take the load flags and the language (C4Def::Load); C4Game::InitDefs
    // passes C4D_Load_Bitmap|Script|Desc|ActMap (0x1e) and Config.Language.
    int Load(C4Group &hGroup, DWORD dwLoadWhat, const char *szLanguage); // 4.07: 0x40e4f0 (every *.c4d in the group)
    int Load(const char *szFilename, DWORD dwLoadWhat, const char *szLanguage); // 4.07: 0x40e600 (opens the group, then Load(hGroup))
    void Add(C4Def *pDef); // 4.07: 0x40e6c0 (replaces a def of the same id)
    BOOL Remove(C4ID id); // 4.07: 0x40e6f0
    void Clear(); // 4.07: 0x40e760
    C4Def *ID2Def(C4ID id); // 4.07: 0x40e7a0
    C4Def *GetDef(int iIndex, DWORD dwCategory); // 4.07: 0x40e7d0
    // 4.07 Clonk4.exe: 0x420d40 (frontend only; defined in src/frontend/FrontendEngine.cpp): list index of id, -1 if none
    int GetIndex(C4ID id);
    // 4.07 Clonk4.exe: 0x420db0 (frontend only; defined in src/frontend/FrontendEngine.cpp): deletes every def with LoadFlag40 set
    // (the frontend's "temporary" defs of the round being edited); returns the count
    int RemoveTemporary();
    int CheckEngineVersion(int ver1, int ver2, int ver3); // 4.07: 0x40e810 (removes newer defs, returns the count)
    int ColorizeByMaterial(C4MaterialMap &rMats, BYTE bGBM); // 4.07: 0x40e8b0
  };

#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
