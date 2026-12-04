# Structs inferred from 0x426ab0-0x42ed40

## Globals
- `Game` (C4Game) at 0x0044c9a0 (this for C4Game::Init 0x40fb40, Execute 0x410400, Clear 0x410070).
- `Game.Defs` (C4DefList) at 0x0044d580 (Game+0xbe0); used as ID2Def(&0x44d580,id) via 0x40e7a0. It looks like a 4-byte object.
- `Game.Material` at 0x0044d584 (Game+0xbe4): +0 Num (int), +4 Map (C4Material*, stride 0x28c) at 0x44d588.
- `Game.Players` is a static array `C4Player[4]` at 0x0044d58c (Game+0xbec), stride 0x858. 4.07 has no linked C4PlayerList; ValidPlr checks 0<=plr<=3 && Status.
- `Game.Objects` (C4ObjectList) at 0x0044f6ec (Game+0x2d4c): +0 First link (link: +0 Obj, +8 Next).
- `Game.Weather` (C4Weather) at 0x0044f6f8 (Game+0x2d58).
- `Game.Rank` (C4RankSystem) at 0x00450abc (Game+0x411c).
- `Game.Script` script text pointer at Game+0x2d28c (0x479c2c).
- `Game.C4S` (C4Scenario) area: PlrStart[] at 0x47af08 + plr*0x758 (ReadyCrew 0x47af08, Wealth 0x47af18, Position x/y 0x47af28/0x47af2c, ReadyBase 0x47af30, ReadyVehic 0x47b020, ReadyMaterial 0x47b110, BuildKnowledge 0x47b200, HomeBaseMaterial 0x47b2f0, HomeBaseProduction 0x47b3e0, Magic 0x47b4d0); Landscape.InEarth level/list 0x47cd68/0x47cd78, Vegetation 0x47cc68/0x47cc78, Animals FreeLife 0x47d270 and EarthNest 0x47d360; SkyDef string 0x47ce7c; sky colors 0x47cee4..0x47cef8; Weather values at 0x47d5e0..0x47d640 (Precipitation name 0x47d640); disaster levels 0x47d7e0/0x47d7f0/0x47d800; Game goal mode 0x47a960, ValueGain goal 0x47aa34, melee flag 0x47a96c, start positions 0x4837a4.
- `Game.ScenarioFile` (C4Group) at 0x0047db40; another group (graphics) at 0x004819c8.
- `Game.ScenarioTitle` at 0x0047f878.
- GBackWdt 0x0048380c, GBackHgt 0x004837b0. Gravity 0x00494380.
- Tick flags (0 means this frame): 0x44b7b0 (Tick10), 0x44b7b4 (Tick35), 0x44b7c4/0x44b7cc (Volcano ticks), 0x44b7c8 (Tick3), 0x44bfa4 (Tick1000).
- Game time in seconds: 0x0044c990.
- PXS: Chunk[20] pointers at 0x0049b6c8..0x0049b718; static Chunk[0] buffer 0x004968a8 (20000 bytes); init flag 0x0049b718; PXS count 0x0044c794.
- Sky: surface pointer 0x00494308, palette 0x00493eb8 (0x300 bytes, a whole palette; the fade uses the first 20 RGB), backup palette 0x004934d0.
- SoundSystem: static C4Group 0x0049bb20; effect list head 0x0049d860; effect count 0x0049d858, total bytes 0x0049d85c.
- Script: function table `C4ScriptFnMap` at 0x004463e0, 149 entries {char *Name; Fn} (ends 0x446888); FnStringPar buffer 0x0049b730 (500); format/message buffer 0x0049b928; call counter 0x004932f8.
- Engine: main HWND 0x0049d864, app run state 0x0049d868 (1 run, 2 quit, 4 game over), language DLL HMODULE 0x0049d870, timer id 0x0049d874, timeBeginPeriod flag 0x0049d878, WinMain exit code 0x00447050.
- Config bits: Sound enabled 0x44cdf4, sound loops 0x44cdf8, Language 0x44cdc8 ("DE" means no DLL), DeathMessages 0x44cde8, DebugMode 0x44cf78, large sky allowed 0x44cf64, target-view allowed 0x44cddc.
- Registration code static buffer 0x0049b720 (10 digits).

## C4Player (sizeof 0x858, from ZeroMem in ctor 0x426d30)
Base C4PlayerInfoCore (0x3e4 bytes):
- +0x008 char Name[] (Evaluate, Save filename)
- +0x0b0 int Score; +0x0b4 Rounds; +0x0b8 RoundsWon; +0x0bc RoundsLost; +0x0c0 TotalPlayingTime (Evaluate)
- +0x18c C4RoundResult LastRound: +0x18c Title, +0x390 Date (time()), +0x394 Duration, +0x398 Won, +0x39c Score, +0x3a0 FinalScore, +0x3a4 TotalScore, +0x3a8 Bonus, +0x3ac Level (multiplier from C4S)
- +0x3d8 PrefColor; +0x3dc PrefControl; +0x3e0 PrefPosition
C4Player:
- +0x3e4 BYTE Status
- +0x3e8 int Number
- +0x3ec Eliminated; +0x3f0 Surrendered; +0x3f4 Winning (4.07 only)
- +0x3f8 Color; +0x3fc Control; +0x400 Position
- +0x404 ViewMode; +0x408 ViewX; +0x40c ViewY; +0x410 C4Object* ViewTarget
- +0x414 Wealth; +0x418 Value; +0x41c InitialValue; +0x420 ValueGain; +0x424 ObjectsOwned
- +0x428 C4Object* Captain
- +0x42c int Hostility[4] (Hostile() reads Players[p1]+0x42c+p2*4)
- +0x43c C4Object* FirstBase (4.07 only, set by PlaceReadyBase)
- +0x440 C4IDList HomeBaseMaterial (0xf0 bytes)
- +0x530 C4IDList HomeBaseProduction
- +0x620 ProductionDelay; +0x624 ProductionUnit
- +0x628 C4ObjectInfo* CrewInfoList (first; Next at info+0x1e4)
- +0x62c C4ObjectList Crew (0xc bytes)
- +0x638 CrewCnt
- +0x63c C4IDList Knowledge; +0x72c C4IDList Magic
- +0x81c C4Object* Cursor; +0x820 SelectCount; +0x824 SelectFlash; +0x828 CursorFlash
- +0x838/+0x839 BYTE flags (cleared on init); +0x83c int =1; +0x848 int =-1 (control-related)
- +0x840 ShowControl; +0x844 ShowControlPos
- +0x850 BYTE display update flag (makes Execute redraw the status, 0x4178e0)
- +0x854 int no-save flag (guest player; Save skipped)

## C4ObjectInfo (sizeof 0x1e8; C4ObjectInfoCore part 0x1d4 bytes, 0x75 dwords copied)
- +0x008 C4ID id; +0x00c char Name[]; +0x02c Participation; +0x030 Rank; +0x054 Experience; +0x058 Rounds; +0x05c DeathCount
- +0x1d4 WasInAction; +0x1d8 InAction; +0x1dc HasDied; +0x1e0 (runtime, cleared); +0x1e4 Next

## C4IDList (sizeof 0xf0): 30 IDs followed by 30 counts (GetID/GetCount loops < 0x1e).

## C4Object (fields seen here)
- +0x000 BYTE Status; +0x004 C4Def* Def; +0x014 C4ObjectInfo* Info; +0x020 BYTE Mobile; +0x024 x; +0x028 y; +0x03c xdir (FIXED)
- +0x05c Action.ComDir (used as BarrelFill); +0x068 Action.Target; +0x06c Action.Target2; +0x070 Action.Phase
- +0x0b0 C4Shape Shape (so +0xb4 Shape.y, +0xc4 VtxNum, +0xc8 VtxX[], +0x140 VtxY[])
- +0x3c8 Alive; +0x3de BYTE NeedEnergy; +0x3e0 Contained (C4Object*); +0x3e4 C4ObjectList Contents; +0x51e BYTE (redraw/flash flag)
## C4Def (fields seen here)
- +0x008 C4ID id; +0x100 Wdt-ish (spot width); +0x104 Hgt; +0x44c C4IDList Component; +0x54c CanBeBase; +0x560 (spot param); +0x568 Rebuy; +0x5e8 LineConnect bits (0x10 power producer, 0x20 consumer); +0x7dc char* Script
## C4Material (stride 0x28c)
- +0x040 Density; +0x06c MaxSpeed (PXS); +0x070 Instable; +0x074 WindDrift; +0x07c Corrosive; +0x080 Corrode; +0x084 Corrosive2; +0x088 Corrode2; +0x27c ReactMat; +0x280 ReactResult

## C4Shape (C4Rect at +0)
- +0x00 x; +0x04 y; +0x08 Wdt; +0x0c Hgt; +0x10 FireTop; +0x14 VtxNum
- +0x018 VtxX[30]; +0x090 VtxY[30]; +0x108 VtxCNAT[30]; +0x180 VtxFriction[30]
- +0x1f8 ContactCNAT; +0x1fc ContactCount; +0x200 AttachMat
- +0x204 VtxContactCNAT[30]; +0x27c VtxContactMat[30]
- max vertices 30 (InsertVertex)

## C4PXS (sizeof 0x28, 500 per chunk, 20 chunks)
- +0x00 int Mat (-1 means free); +0x08 double x; +0x10 double y; +0x18 double xdir; +0x20 double ydir. 4.07 uses doubles, Planet uses FIXED.

## C4RankSystem
- +0x000 char Register[0x100]; +0x101 char RankName[0x1f+]; +0x120 int RankBase (default 1000)

## C4Thread (sizeof 0x58, on stack)
- +0x00 const char* cScr; +0x04 C4Object* cObj; +0x08..+0x2c Var area; +0x30..+0x40 Parameter[5] (from Call); +0x44 SkipNextStatement; +0x48 ReturnThread; +0x4c NextStatementAdjacent; +0x50 error type; +0x54 char* error message (heap)

## C4SoundEffect (sizeof 0x80)
- +0x00 char Name[100]; +0x68 UsageTime; +0x6c Length; +0x70 BYTE* Data; +0x74 sound object (DirectSound); +0x78 Looping count; +0x7c Next

## C4Weather at 0x44f6f8 (from ctor 0x42e050)
- +0x00 Season; +0x04 YearSpeed; +0x08 SeasonDelay; +0x0c Wind; +0x10 TargetWind; +0x14 Temperature; +0x18 TemperatureRange (30); +0x1c Climate
- +0x20 MeteoriteLevel; +0x24 VolcanoLevel; +0x28 EarthquakeLevel; +0x2c CloudCount; +0x30 LightningLevel
- +0x034 C4Cloud Cloud[5] (0x20 each)
- +0x0d4 C4Lightning Lightning[10] (0x144 each)
- +0xd7c C4Earthquake Earthquake (0x14)
- +0xd90 C4Volcano Volcano[50] (0x18 each)
- +0x1240 unknown timer[10] (0x14 each: +0 Active, +0xc Duration, +0x10 Counter)
- sizeof C4Weather at least 0x1308
### C4Cloud (0x20)
- +0x00 x; +0x04 Width; +0x08 Strength (0..100); +0x0c Speed; +0x10 char Material[15]
### C4Lightning (0x144)
- +0x00 Status (1 growing, 2 striking); +0x04 Phase (segments, max 25); +0x08 int X[25]; +0x6c int Y[25]; +0xd0 int Connected[25]; +0x134 xdir; +0x138 xrange; +0x13c ydir; +0x140 yrange
### C4Earthquake (0x14)
- +0x00 Active; +0x04 Duration; +0x08 x; +0x0c y; +0x10 Radius
### C4Volcano (0x18)
- +0x00 Status (1 rising, 2 erupting); +0x04 Phase/timer; +0x08 x; +0x0c y; +0x10 Size; +0x14 Mat

## Sizes seen in this range
- sizeof(C4Player)=0x858; sizeof(C4ObjectInfo)=0x1e8; sizeof(C4ObjectInfoCore)=0x1d4; sizeof(C4IDList)=0xf0
- sizeof(C4Thread)=0x58; sizeof(C4SoundEffect)=0x80; PXS chunk = 20000 bytes (500 x 0x28)
- C4S PlrStart stride 0x758
