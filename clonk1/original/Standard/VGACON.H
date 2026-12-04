/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* More standard VGA stuff */

/* This is purely nostalgic. Use at your own risk. No support. */

//---------------------------- Header Files ---------------------------------

#include <VGADAC.H>

//-------------------------- Extern Funcitons --------------------------------

extern "C" void InitVGA(void);
extern "C" void DLSPixA(int x, int y, BYTE color);
extern "C" BYTE DLGPixA(int x, int y);
extern "C" void DLLPage(BYTE page);
extern "C" void DLPPage(BYTE page);
extern "C" void BMove(BYTE fpge,int fx,int fy,BYTE tpge,int tx,int ty,BYTE wdt,BYTE hgt,WORD bmskps,WORD bmskpo);
extern "C" void DLCPage(BYTE fpge, BYTE tpge);
//extern "C" void DLClPage(void);

//----------------------------- Constants -----------------------------------

const int MxVPX1=0,MxVPY1=0,MxVPX2=319,MxVPY2=199; // Maximum viewport coordinates

//------------------------- Global Variables --------------------------------

int VPX1=MxVPX1,VPY1=MxVPY1,VPX2=MxVPX2,VPY2=MxVPY2; // Global viewport coordinates

//---------------------------- VGA Control -----------------------------------

int IsVGA(void)
  {
  union REGS Regs;
  Regs.x.ax=0x1a00;
  int86(0x10, &Regs, &Regs);
  if (Regs.h.al==0x1a) return 1;
  return 0;
  }

void CloseVGA(void)
  {
  union REGS Regs;
  Regs.x.ax=0x0003;
  int86(0x10,&Regs,&Regs);
  }

//------------------------- Graphic Functions --------------------------------

void DLCPageY(BYTE fpge, BYTE fy, BYTE tpge, BYTE ty, BYTE hgt)
  {
  BMove(fpge,0,fy,tpge,0,ty,160,hgt,0,0);
  BMove(fpge,160,fy,tpge,160,ty,160,hgt,0,0);
  }

void DLViewport(int vpx1, int vpy1, int vpx2, int vpy2)
  {
  VPX1=vpx1; VPX2=vpx2; VPY1=vpy1; VPY2=vpy2;
  }

void DLNoViewport(void)
  {
  VPX1=MxVPX1; VPX2=MxVPX2; VPY1=MxVPY1; VPY2=MxVPY2;
  }

inline void DLSPixF(int pxx, int pxy, BYTE pxc)
  {
  if (Inside(pxx,VPX1,VPX2) && Inside(pxy,VPY1,VPY2))
    DLSPixA(pxx,pxy,pxc);
  }

inline BYTE DLGPixF(int pxx, int pxy)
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

void DLFrameF(int x1,int y1,int x2,int y2,BYTE color)
  {
  register int cnt;
  if (x2<x1) Swap(x1,x2);
  if (y2<y1) Swap(y1,y2);
  for (cnt=x1; cnt<=x2; cnt++)
    { DLSPixF(cnt,y1,color); DLSPixF(cnt,y2,color); }
  for (cnt=y1; cnt<=y2; cnt++)
    { DLSPixF(x1,cnt,color); DLSPixF(x2,cnt,color); }
  }

void DLBoxF(int x1,int y1,int x2,int y2,BYTE color)
  {
  register int cnt,cnt2;
  if (x2<x1) Swap(x1,x2);
  if (y2<y1) Swap(y1,y2);
  x1=BoundBy(x1,VPX1,VPX2); x2=BoundBy(x2,VPX1,VPX2);
  y1=BoundBy(y1,VPY1,VPY2); y2=BoundBy(y2,VPY1,VPY2);
  for (cnt=y1; cnt<=y2; cnt++)
    for (cnt2=x1; cnt2<=x2; cnt2++)
      DLSPixA(cnt2,cnt,color);
  }

void DLClPage(void)
  {
  DLBoxF(0,0,319,199,0);
  }

void DLCopyF(BYTE fpge, int fx, int fy, BYTE tpge, int tx, int ty, int wdt, int hgt, BYTE trs)
  {
  register int xcnt,ycnt;
  BYTE pixv;
  for (xcnt=0; xcnt<wdt; xcnt++)
    for (ycnt=0; ycnt<hgt; ycnt++)
      {
      DLLPage(fpge);
      pixv=DLGPixF(fx+xcnt,fy+ycnt);
      if (!trs || (trs && pixv))
	{
	DLLPage(tpge);
	DLSPixF(tx+xcnt,ty+ycnt,pixv);
	}
      }
  DLLPage(tpge);
  }

BYTE SaveDLG(char *fname, BYTE fpge) // SaveDLG 1.2  0 No error
  {                                  //              1 Out of memory
  WORD DLGBuf=64000;                 // March 94     2 Cannot create file
  BYTE *fbuf;                        //              3 File error
  int fhnd,cnt1;
  WORD cnt2;
  DACARRAY cpal;
  BYTE dlghead[3];
  while (!(fbuf=new BYTE [DLGBuf]) && (DLGBuf>=2000)) DLGBuf/=2;
  if (DLGBuf<2000) { delete [] fbuf; return 1; }
  if (!DOSCreate(fname,&fhnd)) { delete [] fbuf; return 2; }
  DLSCopy("DLG",dlghead,3);
  if (!DOSWrite(fhnd,dlghead,3)) { delete [] fbuf; DOSClose(fhnd); return 3; }
  GetDAC(0,256,&cpal);
  if (!DOSWrite(fhnd,cpal,768)) { delete [] fbuf; DOSClose(fhnd); return 3; }
  DLLPage(fpge);
  for (cnt1=0; cnt1<64000/DLGBuf; cnt1++)
    {
    for (cnt2=0; cnt2<DLGBuf; cnt2++)
      fbuf[cnt2]=DLGPixF((cnt1*DLGBuf+cnt2)%320,(cnt1*DLGBuf+cnt2)/320);
    if (!DOSWrite(fhnd,fbuf,DLGBuf)) { delete [] fbuf; DOSClose(fhnd); return 3; }
    }
  DOSClose(fhnd);
  delete [] fbuf;
  return 0;
  }

BYTE LoadDLG(char *fname, BYTE tpge, BYTE pcnt=1) // 0 No error
  {                                               // 1 Out of memory
  WORD DLGBuf=64000;       // LoadDLG 1.3         // 2 File not found
  BYTE *fbuf;                                     // 3 File error
  int fhnd,cnt1,cnt;       // March 94            // 4 Not a DLG
  WORD cnt2;                                      // 5 Pic count exceeds pages
  DACARRAY cpal;
  BYTE dlghd[3];
  if (tpge+pcnt>4) return 5;
  while (!(fbuf=new BYTE [DLGBuf]) && (DLGBuf>=2000)) DLGBuf/=2;
  if (DLGBuf<2000) { delete [] fbuf; return 1; }
  if (!DOSOpen(fname,&fhnd)) { delete [] fbuf; return 2; }
  for (cnt=tpge; cnt<tpge+pcnt; cnt++)
    {
    if (!DOSRead(fhnd,dlghd,3)) { delete [] fbuf; DOSClose(fhnd); return 3; }
    if (!DLSEqual(dlghd,"DLG")) { delete [] fbuf; DOSClose(fhnd); return 4; }
    if (!DOSRead(fhnd,cpal,768)) { delete [] fbuf; DOSClose(fhnd); return 3; }
    DLLPage(cnt);
    for (cnt1=0; cnt1<64000/DLGBuf; cnt1++)
      {
      if (!DOSRead(fhnd,fbuf,DLGBuf)) { delete [] fbuf; DOSClose(fhnd); return 3; }
      for (cnt2=0; cnt2<DLGBuf; cnt2++)
	DLSPixF((cnt1*DLGBuf+cnt2)%320,(cnt1*DLGBuf+cnt2)/320,fbuf[cnt2]);
      }
    SetDAC(0,256,&cpal);
    }
  DOSClose(fhnd);
  delete [] fbuf;
  return 0;
  }
