/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 3.0 Radikal Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

// RedWolf Design "Creative Forces" Intro V1.0 Oct 1995 for CLONK 3 Radikal
// Module plus VGA/SVGA Titles

#include <stdlib.h>
#include <math.h>

#include <standard.h>
#include <vga4.h>
#include <std_gfx.h>
#include <stdio.h>

#include <stdfile.h>

#include "platform/platform.h"

const BYTE CBackPage=2,GFXPage=3;

extern BYTE Mousebut(void);

COLOR cpal[256],BlackPal[256],WhitePal[256];

//---------------------------- Extern AGC Loader -----------------------------

extern BYTE LoadAGC2PageV1(char *fname, BYTE tpge, int tx, int ty, WORD *iwdt, WORD *ihgt, BYTE *palptr, BYTE *scram);

//---------------------------- Star System -----------------------------------

const int StarNum=1000,ShootingNum=10;

struct STARTYPE { int ang,rad; BYTE col; };

STARTYPE *Stars=NULL,*Shooting=NULL;

float *FDegSin,*FDegCos;

BYTE InitStars(void)
  {
  int cnt;
  if (!(Stars=new STARTYPE [StarNum])) return 0;
  for (cnt=0; cnt<StarNum; cnt++)
    {
    Stars[cnt].ang=random(360);
    Stars[cnt].rad=random(190);
    Stars[cnt].col=192+random(33)+random(32)*(!random(7));
    }
  if (!(Shooting=new STARTYPE [ShootingNum])) return 0;
  for (cnt=0; cnt<ShootingNum; cnt++)
    {
    Shooting[cnt].ang=360*cnt/ShootingNum;
    Shooting[cnt].rad=10+70*(cnt%3);
    Shooting[cnt].col=192;
    }
  if (!(FDegSin=new float [360])) return 0;
  if (!(FDegCos=new float [360])) return 0;
  for (cnt=0; cnt<360; cnt++)
    {
    FDegSin[cnt]=sin(M_PI*((float)cnt)/180.0);
    FDegCos[cnt]=cos(M_PI*((float)cnt)/180.0);
    }

  return 1;
  }

void DeInitStars(void)
  {
  delete [] Stars;
  delete [] Shooting;
  delete [] FDegSin;
  delete [] FDegCos;
  }

void DrawStars(BYTE tpge, int ctx, int cty, float ang, float zm)
  {
  int cnt,tx,ty,angidx;
  LPage(tpge);
  for (cnt=0; cnt<StarNum; cnt++)
    {
    angidx=(Stars[cnt].ang+(int)ang)%360;

    tx=ctx+FDegSin[angidx]*Stars[cnt].rad*zm;
    ty=cty-FDegCos[angidx]*Stars[cnt].rad*zm;
    if (Inside(tx,0,319) && Inside(ty,0,199))
      if (!GPixA(tx,ty))
	SPixA(tx,ty,Stars[cnt].col);
    }
  }

void CopyMoonDisc(int tx, int ty, int rad)
  {
  int xcnt,ycnt,lwdt,dpx,dpy;
  BYTE cpmbuf;

  for (ycnt=-rad; ycnt<=rad; ycnt++)
    {
    lwdt=sqrt(rad*rad-ycnt*ycnt);
    dpy=ty+ycnt;
    for (xcnt=-lwdt; xcnt<lwdt; xcnt++)
      {
      dpx=tx+xcnt;

      if (Inside(70+dpx,0,139) && Inside(65-dpy,0,129))
	{
	LPage(GFXPage); cpmbuf=GPixA(70+dpx,65-dpy);
	LPage(CBackPage); SPixA(158+dpx,100-dpy,cpmbuf);
	}
      }
    }
  }

void DrawShooting(BYTE tpge, float ang, BYTE cpymoon)
  {
  int cnt,cnt2,tx,ty,ltx,lty,angidx;

  for (cnt=0; cnt<ShootingNum; cnt++)
   for (cnt2=0; (cnt2<5) && (Shooting[cnt].col-10*cnt2>=192); cnt2++)
    {
    angidx=(Shooting[cnt].ang+(int)ang-10*cnt2)%360;
    tx=FDegSin[angidx]*Shooting[cnt].rad;
    ty=FDegCos[angidx]*Shooting[cnt].rad*0.97;

    if (cpymoon && ((cnt==1) || (Shooting[cnt].rad<66)))
      {
      if (cnt2==0)
	CopyMoonDisc(tx,ty,6+cnt);
      }
    else
      if (cnt2>0) // Draw Tail
	{
	LPage(tpge);
	DLine(158+tx,100-ty,158+ltx,100-lty,Shooting[cnt].col-10*cnt2);
	}

    ltx=tx; lty=ty;
    }
  }

//---------------------------- Intro Process ----------------------------------

void MoveShooting(int prc) // Process 0-200
  {
  int cnt;
  if (prc<100)
    for (cnt=0; cnt<ShootingNum; cnt++)
      {
      Shooting[cnt].rad+=Sign(66-Shooting[cnt].rad);
      if (Shooting[cnt].col<235) Shooting[cnt].col++;
      }
  else
    for (cnt=0; cnt<ShootingNum; cnt++)
      if (prc-100>cnt*5)
	if (Shooting[cnt].col>=192)
	  {
	  Shooting[cnt].rad-=1+cnt%2;
	  if (Shooting[cnt].rad<0) Shooting[cnt].col=0;
	  }
  }

void RedWolfIn(void)
  {
  B4Move(GFXPage,40,0,CBackPage,20,50,40,100);
  }

void MoveRedWolfFlash(int prc) // Process 0-40
  {
  const BYTE rwbcol=148;
  int cnt,cnt2;
  LPage(CBackPage);
  // FlashUp new 5 columns
  for (cnt=80+prc*5; cnt<80+prc*5+5; cnt++)
    for (cnt2=50; cnt2<150; cnt2++)
      if (GPixA(cnt,cnt2)==rwbcol)
	SPixA(cnt,cnt2,245);
  // DeFlash old 5 columns
  for (cnt=65+prc*5; cnt<65+prc*5+5; cnt++)
    for (cnt2=50; cnt2<150; cnt2++)
      if (GPixA(cnt,cnt2)==245)
	SPixA(cnt,cnt2,rwbcol);
  }

void MoveRedWTextFlash(int prc) // Process 0-50
  {
  const BYTE rwbcol=161;
  int cnt,cnt2;
  LPage(CBackPage);
  // FlashUp new 8 columns
  for (cnt=316-prc*8; cnt<316-prc*8+8; cnt++) if (cnt<320)
    for (cnt2=170; cnt2<200; cnt2++)
      if (GPixA(cnt,cnt2)==rwbcol)
	SPixA(cnt,cnt2,245);
  // DeFlash old 8 columns
  for (cnt=340-prc*8; cnt<340-prc*8+8; cnt++)
    for (cnt2=170; cnt2<200; cnt2++)
      if (GPixA(cnt,cnt2)==245)
	SPixA(cnt,cnt2,rwbcol);
  }

void MoveInRedWText(int prc) // Process 0-30
  {
  B4Move(GFXPage,0,130,CBackPage,0,199-prc,80,Min(1+prc,30));
  }

BYTE RedWolfD(void) // Return 1 for full abort
  {
  long cnt;
  float cang=0.0,czm=1.0,rspd=0.0,zspd=0.0,csang=0.0,srspd;
  BYTE cpge=0;
  char incom;

  // CBackPage must be clear
  if (LoadAGC2PageV1("C3RGRAFX.GRP|C3REDWLF.AGC",GFXPage,0,0,0,0,(BYTE*)cpal,0)) return 0;

  SetDAC(0,256,BlackPal);

  if (InitStars())
    {
    LPage(2); DBox(0,0,319,199,0);
    for (cnt=0; (cnt<1000) && !kbhit() && !Mousebut(); cnt++)
      {
      Toggle(cpge); CPage(CBackPage,cpge);
      // Fade in
      if (cnt==0) InitFadeDAC(cpal,30);
      if (Inside(cnt,0,30)) FadeDAC();
      // Background star movement
      if (Inside(cnt,0,120)) rspd+=0.03; // Speed up
      if (Inside(cnt,180,250)) if (rspd>1.0) rspd-=0.07; // Slow down
      if (Inside(cnt,90,130)) zspd+=0.001; // Zoom in
      if (Inside(cnt,200,300)) if (zspd>-0.01) zspd-=0.0015; // Zoom out
      cang+=rspd; czm+=zspd;
      DrawStars(cpge,160,100,cang,czm);
      // Shooting star movement
      if (cnt==100) srspd=rspd;
      if (Inside(cnt,100,269))
	{
	csang+=srspd; if (cnt<200) srspd+=0.03;
	MoveShooting(cnt-100);
	DrawShooting(cpge,csang,(cnt>=200));
	}
      // RedWolf in
      if (cnt==270)
	{
	RedWolfIn();
	SetDAC(0,256,WhitePal);
	InitFadeDAC(cpal,10);
	}
      if (Inside(cnt,270,280)) FadeDAC();
      if (Inside(cnt,275,315)) MoveRedWolfFlash(cnt-275);
      // RedWolf Text in
      if (Inside(cnt,290,320)) MoveInRedWText(cnt-290);
      if (Inside(cnt,320,370)) MoveRedWTextFlash(cnt-320);
      // Fade out
      if (cnt==480) InitFadeDAC(BlackPal,20);
      if (Inside(cnt,480,500)) FadeDAC();
      // End
      if (cnt==500) break;

      PPage(cpge);
      }
    }
  DeInitStars();

  while (kbhit()) { incom=getch(); if (!incom) incom=getch(); }

  if (incom==27) return 1;
  return 0;
  }

void ColorRunThrough(COLOR *pal, int first, int last)
  {
  COLOR buf;
  int cnt;
  if (first>last) return;
  buf=pal[last];
  for (cnt=last; cnt>first; cnt--) pal[cnt]=pal[cnt-1];
  pal[first]=buf;
  }

//----------------------- VESA SVGA Operation ---------------------------------

// The VESA mode 101h (640x480, 256 colors) with its 64 KB bank switching
// is replaced by a linear frame buffer from the platform layer.

BYTE *VESAVideoRam,*VESAOutputPtr;
DWRD VESAOutputCnt;

BYTE ResetVESAOutput(void)
  {
  VESAOutputPtr=VESAVideoRam;
  VESAOutputCnt=0L;
  return 1;
  }

void VESAOutputPixel(BYTE col)
  {
  if (VESAOutputCnt<640L*480L) *VESAOutputPtr++=col;
  VESAOutputCnt++;
  }

BYTE InitSVGA(void)
  {
  VESAVideoRam=PlatformHiResBegin();
  ResetVESAOutput();
  return 1;
  }

void DeInitSVGA(void)
  {
  PlatformHiResEnd();
  }

#pragma pack(push,1)
struct PCXHEADTYPE { BYTE manf,vers,encd,bppx;
			     WORD imx,imy,wdt,hgt,hres,vres;
			     BYTE egapal[48];
			     BYTE resv,plns;
			     WORD bpln,palt;
			     WORD scrw,scrh;
			     BYTE rest[54];
			   };
#pragma pack(pop)

BYTE LoadPCX640x480(char *fname) // Returns 1 if okay
  {
  PCXHEADTYPE head;
  COLOR cpal[256];
  DWRD cnt,iwdt,ihgt;
  WORD rlen,itx,ity;
  BYTE fbuf;

  ResetVESAOutput();

  if (InitBFI(fname)) return 0;

  if (GetBFI(&head,sizeof(PCXHEADTYPE))) return 0;

  iwdt=head.wdt+1; ihgt=head.hgt+1;
  if ((head.manf!=10) || (iwdt!=640) || (ihgt!=480))
    { DeInitBFI(); return 0; }

  cnt=iwdt*ihgt;

  SetDAC(0,256,BlackPal);

  while (cnt>0)
    {
    if (GetBFI(&fbuf)) return 0;
    if (fbuf>191)
      {
      rlen=fbuf-192;
      if (GetBFI(&fbuf)) return 0;
      while (rlen>0) { VESAOutputPixel(fbuf); rlen--; cnt--; }
      }
    else
      { VESAOutputPixel(fbuf); cnt--; }
    }

  if (GetBFI(&fbuf)) return 0; // 0CH CPAL ID
  if (GetBFI(&cpal,768)) return 0;
  for (cnt=0; cnt<768; cnt++) cpal[cnt/3].RGB[cnt%3]>>=2;
  SetDAC(0,256,cpal);

  DeInitBFI();

  return 1;
  }

BYTE Wait4User(long len)
  {
  char incom;
  len*=100L;
  while (!kbhit() && !Mousebut() && (len>0)) { len--; delay(10); }
  while (kbhit()) { incom=getch(); if (!incom) incom=getch(); }
  if (incom==27) return 1;
  return 0;
  }

BYTE FileExists(char *fname)
  {
  int fhnd;
  if (DOSOpen(fname,&fhnd))
    { DOSClose(fhnd); return 1; }
  return 0;
  }

BYTE TitleGraphic(BYTE hires)
  {
  BYTE svgaok=0,rval;
  if (hires && FileExists("C3RTITLE.GRP"))
    if (InitSVGA())
      {
      if (LoadPCX640x480("C3RTITLE.GRP|C3HTITLE.PCX"))
	{
	svgaok=1;
	rval=Wait4User(20);
	SetDAC(0,256,BlackPal);
	}
      DeInitSVGA();
      }
  if (!svgaok)
    {
    LPage(0); ClPage(); PPage(0); LPage(GFXPage);
    if (LoadAGC2PageV1("C3RGRAFX.GRP|C3LTITLE.AGC",GFXPage,0,0,0,0,NULL,0)) return 0;
    B4Move(GFXPage,0,0,0,0,0,80,200);
    rval=Wait4User(15);
    }
  return rval;
  }

void EndTextMessage(void)
  {
  textcolor(LIGHTGRAY);
  cprintf("              All ");
  textcolor(WHITE);
  cprintf("Clonks ");
  textcolor(LIGHTGRAY);
  cprintf("will be happy to see you again soon for\n\r");
  cprintf("                     an all new round of ");
  textcolor(WHITE);
  cprintf("CLONK 3 Radikal");
  textcolor(LIGHTGRAY); cprintf("!\n\r");
  textcolor(DARKGRAY);
  cprintf("     \304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\304\n\r");
  textcolor(LIGHTGRAY);
  cprintf("           Information and contact / ");
  textcolor(WHITE);
  cprintf("RedWolf Design ");
  textcolor(LIGHTGRAY);
  cprintf("on the Internet:\n\r");
  cprintf("     Homepage: ");
  textcolor(WHITE);
  cprintf("http://members.aol.com/RedWolfD");
  textcolor(LIGHTGRAY);
  cprintf("   EMail: ");
  textcolor(WHITE);
  cprintf("RedWolfD@aol.com\n\r");
  textcolor(LIGHTGRAY);
  }




void ClearVGAPages(void)
  {
  int cnt;
  for (cnt=0; cnt<4; cnt++)
    { LPage(cnt); DBox(0,0,319,199,0); }
  LPage(0); PPage(0);
  }

extern BYTE InitSVIMouse(void);

void Intro(BYTE hires)
  {
  ZeroMem((BYTE*)BlackPal,256*3);
  FillMem((BYTE*)WhitePal,256*3,63); ZeroMem((BYTE*)WhitePal,3);

  if (!RedWolfD())
    TitleGraphic(hires);

  ClearVGAPages();
  InitSVIMouse();
  }

//------------------------------- FInteg -------------------------------------

int TextFileCheckSum(char *fname) // Checksums division remainder 12345
  {
  FILE *fhnd;
  int checksum=0;
  int fbuf;
  if (!(fhnd=fopen(fname,"rt"))) return -1;
  do
    {
    fbuf=fgetc(fhnd);
    if (fbuf!=EOF) { checksum+=fbuf; checksum%=12345; }
    }
  while (fbuf!=EOF);
  fclose(fhnd);
  return checksum;
  }

BYTE FIntegCheck(void)
  {
  if (TextFileCheckSum("CLONK3.HLP")!=12315) return 0;
  if (TextFileCheckSum("MISSIONS.SCR")!=453) return 0;
  return 1;
  }
