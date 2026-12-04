/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Object motion, collision, friction */

/* 4.07: Planet has no C4Movement.h; its C4Movement.cpp keeps these helpers
   static and the constants in C4Movement.cpp/C4Physics.h. The C4Object
   movement members (Contact, DoMotion, TargetBounds, ContactCheck,
   DoMovement, Stabilize, CopyMotion, ForcePosition, ExecMovement) are
   declared in C4Object.h. The constants live in .bss and are set by one
   compiler-generated initializer each (0x41ea30..0x41eb90, a jmp to a mov
   of an immediate); the values below are read from those. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>
#include <Fixed.h>

// Movement constants (16.16 fixed point), in 1998 address order, with the
// address of their initializer and the raw 4.07 value.
extern FIXED FRedirect;      // 4.07: 0x494360 = 0x8000    (0.5)  init 0x41ea30
extern FIXED FloatAccel;     // 4.07: 0x494364 = GravAccel/2 = 0x1999 init 0x41eae0
                             //   (computed at runtime after GravAccel; NOT ftofix(0.1)=0x199a)
extern FIXED SwimAccel;      // 4.07: 0x494368 = 0x3333    (0.2)  init 0x41eb00 (with WalkAccel)
extern FIXED WalkAccel;      // 4.07: 0x49436c = 0x8000    (0.5)  init 0x41eb00
extern FIXED HitSpeed4;      // 4.07: 0x494370 = 0x80000   (8.0)  init 0x41eb90 Flat
extern FIXED HitSpeed1;      // 4.07: 0x494374 = 0x18000   (1.5)  init 0x41eb30 Hit Event
extern FIXED HitSpeed2;      // 4.07: 0x494378 = 0x20000   (2.0)  init 0x41eb50 Cross Check Hit
extern FIXED HitSpeed3;      // 4.07: 0x49437c = 0x60000   (6.0)  init 0x41eb70 Scale disable, kneel
extern FIXED GravAccel;      // 4.07: 0x494380 = 0x3333    (0.2)  init 0x41eac0
extern FIXED FFriction;      // 4.07: 0x494384 = 0x4ccd    (0.3)  init 0x41ea50
extern FIXED FloatFriction;  // 4.07: 0x494388 = 0x51f     (0.02) init 0x41eaa0
extern FIXED FixFullCircle;  // 4.07: 0x49438c = 0x1680000 (360)  init 0x41ea70
extern FIXED FixHalfCircle;  // 4.07: 0x494390 = 0xb40000  (180)  init 0x41ea70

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
