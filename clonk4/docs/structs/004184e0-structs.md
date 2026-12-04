# Structs and globals from range 004184e0..0041ebb0

## Global objects
- `Game` (C4Game) at 0x0044c9a0 (`this` of C4Game::Draw 00411690, round-over handler 0042ed40). Members seen from the C4Game ctor 0040f410 and other code:
  - Game +0x0be4 C4MaterialMap Material (Num 0x0044d584, Map 0x0044d588)
  - Game +0x0fd0 C4Player array, 4 entries, stride 0x858 (base 0x0044d970; see C4Player below)
  - Game +0x2d50 object list head (Objects.First, link = {C4Object*, next}) (0x0044f6f0; C4Game::DrawObjects 0041b790)
  - Game +0x2d58 Weather (0x0044f6f8): +0x14 Temperature (0042e6d0), +0xd7c earthquake sub-struct {+0 active, +0x10 radius} (0042e6e0, AdjustPosition shake)
  - Game +0x4060 C4Landscape scan part (0x00450a00) (ScenarioInit/Execute called with this)
  - Game +0x4114 C4TextureMap (Default via 0041e310)
  - Game +0x4240 C4MassMoverSet MassMover (0x00450be0) (also printed as "MMs: %lu")
  - Game +0x21708 drawn in C4Game::Draw (PXS?, 0040e970)
  - Game +0x2dca0 C4Scenario C4S (0x0047a640) (C4Scenario::Load this in 0040f7d0)
  - Game +0x311a0 C4Group ScenarioFile (0040f7d0)
  - Game +0x0000 registered user name, +0x003e extension key list, +0x0233 mission access list (char strings passed to the C4SHead checks)
- Game.Time (seconds) 0x0044c990; FrameCounter 0x004837a0; Tick10 0x0044b7b0; Tick-like counter 0x0044b7b4 (used >0xc / >0x12 for blinking)
- Landscape Width (GBackWdt) 0x0048380c, Height (GBackHgt) 0x004837b0; number of viewports requested (player count) 0x004837a4
- Config.Graphics: ResX 0x0044cdd0, ResY 0x0044cdd4, resolution index 0x0044cdcc (0..3), auto-merge viewports 0x0044cdd8, ColorAnimation 0x0044cf68, low-FPS threshold 0x0044cf6c; 0x0044cde0 = show energy bars
- DDraw: primary surface 0x0044acdc, back surface 0x0044ace0, current target 0x0044ace4; text buffer OSTR 0x0044c798
- Table 0x004440a8[4] = panel height per resolution {16,40,48,60}; 0x004440b8[4] = status bar height per resolution {16,40,48,60}; 0x004440c8[3] = phases per row of Blast/Smoke/Bubble {8,10,1}; 0x004440d8 double 100.0
- FRedirect 0x00494360 (RedirectForce)

## GraphicsSystem (4.07: C-style globals, no class instance)
- 0x004932c8 locked surface pitch; 0x00493314 locked surface pointer (direct pixel writes)
- 0x004932cc ViewportBorder = Min(VPWdt/2,(VPHgt-PanelHgt)/2) capped 96
- 0x004932d0 last Game.Time seen; 0x004932d4 back-buffer index (0/1, toggled each frame)
- 0x004932d8 ViewportCount (0..4); 0x004932dc VPWdt; 0x004932e0 VPHgt; 0x004932e4 C4Viewport *Viewports (new[n], stride 0xfa78)
- 0x004932e8 current viewport (set by C4Viewport::Draw, used by all object/PXS/message draw helpers)
- 0x004932ec FPS; 0x004932f0 frames this second; 0x004932f4/0x004932f8 per-second counters; 0x0044c98c counter shown as SMP
- Debug flags: 0x004932fc (show update rects), 0x00493300 ShowVertices, 0x00493308 ShowCommand, 0x0049330c show stats, 0x00493310 show frame/script
- 0x00446050 RedrawBackground; 0x00494338 StatusRedraw counter
- 0x004941b8 C4Facet fctStatus (on panel surface): Surface,X,Y,Wdt(+0x0c 0x004941c4),Hgt(+0x10 0x004941c8)
- 0x0049430c panel surface (ResX x 2*PanelHgt); 0x00494304 landscape surface; 0x00494308 second landscape surface
- 0x004838a8 global landscape-unchanged region (C4UpdateRegion); 0x0048b5b8 landscape-change region (rect list count 0x0048b5c0, rects 0x0048b5c4; pixel count 0x0048e4a4, pixels 0x0048e4a8)

## C4Facet (0x14 bytes)
- +0x00 SURFACE Surface, +0x04 X, +0x08 Y, +0x0c Wdt, +0x10 Hgt (00401f60 = Set(surface,x,y,w,h))

## C4GraphicsResource (globals)
- Surfaces: sfcResource 0x00494310, sfcControl 0x00494314, Blast 0x00494318, Smoke 0x0049431c, Bubble 0x00494320, Fire 0x00494324, Wood 0x00494328, Plank 0x0049432c, Ranks 0x00494330; 0x00494334 = 24
- Facets from Resource.bmp: 0x00494290 (40,0,40,40), 0x00493338 (0,0,40,40), 0x004942a8 (0,120,40,40), fctConSign 0x00493e48 (0,50,16,16), fctCursor 0x00493e30 (32,40,9,13), fctEnergy 0x004941e8 (68,41,11,17), select mark 0x00493de8 (16,40,16,20), fctInsideSymbol 0x004942d8 (50,40,17,20), fctMagicSymbol 0x00493380 (230,0,25,34), status graphic 0x00494230 (0,70,250,40), 0x00493350 (0,110,17,15), 0x00493db8 (84,40,24,20), 0x00494218 (180,40,24,20), fctValueSymbol 0x00493da0 (281,0,39,18), 0x00493368 (152,110,20,20), 0x004942c0 (0,125,30,20), entry-like 0x00493d88 (80,0,17,25), 0x004942f0 (160,0,35,25), 0x00494278 (120,125,30,20), 0x00493ea0 (33,54,12,10)
- Facets from Control.bmp: fctKeyboard 0x00493320 (0,0,80,36), fctGamepad 0x00494200 (0,156,80,36), fctCommand 0x00494248 (0,60,32,32), fctKey 0x004941d0 (0,92,64,64)
- Facets loaded whole: fctWood 0x00493dd0, fctPlank 0x00493e00, fctRank 0x00493e18 (16x16), effect facets 0x00493e60 + type*0x14: Blast (40), Smoke 0x00493e74 (32), Bubble 0x00493e88 (1); fctFire 0x00494260 (48)
- GamePalette 0x00493398 (768 bytes, <<2 after load; color 191 = 0x004935d5)

## C4Viewport (sizeof 0xfa78; array new in InitViewports 00418c40; ctor 00418260)
- +0x00 int Status (0 off, 1 normal, 2 merged owner, 3 merged into left neighbour)
- +0x04 int Index; +0x08 int Player
- +0x0c int Border (=ViewportBorder)
- +0x10 OutX, +0x14 OutY (screen position)
- +0x18 Wdt (view width), +0x1c Hgt (full height incl. panel)
- +0x20 ViewX, +0x24 ViewY (SetViewPosition 00418310 bounds them to the landscape)
- +0x28 ViewHgt (=Hgt-PanelHgt)
- +0x2c Left, +0x30 Right, +0x34 Up, +0x38 Down neighbour indices (-1 = none)
- +0x3c int PanelRedraw (frames left; 004182f0 adds, at least 2)
- +0x40 BYTE Unchanged[2] (view did not move since this back buffer was last drawn)
- +0x44 C4UpdateRegion Region[2] (0x7d10 each, one per back buffer; second at +0x7d54)
- +0xfa64 C4Facet fctPanel (on panel surface)

## C4UpdateRegion (4.07-only dirty-rect list, sizeof 0x7d10; Clear 00417ca0, AddRect 00417cc0, AddPix 00417e70, test 004181c0)
- +0x00 X, +0x04 Y (view position the buffer was drawn at)
- +0x08 RectCount, +0x0c Rect[500] of 0x18 bytes {x,y,wdt,hgt, BYTE *pFlags, BYTE done}
- +0x2eec PixCount, +0x2ef0 Pix[2500] {x,y}

## C4GameMessage (4.07: fixed array of 6, base 0x00493698, stride 0x128; slots end 0x00493e48)
- +0x000 char Text[257]
- +0x101 BYTE Type (0 position, 1 object target, 3 viewport/player, 4 global)
- +0x104 X, +0x108 Y, +0x10c Wdt, +0x110 Hgt (TextExtent), +0x114 DrawX, +0x118 DrawY
- +0x11c void *Target (C4Object* for type 1, C4Viewport* for type 3)
- +0x120 Color, +0x124 Delay (=SLen*2)

## C4Landscape (scan part, at Game+0x4060)
- +0x00 DWORD MatCount[21], +0x54 MatCountValid, +0x58 ScanX, +0x5c ScanSpeed, +0x60 int ScanMatCount[21] (C4MaxMaterial = 21 in 4.07)

## C4Material (sizeof 0x28c; core part 0x278 is loaded as binary *.c4m, version 0.5)
- +0x00 Ver1, +0x04 Ver2, +0x08 Name
- +0x40 Density (SemiSolid when >=25), +0x70 MaxSlide, +0x7c Incindiary, +0x80 Extinguisher, +0x84 Corrosive, +0x88 Corrode
- +0x90 szBlastShiftTo, +0xa0 szInMatConvert, +0xb0 szInMatConvertTo, +0xc0 BelowTempConvert, +0xc4 szBelowTempConvertTo, +0xd4 AboveTempConvert, +0xd8 szAboveTempConvertTo
- +0xe8 ColorAnimation, +0xec TempConvStrength
- +0x278 BlastShiftTo, +0x27c InMatConvert, +0x280 InMatConvertTo, +0x284 BelowTempConvertTo, +0x288 AboveTempConvertTo (cross-mapped, -1 = none)
- Pixel to material: col>=128 ? (col&0x3f)/3 : none (3 colors per material, IFT = +0x40)

## C4MaterialMap: +0x00 Num, +0x04 C4Material *Map

## C4MassMoverSet (at Game+0x4240 = 0x00450be0)
- +0x00 Count, +0x04 CreatePtr, +0x08 C4MassMover Set[10000]
- C4MassMover (0x0c): +0 Mat, +4 x, +8 y

## C4TextureMap: +0x00 C4TexMapEntry *FirstEntry, +0x04 C4Texture *FirstTexture
- C4TexMapEntry (new 0x28): +0x00 BYTE Index, +0x01 char MaterialTexture[32], +0x24 Next
- C4Texture (new 0x18): +0x00 char Name[16], +0x10 SURFACE Surface, +0x14 Next

## C4IDList (sizeof 0xf0, fixed 30 entries, no Size member)
- +0x00 C4ID id[30], +0x78 int Count[30]

## C4NameList (sizeof 0x160): 10 names x 31 chars + int Count[10]

## C4SVal (0x10): Std, Rnd, Min, Max

## C4Scenario (sizeof 0x3500, binary C4Scenario.c4b, version 1.6)
- +0x0000 C4SHead (0x31c): +0 Ver1=1, +4 Ver2=6, +0x08 Title[0x200], +0x209 MissionAccess (char), +0x228 extension key name (char), +0x248 EnableRoundOptions=1, +0x24c ?, +0x250 Icon=18, +0x254 ?, +0x25c MaxPlayer=4
- +0x031c C4SGame (0x5ac): +0 Mode, +4 Elimination=1, +8 EnableRemoveFlag, +0xc EnableSurrender=1, +0x10 ?=1, +0xd8 int (ValueGain?), +0xdc C4IDList CreateObjects (C4S+0x3f8), +0x1cc C4IDList ClearObjects (C4S+0x4e8), +0x2bc C4NameList ClearMaterial (C4S+0x5d8), +0x41c CooperativeGoal
- +0x08c8 C4SPlrStart[4], stride 0x758: +0x00 SVal Crew, +0x10 SVal Wealth, +0x20 PositionX, +0x24 PositionY, +0x28 ReadyCrew, +0x118 ReadyBase, +0x208 ReadyVehic, +0x2f8 ReadyMaterial, +0x3e8 BuildKnowledge, +0x4d8 HomeBaseMaterial, +0x5c8 HomeBaseProduction (C4IDList each), +0x6b8 reserved 0xa0
- +0x2628 C4SLandscape: +0x000 SVal VegLevel, +0x010 IDList Vegetation, +0x100 SVal InEarthLevel, +0x110 IDList InEarth, +0x200 BottomOpen, +0x204 TopOpen, +0x208 LeftOpen, +0x20c RightOpen, +0x210 AutoScanSideOpen (Game.C4S.Landscape.AutoScanSideOpen = 0x0047ce78), +0x214 SkyDef char, +0x27c SkyDefFade[6], +0x294 MapWdt, +0x2a4 MapHgt, +0x2b4 MapZoom, +0x2c4 Amplitude, +0x2d4 Phase, +0x2e4 Period, +0x2f4 Random, +0x304 SVal (LiquidLevel?), +0x314 MapPlayerExtend, +0x318 C4NameList Layers, +0x478 Liquid[16]="Water", +0x498 reserved 0x180
- +0x2c30 C4SAnimals: FreeLife, EarthNest (IDLists), +0x1e0 reserved 400
- +0x2fa0 C4SWeather: Climate, StartSeason +0x10, YearSpeed +0x20, Rain +0x30, Lightning +0x40, Wind +0x50, Precipitation +0x60 [16], reserved +0x70 400
- +0x31a0 C4SDisasters: Volcano, Earthquake +0x10, Meteorite +0x20, reserved +0x30 400
- +0x3360 C4SRealism: 4 ints (0,1,1,0), reserved +0x10 400

## C4PlayerInfoCore (sizeof 0x3e4, binary C4Player.c4b, version 0.9)
- +0 Ver1=0, +4 Ver2=9, +0x18c C4RoundResult LastRound (sizeof 0x24c)

## C4ObjectInfoCore (sizeof 0x1d4, binary *.c4o, version 0.7)
- +0x00 Ver1=0, +0x04 Ver2=7, +0x08 C4ID id, +0x0c Name[30], +0x2c Participation=1, +0x30 Rank, +0x34 RankName[30] ("Clonk"), +0x60 reserved 200 bytes, +0x128 C4PhysicalInfo Physical (0xac bytes, copied from C4Def+0x4c)
- C4PhysicalInfo: +0x00 Energy, +0x30 CanScale, +0x34 CanHangle, +0x38 CanDig, +0x3c CanConstruct, +0x40 CanChop (C4MaxPhysical 100000)

## C4MapCreator (local in 00412620)
- +0x00 MapIFT=128, +0x04 BYTE *MapBuf, +0x08 MapWdt, +0x0c MapHgt, +0x10 MapBufWdt, +0x14 Exclusive=-1

## C4Player (stride 0x858, 4 entries, base 0x0044d970 = Game+0xfd0; offsets relative to that base)
- +0x000 BYTE LocalControl/active, +0x024 ViewX, +0x028 ViewY, +0x438 C4Object *Cursor, +0x440 CursorFlash, +0x444 SelectFlash, +0x45c ShowControl bits, +0x460 control style (1 = side layout), +0x464 used by control display

## C4Object fields used by the draw code
- +0x000 BYTE Status, +0x004 C4Def *Def, +0x00c Owner, +0x014 C4ObjectInfo *Info, +0x020 BYTE (Select?), +0x024 x, +0x028 y, +0x02c int (selects fire/face placement; unknown)
- +0x054 Action index (ActMap entry 0x16c bytes at Def+0x7e8), +0x058 Phase, +0x068 action target, +0x070 Dir, +0x078 C4Facet ActionFace, +0x084 face wdt, +0x08c/+0x090 face offsets, +0x098 Command list head (Command: +0 type, +8 tx, +0xc ty, +0x10 target, +0x18 next)
- +0x09c BYTE (show selected mark), +0x0b0..+0x0c0 Shape (x,y,Wdt,Hgt, +0xc0 FireTop), +0x0c4 VtxNum, +0x0c8 VtxX[], +0x140 VtxY[], +0x2b4 VtxCNAT[]
- +0x3ac OCF, +0x3b4 Con, +0x3c0 Energy, +0x3c4 MagicEnergy, +0x3d0 FirePhase, +0x3d4 BYTE OnFire, +0x3dc BYTE, +0x3de BYTE ViewEnergy, +0x3e0 C4Object *Contained (DrawCursors uses it for the cursor phase, as Planet does)
- +0x4e4 C4Facet BaseFace, +0x4f0 face Wdt, +0x4f4 face Hgt, +0x4f8 C4Facet TopFace (+0x4fc/+0x500 X/Y), +0x514 BYTE drawn flags [2 buffers + per-viewport flags +0x516]
- C4Def: +0x008 id ('ELEV' 0x56454c45 is always drawn), +0x04c Physical, +0x104 Shape.Hgt, +0x434/+0x438 TopFace X/Y, +0x444/+0x448 TopFace offsets, +0x558 Value, +0x560 Category, +0x5e4 Line, +0x7e8 ActMap
- C4ObjectInfo: +0x0c Name, +0x30 Rank, +0x34 RankName

## Sizes
- C4Viewport 0xfa78; C4UpdateRegion 0x7d10; C4GameMessage 0x128 (x6); C4Material 0x28c (binary core 0x278); C4IDList 0xf0; C4NameList 0x160; C4Scenario 0x3500; C4SHead 0x31c; C4SGame 0x5ac; C4SPlrStart 0x758; C4PlayerInfoCore 0x3e4; C4RoundResult 0x24c; C4ObjectInfoCore 0x1d4; C4PhysicalInfo 0xac; C4Texture 0x18; C4TexMapEntry 0x28; C4MassMover 0x0c; C4Player 0x858
