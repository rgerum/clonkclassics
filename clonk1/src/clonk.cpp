/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* This is Clonk 1.0. This is all there is to it. */

/* This is purely nostalgic. Use at your own risk. No support. */

/* Ported to modern systems (SDL2) in 2026. The game code below is kept as
   close to the 1994 original as possible; the DOS and VGA specific parts
   live in dl/. Changes to this file are marked with "Port:". */

//------------------------ Standard Headers ---------------------------------

#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

//---- Utility Headers (rewritten for SDL2, see dl/dl.h) --------------------

#include "dl/dl.h"

//------------------------ Type Definitions ----------------------------------

#pragma pack(push,1) // Port: keep the 30 byte CLONK.CFG layout of the DOS version
typedef struct { BYTE id[3]; char kcom[18]; DWRD regd; BYTE sfxa; WORD sirq,sprt; } CNFGTYPE;
#pragma pack(pop)
static_assert(sizeof(CNFGTYPE)==30,"CLONK.CFG layout");

typedef struct { int x, y, tx, act, phase, strn, fdur, fwin, rck; BYTE onf; } MANTYPE;
typedef struct { int x, y, act, phase, fdur, fwin, type; } ROCKTYPE;
typedef struct { int x, y, act; } RAINTYPE;
typedef struct { int act, lx[40], ly[40]; } LIGHTYPE;
typedef struct { int x, y, act, type, bdur; } TREETYPE;
typedef struct { int mout, rckpm, rainam, lgtprob; BYTE spec; const char *descr; } ROUNDTYPE; // Port: const
typedef struct { int act, x, y; } EXPLTYPE;
typedef struct { int act, x, y, xs; } COMETYPE;

//--------------------------- Constants --------------------------------------

const int MaxPlyr=8;

const int MaxMan=25;
const int MaxRck=140;
const int MaxRain=200;
const int MaxRound=50;
const int MaxTree=20;
const int MaxARain=3000;

const int MaxSound=13;

//--------------------------- Global Variables --------------------------------

CNFGTYPE conf;                          // System configuration
char ctvpath[256];

char pname[MaxPlyr][16];                // Player data (Port: room for 15 chars + 0)
int score[MaxPlyr];
BYTE pin[MaxPlyr];
int pnum;

DACARRAY cpal[5];                       // Color palettes

BSPRITE TreeSpr[6];                     // Sprite Graphics (global)
BSPRITE CatSpr[2][6];
BSPRITE CarSpr;
BSPRITE EggSpr[4];
ASPRITE ManSpr[96];
ASPRITE FireSpr[4];
ASPRITE RckSpr[12];
ASPRITE MonSpr[7];

MANTYPE  Men1[MaxMan],Men2[MaxMan];     // Game data
TREETYPE Trees[MaxTree];
ROCKTYPE Rocks[MaxRck];
EXPLTYPE Expln;
RAINTYPE Rain[MaxRain],ARain[MaxARain];
COMETYPE Comet;
LIGHTYPE Lgtn;
MANTYPE  Mons;

VOCTYPE Snd[MaxSound];
int STP=-1;

BYTE SaveCFG=0;

//-------------------------- Program Functions -------------------------------

void DLXCopy(BYTE fpge, int fx, int fy, BYTE tpge, int tx, int ty, int wd, int ht, float xz, float yz, BYTE trn)
  {
  int xcnt,ycnt;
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
  int xcnt,ycnt;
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

void DefConfig(void)
  {
  conf.id[0]='C'; conf.id[1]='F'; conf.id[2]='G';
  conf.kcom[0]=121; conf.kcom[1]=120; conf.kcom[2]=99;
  conf.kcom[3]=97;  conf.kcom[4]=115; conf.kcom[5]=100;
  conf.kcom[6]=113; conf.kcom[7]=119; conf.kcom[8]=101;
  conf.kcom[9]=49;  conf.kcom[10]=50; conf.kcom[11]=51;
  conf.kcom[12]=52; conf.kcom[13]=53; conf.kcom[14]=54;
  conf.kcom[15]=55; conf.kcom[16]=56; conf.kcom[17]=57;
  conf.regd=0;
  conf.sfxa=1; // Port: sound works without any setup now
  conf.sirq=5;
  conf.sprt=220;
  ctvpath[0]=0;
  DLLocalizeKeys(conf.kcom); // Port: same key positions on non-German keyboards
  }

BYTE LoadConfig(void)
  {
  int fhnd;
  unsigned fcnt;
  if (!DOSOpen("CLONK.CFG",&fhnd)) return 0;
  if (!DOSRead(fhnd,&conf,30)) { DOSClose(fhnd); return 0; }
  fcnt=DOSReadMax(fhnd,ctvpath,255); // Port: was _dos_read
  ctvpath[fcnt]=0;
  DOSClose(fhnd);
  if (!((conf.id[0]=='C') && (conf.id[1]=='F') && (conf.id[2]=='G'))) return 0;
  return 1;
  }

BYTE SaveConfig(void)
  {
  int fhnd,cnt;
  if (!DOSCreate("CLONK.CFG",&fhnd)) return 0;
  if (!DOSWrite(fhnd,&conf,30)) { DOSClose(fhnd); return 0; }
  if (!DOSWrite(fhnd,ctvpath,DLSLen(ctvpath))) { DOSClose(fhnd); return 0; }
  DOSClose(fhnd);
  return 1;
  }

// Port: the game is free now and starts registered. With --shareware it
// behaves like the 1994 shareware version (notice at start, nag messages,
// only the two player mode until the password is entered).
BYTE Shareware=0;

BYTE Registered(void)
  {
  if (!Shareware) return 1;
  char suckers[]={"In here looking for the password? Register, you sucker!"};
  if (suckers[0]!='I') EmMessage("something's wrong...");
  return (conf.regd==4199887021);
  }

void SoundGeneration(void)
  {
  static int sndlen[MaxSound]={3077,6805,4765,8585,7480,3000,3000,3617,3597,8839,3226,6745,28408};
  int cnt,fhnd;
  char fname[50];
  BYTE error=0;
  if (!DOSOpen("CLONK.SND",&fhnd)) { EmMessage("File not found: CLONK.SND"); return; }
  for (cnt=0; cnt<MaxSound; cnt++)
    {
    Snd[cnt].size=sndlen[cnt];
    if (!(Snd[cnt].start=malloc(Snd[cnt].size))) error=1;
    else if (!DOSRead(fhnd,Snd[cnt].start,Snd[cnt].size)) error=1;
    }
  DOSClose(fhnd);
  if (error) EmMessage("Error: Not all sounds will be available.");
  }

void SoundDegeneration(void)
  {
  int cnt;
  for (cnt=0; cnt<MaxSound; cnt++)
    DestroyVOC(&Snd[cnt]);
  }

void SpriteGeneration(void)
  {
  int cnt1,cnt2;
  for (cnt1=0; cnt1<88; cnt1++)
    CreateASprite(&ManSpr[cnt1],2,128+48*(cnt1%4),9*(cnt1/4),8,9); // Men
  CreateASprite(&ManSpr[88],2,0,132,8,9);                          // Dead men
  CreateASprite(&ManSpr[92],2,0,141,8,9);
  for (cnt1=0; cnt1<4; cnt1++)
    {
    CreateASprite(&FireSpr[cnt1],2,0,92+10*cnt1,8,10);             // Fire
    CreateBSprite(&EggSpr[cnt1],2,112,92+10*cnt1,16,10);           // Egg
    CreateASprite(&RckSpr[cnt1],2,0,160+4*cnt1,4,4);               // Rocks
    CreateASprite(&RckSpr[cnt1+4],2,32,160+4*cnt1,4,4);
    CreateASprite(&RckSpr[cnt1+8],2,64,160+4*cnt1,4,4);
    }
  for (cnt1=0; cnt1<6; cnt1++)
    CreateBSprite(&TreeSpr[cnt1],2,16*cnt1,72,16,20);              // Trees
  for (cnt2=0; cnt2<2; cnt2++)
    for (cnt1=0; cnt1<6; cnt1++)
      CreateBSprite(&CatSpr[cnt2][cnt1],2,16*cnt1,40+16*cnt2,16,16); // Cats
  CreateBSprite(&CarSpr,2,0,150,16,10);                            // Car
  for (cnt1=0; cnt1<2; cnt1++)                                     // Monster
    {
    CreateASprite(&MonSpr[cnt1*3],2,48,92+15*cnt1,12,6);
    CreateASprite(&MonSpr[cnt1*3+1],2,48,98+15*cnt1,12,7);
    CreateASprite(&MonSpr[cnt1*3+2],2,48,105+15*cnt1,8,2);
    }
  CreateASprite(&MonSpr[6],2,48,122,12,8);
  }

void SpriteDegeneration(void)
  {
  int cnt1,cnt2;
  for (cnt1=0; cnt1<6; cnt1++)
    DestroyBSprite(&TreeSpr[cnt1]);
  for (cnt2=0; cnt2<2; cnt2++)
    for (cnt1=0; cnt1<6; cnt1++)
      DestroyBSprite(&CatSpr[cnt2][cnt1]);
  for (cnt1=0; cnt1<96; cnt1++)
    DestroyASprite(&ManSpr[cnt1]);
  for (cnt1=0; cnt1<4; cnt1++)
    {
    DestroyASprite(&FireSpr[cnt1]);
    DestroyBSprite(&EggSpr[cnt1]);
    }
  for (cnt1=0; cnt1<12; cnt1++)
    DestroyASprite(&RckSpr[cnt1]);
  for (cnt1=0; cnt1<7; cnt1++)
    DestroyASprite(&MonSpr[cnt1]);
  DestroyBSprite(&CarSpr);
  }

void DrawSkyBack(void)
  {
  int cnt;
  for (cnt=0; cnt<15; cnt++)
    DLBoxF(0,20+7*cnt,319,27+7*cnt,192+cnt);
  DLBoxF(0,125,319,179,207);
  }

void DrawClouds(BYTE tpage, int noc, BYTE ngt)
  {
  int cnt;
  if (ngt) TBMove(2,96,40,tpage,random(72)*4,random(5)+20,32,30);
  noc+=random(2);
  for (cnt=0; cnt<noc; cnt++)
    TBMove(2,0,180,tpage,random(60)*4,random(15)+20,80,20);
  }

void DrawGroundBack(int *cash1, int *cash2)
  {
  int cnt,cnt2;
  float chgt,nhgt;
  int tend;
  chgt=random(100)+30; tend=random(30);
  DLLineF(0,chgt+20,19,chgt+20,128);
  *cash1=chgt;
  for (cnt=0; cnt<279; cnt++)
    {
    tend+=random(10)-4;
    if (chgt<40) tend+=3; if (chgt>120) tend-=3;
    if (tend<0) tend=0; if (tend>29) tend=29;
    nhgt=chgt+(tend/10.0)-1.9;
    if (nhgt<30) nhgt=30; if (nhgt>129) nhgt=129;
    DLLineF(cnt+20,chgt+20,cnt+21,nhgt+20,128);
    chgt=nhgt;
    }
  DLLineF(300,chgt+20,319,chgt+20,128);
  *cash2=chgt;
  for (cnt=0; cnt<320; cnt++)
    for (cnt2=179; DLGPixA(cnt,cnt2)!=128; cnt2--)
      {
      DLSPixA(cnt,cnt2,random(4)+129);
      //if (cnt>0) if (Inside(DLGPixA(cnt-1,cnt2),123,127) && (random(10)>2))
      //  DLSPixA(cnt,cnt2,random(5)+123);
      //if ((cnt>0) && (cnt2<179))
      //  if (!(!Inside(DLGPixA(cnt-1,cnt2+1),123,127) && !Inside(DLGPixA(cnt-1,cnt2-1),123,127)) && (random(4)>2))
      //    DLSPixA(cnt,cnt2,random(5)+123);
      }
  }

void PrintTime(DWRD rsec)
  {
  char ostr[10];
  sprintf(ostr,"%02ld:%02ld",BoundBy(rsec/60,0,59),BoundBy(rsec%60,0,59));
  DLLPage(3);
  DLSOut(ostr,167,193,4,1);
  }

void PrntSpd(int spd)
  {
  char ostr[15];
  DLLPage(3);
  sprintf(ostr,"Speed:%02d",spd);
  DLSOutF(ostr,163,193,4,1,2);
  }

void TitleBars(BYTE tpage, char *pnm1, char *pnm2, int rndn, int clout, int sc1, int sc2, const char *dtx, int gspd)
  {
  char ostr[50];
  DLLPage(tpage);
  DLBoxF(0,0,319,19,0);
  TBMove(2,0,20,tpage,116,0,80,20);
  DLLPage(tpage);
  DLSOut(pnm1,1,1,15,0);
  DLSOut(pnm2,319-4*DLSLen(pnm2),1,15,0);
  sprintf(ostr,"Games won: %d",sc1); DLSOut(ostr,1,7,4,0);
  sprintf(ostr,"Games won: %d",sc2); DLSOut(ostr,319-4*DLSLen(ostr),7,4,0);
  DLBoxF(0,180,319,199,0);
  sprintf(ostr,"Round %02d",rndn); DLSOutF(ostr,160,181,15,0,1);
  sprintf(ostr,"Clonks out: %02d",clout); DLSOut(ostr,1,181,15,0); DLSOut(ostr,220,181,15,0);
  DLSOut("Captain:",1,187,15,0); DLSOut("Captain:",220,187,15,0);
  DLSOut(dtx,159-DLSLen(dtx)*2,187,15,0);
  PrntSpd(gspd); PrintTime(0);
  }

void CreateBack(BYTE topage, int *cht1, int *cht2, char *pn1, char *pn2, int rndn, int clks, int sco1, int sco2, const char *detx, int gspd, BYTE spc, int rfall, BYTE ngt)
  {
  TitleBars(topage,pn1,pn2,rndn,clks,sco1,sco2,detx,gspd);
  DLLPage(topage);
  DrawSkyBack();
  DrawClouds(topage,rfall/1000,ngt);
  DLLPage(topage);
  DrawGroundBack(cht1,cht2);
  if (spc & 2)
    {
    TBMove(2,0,0,topage,0,*cht1,20,20);
    TBMove(2,0,0,topage,300,*cht2,20,20);
    }
  }

inline void DrawMan(BYTE tpage, MANTYPE *mptr, BYTE plyr)
  {
  if (mptr->onf) ASprite(&FireSpr[random(4)],tpage,mptr->x+random(2),mptr->y-2+20);
  ASprite(&ManSpr[mptr->act*8+plyr*4+mptr->phase/2],tpage,mptr->x,mptr->y+20);
  }

inline void DrawRock(BYTE tpge, ROCKTYPE *rptr)
  {
  if (rptr->y>-10)
    ASprite(&RckSpr[rptr->phase+4*rptr->type],tpge,rptr->x,rptr->y+20);
  }

inline void DrawCat(BYTE plyr, int cstat, int dx, int dy, BYTE tpage)
  {
  BYTE phase=0;
  if (Inside(cstat,0,59)) phase=5-cstat/10;
  if (Inside(cstat,60,65)) phase=cstat-60;
  BSprite(&CatSpr[plyr][phase],tpage,dx,dy);
  }

inline void DrawCar(BYTE plyr, int cstat, int cht, BYTE tpge)
  {
  if (Inside(cstat,0,14))
    DLCopyF(2,2,150,tpge,(cstat-13)*(plyr ? -1 : 1)+308*plyr,cht+11,12,10,1);
  if (cstat==15)
    BSprite(&CarSpr,tpge,304*plyr,cht+11);
  if (Inside(cstat,16,33))
    DLCopyF(2,2,150,tpge,(cstat-18)*(plyr ? 1 : -1)+308*plyr,cht+11,12,10,1);
  }

void DrawLightning(BYTE tpge)
  {
  int cnt;
  DLLPage(tpge);
  for (cnt=1; cnt<=Lgtn.act; cnt++)
    if (Lgtn.ly[cnt]>Lgtn.ly[cnt-1])
      DLLineF(Lgtn.lx[cnt-1],Lgtn.ly[cnt-1]+20,Lgtn.lx[cnt],Lgtn.ly[cnt]+20,135);
  }

inline void DrawTree(BYTE tpage, TREETYPE *tre)
  {
  BSprite(&TreeSpr[tre->type],tpage,tre->x,tre->y+20);
  }

void DrawExplosion(BYTE tpge)
  {
  int cnt;
  if (Expln.act>=0)
    for (cnt=0; cnt<10; cnt++)
      ASprite(&FireSpr[(Expln.act/2+cnt)%4],tpge,Expln.x-sin(cnt)*BoundBy(Expln.act-cnt+2,0,15),Expln.y-cos(cnt)*BoundBy(Expln.act-cnt+2,0,15)+20);
  }

inline void DrawComet(BYTE tpge)
  {
  if (Comet.act>=0)
    {
    ASprite(&FireSpr[random(4)],tpge,Comet.x-2,Comet.y-6+20);
    ASprite(&RckSpr[8],tpge,Comet.x,Comet.y+20);
    }
  }

inline void DrawMonster(BYTE tpge)
  {
  int dact,foot;
  if (Inside(Mons.act,0,10))
    if (Mons.rck<0)
      BSprite(&EggSpr[(Mons.rck+8)/2],tpge,Mons.x+2,Mons.y+20);
    else
      {
      dact=Mons.act; if (dact>6) dact++; if (dact==6) if (Mons.tx<Mons.x) dact=7; ++dact%=2;
      foot=Mons.phase/2; if (foot==3) foot=1; foot--; if (dact) foot*=-1;
      ASprite(&MonSpr[1+3*dact],tpge,Mons.x+8-8*dact-6,Mons.y+5+20-3);
      ASprite(&MonSpr[3*dact],tpge,Mons.x+8*dact-6,Mons.y+Mons.phase/4+20-3);
      if (Mons.act==6) ASprite(&MonSpr[2+3*dact],tpge,Mons.x,Mons.y+4+20);
      else ASprite(&MonSpr[2+3*dact],tpge,Mons.x+foot,Mons.y+10-Mons.phase/4+20-3);
      }
  if (Mons.act==11)
    ASprite(&MonSpr[6],tpge,Mons.x,Mons.y+4+20);
  }

void DrawScr(BYTE tpge,int cht1,int cht2,int ct1,int ct2,int cr1,int cr2,BYTE fphase,BYTE spc)
  {
  int cnt;
  DLCPage(3,tpge);
  DLLPage(tpge);
  for (cnt=0; cnt<MaxRain; cnt++)
    if (Rain[cnt].act>=0)
      if (Inside(DLGPixA(Rain[cnt].x,Rain[cnt].y+20),144,148)) DLSPixA(Rain[cnt].x,Rain[cnt].y+20,134);
      else DLSPixA(Rain[cnt].x,Rain[cnt].y+20,133);
  if (ARain[MaxARain-1].act>=0)
    {
    ARain[MaxARain-1].act=0;
    for (cnt=0; cnt<MaxARain-1; cnt++)
      if (ARain[cnt].act>=0)
	if ((Inside(DLGPixA(ARain[cnt].x,ARain[cnt].y+20),144,148)) || (DLGPixA(ARain[cnt].x,ARain[cnt].y+20)==134))
	  { DLSPixA(ARain[cnt].x,ARain[cnt].y+20,134); ARain[MaxARain-1].act=0; }
	else DLSPixA(Rain[cnt].x,Rain[cnt].y+20,133);
    }
  if (spc & 2)
    {
    TBMove(2,44-8*(fphase/2),0,tpge,12,cht1,8,10);
    TBMove(2,44-8*(((fphase/2)+2)%4),10,tpge,312,cht2,8,10);
    }
  for (cnt=0; cnt<MaxTree; cnt++)
    if (Trees[cnt].act>=0) DrawTree(tpge,&Trees[cnt]);
  DrawExplosion(tpge);
  DrawComet(tpge);
  for (cnt=0; cnt<MaxMan; cnt++)
    if (Inside(Men1[cnt].act,0,11)) DrawMan(tpge,&Men1[cnt],0);
  for (cnt=0; cnt<MaxMan; cnt++)
    if (Inside(Men2[cnt].act,0,11)) DrawMan(tpge,&Men2[cnt],1);
  for (cnt=0; cnt<MaxRck; cnt++)
    if (Rocks[cnt].act>=0) DrawRock(tpge,&Rocks[cnt]);
  DrawMonster(tpge);
  if (ct1>=0) DrawCat(0,ct1,0,cht1+5,tpge);
  if (ct2>=0) DrawCat(1,ct2,304,cht2+5,tpge);
  if (cr1>=0) DrawCar(0,cr1,cht1,tpge);
  if (cr2>=0) DrawCar(1,cr2,cht2,tpge);
  DrawLightning(tpge);
  DLCPageY(3,0,tpge,0,19);
  }

void ARainOut(int rox, int roy)
  {
  int cnt;
  BYTE placed=0;
  for (cnt=0; (cnt<MaxARain-1) && !placed; cnt++)
    if (ARain[cnt].act<0)
      {
      ARain[cnt].act=0;
      ARain[cnt].x=rox;
      ARain[cnt].y=roy;
      placed=1;
      ARain[MaxARain-1].act=0;
      }
  //if (!placed) DLSPixA(0,199,15);
  }

void ReleaseRain(int rrx, int rry)
  {
  if (Inside(DLGPixA(rrx,rry+20),133,134))
    {
    if (DLGPixA(rrx,rry+20)==133) DLSPixA(rrx,rry+20,192+BoundBy((rry)/7,0,15));
    if (DLGPixA(rrx,rry+20)==134) DLSPixA(rrx,rry+20,144+random(5));
    ARainOut(rrx,rry);
    ReleaseRain(rrx,rry-1);
    ReleaseRain(rrx-1,rry);
    ReleaseRain(rrx+1,rry);
    }
  }

BYTE DigFree(int dcx, int dcy, int dcr)
  {
  int cnt,cnt2,pixn;
  int dpx,dpy;
  pixn=2*M_PI*dcr;
  for (cnt=0; cnt<pixn/2; cnt++)
    {
    dpx=sin(cnt*2*M_PI/pixn)*dcr;
    dpy=cos(cnt*2*M_PI/pixn)*dcr;
    for (cnt2=dcx-dpx; cnt2<=dcx+dpx; cnt2++)
      if (Inside(cnt2,0,319) && Inside(dcy+dpy,0,157))
	{
	if (Inside(DLGPixA(cnt2,dcy+dpy+20),128,132))
	  DLSPixA(cnt2,dcy+dpy+20,144+random(5));
	if (Inside(DLGPixA(cnt2,dcy+dpy+20),123,127))
	  return 0;
	ReleaseRain(cnt2,dcy+dpy-1);
	ReleaseRain(cnt2-1,dcy+dpy);
	ReleaseRain(cnt2+1,dcy+dpy);
	}
    }
  return 1;
  }

void MoveMan(MANTYPE *mptr, int rcarea, int cht)
  {
  int fdis;
  DLLPage(3);
  if (Inside(DLGPixA(mptr->x+4,mptr->y+5+20),133,134)) mptr->onf=0;
  if ((mptr->onf) && (random(3)==0)) mptr->strn--;
  if (mptr->strn<=0) { mptr->strn=0; if (mptr->act!=6) mptr->act=11; }
  switch(mptr->act)
    {
    case 0: // Walk
    case 1:
      if (rcarea>=0)
	if (Inside(mptr->x,rcarea,rcarea+16) && Inside(mptr->y+20,cht,cht+16) && (random(6)==0))
	  if (mptr->strn<80) mptr->strn++;
      fdis=0; while (!Inside(DLGPixA(mptr->x+3,mptr->y+9+20+fdis),123,132)) fdis++;
      if (fdis>3) { mptr->act=6; mptr->fdur=30; mptr->fwin=0; }
      else
	{
	mptr->y+=fdis;
	if ((mptr->x<mptr->tx) && (!Inside(DLGPixA(mptr->x+6,mptr->y+2+20),123,132)) && (!Inside(DLGPixA(mptr->x+6,mptr->y+1+20),123,134)))
	  { (mptr->x)++; (++(mptr->phase))%=8; mptr->act=0; }
	if ((mptr->x>mptr->tx) && (!Inside(DLGPixA(mptr->x+1,mptr->y+2+20),123,132)) && (!Inside(DLGPixA(mptr->x+1,mptr->y+1+20),123,134)))
	  { (mptr->x)--; (++(mptr->phase))%=8; mptr->act=1; }
	while (Inside(DLGPixA(mptr->x+4,mptr->y+8+20),123,132)) mptr->y--;
	if (Inside(DLGPixA(mptr->x+3,mptr->y+3+20),133,134))
	  { mptr->act+=7; mptr->phase=0; mptr->fdur=200; }
	}
      break;
    case 2: // Fight
    case 3:
      (++(mptr->phase))%=8;
      mptr->fdur--;
      if ((mptr->fdur)<=0)
	{
	if (mptr->fwin)
	  {
	  mptr->act+=2; mptr->phase=0;
	  mptr->strn-=5;
	  }
	else
	  {
	  mptr->strn-=10;
	  if (mptr->act==2) mptr->fwin=-1;
	  if (mptr->act==3) mptr->fwin=+1;
	  mptr->act=6; mptr->phase=0; mptr->fdur=0;
	  if (Inside(DLGPixA(mptr->x+4,mptr->y-2+20),123,132)) { mptr->fdur=15; mptr->fwin=0; }
	  STP=5+random(3);
	  }
	}
      break;
    case 4: // Throw
    case 5:
      mptr->phase++;
      if (mptr->phase>7) { mptr->act-=4; mptr->phase=0; }
      break;
    case 6: // Fly
      (++(mptr->phase))%=8;
      mptr->fdur++;
      fdis=BoundBy(mptr->x+mptr->fwin,0,311);
      while (mptr->x!=fdis)
	{
	mptr->x+=1-2*(fdis<mptr->x);
	if (Inside(DLGPixA(mptr->x+1,mptr->y+4+20),123,132)) { mptr->x++; fdis=mptr->x; mptr->fwin=0; mptr->fdur=20; }
	if (Inside(DLGPixA(mptr->x+6,mptr->y+4+20),123,132)) { mptr->x--; fdis=mptr->x; mptr->fwin=0; mptr->fdur=20; }
	//if (Inside(DLGPixA(mptr->x+3,mptr->y+4+20),123,132)) EmMessage("Man inside rock!");
	}
      fdis=BoundBy(mptr->y+(mptr->fdur-15)/10,-15,152);
      while (mptr->y!=fdis)
	{
	mptr->y+=1-2*(fdis<mptr->y);
	if (Inside(DLGPixA(mptr->x+3,mptr->y-1+20),123,132)) { fdis=mptr->y; mptr->fdur=25; }
	if (Inside(DLGPixA(mptr->x+3,mptr->y+4+20),133,134)) { fdis=mptr->y; mptr->act=7; mptr->fdur=200; if (mptr->tx<mptr->x) mptr->act=8; STP=3; }
	if (mptr->fdur>10)
	  if (Inside(DLGPixA(mptr->x+1,mptr->y+9+20),123,132) || Inside(DLGPixA(mptr->x+6,mptr->y+9+20),123,132))
	   // if (Inside(DLGPixA(mptr->x+3,mptr->y+9+20),123,132))
	    { fdis=mptr->y; mptr->act=0; if (mptr->tx<mptr->x) mptr->act=1; }
	//if (Inside(DLGPixA(mptr->x+3,mptr->y+4+20),123,132)) EmMessage("Man inside rock!");
	}
      break;
    case 7: // Swim
    case 8:
      (++(mptr->phase))%=8;
      if (!Inside(DLGPixA(mptr->x+4,mptr->y+4+20),133,134)) mptr->y++;
      if ((mptr->x<mptr->tx) && (!Inside(DLGPixA(mptr->x+6,mptr->y+3+20),123,132)))
	{ (mptr->x)++; mptr->act=7; }
      if ((mptr->x>mptr->tx) && (!Inside(DLGPixA(mptr->x+1,mptr->y+3+20),123,132)))
	{ (mptr->x)--; mptr->act=8; }
      if (Inside(DLGPixA(mptr->x+4,mptr->y+3+20),133,134)) mptr->y--;
      if (Inside(DLGPixA(mptr->x+4,mptr->y+2+20),123,132)) mptr->strn--;
      if (Inside(DLGPixA(mptr->x+4,mptr->y+8+20),123,132)) { mptr->act-=7; mptr->phase=0; }
      if (mptr->fdur>0) mptr->fdur--; if (mptr->fdur==0) mptr->strn--;
      break;
    case 9:
    case 10: // Dig
      (++(mptr->phase))%=8;
      if (mptr->phase==7)
	{
	if (DigFree(mptr->x+6-4*(mptr->act==10),mptr->y+3+mptr->fwin*2,5))
	  { mptr->x+=1-2*(mptr->act==10); mptr->y+=mptr->fwin; }
	else
	  { mptr->act-=9; mptr->phase=0; mptr->tx=mptr->x; break; }
	}
      if (!(Inside(DLGPixA(mptr->x+8*(mptr->act==9),mptr->y+8+mptr->fwin+20),123,132) && Inside(mptr->x,1,310)))
	{ mptr->act-=9; mptr->phase=0; mptr->tx=mptr->x; break; }
      if (mptr->y>148) mptr->fwin=0;
      if (Inside(DLGPixA(mptr->x+3,mptr->y+3+20),133,134))
	  { mptr->act-=2; mptr->phase=0; mptr->fdur=200; }
      break;
    case 11: // Dead
      mptr->phase=0;
      mptr->onf=0;
      if (mptr->fdur!=4444) { STP=8; mptr->fdur=4444; }
      if (!Inside(DLGPixA(mptr->x+3,mptr->y+9+20),123,132) && (mptr->y<150)) mptr->y++;
      break;
    case 12: // Wait for catapult
      mptr->phase--;
      if (mptr->phase<=0) { mptr->act=6; STP=4; }
      break;
    }
  }

void MoveMen(int *mn1,int *mn2,int *cst1,int *cst2,BYTE rndspc,int cht1,int cht2)
  {
  int cnt;
  int recarea=-1;
  int mnn;
  char ostr[5];
  if ((rndspc & 2) && !((*mn1==1) && (*mn2==1))) recarea=0;
  mnn=0;
  for (cnt=0; cnt<MaxMan; cnt++)
    if (Men1[cnt].act>=0)
      {
      MoveMan(&Men1[cnt],recarea,cht1);
      if (Men1[cnt].strn>0) mnn++;
      }
  if (mnn!=*mn1)
    {
    sprintf(ostr,"%02d",mnn); DLSOut(ostr,49,181,15,16);
    *mn1=mnn;
    }
  if (*cst1!=Men1[0].strn)
    { DLBoxF(33,187,83,191,14); DLBoxF(33+(Men1[0].strn)/2,187,83,191,0); *cst1=Men1[0].strn; }
  if ((rndspc & 2) && !((*mn1==1) && (*mn2==1))) recarea=300;
  mnn=0;
  for (cnt=0; cnt<MaxMan; cnt++)
    if (Men2[cnt].act>=0)
      {
      MoveMan(&Men2[cnt],recarea,cht2);
      if (Men2[cnt].strn>0) mnn++;
      }
  if (mnn!=*mn2)
    {
    sprintf(ostr,"%02d",mnn); DLSOut(ostr,268,181,15,16);
    *mn2=mnn;
    }
  if (*cst2!=Men2[0].strn)
    { DLBoxF(252,187,302,191,14); DLBoxF(252+(Men2[0].strn)/2,187,302,191,0); *cst2=Men2[0].strn; }
  }

void CheckMenHit(int lhx, int lhy, MANTYPE *mptr, int range)
  {
  MANTYPE *pc;
  for (pc=mptr; pc<mptr+MaxMan; pc++)
    if (Inside(pc->act,0,10))
      if (Inside(pc->x,lhx-range,lhx+range) && Inside(pc->y,lhy-range,lhy+range))
	{
	pc->strn-=15;
	if (pc->act%2==0) pc->fwin=-1;
	if (pc->act%2!=0) pc->fwin=+1;
	pc->act=6; pc->phase=0; pc->fdur=0;
	STP=5+random(3);
	}
  }

void CheckTreeHit(int thx, int thy)
  {
  int cnt;
  for (cnt=0; cnt<MaxTree; cnt++)
    if ((Trees[cnt].act>=0) && (Inside(Trees[cnt].type,0,1)))
      if (Inside(Trees[cnt].x+8,thx-10,thx+10) && Inside(Trees[cnt].y+10,thy-10,thy+10))
	{
	Trees[cnt].type=3;
	Trees[cnt].bdur=300;
	}
  }

void Explode(int exx, int exy)
  {
  DigFree(exx,exy,12);
  CheckMenHit(exx,exy,Men1,12); CheckMenHit(exx,exy,Men2,12);
  CheckTreeHit(exx,exy);
  Expln.act=7; Expln.x=exx; Expln.y=exy;
  STP=2;
  }

void MoveRocks(int *cr1, int *cr2, int *crl1, int *crl2, int cht1, int cht2)
  {
  int rollto;
  int cnt;
  int fdis;
  ROCKTYPE *pc;
  for (pc=Rocks; pc<Rocks+MaxRck; pc++)
    if (pc->act>=0)
      {
      DLLPage(3);
      switch (pc->act)
	{
	case 0:  // Fly
	  (++(pc->phase))%=4;
	  pc->fdur+=2;
	  fdis=BoundBy(pc->x+pc->fwin,4,311);
	  while (pc->x!=fdis)
	    {
	    pc->x+=1-2*(fdis<pc->x);
	    if (Inside(DLGPixA(pc->x-1,pc->y+1+20),123,132)) { fdis=pc->x; pc->fwin=0; pc->fdur=35; }
	    if (Inside(DLGPixA(pc->x+4,pc->y+1+20),123,132)) { fdis=pc->x; pc->fwin=0; pc->fdur=35; }
	    }
	  fdis=BoundBy(pc->y+(pc->fdur-20)/10,-15,154);
	  while (pc->y!=fdis)
	    {
	    pc->y+=1-2*(fdis<pc->y);
	    if (Inside(DLGPixA(pc->x+1,pc->y-1+20),123,132)) { fdis=pc->y; pc->fdur=35; }
	    if ((Inside(DLGPixA(pc->x,pc->y+4+20),123,132)) || (Inside(DLGPixA(pc->x+3,pc->y+4+20),123,132)))
	      if (pc->type!=2)
		{ fdis=pc->y; pc->act=1; STP=0; }
	      else
		{ Explode(pc->x,pc->y); pc->act=-1; break; }
	    }
	  if ((*cr1==15) && (pc->type!=2))
	    if (Inside(pc->y+1+20,cht1+12,cht1+17) && Inside(pc->x+1,3,14))
	      { pc->act=-1; (*crl1)+=1+3*(pc->type==1); STP=1; }
	  if ((*cr2==15) && (pc->type!=2))
	    if (Inside(pc->y+1+20,cht2+12,cht2+17) && Inside(pc->x+1,306,317))
	      { pc->act=-1; (*crl2)+=1+3*(pc->type==1); STP=1; }
	  break;
	case 1: // Roll
	  if (Inside(DLGPixA(pc->x+2,pc->y+4+20),123,132))
	    {
	    rollto=100;
	    for (cnt=-1; cnt<2; cnt++)
	      if (Inside(pc->x+2+cnt,4,312))
		if (!Inside(DLGPixA(pc->x+2+cnt,pc->y+4+20),123,132))
		  rollto=cnt;
	    if (rollto==100)
	      for (cnt=-2; cnt<3; cnt++)
		if (Inside(pc->x+2+cnt,4,312))
		  if (!Inside(DLGPixA(pc->x+2+cnt,pc->y+4+20),123,132))
		    rollto=cnt;
	    if (rollto!=100)
	      {
	      pc->x+=rollto;
	      (++(pc->phase))%=4;
	      }
	    else
	      pc->act=2;
	    }
	  else
	    pc->y++;
	  break;
	case 2: // Dead
	  if (!Inside(DLGPixA(pc->x+1,pc->y+4+20),123,132)) pc->y++;
	  break;
	}
      }
  }

void MoveRainDrop(RAINTYPE *rptr)
  {
  int cnt;
  BYTE drp, chkl, chkr;
  DLLPage(3);
  if (!Inside(DLGPixA(rptr->x,rptr->y+1+20),123,134)) rptr->y++;
  else
    {
    drp=0; chkl=chkr=1;
    for (cnt=1; (chkl+chkr) && !drp; cnt++)
      {
      if (rptr->x-cnt<0)   chkl=0;
      if (rptr->x+cnt>319) chkr=0;
      if (chkl)
	{
	if (Inside(DLGPixA(rptr->x-cnt,rptr->y+20),123,134)) chkl=0;
	if (!Inside(DLGPixA(rptr->x-cnt,rptr->y+1+20),123,134))
	  { rptr->x-=cnt; rptr->y++; drp=1; }
	}
      if (chkr && !drp)
	{
	if (Inside(DLGPixA(rptr->x+cnt,rptr->y+20),123,134)) chkr=0;
	if (!Inside(DLGPixA(rptr->x+cnt,rptr->y+1+20),123,134))
	  { rptr->x+=cnt; rptr->y++; drp=1; }
	}
      }
    if (!drp && ((rptr->x-cnt<0) || (rptr->x+cnt>319))) { rptr->act=-1; return; }
    if (!drp)
      {
      if (Inside(DLGPixA(rptr->x,rptr->y+20),144,148))
	{ DLSPixA(rptr->x,rptr->y+20,134); rptr->act=-1; }
      else
	{
	if (Inside(DLGPixA(rptr->x,rptr->y+20),192,207))
	  { DLSPixA(rptr->x,rptr->y+20,133); rptr->act=-1; }
	else
	  {
	  rptr->y--;
	  }
	}
      }
    }
  }

void MoveRain(void)
  {
  RAINTYPE *pc;
  int armvd=0;
  for (pc=Rain; pc<Rain+MaxRain; pc++)
    if (pc->act>=0)
      MoveRainDrop(pc);
  for (pc=ARain; (pc<ARain+MaxARain) && (armvd<50); pc++)
    if (pc->act>=0)
      {
      while (pc->act>=0) MoveRainDrop(pc);
      armvd++;
      }
  }

void MoveLight(int lpro, BYTE ngt)
  {
  static BYTE lgton;
  int backstroke;
  int lhx,lhy;
  LIGHTYPE *lptr;
  lptr=&Lgtn;
  if (lptr->act>=39)
    {
    lptr->act=-1;
    if (!CTStatus) { SetDAC(0,256,cpal[ngt*2]); lgton=0; }
    }
  if (lptr->act>=0)
    {
    DLLPage(3);
    if (Inside(DLGPixA(lptr->lx[lptr->act],lptr->ly[lptr->act]+20),123,134))
      {
      if (!CTStatus) { SetDAC(0,256,cpal[ngt*2]); lgton=0; }
      while (Inside(DLGPixA(lptr->lx[lptr->act],lptr->ly[lptr->act]+20),123,134)) lptr->ly[lptr->act]--;
      lptr->ly[lptr->act]++;
      lhx=lptr->lx[lptr->act]; lhy=lptr->ly[lptr->act];
      CheckMenHit(lhx,lhy,Men1,10); CheckMenHit(lhx,lhy,Men2,10);
      CheckTreeHit(lhx,lhy);
      while (Inside(DLGPixA(lhx,lhy+20),133,134))
	{
	lhx--; if (Inside(DLGPixA(lhx,lhy+20),133,134)) lhy++;
	CheckMenHit(lhx,lhy,Men1,2); CheckMenHit(lhx,lhy,Men2,2);
	}
      lhx=lptr->lx[lptr->act]; lhy=lptr->ly[lptr->act];
      while (Inside(DLGPixA(lhx,lhy+20),133,134))
	{
	lhx++; if (Inside(DLGPixA(lhx,lhy+20),133,134)) lhy++;
	CheckMenHit(lhx,lhy,Men1,2); CheckMenHit(lhx,lhy,Men2,2);
	}
      lptr->act=-1;
      }
    }
  if (lptr->act<0)
    {
    if (lgton && !CTStatus) { SetDAC(0,256,cpal[ngt*2]); lgton=0; }
    if (random(lpro)==0)
      {
      lptr->act=0;
      lptr->lx[0]=random(320); lptr->ly[0]=0;
      }
    }
  if (lptr->act>=0)
    {
    lptr->act++;
    if ((lptr->act%4==0) && !CTStatus) { SetDAC(0,256,cpal[1+ngt*2]); lgton=1; }
    if ((lptr->act%10==0) && !CTStatus) { SetDAC(0,256,cpal[ngt*2]); lgton=0; if (random(2)==0) STP=9; }
    if ((random(8)==0) && (lptr->act>=2))
      {
      backstroke=2+BoundBy(random(lptr->act-2),0,3);
      lptr->lx[lptr->act]=BoundBy(lptr->lx[lptr->act-backstroke],0,319);
      lptr->ly[lptr->act]=BoundBy(lptr->ly[lptr->act-backstroke],0,159);
      }
    else
      {
      lptr->lx[lptr->act]=BoundBy(lptr->lx[lptr->act-1]+random(40)-19,0,319);
      lptr->ly[lptr->act]=BoundBy(lptr->ly[lptr->act-1]+random(5)+5,0,159);
      }
    }
  }

void MoveTrees(void)
  {
  TREETYPE *pc;
  for (pc=Trees; pc<Trees+MaxTree; pc++)
    if (pc->act>=0)
      if (Inside(pc->type,3,5))
	{
	if (random(2)==0) pc->type=random(3)+3;
	pc->bdur--;
	if (pc->bdur<=0) pc->type=2;
	DLLPage(3);
	if (Inside(DLGPixA(pc->x+8,pc->y+12+20),133,134)) pc->type=2;
	}
  }

void MoveComet(BYTE ngt, BYTE con)
  {
  if (Comet.act>=0)
    {
    DLLPage(3);
    if (Inside(DLGPixA(Comet.x+2,Comet.y+2+20),123,132))
      { Comet.act=-1; Explode(Comet.x+2,Comet.y+2); }
    Comet.y+=4;
    Comet.x+=Comet.xs;
    if (!(Inside(Comet.y,-15,155) && Inside(Comet.x,0,315))) Comet.act=-1;
    }
  else
    if (con && (random(8000-4000*ngt)==0))
      { Comet.act=0; Comet.x=random(200)+60; Comet.y=-15; Comet.xs=random(7)-3; }
  }

void MoveMonster(void)
  {
  int oldx;
  oldx=Mons.x;
  MoveMan(&Mons,1,0); Mons.x=BoundBy(Mons.x,6,305);
  if (Mons.rck>=0) { if (oldx==Mons.x) Mons.rck++; else Mons.rck=0; }
  else { Mons.x=oldx; if (Inside(Mons.act,0,1)) { if (Mons.rck==-8) STP=11; Mons.rck++; } }
  if (Mons.rck>10)
    {
    switch(Mons.act)
      {
      case 0: case 7: Mons.tx=6;   break;
      case 1: case 8: Mons.tx=305; break;
      }
    Mons.rck=0;
    }
  if (Inside(Mons.act,7,8)) Mons.fdur=100;
  if (Mons.x==Mons.tx) Mons.tx=random(280)+10;
  if (Inside(Mons.act,0,1) && (random(150)==0))
    if (!Inside(DLGPixA(Mons.x+4,Mons.y-2+20),123,134))
      {
      Mons.fwin=1-2*Mons.act;
      Mons.fdur=-7;
      Mons.act=6;
      Mons.phase=0;
      STP=11;
      }
  }

void NewRain(void)
  {
  int cnt;
  BYTE placed=0;
  for (cnt=0; (cnt<MaxRain) && !placed; cnt++)
    if (Rain[cnt].act<0)
      {
      Rain[cnt].act=0;
      Rain[cnt].x=random(320);
      Rain[cnt].y=0;
      placed=1;
      }
  if (!placed) EmMessage("Couldn't place rain drop!");
  }

void NewRockOut(int nrx, int nry, int nrfdur, int nrfwin, int ntype)
  {
  int cnt;
  BYTE placed=0;
  for (cnt=0; (cnt<MaxRck) && !placed; cnt++)
    if (Rocks[cnt].act<0)
      {
      Rocks[cnt].act=0; Rocks[cnt].phase=random(4);
      Rocks[cnt].x=nrx; Rocks[cnt].y=nry;
      Rocks[cnt].fdur=nrfdur; Rocks[cnt].fwin=nrfwin;
      Rocks[cnt].type=ntype;
      placed=1;
      }
  if (!placed) EmMessage("Couldn't place rock!");
  }

void CaptStop(MANTYPE *mptr)
  {
  mptr->tx=mptr->x;
  if (Inside(mptr->act,9,10))
    mptr->act-=9;
  }

void CaptLeft(MANTYPE *mptr)
  {
  mptr->tx=0;
  if (Inside(mptr->act,9,10))
    {
    mptr->act=10;
    mptr->fwin=0;
    }
  }

void CaptRight(MANTYPE *mptr)
  {
  mptr->tx=311;
  if (Inside(mptr->act,9,10))
    {
    mptr->act=9;
    mptr->fwin=0;
    }
  }

void AllMenTo(MANTYPE *mptr, int tox)
  {
  MANTYPE *pc;
  for (pc=mptr+1; pc<mptr+MaxMan; pc++)
    if (pc->act>=0)
      pc->tx=BoundBy(tox+random(10)-5,0,311);
  }

void AllMenStop(MANTYPE *mptr)
  {
  int mcnt=0,xval=0;
  MANTYPE *pc;
  for (pc=mptr+1; pc<mptr+MaxMan; pc++)
    if (Inside(pc->act,0,10))
      {
      mcnt++;
      xval+=pc->x;
      }
  if (mcnt>0)
    AllMenTo(mptr,xval/mcnt);
  }

void AllMenThrow(MANTYPE *mptr)
  {
  MANTYPE *pc;
  int rockdir;
  for (pc=mptr; pc<mptr+MaxMan; pc++)
    if (Inside(pc->act,0,1) && (pc->rck>0))
      {
      pc->act+=4;
      pc->phase=0;
      rockdir=-1; if (pc->act==4) rockdir=1;
      NewRockOut(pc->x+4,pc->y-2,0,rockdir,pc->rck-1);
      pc->rck=0;
      }
  }

void AllMenJump(MANTYPE *mptr)
  {
  MANTYPE *pc;
  DLLPage(3);
  for (pc=mptr; pc<mptr+MaxMan; pc++)
    if (Inside(pc->act,0,1))
      if (!Inside(DLGPixA(pc->x+4,pc->y-2+20),123,134))
	{
	pc->fwin=1-2*pc->act;
	pc->fdur=-7;
	pc->act=6;
	pc->phase=0;
	}
  }

void CaptBurrow(MANTYPE *mptr)
  {
  if (mptr->act==0) mptr->act=9;
  if (mptr->act==1) mptr->act=10;
  if (Inside(mptr->act,9,10))
    {
    mptr->phase=0;
    mptr->fwin=1;
    mptr->fdur=0;
    }
  }

void GameControl(char inc, char xinc, int *gspd, BYTE spc)//, BYTE cscr)
  {
  if (inc==conf.kcom[0]) CaptLeft(Men1);
  if (inc==conf.kcom[1]) CaptStop(Men1);
  if (inc==conf.kcom[2]) CaptRight(Men1);
  if (inc==conf.kcom[3]) AllMenTo(Men1,0);
  if (inc==conf.kcom[4]) AllMenStop(Men1);
  if (inc==conf.kcom[5]) AllMenTo(Men1,311);
  if (inc==conf.kcom[6]) if (spc & 4) AllMenJump(Men1);
  if (inc==conf.kcom[7]) AllMenThrow(Men1);
  if (inc==conf.kcom[8]) if (spc & 4) CaptBurrow(Men1);
  if (inc==conf.kcom[9]) CaptLeft(Men2);
  if (inc==conf.kcom[10]) CaptStop(Men2);
  if (inc==conf.kcom[11]) CaptRight(Men2);
  if (inc==conf.kcom[12]) AllMenTo(Men2,0);
  if (inc==conf.kcom[13]) AllMenStop(Men2);
  if (inc==conf.kcom[14]) AllMenTo(Men2,311);
  if (inc==conf.kcom[15]) if (spc & 4) AllMenJump(Men2);
  if (inc==conf.kcom[16]) AllMenThrow(Men2);
  if (inc==conf.kcom[17]) if (spc & 4) CaptBurrow(Men2);
  switch(xinc)
    {
    //case  59: DLPPage(2); getch();                    break;
    //case  60: DLPPage(3); getch();                    break;
    //case  61: if (!SaveDLG("snapshot.dlg",cscr)) Message("snapshot saved"); break;
    case  63: if (*gspd<10) (*gspd)++; PrntSpd(*gspd); break;
    case  64: if (*gspd>1)  (*gspd)--; PrntSpd(*gspd); break;
    }
  }

void CheckFight(void)
  {
  MANTYPE *pc1;
  MANTYPE *pc2;
  for (pc1=Men1; pc1<Men1+MaxMan; pc1++)
    for (pc2=Men2; pc2<Men2+MaxMan; pc2++)
      if ((Inside(pc2->act,0,1) || Inside(pc2->act,9,10))
       && (Inside(pc1->act,0,1) || Inside(pc1->act,9,10)))
	if ((Inside(pc2->x,pc1->x+2,pc1->x+4))
	 && (Inside(pc2->y,pc1->y-5,pc1->y+7)))
	  {
	  pc1->act=2; pc2->act=3;
	  if (pc1->tx<pc2->tx) { pc1->act=3; pc2->act=2; }
	  if (pc1->onf) pc2->onf=1;
	  if (pc2->onf) pc1->onf=1;
	  if (pc1->strn>pc2->strn)
	    {
	    pc1->fdur=pc2->fdur=pc2->strn/5;
	    pc1->fwin=1; pc2->fwin=0;
	    }
	  if (pc1->strn<pc2->strn)
	    {
	    pc1->fdur=pc2->fdur=pc1->strn/5;
	    pc1->fwin=0; pc2->fwin=1;
	    }
	  if (pc1->strn==pc2->strn)
	    {
	    pc1->fdur=pc2->fdur=pc1->strn/5;
	    pc1->fwin=0; pc2->fwin=0;
	    }
	  STP=5+random(3);
	  }
  }

void CheckRocks(MANTYPE *mptr)
  {
  MANTYPE *mpc;
  ROCKTYPE *rpc;
  for (mpc=mptr; mpc<mptr+MaxMan; mpc++)
    if (Inside(mpc->act,0,1) || Inside(mpc->act,7,10))
      for (rpc=Rocks; rpc<Rocks+MaxRck; rpc++)
	{
	if (rpc->act==2)
	  if ((rpc->x==mpc->x+2) && Inside(rpc->y,mpc->y+0,mpc->y+8))
	    if (mpc->rck==0)
	      { mpc->rck=rpc->type+1; rpc->act=-1; }
	if (Inside(rpc->act,0,1))
	  if (Inside(rpc->x,mpc->x+1,mpc->x+3)
	   && Inside(rpc->y,mpc->y+0,mpc->y+6))
	    {
	    mpc->strn-=5; if (mpc->strn<=0) mpc->strn=0;
	    if ((mpc->act%2)==0) mpc->fwin=-1;
	    else mpc->fwin=1;
	    mpc->act=6; mpc->phase=0; mpc->fdur=0;
	    if (rpc->type!=2) STP=5+random(3);
	    }
	}
  }

void CheckMonster(MANTYPE *mptr)
  {
  int cnt;
  MANTYPE *mpc;
  if (Inside(Mons.act,0,1) || Inside(Mons.act,7,8))
    {
    for (mpc=mptr; mpc<mptr+MaxMan; mpc++)
      if (Inside(mpc->act,0,1) || Inside(mpc->act,7,10))
	if (Inside(mpc->x,Mons.x-6,Mons.x+14) && Inside(mpc->y,Mons.y-4,Mons.y+6))
	  {
	  mpc->strn-=5;
	  switch(Mons.act)
	    {
	    case 0: case 7: mpc->fwin=-1; break;
	    case 1: case 8: mpc->fwin=1;  break;
	    }
	  mpc->act=6; mpc->phase=0; mpc->fdur=0;
	  STP=5+random(3);
	  }
      for (cnt=0; cnt<MaxRck; cnt++)
	if (Rocks[cnt].act==0)
	  if (Inside(Rocks[cnt].x,Mons.x-6,Mons.x+10) && Inside(Rocks[cnt].y,Mons.y-2,Mons.y+4))
	    {
	    Mons.strn-=5;
	    if (Rocks[cnt].fwin<0) Mons.tx=random(Mons.x-6)+6; else Mons.tx=random(304-Mons.x)+Mons.x;
	    Rocks[cnt].act=1;
	    if (Rocks[cnt].type==2) { Explode(Rocks[cnt].x+2,Rocks[cnt].y+2); Rocks[cnt].act=-1; Mons.strn-=5; }
	    }
    }
  }

void CheckCat(int *cstat, int *cload, MANTYPE *men, BYTE plyr, int cht)
  {
  MANTYPE *pc;
  if (*cstat==0)
    for (pc=men; (pc<men+MaxMan) && (*cstat==0); pc++)
      if ((pc->rck>0) && (Inside(pc->act,0,1)))
	if (Inside(pc->x,plyr*304,plyr*304+16) && Inside(pc->y+20,cht,cht+20))
	  {
	  if ((random(15)==0) && (pc!=men))
	    {
	    pc->act=12;
	    pc->phase=62;
	    pc->x=10+298*plyr;
	    pc->y=cht+6-20;
	    pc->fdur=-30+random(20);
	    pc->fwin=4-8*plyr;
	    (*cstat)=1;
	    (*cload)=0;
	    }
	  else
	    {
	    *cload=pc->rck;
	    pc->rck=0;
	    *cstat=1;
	    }
	  }
  if (Inside(*cstat,1,65)) (*cstat)++;
  if ((*cstat==63) && (*cload)) STP=10;
  if ((*cstat==65) && (*cload))
    NewRockOut(10+298*plyr,cht+6-20,-70+random(50),4-8*plyr,*cload-1);
  if (*cstat==66) *cstat=0;
  }

BYTE NewManOut(MANTYPE *mptr,int x,int y,int tx,int phs,int str,int act,int fdr,int fwn,int rck,int onf)
  {
  MANTYPE *pc;
  for (pc=mptr; (pc<mptr+MaxMan) && (pc->act>=0); pc++);
  if (pc>=mptr+MaxMan)
    for (pc=mptr; (pc<mptr+MaxMan) && (pc->act!=11); pc++);
  if (pc>=mptr+MaxMan) return 0;
  pc->x=x; pc->y=y; pc->tx=tx; pc->phase=phs; pc->strn=str; pc->act=act; pc->fdur=fdr; pc->fwin=fwn; pc->rck=rck; pc->onf=onf;
  return 1;
  }

void CheckCar(int *cstat, int *cload, MANTYPE *mptr, int cht, BYTE plyr)
  {
  if (Inside(*cstat,0,14)) (*cstat)++;
  if ((*cstat==15) && (*cload>=5)) (*cstat)=16;
  if (Inside(*cstat,16,31)) (*cstat)++;
  if ((*cstat==32) && NewManOut(mptr,3+306*plyr,cht-13,40+239*plyr,63,95,12,-3,1-2*plyr,0,0))
    { (*cload)-=5; (*cstat)++; }
  if (Inside(*cstat,33,80)) (*cstat)++;
  if (*cstat==81) (*cstat)=0;
  }

void CheckTrees(TREETYPE *tre, MANTYPE *men)
  {
  TREETYPE *tpc;
  MANTYPE *mpc;
  for (mpc=men; mpc<men+MaxMan; mpc++)
    if (Inside(mpc->act,0,1))
      for (tpc=tre; tpc<tre+MaxTree; tpc++)
	if (Inside(tpc->type,3,5) && (tpc->act>=0))
	  if (Inside(mpc->x,tpc->x-2,tpc->x+10) && Inside(mpc->y,tpc->y,tpc->y+16))
	    mpc->onf=1;
  }

void SetUpMen(int number, MANTYPE *mptr, int range1, int range2, int yco, int act, BYTE rpm)
  {
  MANTYPE *pc;
  for (pc=mptr; pc<mptr+MaxMan; pc++) pc->act=-1;
  for (pc=mptr; pc<mptr+number; pc++)
    {
    pc->x=range1+random(range2-range1);
    pc->y=yco; pc->tx=pc->x;
    pc->phase=random(8); pc->act=act;
    pc->strn=80+random(10);
    pc->fdur=pc->fwin=0;
    if (rpm) pc->rck=1; else pc->rck=0;
    pc->onf=0;
    }
  pc->strn=85+random(10);
  }

void SetUpRocks(int rout, BYTE spc)
  {
  ROCKTYPE *pc;
  DLLPage(3);
  for (pc=Rocks; pc<Rocks+MaxRck; pc++)
    pc->act=-1;
  for (pc=Rocks; (pc<Rocks+MaxRck) && (pc<Rocks+rout); pc++)
    {
    pc->act=2;
    pc->x=random(310)+3;
    for (pc->y=0; !Inside(DLGPixA(pc->x,pc->y+20),123,132); pc->y++);
    pc->y+=random(150-pc->y)+5;
    pc->phase=random(4);
    pc->type=0;
    if ((spc & 32) && (random(7)==0)) pc->type=1;
    if ((spc & 64) && (random(5)==0)) pc->type=2;
    }
  }

void SetUpRain(void)
  {
  int cnt;
  for (cnt=0; cnt<MaxRain; cnt++)
    Rain[cnt].act=-1;
  for (cnt=0; cnt<MaxARain; cnt++)
    ARain[cnt].act=-1;
  }

void SetUpTrees(int num)
  {
  int cnt;
  int tpx,tpy;
  for (cnt=0; cnt<MaxTree; cnt++)
    Trees[cnt].act=-1;
  for (cnt=0; cnt<num; cnt++)
    {
    Trees[cnt].act=0;
    Trees[cnt].type=random(2);
    tpx=random(66)*4+20;
    tpy=0; DLLPage(3); while (!Inside(DLGPixA(tpx+7,tpy+15+20),123,134)) tpy++;
    Trees[cnt].x=tpx;
    Trees[cnt].y=tpy;
    Trees[cnt].bdur=0;
    }
  }

void SetUpMonster(BYTE mact)
  {
  if (mact)
    {
    Mons.act=6;
    Mons.x=random(50)*4+48; Mons.y=-15;
    Mons.phase=0;
    Mons.tx=Mons.x+20;
    Mons.fdur=-30;
    Mons.fwin=0;
    Mons.strn=100;
    Mons.rck=-8;
    Mons.onf=0;
    }
  else
    Mons.act=-1;
  }

void SetRound(ROUNDTYPE *rndptr, int menout, const char *text, int rpm, int rnam, int lgtpr, int spc)
  {
  rndptr->mout=BoundBy(menout,1,MaxMan);
  rndptr->descr=text;
  rndptr->rckpm=rpm;
  rndptr->rainam=rnam;
  rndptr->lgtprob=lgtpr;
  rndptr->spec=spc;
  }

void SetUpRounds(ROUNDTYPE *rptr, int *rnum)
  {
  SetRound(rptr+0 ,1 ,"May the stronger win."         ,0 ,0   ,0  ,0  ); // spec:
  SetRound(rptr+1 ,10,"Watch your captain!"           ,0 ,0   ,0  ,0  ); //   0 nothing
  SetRound(rptr+2 ,5 ,"A rock to each of them."       ,0 ,0   ,0  ,8  ); //   1 catapult
  SetRound(rptr+3 ,10,"Can you handle a few more?"    ,0 ,0   ,0  ,8  ); //   2 castle
  SetRound(rptr+4 ,20,"Let's have some fun!"          ,3 ,0   ,0  ,8  ); //   4 mining
  SetRound(rptr+5 ,10,"Then the rain fell."           ,0 ,1000,0  ,8  ); //   8 got rocks
  SetRound(rptr+6 ,15,"Then a little more rain fell." ,10,3000,0  ,8  ); //  16 trade
  SetRound(rptr+7 ,10,"The invention of the catapult.",15,0   ,0  ,9  ); //  32 gold out
  SetRound(rptr+8 ,15,"Then it rained again."         ,7 ,2000,0  ,9  ); //  64 flintstone out
  SetRound(rptr+9 ,10,"A thunderstorm."               ,9 ,5000,75 ,8  ); // 128 monster
  SetRound(rptr+10,15,"The storm goes on."            ,16,6000,60 ,9  );
  SetRound(rptr+11,20,"Burn, baby, burn!"             ,10,5000,60 ,9  );
  SetRound(rptr+12,10,"A castle to regain power."     ,8 ,0   ,0  ,10 );
  SetRound(rptr+13,10,"Getting tougher..."            ,4 ,4000,80 ,10 );
  SetRound(rptr+14,15,"Increasing action."            ,19,5000,70 ,11 );
  SetRound(rptr+15,7 ,"The invention of mining."      ,25,0   ,0  ,4  );
  SetRound(rptr+16,10,"Mine under water."             ,35,5000,0  ,4  );
  SetRound(rptr+17,5 ,"Trade 5 rocks for a mercenary.",45,0   ,0  ,20 );
  SetRound(rptr+18,5 ,"A piece of gold worth 4 rocks!",55,1000,0  ,52 );
  SetRound(rptr+19,8 ,"Extreme weather conditions."   ,60,7000,100,52 );
  SetRound(rptr+20,10,"Now we're talking!"            ,70,8000,130,61 );
  SetRound(rptr+21,15,"Full scale conflict."          ,70,8000,150,55 );
  SetRound(rptr+22,7 ,"The discovery of flintstone."  ,50,0   ,0  ,68 );
  SetRound(rptr+23,10,"Bombardment."                  ,65,0   ,0  ,77 );
  SetRound(rptr+24,15,"Rainy day."                    ,70,5000,400,77 );
  SetRound(rptr+25,15,"Yahoo!"                        ,80,2000,400,127);
  SetRound(rptr+26,10,"Monster attack!"               ,80,0   ,0  ,140);
  SetRound(rptr+27,10,"Run for your life!"            ,80,3000,900,252);
  SetRound(rptr+28,15,"Here we go again!"             ,80,0   ,0  ,253);
  SetRound(rptr+29,10,"Final Fight"                   ,95,4000,900,255);
  *rnum=30;
  }

BYTE CustomSetting(ROUNDTYPE *rptr)
  {
  BYTE cato,gtro,caso,mino,trdo,gldo,flno,mono;
  int llev;
  cato=(rptr->spec & 1); caso=(rptr->spec & 2);
  mino=(rptr->spec & 4); gtro=(rptr->spec & 8);
  trdo=(rptr->spec & 16); gldo=(rptr->spec & 32);
  flno=(rptr->spec & 64); mono=(rptr->spec & 128);
  rptr->rainam/=1000;
  llev=10-rptr->lgtprob/100; if (rptr->lgtprob==0) llev=0;
  DrawWindow(50,25,270,175);
  DLSOutF("Custom Round Settings",160,30,WT1,0,1);
  ClearIcons();
  CreateIcon(0,110,155,80,"Play Round",0);
  CreateIcon(1,110,165,80,"End Game",0);
  CreateFlag(0,55,45,&cato,80,"Catapult");
  CreateFlag(1,55,55,&caso,80,"Castle");
  CreateFlag(2,55,65,&mino,80,"Mining");
  CreateFlag(3,55,75,&gtro,80,"Clonks have rocks");
  CreateFlag(4,55,85,&trdo,80,"Mercenary Trade");
  CreateFlag(5,55,95,&gldo,80,"Gold");
  CreateFlag(6,55,105,&flno,80,"Flintstones");
  CreateFlag(7,55,115,&mono,80,"Monster attack");
  CreateValB(0,165,45,1,20,1,&(rptr->mout),"Clonks out");
  CreateValB(1,165,65,0,100,1,&(rptr->rckpm),"Rocks available");
  CreateValB(2,165,85,0,10,1,&(rptr->rainam),"Amount of rain to fall");
  CreateValB(3,165,105,0,10,1,&llev,"Level of lightning");
  if (EIcIncom(0)!=0) return 0;
  rptr->spec=0;
  if (cato) rptr->spec+=1; if (caso) rptr->spec+=2;
  if (mino) rptr->spec+=4; if (gtro) rptr->spec+=8;
  if (trdo) rptr->spec+=16; if (gldo) rptr->spec+=32;
  if (flno) rptr->spec+=64; if (mono) rptr->spec+=128;
  rptr->rainam*=1000;
  rptr->lgtprob=(10-llev)*100; if (llev==0) rptr->lgtprob=0; if (llev==10) rptr->lgtprob=50;
  return 1;
  }

BYTE GameOptions(BYTE gmd)
  {
  int ecode;
  DrawWindow(60,50,260,150);
  DLSOutF("Game Options",160,53,5,0,1);
  ClearIcons();
  DLSOut(" F5: Increase Speed",70,70,5,0);
  DLSOut(" F6: Decrease Speed",70,80,5,0);
  CreateIcon(1,70,100,80,"Return to Game",0);
  CreateIcon(2,70,110,80,"End Round",0);
  CreateIcon(3,70,120,80,"Go to Round",0);
  CreateIcon(4,70,130,80,"End Game",0);
  CreateIcon(5,70,140,80,"Quit Game",0);
  ecode=IcIncom(1);
  if (ecode==-1) ecode=5;
  if (!((gmd==0) || (gmd==3)) && (ecode==2))
    { Message("This option is only available in two player or custom mode."); ecode=1; }
  if ((ecode==3) && (gmd!=0))
    { Message("This option is only available in two player mode."); ecode=1; }
  if ((ecode==4) && (gmd==2))
    { Message("This option is not available is tournament mode."); ecode=1; }
  return ecode;
  }

BYTE GotoRound(int *nround, int maxround)
  {
  char instr[5];
  int wnr;
  instr[0]=0;
  LineInput("Enter round number:",instr,3);
  if (instr[0])
    {
    if (DLSLen(instr)==2)
      wnr=(instr[0]-48)*10+(instr[1]-48);
    else
      wnr=(instr[0]-48);
    if (Inside(wnr,1,maxround))
      { *nround=wnr-1; return 1; }
    else
      { Message("Not a valid round number!"); return 0; }
    }
  return 0;
  }

void NextChlngr(int *lstch, int *chnr, int chmp)
  {
  *chnr=*lstch;
  do
    { (*chnr)++; if (*chnr>=pnum) *chnr=0; }
  while (*chnr==chmp);
  *lstch=*chnr;
  }

BYTE NewTRound(int lstplr, int *np1, int *np2)
  {
  int cnt,pins=0;
  for (cnt=0; cnt<pnum; cnt++)
    if (pin[cnt]) pins++;
  if (pins<2) return 0;
  *np1=lstplr;
  do
    { (*np1)++; if (*np1>=pnum) *np1=0; }
  while (!pin[*np1]);
  *np2=*np1;
  do
    { (*np2)++; if (*np2>=pnum) *np2=0; }
  while (!pin[*np2]);
  return 1;
  }

void Title(void)
  {
  DACARRAY BlackPal;
  BYTE cscr=0;
  int cnt,smlr;
  float zm2;
  for (cnt=0; cnt<768; cnt++) BlackPal[cnt/3].RGB[cnt%3]=0;
  SetDAC(0,256,&BlackPal); DLPPage(1);
  FadeDAC(BlackPal,cpal[4],10); FadeDAC(cpal[4],BlackPal,10);
  DLClPage(1);
  SetDAC(0,256,cpal[0]);
  for (cnt=0; (cnt<200) && !kbhit(); cnt++)
    { DLCPageY(3,199-cnt,1,0,cnt+1); WaitRetrace(); } // Port: pace the scroll-in
  for (cnt=0; (cnt<101) && !kbhit(); cnt++)
    {
    if (cscr) cscr=0; else cscr=1;
    DLCPage(3,cscr); DLLPage(cscr);
    if (cnt>61)
      DLSOutSF("\360\217\217\274\320\343\343\327\324\342\217\261\324\335\323\324\341\226\342\360",160,(cnt-61)*2-15,15,5,1);
    DLXRCopy(2,2,20,cscr,160,199-cnt,80,20,(cnt*cnt)/4000.0,cnt*3.6,1);
    DLPPage(cscr);
    }
  for (cnt=0; (cnt<100) && !kbhit(); cnt++)
    delay(10);
  for (cnt=0; (cnt<11) && !kbhit(); cnt++)
    {
    if (cscr) cscr=0; else cscr=1;
    DLCPage(3,cscr);
    zm2=2.55+pow(cnt,3)/1000.0;
    smlr=BoundBy((40*zm2-160)/zm2,0,40);
    DLXCopy(2,2+smlr,20,cscr,160-(40-smlr)*zm2,100-10*zm2+6*cnt,80-smlr*2,20,zm2,zm2,1);
    DLLPage(cscr);
    DLSOutSF("\360\217\217\274\320\343\343\327\324\342\217\261\324\335\323\324\341\226\342\360",160-8*cnt,65+5*cnt,15,5,1);
    DLSOutS("\360\227\262\230\217\260\337\341\330\333\217\240\250\250\243\217\321\350\217\263\350\335\320\273\336\326\330\322\236\241\250\247\220\360",320-17*cnt,115,15,5);
    DLPPage(cscr);
    }
  if (!kbhit()) DoSound(Snd[1]);
  DLCPage(cscr,3);
  for (cnt=0; (cnt<500) && !kbhit(); cnt+=2)
    {
    if (cscr) cscr=0; else cscr=1;
    DLCPage(3,cscr); DLLPage(cscr);
    DLSOutSF("\360\266\320\334\324\217\323\324\342\330\326\335\233\217\322\336\323\324\233\217\326\341\320\337\327\330\322\342\233\217\342\336\344\335\323\360",160+250-BoundBy(cnt,0,250),25,15,5,1);
    DLSOutSF("\360\263\350\335\320\273\336\326\330\322\236\241\250\247\220\360",160-250+BoundBy(cnt,0,250),40,15,5,1);
    DLSOutSF("\360\266\320\334\324\217\343\324\342\343\330\335\326\360",160+250-BoundBy(cnt-250,0,250),65,15,5,1);
    DLSOutSF("\360\262\341\324\320\343\330\345\324\217\302\336\325\343\346\336\341\332\342\233\217\302\324\334\330\233\217\271\320\335\233\217\273\320\341\342\360",160-250+BoundBy(cnt-250,0,250),80,15,5,1);
    DLPPage(cscr);
    }
  for (cnt=0; (cnt<1000) && !kbhit(); cnt++)
    delay(10);
  while (CTStatus) delay(1); // Port: was a busy wait
  while (kbhit()) getch();
  DLLPage(cscr); DLPPage(cscr);
  }

void Credits(void)
  {
  DrawWindow(59,25,263,175);
  DLSOut("\360\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\306\324\333\322\336\334\324\217\343\336\217\262\273\276\275\272\220\360",64,30,WT1,0);
  DLSOut("\360\303\327\330\342\217\337\341\336\326\341\320\334\217\330\342\217\217\342\327\320\341\324\346\320\341\324\235\217\270\343\217\334\320\350\217\321\324\217\323\330\342\343\341\330\321\344\343\324\323\360",64,40,WT1,0);
  DLSOut("\360\325\341\324\324\333\350\217\320\342\217\333\336\335\326\217\217\320\342\217\330\343\217\217\341\324\334\320\330\335\342\217\344\335\322\327\320\335\326\324\323\235\217\217\270\325\217\350\336\344\360",64,46,WT1,0);
  DLSOut("\360\332\324\324\337\217\320\335\323\217\337\333\320\350\217\343\327\324\217\326\320\334\324\217\217\320\335\323\217\321\324\333\330\324\345\324\217\330\335\217\343\327\324\217\342\350\342\343\324\334\360",64,52,WT1,0);
  DLSOut("\360\336\325\217\342\327\320\341\324\346\320\341\324\217\227\350\336\344\226\341\324\217\217\337\341\336\325\330\343\330\335\326\217\325\341\336\334\217\330\343\230\217\350\336\344\217\335\324\324\323\360",64,58,WT1,0);
  DLSOut("\360\343\336\217\341\324\326\330\342\343\324\341\217\217\321\350\217\217\342\324\335\323\330\335\326\217\217\334\324\217\320\217\333\324\343\343\324\341\217\217\322\336\335\343\320\330\335\330\335\326\360",64,64,WT1,0);
  DLSOut("\360\350\336\344\341\217\335\320\334\324\217\320\335\323\217\320\323\323\341\324\342\342\217\320\335\323\217\343\327\324\217\320\337\337\341\336\337\341\330\320\343\324\217\337\320\350\334\324\335\343\360",64,70,WT1,0);
  DLSOut("\360\336\325\217\263\274\217\241\237\217\336\341\217\343\327\324\217\324\340\344\330\345\320\333\324\335\343\217\330\335\217\350\336\344\341\217\322\344\341\341\324\335\322\350\235\217\276\335\322\324\360",64,76,WT1,0);
  DLSOut("\360\341\324\326\330\342\343\324\341\324\323\217\217\350\336\344\217\217\346\330\333\333\217\341\324\322\324\330\345\324\217\217\343\327\324\217\337\320\342\342\346\336\341\323\217\217\343\327\320\343\360",64,82,WT1,0);
  DLSOut("\360\324\335\320\321\333\324\342\217\350\336\344\217\343\336\217\324\335\343\324\341\217\320\333\333\217\343\327\324\217\326\320\334\324\217\334\336\323\324\342\217\343\327\324\341\324\217\320\341\324\360",64,88,WT1,0);
  DLSOut("\360\330\335\217\262\273\276\275\272\235\217\306\330\343\327\336\344\343\217\343\327\324\217\217\337\320\342\342\346\336\341\323\217\336\335\333\350\217\343\327\324\217\241\217\337\333\320\350\324\341\360",64,94,WT1,0);
  DLSOut("\360\334\336\323\324\217\346\330\333\333\217\321\324\217\320\345\320\330\333\320\321\333\324\235\217\274\320\330\333\217\341\324\326\330\342\343\341\320\343\330\336\335\342\217\343\336\251\360",64,100,WT1,0);
  DLSOut("\360\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\274\235\261\324\335\323\324\341\360",64,112,WT1,0);
  DLSOut("\360\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\260\334\217\261\320\341\332\327\336\325\217\241\237\360",64,118,WT1,0);
  DLSOut("\360\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\241\247\241\237\250\217\261\341\324\334\324\335\360",64,124,WT1,0);
  DLSOut("\360\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\217\266\324\341\334\320\335\350\360",64,130,WT1,0);
  DLSOut("\360\265\336\341\217\323\324\343\320\330\333\342\217\336\335\217\327\336\346\217\343\336\217\337\333\320\350\217\343\327\324\217\326\320\334\324\217\320\335\323\217\327\336\346\217\343\336\360" ,64,150,WT1,0);
  DLSOut("\360\341\324\326\330\342\343\324\341\217\342\324\324\217\343\327\324\217\341\324\320\323\334\324\217\325\330\333\324\217\262\273\276\275\272\235\263\276\262\220\360",64,156,WT1,0);
  ClearIcons();
  CreateIcon(0,140,165,40,"OK",0);
  IcIncom(-1);
  }

BYTE RegisterCheck(void)
  {
  static BYTE checkstr[14]={189,166,174,182,183,173,195,185,173,176,186,190,190,188};
  char instr[30];
  BYTE cor=1;
  int cnt;
  if (Registered()) return 1;
  instr[0]=0;
  LineInput("Enter registration password:",instr,30);
  for (cnt=0; (cnt<14) && (cor); cnt++)
    {
    if (!instr[cnt]) cor=0;
    else if ((instr[cnt]!=(checkstr[cnt]-100-cnt)) && (instr[cnt]!=(checkstr[cnt]+32-100-cnt))) cor=0;
    }
  if (cor) { Message("Thank you for registering!"); conf.regd=4199887021; SaveCFG=1; }
  else FormAlert("Come on, buddy! This game|is worth registering!","I will",-1);
  return cor;
  }

BYTE PlayGame(BYTE gmd)
  {
  COMMAND pgci;
  int p1=0,p2=1,round=0,rndnum,lstwnr=p2,lstch=p1;
  int menout,cht1,cht2,cat1,cat2,catl1,catl2,mo1,mo2,cst1,cst2,car1,car2,carl1,carl2;
  char ostr[100],incom,exincom;
  BYTE fphse=0,cscr=0,gover,gstat,rndspc,night;
  ROUNDTYPE rnddef[MaxRound];
  int gspeed=7,rtfall,treesout,lprob;
  int srtfall,slprob;
  DWRD startsec,runsec1,runsec2;
  //clock_t spdc1,spdc2; float extm; int extmp;
  SetUpRounds(rnddef,&rndnum);
  if (gmd==3) SetRound(&rnddef[0],10,"Custom round",50,0,0,8);
  do
    {
    DLLPage(cscr); DLPPage(cscr);
    switch(gmd)
      {
      case 0:
	round++;
	break;
      case 1:
	round=random(rndnum)+1;
	break;
      case 2:
	round=random(rndnum)+1;
	break;
      case 3:
	round=1;
	if (!CustomSetting(&rnddef[0])) return 0;
	break;
      }
    menout=rnddef[round-1].mout;
    rtfall=rnddef[round-1].rainam;
    lprob=rnddef[round-1].lgtprob;
    rndspc=rnddef[round-1].spec;
    night=(random(10)==0);
    mo1=mo2=menout;
    treesout=random(MaxTree/3);
    if (random(4)==0) treesout=random(MaxTree);
    if (random(5)==0) treesout=0;
    if (lprob) treesout=random(MaxTree-4)+4;
    cat1=cat2=car1=car2=-1; catl1=catl2=carl1=carl2=0;
    Lgtn.act=-1; Expln.act=-1; Comet.act=-1;
    if (rndspc & 1)  cat1=cat2=0;
    if (rndspc & 16) car1=car2=0;
    gover=0;
    DrawWindow(100,90,220,109); DLSOut("Creating Background",125,97,5,0);
    CreateBack(3,&cht1,&cht2,pname[p1],pname[p2],round,menout,score[p1],score[p2],rnddef[round-1].descr,gspeed,rndspc,rtfall,night);
    SetUpMen(menout,Men1,1  ,12 ,cht1-9,0,(rndspc & 8));
    SetUpMen(menout,Men2,303,311,cht2-9,1,(rndspc & 8));
    cst1=cst2=0;
    SetUpRocks(rnddef[round-1].rckpm,rndspc);
    SetUpRain();
    SetUpTrees(treesout);
    SetUpMonster(rndspc & 128);
    SetDAC(0,256,cpal[night*2]);
    DrawScr(cscr,cht1,cht2,cat1,cat2,car1,car2,fphse,rndspc);
    DLLPage(cscr); DLPPage(cscr);
    switch(gmd)
      {
      case 0: sprintf(ostr,"Get ready for round %d",round); break;
      case 1: sprintf(ostr,"%s challenges %s",pname[(lstwnr==p1) ? p2 : p1],pname[lstwnr]); break;
      case 2: sprintf(ostr,"%s versus %s",pname[p1],pname[p2]); break;
      case 3: sprintf(ostr,"Get ready for custom round"); break;
      }
    Message(ostr);
    gstat=1;
    startsec=3600*RTCTime(0x04)+60*RTCTime(0x02)+RTCTime(0x00);
    runsec1=0;
    STP=12;
    //extmp=0; extm=0;
    while (gstat==1)
      {
      runsec2=3600*RTCTime(0x04)+60*RTCTime(0x02)+RTCTime(0x00)-startsec;
      startsec+=(runsec2-runsec1);
      do
	{
	//spdc1=clock();
	if (cscr==0) cscr=1; else cscr=0;
	DrawScr(cscr,cht1,cht2,cat1,cat2,car1,car2,fphse,rndspc);
	MoveMen(&mo1,&mo2,&cst1,&cst2,rndspc,cht1,cht2);
	MoveRocks(&car1,&car2,&carl1,&carl2,cht1,cht2);
	MoveRain();
	MoveTrees();
	MoveComet(night,(rndspc & 4));
	CheckFight();
	CheckRocks(Men1); CheckRocks(Men2);
	if (Expln.act>=0) Expln.act--;
	if (Mons.act>=0)  { MoveMonster(); CheckMonster(Men1); CheckMonster(Men2); }
	if (lprob)        MoveLight(lprob,night);
	if (rndspc & 1)  { CheckCat(&cat1,&catl1,Men1,0,cht1); CheckCat(&cat2,&catl2,Men2,1,cht2); }
	if (rndspc & 16) { CheckCar(&car1,&carl1,Men1,cht1,0); CheckCar(&car2,&carl2,Men2,cht2,1); }
	if (treesout)    { CheckTrees(Trees,Men1); CheckTrees(Trees,Men2); }
	if (rtfall>0)    { NewRain(); rtfall--; }
	++fphse%=8;
	if (Men1[0].act==11) gover=1;
	if (Men2[0].act==11) gover=2;
	runsec2=3600*RTCTime(0x04)+60*RTCTime(0x02)+RTCTime(0x00)-startsec;
	if (runsec2!=runsec1) PrintTime(runsec2);
	runsec1=runsec2;
	DLLPage(cscr); DLPPage(cscr);
	if (Inside(STP,0,MaxSound-1))
	  {
	  srtfall=rtfall; slprob=lprob; // !!!
	  DoSound(Snd[STP]); STP=-1;
	  rtfall=srtfall; lprob=slprob; // !!!
	  }
	if (gspeed!=10) delay(200/gspeed);
	incom=exincom=0;
	if (kbhit()) { incom=getch(); if (!incom) exincom=getch(); }
	GameControl(incom,exincom,&gspeed,rndspc);//,cscr);
	/*spdc2=clock();
	extm+=(spdc2-spdc1)/CLK_TCK; extmp++;
	if (extmp>=50)
	  {
	  sprintf(ostr,"%f",extm/50); DLLPage(3); DLSOut(ostr,0,193,15,1);
	  extm=0; extmp=0;
	  }*/
	}
      while (!(incom==27) && !gover);
      // Port: no longer waits for the sound to end (stalled the Esc menu)
      while (kbhit()) getch();
      runsec1=3600*RTCTime(0x04)+60*RTCTime(0x02)+RTCTime(0x00)-startsec;
      SetDAC(0,256,cpal[night*2]); DLLPage(cscr); DLPPage(cscr);
      if (incom==27) gstat=GameOptions(gmd);
      if (gover) gstat=2;
      if (gstat==3) { if (GotoRound(&round,rndnum)) gstat=2; else gstat=1; }
      }
    if (gover)
      { sprintf(ostr,"%s, your captain has been killed!",(gover-1) ? pname[p2] : pname[p1]); Message(ostr); }
    if (gover==1) { score[p2]++; lstwnr=p2; if (gmd==1) NextChlngr(&lstch,&p1,p2); if (gmd==2) { pin[p1]=0; if (!NewTRound(p2,&p1,&p2)) return 0; } }
    if (gover==2) { score[p1]++; lstwnr=p1; if (gmd==1) NextChlngr(&lstch,&p2,p1); if (gmd==2) { pin[p2]=0; if (!NewTRound(p2,&p1,&p2)) return 0; } }
    if ((gmd==0) && (round==rndnum) && (gstat!=5)) gstat=0;
    }
  while (gstat==2);
  if (gstat==5) return 1;
  return 0;
  }

void MainPrg(void)
  {
  BYTE gmd=0;
  int cnt,cnt2,winner,hiscore;
  char ostr[200],ostr2[200];
  BYTE gcnld;
  if (!Registered()) Credits();
  do
    {
    cnt=FormMenu("Please choose game mode:","Two Player Game|Challenge|Tournament|Custom|Quit Clonk",0);
    if ((cnt==-1) || (cnt==4)) return;
    else gmd=cnt;
    switch(gmd)
      {
      case 0:
	pnum=2;
	break;
      case 1:
	if (!Registered()) Message("In challenge mode three to eight|players fight for the championship.|Unfortunately, you need to register first...");
	if (!RegisterCheck()) return;
	pnum=FormMenu("Number of players:","Three|Four|Five|Six|Seven|Eight",0);
	if (pnum==-1) pnum=0; pnum+=3;
	break;
      case 2:
	if (!Registered()) Message("Four to eight players can take|part in tournament mode.|Unfortunately this is available in|registered versions only...");
	if (!RegisterCheck()) return;
	pnum=FormMenu("Number of players:","Four|Five|Six|Seven|Eight",0);
	if (pnum==-1) pnum=0; pnum+=4;
	break;
      case 3:
	if (!Registered()) Message("In custom mode you can design|your own rounds!|Just register and you will|receive the password!");
	if (!RegisterCheck()) return;
	pnum=2;
	break;
      }
    for (cnt=0; cnt<MaxPlyr; cnt++)
      { pname[cnt][0]=0; score[cnt]=0; pin[cnt]=1; }
    for (cnt=0; cnt<pnum; cnt++)
      while (!pname[cnt][0])
	{
	sprintf(ostr,"Player %d, please enter your name:",cnt+1);
	LineInput(ostr,pname[cnt],15);
	}
    gcnld=PlayGame(gmd);
    if (!gcnld)
      {
      switch(gmd)
	{
	case 0:
	case 3:
	  if (score[0]>score[1]) sprintf(ostr,"%s wins the game!|",pname[0]);
	  if (score[1]>score[0]) sprintf(ostr,"%s wins the game!|",pname[1]);
	  if (score[0]==score[1]) sprintf(ostr,"No winner in this game.|");
	  break;
	case 1:
	  winner=0;
	  for (cnt=1; cnt<pnum; cnt++)
	    if (score[cnt]>score[winner])
	      winner=cnt;
	  for (cnt=0; (cnt<pnum) && (winner!=-1); cnt++)
	    if ((winner!=cnt) && (score[winner]==score[cnt]))
	      winner=-1;
	  if (winner==-1) sprintf(ostr,"Nobody wins the challenge.|");
	  else sprintf(ostr,"%s wins the challenge!|",pname[winner]);
	  break;
	case 2:
	  winner=0;
	  for (cnt=1; cnt<pnum; cnt++)
	    if (score[cnt]>score[winner])
	      winner=cnt;
	  sprintf(ostr,"%s wins the tournament!|",pname[winner]);
	break;
	}
      hiscore=score[0];
      for (cnt=1; cnt<pnum; cnt++)
	if (score[cnt]>hiscore) hiscore=score[cnt];
      for (cnt=hiscore; cnt>=0; cnt--)
	for (cnt2=0; cnt2<pnum; cnt2++)
	  if (score[cnt2]==cnt)
	    {
	    sprintf(ostr2,"%s|%-15s%3d",ostr,pname[cnt2],score[cnt2]);
	    sprintf(ostr,"%s",ostr2);
	    }
      Message(ostr);
      if (!Registered()) Message("Please register!|Removing these annoying messages|should be worth 20 DM!");
      }
    }
  while (!gcnld);
  }

void SaveOnQuit(void) // Port: the window can be closed at any time
  {
  if (SaveCFG) SaveConfig();
  }

#include <SDL_main.h> // Port: on Windows, SDL2main starts the program at main

int main(int argc, char **argv) // Port: was void main(void)
  {
  BYTE bexit=0;
  for (int cnt=1; cnt<argc; cnt++) // Port: command line
    if (DLSEqual(argv[cnt],"--shareware") && !argv[cnt][11]) Shareware=1;
    else if (DLSEqual(argv[cnt],"-psn")) ; // macOS Finder process serial number
    else { printf("Usage: clonk [--shareware]\n  --shareware  play the original shareware version\n"); return 1; }
  printf("DynaLogic CLONK Version 1.0 by M.Bender\n");
  InitMouse();
  if (!IsVGA())
    printf("VGA card not installed.\n");
  else
    {
    InitVGA();
    DLSetQuitHook(SaveOnQuit);
    DefFont(); DefCBA(1);
    randomize();
    if (!LoadConfig()) DefConfig();
    if (!bexit && conf.sfxa)
      if (!InitSound(ctvpath,conf.sirq,conf.sprt))
	EmMessage("Error initializing audio|No sound will be available");
    if (!bexit) switch (LoadDLG("CLONK.DLG",1,3))
      {
      case 1: EmMessage("Out of memory");                    bexit=1; break;
      case 2: EmMessage("File not found: CLONK.DLG");        bexit=1; break;
      case 3: EmMessage("File error");                       bexit=1; break;
      case 4: EmMessage("Incorrect file format: CLONK.DLG"); bexit=1; break;
      case 5: EmMessage("Internal error");                   bexit=1; break;
      }
    if (!LoadPalette("CLONK.PAL",cpal,5)) { EmMessage("File error: CLONK.PAL"); bexit=1; }
    if (bexit) EmMessage("Program terminated");
    else
      {
      SpriteGeneration();
      if (SDON) SoundGeneration();
      Title();
      MainPrg();
      if (SDON) SoundDegeneration();
      SpriteDegeneration();
      }
    if (SDON) CloseCTDriver();
    CloseVGA();
    if (SaveCFG) if (!SaveConfig()) printf("Error: Cannot create CLONK.CFG\n");
    printf("Thanks for playing CLONK!\n");
    }
  return 0;
  }
