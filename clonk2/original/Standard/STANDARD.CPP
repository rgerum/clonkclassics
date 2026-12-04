/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard utilities from 1994-1995 */

/* This is purely nostalgic. Use at your own risk. No support. */

//------------------------------ Headers -------------------------------------

#include <dos.h>
#include <conio.h>
#include <stdio.h>

//----------------------- Basic Type Definitions -----------------------------

typedef unsigned char     BYTE;
typedef unsigned int      WORD;
typedef unsigned long int DWRD;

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

void SetBit(BYTE &tbyte, BYTE bit)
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
  }

void FillMem(BYTE *bptr, DWRD cnt, BYTE val)
  {
  while (cnt>0) { *bptr=val; cnt--; bptr++; }
  }

void ZeroMem(BYTE *bptr, DWRD cnt)
  {
  while (cnt>0) { *bptr=0; cnt--; bptr++; }
  }

BYTE MemEqual(BYTE *ptr1, BYTE *ptr2, DWRD cnt)
  {
  while (cnt>0) { if (*ptr1!=*ptr2) return 0; cnt--; ptr1++; ptr2++; }
  return 1;
  }

void MemCopy(BYTE *fptr, BYTE *tptr, DWRD cnt)
  {
  while (cnt>0) { *tptr=*fptr; tptr++; fptr++; cnt--; }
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

void SCopy(char *src, char *trg, int maxn=MaxSLen)
  {
  int cnt;
  for (cnt=0; *(src+cnt) && (cnt<maxn); cnt++)
    *(trg+cnt)=*(src+cnt);
  *(trg+cnt)=0;
  }

void SCopyB(char *src, char *trg, int maxn=MaxSLen)
  {
  char cbuf[MaxSLen+1];
  SCopy(src,cbuf,maxn);
  SCopy(cbuf,trg,maxn);
  }

BYTE SEqual(char *str1, char *str2)
  {
  int cnt;
  for (cnt=0; *(str1+cnt) && *(str2+cnt) && (cnt<MaxSLen); cnt++)
    if (*(str1+cnt)!=*(str2+cnt)) return 0;
  return 1;
  }

void Capitalize(char *str)
  {
  while (str && *str)
    { if (Inside(*str,97,122)) *str-=32; str++; }
  }

//---------------------------------- RTC -------------------------------------

BYTE RTCRead(BYTE address)
  {
  outp(0x70,address);
  return(inp(0x71));
  }

void RTCWrite(BYTE address, BYTE contents)
  {
  outp(0x70,address);
  outp(0x71,contents);
  }

BYTE RTCTime(BYTE address)
  {
  if (RTCRead(0x0B) & 2)
    return((RTCRead(address) >> 4)*10+(RTCRead(address) & 15));
  else return(RTCRead(address));
  }

//--------------------------- DOS Mem Access ---------------------------------

BYTE DOSAllocmem(BYTE **bufptr, DWRD size)
  {
  unsigned segment;
  *bufptr=0;
  if (_dos_allocmem(size/16+1,&segment)!=0) return 0;
  *bufptr=(BYTE*)MK_FP(segment,0);
  return 1;
  }

void DOSFreemem(BYTE **bufptr)
  {
  _dos_freemem(FP_SEG(*bufptr));
  *bufptr=0;
  }

//------------------------- Fast DOS File Access -----------------------------

BYTE DOSOpen(char *fname, int *fhnd)
  {
  if (_dos_open(fname,_A_NORMAL,fhnd)==0) return 1;
  return 0;
  }

BYTE DOSCreate(char *fname, int *fhnd)
  {
  if (_dos_creat(fname,_A_NORMAL,fhnd)==0) return 1;
  return 0;
  }

void DOSClose(int fhnd)
  {
  _dos_close(fhnd);
  }

BYTE DOSRead(int fhnd, void *fbuf, WORD fbtr)
  {
  WORD fbar;
  if ((_dos_read(fhnd,fbuf,fbtr,&fbar)==0) && (fbar==fbtr)) return 1;
  return 0;
  }

BYTE DOSWrite(int fhnd, void *fbuf, WORD fbtw)
  {
  WORD fbaw;
  if ((_dos_write(fhnd,fbuf,fbtw,&fbaw)==0) && (fbaw==fbtw)) return 1;
  return 0;
  }

BYTE DeleteFile(char *fname)
  {
  union REGS Regs;
  struct SREGS SRegs;
  Regs.h.ah=0x41;
  SRegs.ds=FP_SEG(fname);
  Regs.x.dx=FP_OFF(fname);
  intdosx(&Regs,&Regs,&SRegs);
  if (Regs.x.cflag)
    {
    if (Regs.x.ax==2) return 1;
    if (Regs.x.ax==5) return 2;
    }
  return 0;
  } // 0 NoError  1 NotFound  2 AccessDenied

BYTE FloppyProtected(int drive)
  {
  union REGS regs;
  struct SREGS sregs;
  BYTE *buf;
  int cnt;
  if (drive>1) return 2; // floppies only
  if (!(buf=new BYTE [512])) return 3; // allocate buffer
  for (cnt=0; cnt<6; cnt++) // read sector (6 attempts)
    {
    regs.x.ax=0x0201;      // read sector 1
    regs.x.cx=0x0001;      // cylinder 0, sector 1
    regs.x.dx=drive;       // head 0 and drive
    regs.x.bx=FP_OFF(buf); // buffer address
    sregs.es=FP_SEG(buf);
    int86x(0x13,&regs,&regs,&sregs);
    if (regs.x.ax==0x0001) break; // reading successfull
    }
  if (cnt==6) { delete [] buf; return 2; } // reading failed
  regs.x.ax=0x0301; // write sector
  regs.x.cx=0x0001;
  regs.x.dx=drive;
  regs.x.bx=FP_OFF(buf);
  sregs.es=FP_SEG(buf);
  int86x (0x13,&regs,&regs,&sregs);
  delete [] buf;
  if (regs.h.ah==0) return 1; // writing successfull
  return 0;
  } // 0 Protected  1 NotProtected  2 Error  3 InsufMem

//----------------------- End of STANDARD Code -------------------------------