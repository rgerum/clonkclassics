/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Emulation of the VGA4 module (VGA4_ASM.ASM and VGA4.C).

   In mode X every byte of the 64 KB window at A000:0000 addresses four
   pixels, one in each bit plane. A page is 16000 bytes and starts every
   16 KB (segment A000h+page*400h), so the four pages fill the window.
   Offsets are 16 bit and wrap like they did in the original code; whatever
   ends up outside the window is lost on writing and reads as zero.

   The planes are stored interleaved, which makes the memory a linear
   picture: page p, pixel (x,y) is PlatformVRAM[p*0x10000+y*320+x]. */

#include "../standard.h"
#include "../vga4.h"
#include "platform.h"

int MaxX=319,MaxY=199;

static BYTE LPg=0;

// Address of the four-pixel group at plane offset off of page pge, or -1
// if it lies outside the video window.
static inline long GroupAddr(BYTE pge, WORD off)
  {
  long addr=(long)(pge & 3)*0x4000+off;
  if (addr>=0x10000) return -1;
  return addr*4;
  }

static inline WORD PixOffset(int x, int y)
  {
  return (WORD)(80*(WORD)y+((WORD)x>>2));
  }

int IsVGA(void) { return 1; }

void InitVGA(void)
  {
  memset(PlatformVRAM,0,sizeof(PlatformVRAM));
  LPg=0; PlatformSetVisiblePage(0);
  }

void CloseVGA(void) { }

void SPixA(int x, int y, BYTE col)
  {
  long addr=GroupAddr(LPg,PixOffset(x,y));
  if (addr>=0) PlatformVRAM[addr+(x & 3)]=col;
  }

BYTE GPixA(int x, int y)
  {
  long addr=GroupAddr(LPg,PixOffset(x,y));
  if (addr>=0) return PlatformVRAM[addr+(x & 3)];
  return 0;
  }

void LPage(BYTE page) { LPg=page & 3; }

void PPage(BYTE page)
  {
  PlatformSetVisiblePage(page & 3);
  PlatformWaitRetrace();
  }

// Latch copy of whole four-pixel groups: hgt rows of wdt groups. With a
// mask, each group takes the next four mask bits as its plane mask.
static void LatchCopy(BYTE fpge, WORD si, BYTE tpge, WORD di, int wdt, int hgt, const BYTE *bmask)
  {
  WORD skip=80-wdt;
  long nibble=0;
  for (int row=0; row<hgt; row++)
    {
    for (int col=0; col<wdt; col++)
      {
      int planes=0xF;
      if (bmask) { planes=(bmask[nibble>>1]>>((nibble & 1)*4)) & 0xF; nibble++; }
      long from=GroupAddr(fpge,si), to=GroupAddr(tpge,di);
      for (int p=0; p<4; p++)
        if (planes & (1<<p))
          if (to>=0) PlatformVRAM[to+p]=(from>=0) ? PlatformVRAM[from+p] : 0;
      si++; di++;
      }
    si+=skip; di+=skip;
    }
  }

void BMove(BYTE fpge,int fx,int fy,BYTE tpge,int tx,int ty,BYTE wdt,BYTE hgt,const BYTE *bmask)
  {
  LatchCopy(fpge,PixOffset(fx,fy),tpge,PixOffset(tx,ty),wdt>>2,hgt,bmask);
  }

void B4Move(BYTE fpge,int fx,int fy,BYTE tpge,int tx,int ty,BYTE wdt,BYTE hgt)
  {
  LatchCopy(fpge,(WORD)(80*(WORD)fy+(WORD)fx),tpge,(WORD)(80*(WORD)ty+(WORD)tx),wdt,hgt,NULL);
  }

void CPage(BYTE fpge, BYTE tpge)
  {
  LatchCopy(fpge,0,tpge,0,80,200,NULL);
  }

void CPageY(BYTE fpge, BYTE fy, BYTE tpge, BYTE ty, BYTE hgt)
  {
  B4Move(fpge,0,fy,tpge,0,ty,40,hgt);
  B4Move(fpge,40,fy,tpge,40,ty,40,hgt);
  }

//--------------------------------- DAC --------------------------------------

void GetDAC(int first, int num, void *bufptr)
  {
  BYTE *buf=(BYTE*)bufptr;
  for (int cnt=0; cnt<num; cnt++)
    for (int c=0; c<3; c++)
      buf[3*cnt+c]=PlatformDAC[(first+cnt) & 255][c];
  }

void SetDAC(int first, int num, void *bufptr)
  {
  BYTE *buf=(BYTE*)bufptr;
  for (int cnt=0; cnt<num; cnt++)
    for (int c=0; c<3; c++)
      PlatformDAC[(first+cnt) & 255][c]=buf[3*cnt+c] & 63;
  }

void SetColor(COLOR *pal, BYTE col, BYTE red, BYTE green, BYTE blue)
  {
  pal[col].b.red=red; pal[col].b.green=green; pal[col].b.blue=blue;
  }

void FadeColor(COLOR *pal, BYTE fcol, BYTE tcol)
  {
  long cnt,ccnt,flen;
  long cdis[3];

  if (!pal || (fcol>=tcol)) return;

  flen=tcol-fcol;
  for (ccnt=0; ccnt<3; ccnt++)
    cdis[ccnt]=pal[tcol].RGB[ccnt]-pal[fcol].RGB[ccnt];

  for (cnt=0; cnt<=flen; cnt++)
    for (ccnt=0; ccnt<3; ccnt++)
      pal[fcol+cnt].RGB[ccnt]=pal[fcol].RGB[ccnt]+cdis[ccnt]*cnt/flen;
  }

static COLOR FadeFPal[256];
static COLOR *FadeTPal;
static int FadeSteps,FadeCStep;

void InitFadeDAC(COLOR *tpal, int steps)
  {
  GetDAC(0,256,FadeFPal);
  FadeTPal=tpal;
  FadeSteps=steps; FadeCStep=0;
  }

BYTE FadeDAC(void)
  {
  COLOR cpal[256];
  int cnt2,cnt3;
  FadeCStep++; if (FadeCStep>FadeSteps) return 0;
  for (cnt2=0; cnt2<256; cnt2++)
    for (cnt3=0; cnt3<3; cnt3++)
      cpal[cnt2].RGB[cnt3]=FadeFPal[cnt2].RGB[cnt3]+FadeCStep*(FadeTPal[cnt2].RGB[cnt3]-FadeFPal[cnt2].RGB[cnt3])/FadeSteps;
  SetDAC(0,256,cpal);
  return 1;
  }
