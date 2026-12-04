/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* All kinds of valuable helpers */

/* 4.07 reconstruction. Several helpers take fewer parameters than in
   Planet: SCopy has no iMaxL (the bounded copy is a separate function,
   SCopyL), SCopyUntil comes as an unbounded and a bounded overload,
   SEqualNoCase has no iLen, SCharPos no iIndex, SCharCount no cpUntil and
   SCopyIdentifier no iMaxL. SSearch also does Planet's SSearchIdentifier
   when fIdentifier is set. */

#pragma once

#include <Platform.h>

#ifndef NULL
#define NULL 0
#endif

inline void DWordAlign(int &val)
  {
  if (val%4) { val>>=2; val<<=2; val+=4; }
  }

inline int DWordAligned(int val)
  {
  if (val%4) { val>>=2; val<<=2; val+=4; }
	return val;
  }

inline bool Inside(int ival, int lbound, int rbound)
  {
  if ((ival>=lbound) && (ival<=rbound)) return true;
  return false;
  }

inline int BoundBy(int bval, int lbound, int rbound)
  {
  if (bval<lbound) return lbound;
  if (bval>rbound) return rbound;
  return bval;
  }

inline int ForceLimits(int &rVal, int iLow, int iHi)
	{
	if (rVal<iLow) { rVal=iLow; return -1; }
	if (rVal>iHi)  { rVal=iHi;  return +1; }
	return 0;
	}

inline int Abs(int val)
  {
  if (val<0) return -val;
  return val;
  }

inline int Sign(int val)
  {
  if (val<0) return -1;
  if (val>0) return +1;
  return 0;
  }

void Swap(int &int1, int &int2); // 4.07: 0x405ca0
int Max(int val1, int val2); // 4.07: 0x405cc0
int Min(int val1, int val2); // 4.07: 0x405cd0
void Toggle(BYTE &tbyte); // 4.07: 0x405ce0

// 4.07: 0x4184e0 (int)sqrt(dx*dx+dy*dy)
int Distance(int iX1, int iY1, int iX2, int iY2);

void FillMem(void *lpMem, DWORD dwSize, BYTE bValue); // 4.07: 0x405cf0
void ZeroMem(void *lpMem, DWORD dwSize); // 4.07: 0x405d20
void MemCopy(const void *lpMem1, void *lpMem2, DWORD dwSize); // 4.07: 0x405d40

bool ForLine(int x1, int y1, int x2, int y2,
             BOOL (*fnCallback)(int, int, int), int iPar=0,
						 int *lastx=NULL, int *lasty=NULL); // 4.07: 0x405d80

char CharCapital(char cChar); // 4.07: 0x405fd0
bool IsIdentifier(char cChar); // 4.07: 0x406000

int  SLen(const char *sptr); // 4.07: 0x406070
int  SLenUntil(const char *szStr, char cUntil); // 4.07: 0x4022e0

BOOL SEqual(const char *szStr1, const char *szStr2); // 4.07: 0x406180
bool SEqual2(const char *szStr1, const char *szStr2); // 4.07: 0x406200
BOOL SEqualUntil(const char *szStr1, const char *szStr2, char cWild); // 4.07: 0x4061c0
BOOL SEqualNoCase(const char *szStr1, const char *szStr2); // 4.07: 0x406240

void SCopy(const char *szSource, char *sTarget); // 4.07: 0x406090
void SCopyL(const char *szSource, char *sTarget, int iMaxL); // 4.07: 0x4060c0
void SCopyUntil(const char *szSource, char *sTarget, char cUntil); // 4.07: 0x406100
void SCopyUntil(const char *szSource, char *sTarget, char cUntil, int iMaxL); // 4.07: 0x406140
void SCopyIdentifier(const char *szSource, char *sTarget); // 4.07: 0x406520
BOOL SCopySegment(const char *fstr, int segn, char *tstr, char sepa=';', int iMaxL=-1); // 4.07: 0x406330

// The bounded SCopy. 4.07 calls it with three arguments like Planet, but
// unlike Planet's an iMaxL below 1 copies nothing (no -1 = unbounded).
inline void SCopy(const char *szSource, char *sTarget, int iMaxL)
  {
  SCopyL(szSource,sTarget,iMaxL);
  }

void SAppend(const char *szSource, char *szTarget); // 4.07: 0x406310

int  SCharPos(char cTarget, const char *szInStr); // 4.07: 0x4062a0
int  SCharLastPos(char cTarget, const char *szInStr); // 4.07: 0x4062d0
int  SCharCount(char cTarget, const char *szInStr); // 4.07: 0x4063b0

void SReplaceChar(char *str, char fc, char tc); // 4.07: 0x4063d0

// 4.07? The default for fIdentifier is assumed (Planet's SSearch has no flag).
const char *SSearch(const char *szString, const char *szIndex, BOOL fIdentifier=FALSE); // 4.07: 0x406420

const char *SAdvanceSpace(const char *szSPos); // 4.07: 0x4064c0
const char *SAdvancePast(const char *szSPos, char cPast); // 4.07: 0x4064f0

void SCapitalize(char *szString); // 4.07: 0x406400
int  SClearFrontBack(char *szString, char cClear=' '); // 4.07: 0x406560

#define LineFeed "\x00D\x00A"
#define EndOfFile "\x020"

void BufferBlit(BYTE *bypSource, int iSourcePitch,
                int iSrcBufHgt, // Positive: Bottom up
                int iSrcX, int iSrcY, int iSrcWdt, int iSrcHgt,
                BYTE *bypTarget, int iTargetPitch,
                int iTrgBufHgt, // Positive: Bottom up
                int iTrgX, int iTrgY, int iTrgWdt, int iTrgHgt); // 4.07: 0x4065c0

void BufferBlitAspect(BYTE *bypSource, int iSourcePitch,
                int iSrcBufHgt, // Positive: Bottom up
                int iSrcX, int iSrcY, int iSrcWdt, int iSrcHgt,
                BYTE *bypTarget, int iTargetPitch,
                int iTrgBufHgt, // Positive: Bottom up
                int iTrgX, int iTrgY, int iTrgWdt, int iTrgHgt); // 4.07: 0x4066e0
