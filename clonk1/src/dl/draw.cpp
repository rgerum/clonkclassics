/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Drawing primitives, DLG pictures, the 3x5 pixel font and sprites
   (from VGACON.H, VGAFONT.H and VGASPRTE.H). */

#include "platform.h"

#include <vector>

//------------------------- Graphic Functions --------------------------------

void DLSPixF(int pxx, int pxy, BYTE pxc)
  {
  if (Inside(pxx,VPX1,VPX2) && Inside(pxy,VPY1,VPY2))
    DLSPixA(pxx,pxy,pxc);
  }

BYTE DLGPixF(int pxx, int pxy)
  {
  if (Inside(pxx,MxVPX1,MxVPX2) && Inside(pxy,MxVPY1,MxVPY2))
    return DLGPixA(pxx,pxy);
  return 0;
  }

void DLLineF(int x1, int y1, int x2, int y2, BYTE color)
  {
  int d,dx,dy,aincr,bincr,xincr,yincr,x,y;
  if (Abs(x2-x1)<Abs(y2-y1))
    {
    if (y1>y2) { Swap(x1,x2); Swap(y1,y2); }
    xincr=(x2>x1) ? 1 : -1;
    dy=y2-y1; dx=Abs(x2-x1);
    d=2*dx-dy; aincr=2*(dx-dy); bincr=2*dx; x=x1; y=y1;
    DLSPixF(x,y,color);
    for (y=y1+1; y<=y2; ++y)
      {
      if (d>=0) { x+=xincr; d+=aincr; }
      else d+=bincr;
      DLSPixF(x,y,color);
      }
    }
  else
    {
    if (x1>x2) { Swap(x1,x2); Swap(y1,y2); }
    yincr=(y2>y1) ? 1 : -1;
    dx=x2-x1; dy=Abs(y2-y1);
    d=2*dy-dx; aincr=2*(dy-dx); bincr=2*dy; x=x1; y=y1;
    DLSPixF(x,y,color);
    for (x=x1+1; x<=x2; ++x)
      {
      if (d>=0) { y+=yincr; d+=aincr; }
      else d+=bincr;
      DLSPixF(x,y,color);
      }
    }
  }

void DLFrameF(int x1, int y1, int x2, int y2, BYTE color)
  {
  int cnt;
  if (x2<x1) Swap(x1,x2);
  if (y2<y1) Swap(y1,y2);
  for (cnt=x1; cnt<=x2; cnt++)
    { DLSPixF(cnt,y1,color); DLSPixF(cnt,y2,color); }
  for (cnt=y1; cnt<=y2; cnt++)
    { DLSPixF(x1,cnt,color); DLSPixF(x2,cnt,color); }
  }

void DLBoxF(int x1, int y1, int x2, int y2, BYTE color)
  {
  int cnt,cnt2;
  if (x2<x1) Swap(x1,x2);
  if (y2<y1) Swap(y1,y2);
  x1=BoundBy(x1,VPX1,VPX2); x2=BoundBy(x2,VPX1,VPX2);
  y1=BoundBy(y1,VPY1,VPY2); y2=BoundBy(y2,VPY1,VPY2);
  for (cnt=y1; cnt<=y2; cnt++)
    for (cnt2=x1; cnt2<=x2; cnt2++)
      DLSPixA(cnt2,cnt,color);
  }

void DLClPage(int page)
  {
  if (page>=0) DLLPage(page);
  DLBoxF(0,0,319,199,0);
  }

void DLCopyF(BYTE fpge, int fx, int fy, BYTE tpge, int tx, int ty, int wdt, int hgt, BYTE trs)
  {
  int xcnt,ycnt;
  BYTE pixv;
  for (xcnt=0; xcnt<wdt; xcnt++)
    for (ycnt=0; ycnt<hgt; ycnt++)
      {
      DLLPage(fpge);
      pixv=DLGPixF(fx+xcnt,fy+ycnt);
      if (!trs || pixv)
        {
        DLLPage(tpge);
        DLSPixF(tx+xcnt,ty+ycnt,pixv);
        }
      }
  DLLPage(tpge);
  }

// DLG: "DLG", 768 bytes palette (6 bit), 320x200 pixels. Return values:
// 0 ok, 1 out of memory, 2 file not found, 3 file error, 4 not a DLG,
// 5 picture count exceeds pages.
BYTE LoadDLG(const char *fname, BYTE tpge, BYTE pcnt)
  {
  int fhnd,cnt;
  DACARRAY cpal;
  char dlghd[4]={0,0,0,0};
  std::vector<BYTE> fbuf(64000);
  if (tpge+pcnt>4) return 5;
  if (!DOSOpen(fname,&fhnd)) return 2;
  for (cnt=tpge; cnt<tpge+pcnt; cnt++)
    {
    if (!DOSRead(fhnd,dlghd,3)) { DOSClose(fhnd); return 3; }
    if (!DLSEqual(dlghd,"DLG")) { DOSClose(fhnd); return 4; }
    if (!DOSRead(fhnd,cpal,768)) { DOSClose(fhnd); return 3; }
    if (!DOSRead(fhnd,fbuf.data(),64000)) { DOSClose(fhnd); return 3; }
    DLLPage(cnt);
    for (int pix=0; pix<64000; pix++) DLSPixA(pix%320,pix/320,fbuf[pix]);
    SetDAC(0,256,&cpal);
    }
  DOSClose(fhnd);
  return 0;
  }

//------------------------------ 3x5 Font ------------------------------------

const int MaxSOut=80;

static DWRD fnbas[35];
static BYTE fntdef=0;
BYTE SolidCol=0;

void DefFont(void)
  {
  static const char *lines2[35]={"nn    x x x  xx  x x    x   xx  ", // Chrs 32-41
                                 "nn    x x x xxx    x    x  x  x ",
                                 "nn    x    x xx x x        x  x ",
                                 "nn           xxx x         x  x ",
                                 "nn    x      xx  x x        xx  ",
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
  for (lcnt=0; lcnt<35; lcnt++)
    {
    fnbas[lcnt]=0;
    for (bcnt=0; bcnt<32; bcnt++)
      {
      fnbas[lcnt]<<=1;
      if (lines2[lcnt][bcnt]!=32) fnbas[lcnt]|=1;
      }
    }
  fntdef=1;
  }

BYTE DLCOut(BYTE chrt, int cox, int coy, BYTE color, BYTE solid)
  {
  int lcnt,bcnt;
  DWRD lbuf;
  if (!fntdef) DefFont();
  if (Inside(chrt,97,122)) chrt-=32;
  if ((chrt==132) || (chrt==142)) chrt=99;  // Ä
  if ((chrt==148) || (chrt==153)) chrt=100; // Ö
  if ((chrt==129) || (chrt==154)) chrt=101; // Ü
  if (chrt==248) chrt=64;                   // °
  if (Inside(chrt,32,101))
    {
    chrt-=32;
    for (lcnt=0; lcnt<5; lcnt++)
      {
      lbuf=fnbas[(chrt/10)*5+lcnt];
      lbuf>>=((9-chrt%10)*3);
      for (bcnt=0; bcnt<3; bcnt++)
        {
        if (lbuf & 1)
          DLSPixF(cox+2-bcnt,coy+lcnt,color);
        if ((!(lbuf & 1)) && solid)
          DLSPixF(cox+2-bcnt,coy+lcnt,SolidCol);
        lbuf>>=1;
        }
      }
    if (solid) DLLineF(cox+3,coy,cox+3,coy+4,SolidCol);
    return 1;
    }
  return 0;
  }

// Text between two 0xF0 bytes is stored with every character shifted by
// 111, which kept the credits from being edited in the executable.
void DLSOut(const char *str, int sox, int soy, BYTE color, BYTE solid)
  {
  const BYTE *sptr=(const BYTE*) str;
  BYTE cdn=0;
  int lenchk=0;
  for (; *sptr && (lenchk<=MaxSOut); sptr++, sox+=4, lenchk++)
    {
    if (*sptr==240)
      {
      cdn=!cdn;
      sox-=4;
      }
    else
      DLCOut(*sptr-111*cdn,sox,soy,color,solid);
    }
  }

void DLSOutS(const char *sptr, int sox, int soy, BYTE col, BYTE scol)
  {
  DLSOut(sptr,sox+1,soy+1,scol,0);
  DLSOut(sptr,sox,soy,col,0);
  }

void DLSOutF(const char *sptr, int sox, int soy, BYTE color, BYTE solid, BYTE form)
  {
  if (form==1) sox-=DLSLen(sptr)*2;   // Form: 0 left  1 center  2 right
  if (form==2) sox-=DLSLen(sptr)*4-2;
  DLSOut(sptr,sox,soy,color,solid);
  }

void DLSOutSF(const char *sptr, int sox, int soy, BYTE col, BYTE scol, BYTE form)
  {
  DLSOutF(sptr,sox+1,soy+1,scol,0,form);
  DLSOutF(sptr,sox,soy,col,0,form);
  }

//------------------------------- Sprites ------------------------------------

static int MaskSize(int wdt, int hgt)
  {
  return (wdt*hgt+7)/8;
  }

static void CreateMask(BYTE *mbuf, BYTE spge, int sx, int sy, int wdt, int hgt)
  {
  int bmsize,bcnt,btcnt,pxn;
  bmsize=MaskSize(wdt,hgt);
  pxn=0; DLLPage(spge);
  for (bcnt=0; bcnt<bmsize; bcnt++)
    {
    mbuf[bcnt]=0;
    for (btcnt=0; btcnt<8; btcnt++)
      {
      mbuf[bcnt]>>=1;
      if ((pxn/wdt<hgt) && DLGPixF(sx+pxn%wdt,sy+pxn/wdt))
        mbuf[bcnt]|=128;
      pxn++;
      }
    }
  }

BYTE TBMove(BYTE fpge, int frx, int fry, BYTE tpge, int tox, int toy, int wdt, int hgt)
  {
  std::vector<BYTE> mask(MaskSize(wdt,hgt));
  CreateMask(mask.data(),fpge,frx&~3,fry,wdt,hgt);
  BMove(fpge,frx,fry,tpge,tox,toy,wdt,hgt,mask.data());
  return 1;
  }

static void CreateCSprite(BYTE pge, int sx, int sy, int sw, int sh)
  {
  int cnt;
  DLLPage(pge); DLBoxF(sx+sw,sy,sx+4*(sw+4)-1,sy+sh-1,0);
  for (cnt=0; cnt<3; cnt++)
    DLCopyF(pge,sx,sy,pge,sx+sw+4+(sw+4)*cnt+1+cnt,sy,sw,sh,0);
  }

BYTE CreateBSprite(BSPRITE *bsptr, BYTE spge, int sx, int sy, int sw, int sh)
  {
  bsptr->spge=spge;
  bsptr->sx=sx; bsptr->sy=sy;
  bsptr->sw=sw; bsptr->sh=sh;
  bsptr->smask=(BYTE*) malloc(MaskSize(sw,sh));
  if (!bsptr->smask) return 0;
  CreateMask(bsptr->smask,spge,sx,sy,sw,sh);
  return 1;
  }

void DestroyBSprite(BSPRITE *bsptr)
  {
  free(bsptr->smask);
  bsptr->smask=nullptr;
  }

void BSprite(BSPRITE *bsptr, BYTE tpge, int tx, int ty)
  {
  BMove(bsptr->spge,bsptr->sx,bsptr->sy,tpge,BoundBy(tx,0,320-bsptr->sw),BoundBy(ty,0,200-bsptr->sh),
        bsptr->sw,bsptr->sh,bsptr->smask);
  }

void CreateASprite(ASPRITE *asptr, BYTE spge, int sx, int sy, int sw, int sh)
  {
  int cnt;
  CreateCSprite(spge,sx,sy,sw,sh);
  for (cnt=0; cnt<4; cnt++)
    CreateBSprite(&(asptr->shift[cnt]),spge,sx+(sw+4)*cnt,sy,sw+4,sh);
  }

void DestroyASprite(ASPRITE *asptr)
  {
  for (int cnt=0; cnt<4; cnt++) DestroyBSprite(&(asptr->shift[cnt]));
  }

void ASprite(ASPRITE *asptr, BYTE tpage, int tx, int ty) // floor division: safe for tx<0
  {
  BSprite(&(asptr->shift[tx & 3]),tpage,tx & ~3,ty);
  }
