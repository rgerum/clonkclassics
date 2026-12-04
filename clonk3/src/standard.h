/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 3.0 Radikal Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

// RedWolf Design STANDARD Header by M.Bender
// Version and date see Library.

#pragma once

#include <stdint.h>

#include "platform/compat.h"

// Borland C++ for DOS: int and WORD are 16 bit, long is 32 bit.
typedef uint8_t  BYTE;
typedef uint16_t WORD;
typedef uint32_t DWRD;

extern BYTE Inside(long ival, long lbound, long rbound);
extern long BoundBy(long bval, long lbound, long rbound);
extern void Swap(int &int1, int &int2);
extern long Max(long val1, long val2);
extern long Min(long val1, long val2);
extern long Max3(long val1, long val2, long val3);
extern long Min3(long val1, long val2, long val3);
extern long Max4(long val1, long val2, long val3, long val4);
extern long Min4(long val1, long val2, long val3, long val4);
extern long Abs(long val);
extern int  Sign(int val);
extern void Toggle(BYTE &tbyte);
//extern void SetBit(BYTE &tbyte, BYTE bit);
//extern void UnSetBit(BYTE &tbyte, BYTE bit);
//extern BYTE GetBit(BYTE tbyte, BYTE bit);
//extern void ToggleBit(BYTE &tbyte, BYTE bit);
//extern void SetBBit(BYTE *buf, WORD bitn);
//extern BYTE GetBBit(BYTE *buf, WORD bitn);
//extern void ToggleBBit(BYTE *buf, WORD bitn);
extern void FillMem(void *bptr, DWRD cnt, BYTE val);
extern void ZeroMem(void *bptr, DWRD cnt);
extern BYTE MemEqual(const void *ptr1, const void *ptr2, DWRD cnt);
extern void MemCopy(const void *fptr, void *tptr, DWRD cnt);
extern float PathC(int fc, int tc, float pc);

extern int  SLen(char *sptr);
extern void SCopy(char *src, char *trg, int maxn=500);
extern BYTE SEqual(char *str1, char *str2);
extern BYTE SEqualL(char *str1, char *str2);
extern void Capitalize(char *str);
extern int SCharPos(char tchar, char *istr);

// Borland C++ converted freely between char* and unsigned char* (BYTE*);
// these overloads keep the mixed calls of the original code working.
inline int  SLen(const BYTE *s) { return SLen((char*)s); }
inline void SCopy(const BYTE *src, char *trg, int maxn=500) { SCopy((char*)src,trg,maxn); }
inline void SCopy(const char *src, BYTE *trg, int maxn=500) { SCopy((char*)src,(char*)trg,maxn); }
inline void SCopy(const BYTE *src, BYTE *trg, int maxn=500) { SCopy((char*)src,(char*)trg,maxn); }
inline BYTE SEqual(const BYTE *s1, const char *s2) { return SEqual((char*)s1,(char*)s2); }
inline BYTE SEqual(const char *s1, const BYTE *s2) { return SEqual((char*)s1,(char*)s2); }
inline BYTE SEqual(const BYTE *s1, const BYTE *s2) { return SEqual((char*)s1,(char*)s2); }
inline BYTE SEqualL(const BYTE *s1, const char *s2) { return SEqualL((char*)s1,(char*)s2); }
inline BYTE SEqualL(const char *s1, const BYTE *s2) { return SEqualL((char*)s1,(char*)s2); }
inline void Capitalize(BYTE *s) { Capitalize((char*)s); }
inline int  SCharPos(char c, const BYTE *s) { return SCharPos(c,(char*)s); }

extern BYTE RTCRead(BYTE address);
extern void RTCWrite(BYTE address, BYTE contents);
extern BYTE RTCTime(BYTE address);