/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Main class to run the game */

/* 4.07: one global C4Game Game (0x44c9a0, sizeof 0x36e10, built by the
   static initializer Game_static_init). It holds the config, definitions,
   materials, the four players, the object list, weather, the landscape's
   material scan, texture map, ranks, mass movers, effect particles, the
   scenario core and its groups, and the record/replay state. The frame
   counters (iTick*), the game time and the object statistics are globals
   in C4Game.cpp, not members as in Planet. Several C4Game functions are
   cdecl (they touch only globals); they are static members here.

   Frame (C4Game::Execute 0x410400, called by ExecuteApplication when the
   critical timer set GameGo): Ticks, RecordCommand(NULL), FrameCounter++,
   LockQBA, ExecObjects (+CrossCheckObjects, ObjectRemovalCheck), PXS,
   MassMover, Effects, Weather, Landscape scan, Players, UnLockQBA,
   GraphicsSystem::Execute (draws), ResetObjectRedraw, game pads, sound,
   music, GameOverCheck every 255 frames, ExecRecordScript. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>
#include <Fixed.h>
#include <C4Group.h>
#include <C4Config.h>
#include <C4Def.h>
#include <C4Material.h>
#include <C4Texture.h>
#include <C4Player.h>
#include <C4ObjectList.h>
#include <C4Weather.h>
#include <C4Landscape.h>
#include <C4RankSystem.h>
#include <C4MassMover.h>
#include <C4Effect.h>
#include <C4Scenario.h>
#include <C4GamePadCon.h>
#include <C4Thread.h> // C4Value


// 4.07: sizeof 0x36e10
class C4Game
  {
  public:
    C4Game(); // 4.07: 0x40f410
    ~C4Game(); // 4.07: 0x40f5c0
  public:
    C4Config Config;                          // +0x00000 (Config.Load is called with &Game)
    C4DefList Defs;                           // +0x00be0 (0x44d580)
    C4MaterialMap Material;                   // +0x00be4 (0x44d584)
    C4Player Players[C4MaxPlayer];            // +0x00bec (0x44d58c, stride 0x858)
    C4ObjectList Objects;                     // +0x02d4c (0x44f6ec)
    C4Weather Weather;                        // +0x02d58 (0x44f6f8)
    C4Landscape Landscape;                    // +0x04060 (0x450a00; the material scan part only)
    C4TextureMap TextureMap;                  // +0x04114 (0x450ab4)
    C4RankSystem Rank;                        // +0x0411c (0x450abc)
    C4MassMoverSet MassMover;                 // +0x04240 (0x450be0)
    C4EffectList Effects;                     // +0x21708 (0x46e0a8; ctor 0x40e8f0, TSV: C4PXSSystem::C4PXSSystem)
    char *Script;                             // +0x2d28c (0x479c2c) scenario script text; also the record script buffer
    int ScriptCounter;                        // +0x2d290 "Script%i" calls by ExecRecordScript
    BOOL ScriptTimer;                         // +0x2d294 4.07?: enables the "Script%i" calls; not seen set
    char ScenarioFilename[_MAX_PATH+1];       // +0x2d298
    char PlayerFilenames[C4MaxPlayer][_MAX_PATH+1]; // +0x2d499
    C4Scenario C4S;                           // +0x2dca0 (0x47a640)
    C4Group ScenarioFile;                     // +0x311a0 (0x47db40)
    char ScenarioTitle[_MAX_PATH+1];          // +0x32ed8 (0x47f878; "Unknown", then Title.txt)
    BOOL Record;                              // +0x330dc (0x47fa7c)
    BOOL Replay;                              // +0x330e0
    C4Group RecordFile;                       // +0x330e4
    char RecordFilename[_MAX_PATH+1];         // +0x34e1c
    int RecordScriptSize;                     // +0x35020 (100000: size of the Script buffer while recording)
    int RecordFrame;                          // +0x35024 frame of the open "Frame%u:" label, -1 none
    C4Group GraphicsFile;                     // +0x35028 (0x4819c8; Graphics.c4g, used by C4GraphicsResource::Init and C4Sky::Init)
    C4GamePadControl GamePadCon[C4MaxGamePad];// +0x36d60 (40 bytes each)
    int FrameCounter;                         // +0x36e00 (0x4837a0)
    int StartupPlayerCount;                   // +0x36e04 (0x4837a4)
    BOOL GameOver;                            // +0x36e08
    int AverageValueGain;                     // +0x36e0c average of the players' ValueGain (Clear, for C4Player::Evaluate)
  public:
    // Init and exit
    BOOL Init(const char *szCmdLine); // 4.07: 0x40fb40 (scenario, players, /RECORD:, /REPLAY)
    void Clear(); // 4.07: 0x410070 (evaluates and saves the players if the game is over)
    BOOL InitDefs(); // 4.07: 0x40f6c0
    BOOL OpenScenario(const char *szFilename); // 4.07: 0x40f7d0
    void CloseScenario(); // 4.07: 0x40fb30
    BOOL InitMaterialTexture(); // 4.07: 0x4104e0
    BOOL EnumerateMaterials(); // 4.07: 0x4126c0 (MVehic... globals, GamePalette material colors)
    void InitInEarth(); // 4.07: 0x426ab0
    void InitVegetation(); // 4.07: 0x426b40
    void InitAnimals(); // 4.07: 0x426be0 (FreeLife and EarthNest)
    int ListExpandValids(C4IDList &rlist, C4ID *idlist, int maxidlist); // 4.07: 0x4263b0
    // Execution
    BOOL Execute(); // 4.07: 0x410400 (returns GameOver)
    BOOL GameOverCheck(); // 4.07: 0x410190
    void ExecObjects(); // 4.07: 0x411530
    void CrossCheckObjects(); // 4.07: 0x410c70 (collection and fire spread; every 5/35 frames)
    void ObjectRemovalCheck(); // 4.07: 0x4114e0
    void ResetObjectRedraw(); // 4.07: 0x411660
    static void Ticks(); // 4.07: 0x40f2f0
    static BOOL DefaultTicks(); // 4.07: 0x40f280
    static void Sec1Timer(); // 4.07: 0x40f260 (from the 1-second WM_TIMER)
    static void SetGameGo(); // 4.07: 0x40f270 (from the critical timer)
    static void KeyDown(WORD wKey); // 4.07: 0x40dcf0 (Config.Keyboard -> C4Player::InCom of the local player of that key set)
    // Drawing
    void Draw(); // 4.07: 0x411690 (weather, effects, objects; into the current viewport)
    void DrawObjects(); // 4.07: 0x41b790 (back to front, then top faces)
    static void DrawCursors(); // 4.07: 0x41b7e0
    // Objects
    C4Object *NewObject(C4Def *ndef, int owner, C4ObjectInfo *info,
                        int x, int y, int r, FIXED xdir, FIXED ydir, FIXED rdir,
                        int iCon); // 4.07: 0x410720
    C4Object *CreateObject(C4ID type, int owner, int x, int y, int r,
                           FIXED xdir, FIXED ydir, FIXED rdir); // 4.07: 0x410870
    C4Object *CreateInfoObject(C4ObjectInfo *cinf, int owner, int tx, int ty); // 4.07: 0x4108c0
    C4Object *CreateObjectConstruction(C4ID type, int owner, int ctx, int bty,
                                       int con, BOOL terrain); // 4.07: 0x410920
    void DeleteObjects(); // 4.07: 0x410830
    void BlastObjects(int tx, int ty, int level, C4Object *inobj); // 4.07: 0x410a30
    void ShakeObjects(int tx, int ty, int range); // 4.07: 0x410bd0
    C4Object *AtObject(int ctx, int cty, DWORD &ocf, C4Object *exclude); // 4.07: 0x4111e0
    C4Object *OverlapObject(int tx, int ty, int wdt, int hgt, int category); // 4.07: 0x411260
    C4Object *FindObject(C4ID id, int iX, int iY, int iWdt, int iHgt, DWORD ocf,
                         const char *szAction, C4Object *pActionTarget,
                         C4Object *pExclude); // 4.07: 0x411330 (iWdt=iHgt=-1: closest to iX,iY)
    void ClearPointers(C4Object *pObj); // 4.07: 0x4106f0
    void ClearObjectPtrs(C4Object *pObj); // 4.07: 0x410680
    void ClearPlayerPtrs(C4Object *pObj); // 4.07: 0x4106b0
    // Record and replay
    BOOL InitRecord(); // 4.07: 0x4116c0
    BOOL CloseRecord(); // 4.07: 0x411780
    BOOL RecordCommand(const char *szCommand); // 4.07: 0x411900 (NULL closes the frame's label)
    BOOL InitReplay(); // 4.07: 0x411a80
    int ExecRecordScript(); // 4.07: 0x411ba0 (4.07?: returns ScriptCall's result)
    // Scenario script: runs label "szFunction:" of Script with up to five
    // parameters, like C4Object::Call (0x42bae0) with no object; 0 if there
    // is no script or no such label. Counts the call in ScriptCallCount.
    // 4.07: 0x42bc00 (TSV: C4ScriptHost::Call; __thiscall with this=&Game)
    C4Value ScriptCall(const char *szFunction, C4Value par0=0, C4Value par1=0, C4Value par2=0, C4Value par3=0, C4Value par4=0);
  };

extern C4Game Game; // 4.07: 0x44c9a0

// Compiler-generated static construction of Game.
void Game_static_init(); // 4.07: 0x40f3e0
void Game_static_atexit(); // 4.07: 0x40f3f0 (registers the destructor 0x40f400)

// Frame counters and statistics (C4Game.cpp globals; Planet has them as
// C4Game members). Each iTickN counts 0..N-1; game code tests !iTickN.
extern int iTick10;               // 4.07: 0x44b7b0
extern int iTick35;               // 4.07: 0x44b7b4
extern int iTick255;              // 4.07: 0x44b7b8
extern int iTick500;              // 4.07: 0x44b7bc
extern BYTE fSec1Timer;           // 4.07: 0x44b7c0 (set by Sec1Timer, taken by Ticks)
extern int iTick2;                // 4.07: 0x44b7c4
extern int iTick3;                // 4.07: 0x44b7c8
extern int iTick5;                // 4.07: 0x44b7cc
extern int ContainedObjectCount;  // 4.07: 0x44bfa0 (ExecObjects)
extern int iTick1000;             // 4.07: 0x44bfa4
extern BYTE fSec1;                // 4.07: 0x44bfa8 (a second passed this frame)
extern int BitmapObjectCount;     // 4.07: 0x44bfac (objects with their own bitmap, C4Object+0x50c)
extern int SolidMaskObjectCount;  // 4.07: 0x44bfb0 (objects with a solid mask, C4Object+0x510)
extern int ObjectCount;           // 4.07: 0x44c788 (active objects)
extern BYTE LowFrameRate;         // 4.07: 0x44c78c (FPS <= Config threshold; C4GraphicsSystem::ExecuteSecond; less smoke)
extern BYTE GameGo;               // 4.07: 0x44c790 (SetGameGo; Execute runs a frame only if set)
extern char OSTR[500];            // 4.07: 0x44c798 (shared sprintf buffer)
// 0x44c794 is C4PXSSystem::Count (C4PXS.h), 0x44c98c SolidMaskPutCount (C4Object.h).
extern int GameTime;              // 4.07: 0x44c990 (seconds; Planet: Game.Time)

// Object casting (Planet: C4Game members; cdecl globals in 4.07)
void CastObjects(C4ID id, int num, int level, int tx, int ty); // 4.07: 0x4132c0
void BlastCastObjects(C4ID id, int num, int tx, int ty); // 4.07: 0x413380

// Placement (Planet: C4Game members; cdecl globals in 4.07)
BOOL PlaceInEarth(C4ID id); // 4.07: 0x426430
BOOL PlaceVegetation(C4ID id, int iX, int iY, int iWdt, int iHgt, int iGrowth); // 4.07: 0x426500 (iGrowth<0: random)
BOOL PlaceAnimal(C4ID idAnimal); // 4.07: 0x426870
