# Structs and globals inferred from 0x004067b0-0x0040e8f0

## Globals
- `Game` (C4Game) at 0x0044c9a0. Its constructor is 0x0040f410. Config is its first member, which is why `this`=0x44c9a0 is passed both to C4Config::Load and to Game methods (0x410870 CreateObject, 0x4108c0, 0x410920 CreateObjectConstruction, 0x411260 OverlapObject, 0x411900 script/record).
  - Game+0x0000 `C4Config Config` (sizeof 0xbe0, from the ZeroMem in 0x40b8f0)
  - Game+0x0be0 (0x44d580) `C4DefList Defs`: a single `C4Def *FirstDef`
  - Game+0x0be4 (0x44d584) `C4MaterialMap Material`: +0 int Num (0x44d584), +4 Map* (0x44d588), entry stride 0x28c, +0x40 Density (liquid 25..49)
  - Game+0x0bec (0x44d58c) `C4Player Players[4]`, stride 0x858 (eh-vector ctor, 4 x 0x858)
  - Game+0x21708 (0x46e0a8): object with int Count at +0 and 3000 entries of 16 bytes. Probably the PXS system (ctor 0x40e8f0).
- `AtPathFilename` char[] at 0x0044b5a8 (C4Config::AtExePath/AtTempPath/AtLogPath)
- `OSTR` sprintf buffer at 0x0044c798
- Player count (int) at 0x004837a4
- Recording flag at 0x0047fa7c (when set, "PlayerInCom(%d,%d);" is written)
- `C4DoubleClick` at 0x00445c28; con2com table (10 bytes) at 0x00445c30
- Movement constants: GravAccel 0x00494380, FloatAccel 0x00494364, FloatFriction 0x00494388
- Command flag 0x0044b7c4 (MoveTo swim case) and 0x0044b7cc (Exit is disabled when it is non-zero). Meaning unknown.
- StdDDraw globals (in 4.07 these are free functions, not CStdDDraw members):
  - ClipX1 0x004458cc, ClipX2 0x004458d0, ClipY1 0x004458d4, ClipY2 0x004458d8 (defaults INT_MIN/INT_MAX)
  - Pattern 0x0044b598, PatWdtMod 0x0044b350, PatHgtMod 0x0044b35c, PatWdt 0x0044b364
  - GLSBuffer 0x0044b59c (LockSurfaceGlobal)
  - Back surface (DrawPolygon/TextOut target) 0x0044ace4. DirectDraw object 0x0044ace0, font HGDIOBJ 0x0044ace8, palette object 0x0044acd4 (see 0x402310/0x4023a0)
  - Polygon static edge buffer 0x0044b368 (20 edges x 0x1c)
  - Cached text height 0x004458dc (measured from "X" at 0x4458e0)
- GetWorkingDirectory static buffer 0x0044b148 (0x200)

## C4Config (sizeof 0xbe0, at Game+0)
- +0x000 char UserName[0x33]
- +0x033 char RegCode[0xb]
- +0x03e char AddOnRegCodes[0x1f5]
- +0x233 char MissionPasswords[0x1f5] (the only value C4Config::Save writes)
- +0x428 char Language[3] (default value from 0x445ba4)
- +0x42c int Resolution; +0x430 int ResX; +0x434 int ResY (0:320x200, 1:640x480, 2:800x600, 3:1024x768)
- +0x438 MergeSplitscreens, +0x43c TrackProjectiles, +0x440 ShowEnergyShortage, +0x444 ShowBaseCommandOptions, +0x448 AnnounceDeath, +0x44c AnnounceStuck, +0x450 AnnounceNoEntrance
- +0x454 RXSound, +0x458 RXSoundLoops, +0x45c RXMusic, +0x460 RXSpeech, +0x464 RXSubtitles
- +0x468 char RXFontName[0x65] (default "MS Sans Serif"); +0x4d0 int RXFontSize (default 10)
- +0x4d4 WORD Keyboard[4][10] (Kbd%dKey%d; defaults at 0x445980; global 0x44ce74)
- +0x524 int Gamepad[4][10] (Pad%dKey%d; defaults at 0x4459d0)
- +0x5c4 LargeSkyDefs, +0x5c8 ColorAnimation, +0x5cc int (=25), +0x5d0 Smoke, +0x5d4 EnableAbort, +0x5d8 DebugMode
- +0x5dc char ExePath[0x201] (0x44cf7c), +0x7dd char TempPath[0x201] (0x44d17d), +0x9de char LogPath[0x201] (0x44d37e)
- Registry root "Software\RedWolf Design\Clonk 4\" with sections General/Graphics/Sound/Controls

## C4Player (stride 0x858, Players[0] at 0x44d58c)
- +0x008 char Name[] (0x44d594)
- +0x3e8 int Number
- +0x3ec int Eliminated (0x44d978)
- +0x3fc int Control (keyboard set; 0x44d988)
- +0x414 int Wealth (0x44d9a0)
- +0x440 C4IDList HomeBaseMaterial (0x44d9cc)
- +0x62c C4ObjectList Crew: +0 First (0x44dbb8), +4 Last (0x44dbbc). C4ObjectLink: +0 Obj, +4 Prev, +8 Next
- +0x63c ID list used by menu type 1 (likely Knowledge), +0x72c ID list used by menu type 0xb
- +0x81c C4Object *Cursor (0x44dda8)
- +0x824 int SelectFlash, +0x828 int CursorFlash
- +0x82c BYTE LastCom, +0x830 int LastComDel, +0x834 int LastComDownDouble
- +0x838 BYTE CursorSelection, +0x839 BYTE CursorToggled
- +0x83c int ShowStartup (cleared on control)
- +0x848 int, +0x84c int: a timer added in 4.07. InCom sets them to iData and 10, and ExecuteControl counts them down.

## C4Object (field offsets used here)
- +0x00 char Status; +0x04 C4Def *Def; +0x0c int Owner; +0x14 C4ObjectInfo *Info (Info+0x1e0 ControlCount)
- +0x1c flags/category (bit 2 is tested in Build)
- +0x20 BYTE Mobile; +0x24 int x; +0x28 int y; +0x30 FIXED fix_x; +0x34 FIXED fix_y
- +0x3c FIXED xdir; +0x40 ydir; +0x44 rdir; +0x50 BYTE t_contact (CNAT_Bottom=8)
- +0x54 C4Action Action (see below)
- +0x98 C4Command *Command (linked list head); +0x9c BYTE Select; +0xa0 int NoCollectDelay
- +0xa4 int Menu (4.07 menu type 1..11, 0=no menu); +0xa8 int MenuSelection; +0xac int MenuData
- +0xb4 int, used as a y offset in the command code. Probably Shape.y.
- +0x3ac DWORD OCF (0x800 Entrance, 0x2000 HitSpeed3, 0x10000 HitSpeed4); +0x3b0 int Base; +0x3b4 int Con (FullCon 100000)
- +0x3dc BYTE InLiquid; +0x3dd BYTE (checked on an Enter target, entrance-related); +0x3e0 C4Object *Contained; +0x3e4 C4ObjectList Contents
- +0x4e0 int Color; +0x51e BYTE redraw/update flag (set on menu or command change)

## C4Action (embedded at C4Object+0x54; ctor 0x408810)
- +0x00 Act (-1 = ActIdle), +0x04 Dir, +0x08 ComDir, +0x0c Time, +0x10 Data, +0x14 Target, +0x18 Target2, +0x1c Phase, +0x20 PhaseDelay
- +0x24 C4Facet Facet (5 dwords: Surface,X,Y,Wdt,Hgt), +0x38 FacetX, +0x3c FacetY, +0x40 char Name[] (4.07 places Name last; there is no t_attach)

## C4ActionDef (stride 0x16c in Def->ActMap)
- +0x00 Name; +0x1f ProcedureName (resolved by 0x40dd40); +0x40 Procedure; +0x44 Directions
- +0x98 Facet x, +0x9c y, +0xa0 Wdt, +0xa4 Hgt, +0xa8 tx, +0xac ty
- +0xb4 StartCall[]; +0xd4 NoOtherAction; +0xd8 Disabled; +0xe4 Sound[]
- DFA ids match Planet (WALK 0, FLIGHT 1, SCALE 3, HANGLE 4, DIG 5, SWIM 6, PUSH 10, CHOP 11, FLOAT 13). The procedure name table at 0x445cd8 has 17 entries (WALK..CONNECT).

## C4DefCore (sizeof 0x774 = 1908, read raw from C4DefCore.c4b)
- +0x000 int =1, +0x004 int =6 (header or version fields set in Default), +0x008 C4ID id, +0x00c char Name[] ("New Definition")
- +0x100 Shape.Wdt, +0x104 Shape.Hgt; +0x2f8 int = -1 (Default)
- +0x44c member constructed by 0x41c130 (ID list, probably Component)
- +0x550 CrewMember; +0x558 Value; +0x560 DWORD Category; +0x574 Constructable; +0x57c (checked in Exit); +0x588 Float
- +0x5d2 char ColorByMaterial[]; +0x5f0 IncompleteActivity
- +0x600/+0x604/+0x608 rC4XVer1/2/3 (CheckEngineVersion)
- Def+0x400/+0x404: entrance-related values used in Exit

## C4Def (sizeof 0x814, from operator new in C4DefList::Load)
- +0x000 C4DefCore
- +0x774 HBITMAP Picture, +0x778 HBITMAP Image (freed via 0x403340)
- +0x77c SURFACE Bitmap[4] (C4MaxColor=4), +0x78c C4Facet MainFace[4] (stride 0x14)
- +0x7dc char *Script, +0x7e0 char *Desc, +0x7e4 int ActNum, +0x7e8 C4ActionDef *ActMap, +0x7ec BYTE (cleared in ctor)
- +0x80c C4Def *Next, +0x810 int (cleared in ctor)

## C4Command (sizeof 0x1c, operator new(0x1c) in AddCommand)
- +0x00 int Command (4.07 ids are 0-based: 0 Follow, 1 MoveTo, 2 Enter, 3 Exit, 4 Grab, 5 Build, 6 Throw, 7 Chop, 8 UnGrab, 9 Jump, 10 Wait)
- +0x04 BYTE Evaluated; +0x08 int Tx; +0x0c int Ty; +0x10 C4Object *Target; +0x14 int Timer (counted down, finishes at 0); +0x18 C4Command *Next

## CStdFile (sizeof >= 0x1218)
- +0x0000 BOOL Status; +0x0004 FILE *hFile; +0x0008 gzFile hgzFile; +0x000c BYTE Buffer[0x1000]
- +0x100c int BufferLoad; +0x1010 int BufferPtr; +0x1014 BOOL ModeWrite; +0x1018 char Name[0x200]

## Polygon edge (DrawPolygon, 0x1c bytes)
- +0x00 top, +0x04 bottom, +0x08 x (16.16), +0x0c dx, +0x10 w, +0x14 prev, +0x18 next

## C4Shape (ReduceLineSegments)
- +0x14 int VtxNum, +0x18 int VtxX[], +0x88 int VtxY[] (so at most 0x1c = 28 vertices)

## Helpers called from this range (Standard.cpp and other code outside the range, not CRT)
- 0x406070 SLen, 0x406090 SCopy(src,dst), 0x4060c0 SCopy(src,dst,max), 0x406140 SCopyUntil, 0x406180 SEqual, 0x4061c0 SEqualUntil, 0x4062a0 SCharPos, 0x4062d0 SCharLastPos, 0x406310 SAppend, 0x4063d0 SReplaceChar, 0x406400 SCapitalize, 0x406420 SSearch
- 0x405c70 LoadResStr, 0x405cc0 Max, 0x405cd0 Min, 0x405ce0 Toggle, 0x405d20 ZeroMem, 0x405d40 MemCopy, 0x405d80 ForLine
- 0x4018b0 LockSurface, 0x401950 UnLockSurface, 0x401630 DestroySurface, 0x401f60 C4Facet::Set
- 0x402310 GDI TextExtent of one line (GetTextExtentPoint32), 0x4023a0 GDI TextOut of one line (ExtTextOut)
- 0x412a00 GBackPix/GetPix, 0x413570 DrawMaterialRect, 0x41e4a0 C4MaterialMap::Get, 0x42d220 SoundEffect, 0x42bae0 C4Object::Call (script)
- 0x4286e0 ValidPlr, 0x428710 Hostile, 0x428300 C4Player::Sell2Home, 0x428400 C4Player::DoWealth, 0x428470 C4Player::SetViewMode
- 0x420cf0 C4Object::SetOCF, 0x4200e0 C4Object::UpdateFace, 0x4230a0 C4Object::GetPhysical
- 0x423230 ObjectActionJump, 0x4236c0 ObjectActionCornerScale, 0x4237e0 ObjectComStop, 0x424b70 ObjectComCancelAttach
