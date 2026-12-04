/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Player data at runtime */

/* 4.07: Game.Players[C4MaxPlayer] (Game+0xbec, 0x44d58c, stride 0x858) is a
   fixed array; there is no linked C4PlayerList. A player is active when
   Status is set (ValidPlr). The runtime fields start right after the
   C4PlayerInfoCore at +0x3e4 (0x44d970 for Players[0]).

   Many 4.07 player functions are cdecl on the player number instead of
   __thiscall (the control and cursor code). They are static members here
   and take iPlr; the others are ordinary members. */

#pragma once

#include <C4InfoCore.h>
#include <C4IDList.h>
#include <C4ObjectList.h>

// Player view modes (ViewMode)
const int C4PVM_Cursor = 0,
          C4PVM_Target = 2; // 4.07: ignored unless Config.TrackProjectiles

// 4.07: sizeof 0x858 (ZeroMem in the constructor)
class C4Player: public C4PlayerInfoCore
  {
  public:
    C4Player();  // 4.07: 0x426d30
    ~C4Player(); // 4.07: 0x426dc0 (deletes CrewInfoList, clears Crew)
  public:
    // C4PlayerInfoCore: +0x000..+0x3e3
    BYTE Status;            // +0x3e4 active (ValidPlr)
    int32_t Number;         // +0x3e8
    BOOL Eliminated;        // +0x3ec
    BOOL Surrendered;       // +0x3f0
    BOOL Winning;           // +0x3f4 4.07 only: ValueGain reached the scenario's goal
    int32_t Color;          // +0x3f8 0..3
    int32_t Control;        // +0x3fc 0..3 keyboard sets, 4..7 gamepads
    int32_t Position;       // +0x400 start position
    // View
    int32_t ViewMode;       // +0x404 C4PVM_*
    int32_t ViewX,ViewY;    // +0x408, +0x40c
    C4Object *ViewTarget;   // +0x410
    // Value
    int32_t Wealth;         // +0x414 0..10000
    int32_t Value;          // +0x418
    int32_t InitialValue;   // +0x41c
    int32_t ValueGain;      // +0x420
    int32_t ObjectsOwned;   // +0x424
    C4Object *Captain;      // +0x428
    BOOL Hostility[C4MaxPlayer]; // +0x42c (Hostile reads both directions)
    C4Object *FirstBase;    // +0x43c 4.07 only: the first CanBeBase structure of PlaceReadyBase
    // Home base
    C4IDList HomeBaseMaterial;   // +0x440
    C4IDList HomeBaseProduction; // +0x530
    int32_t ProductionDelay;     // +0x620
    int32_t ProductionUnit;      // +0x624
    // Crew
    C4ObjectInfo *CrewInfoList;  // +0x628 chain linked by C4ObjectInfo::Next (Planet: C4ObjectInfoList)
    C4ObjectList Crew;           // +0x62c
    int32_t CrewCnt;             // +0x638
    // Knowledge
    C4IDList Knowledge;          // +0x63c construction plans (menu 1)
    C4IDList Magic;              // +0x72c spells (menu 11)
    // Control
    C4Object *Cursor;            // +0x81c
    int32_t SelectCount;         // +0x820
    int32_t SelectFlash;         // +0x824
    int32_t CursorFlash;         // +0x828
    BYTE LastCom;                // +0x82c
    int32_t LastComDelay;        // +0x830
    int32_t LastComDownDouble;   // +0x834
    BYTE CursorSelection;        // +0x838
    BYTE CursorToggled;          // +0x839
    BOOL ShowStartup;            // +0x83c
    DWORD ShowControl;           // +0x840 (FnSetPlrShowControl)
    int32_t ShowControlPos;      // +0x844
    int32_t FlashCom;            // +0x848 control index of the last InCom (-1 none)
    int32_t FlashComDelay;       // +0x84c 4.07?: frames FlashCom stays set (10)
    BYTE UpdateDisplay;          // +0x850 4.07?: makes Execute redraw the player's status (DrawPlayerMenu)
    BOOL NoSave;                 // +0x854 4.07?: Save does nothing when set; nothing sets it
  public:
    BOOL Init(int iNumber, const char *szFilename); // 4.07: 0x427470 (opens the player file, loads core and crew infos)
    BOOL Save(const char *szFilename); // 4.07: 0x427610 (ret 4: one parameter; Name+".c4p" when NULL or empty)
    BOOL ScenarioInit(); // 4.07: 0x427e70
    BOOL FinalInit();    // 4.07: 0x4282c0
    void Execute();      // 4.07: 0x427170
    void ExecuteControl(); // 4.07: 0x40dc40
    void ClearPointers(C4Object *pObj); // 4.07: 0x427050
    void UpdateValue();  // 4.07: 0x4270e0
    void Evaluate();     // 4.07: 0x4284a0
    void Surrender();    // 4.07: 0x4285e0
    BOOL Sell2Home(C4Object *pObj); // 4.07: 0x428300
    BOOL DoWealth(int change);      // 4.07: 0x428400
    void SetViewMode(int iMode, C4Object *pTarget=NULL); // 4.07: 0x428470
    BOOL SetHostility(int iOpponent); // 4.07: 0x428610 (toggles)
    C4Object *GetHiRankActiveCrew();  // 4.07: 0x428670
  protected:
    void PlaceReadyCrew(int tx1, int tx2, int ty); // 4.07: 0x4277a0
    void PlaceReadyBase(int &tx, int &ty);         // 4.07: 0x427930
    void PlaceReadyVehic(int tx1, int tx2, int ty); // 4.07: 0x427af0
    void PlaceReadyMaterial(int tx1, int tx2, int ty); // 4.07: 0x427c60
  public:
    // The crew info chain (Planet's C4ObjectInfoList, __thiscall on the player in 4.07; in C4ObjectInfoList.cpp)
    C4ObjectInfo *CrewInfoGetIdle(C4ID c_id); // 4.07: 0x426e30 (TSV: C4ObjectInfoList::GetIdle; c_id 0 = any; recruits the info)
    C4ObjectInfo *CrewInfoAdd(C4ObjectInfoCore *pCore); // 4.07: 0x426ec0 (TSV: C4ObjectInfoList::Add; copies the core into a new info)
    C4ObjectInfo *CrewInfoNew(C4ID c_id); // 4.07: 0x426f70 (TSV: C4ObjectInfoList::New; name from Names.txt)
  public:
    // 4.07: cdecl on the player number (Planet: members)
    static void AdjustCursorCommand(int iPlr);  // 4.07: 0x40c300
    static void CursorRight(int iPlr);          // 4.07: 0x40c3d0
    static void CursorLeft(int iPlr);           // 4.07: 0x40c460
    static void UnselectCrew(int iPlr);         // 4.07: 0x40c4f0
    static void SelectSingleByCursor(int iPlr); // 4.07: 0x40c530
    static void CursorToggle(int iPlr);         // 4.07: 0x40c590
    static void SelectAllCrew(int iPlr);        // 4.07: 0x40c620
    static void UpdateSelectionToggleStatus(int iPlr); // 4.07: 0x40d760
    static void DirectCom(int iPlr, BYTE byCom); // 4.07: 0x40da20
    static void InCom(int iPlr, BYTE byCom, int iData); // 4.07: 0x40db30 (iData: control index, kept in FlashCom; recorded as "PlayerInCom(%d,%d);")
    // C4Player::ObjectCom (0x40d7c0) and ObjectCommand (0x40d850) are PlayerObjectCom/PlayerObjectCommand in C4ObjectCom.h.
  };
