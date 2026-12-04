/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Object motion, collision, friction */

/* 4.07: Planet has no C4Movement.h; its C4Movement.cpp keeps these helpers
   static and the constants in C4Movement.cpp/C4Physics.h. The C4Object
   movement members (Contact, DoMotion, TargetBounds, ContactCheck,
   DoMovement, Stabilize, CopyMotion, ForcePosition, ExecMovement) are
   declared in C4Object.h. The constants are initialized at runtime by a
   static initializer that Ghidra did not recover; the values are Planet's. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>
#include <Fixed.h>

// Movement constants (16.16 fixed point), in 1998 address order.
// 4.07?: values are Planet's (C4Movement.cpp); the initializer was not found.
extern FIXED FRedirect;      // 4.07: 0x494360 (0.5)
extern FIXED FloatAccel;     // 4.07: 0x494364 (0.1)
extern FIXED SwimAccel;      // 4.07: 0x494368 (0.2) 4.07?: used by the swim procedure in ExecAction
extern FIXED WalkAccel;      // 4.07: 0x49436c (0.5)
extern FIXED HitSpeed4;      // 4.07: 0x494370 (8.0) Flat
extern FIXED HitSpeed1;      // 4.07: 0x494374 (1.5) Hit Event
extern FIXED HitSpeed2;      // 4.07: 0x494378 (2.0) Cross Check Hit
extern FIXED HitSpeed3;      // 4.07: 0x49437c (6.0) Scale disable, kneel
extern FIXED GravAccel;      // 4.07: 0x494380 (0.2)
extern FIXED FFriction;      // 4.07: 0x494384 (0.3)
extern FIXED FloatFriction;  // 4.07: 0x494388 (0.02)
extern FIXED FixFullCircle;  // 4.07: 0x49438c (360)
extern FIXED FixHalfCircle;  // 4.07: 0x494390 (180)

// 4.07: 0x41ebb0
void RedirectForce(FIXED &from, FIXED &to, int tdir);
// 4.07: 0x41ec00
void ApplyFriction(FIXED &tdir, int ffric);
// 4.07: 0x41ec50
BOOL ContactVtxCNAT(C4Object *cobj, BYTE cnat_dir);
// 4.07: 0x41ec90
int ContactVtxWeight(C4Object *cobj);
// 4.07: 0x41ece0
int ContactVtxFriction(C4Object *cobj);
// 4.07: 0x41ed20
const char *CNATName(int cnat);
// 4.07: 0x41f9a0
BOOL SimFlightHitsLiquid(FIXED fcx, FIXED fcy, FIXED xdir, FIXED ydir);
