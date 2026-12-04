# Structs and globals inferred from 0x40e920-0x418360

## Global objects / addresses
- `Game` (C4Game) at 0x0044c9a0 (built by 0x40f3e0 -> C4Game::C4Game 0x40f410; atexit 0x40f400).
- File-static tick/timer globals (Planet has them as C4Game members):
  - 0x44b7b0 iTick10, 0x44b7b4 iTick35, 0x44b7b8 iTick255, 0x44b7bc iTick500, 0x44b7c0 TimeGo (BYTE), 0x44b7c4 iTick2, 0x44b7c8 iTick3, 0x44b7cc iTick5, 0x44bfa4 iTick1000, 0x44bfa8 Sec1 flag (BYTE), 0x44c990 Time, 0x44c790 GameGo (BYTE) (from C4Game::Ticks 0x40f2f0, DefaultTicks 0x40f280)
  - 0x44c788 active object count; 0x44bfa0 contained object count; 0x44bfac / 0x44bfb0 counts of objects with +0x50c / +0x510 set (ExecObjects)
  - 0x44c78c BYTE, 0x44cf70 int: smoke/bubble suppression (BubbleOut/Smoke skip when 0x44cf70==2 or (==1 and 0x44c78c))
- Random buffers: 0x44b7d0 SafeRndBuf[500], 0x44c998 SafeRndPtr; 0x44bfb8 FRndBuf3[500], 0x44c994 FRndPtr3.
- 0x44c798 OSTR (shared sprintf buffer).
- 0x4932f4 object-check counter, incremented by AtObject/CrossCheckObjects.
- Landscape is global (not a Game member) in 4.07:
  - 0x494304 Landscape.Surface, 0x494308 Sky.Surface, 0x483870 Sky width, 0x483810 Sky height
  - 0x48380c Landscape.Width, 0x4837b0 Landscape.Height
  - 0x483874 QBAPointer, 0x48386c QBAPitch
  - 0x4837b8 DigMatCount[21], 0x483818 BlastMatCount[21] (cleared as 0x15 dwords, so C4MaxMaterial = 21)
- 0x445f94 MVehic, 0x445f98 MTunnel, 0x445fa8 basement material (set by EnumerateMaterials).
- 0x444070 effect particle type table, stride 16 (see C4EffectType).
- 0x44ace4 current target surface (lpBack / drawing surface), 0x493314 its locked pointer, 0x4932c8 its pitch.
- 0x4932e4 pointer to C4Viewport array (stride 0xfa78), 0x4932e8 current output facet (+0x10 X, +0x14 Y, +0x18 Wdt, +0x28 Hgt), 0x4932d4 current buffer index (0/1), 0x4932fc debug-update flag (BYTE).
- 0x4838a8 global C4UpdateList (screen rects), 0x486794/0x486798 copied pixel list.
- 0x44cdcc symbol border, 0x44cdd0/0x44cdd4 screen ResX/ResY, 0x44cde4 show-contained-controls option, 0x44cdf4 sound on, 0x44cdfc music on, 0x44ce74 Config.Keyboard[4][10] (WORD? indexed p*10+c), 0x44cec4 Config.Gamepad.Button[10] (up to 0x44ceec), 0x446010 SideWinderButtonNames.
- 0x47a95c gender/plural flag for '/' caption segments, 0x47d9a0 option (construction components panel), 0x47aa34 C4S score goal, 0x47fa80 gamepad disabled flag.
- Graphics resource facets used by menu drawing: 0x493320 / 0x494200 keyboard/gamepad facets, 0x493338 construction, 0x493368 entry, 0x493380 magic, 0x493d88 entry arrows, 0x493da0 score, 0x493db8 flag, 0x493dd0 status target facet, 0x493e00 panel background, 0x493e18 rank, 0x493ea0 captain, 0x4941d0 key background, 0x494218 value, 0x494248 command symbols, 0x494278 surrender, 0x494290 bridge, 0x4942c0 flag (big), 0x4942d8 contained, 0x4942f0 main/crew. 0x494334 rank count.

## C4Game (global at 0x44c9a0, size about 0x36e10)
- C4Game +0x0000 ? first member, ctor 0x40b8f0 (registration/config data: +0x3e name, +0x233 mission access, +0x428 language) (OpenScenario passes `this` and this+0x3e/0x233 to C4S checks)
- C4Game +0x0be0 C4DefList Defs (ctor 0x40e4d0, ~ 0x40e760; Defs.ID2Def 0x40e7a0) => global 0x44d580
- C4Game +0x0be4 C4MaterialMap Material (+0 Num at 0x44d584, +4 Map* at 0x44d588, stride 0x28c)
- C4Game +0x0bec C4Player Players[4], stride 0x858 (vector ctor 0x426d30, dtor 0x426dc0)
- C4Game +0x2d4c C4ObjectList Objects (First at 0x44f6ec; links {Obj,Prev?,Next} with Next at +8)
- C4Game +0x2d58 C4Weather Weather (ctor 0x42e050; GetWind 0x42e6a0; Execute 0x42e240; Draw 0x42e680; ScenarioInit 0x42e100; Clear 0x42e610) => 0x44f6f8
- C4Game +0x4060 ? (ctor 0x41bc10, Execute 0x41bc80, init 0x41bc40) probably C4Landscape helper/scan
- C4Game +0x4114 C4TextureMap TextureMap (LoadMap 0x41e790, LoadTextures 0x41e890, Clear 0x41e730) => 0x450ab4
- C4Game +0x411c C4RankSystem Rank (ctor 0x429060, Init 0x429080)
- C4Game +0x4240 C4MassMoverSet MassMover (ctor 0x41dd20, Execute 0x41dd80, Create 0x41ddd0) => 0x450be0
- C4Game +0x21708 C4EffectList Effects (ctor 0x40e8f0, Clear 0x40e920) => 0x46e0a8
- C4Game +0x2d28c char* RecordScript (record/replay script buffer, freed in dtor)
- C4Game +0x2d290 int ScriptCounter ("Script%i")
- C4Game +0x2d294 BOOL ScriptTimer
- C4Game +0x2d298 char ScenarioFilename[0x201]
- C4Game +0x2d499 char PlayerFilenames[4][0x201]
- C4Game +0x2dca0 C4Scenario C4S (ctor 0x41c670, Load 0x41ca10, 13568 bytes => ends 0x311a0)
  - C4S +0x008 (Game +0x2dca8) Head.Title
  - +0x2def4 Head.Replay-only flag, +0x2def8 Head.RegisteredOnly/AddOn flag, +0x2df00 engine version mode (1 exact, 2 minimum), +0x2df04/08/0c C4XVer1/2/3
  - +0x2dfbc Game.Mode (melee), +0x2dfc4 Game flag (FLAG FlyBase collection rule)
  - +0x2e098 Game.CreateObjects (C4IDList), +0x2e188 Game.ClearObjects (C4IDList), +0x2e278 Game.ClearMaterial names [10][0x1f], +0x2e3b0 ClearMaterial counts[10]
  - global 0x47cc68 C4S.Landscape, 0x47cf1c Landscape.MapZoom (C4SVal, Evaluate 0x41c600), 0x47ce68 BottomOpen, 0x47ce6c TopOpen, 0x47ce70 LeftOpen, 0x47ce74 RightOpen
- C4Game +0x311a0 C4Group ScenarioFile (=> 0x47db40)
- C4Game +0x32ed8 char ScenarioTitle[0x200]
- C4Game +0x330dc BOOL Record
- C4Game +0x330e0 BOOL Replay
- C4Game +0x330e4 C4Group RecordFile
- C4Game +0x34e1c char RecordFilename[0x200]
- C4Game +0x35020 int RecordScriptSize
- C4Game +0x35024 int RecordFrame (frame of open record line, -1 none)
- C4Game +0x35028 C4Group (third group, purpose unknown)
- C4Game +0x36d60 C4GamePadControl GamePadCon[4] (40 bytes each)
- C4Game +0x36e00 int FrameCounter
- C4Game +0x36e04 int StartupPlayerCount (=> 0x4837a4)
- C4Game +0x36e08 BOOL GameOver
- C4Game +0x36e0c int average player score (evaluation)

## C4EffectList / C4EffectParticle (4.07-only)
- C4EffectList +0x00 int Count
- C4EffectList +0x04 C4EffectParticle Particle[3000] (stride 0x10, 48000 bytes)
- C4EffectParticle +0x0 BYTE Status
- C4EffectParticle +0x4 int x
- C4EffectParticle +0x8 int y
- C4EffectParticle +0xc BYTE Type (0 blast, 1 smoke, 2 bubble)
- C4EffectParticle +0xd BYTE Size/level
- C4EffectParticle +0xe BYTE Phase
- C4EffectParticle +0xf BYTE Delay counter
- C4EffectType (table 0x444070, stride 0x10): +0 BYTE Phases, +1 BYTE Delay, +4 int YDir, +8 BYTE random x jitter, +9 BYTE flags (1 die in solid, 2 die in liquid, 4 die outside liquid), +0xa BYTE random-move chance, +0xc int wind affected

## C4GamePadControl (40 bytes)
- +0x00 BOOL Status, +0x04 int Plr (-1), +0x08 int GamePad, +0x0c DWORD X, +0x10 DWORD Y, +0x14 DWORD Buttons, +0x18 LastX, +0x1c LastY, +0x20 LastButtons, +0x24 BOOL CallOkay

## C4Object (sizeof 0x520 from operator new in NewObject)
- +0x000 BYTE Status
- +0x004 C4Def* Def
- +0x008 BYTE removal delay (ObjectRemovalCheck deletes when Status==0 and this==0)
- +0x00c int Owner
- +0x018 BYTE needs resort
- +0x01c DWORD Category
- +0x024 int x, +0x028 int y
- +0x03c FIXED xdir, +0x040 FIXED ydir
- +0x054 int Action index (ActMap stride 0x16c, name at +0)
- +0x068 C4Object* Action.Target, +0x06c Action.Target2
- +0x094 BYTE Mobile
- +0x0a0 int flag shown in contents (entry symbol)
- +0x0a4 int MenuMode (0 none,1 construction,2 bridge,3 take,4 buy,5 sell,6 activate,7 main,8 hostility,9 surrender,0xb magic)
- +0x0a8 int MenuSelection, +0x0ac DWORD MenuData (e.g. category)
- +0x0b0..0x0bc Shape x,y,wdt,hgt
- +0x2b0 int contact material (compared to MVehic in ShakeObjects)
- +0x3ac DWORD OCF
- +0x3b0 int Base
- +0x3b4 int Con (FullCon 100000)
- +0x3b8 int Mass
- +0x3c0 int Energy
- +0x3c4 int MagicEnergy (shown /1000)
- +0x3c8 BOOL Alive
- +0x3e0 C4Object* Contained
- +0x3e4 C4ObjectList Contents
- +0x4e0 int Color
- +0x50c, +0x510 int flags counted per frame
- +0x514 BYTE Redraw[2] (per viewport buffer), +0x51e BYTE

## C4Def (fields used here)
- +0x008 C4ID id, +0x00c char Name[]
- +0x100 Shape.Wdt, +0x104 Shape.Hgt
- +0x3fc..+0x408 Collection rect (x,y,wdt,hgt)
- +0x40c..+0x418 Picture rect; +0x414 > 0 means picture defined
- +0x44c C4IDList Component
- +0x548 int basement width (construction)
- +0x558 int Value
- +0x560 DWORD Category (bit 8 = living)
- +0x56c int (Random() chance used in hit check)
- +0x5a4 BOOL ContainBlast
- +0x5b4 char TimerCall[]
- +0x77c / +0x78c.. per-phase picture data (stride 0x14)
- +0x7dc char* Script
- +0x7e8 C4ActionDef* ActMap (stride 0x16c)

## C4Material (Material.Map stride 0x28c)
- +0x3c MapChunkType, +0x40 Density, +0x48 DigFree, +0x4c BlastFree, +0x50 Dig2Object (C4ID), +0x54 Dig2ObjectRatio, +0x58 Dig2ObjectRequest, +0x5c Blast2Object, +0x60 Blast2ObjectRatio, +0x64 Blast2PXSRatio, +0x68 Instable, +0x70 MaxSlide, +0x78 Inflammable, +0x278 BlastShiftTo
- Pixel encoding: Mat2PixCol(m) = 0x80 + 3*m (+0..2 shade), IFT = 0x40 bit, sky colours 0x68..0x7b, MNone for col < 0x80.

## C4Player (Players[4], stride 0x858, base 0x44d58c)
- +0x008 char Name[], +0x090 char string (second startup line)
- +0x3e4 BOOL Status/active, +0x3ec BOOL Eliminated, +0x3f0 BOOL Surrendered, +0x3f8 int Color, +0x3fc int Control (0..3 keyboard, 4..7 gamepad)
- +0x408 int ViewX, +0x40c int ViewY
- +0x414 int value shown, +0x420 int Score (averaged in evaluation), +0x428 C4Object* Captain
- +0x42c BOOL Hostility[4]
- +0x440 C4IDList (buy list), +0x638 int Wealth, +0x63c C4IDList Knowledge (construction), +0x72c C4IDList Magic
- +0x81c C4Object* Cursor, +0x820 int (crew/rank count), +0x83c BOOL ShowStartup, +0x840 DWORD ShowControl, +0x848 int LastCom (control index)

## C4UpdateList (4.07-only dirty-rect list, 0x7d10 bytes)
- +0x0000 int X (-1), +0x0004 int Y (-1), +0x0008 int RectCount
- +0x000c C4UpdateRect Rect[500] (24 bytes: x, y, wdt, hgt, C4Object* pObj, BYTE Drawn)
- +0x2eec int PixCount
- +0x2ef0 POINT Pix[2500] (8 bytes)

## C4Viewport (sizeof 0xfa78, array at *0x4932e4)
- +0x00 int Mode (3 = linked to another viewport)
- +0x08 int Player
- +0x0c int scroll border
- +0x18 int ViewWdt, +0x20 int ViewX, +0x24 int ViewY, +0x28 int ViewHgt
- +0x2c..+0x38 int linked viewport indices (-1)
- +0x3c int status redraw counter (max 2)
- +0x40, +0x41 BYTE flags
- +0x44 C4UpdateList Update[2] (double-buffered)
- +0xfa64 status facet (Surface, X, Y, Wdt, Hgt) ; +0xfa74 int

## Library calls
- 0x436780 rand, 0x436770 srand, 0x435350 time, 0x436830 atexit, 0x4369d0 `eh vector constructor iterator', 0x436890 `eh vector destructor iterator', 0x435f60 sprintf, 0x435340 operator new, 0x4352f0 operator delete, 0x435900 _chkstk.
- Helpers often called from this range (outside it, names inferred): 0x405cc0 Max, 0x405cd0 Min, 0x405c70 LoadResStr, 0x402f90 Log, 0x406090 SCopy, 0x406310 SAppend, 0x406330 SCopySegment, 0x4063b0 SCharCount, 0x4063d0 SReplaceChar, 0x406180 SEqual, 0x406070 SLen, 0x4060c0 SCopy(n), 0x40e7a0 C4DefList::ID2Def, 0x41c0c0 C4Id(string), 0x41e4a0 C4MaterialMap::Get, 0x42bae0 C4Object::Call, 0x428860 C4PXSSystem::Create, 0x428f90 C4PXSSystem::Cast, 0x42d220 SoundEffect, 0x4018b0 LockSurface, 0x401950 UnLockSurface, 0x401960 GetSurfaceSize, 0x401570 CreateSurface, 0x407870 GetPixel, 0x4077c0 SetPixel, 0x4078f0 DrawBox, 0x4080f0 DrawPolygon, 0x402280 SetPrimaryClipper, 0x4022b0 NoPrimaryClipper, 0x4021c0 C4Facet::Draw (scaled), 0x40db30 LocalPlayerControl.
