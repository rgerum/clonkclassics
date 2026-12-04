/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* The player menus and the status panel below each viewport */

/* 4.07: menus are not objects. A menu is an integer id in the cursor
   object (C4Object::Menu, MenuSelection, MenuData; see C4Object.h), and
   C4Menu only has two cdecl functions that work on that object. The
   panel below each viewport (C4Viewport::fctPanel) shows the open menu of
   the player's cursor, or the player status when there is none; it is
   redrawn by DrawPlayerMenu, which dispatches to the DrawMenu* functions.
   The menu texts appear as player messages (GameMsgPlayer).

   All drawing helpers draw to the current target surface (lpBack in
   StdDDraw.h, set to the panel surface by DrawPlayerMenu) at the given
   rect; most of them are 4.07-only precursors of Planet's C4Menu and
   C4Viewport::DrawCursorInfo code. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>
#include <C4Id.h>

// Menu ids (C4Object::Menu)
const int C4MN_None         =  0, // panel shows the player status
          C4MN_Construction =  1, // MenuData: category
          C4MN_Bridge       =  2,
          C4MN_Take         =  3, // Get from the grabbed object (Action.Target)
          C4MN_Buy          =  4,
          C4MN_Sell         =  5,
          C4MN_Activate     =  6,
          C4MN_Main         =  7,
          C4MN_Hostility    =  8,
          C4MN_Surrender    =  9,
          // 10: no menu with this id is handled anywhere (4.07?)
          C4MN_Magic        = 11,
          C4MN_Max          = 11;

// Menu symbols (DrawMenuSymbol): the menu ids, plus
const int C4MS_Object   =  0, // the object's picture
          C4MS_Contents = 10; // a container with contents

class C4Menu
  {
  public:
    // Moves cObj's MenuSelection by iChange within the menu's item count
    // 4.07: 0x40caf0
    static BOOL MoveSelection(C4Object *cObj, int iChange);
    // byCom 0x32/0x33 (Com2MenuCom left/right) move, 0x35 closes (C4Object::CloseMenu)
    // 4.07: 0x40ccb0
    static void Control(C4Object *cObj, BYTE byCom);
  };

// Shadowed text clipped to the rect; iAlign 0 left, 1 centered, 2 right
// 4.07: 0x414760
void DrawTextClipped(const char *szText, int iX, int iY, int iWdt, int iHgt, int iAlign, BYTE byCol);
// A symbol (phase iPhase of fctSymbol) with "%s%d" of iValue ('+' if fSign and not negative)
// 4.07: 0x414820
void DrawFacetValue(C4Facet &fctSymbol, int iPhase, int iValue, int iX, int iY, int iWdt, int iHgt, BYTE byCol, BOOL fSign);
// A scrolled row of iPhases phases of fctPhases, iSelection framed
// 4.07: 0x4148e0
void DrawMenuFacetPhases(C4Facet &fctPhases, int iPhases, int iSelection, int iX, int iY, int iWdt, int iHgt);
// Hostility menu row: flags of all players, hostility marks as seen by iPlr
// 4.07: 0x4149f0
void DrawMenuPlayerList(int iPlr, int iSelection, int iX, int iY, int iWdt, int iHgt);
// Def picture (PictureRect, else MainFace[iColor]); framed if fSelected
// 4.07: 0x414bb0
void DrawDefPicture(C4ID idDef, int iColor, int iX, int iY, int iWdt, int iHgt, BOOL fSelected);
// 4.07: 0x414cb0
void DrawObjectPicture(C4Object *cObj, int iX, int iY, int iWdt, int iHgt, BOOL fSelected);
// fControl: drawn next to a control key (contained controls), with the arrow beside the symbol (4.07?)
// 4.07: 0x415110
void DrawMenuSymbol(int iSymbol, int iX, int iY, int iWdt, int iHgt, int iOwner, C4Object *cObj, BOOL fControl);
// Name, flag with crew count, wealth, score
// 4.07: 0x4155e0
void DrawPlayerInfo(C4Player *pPlr, int iX, int iY, int iWdt, int iHgt);
// Rank, picture, container, captain mark and name
// 4.07: 0x4157b0
void DrawCursorTitle(C4Object *cObj, int iX, int iY, int iWdt, int iHgt);
// The keys a contained clonk can use on its container
// 4.07: 0x4159d0
void DrawContainedControls(C4Object *cObj, int iX, int iY, int iWdt, int iHgt);
// Contents, magic energy, contained controls (Config option)
// 4.07: 0x415c80
void DrawCursorContents(C4Object *cObj, int iX, int iY, int iWdt, int iHgt);
// Energy relative to the physical maximum
// 4.07: 0x415db0
void DrawEnergyBar(C4Object *cObj, int iX, int iY, int iWdt, int iHgt);
// Title, energy bar and contents of the cursor
// 4.07: 0x415e20
void DrawCursorInfo(C4Object *cObj, int iX, int iY, int iWdt, int iHgt);
// Caster picture and magic energy
// 4.07: 0x415ee0
void DrawMagicCaster(C4Object *cObj, int iX, int iY, int iWdt, int iHgt);
// 4.07: 0x415f80
void DrawPlayerEliminated(int iPlr, int iX, int iY, int iWdt, int iHgt);
// Control facet (keyboard set or gamepad) and player name
// 4.07: 0x416060
void DrawPlayerStartup(int iPlr, int iX, int iY, int iWdt, int iHgt);
// Key background (pressed if fPressed), command symbol iCom, key name
// 4.07: 0x416170
void DrawControlKey(int iCom, const char *szKeyName, BOOL fPressed, int iX, int iY, int iWdt, int iHgt);
// Player info and cursor info (menu C4MN_None)
// 4.07: 0x416560
void DrawPlayerStatus(int iPlr, int iX, int iY, int iWdt, int iHgt);
// 4.07: 0x416640
void DrawMenuBridge(int iPlr, int iSelection, int iX, int iY, int iWdt, int iHgt);
// 4.07: 0x416740
void DrawMenuMain(int iPlr, int iSelection, int iX, int iY, int iWdt, int iHgt);
// 4.07: 0x416880
void DrawMenuSurrender(int iPlr, int iSelection, int iX, int iY, int iWdt, int iHgt);
// 4.07: 0x416990
void DrawMenuHostility(int iPlr, int iSelection, int iX, int iY, int iWdt, int iHgt);
// The Component list of a def with counts
// 4.07: 0x416ad0
void DrawDefComponents(C4ID idDef, int iX, int iY, int iWdt, int iHgt);
// Player Knowledge of category dwCategory
// 4.07: 0x416c20
void DrawMenuConstruction(int iPlr, int iSelection, DWORD dwCategory, int iX, int iY, int iWdt, int iHgt);
// Player Magic; pCaster is the cursor or its container
// 4.07: 0x416e90
void DrawMenuMagic(int iPlr, C4Object *pCaster, int iSelection, int iX, int iY, int iWdt, int iHgt);
// HomeBaseMaterial of the base owner iBasePlr
// 4.07: 0x4170d0
void DrawMenuBuy(int iPlr, int iBasePlr, int iSelection, int iX, int iY, int iWdt, int iHgt);
// Contents of pBase
// 4.07: 0x417330
void DrawMenuSell(int iPlr, C4Object *pBase, int iSelection, int iX, int iY, int iWdt, int iHgt);
// Contents of pTarget (the grabbed object)
// 4.07: 0x417520
void DrawMenuTake(int iPlr, C4Object *cObj, C4Object *pTarget, int iSelection, int iX, int iY, int iWdt, int iHgt);
// Contents of pTarget (the container)
// 4.07: 0x417700
void DrawMenuActivate(int iPlr, C4Object *cObj, C4Object *pTarget, int iSelection, int iX, int iY, int iWdt, int iHgt);
// Redraws the panel of player iPlr's viewport (eliminated, startup, menu or status)
// 4.07: 0x4178e0
void DrawPlayerMenu(int iPlr);
