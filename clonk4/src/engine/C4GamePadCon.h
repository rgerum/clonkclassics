/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Gamepad control */

/* 4.07: Game.GamePadCon[4] (Game+0x36d60, 0x483700), one per gamepad. Each
   polls its joystick with StdGetJoyPos and turns axis and button changes
   into C4Player::InCom calls. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

const int C4MaxGamePad = 4;

// 4.07: sizeof 0x28
class C4GamePadControl
  {
  public:
    C4GamePadControl(); // 4.07: 0x411c20
  public:
    BOOL Status;        // +0x00
    int32_t Player;     // +0x04 (-1)
    int32_t GamePad;    // +0x08 joystick index
    DWORD X,Y;          // +0x0c, +0x10 axis positions (0..255; 0x80 is the centre)
    DWORD Buttons;      // +0x14
    DWORD LastX,LastY;  // +0x18, +0x1c
    DWORD LastButtons;  // +0x20
    BOOL CallOkay;      // +0x24 result of the last StdGetJoyPos
  public:
    BOOL Initialize(int iPlayer, int iGamePad); // 4.07: 0x411c50
    void Execute(); // 4.07: 0x411c70 (skipped while Game.Replay)
  };

// The COM sent for each control index when its configured button is pressed
// (Config.Gamepad[][i] is the button for control i): {30,32,31,5,3,6,1,4,2,60}
extern const BYTE GamePadCon2Com[C4MaxKey]; // 4.07: 0x445f88
