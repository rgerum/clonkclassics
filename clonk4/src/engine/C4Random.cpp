/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Buffered fast and network-safe random */

/* 4.07: the buffers and pointers are defined in C4Globals.cpp (1998
   addresses 0x44b7d0, 0x44bfb8, 0x44c994, 0x44c998). */

#include <C4Random.h>

#include <stdlib.h>

//------------------------------- Port: the MSVC C runtime's rand ----------------------------------

/* Port: 4.07 was linked against the MSVC 5 C runtime, whose rand() is a
   linear congruential generator (holdrand*214013+2531011, bits 16..30).
   C4Game::Init seeds it with srand(0) for /RECORD and /REPLAY, and every
   game decision (Random, Rnd3, landscape creation) draws from it, so the
   demo recordings only replay if rand() gives the same sequence as in 1998.
   These definitions replace the system's rand/srand for the whole engine:
   the linker resolves the engine's references to them before the C
   library. Code in shared libraries (SDL) still gets the system's. */

#if defined(__GLIBC__) && defined(__cplusplus)
#define C4_RAND_NOEXCEPT noexcept
#else
#define C4_RAND_NOEXCEPT
#endif

static unsigned int MSVCHoldRand = 1; // MSVC: the per-thread holdrand, initially 1

extern "C" void srand(unsigned int seed) C4_RAND_NOEXCEPT
	{
	MSVCHoldRand = seed;
	}

extern "C" int rand(void) C4_RAND_NOEXCEPT
	{
	MSVCHoldRand = MSVCHoldRand * 214013u + 2531011u;
	return (int) ((MSVCHoldRand >> 16) & 0x7fff);
	}

//--------------------------------------- Random3 -------------------------------------------------------

// 4.07: 0x40f190
// 4.07 does not reset FRndPtr3 (Planet does).
void Randomize3()
  {
  for (int cnt=0; cnt<C4RndBufSize; cnt++) FRndBuf3[cnt]=rand()%3-1;
  }

// 4.07: 0x40f1c0
int Rnd3()
  {
	FRndPtr3++; if (FRndPtr3==C4RndBufSize) FRndPtr3=0;
  return FRndBuf3[FRndPtr3];
  }

//------------------------------------ Safe Random --------------------------------------------------------

// 4.07: 0x40f1f0
void InitSafeRandom()
  {
  int cnt;
  for (cnt=0; cnt<C4RndBufSize; cnt++) SafeRndBuf[cnt]=rand()%100;
  }

// 4.07: 0x40f220
int SafeRandom(int range)
  {
  SafeRndPtr++; if (SafeRndPtr==C4RndBufSize) SafeRndPtr=0;
	if (range==0) return 0;
  return SafeRndBuf[SafeRndPtr]%range;
  }
