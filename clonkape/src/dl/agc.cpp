/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Support for the Alpha Graphics file format (from AGC.CPP).

   An AGC file starts with "AGC", the version (1.0 raw pixels or 1.1 run
   length encoded), width and height as 16 bit words and a 768 byte palette
   with 6 bit color values. The pixels are XORed with a password that
   repeats over the picture. */

#include "platform.h"

#include <vector>

static const int AGCHeadSize=3+2+2+2+768;

const char *AGCErrMsg(BYTE errnum)
  {
  const int AGCMaxErr=7;
  static const char *msgptr[AGCMaxErr+1]={"No error",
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

static BYTE ReadAGC(int fhnd, BYTE *head, std::vector<BYTE> &buf)
  {
  if (!DOSRead(fhnd,head,AGCHeadSize)) return 2;
  if ((head[0]!='A') || (head[1]!='G') || (head[2]!='C')) return 3;
  DWRD wdt=head[5] | (head[6]<<8), hgt=head[7] | (head[8]<<8);
  DWRD bufsize=wdt*hgt;
  buf.assign(bufsize,0);
  switch (head[3]*10+head[4])
    {
    case 10: // AGC 1.0
      if (!DOSRead(fhnd,buf.data(),bufsize)) return 2;
      break;
    case 11: // AGC 1.1
      {
      DWRD bufcnt=0;
      BYTE fbuf,fbuf2;
      while (bufcnt<bufsize)
        {
        if (!DOSRead(fhnd,&fbuf,1)) return 2;
        if (fbuf>=192)
          {
          if (!DOSRead(fhnd,&fbuf2,1)) return 2;
          for (fbuf-=192; fbuf && (bufcnt<bufsize); fbuf--) buf[bufcnt++]=fbuf2;
          }
        else
          buf[bufcnt++]=fbuf;
        }
      break;
      }
    default: // Incorrect version
      return 4;
    }
  return 0;
  }

// Port: reads, decodes and unscrambles a whole file into memory, shared by
// LoadAGC and LoadAGCImage.
static BYTE DecodeAGC(const char *fname, BYTE *head, std::vector<BYTE> &buf, const char *scram)
  {
  int fhnd;
  if (!DOSOpen(fname,&fhnd)) return 1;
  BYTE rval=ReadAGC(fhnd,head,buf);
  DOSClose(fhnd);
  if (rval) return rval;
  if (scram && *scram) // ScrambleAGC
    {
    const char *scrptr=scram;
    for (BYTE &pix : buf)
      {
      pix^=(BYTE) *scrptr;
      scrptr++; if (!*scrptr) scrptr=scram;
      }
    }
  return 0;
  }

BYTE LoadAGC(const char *fname, BYTE tpge, int tx, int ty, WORD *iwdt, WORD *ihgt, BYTE *palptr, const char *scram)
  {
  BYTE head[AGCHeadSize];
  std::vector<BYTE> buf;
  BYTE rval=DecodeAGC(fname,head,buf,scram);
  if (rval) return rval;
  int wdt=head[5] | (head[6]<<8), hgt=head[7] | (head[8]<<8);
  DLLPage(tpge); // AGC2Page
  for (int ycnt=0; ycnt<hgt; ycnt++)
    for (int xcnt=0; xcnt<wdt; xcnt++)
      DLSPixF(tx+xcnt,ty+ycnt,buf[ycnt*wdt+xcnt]);
  if (palptr) memcpy(palptr,head+9,768);
  else SetDAC(0,256,head+9);
  if (iwdt) *iwdt=wdt;
  if (ihgt) *ihgt=hgt;
  return 0;
  }

BYTE LoadAGCImage(const char *fname, std::vector<BYTE> &pixels, WORD *iwdt, WORD *ihgt, BYTE *palptr, const char *scram)
  {
  BYTE head[AGCHeadSize];
  BYTE rval=DecodeAGC(fname,head,pixels,scram);
  if (rval) return rval;
  if (iwdt) *iwdt=head[5] | (head[6]<<8);
  if (ihgt) *ihgt=head[7] | (head[8]<<8);
  if (palptr) memcpy(palptr,head+9,768);
  return 0;
  }
