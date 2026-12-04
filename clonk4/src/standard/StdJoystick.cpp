/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Simple joystick handling */

/* Port: joyGetPosEx is replaced by PlatformJoyGetPos (SDL joysticks,
   src/platform/SdlEvents.cpp). */

#include <Standard.h>
#include <StdJoystick.h>
#include <PlatformSystem.h>

// 4.07: 0x408620
BOOL StdGetJoyPos(int id, DWORD &dwXPos, DWORD &dwYPos, DWORD &dwButtons)
  {
  // Port: JOYINFOEX joy; joy.dwSize=sizeof(joy) (0x34);
  // joy.dwFlags=JOY_RETURNX|JOY_RETURNY|JOY_RETURNBUTTONS|JOY_RETURNCENTERED (0x183);
  // if (joyGetPosEx(id,&joy)!=JOYERR_NOERROR) return FALSE;
  DWORD dwX,dwY,dwB;
  if (!PlatformJoyGetPos(id,dwX,dwY,dwB)) return FALSE;
  dwXPos=dwX;
  dwYPos=dwY;
  dwButtons=dwB;
  return TRUE;
  }
