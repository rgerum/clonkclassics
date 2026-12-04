/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 2.0 Debakel Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

#include <dos.h>
#include <conio.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#include <stdvga.h>
#include <svi.h>
#include <sprite.h>
#include <sound.h>

#include "debakel.h"

//----------------------------- Code Message ---------------------------------

const char *codemsg="To all suckers who are in here looking for the password: Registration fee is only DM 20,- So don't be stupid and register!";

//-------------------------- Type Definitions ----------------------------------

typedef struct { int x, y, tx, act, phase, strn, fdur, fwin, rck; BYTE onf; } MANTYPE;
typedef struct { int x, y, act, phase, fdur, fwin, type; } ROCKTYPE;
typedef struct { int x, y, act; } RAINTYPE;
typedef struct { int act, lx[40], ly[40]; } LIGHTYPE;
typedef struct { int x, y, act, type, bdur; } TREETYPE;
typedef struct { int act, x, y; } EXPLTYPE;
typedef struct { int act, x, y, xs; } COMETYPE;

//------------------------------ Constants ------------------------------------

const int MaxRound=6;

const int MaxMan=MaxClonk+1;
const int MaxRck=150;
const int MaxRain=200;
const int MaxTree=20;
const int MaxARain=3000;

const int MaxSound=13;

//------------------------- Extern Game Variables ----------------------------

extern int GameLevel;
extern char *RankName[MaxRank+1];

typedef struct { BYTE id[3]; char kcom[20]; BYTE sfxa; WORD sirq,sprt; } CNFGTYPE;
extern CNFGTYPE conf;

//--------------------------- Global Variables -------------------------------

DACARRAY cpal[4];

BSPRITE TwoCorner;
BSPRITE TreeSpr[6];
BSPRITE CatSpr[2][6];
BSPRITE CarSpr;
BSPRITE EggSpr[4];
ASPRITE ManSpr[96];
ASPRITE FireSpr[4];
ASPRITE RckSpr[20];
ASPRITE MonSpr[7];

MANTYPE  Men1[MaxMan],Men2[MaxMan];
TREETYPE Trees[MaxTree];
ROCKTYPE Rocks[MaxRck];
EXPLTYPE Expln;
RAINTYPE Rain[MaxRain],*ARain;
COMETYPE Comet;
LIGHTYPE Lgtn;
MANTYPE  Mons[5];

VOCTYPE Snd[MaxSound];
BYTE SndOK[MaxSound];
int STP=-1;

//-------------------------- Program Functions -------------------------------

//-------------------------------- Sound -------------------------------------

void BatSeqSoundGen(void)
  {
  static int sndlen[MaxSound]={3077,6805,4765,8585,7480,3000,3000,3617,3597,8839,3226,6745,28408};
  int cnt,fhnd;
  char fname[50];
  BYTE error=0;
  for (cnt=0; cnt<MaxSound; cnt++) SndOK[cnt]=0;
  if (!DOSOpen("CLONK2.SND",&fhnd)) { EmMessage("File not found: CLONK2.SND"); return; }
  for (cnt=0; cnt<MaxSound; cnt++)
    {
    Snd[cnt].size=sndlen[cnt];
    if (!(Snd[cnt].start=malloc(Snd[cnt].size))) error=1;
    else
      {
      if (!DOSRead(fhnd,Snd[cnt].start,Snd[cnt].size)) error=1;
      else SndOK[cnt]=1;
      }
    }
  DOSClose(fhnd);
  if (error) error++;//EmMessage("Fehler: Nicht alle Soundeffekte|werden verfÅgbar sein");
  }

void BatSeqSoundDeGen(void)
  {
  int cnt;
  for (cnt=0; cnt<MaxSound; cnt++)
    DestroyVOC(&Snd[cnt]);
  }

//------------------------------ Sprites -------------------------------------

void BatSeqSpriteGen(void)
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
    CreateASprite(&RckSpr[cnt1+12],2,96,160+4*cnt1,4,4);
    CreateASprite(&RckSpr[cnt1+16],2,96,144+4*cnt1,4,4);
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
  CreateBSprite(&TwoCorner,2,80,180,24,5);
  }

void BatSeqSpriteDeGen(void)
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
  for (cnt1=0; cnt1<20; cnt1++)
    DestroyASprite(&RckSpr[cnt1]);
  for (cnt1=0; cnt1<7; cnt1++)
    DestroyASprite(&MonSpr[cnt1]);
  DestroyBSprite(&CarSpr);
  DestroyBSprite(&TwoCorner);
  }

//---------------------- Background Graphics ---------------------------------

void DrawGroundBack(BYTE tpge, int &sh1, int &sh2)
  {
  int cnt,cnt2,tend; // improve sh-ing !!!
  float chgt,nhgt;
  BYTE ddir;
  sh1=159-sh1; sh2=159-sh2;
  DLLPage(tpge);
  chgt=sh1; tend=random(30);
  DLLineF(0,chgt+20,19,chgt+20,128);
  for (cnt=0; cnt<279; cnt++)
    {
    tend+=random(10)-4;
    if (chgt<50) tend+=2; if (chgt>139) tend-=2;
    if (cnt>140) tend+=Sign(sh2-chgt); if (cnt>230) tend+=Sign(sh2-chgt);
    tend=BoundBy(tend,0,29);
    nhgt=chgt+(tend/10.0)-1.9;
    nhgt=BoundBy(nhgt,30,159);
    DLLineF(20+cnt,chgt+20,21+cnt,nhgt+20,128);
    chgt=nhgt;
    }
  DLLineF(300,chgt+20,319,chgt+20,128);
  sh2=chgt;
  for (cnt=0; cnt<320; cnt++)
    for (cnt2=179; (DLGPixA(cnt,cnt2)!=128) && (cnt2>0); cnt2--)
      DLSPixA(cnt,cnt2,random(4)+129);
  }

void TitleBars(BYTE tpge, BSSTATUS bsa)
  {
  char ostr[50];
  DLLPage(tpge);
  DLSOutSF(bsa.pn1,1,1,179+4*bsa.plrn1,0,0);
  DLSOutSF(bsa.pn2,318,1,179+4*bsa.plrn2,0,2);
  sprintf(ostr,"%s %s",RankName[bsa.crank1],bsa.cn1);
  DLSOutSF(ostr,1,7,15,0,0);
  sprintf(ostr,"%s %s",RankName[bsa.crank2],bsa.cn2);
  DLSOutSF(ostr,318,7,15,0,2);
  DLBoxF(1,14,100,18,0); if (bsa.cstr1>0) DLBoxF(2,15,1+Min(bsa.cstr1,99)-1,17,CRD);
  if (!bsa.monsf) { DLBoxF(219,14,318,18,0); if (bsa.cstr2>0) DLBoxF(220,15,219+Min(bsa.cstr2,99)-1,17,CRD); }
  DLBoxF(1,181,11,187,0); DLSOutSF("Clonks",14,182,15,0,0);
  DLBoxF(308,181,318,187,0); DLSOutSF(bsa.monsf ? "Monster" : "Clonks",304,182,15,0,2);
  sprintf(ostr,"%02d",bsa.clonks1); DLSOut(ostr,3,182,15,0);
  sprintf(ostr,"%02d",bsa.monsf ? bsa.monster : bsa.clonks2); DLSOut(ostr,310,182,15,0);
  if (bsa.retr1==2) DLSOutSF("RÅckzug!",40,182,CRD,0,0);
  if (!bsa.monsf) if (bsa.retr2==2) DLSOutSF("RÅckzug!",279,182,CRD,0,2);
  if (bsa.ctn1) DLSOutSF(bsa.ctn1,2,189,179+4*bsa.fc1,0,0);
  if (bsa.ctn2) DLSOutSF(bsa.ctn2,317,189,179+4*bsa.fc2,0,2);
  DLFrameF(139,181,180,187,0); DLFrameF(140,181,180,187,0);
  }

void CreateBack(BYTE tpge, BSSTATUS &bsa)
  {
  TitleBars(tpge,bsa);
  DrawGroundBack(tpge,bsa.sh1,bsa.sh2);
  if (bsa.cst1) TBMove(2,20*(bsa.cst1-1),0,tpge,0,bsa.sh1,20,20);
  if (bsa.cst2) TBMove(2,20*(bsa.cst2-1),0,tpge,300,bsa.sh2,20,20);
  }

void TimeSpeed(DWRD rsec, BYTE spd)
  {
  char ostr[20];
  sprintf(ostr,"%02lu:%02lu (%02d)",BoundBy(rsec/60,0,59),BoundBy(rsec%60,0,59),spd);
  DLLPage(3); DLSOutF(ostr,161,182,15,1,1);
  }

//-------------------------- AGC Passwords -----------------------------------

BYTE *c2agcpass="MONSTER";
BYTE *c2bagcpass="WEATHER";

//-------------------------- Game Graphics -----------------------------------

inline void DrawMan(BYTE tpage, MANTYPE *mptr, BYTE plyr)
  {
  if (mptr->onf) ASprite(&FireSpr[random(4)],tpage,mptr->x+random(2),mptr->y-2+20);
  ASprite(&ManSpr[mptr->act*8+plyr*4+mptr->phase/2],tpage,mptr->x,mptr->y+20);
  }

inline void DrawRock(BYTE tpge, ROCKTYPE *rptr)
  {
  if (rptr->y>-10)
    ASprite(&RckSpr[rptr->phase+4*BoundBy(rptr->type,0,4)],tpge,rptr->x,rptr->y+20);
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
    RWCopy(2,2,150,tpge,(cstat-13)*(plyr ? -1 : 1)+308*plyr,cht+11,12,10,1);
  if (cstat==15)
    BSprite(&CarSpr,tpge,304*plyr,cht+11);
  if (Inside(cstat,16,33))
    RWCopy(2,2,150,tpge,(cstat-18)*(plyr ? 1 : -1)+308*plyr,cht+11,12,10,1);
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

inline void DrawMonster(int cm, BYTE tpge)
  {
  int dact,foot;
  if (Inside(Mons[cm].act,0,10))
    if (Mons[cm].rck<0)
      BSprite(&EggSpr[(Mons[cm].rck+8)/2],tpge,Mons[cm].x+2,Mons[cm].y+20);
    else
      {
      dact=Mons[cm].act; if (dact>6) dact++; if (dact==6) if (Mons[cm].tx<Mons[cm].x) dact=7; ++dact%=2;
      foot=Mons[cm].phase/2; if (foot==3) foot=1; foot--; if (dact) foot*=-1;
      ASprite(&MonSpr[1+3*dact],tpge,Mons[cm].x+8-8*dact-6,Mons[cm].y+5+20-3);
      ASprite(&MonSpr[3*dact],tpge,Mons[cm].x+8*dact-6,Mons[cm].y+Mons[cm].phase/4+20-3);
      if (Mons[cm].act==6) ASprite(&MonSpr[2+3*dact],tpge,Mons[cm].x,Mons[cm].y+4+20);
      else ASprite(&MonSpr[2+3*dact],tpge,Mons[cm].x+foot,Mons[cm].y+10-Mons[cm].phase/4+20-3);
      }
  if (Mons[cm].act==11)
    ASprite(&MonSpr[6],tpge,Mons[cm].x,Mons[cm].y+4+20);
  }

void DrawScr(BYTE tpge,BSSTATUS bsa,int ct1,int ct2,int cr1,int cr2,BYTE fphase)
  {
  register int cnt;
  DLCPage(3,tpge);
  DLLPage(tpge);
  for (cnt=0; cnt<MaxRain; cnt++)
    if (Rain[cnt].act>=0)
      if (Inside(DLGPixA(Rain[cnt].x,Rain[cnt].y+20),144,148)) DLSPixA(Rain[cnt].x,Rain[cnt].y+20,134);
      else DLSPixA(Rain[cnt].x,Rain[cnt].y+20,133);
  if (ARain)
    for (cnt=0; cnt<MaxARain; cnt++)
      if (ARain[cnt].act>=0)
	if ((Inside(DLGPixA(ARain[cnt].x,ARain[cnt].y+20),144,148)) || (DLGPixA(ARain[cnt].x,ARain[cnt].y+20)==134)) DLSPixA(ARain[cnt].x,ARain[cnt].y+20,134);
	else DLSPixF(ARain[cnt].x,ARain[cnt].y+20,133);
  if ((bsa.cst1>1) && (bsa.fc1>=0)) TBMove(2,84-8*(fphase/2),10*bsa.fc1,tpge,12,bsa.sh1,8,10);
  if ((bsa.cst2>1) && (bsa.fc2>=0)) TBMove(2,84-8*(((fphase/2)+2)%4),10*bsa.fc2,tpge,312,bsa.sh2,8,10);
  for (cnt=0; cnt<MaxTree; cnt++)
    if (Trees[cnt].act>=0) DrawTree(tpge,&Trees[cnt]);
  DrawExplosion(tpge);
  DrawComet(tpge);
  for (cnt=0; cnt<MaxMan; cnt++) if (Inside(Men1[cnt].act,0,11)) DrawMan(tpge,&Men1[cnt],0);
  for (cnt=0; cnt<MaxMan; cnt++) if (Inside(Men2[cnt].act,0,11)) DrawMan(tpge,&Men2[cnt],1);
  for (cnt=0; cnt<MaxRck; cnt++) if (Rocks[cnt].act>=0) DrawRock(tpge,&Rocks[cnt]);
  for (cnt=0; cnt<5; cnt++) if (Mons[cnt].act>=0) DrawMonster(cnt,tpge);
  if (ct1>=0) DrawCat(0,ct1,0,bsa.sh1+5,tpge);
  if (ct2>=0) DrawCat(1,ct2,304,bsa.sh2+5,tpge);
  if (cr1>=0) DrawCar(0,cr1,bsa.sh1,tpge);
  if (cr2>=0) DrawCar(1,cr2,bsa.sh2,tpge);
  DrawLightning(tpge);
  DLCPageY(3,0,tpge,0,20);
  BSprite(&TwoCorner,tpge,184,20);
  }

//------------------------- Game Object Control ------------------------------

void ARainOut(int rox, int roy)
  {
  int cnt;
  if (!ARain)
    {
    if (!(ARain=new RAINTYPE [MaxARain])) return;
    for (cnt=0; cnt<MaxARain; cnt++) ARain[cnt].act=-1;
    }
  for (cnt=0; cnt<MaxARain; cnt++)
    if (ARain[cnt].act==-1)
      {
      ARain[cnt].act=0;
      ARain[cnt].x=rox;
      ARain[cnt].y=roy;
      break;
      }
  }

void ReleaseRain(int rrx, int rry)
  {
  if (Inside(DLGPixA(rrx,rry+20),133,134))
    {
    if (DLGPixA(rrx,rry+20)==133) DLSPixA(rrx,rry+20,192+random(3)+12);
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
	ReleaseRain(cnt2,dcy+dpy-1);
	ReleaseRain(cnt2-1,dcy+dpy);
	ReleaseRain(cnt2+1,dcy+dpy);
	}
    }
  return 1;
  }

void MoveMan(MANTYPE *mptr, BYTE rca1, BYTE rca2, int rch1, int rch2)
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
      if (rca1 && Inside(mptr->x,0,19) && Inside(mptr->y+20,rch1,rch1+16)) if ((mptr->strn<100) && !random(20)) mptr->strn++;
      if (rca2 && Inside(mptr->x,300,319) && Inside(mptr->y+20,rch2,rch2+16)) if ((mptr->strn<100) && !random(20)) mptr->strn++;
      fdis=0; while (!Inside(DLGPixA(mptr->x+3,mptr->y+9+20+fdis),128,132)) fdis++;
      if (fdis>3) { mptr->act=6; mptr->fdur=30; mptr->fwin=0; }
      else
	{
	mptr->y+=fdis;
	if ((mptr->x<mptr->tx) && (!Inside(DLGPixA(mptr->x+6,mptr->y+2+20),128,132)) && (!Inside(DLGPixA(mptr->x+6,mptr->y+1+20),128,134)))
	  { (mptr->x)++; (++(mptr->phase))%=8; mptr->act=0; }
	if ((mptr->x>mptr->tx) && (!Inside(DLGPixA(mptr->x+1,mptr->y+2+20),128,132)) && (!Inside(DLGPixA(mptr->x+1,mptr->y+1+20),128,134)))
	  { (mptr->x)--; (++(mptr->phase))%=8; mptr->act=1; }
	while (Inside(DLGPixA(mptr->x+4,mptr->y+8+20),128,132)) mptr->y--;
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
	  if (Inside(DLGPixA(mptr->x+4,mptr->y-2+20),128,132)) { mptr->fdur=15; mptr->fwin=0; }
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
	if (Inside(DLGPixA(mptr->x+1,mptr->y+4+20),128,132)) { mptr->x+=3; fdis=mptr->x; mptr->fwin=0; mptr->fdur=20; }
	if (Inside(DLGPixA(mptr->x+6,mptr->y+4+20),128,132)) { mptr->x-=3; fdis=mptr->x; mptr->fwin=0; mptr->fdur=20; }
	}
      fdis=BoundBy(mptr->y+(mptr->fdur-15)/10,-15,152);
      while (mptr->y!=fdis)
	{
	mptr->y+=1-2*(fdis<mptr->y);
	if (Inside(DLGPixA(mptr->x+3,mptr->y-1+20),128,132)) { fdis=mptr->y; mptr->fdur=25; }
	if (Inside(DLGPixA(mptr->x+3,mptr->y+4+20),133,134)) { fdis=mptr->y; mptr->act=7; mptr->fdur=200; if (mptr->tx<mptr->x) mptr->act=8; STP=3; }
	if (mptr->fdur>10)
	  if (Inside(DLGPixA(mptr->x+1,mptr->y+9+20),128,132) || Inside(DLGPixA(mptr->x+6,mptr->y+9+20),128,132))
	   // if (Inside(DLGPixA(mptr->x+3,mptr->y+9+20),128,132))
	    { fdis=mptr->y; mptr->act=0; if (mptr->tx<mptr->x) mptr->act=1; }
	}
      break;
    case 7: // Swim
    case 8:
      (++(mptr->phase))%=8;
      if (!Inside(DLGPixA(mptr->x+4,mptr->y+4+20),133,134)) mptr->y++;
      if ((mptr->x<mptr->tx) && (!Inside(DLGPixA(mptr->x+6,mptr->y+3+20),128,132)))
	{ (mptr->x)++; mptr->act=7; }
      if ((mptr->x>mptr->tx) && (!Inside(DLGPixA(mptr->x+1,mptr->y+3+20),128,132)))
	{ (mptr->x)--; mptr->act=8; }
      if (Inside(DLGPixA(mptr->x+4,mptr->y+3+20),133,134)) mptr->y--;
      if (Inside(DLGPixA(mptr->x+4,mptr->y+2+20),128,132)) mptr->strn--;
      if (Inside(DLGPixA(mptr->x+4,mptr->y+8+20),128,132)) { mptr->act-=7; mptr->phase=0; }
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
      if (!(Inside(DLGPixA(mptr->x+8*(mptr->act==9),mptr->y+8+mptr->fwin+20),128,132) && Inside(mptr->x,1,310)))
	{ mptr->act-=9; mptr->phase=0; mptr->tx=mptr->x; break; }
      if (mptr->y>148) mptr->fwin=0;
      if (Inside(DLGPixA(mptr->x+3,mptr->y+3+20),133,134))
	  { mptr->act-=2; mptr->phase=0; mptr->fdur=200; }
      break;
    case 11: // Dead
      mptr->phase=0;
      mptr->onf=0;
      if (mptr->fdur!=4444) { STP=8; mptr->fdur=4444; }
      if (!Inside(DLGPixA(mptr->x+3,mptr->y+9+20),128,132) && (mptr->y<150)) mptr->y++;
      break;
    case 12: // Wait for catapult
      mptr->phase--;
      if (mptr->phase<=0) { mptr->act=6; STP=4; }
      break;
    }
  }

BYTE MoveMen(BSSTATUS &bsa)
  {
  int cnt,mnn;
  BYTE rca1,rca2;
  char ostr[5];
  BYTE redraw=0;

  rca1=rca2=0;
  if (bsa.cst1 && (bsa.fc1==bsa.plrn1)) rca1=1;
  if (bsa.cst2 && (bsa.fc2==bsa.plrn1)) rca2=1;
  mnn=0;
  for (cnt=0; cnt<MaxMan; cnt++)
    if (Men1[cnt].act>=0)
      {
      MoveMan(&Men1[cnt],rca1,rca2,bsa.sh1,bsa.sh2);
      if ((bsa.retr1==2) && (Men1[cnt].x<=0))
	if (!(!cnt && bsa.clonks1))
	  { if (cnt) bsa.clonksr1++; Men1[cnt].act=-1; }
      if ((Men1[cnt].act!=11) && cnt) mnn++;
      }
  if (mnn!=bsa.clonks1)
    { bsa.clonks1=mnn; redraw=1; }
  if (Men1[0].strn!=bsa.cstr1)
    {bsa.cstr1=Men1[0].strn; redraw=1; }

  if (bsa.monsf) return redraw;

  rca1=rca2=0;
  if (bsa.cst1 && (bsa.fc1==bsa.plrn2)) rca1=1;
  if (bsa.cst2 && (bsa.fc2==bsa.plrn2)) rca2=1;
  mnn=0;
  for (cnt=0; cnt<MaxMan; cnt++)
    if (Men2[cnt].act>=0)
      {
      MoveMan(&Men2[cnt],rca1,rca2,bsa.sh1,bsa.sh2);
      if ((bsa.retr2==2) && (Men2[cnt].x>=311))
	if (!(!cnt && bsa.clonks2))
	  { if (cnt) bsa.clonksr2++; Men2[cnt].act=-1; }
      if ((Men2[cnt].act!=11) && cnt) mnn++;
      }
  if (mnn!=bsa.clonks2)
    { bsa.clonks2=mnn; redraw=1; }
  if (Men2[0].strn!=bsa.cstr2)
    { bsa.cstr2=Men2[0].strn; redraw=1; }

  return redraw;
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
	    if (Inside(DLGPixA(pc->x-1,pc->y+1+20),128,132)) { fdis=pc->x; pc->fwin=0; pc->fdur=35; }
	    if (Inside(DLGPixA(pc->x+4,pc->y+1+20),128,132)) { fdis=pc->x; pc->fwin=0; pc->fdur=35; }
	    }
	  fdis=BoundBy(pc->y+(pc->fdur-20)/10,-15,154);
	  while (pc->y!=fdis)
	    {
	    pc->y+=1-2*(fdis<pc->y);
	    if (Inside(DLGPixA(pc->x+1,pc->y-1+20),128,132)) { fdis=pc->y; pc->fdur=35; }
	    if ((Inside(DLGPixA(pc->x,pc->y+4+20),128,132)) || (Inside(DLGPixA(pc->x+3,pc->y+4+20),128,132)))
	      if (pc->type!=2)
		{ fdis=pc->y; pc->act=1; STP=0; }
	      else
		{ Explode(pc->x,pc->y); pc->act=-1; break; }
	    }
	  if ((*cr1==15) && (pc->type!=2)) // Rock into car1
	    if (Inside(pc->y+1+20,cht1+12,cht1+17) && Inside(pc->x+1,3,14))
	      if (pc->type!=3)
		{ pc->act=-1; (*crl1)+=1+4*(pc->type==1); STP=1; }
	      else
		pc->act=-1;
	  if ((*cr2==15) && (pc->type!=2)) // Rock into car2
	    if (Inside(pc->y+1+20,cht2+12,cht2+17) && Inside(pc->x+1,306,317))
	      if (pc->type!=3)
		{ pc->act=-1; (*crl2)+=1+4*(pc->type==1); STP=1; }
	      else
		pc->act=-1;
	  break;
	case 1: // Roll
	  if (Inside(DLGPixA(pc->x+2,pc->y+4+20),128,132))
	    {
	    rollto=100;
	    for (cnt=-1; cnt<2; cnt++)
	      if (Inside(pc->x+2+cnt,4,312))
		if (!Inside(DLGPixA(pc->x+2+cnt,pc->y+4+20),128,132))
		  rollto=cnt;
	    if (rollto==100)
	      for (cnt=-2; cnt<3; cnt++)
		if (Inside(pc->x+2+cnt,4,312))
		  if (!Inside(DLGPixA(pc->x+2+cnt,pc->y+4+20),128,132))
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
	  if (!Inside(DLGPixA(pc->x+1,pc->y+4+20),128,132)) pc->y++;
	  if (pc->type==5)
	    { pc->act=-1; ASprite(&RckSpr[pc->phase+16],3,pc->x,pc->y+20); }
	  break;
	}
      }
  }

void MoveRainDrop(RAINTYPE *rptr)
  {
  int cnt;
  BYTE drp, chkl, chkr;
  DLLPage(3);
  if (!Inside(DLGPixA(rptr->x,rptr->y+1+20),128,134)) rptr->y++;
  else
    {
    drp=0; chkl=chkr=1;
    for (cnt=1; (chkl+chkr) && !drp; cnt++)
      {
      if (rptr->x-cnt<0)   chkl=0;
      if (rptr->x+cnt>319) chkr=0;
      if (chkl)
	{
	if (Inside(DLGPixA(rptr->x-cnt,rptr->y+20),128,134)) chkl=0;
	if (!Inside(DLGPixA(rptr->x-cnt,rptr->y+1+20),128,134))
	  { rptr->x-=cnt; rptr->y++; drp=1; }
	}
      if (chkr && !drp)
	{
	if (Inside(DLGPixA(rptr->x+cnt,rptr->y+20),128,134)) chkr=0;
	if (!Inside(DLGPixA(rptr->x+cnt,rptr->y+1+20),128,134))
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
	if (Inside(DLGPixA(rptr->x,rptr->y+20),192,224))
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
  int cnt,cnt2;
  int armvd=0;
  for (cnt=0; cnt<MaxRain; cnt++)
    if (Rain[cnt].act>=0)
      MoveRainDrop(&Rain[cnt]);
  if (ARain)
    {
    for (cnt=0; cnt<MaxARain; cnt++)
      if (ARain[cnt].act>=0)
	{
	if (armvd<50)
	  for (cnt2=0; cnt2<100; cnt2++)
	    if (ARain[cnt].act>=0)
	      MoveRainDrop(&ARain[cnt]);
	armvd++;
	}
    if (!armvd) { delete [] ARain; ARain=0; }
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
    if (Inside(DLGPixA(lptr->lx[lptr->act],lptr->ly[lptr->act]+20),128,134))
      {
      if (!CTStatus) { SetDAC(0,256,cpal[ngt*2]); lgton=0; }
      while (Inside(DLGPixA(lptr->lx[lptr->act],lptr->ly[lptr->act]+20),128,134)) lptr->ly[lptr->act]--;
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
    if (random((100-lpro)*10)==0)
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
    if (Inside(DLGPixA(Comet.x+2,Comet.y+2+20),128,132))
      { Comet.act--; Explode(Comet.x+2,Comet.y+2); Comet.x=random(200)+60; Comet.y=-15; Comet.xs=random(7)-3; }
    Comet.y+=4;
    Comet.x+=Comet.xs;
    if (!(Inside(Comet.y,-15,155) && Inside(Comet.x,0,315)))
      { Comet.act--; Comet.x=random(200)+60; Comet.y=-15; Comet.xs=random(7)-3; }
    }
  else
    if (con && (random(8000-4000*ngt)==0))
      { Comet.act=0; Comet.x=random(200)+60; Comet.y=-15; Comet.xs=random(7)-3; }
  }

void MoveMonster(int cm)
  {
  int oldx;
  oldx=Mons[cm].x;
  MoveMan(&Mons[cm],0,0,0,0); Mons[cm].x=BoundBy(Mons[cm].x,6,305);
  if (Mons[cm].rck>=0) { if (oldx==Mons[cm].x) Mons[cm].rck++; else Mons[cm].rck=0; }
  else { Mons[cm].x=oldx; if (Inside(Mons[cm].act,0,1)) { if (Mons[cm].rck==-8) STP=11; Mons[cm].rck++; } }
  if (Mons[cm].rck>10)
    {
    switch(Mons[cm].act)
      {
      case 0: case 7: Mons[cm].tx=6;   break;
      case 1: case 8: Mons[cm].tx=305; break;
      }
    Mons[cm].rck=0;
    }
  if (Inside(Mons[cm].act,7,8)) Mons[cm].fdur=100;
  if (Mons[cm].x==Mons[cm].tx) Mons[cm].tx=random(280)+10;
  if (Inside(Mons[cm].act,0,1) && (random(150)==0))
    if (!Inside(DLGPixA(Mons[cm].x+4,Mons[cm].y-2+20),128,134))
      {
      Mons[cm].fwin=1-2*Mons[cm].act;
      Mons[cm].fdur=-7;
      Mons[cm].act=6;
      Mons[cm].phase=0;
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
  if (!placed) EmMessage("Programmfehler|Regen nicht plaziert"); // take out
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
  if (!placed) EmMessage("Programmfehler|Stein nicht plaziert"); // take out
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
      NewRockOut(pc->x+4,pc->y-2,0,rockdir,pc->rck-1*(pc->rck!=5));
      pc->rck=0;
      }
  }

void AllMenJump(MANTYPE *mptr)
  {
  MANTYPE *pc;
  DLLPage(3);
  for (pc=mptr; pc<mptr+MaxMan; pc++)
    if (Inside(pc->act,0,1))
      if (!Inside(DLGPixA(pc->x+4,pc->y-2+20),128,134))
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

void CheckFight(void)
  {
  MANTYPE *pc1;
  MANTYPE *pc2;
  for (pc1=Men1; pc1<Men1+MaxMan; pc1++)
    for (pc2=Men2; pc2<Men2+MaxMan; pc2++)
      if ((Inside(pc2->act,0,1) || Inside(pc2->act,9,10))
       && (Inside(pc1->act,0,1) || Inside(pc1->act,9,10)))
	if ((Inside(pc2->x,pc1->x+1,pc1->x+5))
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

void CheckMonster(int cm, MANTYPE *mptr)
  {
  int cnt;
  MANTYPE *mpc;
  if (Inside(Mons[cm].act,0,1) || Inside(Mons[cm].act,7,8))
    {
    for (mpc=mptr; mpc<mptr+MaxMan; mpc++)
      if (Inside(mpc->act,0,1) || Inside(mpc->act,7,10))
	if (Inside(mpc->x,Mons[cm].x-6,Mons[cm].x+14) && Inside(mpc->y,Mons[cm].y-4,Mons[cm].y+6))
	  {
	  mpc->strn-=5;
	  switch(Mons[cm].act)
	    {
	    case 0: case 7: mpc->fwin=-1; break;
	    case 1: case 8: mpc->fwin=1;  break;
	    }
	  mpc->act=6; mpc->phase=0; mpc->fdur=0;
	  STP=5+random(3);
	  }
      for (cnt=0; cnt<MaxRck; cnt++)
	if (Rocks[cnt].act==0)
	  if (Inside(Rocks[cnt].x,Mons[cm].x-6,Mons[cm].x+10) && Inside(Rocks[cnt].y,Mons[cm].y-2,Mons[cm].y+4))
	    {
	    Mons[cm].strn-=20;
	    if (Rocks[cnt].fwin<0) Mons[cm].tx=random(Mons[cm].x-6)+6; else Mons[cm].tx=random(304-Mons[cm].x)+Mons[cm].x;
	    Rocks[cnt].act=1;
	    if (Rocks[cnt].type==2) { Explode(Rocks[cnt].x+2,Rocks[cnt].y+2); Rocks[cnt].act=-1; Mons[cm].strn-=20; }
	    }
    }
  }

BYTE MoveMonsters(BYTE &num)
  {
  int cnt,onum=num;
  num=0;
  for (cnt=0; cnt<5; cnt++)
    if (Mons[cnt].act>=0)
      {
      MoveMonster(cnt);
      CheckMonster(cnt,Men1);
      CheckMonster(cnt,Men2);
      if (Inside(Mons[cnt].act,0,10)) num++;
      }
  if (num!=onum) return 1;
  return 0;
  }

void CheckCat(BYTE ctype, int &cstat, int &cload, MANTYPE *men, BYTE plyr, int cht)
  {
  MANTYPE *pc;
  int cnt;
  if (!cstat)
    for (pc=men; (pc<men+MaxMan) && (!cstat); pc++)
      if ((pc->rck>0) && (Inside(pc->act,0,1)))
	if (Inside(pc->x,plyr*303,plyr*303+16) && Inside(pc->y+20,cht,cht+20))
	  {
	  if ((random(15)==0) && (pc!=men))
	    {
	    pc->act=12;
	    pc->phase=62;
	    pc->x=10+298*plyr;
	    pc->y=cht+6-20;
	    pc->fdur=-30+random(20);
	    pc->fwin=4-8*plyr;
	    cstat=1;
	    cload=0;
	    }
	  else
	    {
	    cload=pc->rck;
	    pc->rck=0;
	    cstat=1;
	    }
	  }
  if (Inside(cstat,1,65))
    for (cnt=0; cnt<1+3*(ctype==2); cnt++)
      {
      cstat++;
      if ((cstat==63) && (cload)) STP=10;
      if ((cstat==65) && (cload))
	NewRockOut(10+298*plyr,cht+6-20,-70+random(50),4-8*plyr,cload-1);
      }
  if (cstat>=66) cstat=0;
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

void CheckCar(int *cstat, int *cload, MANTYPE *mptr, int cht, BYTE plyr, BYTE retr)
  {
  if (Inside(*cstat,0,14)) (*cstat)++;
  if ((*cstat==15) && (*cload>=5)) (*cstat)=16;
  if (Inside(*cstat,16,31)) (*cstat)++;
  if ((*cstat==32) && !retr && NewManOut(mptr,3+306*plyr,cht-13,40+239*plyr,63,95,12,-3,1-2*plyr,0,0))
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

void SetUpMen(MANTYPE *mptr, int num, int cstr, int range1, int range2, int yco, int act, BYTE rpm)
  {
  MANTYPE *pc;
  for (pc=mptr; pc<mptr+num; pc++)
    {
    pc->x=range1+random(range2-range1);
    pc->y=yco; pc->tx=pc->x;
    pc->phase=random(8); pc->act=act;
    pc->strn=80+random(10);
    pc->fdur=pc->fwin=0;
    if (rpm) pc->rck=1; else pc->rck=0;
    pc->onf=0;
    }
  mptr[0].strn=cstr;
  }

void PlaceRock(ROCKTYPE *pc, BYTE type)
  {
  DLLPage(3);
  pc->act=2;
  pc->x=random(310)+3;
  for (pc->y=0; !Inside(DLGPixA(pc->x,pc->y+20),128,132); pc->y++);
  pc->y+=random(150-pc->y)+5;
  pc->phase=random(4);
  pc->type=type;
  }

void SetUpRocks(BYTE rck, BYTE gld, BYTE fln, BYTE cry)
  {
  ROCKTYPE *pc;
  DLLPage(3);
  for (pc=Rocks; pc<Rocks+MaxRck; pc++)
    pc->act=-1;
  for (pc=Rocks; (pc<Rocks+MaxRck) && (rck>0); pc++, rck--)
    PlaceRock(pc,0);
  for (pc+=0; (pc<Rocks+MaxRck) && (gld>0); pc++, gld--)
    PlaceRock(pc,1);
  for (pc+=0; (pc<Rocks+MaxRck) && (fln>0); pc++, fln--)
    PlaceRock(pc,2);
  for (pc+=0; (pc<Rocks+MaxRck) && (cry>0); pc++, cry--)
    PlaceRock(pc,3);
  }

void SetUpRain(void)
  {
  int cnt;
  for (cnt=0; cnt<MaxRain; cnt++) Rain[cnt].act=-1;
  ARain=0;
  }

void SetUpTrees(int num, BYTE tloc)
  {
  int cnt;
  int tpx,tpy;
  for (cnt=0; cnt<MaxTree; cnt++)
    Trees[cnt].act=-1;
  for (cnt=0; cnt<num; cnt++)
    {
    Trees[cnt].act=0;
    Trees[cnt].type=random(2);
    tpx=(random(66-33*(tloc!=0))+33*(tloc==2))*4+20;
    tpy=0; DLLPage(3); while (!Inside(DLGPixA(tpx+7,tpy+15+20),128,134)) tpy++;
    Trees[cnt].x=tpx;
    Trees[cnt].y=tpy;
    Trees[cnt].bdur=0;
    }
  }

void SetUpMonsters(BYTE num)
  {
  int cnt;
  for (cnt=0; cnt<5; cnt++) Mons[cnt].act=-1;
  for (cnt=0; cnt<num; cnt++)
    {
    Mons[cnt].act=6;
    Mons[cnt].x=random(50)*4+48; Mons[cnt].y=-15;
    Mons[cnt].phase=0;
    Mons[cnt].tx=Mons[cnt].x+20;
    Mons[cnt].fdur=-30;
    Mons[cnt].fwin=0;
    Mons[cnt].strn=100;
    Mons[cnt].rck=-8;
    Mons[cnt].onf=0;
    }
  }

//--------------------- Game Control & Main ----------------------------------

BYTE GameControl(char inc, char xinc, BSSTATUS &bsa)
  {
  BYTE redraw=0;
  if (inc==conf.kcom[0]) CaptLeft(Men1);
  if (inc==conf.kcom[1]) CaptStop(Men1);
  if (inc==conf.kcom[2]) CaptRight(Men1);
  if (inc==conf.kcom[3]) AllMenTo(Men1,-10);
  if (inc==conf.kcom[4]) AllMenStop(Men1);
  if (inc==conf.kcom[5]) AllMenTo(Men1,320);
  if (inc==conf.kcom[6]) AllMenJump(Men1);
  if (inc==conf.kcom[7]) AllMenThrow(Men1);
  if (inc==conf.kcom[8]) if (bsa.crank1>=GameLevel) CaptBurrow(Men1);
  if (inc==conf.kcom[9]) if (bsa.retr1) { bsa.retr1=2; redraw=2; }
  if (inc==conf.kcom[10]) CaptLeft(Men2);
  if (inc==conf.kcom[11]) CaptStop(Men2);
  if (inc==conf.kcom[12]) CaptRight(Men2);
  if (inc==conf.kcom[13]) AllMenTo(Men2,-10);
  if (inc==conf.kcom[14]) AllMenStop(Men2);
  if (inc==conf.kcom[15]) AllMenTo(Men2,320);
  if (inc==conf.kcom[16]) AllMenJump(Men2);
  if (inc==conf.kcom[17]) AllMenThrow(Men2);
  if (inc==conf.kcom[18]) if (bsa.crank2>=GameLevel) CaptBurrow(Men2);
  if (inc==conf.kcom[19]) if (bsa.retr2) { bsa.retr2=2; redraw=2; }
  switch(xinc)
    {
    case  63: if (bsa.speed<10) bsa.speed++; redraw=1; break;
    case  64: if (bsa.speed>1)  bsa.speed--; redraw=1; break;
    }
  return redraw;
  }

BYTE SeqOptions(BYTE cpge)
  {
  static char *kcdef[10]={"Captain nach links","Captain anhalten","Captain nach rechts",
			  "Mannschaft nach links","Mannschaft anhalten","Mannschaft nach rechts",
			  "Springen (alle)","Werfen (alle)","Graben (Captain)","RÅckzug"};
  int cnt;
  char ostr[100];
  DLLPage(cpge);
  DrawWindowT(50,45,270,162,"Kampfsequenz-Steuerung");
  DLSOut("Kommando   Angreifer   Verteidiger",110,60,WT1,0);
  for (cnt=0; cnt<10; cnt++)
    {
    DLSOutF(kcdef[cnt],140,70+6*cnt,WT1,0,2);
    if (!DLCOut(conf.kcom[cnt],170,70+6*cnt,WT1,0))
      { sprintf(ostr,"CHR %d",conf.kcom[cnt]); DLSOutF(ostr,172,70+6*cnt,WT1,0,1); }
    if (!DLCOut(conf.kcom[cnt+10],222,70+6*cnt,WT1,0))
      { sprintf(ostr,"CHR %d",conf.kcom[cnt+10]); DLSOutF(ostr,224,70+6*cnt,WT1,0,1); }
    }
  DLSOutF("F5: Schneller  F6: Langsamer",160,137,WT1,0,1);
  ClearIcons();
  CreateIcon(0,110,150,45,"Weiter"); CreateIcon(1,165,150,45,"Abbruch");
  if (EIcIncom(0)==1)
    if (Decision("Sind beide Parteien mit dem Abbruch einverstanden?"))
      return 1;
  return 0;
  }

void PlayRound(BSSTATUS &bsa)
  {
  DWRD startsec,runsec1,runsec2;
  char inc,exinc;
  BYTE fphse=0,cpge=0,gover=0;
  int cats1,cats2,catl1,catl2;
  int cars1,cars2,carl1,carl2;
  BYTE redraw;
  MANTYPE *pc;

  Lgtn.act=Expln.act=Comet.act=-1;
  cats1=cats2=cars1=cars2=-1;
  catl1=catl2=carl1=carl2=0;
  if (bsa.cat1) cats1=0; if (bsa.cat2) cats2=0;
  if (bsa.car1) cars1=0; if (bsa.car2) cars2=0;

  CreateBack(3,bsa);

  for (pc=Men1; pc<Men1+MaxMan; pc++) pc->act=-1; for (pc=Men2; pc<Men2+MaxMan; pc++) pc->act=-1;
  SetUpMen(Men1,bsa.clonks1+1,bsa.cstr1,1  ,12 ,bsa.sh1-9,0,(bsa.crank1>=GameLevel+1));
  if (!bsa.monsf) SetUpMen(Men2,bsa.clonks2+1,bsa.cstr2,303,311,bsa.sh2-9,1,(bsa.crank2>=GameLevel+1));
  SetUpRocks(bsa.rckig,bsa.gldig,bsa.flnig,bsa.cryig);
  SetUpRain();
  SetUpTrees(bsa.trees,bsa.treloc);
  SetUpMonsters(bsa.monster);

  SetDAC(0,256,cpal[bsa.night*2]);
  startsec=3600*RTCTime(0x04)+60*RTCTime(0x02)+RTCTime(0x00); runsec1=0;
  TimeSpeed(runsec2,bsa.speed);

  STP=12;

  do
    {
    Toggle(cpge);
    DrawScr(cpge,bsa,cats1,cats2,cars1,cars2,fphse); DLPPage(cpge);
    if (MoveMen(bsa)) TitleBars(3,bsa);
    MoveRocks(&cars1,&cars2,&carl1,&carl2,bsa.sh1,bsa.sh2);
    MoveRain();
    MoveTrees();
    MoveComet(bsa.night,((bsa.crank1>=GameLevel) || (bsa.crank2>=GameLevel)));
    CheckFight();
    CheckRocks(Men1); CheckRocks(Men2);
    if (Expln.act>=0) Expln.act--;
    if (MoveMonsters(bsa.monster)) TitleBars(3,bsa);
    if (bsa.lightn) MoveLight(bsa.lightn,bsa.night);
    if (bsa.cat1) CheckCat(bsa.cat1,cats1,catl1,Men1,0,bsa.sh1);
    if (bsa.cat2) CheckCat(bsa.cat2,cats2,catl2,Men2,1,bsa.sh2);
    if (bsa.car1) CheckCar(&cars1,&carl1,Men1,bsa.sh1,0,(bsa.retr1==2));
    if (bsa.car2) CheckCar(&cars2,&carl2,Men2,bsa.sh2,1,(bsa.retr2==2));
    if (bsa.trees) { CheckTrees(Trees,Men1); CheckTrees(Trees,Men2); }
    if (bsa.rain>0) { NewRain(); bsa.rain--; }
    ++fphse%=8;
    if ((Men1[0].act==11) || (Men1[0].act==-1)) gover=1;
    if (!bsa.monsf) { if ((Men2[0].act==11) || (Men2[0].act==-1)) gover=1; }
    else if (!bsa.monster) gover=1;

    runsec2=3600*RTCTime(0x04)+60*RTCTime(0x02)+RTCTime(0x00)-startsec;
    if (runsec2!=runsec1) TimeSpeed(runsec2,bsa.speed); runsec1=runsec2;

    if (Inside(STP,0,MaxSound-1)) { if (SndOK[STP]) DoSound(Snd[STP]); STP=-1; }

    if (bsa.speed!=10) delay(200/bsa.speed);

    inc=exinc=0;
    if (kbhit()) { inc=getch(); if (!inc) exinc=getch(); }
    if (exinc==59) gover=SeqOptions(cpge);
    redraw=GameControl(inc,exinc,bsa);
    if (redraw==1) TimeSpeed(runsec2,bsa.speed);
    if (redraw==2) TitleBars(3,bsa);
    }
  while (!gover);
  while (CTStatus);
  while (kbhit()) getch();
  SetDAC(0,256,cpal[bsa.night*2]); DLLPage(cpge); DLPPage(cpge);
  if (ARain) delete [] ARain;
  }

BYTE BattleSequence(BSSTATUS &bsa)
  {
  DACREG colbuf[8];
  int cnt;
  SolidCol=0;
  if (LoadAGC("CLONK2.AGC",2,0,0,0,0,0,c2agcpass) || LoadAGC("CLONK2B.AGC",3,0,0,0,0,0,c2bagcpass) || !LoadPalette("CLONK2.PAL",cpal,4)) return 0;
  for (cnt=0; cnt<4; cnt++)
    {
    SetDAC(0,256,cpal[cnt]);
    GetDAC(32+8*bsa.plrn1,8,colbuf); SetDAC(64,8,colbuf);
    GetDAC(32+8*bsa.plrn2,8,colbuf); SetDAC(72,8,colbuf);
    GetDAC(0,256,cpal[cnt]);
    }
  BatSeqSpriteGen();
  if (SDON) BatSeqSoundGen();
  PlayRound(bsa);
  if (SDON) BatSeqSoundDeGen();
  BatSeqSpriteDeGen();
  SolidCol=WG1;
  return 1;
  }
