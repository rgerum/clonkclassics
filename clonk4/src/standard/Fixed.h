/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Fixed point math extracted from ALLEGRO by Shawn Hargreaves */

/* 4.07: object positions and speeds are 16.16 fixed point (itofix is <<16
   in the decompile). Port: FIXED is 32 bit, as Planet's long was on Win32. */

#pragma once

#include <Platform.h>

typedef int32_t fixed;
#define FIXED fixed

inline fixed itofix(int x)
  {
  return x << 16;
  }

inline int fixtoi(fixed x)
  {
  return (x >> 16) + ((x & 0x8000) >> 15);
  }

inline fixed ftofix(double x)
  {
  if (x >  32767) return   (int32_t) 0x7FFFFFFF; // Error
  if (x < -32768) return INT32_MIN; // Error
  return (int32_t)(x * 65536 + (x < 0 ? -0.5 : 0.5));
  }

inline double fixtof(fixed x)
  {
  return (double)x / 65536;
  }

inline fixed fmul(fixed x, fixed y) // This is the slow one...
  {
  return ftofix(fixtof(x)*fixtof(y));
  }

inline fixed fdiv(fixed x, fixed y) // This is the slow one...
  {
  return ftofix(fixtof(x)/fixtof(y));
  }
