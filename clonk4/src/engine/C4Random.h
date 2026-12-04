/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Buffered random numbers */

/* 4.07: two precomputed tables of 500 values. Rnd3 is used by the game
   logic (so replays stay in sync as long as rand() is seeded the same);
   SafeRandom by code that must not disturb rand() (names, sound and music
   choice). The engine also calls the C runtime's rand() directly. */

#pragma once

#include <C4Prototypes.h>
#include <Standard.h>

const int C4RndBufSize = 500;

extern int SafeRndBuf[C4RndBufSize]; // 4.07: 0x44b7d0 (Random(100) each)
extern int FRndBuf3[C4RndBufSize];   // 4.07: 0x44bfb8 (-1, 0 or +1 each)
extern int FRndPtr3;                 // 4.07: 0x44c994
extern int SafeRndPtr;               // 4.07: 0x44c998

void Randomize3(); // 4.07: 0x40f190 (fills FRndBuf3)
int Rnd3(); // 4.07: 0x40f1c0
void InitSafeRandom(); // 4.07: 0x40f1f0 (fills SafeRndBuf)
int SafeRandom(int iRange); // 4.07: 0x40f220
