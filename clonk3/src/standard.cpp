/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 3.0 Radikal Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

// RedWolf Design  STANDARD Library  Matthes Bender

// Version: 1.0 ?
//          1.1 October  1994
//          1.2 November 1994
//          1.3 December 1994
//          1.4 January  1995 (STDVGA split up)
//          1.5 February 1995
//	        1.6 May      1995
//          1.7 March    1996 (BFI added)
//          1.8 May      1996 (File functions removed)

//------------------------------ Headers -------------------------------------


//----------------------- Basic Type Definitions -----------------------------

#include "standard.h"

#include <time.h>

//------------------------- Standard Functions -------------------------------

BYTE Inside(long ival, long lbound, long rbound)
  {
  if ((ival>=lbound) && (ival<=rbound)) return 1;
  return 0;
  }

long BoundBy(long bval, long lbound, long rbound)
  {
  if (Inside(bval,lbound,rbound)) return bval;
  if (bval<lbound) return lbound;
  return rbound;
  }

void Swap(int &int1, int &int2)
  {
  int temp;
  temp=int2; int2=int1; int1=temp;
  }

long Max(long val1, long val2)
  {
  if (val1>val2) return val1;
  return val2;
  }

long Min(long val1, long val2)
  {
  if (val1<val2) return val1;
  return val2;
  }

long Max3(long val1, long val2, long val3)
  {
  return Max(Max(val1,val2),val3);
  }

long Min3(long val1, long val2, long val3)
  {
  return Min(Min(val1,val2),val3);
  }

long Abs(long val)
  {
  if (val<0) return -val;
  return val;
  }

int Sign(int val)
  {
  if (val<0) return -1;
  if (val>0) return +1;
  return 0;
  }

void Toggle(BYTE &tbyte)
  {
  if (tbyte) tbyte=0; else tbyte=1;
  }

/*void SetBit(BYTE &tbyte, BYTE bit)
  {
  BYTE sbyte=1;
  sbyte<<=bit;
  tbyte|=sbyte;
  }

void UnSetBit(BYTE &tbyte, BYTE bit)
  {
  BYTE sbyte=1;
  sbyte<<=bit;
  sbyte^=255;
  tbyte&=sbyte;
  }

BYTE GetBit(BYTE tbyte, BYTE bit)
  {
  tbyte>>=bit;
  return tbyte & 1;
  }

void ToggleBit(BYTE &tbyte, BYTE bit)
  {
  if (GetBit(tbyte,bit)) UnSetBit(tbyte,bit); else SetBit(tbyte,bit);
  }

void SetBBit(BYTE *buf, WORD bitn)
  {
  SetBit(buf[bitn/8],bitn%8);
  }

BYTE GetBBit(BYTE *buf, WORD bitn)
  {
  return GetBit(buf[bitn/8],bitn%8);
  }

void ToggleBBit(BYTE *buf, WORD bitn)
  {
  ToggleBit(buf[bitn/8],bitn%8);
  }*/

void FillMem(void *vptr, DWRD cnt, BYTE val)
  {
  BYTE *bptr=(BYTE*)vptr;
  while (cnt>0) { *bptr=val; cnt--; bptr++; }
  }

void ZeroMem(void *vptr, DWRD cnt)
  {
  BYTE *bptr=(BYTE*)vptr;
  while (cnt>0) { *bptr=0; cnt--; bptr++; }
  }

BYTE MemEqual(const void *vptr1, const void *vptr2, DWRD cnt)
  {
  const BYTE *ptr1=(const BYTE*)vptr1,*ptr2=(const BYTE*)vptr2;
  while (cnt>0) { if (*ptr1!=*ptr2) return 0; cnt--; ptr1++; ptr2++; }
  return 1;
  }

void MemCopy(const void *vfptr, void *vtptr, DWRD cnt)
  {
  const BYTE *fptr=(const BYTE*)vfptr; BYTE *tptr=(BYTE*)vtptr;
  if (tptr<fptr) // Downwards in mem
    while (cnt>0) { *tptr=*fptr; tptr++; fptr++; cnt--; }
  else // Upwards in mem
    {
    tptr+=cnt-1; fptr+=cnt-1;
    while (cnt>0) { *tptr=*fptr; tptr--; fptr--; cnt--; }
    }
  }

float PathC(int fc, int tc, float pc)
  {
  return fc+(tc-fc)*pc;
  }

//---------------------------- String Functions ------------------------------

const int MaxSLen=500;

int SLen(char *sptr)
  {
  int slen=0;
  if (!sptr) return 0;
  while ((slen<MaxSLen) && *(sptr+slen)) slen++;
  return slen;
  }

void SCopy(char *src, char *trg, int maxn)
  {
  int cnt;
  for (cnt=0; *src && (cnt<maxn); cnt++,src++,trg++) *trg=*src;
  *trg=0;
  }

BYTE SEqual(char *str1, char *str2)
  {
  int cnt;
  for (cnt=0; *str1 && *str2 && (cnt<MaxSLen); cnt++,str1++,str2++)
    if (*str1!=*str2) return 0;
  return 1;
  }

BYTE SEqualL(char *str1, char *str2)
  {
  if (SEqual(str1,str2) && (SLen(str1)==SLen(str2))) return 1;
  return 0;
  }

int SCharPos(char tchar, char *istr)
  {
  int cpos;
  if (!istr) return -1;
  for (cpos=0; istr[cpos] && (istr[cpos]!=tchar) && (cpos<512); cpos++);
  if (istr[cpos]!=tchar) cpos=-1;
  return cpos;
  }

void Capitalize(char *str)
  {
  while (str && *str)
    {
    if (Inside(*str,97,122)) *str-=32;
    if (*str=='\204') *str='\216';
    if (*str=='\224') *str='\231';
    if (*str=='\201') *str='\232';
    str++;
    }
  }

//---------------------------------- RTC -------------------------------------

// The CMOS real time clock is emulated with the host clock. Only the time
// registers (0 seconds, 2 minutes, 4 hours) are used by the game.

BYTE RTCRead(BYTE address)
  {
  time_t now=time(NULL);
  struct tm *lt=localtime(&now);
  int val=0;
  switch (address)
    {
    case 0x00: val=lt->tm_sec; break;
    case 0x02: val=lt->tm_min; break;
    case 0x04: val=lt->tm_hour; break;
    case 0x06: val=lt->tm_wday+1; break;
    case 0x07: val=lt->tm_mday; break;
    case 0x08: val=lt->tm_mon+1; break;
    case 0x09: val=lt->tm_year%100; break;
    case 0x0B: return 2; // 24 hour mode, BCD
    }
  return (BYTE)(((val/10)<<4)|(val%10));
  }

void RTCWrite(BYTE address, BYTE contents)
  {
  }

BYTE RTCTime(BYTE address)
  {
  BYTE bcd=RTCRead(address);
  return (bcd >> 4)*10+(bcd & 15);
  }
