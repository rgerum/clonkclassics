/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* All kinds of valuable helpers */

#include <Standard.h>

//------------------------------------- Basics ----------------------------------------

// 4.07: 0x405ca0
void Swap(int &int1, int &int2)
  {
  int temp;
  temp=int2; int2=int1; int1=temp;
  }

// 4.07: 0x405cc0
int Max(int val1, int val2)
  {
  if (val1>val2) return val1;
  return val2;
  }

// 4.07: 0x405cd0
int Min(int val1, int val2)
  {
  if (val1<val2) return val1;
  return val2;
  }

// 4.07: 0x405ce0
void Toggle(BYTE &tbyte)
  {
  tbyte=!tbyte;
  }

// 4.07: 0x405cf0
void FillMem(void *lpMem, DWORD dwSize, BYTE bValue)
  {
	memset(lpMem,bValue,dwSize);
  }

// 4.07: 0x405d20
// (4.07 inlines the memset instead of calling FillMem.)
void ZeroMem(void *lpMem, DWORD dwSize)
  {
	memset(lpMem,0,dwSize);
  }

// 4.07: 0x405d40
// Copies from lpMem1 to lpMem2; overlapping ranges are allowed.
void MemCopy(const void *lpMem1, void *lpMem2, DWORD dwSize)
  {
	const BYTE *bpSource=(const BYTE*)lpMem1;
	BYTE *bpTarget=(BYTE*)lpMem2;
	if (bpTarget<bpSource)
		{ while (dwSize) { *bpTarget++=*bpSource++; dwSize--; } }
	else
		{
		bpTarget+=dwSize-1; bpSource+=dwSize-1;
		while (dwSize) { *bpTarget--=*bpSource--; dwSize--; }
		}
	}

// 4.07: 0x405d80
bool ForLine(int x1, int y1, int x2, int y2,
             BOOL (*fnCallback)(int, int, int), int iPar,
						 int *lastx, int *lasty)
  {
  int d,dx,dy,aincr,bincr,xincr,yincr,x,y;
  if (Abs(x2-x1)<Abs(y2-y1))
    {
    if (y1>y2) { Swap(x1,x2); Swap(y1,y2); }
    xincr=(x2>x1) ? 1 : -1;
    dy=y2-y1; dx=Abs(x2-x1);
    d=2*dx-dy; aincr=2*(dx-dy); bincr=2*dx; x=x1; y=y1;
    if (!fnCallback(x,y,iPar))
			{ if (lastx) *lastx=x; if (lasty) *lasty=y;
				return false; }
    for (y=y1+1; y<=y2; ++y)
      {
      if (d>=0) { x+=xincr; d+=aincr; }
      else d+=bincr;
      if (!fnCallback(x,y,iPar))
				{ if (lastx) *lastx=x; if (lasty) *lasty=y;
					return false; }
      }
    }
  else
    {
    if (x1>x2) { Swap(x1,x2); Swap(y1,y2); }
    yincr=(y2>y1) ? 1 : -1;
    dx=x2-x1; dy=Abs(y2-y1);
    d=2*dy-dx; aincr=2*(dy-dx); bincr=2*dy; x=x1; y=y1;
    if (!fnCallback(x,y,iPar))
			{ if (lastx) *lastx=x; if (lasty) *lasty=y;
				return false; }
    for (x=x1+1; x<=x2; ++x)
      {
      if (d>=0)	{ y+=yincr; d+=aincr; }
      else d+=bincr;
      if (!fnCallback(x,y,iPar))
				{ if (lastx) *lastx=x; if (lasty) *lasty=y;
					return false; }
      }
    }
  return true;
  }

//--------------------------------- Characters ------------------------------------------

// 4.07: 0x405fd0
char CharCapital(char cChar)
	{
  if (Inside(cChar,'a','z')) return (cChar-32);
  if (cChar=='\xe4') return '\xc4'; // a umlaut
  if (cChar=='\xf6') return '\xd6'; // o umlaut
  if (cChar=='\xfc') return '\xdc'; // u umlaut
	return cChar;
	}

// 4.07: 0x406000
bool IsIdentifier(char cChar)
	{
  if (Inside(cChar,'A','Z')) return true;
  if (Inside(cChar,'a','z')) return true;
  if (Inside(cChar,'0','9')) return true;
  if (cChar=='_') return true;
  if (cChar=='~') return true;
  if (cChar=='+') return true;
  if (cChar=='-') return true;
	return false;
	}

//------------------------------- Strings ------------------------------------------------

// 4.07: 0x406070
int SLen(const char *sptr)
  {
  int slen=0;
  if (!sptr) return 0;
  while (*sptr) { slen++; sptr++; }
  return slen;
  }

// 4.07: 0x4022e0
// (4.07 links this copy into the DDrawX object, where it measures '|' lines.)
int SLenUntil(const char *szStr, char cUntil)
  {
  int slen;
  for (slen=0; *szStr && (*szStr!=cUntil); slen++,szStr++);
  return slen;
  }

// 4.07: 0x406090
// (Planet calls strcpy here; 4.07 copies by hand.)
void SCopy(const char *szSource, char *sTarget)
  {
  if (!sTarget) return; *sTarget=0; if (!szSource) return;
  while (*szSource) { *sTarget=*szSource; szSource++; sTarget++; }
  *sTarget=0;
  }

// 4.07: 0x4060c0
void SCopyL(const char *szSource, char *sTarget, int iMaxL)
  {
  if (!sTarget) return; *sTarget=0; if (!szSource) return;
  while (*szSource && (iMaxL>0))
    { *sTarget=*szSource; iMaxL--; szSource++; sTarget++; }
  *sTarget=0;
  }

// 4.07: 0x406100
void SCopyUntil(const char *szSource, char *sTarget, char cUntil)
  {
  if (!sTarget) return; *sTarget=0; if (!szSource) return;
  while ( *szSource && (*szSource!=cUntil) )
    { *sTarget=*szSource; szSource++; sTarget++; }
  *sTarget=0;
  }

// 4.07: 0x406140
void SCopyUntil(const char *szSource, char *sTarget, char cUntil, int iMaxL)
  {
  if (!sTarget) return; *sTarget=0; if (!szSource) return;
  while ( *szSource && (*szSource!=cUntil) && (iMaxL>0) )
    { *sTarget=*szSource; szSource++; sTarget++; iMaxL--; }
  *sTarget=0;
  }

// 4.07: 0x406180
// (Planet calls strcmp here; 4.07 compares by hand.)
BOOL SEqual(const char *szStr1, const char *szStr2)
  {
  if (!szStr1 || !szStr2) return FALSE;
  while (*szStr1 && *szStr2)
    if (*szStr1++ != *szStr2++) return FALSE;
  if (*szStr1 || *szStr2) return FALSE;
  return TRUE;
  }

// 4.07: 0x4061c0
BOOL SEqualUntil(const char *szStr1, const char *szStr2, char cWild)
  {
  if (!szStr1 || !szStr2) return FALSE;
  while (*szStr1 || *szStr2)
    {
    if ((*szStr1==cWild) || (*szStr2==cWild)) return TRUE;
    if (*szStr1!=*szStr2) return FALSE;
    szStr1++; szStr2++;
    }
  return TRUE;
  }

// Beginning of string 1 needs to match string 2.

// 4.07: 0x406200
bool SEqual2(const char *szStr1, const char *szStr2)
  {
  if (!szStr1 || !szStr2) return false;
  while (*szStr1 && *szStr2)
    if (*szStr1++ != *szStr2++) return false;
  if (*szStr2) return false; // Str1 is shorter
  return true;
  }

// 4.07: 0x406240
BOOL SEqualNoCase(const char *szStr1, const char *szStr2)
  {
  if (!szStr1 || !szStr2) return FALSE;
  while (*szStr1 && *szStr2)
		if ( CharCapital(*szStr1++) != CharCapital(*szStr2++)) return FALSE;
  if (*szStr1 || *szStr2) return FALSE;
  return TRUE;
  }

// 4.07: 0x4062a0
int SCharPos(char cTarget, const char *szInStr)
  {
  const char *cpos;
  int ccpos;
  if (!szInStr) return -1;
  for (cpos=szInStr,ccpos=0; *cpos; cpos++,ccpos++)
    if (*cpos==cTarget) return ccpos;
  return -1;
  }

// 4.07: 0x4062d0
int SCharLastPos(char cTarget, const char *szInStr)
  {
  const char *cpos;
  int ccpos,lcpos;
  if (!szInStr) return -1;
  for (cpos=szInStr,ccpos=0,lcpos=-1; *cpos; cpos++,ccpos++)
    if (*cpos==cTarget) lcpos=ccpos;
  return lcpos;
  }

// 4.07: 0x406310
void SAppend(const char *szSource, char *szTarget)
  {
  SCopy(szSource,szTarget+SLen(szTarget));
  }

// 4.07: 0x406330
// An iMaxL below 1 copies the whole segment.
BOOL SCopySegment(const char *szString, int iSegment, char *sTarget,
                  char cSeparator, int iMaxL)
  {
	// Advance to indexed segment
  while (iSegment>0)
    {
    if (SCharPos(cSeparator,szString)==-1) { sTarget[0]=0; return FALSE; } // No more segments
    szString += SCharPos(cSeparator,szString)+1;
    iSegment--;
    }
	// Copy segment contents
  if (iMaxL>0) SCopyUntil(szString,sTarget,cSeparator,iMaxL);
  else SCopyUntil(szString,sTarget,cSeparator);
  return TRUE;
  }

// 4.07: 0x4063b0
int SCharCount(char cTarget, const char *szInStr)
  {
  int iResult=0;
	// Scan string
  while (*szInStr)
    {
		// Character found
    if (*szInStr==cTarget) iResult++;
		// Advance
    szInStr++;
    }
	// Done
  return iResult;
  }

// 4.07: 0x4063d0
void SReplaceChar(char *str, char fc, char tc)
  {
  while (str && *str)
    { if (*str==fc) *str=tc; str++; }
  }

// 4.07: 0x406400
void SCapitalize(char *str)
  {
  while (str && *str)
    {
		*str=CharCapital(*str);
    str++;
    }
  }

// 4.07: 0x406420
// With fIdentifier, the match must not be part of a longer identifier
// (Planet splits this into SSearch and SSearchIdentifier).
const char *SSearch(const char *szString, const char *szIndex, BOOL fIdentifier)
  {
  const char *cscr;
  int indexlen,match=0;
  if (!szString || !szIndex) return NULL;
  indexlen=SLen(szIndex);
  for (cscr=szString; cscr && *cscr; cscr++)
    {
    if (*cscr==szIndex[match]) match++;
    else match=0;
    if (match>=indexlen)
			{
			// Front and back ok?
			bool fBoundsOk = !IsIdentifier(*(cscr+1));
			if (cscr-szString>=indexlen) // (cscr-indexlen>=szString)
				if (IsIdentifier(*(cscr-indexlen)))
					fBoundsOk=false;
			if (fBoundsOk || !fIdentifier) return cscr+1;
			}
    }
  return NULL;
  }

// 4.07: 0x4064c0
// (Unlike Planet's IsWhiteSpace, the 4.07 check is inlined.)
const char *SAdvanceSpace(const char *szSPos)
  {
  if (!szSPos) return NULL;
  while ((*szSPos==' ') || (*szSPos==0x09) || (*szSPos==0x0D) || (*szSPos==0x0A)) szSPos++;
  return szSPos;
  }

// 4.07: 0x4064f0
const char *SAdvancePast(const char *szSPos, char cPast)
  {
  if (!szSPos) return NULL;
  while (*szSPos)
    {
    if (*szSPos==cPast) { szSPos++; break; }
    szSPos++;
    }
  return szSPos;
  }

// 4.07: 0x406520
void SCopyIdentifier(const char *szSource, char *sTarget)
  {
  if (!szSource || !sTarget) return;
  while (IsIdentifier(*szSource))
		*sTarget++ = *szSource++;
  *sTarget=0;
  }

// 4.07: 0x406560
int SClearFrontBack(char *szString, char cClear)
	{
	int cleared=0;
	char *cpos;
	if (!szString) return 0;
	for (cpos=szString; *cpos && (*cpos==cClear); cpos++,cleared++);
	if (cpos!=szString) SCopy(cpos,szString);
	for (cpos=szString+SLen(szString)-1; (cpos>szString) && (*cpos==cClear); cpos--,cleared++)
		*cpos=0x00;
  return cleared;
	}

//------------------------------- Buffers ------------------------------------------------

// 4.07: 0x4065c0
void BufferBlit(BYTE *bypSource, int iSourcePitch,
                int iSrcBufHgt, // Positive: Bottom up
                int iSrcX, int iSrcY, int iSrcWdt, int iSrcHgt,
                BYTE *bypTarget, int iTargetPitch,
                int iTrgBufHgt, // Positive: Bottom up
                int iTrgX, int iTrgY, int iTrgWdt, int iTrgHgt)
  {
  if (!bypSource || !bypTarget) return;
  if (!iTrgWdt || !iTrgHgt) return;
  int xcnt,ycnt,sline,tline,fy;
  for (ycnt=0; ycnt<iTrgHgt; ycnt++)
    {
    fy = iSrcHgt * ycnt / iTrgHgt;
    if (iSrcBufHgt>0) sline = ( iSrcBufHgt - 1 - iSrcY - fy ) * iSourcePitch;
    else sline = ( iSrcY + fy ) * iSourcePitch;
    if (iTrgBufHgt>0) tline = ( iTrgBufHgt - 1 - iTrgY - ycnt ) * iTargetPitch;
    else tline = ( iTrgY + ycnt ) * iTargetPitch;
    for (xcnt=0; xcnt<iTrgWdt; xcnt++)
       bypTarget [ tline + iTrgX + xcnt ]
         = bypSource [ sline + iSrcX + iSrcWdt * xcnt / iTrgWdt ];
    }
  }

// 4.07: 0x4066e0
void BufferBlitAspect(BYTE *bypSource, int iSourcePitch,
                int iSrcBufHgt, // Positive: Bottom up
                int iSrcX, int iSrcY, int iSrcWdt, int iSrcHgt,
                BYTE *bypTarget, int iTargetPitch,
                int iTrgBufHgt, // Positive: Bottom up
                int iTrgX, int iTrgY, int iTrgWdt, int iTrgHgt)
  {
  int nhgt,nwdt;
  if (!iSrcWdt || !iSrcHgt) return;
  // Adjust height aspect by width aspect
  if (100*iTrgWdt/iSrcWdt<100*iTrgHgt/iSrcHgt)
    {
    nhgt=iSrcHgt*iTrgWdt/iSrcWdt;
    iTrgY+=(iTrgHgt-nhgt)/2; iTrgHgt=nhgt;
    }
  else // Adjust width aspect by height aspect
    if (100*iTrgHgt/iSrcHgt<100*iTrgWdt/iSrcWdt)
      {
      nwdt=iSrcWdt*iTrgHgt/iSrcHgt;
      iTrgX+=(iTrgWdt-nwdt)/2; iTrgWdt=nwdt;
      }
  BufferBlit(bypSource,iSourcePitch,iSrcBufHgt,
             iSrcX,iSrcY,iSrcWdt,iSrcHgt,
             bypTarget,iTargetPitch,iTrgBufHgt,
             iTrgX,iTrgY,iTrgWdt,iTrgHgt);
  }
