# Structs and globals inferred from 0x0041ec00-0x00426870

## C4Object (sizeof 0x520: operator new(0x520) in 0x410720 before C4Object::C4Object 0x41fd20)
C4Object +0x000 BYTE Status (set 1 in ctor, 0 in AssignRemoval; checked by Build/Push/At)
C4Object +0x004 C4Def* Def (ctor param 1; ChangeDef)
C4Object +0x008 BYTE RemovalDelay (=2 in AssignRemoval)
C4Object +0x00c int Owner (ctor param 2; ValidPlr(Owner) for Color)
C4Object +0x010 int Controller (=Owner in ctor)
C4Object +0x014 C4ObjectInfo* Info (ctor param 3; GetName/GetPhysical/DoExperience)
C4Object +0x018 BYTE Unsorted? (0 in ctor, 1 in ChangeDef; low confidence)
C4Object +0x01c DWORD Category (=Def->Category; &1 StaticBack, &2 Structure, &8 Living)
C4Object +0x020 BYTE Mobile
C4Object +0x024 int x; +0x028 int y; +0x02c int r
C4Object +0x030 FIXED fix_x; +0x034 fix_y; +0x038 fix_r (16.16 fixed point, itofix = <<16)
C4Object +0x03c FIXED xdir; +0x040 ydir; +0x044 rdir
C4Object +0x048 int motion_x; +0x04c int motion_y (DoMotion)
C4Object +0x050 BYTE t_contact (=Shape.ContactCNAT in ContactCheck)
C4Object +0x054 C4Action Action (ctor 0x408810 on +0x54)
  Action +0x00 (obj+0x54) int Act (-1 = ActIdle; ActMap index)
  Action +0x04 (obj+0x58) int Dir (0 left, 1 right)
  Action +0x08 (obj+0x5c) int ComDir (0 Stop, 3 Right, 4 DownRight, 6 DownLeft, 7 Left)
  Action +0x10 (obj+0x64) int Data (Dig request / bridge material / DigFree data)
  Action +0x14 (obj+0x68) C4Object* Target; +0x18 (obj+0x6c) C4Object* Target2
  Action +0x40 (obj+0x94) BYTE t_attach
C4Object +0x098 C4Command* Command (list head; C4Command +0x10 Target, +0x14 int countdown, +0x18 Next; ClearPointers)
C4Object +0x09c BYTE Select (=0 in AssignDeath)
C4Object +0x0a0 int NoCollectDelay (=2 in ObjectComDrop; checked in SetOCF for OCF_Collection)
C4Object +0x0a4 int Menu (0 none, 1 construct, 2 bridge, 3 get, 6 activate; 0..11 valid) (ActivateMenu 0x422e60)
C4Object +0x0a8 int MenuSelect; +0x0ac int MenuData (ActivateMenu params)
C4Object +0x0b0 C4Shape Shape (0x2f4 bytes = 0xbd dwords copied from Def+0xf8)
  Shape +0x000 x; +0x004 y; +0x008 Wdt; +0x00c Hgt
  Shape +0x014 (obj+0xc4) int VtxNum
  Shape +0x018 (obj+0xc8) int VtxX[30]; +0x090 (obj+0x140) int VtxY[30] (CreateLine)
  Shape +0x180 (obj+0x230) int VtxFriction[30]
  Shape +0x1f8 (obj+0x2a8) int ContactCNAT; +0x1fc (obj+0x2ac) int ContactCount
  Shape +0x204 (obj+0x2b4) int VtxContactCNAT[30]
C4Object +0x3a4 BOOL MaskPut; +0x3a8 int MaskPutMotion
C4Object +0x3ac DWORD OCF
C4Object +0x3b0 int Base (-1 none)
C4Object +0x3b4 int Con (FullCon = 100000)
C4Object +0x3b8 int Mass
C4Object +0x3bc int Damage
C4Object +0x3c0 int Energy; +0x3c4 int MagicEnergy
C4Object +0x3c8 int Alive
C4Object +0x3cc int Breath
C4Object +0x3d0 int FirePhase (0..14)
C4Object +0x3d4 BYTE OnFire
C4Object +0x3d8 int InMat (-1 = MNone)
C4Object +0x3dc BYTE InLiquid; +0x3dd BYTE ?; +0x3de BYTE EntranceStatus
C4Object +0x3e0 C4Object* Contained
C4Object +0x3e4 C4ObjectList Contents (0xc bytes)
C4Object +0x3f0 C4IDList Component (0xf0 bytes = 30 ids + 30 counts, copied from Def+0x44c)
C4Object +0x4e0 int Color (0..3, ColorByOwner from Player Color)
C4Object +0x4e4 C4Facet BaseFace (0x14); +0x4f8 C4Facet TopFace (0x14)
C4Object +0x50c SURFACE cBitmap; +0x510 SURFACE cSolidMask
C4Object +0x514 BYTE Drawn[2] (per back-buffer page, index byte at 0x4932d4; 4.07-only dirty redraw)
C4Object +0x516 BYTE[4], +0x51a BYTE[4] (zeroed in ctor, unknown)
C4Object +0x51e BYTE status refresh flag (set by DoEnergy, menus, contents changes; cleared by 0x4200f0)
No id field in 4.07 C4Object (id is read as Def->id at Def+0x8).

## C4Action: ctor at 0x408810; layout above (obj+0x54 .. +0x97, ~0x44 bytes)

## C4ObjectList (0xc)
C4ObjectList +0x0 C4ObjectLink* First; +0x4 Last; +0x8 int Mass (Add/Remove/MassCount)
C4ObjectLink (0xc, operator new(0xc) in Add) +0x0 C4Object* Obj; +0x4 Prev; +0x8 Next
Add sorts by (Category & 0x1f) descending.
Static scratch C4ID[500] at 0x4960d8..0x4968a8 for GetListID/ListIDCount.

## C4Def (offsets used here)
C4Def +0x008 C4ID id; +0x00c char Name[]
C4Def +0x04c C4PhysicalInfo Physical
C4Def +0x0f8 C4Shape Shape (x +0xf8, y +0xfc, Wdt +0x100, Hgt +0x104)
C4Def +0x3ec Entrance rect (x,y,Wdt,Hgt); +0x3fc Collection rect
C4Def +0x41c SolidMask rect (x,y,Wdt,Hgt) +0x42c tx, +0x430 ty
C4Def +0x434 TopFace rect (x,y,Wdt,Hgt)
C4Def +0x44c C4IDList Component (0xf0)
C4Def +0x53c BurnTurnTo; +0x540 BuildTurnTo; +0x544 GrowthType; +0x54c CanBeBase
C4Def +0x554 Mass; +0x558 Value; +0x55c Exclusive; +0x560 Category; +0x564 Growth
C4Def +0x56c ContactIncinerate; +0x570 BlastIncinerate; +0x574 Constructable; +0x578 Grab/Pushable (2 = grab only)
C4Def +0x57c Carryable; +0x580 Rotateable; +0x584 Chopable; +0x588 Float; +0x58c ColorByOwner
C4Def +0x590 NoHorizontalMove; +0x594 BorderBound (1 sides, 2 top, 4 bottom); +0x59c CollectionLimit (bool in 4.07)
C4Def +0x5a0 GrabPutGet (1 put, 2 get); +0x5ac ContactFunctionCalls
C4Def +0x5e4 Line (1 power, 2 source, 3 drain); +0x5e8 LineConnect (1 pwr in, 2 pwr out, 4 liq out?, 8 liq in?, 0x40 pump)
C4Def +0x5ec NoBurnDecay; +0x5f0 IncompleteActivity; +0x5f4 Placement; +0x5f8 Prey; +0x610 AttractLightning
C4Def +0x77c SURFACE Bitmap[4]; +0x78c C4Facet MainFace[4] (stride 0x14)
C4Def +0x7e8 C4ActionDef* ActMap (stride 0x16c; +0xd8 Disabled, +0xdc DigFree)

## C4PhysicalInfo (from GetPhysical)
+0x00 Energy, +0x04 Breath, +0x08 Walk, +0x0c Jump, +0x20 Throw, +0x28 Fight, +0x2c Magic,
+0x38 CanDig, +0x3c CanConstruct, +0x40 CanChop, +0x48 CorrosionResist, +0x4c BreatheWater
C4ObjectInfo: +0x0c Name, +0x30 Rank, +0x54 Experience, +0x128 Physical (Physical.Breath at +0x12c... written at Info+300=0x12c), +0x1d8 InAction?, +0x1dc HasDied

## C4Shape (0x2f4, see above). C4Material stride 0x28c: +0x40 Density, +0x7c Incindiary, +0x80 Extinguisher, +0x84 Corrosive
Pixel -> material: (pix>=0x80) ? (pix&0x3f)/3 : -1. Liquid = density 25..49, solid >= 50.

## C4Player (array at 0x44d58c, stride 0x858)
+0x008 Name; +0x3ec Eliminated; +0x414 Wealth; +0x63c Knowledge (C4IDList); +0x72c Magic (C4IDList);
+0x834 LastComDownDouble; +0x850 BYTE redraw flag (set by 0x4286b0)
Player color table read at 0x44d984 + Owner*0x858 (i.e. +0x3f8 Color).

## Globals
0x0044c9a0 Game (this for ClearPointers 0x4106f0, CreateObject 0x410870, CreateObjectConstruction 0x410920, AtObject 0x4111e0, OverlapObject 0x411260, FindObject 0x411330)
0x0044d580 Game.Defs (C4DefList; ID2Def 0x40e7a0)
0x0044d584 Game.Material (C4MaterialMap: +0 Num, +4 Map at 0x44d588)
0x0044d58c Game.Players[] (stride 0x858)
0x00450abc Game.Rank (C4RankSystem)
0x0044c798 OSTR (sprintf buffer)
0x0044b7b0 Tick10, 0x0044b7b4 Tick35, 0x0044b7b8 FrameCounter (Tick255 use), 0x0044b7c8 Tick3, 0x0044b7cc Tick5
0x0044cdfc Config.Sound.RXMusic; 0x0044cdf0, 0x0044cdec config message toggles
0x0047d9a0 rule: ConstructionNeedsMaterial; 0x0047d9a4 rule: mass-relative pushing; 0x0047d9ac flag gating structure snow-dig
0x0048380c GBackWdt; 0x004837b0 GBackHgt
0x00445f94 MVehic; 0x00445f9c MWater; 0x00445fa0 MSnow; 0x00445fa4 MEarth; 0x00445fa8 material used for METL bridges (probably MGranite)
0x00494370 HitSpeed4, 0x494374 HitSpeed1, 0x494378 HitSpeed2, 0x49437c HitSpeed3, 0x494380 GravAccel, 0x494384 FFriction, 0x49438c FixFullCircle, 0x494390 FixHalfCircle
0x00494398 C4Group MusicFile (global, static ctor 0x41fba0, atexit dtor 0x41fbc0); 0x004960d0 BOOL MusicSystem fPlaying
0x004932d4 BYTE current back-buffer page index
0x0044c98c int PutSolidMask counter

## Callees outside the range identified from call order (for propagation)
0x41ebb0 RedirectForce; 0x412a00 GBackPix; 0x412ae0 SBackPix; 0x412c00 Landscape.CheckInstability;
0x413070 Landscape.DigFree; 0x4131b0 DigFreeRect; 0x413210 DigFreeMat; 0x4137d0 PixCol2Mat; 0x41e4a0 C4MaterialMap::Get;
0x40efd0 Smoke; 0x40ef90 BubbleOut; 0x4146b0 Landscape.Incinerate; 0x40f050 Explosion; 0x40c0c0 CreateConstructionSite; Splash (named);
0x408810 C4Action::C4Action; 0x408860 C4Object::SetAction; 0x408a60 SetActionByName; 0x408b00 SetDir; 0x408b50 GetProcedure;
0x408b80 NoAttachAction; 0x408c30 C4Object::ContactAction; 0x409470 C4Object::ExecAction; 0x40a9c0 ClearCommands; 0x40aae0 SetCommand;
0x40b700 ExecuteCommand; 0x40d850 PlayerObjectCommand; 0x40e7a0 C4DefList::ID2Def;
0x41c0c0 C4Id(str); 0x41c0f0 GetC4IdText; 0x41c130 C4IDList::C4IDList; 0x41c150 C4IDList::GetID; 0x41c180 GetCount; 0x41c1a0 SetCount; 0x41c2f0 GetID(defs,category,index);
0x41a690 GameMsgObject; 0x405c70 LoadResStr; 0x405cc0 Max; 0x405cd0 Min; 0x405d80 ForLine; 0x406310 SAppend; 0x406bd0 EraseFile;
0x40be20 Config.AtExePath; 0x40be50 Config.AtTempPath; 0x405bc0 PlayMidi; 0x405c40 StopMidi; 0x4034e0 C4Group::C4Group;
0x405860 C4Group::EntryCount; 0x4044f0 C4Group::ResetSearch; 0x405450 C4Group::FindNextEntry; 0x40f220 SafeRandom;
0x4286e0 ValidPlr; 0x428710 Hostile; 0x4286b0 set Player redraw flag; 0x428400 C4Player::DoWealth; 0x428300 C4Player::Sell2Home; 0x427050 C4Player::ClearPointers;
0x429130 C4RankSystem::GetRankName; 0x429190 C4RankSystem::Experience; 0x41d580 C4ObjectInfo::Promote;
0x42bae0 C4Object::Call; 0x42c050 C4Shape::Attach; 0x42c5c0 C4Shape::ContactCheck; 0x42bd70 C4Shape::Rotate; 0x42be40 Stretch; 0x42bf20 Jolt;
0x42d220 SoundEffect; 0x4018b0 LockSurface; 0x401950 UnLockSurface; 0x401570 CreateSurface; 0x401630 DestroySurface; 0x401960 GetSurfaceSize;
0x401690 WipeSurface; 0x401a60 Blit; 0x401b20 BlitRotate; 0x4078f0 DrawBox; 0x401f60 C4Facet::Set
0x426ab0 InitInEarth, 0x426b40 InitVegetation, 0x426be0 InitAnimals (callers of the placement functions; next range)
0x435270 empty function (called at end of ~C4Object and from 0x40b700; trivial dtor stub)

## Vtables
None used in this range (C4Object has no virtual methods in 4.07).
