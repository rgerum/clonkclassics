/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Support for the Alpha Graphics file format. */

/* This is purely nostalgic. Use at your own risk. No support. */

//-------------------------------- Notice ------------------------------------

// AGC Version 1.1 (RLE compression)

// MEMORY MALFUNCTIONS PREVAIL!
// Make the whole thing huge?!

//--------------------------- Include Headers --------------------------------

#include <dos.h>

#include <standard.h>
#include <vgabase.h>
#include <stdvga.h>

//-------------------------- Type Definitions --------------------------------

typedef struct AGCHEADER { char id[3];
			   BYTE ver[2];
			   WORD wdt,hgt;
			   BYTE cpal[768];
			 };

typedef struct AGCTYPE { AGCHEADER head;
			 BYTE huge *buf;
		       };

//------------------------------ Functions -----------------------------------

BYTE NewAGC(AGCTYPE *agc, DWRD iwdt, DWRD ihgt, BYTE ver)
  { // File Version 1.ver  March 1995  RedWolf Design
  DWRD bufsize=iwdt*ihgt;
  SCopy("AGC",agc->head.id,3);
  agc->head.ver[0]=1; agc->head.ver[1]=ver;
  agc->head.wdt=iwdt; agc->head.hgt=ihgt;
  GetDAC(0,256,agc->head.cpal);
  if (!(agc->buf=new BYTE[iwdt*ihgt])) return 0;
  while (bufsize>0) { bufsize--; agc->buf[bufsize]=0; }
  return 1;
  }

void DestroyAGC(AGCTYPE *agc)
  {
  if (agc->buf) delete [] agc->buf;
  agc->buf=0;
  }

BYTE CopyAGC(AGCTYPE *fagc, AGCTYPE *tagc)
  {
  DWRD bufsize=(DWRD)tagc->head.wdt*(DWRD)tagc->head.hgt;
  BYTE huge *fmem=fagc->buf;
  BYTE huge *tmem=tagc->buf;
  if (!fagc->buf || !tagc->buf) return 0;
  if ((fagc->head.wdt!=tagc->head.wdt) || (fagc->head.hgt!=tagc->head.hgt)) return 0;
  tagc->head=fagc->head;
  while (bufsize>0) { bufsize--; tmem[bufsize]=fmem[bufsize]; }
  return 1;
  }

void AGCSPix(AGCTYPE *agc, WORD x, WORD y, BYTE nval)
  {
  if (Inside(x,0,agc->head.wdt-1) && Inside(y,0,agc->head.hgt-1))
    agc->buf[x+y*agc->head.wdt]=nval;
  }

BYTE AGCGPix(AGCTYPE *agc, WORD x, WORD y)
  {
  if (Inside(x,0,agc->head.wdt-1) && Inside(y,0,agc->head.hgt-1))
    return agc->buf[x+y*agc->head.wdt];
  else return 0;
  }

void ScrambleAGC(AGCTYPE *agc, BYTE *scram)
  {
  DWRD cnt;
  DWRD bufsize=(DWRD)agc->head.wdt*(DWRD)agc->head.hgt;
  BYTE *scrptr=scram;
  if (!agc->buf) return;
  if (scrptr && *scrptr)
    for (cnt=0; cnt<bufsize; cnt++)
      {
      agc->buf[cnt]^=(*scrptr);
      scrptr++; if (!(*scrptr)) scrptr=scram;
      }
  }

BYTE LoadAGC(char *fname, AGCTYPE *agc, BYTE *scram)
  { // File Version 1.0/1.1  March/April 1995  RedWolf Design
  int fhnd;
  DWRD cnt;
  DWRD bufsize,bufcnt;
//  const WORD RLEBufSize=5000;
  BYTE *rlebuf,fbuf,fbuf2;
  BYTE huge *ibuft;
  DestroyAGC(agc);
  if (!DOSOpen(fname,&fhnd)) return 1;
  if (!DOSRead(fhnd,&(agc->head),sizeof(AGCHEADER))) { DOSClose(fhnd); return 2; }
  if (!SEqual(agc->head.id,"AGC")) { DOSClose(fhnd); return 3; }
  bufsize=(DWRD)agc->head.wdt*(DWRD)agc->head.hgt;
  if (!(agc->buf=new BYTE [bufsize])) { DOSClose(fhnd); return 5; }
  switch (agc->head.ver[0]*10+agc->head.ver[1])
    {
    case 10: // AGC 1.0
      if (!DOSRead(fhnd,agc->buf,bufsize))
	{ DOSClose(fhnd); delete [] agc->buf; agc->buf=0; return 2; }
      break;
    case 11: // AGC 1.1
//      if (!(rlebuf=new BYTE [RLEBufSize])) // Slow RLE load
//	{
	ibuft=agc->buf; bufcnt=0;
	while (bufcnt<bufsize)
	  {
	  if (!DOSRead(fhnd,&fbuf,1))
	    { DOSClose(fhnd); delete [] agc->buf; agc->buf=0; return 2; }
	  if (fbuf>=192)
	    {
	    fbuf-=192;
	    if (!DOSRead(fhnd,&fbuf2,1))
	      { DOSClose(fhnd); delete [] agc->buf; agc->buf=0; return 2; }
	    for (cnt=0; cnt<fbuf; cnt++) { *ibuft=fbuf2; ibuft++; }
	    }
	  else
	    { *ibuft=fbuf; ibuft++; }
	  }
/*	}
      else // Fast RLE load
	{

	delete [] rlebuf;
	}*/
      break;
    default: // Incorrect version
      DOSClose(fhnd); delete [] agc->buf; agc->buf=0; return 4;
    }
  ScrambleAGC(agc,scram);
  DOSClose(fhnd);
  return 0;
  }

BYTE SaveAGC(char *fname, AGCTYPE *agc, BYTE *scram, BYTE ver)
  { // File Version 1.ver  March 1995  RedWolf Design
  int fhnd;
  DWRD bufsize=(DWRD)agc->head.wdt*(DWRD)agc->head.hgt,bufcnt;
//  const WORD RLEBufSize=5000;
  BYTE *rlebuf,fbuf[2];
  BYTE huge *ibufp;
  agc->head.ver[1]=ver;
  ScrambleAGC(agc,scram);
  if (!DOSCreate(fname,&fhnd)) return 6;
  if (!DOSWrite(fhnd,&agc->head,sizeof(AGCHEADER))) { DOSClose(fhnd); return 2; }
  switch (agc->head.ver[0]*10+agc->head.ver[1])
    {
    case 10: // AGC 1.0
      if (!DOSWrite(fhnd,agc->buf,bufsize))
	{ DOSClose(fhnd); return 2; }
      break;
    case 11: // AGC 1.1
//      if (!(rlebuf=new BYTE [RLEBufSize])) // Slow RLE save
//	{
	ibufp=agc->buf; bufcnt=0;  // fbuf[0] RLen  fbuf[1] PVal
	do
	  {
	  fbuf[1]=*ibufp; fbuf[0]=1; ibufp++; bufcnt++;
	  while ((bufcnt<bufsize) && (*ibufp==fbuf[1]) && (fbuf[0]<=60))
	    { fbuf[0]++; ibufp++; bufcnt++; }
	  if ((fbuf[0]==1) && (fbuf[1]<=191))
	    {
	    if (!DOSWrite(fhnd,&fbuf[1],1)) { DOSClose(fhnd); return 2; }
	    }
	  else
	    {
	    fbuf[0]+=192;
	    if (!DOSWrite(fhnd,fbuf,2)) { DOSClose(fhnd); return 2; }
	    }
	  }
	while (bufcnt<bufsize);
/*	}
      else // Fast RLE save
	{

	delete [] rlebuf;
	}*/
      break;
    }
  DOSClose(fhnd);
  ScrambleAGC(agc,scram);
  return 0;
  }

char *AGCErrMsg(BYTE errnum)
  {
  const int AGCMaxErr=7;
  static char *msgptr[AGCMaxErr+1]={"No error",
				    "File not found",
				    "File error",
				    "Not an AGC file",
				    "Incorrect AGC version",
				    "Insufficient memory",
				    "Cannot create file",
				    "Undefined error code"};
  if (!Inside(errnum,0,AGCMaxErr)) errnum=AGCMaxErr;
  return msgptr[errnum];
  }

//------------------------- VGA4PGE Functions --------------------------------

void AGC2Page(AGCTYPE *agc, BYTE tpge, WORD tx, WORD ty)
  {
  DWRD cnt,cnt2;
  BYTE huge *bptr=agc->buf;
  LPage(tpge);
  for (cnt=0; cnt<agc->head.hgt; cnt++,ty++)
    for (cnt2=0; cnt2<agc->head.wdt; cnt2++,bptr++)
      SPixF(tx+cnt2,ty,*bptr);
  }

BYTE Page2AGC(AGCTYPE *agc, BYTE fpge, WORD fx, WORD fy, WORD wdt, WORD hgt)
  {
  DWRD cnt,cnt2;
  BYTE huge *bptr;
  if (!NewAGC(agc,wdt,hgt,0)) return 0;
  bptr=agc->buf;
  LPage(fpge);
  for (cnt=0; cnt<agc->head.hgt; cnt++,fy++)
    for (cnt2=0; cnt2<agc->head.wdt; cnt2++,bptr++)
      *bptr=GPixF(fx+cnt2,fy);
  GetDAC(0,256,agc->head.cpal);
  return 1;
  }

BYTE LoadAGC2Page(char *fname, BYTE tpge, WORD tx, WORD ty, WORD *iwdt, WORD *ihgt, BYTE *palptr, BYTE *scram)
  {
  AGCTYPE tagc;
  BYTE pres;
  pres=LoadAGC(fname,&tagc,scram);
  if (pres) return pres;
  AGC2Page(&tagc,tpge,tx,ty);
  if (palptr) MemCopy(tagc.head.cpal,palptr,sizeof(CPALTYPE));
  else SetDAC(0,256,tagc.head.cpal);
  if (iwdt) *iwdt=tagc.head.wdt; if (ihgt) *ihgt=tagc.head.hgt;
  DestroyAGC(&tagc);
  return 0;
  }

BYTE SaveAGCFrPage(char *fname, BYTE fpge, WORD fx, WORD fy, WORD iwdt, WORD ihgt, BYTE *scram, BYTE ver)
  {
  AGCTYPE tagc;
  BYTE pres;
  if (!Page2AGC(&tagc,fpge,fx,fy,iwdt,ihgt)) return 5;
  pres=SaveAGC(fname,&tagc,scram,ver);
  if (pres) return pres;
  DestroyAGC(&tagc);
  return 0;
  }

// Old VGA4PGE Functions

BYTE SaveAGCFrPageOld(char *fname, BYTE fpge, int fx, int fy, WORD wdt, WORD hgt, BYTE *palptr, BYTE *scram)
  { // File Version 1.0  October 1994  RedWolf Design
  AGCHEADER head;
  BYTE *sbuf,*scrptr=scram;
  int fhnd;
  WORD xcnt,ycnt;
  SCopy("AGC",head.id,3); head.ver[0]=1; head.ver[1]=0;
  head.wdt=wdt; head.hgt=hgt;
  if (palptr) MemCopy(palptr,head.cpal,768); else GetDAC(0,256,head.cpal);
  if (!(sbuf=new BYTE [(long)wdt*(long)hgt])) return 1;
  if (!DOSCreate(fname,&fhnd)) { delete [] sbuf; return 2; }
  if (!DOSWrite(fhnd,&head,sizeof(AGCHEADER))) { DOSClose(fhnd); delete [] sbuf; return 2; }
  LPage(fpge);
  for (ycnt=0; ycnt<hgt; ycnt++) for (xcnt=0; xcnt<wdt; xcnt++)
    if (scrptr && *scrptr) { sbuf[xcnt+ycnt*wdt]=GPixF(fx+xcnt,fy+ycnt) ^ *scrptr; scrptr++; if (!(*scrptr)) scrptr=scram; }
    else sbuf[xcnt+ycnt*wdt]=GPixF(fx+xcnt,fy+ycnt);
  if (!DOSWrite(fhnd,sbuf,wdt*hgt)) { DOSClose(fhnd); delete [] sbuf; return 2; }
  DOSClose(fhnd);
  delete [] sbuf;
  return 0; // 0:NoError 1:InsufMem 2:CannotCreate 3:FileError
  }

BYTE LoadAGC2PageOld(char *fname, BYTE tpge, int tx, int ty, WORD *iwdt, WORD *ihgt, BYTE *palptr, BYTE *scram)
  { // File Version 1.0  October 1994  RedWolf Design
  AGCHEADER head;
  BYTE *fbuf,sfbuf,*scrptr=scram;
  int fhnd;
  WORD xcnt,ycnt;
  if (!DOSOpen(fname,&fhnd)) return 2;
  if (!DOSRead(fhnd,&head,sizeof(AGCHEADER))) { DOSClose(fhnd); return 3; }
  if (!SEqual(head.id,"AGC")) { DOSClose(fhnd); return 4; }
  if (head.ver[0]*10+head.ver[1]>10) { DOSClose(fhnd); return 1; }
  LPage(tpge);
  if (!(fbuf=new BYTE [head.wdt]))
    for (ycnt=0; ycnt<head.hgt; ycnt++) for (xcnt=0; xcnt<head.wdt; xcnt++)
      {
      if (!DOSRead(fhnd,&sfbuf,1)) { DOSClose(fhnd); return 3; }
      if (scrptr && *scrptr) { SPixF(tx+xcnt,ty+ycnt,sfbuf ^ *scrptr); scrptr++; if (!(*scrptr)) scrptr=scram; }
      else SPixF(tx+xcnt,ty+ycnt,sfbuf);
      }
  else
    {
    for (ycnt=0; ycnt<head.hgt; ycnt++)
      if (!DOSRead(fhnd,fbuf,head.wdt)) { DOSClose(fhnd); delete [] fbuf; return 3; }
      else for (xcnt=0; xcnt<head.wdt; xcnt++)
	     if (scrptr && *scrptr) { SPixF(tx+xcnt,ty+ycnt,fbuf[xcnt] ^ *scrptr); scrptr++; if (!(*scrptr)) scrptr=scram; }
	     else SPixF(tx+xcnt,ty+ycnt,fbuf[xcnt]);
    delete [] fbuf;
    }
  DOSClose(fhnd);
  if (palptr) MemCopy(head.cpal,palptr,768); else SetDAC(0,256,head.cpal);
  if (iwdt) *iwdt=head.wdt; if (ihgt) *ihgt=head.hgt;
  return 0; // 0:NoError 1:NotSupportedAGCVer 2:NotFound 3:FileError 4:NoAGC
  }

BYTE LoadAGC2PageStdOld(char *fname, BYTE tpge)
  {
  return LoadAGC2PageOld(fname,tpge,0,0,0,0,0,0);
  }