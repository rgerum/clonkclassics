/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Supplementary functions for (DL)GFX Projects */

/* This is purely nostalgic. Use at your own risk. No support. */

//------------------------- Global Variables --------------------------------

extern int VPX1,VPX2,VPY1,VPY2;

int LnW=1,PnO=-1;
BYTE ChM=0;

BYTE ChangeMap[256];

//----------------------------- Functions -----------------------------------

void DLSPix(int pxx, int pxy, BYTE pxc)
  {
  int xc,yc;
  BYTE oldpix;
  for (xc=pxx-LnW/2; xc<pxx-LnW/2+LnW; xc++)
    for (yc=pxy-LnW/2; yc<pxy-LnW/2+LnW; yc++)
      {
      oldpix=DLGPixF(xc,yc);
      if ((oldpix==PnO) || (PnO==-1))
	{
	if (ChM) DLSPixF(xc,yc,ChangeMap[oldpix]);
	else DLSPixF(xc,yc,pxc);
	}
      }
  }

void DLLine(int x1, int y1, int x2, int y2, BYTE color)
  {
  int d,dx,dy,aincr,bincr,xincr,yincr,x,y;
  if (abs(x2-x1)<abs(y2-y1))
    {
    if (y1>y2) { Swap(x1,x2); Swap(y1,y2); }
    xincr=(x2>x1) ? 1 : -1;
    dy=y2-y1; dx=abs(x2-x1);
    d=2*dx-dy; aincr=2*(dx-dy); bincr=2*dx; x=x1; y=y1;
    DLSPix(x,y,color);
    for (y=y1+1; y<=y2; ++y)
      {
      if (d>=0) { x+=xincr; d+=aincr; }
      else d+=bincr;
      DLSPix(x,y,color);
      }
    }
  else
    {
    if (x1>x2) { Swap(x1,x2); Swap(y1,y2); }
    yincr=(y2>y1) ? 1 : -1;
    dx=x2-x1; dy=abs(y2-y1);
    d=2*dy-dx; aincr=2*(dy-dx); bincr=2*dy; x=x1; y=y1;
    DLSPix(x,y,color);
    for (x=x1+1; x<=x2; ++x)
      {
      if (d>=0)	{ y+=yincr; d+=aincr; }
      else d+=bincr;
      DLSPix(x,y,color);
      }
    }
  }

void DLFrame(int x1, int y1, int x2, int y2, BYTE lfcol)
  {
  DLLine(x1,y1,x2,y1,lfcol);
  DLLine(x2,y1,x2,y2,lfcol);
  DLLine(x2,y2,x1,y2,lfcol);
  DLLine(x1,y2,x1,y1,lfcol);
  }

void DLCircle(int cx, int cy, int rds, BYTE ccol)
  {
  int cnt,pixn;
  int dpx,dpy;
  pixn=2*M_PI*rds;
  for (cnt=0; cnt<pixn; cnt++)
    {
    dpx=cx+sin(cnt*2*M_PI/pixn)*rds;
    dpy=cy+cos(cnt*2*M_PI/pixn)*rds;
    DLSPix(dpx,dpy,ccol);
    }
  }

void DLBox(int x1,int y1,int x2,int y2,BYTE color)
  {
  int cnt,cnt2;
  int templnw;
  templnw=LnW; LnW=1;
  if (x2<x1) Swap(x1,x2);
  if (y2<y1) Swap(y1,y2);
  for (cnt=y1; cnt<=y2; cnt++)
    for (cnt2=x1; cnt2<=x2; cnt2++)
      DLSPix(cnt2,cnt,color);
  LnW=templnw;
  }

void DLDisc(int cx, int cy, int rds, BYTE col)
  {
  int cnt,pixn;
  int dpx,dpy;
  int templnw;
  templnw=LnW; LnW=1;
  pixn=2*M_PI*rds;
  for (cnt=0; cnt<pixn/2; cnt++)
    {
    dpx=sin(cnt*2*M_PI/pixn)*rds;
    dpy=cos(cnt*2*M_PI/pixn)*rds;
    DLLine(cx+dpx,cy+dpy,cx-dpx,cy+dpy,col);
    }
  LnW=templnw;
  }


void DLFill(int fx, int fy, BYTE col)
  {
  BYTE bcol;
  int hlxcnt,hlx1,hlx2,nhlx;
  bcol=DLGPixF(fx,fy);
  if (bcol==col) return;
  hlx1=fx; hlx2=fx;
  for (nhlx=fx; (DLGPixF(nhlx,fy)==bcol) && (nhlx>=VPX1); nhlx--)
    { DLSPixF(nhlx,fy,col); hlx1=nhlx; }
  if (fx<VPX2)
    for (nhlx=fx+1; (DLGPixF(nhlx,fy)==bcol) && (nhlx<=VPX2); nhlx++)
      { DLSPixF(nhlx,fy,col); hlx2=nhlx; }
  if (fy>VPY1)
    for (hlxcnt=hlx1; hlxcnt<=hlx2; hlxcnt++)
      if (DLGPixF(hlxcnt,fy-1)==bcol)
	DLFill(hlxcnt,fy-1,col);
  if (fy<VPY2)
    for (hlxcnt=hlx1; hlxcnt<=hlx2; hlxcnt++)
      if (DLGPixF(hlxcnt,fy+1)==bcol)
	DLFill(hlxcnt,fy+1,col);
  }

void DLCopy(BYTE frpage, int frx, int fry, BYTE topage, int tox, int toy, int width, int height, BYTE trans, int bcol)
  {
  register int xcnt,ycnt;
  int templnw;
  templnw=LnW; LnW=1;
  BYTE pixval;
  for (xcnt=0; xcnt<width; xcnt++)
    for (ycnt=0; ycnt<height; ycnt++)
      {
      DLLPage(frpage);
      pixval=DLGPixF(frx+xcnt,fry+ycnt);
      if (!trans || (trans && pixval))
	{
	DLLPage(topage);
	if (bcol>=0) DLSPix(tox+xcnt,toy+ycnt,bcol);
	else DLSPix(tox+xcnt,toy+ycnt,pixval);
	}
      }
  LnW=templnw;
  }

void DLXCopy(BYTE fpge, int fx, int fy, BYTE tpge, int tx, int ty, int wd, int ht, float xz, float yz, BYTE trn)
  {
  register int xcnt,ycnt;
  BYTE pixval;
  for (xcnt=0; xcnt<wd; xcnt++)
    for (ycnt=0; ycnt<ht; ycnt++)
      {
      DLLPage(fpge);
      pixval=DLGPixF(fx+xcnt,fy+ycnt);
      if (!trn || (trn && pixval))
	{
	DLLPage(tpge);
	DLBoxF(tx+xcnt*xz,ty+ycnt*yz,tx+(xcnt+1)*xz,ty+(ycnt+1)*yz,pixval);
	}
      }
  }

void DLXRCopy(BYTE fpge, int fx, int fy, BYTE tpge, int tcx, int tcy, int wd, int ht, float zm, float ang, BYTE trn)
  {
  register int xcnt,ycnt;
  int dtx,dty;
  BYTE pixval;
  ang=(ang/180.0)*M_PI;
  for (xcnt=0; xcnt<wd; xcnt++)
    for (ycnt=0; ycnt<ht; ycnt++)
      {
      DLLPage(fpge);
      pixval=DLGPixF(fx+xcnt,fy+ycnt);
      if (!trn || (trn && pixval))
	{
	DLLPage(tpge);
	dtx=tcx+zm*(xcnt-wd/2)*cos(ang)-zm*(ycnt-ht/2)*sin(ang);
	dty=tcy+zm*(xcnt-wd/2)*sin(ang)+zm*(ycnt-ht/2)*cos(ang);
	DLBoxF(dtx,dty,dtx+zm+1,dty+zm,pixval);
	}
      }
  }

void DLRCopy(BYTE fpge, int fx, int fy, BYTE tpge, int tcx, int tcy, int wd, int ht, float ang, BYTE trn, int* nwd, int* nht)
  {
  register int xcnt,ycnt;
  int dtx,dty;
  int maxx,minx,maxy,miny;
  BYTE pixval;
  ang=(ang/180.0)*M_PI;
  maxx=minx=tcx; maxy=miny=tcy;
  for (xcnt=0; xcnt<wd; xcnt++)
    for (ycnt=0; ycnt<ht; ycnt++)
      {
      DLLPage(fpge);
      pixval=DLGPixF(fx+xcnt,fy+ycnt);
      if (!trn || (trn && pixval))
	{
	DLLPage(tpge);
	dtx=tcx+(xcnt-wd/2)*cos(ang)-(ycnt-ht/2)*sin(ang);
	dty=tcy+(xcnt-wd/2)*sin(ang)+(ycnt-ht/2)*cos(ang);
	DLSPixF(dtx,dty,pixval);
	DLSPixF(dtx+1,dty,pixval);
	if (dtx>maxx) maxx=dtx; if (dtx<minx) minx=dtx;
	if (dty>maxy) maxy=dty; if (dty<miny) miny=dty;
	}
      }
  *nwd=maxx-minx+1; *nht=maxy-miny+1;
  }