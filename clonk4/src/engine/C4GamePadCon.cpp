/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Gamepad control */

/* 4.07: polls the joystick with StdGetJoyPos and turns axis movements and
   newly pressed buttons into C4Player::InCom calls. GamePadCon2Com is
   defined in C4Globals.cpp. */

#include <C4Include.h>
#include <StdJoystick.h>

const int MaxGamePadButton=10;

// 4.07: 0x411c20
C4GamePadControl::C4GamePadControl()
  {
  Status=FALSE;
  Player=-1;
  GamePad=0;
  Buttons=Y=X=0;
  LastButtons=LastY=LastX=0;
  CallOkay=FALSE;
  }

// 4.07: 0x411c50
BOOL C4GamePadControl::Initialize(int iPlayer, int iGamePad)
  {
  Player=iPlayer;
  Status=TRUE;
  GamePad=iGamePad;
  return TRUE;
  }

// 4.07: 0x411c70
void C4GamePadControl::Execute()
  {
  // Not active, or replaying
  if (!Status || Game.Replay) return;
  // Get gamepad input
  CallOkay = StdGetJoyPos( GamePad, X, Y, Buttons );
  // Evaluate changes and pass single controls
  if (CallOkay)
    {
    if (X != LastX)
      {
      if (X < 0x80) C4Player::InCom(Player,COM_Left,6);
      if (X > 0x80) C4Player::InCom(Player,COM_Right,8);
      }
    if (Y != LastY)
      {
      if (Y < 0x80) C4Player::InCom(Player,COM_Up,4);
      if (Y > 0x80) C4Player::InCom(Player,COM_Down,7);
      }
    for (int iButton=0; iButton<MaxGamePadButton; iButton++)
      if ( (Buttons & (1<<iButton)) && !(LastButtons & (1<<iButton)) )
        // 4.07 bug: every pad uses the button assignment of the first set
        // (Config.Gamepad[0]); Pad2Key1.. are loaded but never read
        for (int iCtrl=0; iCtrl<C4MaxKey; iCtrl++)
          if (Game.Config.Gamepad[0][iCtrl]-1==iButton)
            C4Player::InCom(Player,GamePadCon2Com[iCtrl],iCtrl);
    LastX=X; LastY=Y; LastButtons=Buttons;
    }
  }
