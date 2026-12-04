/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Simple joystick handling */

/* 4.07: only StdGetJoyPos, always the extended joyGetPosEx (flags 0x183).
   Port: implemented with SDL game controllers. */

#pragma once

#include <Platform.h>

// 4.07: 0x408620
BOOL StdGetJoyPos(int id, DWORD &dwXPos, DWORD &dwYPos, DWORD &dwButtons);
