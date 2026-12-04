/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* The engine's global variables */

/* 4.07: the definitions of every global the engine headers declare
   extern, grouped by subsystem and in 1998 address order within each
   group. Game (0x44c9a0) holds Config, Defs, Material, Players, Objects,
   Weather, Landscape and the other per-round systems by value; everything
   outside 0x44c9a0..0x4837b0 is a global of its own. */

#include <C4Include.h>
#include <climits>

//========================= Standard library, DDrawX, DInputX, DSoundX, Log =========================
// ---- F1: Standard library and platform interface (DDrawX, DInputX, DSoundX, C4Log, StdResStr) ----

// StdDDraw.cpp
int ClipX1=INT_MIN;                       // 4.07: 0x4458cc
int ClipX2=INT_MAX;                       // 4.07: 0x4458d0
int ClipY1=INT_MIN;                       // 4.07: 0x4458d4
int ClipY2=INT_MAX;                       // 4.07: 0x4458d8
int TextLineHeight=-1;                    // 4.07: 0x4458dc
RECT TextClipRect;                        // 4.07: 0x44aca0
int ResX;                                 // 4.07: 0x44acb0
int ResY;                                 // 4.07: 0x44acb4
int SurfacesCreated;                      // 4.07: 0x44acb8
int SurfacesDestroyed;                    // 4.07: 0x44acbc
int SurfacesActive;                       // 4.07: 0x44acc0
int SurfaceMemory;                        // 4.07: 0x44acc4
LPDIRECTDRAW lpDirectDraw;                // 4.07: 0x44acc8
SURFACE lpDDSPrimary;                     // 4.07: 0x44accc
SURFACE lpDDSBack;                        // 4.07: 0x44acd0
LPDIRECTDRAWPALETTE lpPalette;            // 4.07: 0x44acd4
LPDIRECTDRAWCLIPPER lpClipper;            // 4.07: 0x44acd8
SURFACE lpPrimary;                        // 4.07: 0x44acdc
SURFACE lpBack;                           // 4.07: 0x44ace0
SURFACE lpTarget;                         // 4.07: 0x44ace4
HFONT hFont;                              // 4.07: 0x44ace8

// DInputX.cpp
int DIRangeX2;                            // 4.07: 0x44acec
int DIRangeX1;                            // 4.07: 0x44acf0
int DIRangeY2;                            // 4.07: 0x44acf4
int DIRangeY1;                            // 4.07: 0x44acf8
int MouseY;                               // 4.07: 0x44acfc
int MouseX;                               // 4.07: 0x44ad00
int MouseB2;                              // 4.07: 0x44ad04
int MouseB1;                              // 4.07: 0x44ad08
int MouseB0;                              // 4.07: 0x44ad0c
LONG MouseStatus;                         // 4.07: 0x44ad10
int g_dxFuzz;                             // 4.07: 0x44ad14
int g_dyFuzz;                             // 4.07: 0x44ad18
int g_iSensitivity;                       // 4.07: 0x44ad1c
LPDIRECTINPUT g_pdi;                      // 4.07: 0x44ad20
LPDIRECTINPUTDEVICE g_pMouse;             // 4.07: 0x44ad24
HANDLE g_hevtMouse;                       // 4.07: 0x44ad28

// DSoundX.cpp
LPDIRECTSOUND lpDS;                       // 4.07: 0x44ad2c

// C4Log.cpp
char *C4LogBuf=NULL;                      // 4.07: 0x44ad30
BOOL C4LogToStdOut=FALSE;                 // 4.07: 0x44ad34
time_t C4LogStartTime=0;                  // 4.07: 0x44ad38

// StdResStr.cpp
char ResourceString[ResStrMaxLen+1];      // 4.07: 0x44af48
HINSTANCE ResourceInstance;               // 4.07: 0x44b140

// StdDDraw.cpp (pattern, polygon, LockSurfaceGlobal)
int PatWdtMod;                            // 4.07: 0x44b350
int PatHgtMod;                            // 4.07: 0x44b35c
int PatWdt;                               // 4.07: 0x44b364
CPolyEdge PolyEdgeBuffer[DDrawMaxStaticPolyEdges]; // 4.07: 0x44b368
BYTE *Pattern=NULL;                       // 4.07: 0x44b598
BYTE *GLSBuffer=NULL;                     // 4.07: 0x44b59c

//========================= Landscape, material, PXS, effects, weather, sky =========================
// F2: landscape, materials, PXS, effects, weather, sky

// .rdata
// 4.07: 0x444070 {Phases, Delay, YDir, XJitter, Die, RandomMove, Wind}
const C4EffectType EffectType[C4EP_MaxType] =
  {
  { 20,   1,  0, 0, 0,                                        0, 0 }, // Blast
  { 50,   3, -1, 1, C4EP_DieInSolid,                          0, 1 }, // Smoke
  {  1, 200, -1, 1, C4EP_DieInSolid|C4EP_DieOutsideLiquid,    2, 0 }, // Bubble
  };

// .data (initialized)
int MVehic=MNone;   // 4.07: 0x445f94
int MTunnel=MNone;  // 4.07: 0x445f98
int MWater=MNone;   // 4.07: 0x445f9c
int MSnow=MNone;    // 4.07: 0x445fa0
int MEarth=MNone;   // 4.07: 0x445fa4
int MGranite=MNone; // 4.07: 0x445fa8
int MSand=MNone;    // 4.07: 0x445fac

// .bss
int C4PXSSystem::Count;                          // 4.07: 0x44c794
int C4Landscape::Height;                         // 4.07: 0x4837b0
int C4Landscape::DigMatCount[C4MaxMaterial];     // 4.07: 0x4837b8
int C4Landscape::Width;                          // 4.07: 0x48380c
int C4Sky::Height;                               // 4.07: 0x483810
int C4Landscape::BlastMatCount[C4MaxMaterial];   // 4.07: 0x483818
int C4Landscape::QBAPitch;                       // 4.07: 0x48386c
int C4Sky::Width;                                // 4.07: 0x483870
BYTE *C4Landscape::QBAPointer;                   // 4.07: 0x483874
BYTE C4Sky::FadePalette[256*3];                  // 4.07: 0x493eb8 (0x300 bytes up to fctStatus 0x4941b8)
SURFACE C4Landscape::Surface;                    // 4.07: 0x494304
SURFACE C4Sky::Surface;                          // 4.07: 0x494308
C4PXS C4PXSSystem::FirstChunk[PXSChunkSize];     // 4.07: 0x4968a8
C4PXS *C4PXSSystem::Chunk[PXSMaxChunk];          // 4.07: 0x49b6c8
BOOL C4PXSSystem::Initialized;                   // 4.07: 0x49b718

//========================= Objects, movement =========================
// F3: C4Object.h, C4ObjectList.h, C4Movement.h globals

int SolidMaskPutCount=0;                     // 4.07: 0x44c98c (also shown as a debug statistic; dedupe with F6 if it declares it)

// 4.07: the values the static initializers 0x41ea30..0x41eb90 store.
// Plain constants: FloatAccel was computed as GravAccel/2 at run time
// (0x1999, not ftofix(0.1)=0x199a), and the order of static
// initialization across files is not defined.
FIXED FRedirect=0x8000;                      // 4.07: 0x494360 (0.5)
FIXED FloatAccel=0x1999;                     // 4.07: 0x494364 (GravAccel/2)
FIXED SwimAccel=0x3333;                      // 4.07: 0x494368 (0.2)
FIXED WalkAccel=0x8000;                      // 4.07: 0x49436c (0.5)
FIXED HitSpeed4=0x80000;                     // 4.07: 0x494370 (8.0)
FIXED HitSpeed1=0x18000;                     // 4.07: 0x494374 (1.5)
FIXED HitSpeed2=0x20000;                     // 4.07: 0x494378 (2.0)
FIXED HitSpeed3=0x60000;                     // 4.07: 0x49437c (6.0)
FIXED GravAccel=0x3333;                      // 4.07: 0x494380 (0.2)
FIXED FFriction=0x4ccd;                      // 4.07: 0x494384 (0.3)
FIXED FloatFriction=0x51f;                   // 4.07: 0x494388 (0.02)
FIXED FixFullCircle=0x1680000;               // 4.07: 0x49438c (360)
FIXED FixHalfCircle=0xb40000;                // 4.07: 0x494390 (180)

C4ID ListIDBuffer[C4ObjectList_MaxListID];   // 4.07: 0x4960d8

//========================= Object commands, controls =========================
// F4: ObjectCom/Command globals

int C4DoubleClick = 10; // 4.07: 0x445c28

// 4.07: 0x445c30
BYTE Con2Com[C4MaxKey] =
  {
  COM_CursorLeft, COM_CursorToggle, COM_CursorRight,
  COM_Throw,      COM_Up,           COM_Dig,
  COM_Left,       COM_Down,         COM_Right,
  COM_PlayerMenu
  };

//========================= Config, players, script =========================
// F5 globals fragment (C4Config, C4GamePadCon, C4Script)

// Default keys (virtual key codes) of the four keyboard sets; 4.07: 0x445980
const WORD DefaultKeyboard[C4MaxKeyboardSet][C4MaxKey]=
  {
  {  81, 87, 69, 65, 83, 68, 89, 88, 67,226 }, // Q W E A S D Y X C <
  { 103,104,105,100,101,102, 97, 98, 99, 96 }, // Numpad 7 8 9 4 5 6 1 2 3 0
  {  73, 79, 80, 75, 76,192,188,190,189, 77 }, // I O P K L Oe , . - M
  {  45, 36, 33, 46, 38, 34, 37, 40, 39, 35 }  // Ins Home PgUp Del Up PgDn Left Down Right End
  };

// Default gamepad buttons per control (-1 none); 4.07: 0x4459d0
const int DefaultGamepad[C4MaxKey]= { 1, 2, 3, 7, -1, 8, -1, -1, -1, 10 };

// 4.07: 0x445f88
const BYTE GamePadCon2Com[C4MaxKey]= { 30, 32, 31, 5, 3, 6, 1, 4, 2, 60 };

C4ScriptFnDef C4ScriptFnMap[C4ScriptFnMapSize]= // 4.07: 0x4463e0
  {
  { "return", FnReturn },
  { "if", (C4ScriptFnPtr) Fn_if },
  { "goto", FnGoto },
  { "this", FnThis },
  { "Or", FnOr },
  { "Not", FnNot },
  { "And", FnAnd },
  { "BitAnd", FnBitAnd },
  { "Sum", FnSum },
  { "Sub", FnSub },
  { "Abs", FnAbs },
  { "Min", FnMin },
  { "Max", FnMax },
  { "Mul", FnMul },
  { "Div", FnDiv },
  { "LessThan", FnLessThan },
  { "GreaterThan", FnGreaterThan },
  { "BoundBy", FnBoundBy },
  { "Equal", FnEqual },
  { "SEqual", FnSEqual },
  { "Random", (C4ScriptFnPtr) FnRandom },
  { "Var", FnVar },
  { "Par", FnPar },
  { "AssignVar", FnAssignVar },
  { "Explode", FnExplode },
  { "DoCon", FnDoCon },
  { "DoEnergy", FnDoEnergy },
  { "DoMagicEnergy", FnDoMagicEnergy },
  { "EnergyCheck", FnEnergyCheck },
  { "CheckEnergyNeedChain", FnCheckEnergyNeedChain },
  { "GetEnergy", FnGetEnergy },
  { "Incinerate", FnIncinerate },
  { "OnFire", FnOnFire },
  { "Smoke", FnSmoke },
  { "Stuck", FnStuck },
  { "InLiquid", FnInLiquid },
  { "Bubble", FnBubble },
  { "GrabContents", FnGrabContents },
  { "Punch", FnPunch },
  { "Jump", FnJump },
  { "SetAction", (C4ScriptFnPtr) FnSetAction },
  { "ChangeDef", FnChangeDef },
  { "GetAction", FnGetAction },
  { "GetActTime", FnGetActTime },
  { "GetOwner", FnGetOwner },
  { "GetX", FnGetX },
  { "GetY", FnGetY },
  { "GetBase", FnGetBase },
  { "GetMenu", FnGetMenu },
  { "GetVertex", (C4ScriptFnPtr) FnGetVertex },
  { "GetController", FnGetController },
  { "GetPhase", FnGetPhase },
  { "SetPhase", (C4ScriptFnPtr) FnSetPhase },
  { "GetCategory", FnGetCategory },
  { "SetAlive", FnSetAlive },
  { "GetAlive", FnGetAlive },
  { "GetDamage", FnGetDamage },
  { "ObjectSetAction", FnObjectSetAction },
  { "ComponentAll", (C4ScriptFnPtr) FnComponentAll },
  { "SetComDir", FnSetComDir },
  { "GetComDir", FnGetComDir },
  { "SetDir", FnSetDir },
  { "GetDir", FnGetDir },
  { "SetEntrance", FnSetEntrance },
  { "SetCategory", FnSetCategory },
  { "Exit", (C4ScriptFnPtr) FnExit },
  { "Split2Components", FnSplit2Components },
  { "SetCommand", FnSetCommand },
  { "ActIdle", FnActIdle },
  { "SetRDir", FnSetRDir },
  { "GetRDir", FnGetRDir },
  { "SetXDir", (C4ScriptFnPtr) FnSetXDir },
  { "SetR", FnSetR },
  { "CreateObject", FnCreateObject },
  { "CreateContents", FnCreateContents },
  { "CreateConstruction", FnCreateConstruction },
  { "GetID", FnGetID },
  { "Contents", FnContents },
  { "Contained", FnContained },
  { "ContentsCount", FnContentsCount },
  { "FindContents", FnFindContents },
  { "FindOtherContents", FnFindOtherContents },
  { "Sound", FnSound },
  { "DeathAnnounce", (C4ScriptFnPtr) FnDeathAnnounce },
  { "FindObject", FnFindObject },
  { "ObjectCall", (C4ScriptFnPtr) FnObjectCall },
  { "AssignRemoval", FnAssignRemoval },
  { "GetActionTarget", FnGetActionTarget },
  { "Call", (C4ScriptFnPtr) FnCall },
  { "SetPlrView", (C4ScriptFnPtr) FnSetPlrView },
  { "GetPlrView", (C4ScriptFnPtr) FnGetPlrView },
  { "GetWealth", (C4ScriptFnPtr) FnGetWealth },
  { "SetPlrShowControl", (C4ScriptFnPtr) FnSetPlrShowControl },
  { "SetPlrShowControlPos", (C4ScriptFnPtr) FnSetPlrShowControlPos },
  { "GetWind", FnGetWind },
  { "SetWind", FnSetWind },
  { "GetTemperature", FnGetTemperature },
  { "LaunchLightning", FnLaunchLightning },
  { "LaunchVolcano", FnLaunchVolcano },
  { "LaunchEarthquake", FnLaunchEarthquake },
  { "ShakeFree", FnShakeFree },
  { "DigFree", FnDigFree },
  { "DigFreeRect", FnDigFreeRect },
  { "CastPXS", FnCastPXS },
  { "CastObjects", FnCastObjects },
  { "ActivateMenu", FnActivateMenu },
  { "Hostile", FnHostile },
  { "PlaceVegetation", FnPlaceVegetation },
  { "PlayerInCom", FnPlayerInCom },
  { "GameOver", FnGameOver },
  { "Message", FnMessage },
  { "ScriptGo", FnScriptGo },
  { "GetHiRank", (C4ScriptFnPtr) FnGetHiRank },
  { "GetCrew", (C4ScriptFnPtr) FnGetCrew },
  { "GetCursor", (C4ScriptFnPtr) FnGetCursor },
  { "GetSelectCount", (C4ScriptFnPtr) FnGetSelectCount },
  { "ForcePosition", FnForcePosition },
  { "ExtractLiquid", FnExtractLiquid },
  { "ExtractMaterialAmount", FnExtractMaterialAmount },
  { "GetMaterial", FnGetMaterial },
  { "GBackSolid", FnGBackSolid },
  { "Material", FnMaterial },
  { "InsertMaterial", FnInsertMaterial },
  { "ObjectInsertMaterial", FnObjectInsertMaterial },
  { "ObjectExtractLiquid", FnObjectExtractLiquid },
  { "FlameConsumeMaterial", FnFlameConsumeMaterial },
  { "LandscapeWidth", FnLandscapeWidth },
  { "LandscapeHeight", FnLandscapeHeight },
  { "C4D_All", FnC4D_All },
  { "C4D_StaticBack", FnC4D_StaticBack },
  { "C4D_Structure", FnC4D_Structure },
  { "C4D_Vehicle", FnC4D_Vehicle },
  { "C4D_Living", FnC4D_Living },
  { "C4D_Object", FnC4D_Object },
  { "COMD_None", (C4ScriptFnPtr) FnCOMD_None },
  { "COMD_Stop", (C4ScriptFnPtr) FnCOMD_None },
  { "COMD_Up", FnC4D_StaticBack },
  { "COMD_UpRight", FnC4D_Structure },
  { "COMD_Right", FnCOMD_Right },
  { "COMD_DownRight", FnC4D_Vehicle },
  { "COMD_Down", FnCOMD_Down },
  { "COMD_DownLeft", FnCOMD_DownLeft },
  { "COMD_Left", FnCOMD_Left },
  { "COMD_UpLeft", FnC4D_Living },
  { "DIR_Left", (C4ScriptFnPtr) FnCOMD_None },
  { "DIR_Right", FnC4D_StaticBack },
  { "OCF_Prey", FnOCF_Prey },
  { "OCF_Grab", FnC4D_Vehicle },
  { "OCF_Living", FnOCF_Living },
  };

char AtPathFilename[_MAX_PATH+1];   // 4.07: 0x44b5a8
char RegistrationCodeBuffer[11];    // 4.07: 0x49b720
char FnStringParBuffer[500+1];      // 4.07: 0x49b730
char ScriptMessageBuffer[504];      // 4.07: 0x49b928

//========================= Graphics system, viewports, messages, menus =========================
// F6: graphics system, viewports, graphics resource, game messages, menus

const int PanelHeight[4] = { 16,40,48,60 };     // 4.07: 0x4440a8
const int StatusHeight[4] = { 16,40,48,60 };    // 4.07: 0x4440b8
const int EffectPhasesPerRow[3] = { 8,10,1 };   // 4.07: 0x4440c8
BOOL SideWinderButtonNames = TRUE;              // 4.07: 0x446010
BOOL RedrawBackground = TRUE;                   // 4.07: 0x446050
C4UpdateList ScreenUpdate;                      // 4.07: 0x4838a8
char VKeyNameBuffer[24];                        // 4.07: 0x483878
char GamePadKeyNameBuffer[24];                  // 4.07: 0x483890
C4UpdateList LandscapeUpdate;                   // 4.07: 0x48b5b8
int OutputPitch;                                // 4.07: 0x4932c8
int ViewportBorder;                             // 4.07: 0x4932cc
int LastSecond;                                 // 4.07: 0x4932d0
BYTE BufferIndex;                               // 4.07: 0x4932d4
int ViewportCount;                              // 4.07: 0x4932d8
int VPWdt;                                      // 4.07: 0x4932dc
int VPHgt;                                      // 4.07: 0x4932e0
C4Viewport *Viewports;                          // 4.07: 0x4932e4
C4Viewport *CurrentViewport;                    // 4.07: 0x4932e8
int FPS;                                        // 4.07: 0x4932ec
int FPSCounter;                                 // 4.07: 0x4932f0
int ObjectCheckCount;                           // 4.07: 0x4932f4
int ScriptCallCount;                            // 4.07: 0x4932f8
BYTE ShowUpdateRects;                           // 4.07: 0x4932fc
BYTE ShowVertices;                              // 4.07: 0x493300
BYTE ShowCommand;                               // 4.07: 0x493308
BYTE ShowStatistics;                            // 4.07: 0x49330c
BYTE ShowFrameCounter;                          // 4.07: 0x493310
BYTE *OutputBuffer;                             // 4.07: 0x493314
C4Facet fctKeyboard;                            // 4.07: 0x493320
C4Facet fctConstruction;                        // 4.07: 0x493338
C4Facet fctResource0x493350;                    // 4.07: 0x493350
C4Facet fctOptions;                             // 4.07: 0x493368
C4Facet fctMagic;                               // 4.07: 0x493380
BYTE GamePalette[3*256];                        // 4.07: 0x493398
C4GameMessage GameMessage[C4MaxGameMessage];    // 4.07: 0x493698
C4Facet fctArrow;                               // 4.07: 0x493d88
C4Facet fctScore;                               // 4.07: 0x493da0
C4Facet fctFlag;                                // 4.07: 0x493db8
C4Facet fctWood;                                // 4.07: 0x493dd0
C4Facet fctSelectMark;                          // 4.07: 0x493de8
C4Facet fctPlank;                               // 4.07: 0x493e00
C4Facet fctRank;                                // 4.07: 0x493e18
C4Facet fctCursor;                              // 4.07: 0x493e30
C4Facet fctConSign;                             // 4.07: 0x493e48
C4Facet fctEffect[C4MaxEffectType];             // 4.07: 0x493e60
C4Facet fctCaptain;                             // 4.07: 0x493ea0
C4Facet fctStatus;                              // 4.07: 0x4941b8
C4Facet fctKey;                                 // 4.07: 0x4941d0
C4Facet fctEnergy;                              // 4.07: 0x4941e8
C4Facet fctGamepad;                             // 4.07: 0x494200
C4Facet fctWealth;                              // 4.07: 0x494218
C4Facet fctStatusGraphic;                       // 4.07: 0x494230
C4Facet fctCommand;                             // 4.07: 0x494248
C4Facet fctFire;                                // 4.07: 0x494260
C4Facet fctSurrender;                           // 4.07: 0x494278
C4Facet fctBridge;                              // 4.07: 0x494290
C4Facet fctResource0x4942a8;                    // 4.07: 0x4942a8
C4Facet fctHome;                                // 4.07: 0x4942c0
C4Facet fctInside;                              // 4.07: 0x4942d8
C4Facet fctMain;                                // 4.07: 0x4942f0
SURFACE sfcPanel;                               // 4.07: 0x49430c
SURFACE sfcResource;                            // 4.07: 0x494310
SURFACE sfcControl;                             // 4.07: 0x494314
SURFACE sfcBlast;                               // 4.07: 0x494318
SURFACE sfcSmoke;                               // 4.07: 0x49431c
SURFACE sfcBubble;                              // 4.07: 0x494320
SURFACE sfcFire;                                // 4.07: 0x494324
SURFACE sfcWood;                                // 4.07: 0x494328
SURFACE sfcPlank;                               // 4.07: 0x49432c
SURFACE sfcRanks;                               // 4.07: 0x494330
int RankCount;                                  // 4.07: 0x494334
int StatusRedraw;                               // 4.07: 0x494338

//========================= Game, random, sound, music, engine =========================
// F7 globals: C4Game, C4Random, C4MusicSystem, C4SoundSystem, C4Engine

int WinMainExitCode=2;          // 4.07: 0x447050 (initialized data: 2 = round ended normally)
int iTick10;                    // 4.07: 0x44b7b0
int iTick35;                    // 4.07: 0x44b7b4
int iTick255;                   // 4.07: 0x44b7b8
int iTick500;                   // 4.07: 0x44b7bc
BYTE fSec1Timer;                // 4.07: 0x44b7c0
int iTick2;                     // 4.07: 0x44b7c4
int iTick3;                     // 4.07: 0x44b7c8
int iTick5;                     // 4.07: 0x44b7cc
int SafeRndBuf[C4RndBufSize];   // 4.07: 0x44b7d0
int ContainedObjectCount;       // 4.07: 0x44bfa0
int iTick1000;                  // 4.07: 0x44bfa4
BYTE fSec1;                     // 4.07: 0x44bfa8
int BitmapObjectCount;          // 4.07: 0x44bfac
int SolidMaskObjectCount;       // 4.07: 0x44bfb0
int FRndBuf3[C4RndBufSize];     // 4.07: 0x44bfb8
int ObjectCount;                // 4.07: 0x44c788
BYTE LowFrameRate;              // 4.07: 0x44c78c
BYTE GameGo;                    // 4.07: 0x44c790
char OSTR[500];                 // 4.07: 0x44c798
int GameTime;                   // 4.07: 0x44c990
int FRndPtr3;                   // 4.07: 0x44c994
int SafeRndPtr;                 // 4.07: 0x44c998
C4Game Game;                    // 4.07: 0x44c9a0
C4Group MusicFile;              // 4.07: 0x494398
BOOL fMusicPlaying;             // 4.07: 0x4960d0
C4Group SoundFile;              // 4.07: 0x49bb20
int SoundEffectCount;           // 4.07: 0x49d858
int SoundEffectBytes;           // 4.07: 0x49d85c
C4SoundEffect *FirstSound;      // 4.07: 0x49d860
HWND hMainWindow;               // 4.07: 0x49d864
int AppState;                   // 4.07: 0x49d868
HMODULE hLanguageModule;        // 4.07: 0x49d870
UINT CriticalTimerID;           // 4.07: 0x49d874
BOOL CriticalTimerPeriod;       // 4.07: 0x49d878
