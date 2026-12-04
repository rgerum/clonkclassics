/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Lots of constants */

/* 4.07: the limits shared by several subsystems. Most of them size fixed
   arrays; the 4.07 engine has no dynamic lists for players, messages,
   particles or mass movers. Constants that only one subsystem uses live in
   that subsystem's header. */

#pragma once

#include <Standard.h>

//============================= Main =====================================================

const int C4MaxNameList   =  10,
          C4MaxName       =  30,
          C4MaxComment    = 100,
          C4MaxDefString  = 100,
          C4MaxTitle      = 512,
          C4MaxColor      =   4, // 4.07: C4Def::Bitmap[4], C4Def::MainFace[4]
          C4MaxKeyboardSet=   4, // 4.07: Config.Keyboard[4][10]
          C4MaxKey        =  10;

const int C4M_MaxName     = 15,
          C4M_MaxDefName  = 2*C4M_MaxName+1,
          C4M_ColsPerMat  = 3;

const int C4MaxMaterial   = 21; // 4.07: DigMatCount[21], MatCount[21] (cleared as 0x15 dwords)

const int C4S_MaxPlayer   = 4;
const int C4MaxPlayer     = C4S_MaxPlayer; // 4.07: Game.Players[4]; ValidPlr checks 0..3

const int C4D_MaxName     = C4MaxName,
          C4D_MaxVertex   = 30,
          C4D_MaxIDLen    = C4D_MaxName;

const int C4MaxViewport   = C4MaxPlayer; // 4.07: one viewport per player at most (ViewportCount 0..4)

const int C4P_Control_None      = -1,
          C4P_Control_Keyboard1 =  0,
          C4P_Control_Keyboard2 =  1,
          C4P_Control_Keyboard3 =  2,
          C4P_Control_Keyboard4 =  3,
          C4P_Control_GamePad1  =  4; // 4.07: Control 4..7 are the four gamepads

//============================= Object Character Flags ====================================
// 4.07 uses Planet's bit values (Entrance 0x800, HitSpeed3 0x2000, HitSpeed4 0x10000
// are confirmed by the decompile); bits 4.07 never sets are kept for reference.

const DWORD OCF_None=0,
            OCF_All=~OCF_None,
            OCF_Normal=1,
            OCF_Construct=1<<1,
            OCF_Grab=1<<2,
            OCF_Carryable=1<<3,
            OCF_OnFire=1<<4,
            OCF_HitSpeed1=1<<5,
            OCF_FullCon=1<<6,
            OCF_Inflammable=1<<7,
            OCF_Chop=1<<8,
            OCF_Rotate=1<<9,
            OCF_Exclusive=1<<10,
            OCF_Entrance=1<<11,
            OCF_HitSpeed2=1<<12,
            OCF_HitSpeed3=1<<13,
            OCF_Collection=1<<14,
            OCF_Living=1<<15,
            OCF_HitSpeed4=1<<16,
            OCF_FightReady=1<<17,
            OCF_LineConstruct=1<<18,
            OCF_Prey=1<<19,
            OCF_AttractLightning=1<<20,
            OCF_NotContained=1<<21,
            OCF_CrewMember=1<<22,
            OCF_Edible=1<<23,
            OCF_InLiquid=1<<24,
            OCF_InSolid=1<<25,
            OCF_InFree=1<<26,
            OCF_Available=1<<27,
            OCF_PowerConsumer=1<<28,
            OCF_PowerSupply=1<<29,
            OCF_Container=1<<30;

//================================== Contact / Attachment ==============================================

const BYTE CNAT_None=0,CNAT_Left=1,CNAT_Right=2,
           CNAT_Top=4,CNAT_Bottom=8,CNAT_Center=16;

//=================================== Owners ==============================================

const int NO_OWNER         = -1,
          ANY_OWNER        = -2;

//=================================== Versions =========================================

const int C4PVer1=0, C4PVer2=9; // C4Player.c4b
const int C4OVer1=0, C4OVer2=7; // *.c4o
const int C4XVer1=4, C4XVer2=0, C4XVer3=7; // 4.07?: the engine version CheckEngineVersion compares with

const int FullCon = 100000;

//============================= Controls (see C4ObjectCom.h) =============================
// Owned by the ObjectCom/Command package. 4.07 has Planet's COM codes for
// movement and cursor (ComName 0x40c140, C4Player::DirectCom 0x40da20) but
// no Special/Special2 keys, other menu codes (Com2MenuCom 0x40d9d0,
// C4Menu::Control 0x40ccb0) and the player menu at 0x3c.

// The double click delay in frames. 4.07: an initialized global int, read from
// memory by C4Player::InCom and ExecuteControl (Planet: const int).
extern int C4DoubleClick; // 4.07: 0x445c28 (= 10)

// Key index within a keyboard set (Config.Keyboard[set][CON_*], Con2Com).
const int CON_CursorLeft   = 0,
          CON_CursorToggle = 1,
          CON_CursorRight  = 2,
          CON_Throw        = 3,
          CON_Up           = 4,
          CON_Dig          = 5,
          CON_Left         = 6,
          CON_Down         = 7,
          CON_Right        = 8,
          CON_Menu         = 9;

const BYTE COM_Single = 64,
           COM_Double = 128;

const BYTE COM_None   = 0;
const BYTE COM_Left   = 1,
           COM_Right  = 2,
           COM_Up     = 3,
           COM_Down   = 4,
           COM_Throw  = 5,
           COM_Dig    = 6,

           COM_Left_S  = COM_Left  | COM_Single,
           COM_Right_S = COM_Right | COM_Single,
           COM_Up_S    = COM_Up    | COM_Single,
           COM_Down_S  = COM_Down  | COM_Single,
           COM_Throw_S = COM_Throw | COM_Single,
           COM_Dig_S   = COM_Dig   | COM_Single,

           COM_Left_D  = COM_Left  | COM_Double,
           COM_Right_D = COM_Right | COM_Double,
           COM_Up_D    = COM_Up    | COM_Double,
           COM_Down_D  = COM_Down  | COM_Double,
           COM_Throw_D = COM_Throw | COM_Double,
           COM_Dig_D   = COM_Dig   | COM_Double;

const BYTE COM_CursorLeft   = 30,
           COM_CursorRight  = 31,
           COM_CursorToggle = 32;

const BYTE COM_CursorToggle_D = COM_CursorToggle | COM_Double; // 0xa0: select all crew

// 4.07: menu codes (Planet: MenuLeft 52, MenuRight 53, MenuEnter 37, MenuClose 39)
const BYTE COM_MenuLeft  = 0x32, // previous item (from Left and Throw)
           COM_MenuRight = 0x33, // next item (from Right and Dig)
           COM_MenuEnter = 0x34, // select (from Up)
           COM_MenuClose = 0x35; // close (from Down)

const BYTE COM_PlayerMenu = 0x3c; // 4.07: opens the main menu (menu 7); Planet 36

// ComDir: the eight directions clockwise from COMD_Up (C4Action::ComDir).
// Planet defines these in C4Object.h; same values and #define form in 4.07.
#define COMD_None      0
#define COMD_Stop      0
#define COMD_Up        1
#define COMD_UpRight   2
#define COMD_Right     3
#define COMD_DownRight 4
#define COMD_Down      5
#define COMD_DownLeft  6
#define COMD_Left      7
#define COMD_UpLeft    8

#define DIR_None  0
#define DIR_Left  0
#define DIR_Right 1
