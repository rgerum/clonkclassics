/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard VGA library 1.7 from 1994-1996 */

/* This is purely nostalgic. Use at your own risk. No support. */

//------------------------------ Headers -------------------------------------

#include <dos.h>
#include <conio.h>
#include <stdio.h>

#include <standard.h>

#include <vgabase.h>

//--------------------------------- DAC --------------------------------------

typedef union { struct { BYTE red, green, blue; } b; BYTE RGB[3]; } COLOR;

void GetDAC(int first, int num, void far *bufptr)
  {
  union REGS Regs;
  struct SREGS SRegs;
  Regs.x.ax=0x1017;
  Regs.x.bx=first;
  Regs.x.cx=num;
  Regs.x.dx=FP_OFF(bufptr);
  SRegs.es=FP_SEG(bufptr);
  int86x(0x10,&Regs,&Regs,&SRegs);
  }

void SetDAC(int first, int num, void far *bufptr)
  {
  union REGS Regs;
  struct SREGS SRegs;
  Regs.x.ax=0x1012;
  Regs.x.bx=first;
  Regs.x.cx=num;
  Regs.x.dx=FP_OFF(bufptr);
  SRegs.es=FP_SEG(bufptr);
  int86x(0x10,&Regs,&Regs,&SRegs);
  }

/*BYTE SaveDAC(char *fname)
  {
  CPALTYPE cpal;
  int fhnd; WORD fcnt;
  GetDAC(0,256,&cpal);
  if (_dos_creat(fname,_A_NORMAL,&fhnd)!=0) return 0;
  if (!((_dos_write(fhnd,cpal,768,&fcnt)==0) && (fcnt==768)))
    { _dos_close(fhnd); return 0; }
  _dos_close(fhnd);
  return 1;
  }

BYTE LoadDAC(char *fname)
  {
  CPALTYPE cpal;
  int fhnd; WORD fcnt;
  if (_dos_open(fname,_A_NORMAL,&fhnd)!=0) return 0;
  if (!((_dos_read(fhnd,cpal,768,&fcnt)==0) && (fcnt==768)))
    { _dos_close(fhnd); return 0; }
  else
    SetDAC(0,256,&cpal);
  _dos_close(fhnd);
  return 1;
  }*/

BYTE LoadCPal(char *fname, COLOR *tpal, int num)
  {
  int fhnd,cnt; WORD fcnt;
  if (_dos_open(fname,_A_NORMAL,&fhnd)!=0) return 0;
  for (cnt=0; cnt<num; cnt++)
    if (!((_dos_read(fhnd,tpal+cnt,768,&fcnt)==0) && (fcnt==768)))
      { _dos_close(fhnd); return 0; }
  _dos_close(fhnd);
  return 1;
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


COLOR FadeFPal[256];
COLOR *FadeTPal;
int FadeSteps,FadeCStep;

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

//-------------------------- VGA Funtcions ----------------------------------

int MxVPX1=0,MxVPY1=0,MxVPX2=MaxX,MxVPY2=MaxY;

int VPX1=MxVPX1,VPY1=MxVPY1,VPX2=MxVPX2,VPY2=MxVPY2;

void Viewport(int vpx1, int vpy1, int vpx2, int vpy2)
  {
  VPX1=vpx1; VPX2=vpx2; VPY1=vpy1; VPY2=vpy2;
  }

void NoViewport(void)
  {
  VPX1=MxVPX1; VPX2=MxVPX2; VPY1=MxVPY1; VPY2=MxVPY2;
  }

inline void SPixF(int pxx, int pxy, BYTE pxc)
  {
  if (Inside(pxx,VPX1,VPX2) && Inside(pxy,VPY1,VPY2)) SPixA(pxx,pxy,pxc);
  }

inline BYTE GPixF(int pxx, int pxy)
  {
  if (Inside(pxx,MxVPX1,MxVPX2) && Inside(pxy,MxVPY1,MxVPY2)) return GPixA(pxx,pxy);
  return 0;
  }

void DLine(int x1, int y1, int x2, int y2, BYTE color)
  {
  int d,dx,dy,aincr,bincr,xincr,yincr,x,y;
  if (Abs(x2-x1)<Abs(y2-y1))
    {
    if (y1>y2) { Swap(x1,x2); Swap(y1,y2); }
    xincr=(x2>x1) ? 1 : -1;
    dy=y2-y1; dx=Abs(x2-x1);
    d=2*dx-dy; aincr=2*(dx-dy); bincr=2*dx; x=x1; y=y1;
    SPixF(x,y,color);
    for (y=y1+1; y<=y2; ++y)
      {
      if (d>=0) { x+=xincr; d+=aincr; }
      else d+=bincr;
      SPixF(x,y,color);
      }
    }
  else
    {
    if (x1>x2) { Swap(x1,x2); Swap(y1,y2); }
    yincr=(y2>y1) ? 1 : -1;
    dx=x2-x1; dy=Abs(y2-y1);
    d=2*dy-dx; aincr=2*(dy-dx); bincr=2*dy; x=x1; y=y1;
    SPixF(x,y,color);
    for (x=x1+1; x<=x2; ++x)
      {
      if (d>=0) { y+=yincr; d+=aincr; }
      else d+=bincr;
      SPixF(x,y,color);
      }
    }
  }

void DFrame(int x1,int y1,int x2,int y2,BYTE color)
  {
  register int cnt;
  if (x2<x1) Swap(x1,x2);
  if (y2<y1) Swap(y1,y2);
  for (cnt=x1; cnt<=x2; cnt++)
    { SPixF(cnt,y1,color); SPixF(cnt,y2,color); }
  for (cnt=y1; cnt<=y2; cnt++)
    { SPixF(x1,cnt,color); SPixF(x2,cnt,color); }
  }

void DBox(int x1,int y1,int x2,int y2,BYTE color)
  {
  register int cnt,cnt2;       // doesn't draw Boxes all outside Viewport
  if (x2<x1) Swap(x1,x2);
  if (y2<y1) Swap(y1,y2);
  x1=BoundBy(x1,VPX1,VPX2); x2=BoundBy(x2,VPX1,VPX2);
  y1=BoundBy(y1,VPY1,VPY2); y2=BoundBy(y2,VPY1,VPY2);
  for (cnt=y1; cnt<=y2; cnt++)
    for (cnt2=x1; cnt2<=x2; cnt2++)
      SPixA(cnt2,cnt,color);
  }

void DFill(int fx, int fy, BYTE col)
  {
  BYTE bcol;
  int hlxcnt,hlx1,hlx2,nhlx;
  bcol=GPixF(fx,fy);
  if (bcol==col) return;
  hlx1=fx; hlx2=fx;
  for (nhlx=fx; (GPixF(nhlx,fy)==bcol) && (nhlx>=VPX1); nhlx--)
    { SPixF(nhlx,fy,col); hlx1=nhlx; }
  if (fx<VPX2)
    for (nhlx=fx+1; (GPixF(nhlx,fy)==bcol) && (nhlx<=VPX2); nhlx++)
      { SPixF(nhlx,fy,col); hlx2=nhlx; }
  if (fy>VPY1)
    for (hlxcnt=hlx1; hlxcnt<=hlx2; hlxcnt++)
      if (GPixF(hlxcnt,fy-1)==bcol)
	DFill(hlxcnt,fy-1,col);
  if (fy<VPY2)
    for (hlxcnt=hlx1; hlxcnt<=hlx2; hlxcnt++)
      if (GPixF(hlxcnt,fy+1)==bcol)
	DFill(hlxcnt,fy+1,col);
  }

void ClPage(void)
  {
  DBox(0,0,319,199,0);
  }

//------------------------------- VGAFONT ------------------------------------

const int MaxSOut=80;

DWRD FnBas[35];
BYTE FntDef=0;

void DefFont(void)
  {
  static char *lines2[35]={"nn    x x x  xx  x x x  x   xx  ", // Chrs 32-41
			   "nn    x x x xxx    x x  x  x  x ",
			   "nn    x    x xx x x  x     x  x ",
			   "nn           xxx x   x     x  x ",
			   "nn    x      xx  x x x      xx  ",
			   "nn                 xxxx x xxxxxx", // Chrs 42-51
			   "nnx x x            xx xxx   x  x",
			   "nn x xxx   xxx    x x x x xxx xx",
			   "nnx x x  x       x  x x x x    x",
			   "nn      x      x x  xxxxxxxxxxxx",
			   "nnx  xxxxxxxxxxxxxxx        x   ", // Chrs 52-61
			   "nnx xx  x    xx xx x x  x  x xxx",
			   "nnxxxxxxxxx x xxxxxx      x     ",
			   "nn  x  xx x x x x  x x  x  x xxx",
			   "nn  xxxxxxx x xxx  x   x    x   ",
			   "nnx  xx  x  x xx xxxxx xxxxxxxxx", // Chrs 62-71
			   "nn x   xx xx xx xx  x xx  x  x  ",
			   "nn  x x  x x xxx x  x xxx xx x x",
			   "nn x       xxxx xx  x xx  x  x x",
			   "nnx   x    x xxxxxxxxx xxxx  xxx",
			   "nnx xxxxxxxx xx  x xx xxxxxxxxxx", // Chrs 72-81
			   "nnx x x   xx xx  xxxxxxx xx xx x",
			   "nnxxx x   xxx x  xxxxxxx xxxxx x",
			   "nnx x x x xx xx  x xxxxx xx  xxx",
			   "nnx xxxx x x xxxxx xx xxxxx  xxx",
			   "nnxxxxxxxxxx xx xx xx xx xxxx xx", // Chrs 82-91
			   "nnx xx   x x xx xx xx xx x  x x ",
			   "nnxxxxxx x x xx xxxx x  x  x  x ",
			   "nnxx   x x x xx xxxxx x x x   x ",
			   "nnx xxxx x xxx x x xx x x xxx xx",
			   "nnx  xx                x xx xx x", // Chrs 92-101
			   "nnx   x                 x       ",
			   "nn x  x                x xxxxx x",
			   "nn  x x                xxxx xx x",
			   "nn  xxx    xxx         x xxxxxxx"};

  int lcnt,bcnt;
  for (lcnt=0; lcnt<35; lcnt++)         // not used: 94,96,97,98
    {
    FnBas[lcnt]=0;
    for (bcnt=0; bcnt<32; bcnt++)
      {
      FnBas[lcnt]<<=1;
      if (*(lines2[lcnt]+bcnt)!=32)
	FnBas[lcnt]|=1;
      }
    }
  FntDef=1;
  }

BYTE COut(BYTE chr, int tx, int ty, BYTE fcol, int bcol)
  {
  int lcnt,bcnt;
  DWRD lbuf;
  if (!FntDef) DefFont();
  if (Inside(chr,97,122)) chr-=32;
  if (chr==124) chr=38;
  if ((chr==132) || (chr==142)) chr=99;
  if ((chr==148) || (chr==153)) chr=100;
  if ((chr==129) || (chr==154)) chr=101;
  if (chr==248) chr=64;
  if (Inside(chr,32,101))
    {
    chr-=32;
    for (lcnt=0; lcnt<5; lcnt++)
      {
      lbuf=FnBas[(chr/10)*5+lcnt];
      lbuf>>=((9-chr%10)*3);
      for (bcnt=0; bcnt<3; bcnt++)
	{
	if (lbuf & 1) SPixF(tx+2-bcnt,ty+lcnt,fcol);
	if ((!(lbuf & 1)) && (bcol>=0)) SPixF(tx+2-bcnt,ty+lcnt,bcol);
	lbuf>>=1;
	}
      }
    if (bcol>=0) DFrame(tx+3,ty,tx+3,ty+4,bcol);
    return 1;
    }
  return 0;
  }

int CSLen(BYTE *sptr)
  {
  int rval=0;
  if (!sptr) return 0;
  while (*sptr && (rval<MaxSOut))
    if ((*sptr==128) || (*sptr==232)) sptr+=2;
    else { *sptr++; rval++; }
  return rval;
  }

void SOut(BYTE *sptr, int tx, int ty, BYTE fcol, int bcol=-1, BYTE form=0)
  {
  int lenchk=0;
  if (form) tx+=(form==2)-CSLen(sptr)*(2+2*(form==2));
  while (*sptr && (lenchk<MaxSOut))
    {
    if (*sptr==128) { sptr++; fcol=*sptr; } // Change Color
    else { COut(*sptr,tx,ty,fcol,bcol); tx+=4; }
    sptr++; lenchk++;
    }
  }

void SOutS(BYTE *sptr, int tx, int ty, BYTE fcol, BYTE bcol, BYTE form=0)
  {
  int lenchk=0;
  if (form) tx+=(form==2)-CSLen(sptr)*(2+2*(form==2));
  while (*sptr && (lenchk<MaxSOut))
    {
    if (*sptr==128) { sptr++; fcol=*sptr; } // Change Color
    else { COut(*sptr,tx+1,ty+1,bcol,-1); COut(*sptr,tx,ty,fcol,-1); tx+=4; }
    sptr++; lenchk++;
    }
  }

void TOut(BYTE *tptr, int tx, int ty, BYTE fcol, int bcol=-1, BYTE form=0)
  {
  BYTE *cptr=tptr;
  while (*cptr) { if (*cptr==124) { *cptr=0; SOut(tptr,tx,ty,fcol,bcol,form); *cptr=124; ty+=6; tptr=cptr+1; } cptr++; }
  SOut(tptr,tx,ty,fcol,bcol,form);
  }

void TOutS(BYTE *tptr, int tx, int ty, BYTE fcol, int bcol, BYTE form=0)
  {
  BYTE *cptr=tptr;
  while (*cptr) { if (*cptr==124) { *cptr=0; SOutS(tptr,tx,ty,fcol,bcol,form); *cptr=124; ty+=6; tptr=cptr+1; } cptr++; }
  SOutS(tptr,tx,ty,fcol,bcol,form);
  }

void TOutSt(BYTE *tptr, int *mwdt, int *mhgt)
  {
  int cwdt=0;
  *mwdt=0; *mhgt=1;
  while (*tptr)
    {
    cwdt++; if (cwdt>*mwdt) *mwdt=cwdt;
    if (*tptr==124) { cwdt=0; (*mhgt)++; }
    tptr++;
    }
  }

void FTOut(BYTE *tptr, int tx, int ty, int wdt, int hgt, BYTE fcol, int bcol=-1, BYTE form=0)
  {
  BYTE lbuf[82],linefull,textend;
  int cx,cy,wlen,llen;

  if (!tptr) { SOut("NULL PTR TEXT",tx,ty,15); return; }

  wdt=BoundBy(wdt+1,1,80); hgt=BoundBy(hgt,1,33);
  // (wdt+1 is correct allowance...)

  if (form==1) tx+=wdt*2; if (form==2) tx+=wdt*4;

  for (cy=0,textend=0; (cy<hgt) && !textend; cy++,ty+=6)
    {

    //for (cx=0; cx<wdt-1; cx++) lbuf[cx]='_'; lbuf[cx]=0;
    //SOut(lbuf,tx,ty,15);

    cx=0;
    lbuf[0]=0;
    linefull=0;

    // While possible, copy words to lbuf
    do
      {
      // Find end of next word (cx+wlen)
      for (wlen=0; *(tptr+cx+wlen) && (*(tptr+cx+wlen)!='|') && (*(tptr+cx+wlen)!=' '); wlen++);
      if (*(tptr+cx+wlen)=='|') linefull=1;
      if (*(tptr+cx+wlen)) wlen++; // Include pipe or space
      else textend=1;

      // Cut word if first word is longer than line
      if ((cx+wlen>wdt) && (cx==0)) wlen=wdt-1;

      // Copy if it fits into line
      if (cx+wlen<=wdt) { SCopy(tptr+cx,lbuf+cx,wlen); cx+=wlen; }
      else linefull=1;

      if (linefull) tptr+=cx;
      }
    while (!linefull && !textend);

    if (linefull) textend=0; // Last word encountered already, but still
			     // needs to be printed (into next line)

    llen=SLen(lbuf); if (llen>0) if (lbuf[llen-1]=='|') lbuf[llen-1]=0;

    // Output lbuf, advance line
    SOut(lbuf,tx,ty,fcol,bcol,form);
    }

  }

