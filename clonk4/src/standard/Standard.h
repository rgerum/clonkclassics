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

void Swap(int &int1, int &int2);
int Max(int val1, int val2);
int Min(int val1, int val2);
void Toggle(BYTE &tbyte);

void FillMem(void *lpMem, DWORD dwSize, BYTE bValue);
void ZeroMem(void *lpMem, DWORD dwSize);
void MemCopy(const void *lpMem1, void *lpMem2, DWORD dwSize);

bool ForLine(int x1, int y1, int x2, int y2,
             BOOL (*fnCallback)(int, int, int), int iPar=0,
						 int *lastx=NULL, int *lasty=NULL);

char CharCapital(char cChar);
bool IsIdentifier(char cChar);

int  SLen(const char *sptr);
int  SLenUntil(const char *szStr, char cUntil);

BOOL SEqual(const char *szStr1, const char *szStr2);
bool SEqual2(const char *szStr1, const char *szStr2);
BOOL SEqualUntil(const char *szStr1, const char *szStr2, char cWild);
BOOL SEqualNoCase(const char *szStr1, const char *szStr2);

void SCopy(const char *szSource, char *sTarget);
void SCopyL(const char *szSource, char *sTarget, int iMaxL);
void SCopyUntil(const char *szSource, char *sTarget, char cUntil);
void SCopyUntil(const char *szSource, char *sTarget, char cUntil, int iMaxL);
void SCopyIdentifier(const char *szSource, char *sTarget);
BOOL SCopySegment(const char *fstr, int segn, char *tstr, char sepa=';', int iMaxL=-1);

// The bounded SCopy. 4.07 calls it with three arguments like Planet, but
// unlike Planet's an iMaxL below 1 copies nothing (no -1 = unbounded).
inline void SCopy(const char *szSource, char *sTarget, int iMaxL)
  {
  SCopyL(szSource,sTarget,iMaxL);
  }

void SAppend(const char *szSource, char *szTarget);

int  SCharPos(char cTarget, const char *szInStr);
int  SCharLastPos(char cTarget, const char *szInStr);
int  SCharCount(char cTarget, const char *szInStr);

void SReplaceChar(char *str, char fc, char tc);

// 4.07? The default for fIdentifier is assumed (Planet's SSearch has no flag).
const char *SSearch(const char *szString, const char *szIndex, BOOL fIdentifier=FALSE);

const char *SAdvanceSpace(const char *szSPos);
const char *SAdvancePast(const char *szSPos, char cPast);

void SCapitalize(char *szString);
int  SClearFrontBack(char *szString, char cClear=' ');

#define LineFeed "\x00D\x00A"
#define EndOfFile "\x020"

void BufferBlit(BYTE *bypSource, int iSourcePitch,
                int iSrcBufHgt, // Positive: Bottom up
                int iSrcX, int iSrcY, int iSrcWdt, int iSrcHgt,
                BYTE *bypTarget, int iTargetPitch,
                int iTrgBufHgt, // Positive: Bottom up
                int iTrgX, int iTrgY, int iTrgWdt, int iTrgHgt);

void BufferBlitAspect(BYTE *bypSource, int iSourcePitch,
                int iSrcBufHgt, // Positive: Bottom up
                int iSrcX, int iSrcY, int iSrcWdt, int iSrcHgt,
                BYTE *bypTarget, int iTargetPitch,
                int iTrgBufHgt, // Positive: Bottom up
                int iTrgX, int iTrgY, int iTrgWdt, int iTrgHgt);
