/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 2.0 Debakel Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

/* Ported to modern systems (SDL2) in 2026. The game code is kept as close
   to the 1994 original as possible; the DOS and VGA specific parts live
   in dl/. Changes are marked with "Port:". */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "dl/dl.h"

#include "debakel.h"

extern char *RankName[MaxRank+1];
extern char *TileName[MaxTile];
extern BYTE CPGE;

typedef struct { BYTE id[3]; char kcom[20]; BYTE sfxa; WORD sirq,sprt; } CNFGTYPE;
extern CNFGTYPE conf;

void CStrBars(int cstr1, int cstr2)
  {
  DLBoxF(16,59,16+83*cstr1/100,62,CRD);
  DLBoxF(17+83*cstr1/100,59,100,62,WT1);
  DLBoxF(203-83*cstr2/100,59,203,62,CRD);
  DLBoxF(119,59,202-83*cstr2/100,62,WT1);
  }

void ClonkNums(int cln1, int cln2)
  {
  char ostr[5];
  DLBoxF(15,65,23,71,WT1);
  sprintf(ostr,"%02d",cln1); DLSOut(ostr,16,66,MC1,0);
  DLBoxF(196,65,204,71,WT1);
  sprintf(ostr,"%02d",cln2); DLSOut(ostr,197,66,MC1,0);
  }

int BattleOdds(BSSTATUS bsa)
  {
  int rval=0;
  rval-=bsa.crank1;      rval+=bsa.crank2;
  rval-=bsa.cat1*5;      rval+=bsa.cat2*5;
  rval-=bsa.car1*3;      rval+=bsa.car2*3;
  rval-=bsa.sh1/20;      rval+=bsa.sh2/20;
  rval-=bsa.clonks1;     rval+=bsa.clonks2;
  if (bsa.cst1) { if (bsa.fc1==bsa.plrn1) rval-=10; if (bsa.fc1==bsa.plrn2) rval+=5; }
  if (bsa.cst2) { if (bsa.fc2==bsa.plrn2) rval+=10; if (bsa.fc2==bsa.plrn1) rval-=5; }
  rval+=random(3)-1;
  rval=BoundBy(rval,-25,25);
  return rval;
  }

void AutomaticBattle(BSSTATUS &bsa, BYTE tile1, BYTE tile2)
  {
  BYTE batover=0;
  int odds,rett1=1,rett2=1;
  char ostr[10],inc,exinc;
  DLLPage(CPGE); DLPPage(CPGE);
  DrawWindowT(10,26,209,110,"Automatischer Kampf");
  DLSOutF(bsa.pn1,15,40,32+bsa.plrn1*4+2,0,0);
  DLSOutF(bsa.pn2,204,40,32+bsa.plrn2*4+2,0,2);
  DLSOutF(RankName[bsa.crank1],15,46,WT1,0,0);
  DLSOutF(RankName[bsa.crank2],204,46,WT1,0,2);
  DLSOutF(bsa.cn1,15,52,WT1,0,0);
  DLSOutF(bsa.cn2,204,52,WT1,0,2);
  DLBoxF(15,58,100,63,WT1); DLBoxF(119,58,204,63,WT1);
  CStrBars(bsa.cstr1,bsa.cstr2);
  ClonkNums(bsa.clonks1,bsa.clonks2);
  DLSOutF("Clonks",26,66,WT1,0,0);
  DLSOutF("Clonks",193,66,WT1,0,2);
  if (bsa.cat1) DLCopyF(GFXPage,112+16*(bsa.cat1-1),144,CPGE,15,73,16,16,1);
  if (bsa.cat2) DLCopyF(GFXPage,112+16*(bsa.cat2-1),144,CPGE,189,73,16,16,1);
  DLSOutF(TileName[tile1],15,90,WT1,0,0);
  DLSOutF(TileName[tile2],204,90,WT1,0,2);
  if (bsa.cst1) DLSOutF(bsa.ctn1,15,96,(bsa.fc1==-1) ? WT1 : 32+bsa.fc1*4+2,0,0);
  if (bsa.cst2) DLSOutF(bsa.ctn2,204,96,(bsa.fc2==-1) ? WT1 : 32+bsa.fc2*4+2,0,2);
  do
    {
    odds=BattleOdds(bsa);
//    sprintf(ostr," %d ",odds); DLSOutF(ostr,110,40,WT1,1,1);
    odds=BoundBy(odds+random(51)-25,-25,25);
//    sprintf(ostr," %d ",odds); DLSOutF(ostr,110,46,WT1,1,1);
    if (odds<0) if (!random(bsa.clonks2+1)) bsa.cstr2-=random(15); else if (random(Abs(odds)/5+2)) bsa.clonks2--;
    if (odds>0) if (!random(bsa.clonks1+1)) bsa.cstr1-=random(15); else if (random(Abs(odds)/5+2)) bsa.clonks1--;
    bsa.clonks1=Max(bsa.clonks1,0); bsa.clonks2=Max(bsa.clonks2,0);
    bsa.cstr1=Max(bsa.cstr1,0); bsa.cstr2=Max(bsa.cstr2,0);
    CStrBars(bsa.cstr1,bsa.cstr2);
    ClonkNums(bsa.clonks1,bsa.clonks2);
    inc=exinc=0;
    if (kbhit()) { inc=getch(); if (!inc) exinc=getch(); }
    if (inc==conf.kcom[9]) if (bsa.retr1==1) { bsa.retr1=2; DLSOutSF("R\201ckzug!",70,77,CRD,WT1,1); rett1=random(5)+5; }
    if (inc==conf.kcom[19]) if (bsa.retr2==1) { bsa.retr2=2; DLSOutSF("R\201ckzug!",150,77,CRD,WT1,1); rett2=random(5)+5; }
    if (bsa.retr1==2) rett1--; if (bsa.retr2==2) rett2--;
    if (!bsa.cstr1 || !bsa.cstr2 || !rett1 || !rett2) batover=1;
    delay(250);
    }
  while (!batover);
  exinc++;
  }
