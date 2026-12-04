/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 2.0 Debakel Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

/* Ported to modern systems (SDL2) in 2026. The game code is kept as close
   to the 1994 original as possible; the DOS and VGA specific parts live
   in dl/. Changes are marked with "Port:". */


#include "dl/dl.h"

const int MaxSnd=5;
VOCTYPE InSnd[MaxSnd];

const char *cagcpass="BURG"; // Port: const
const char *rwagcpass="WOLFENSTEIN";
const char *tagcpass="WINDM\232HLE";

BYTE RedWolfDesign(void)
  {
  DACARRAY cpal,zpal; ZeroMem((BYTE *) zpal,768);
  int cnt,cnt2;
  BYTE pixv,pixv2;
  char inc=0,exinc=0;
  DLLPage(0); DLPPage(0); DLClPage();
  if (LoadAGC("REDWOLF.AGC",1,0,0,0,0,0,rwagcpass)) return 0;
  for (cnt=0; cnt<199; cnt++)
    {
    for (cnt2=0; cnt2<320; cnt2++)
      {
      DLLPage(1); pixv=DLGPixF(cnt2,cnt); pixv2=DLGPixF(cnt2,cnt+1);
      DLLPage(0); if (pixv) DLSPixF(cnt2,cnt,pixv); if (pixv2) DLSPixF(cnt2,cnt+1,240+(cnt+cnt2)%16);
      }
    if (kbhit()) { inc=getch(); if (!inc) exinc=getch(); } if (inc==27) return 1; if (inc) return 0;
    delay(20);
    }
  for (cnt=0; cnt<150; cnt++)
    {
    if (kbhit()) { inc=getch(); if (!inc) exinc=getch(); } if (inc==27) return 1; if (inc) return 0;
    delay(10);
    }
  GetDAC(0,256,cpal); FadeDAC(cpal,zpal,0);
  exinc++;
  return 0;
  }

float PathC(int fc, int tc, float pc)
  {
  return fc+(tc-fc)*pc;
  }

BYTE ZoomClonk(void)
  {
  static int lettersnd[5]={0,1,2,1,0};
  DACARRAY cpal,zpal; ZeroMem((BYTE *) zpal,768);
  int cnt,cnt2,cnt3;
  BYTE cpge=0;
  char inc=0,exinc=0;
  BSPRITE letters[4]; for (cnt=0; cnt<4; cnt++) CreateBSprite(&letters[cnt],3,40*cnt,0,40,40);
  for (cnt=0; cnt<100; cnt++)
    {
    DLCPageY(2,cnt*2,cpge,cnt*2,1);
    DLCPageY(2,199-cnt*2,cpge,199-cnt*2,1);
    if (kbhit()) { inc=getch(); if (!inc) exinc=getch(); } if (inc==27) return 1; if (inc) return 0;
    delay(15);
    }
  delay(1000);
//  DoSound(InSnd[4]);
  for (cnt=0; cnt<5; cnt++)
    {
    for (cnt2=0; cnt2<=50; cnt2+=3)
      {
      Toggle(cpge); DLCPage(2,cpge);
      RWCopyE(3,40*cnt,0,cpge,PathC(160,60+40*cnt,cnt2/50.0),PathC(20,10,cnt2/50.0),40,40,1,cnt2*0.02,cnt2*0.02);
      for (cnt3=0; cnt3<cnt; cnt3++) BSprite(&letters[cnt3],cpge,60+40*cnt3,10);
      DLPPage(cpge);
      if (kbhit()) { inc=getch(); if (!inc) exinc=getch(); } if (inc==27) return 1; if (inc) return 0;
      }
    while (CTStatus);
    DoSound(InSnd[lettersnd[cnt]]);
    }
  for (cnt=0; cnt<4; cnt++) DestroyBSprite(&letters[cnt]);
  DLCPage(cpge,2);
  while (CTStatus); DoSound(InSnd[4]);
  for (cnt=0; cnt<290; cnt+=10)
    {
    Toggle(cpge); DLCPage(2,cpge);
    RWCopyE(3,0,40,cpge,-50+cnt,PathC(40,-5,cnt/290.0),50,70,1,cnt*0.0034,cnt*0.0034);
    DLPPage(cpge);
    if (kbhit()) { inc=getch(); if (!inc) exinc=getch(); } if (inc==27) return 1; if (inc) return 0;
    }
  DoSound(InSnd[3]);
  DLCPage(cpge,2);
  delay(250);
  for (cnt=0; cnt<7; cnt++)
    {
    for (cnt2=0; cnt2<=50; cnt2+=5)
      {
      Toggle(cpge);
      DLCPage(2,cpge);
      RWCopyE(3,52+24*cnt,40,cpge,PathC(46+33*cnt,76+24*cnt,cnt2/50.0),PathC(200,170,cnt2/50.0),24,20,1,2.0-cnt2/50.0,2.0-cnt2/50.0);
      DLPPage(cpge);
      if (kbhit()) { inc=getch(); if (!inc) exinc=getch(); } if (inc==27) return 1; if (inc) return 0;
      }
    DLCPage(cpge,2);
    DoSound(InSnd[2]);
    }
  if (cpge) DLCPage(1,0); DLPPage(0); DLLPage(0);
  for (cnt=0; cnt<300; cnt++)
    {
    if (kbhit()) { inc=getch(); if (!inc) exinc=getch(); } if (inc==27) return 1; if (inc) return 0;
    delay(10);
    }
  GetDAC(0,256,cpal); FadeDAC(cpal,zpal,0);
  exinc++;
  return 0;
  }

BYTE ClonkCredits(void)
  {
  DLClPage();
  if (LoadAGC("CLONK.AGC",3,0,0,0,0,0,cagcpass) || LoadAGC("TITLE.AGC",2,0,0,0,0,0,tagcpass)) return 0;
  if (ZoomClonk()) return 1;
  return 0;
  }

void InSndGen(void)
  {
  int vlens[MaxSnd]={6949,2799,3027,4755,8227};
  LoadMultiVOC("INTRO.SND",InSnd,MaxSnd,vlens);
  }

void InSndDegen(void)
  {
  int cnt;
  for (cnt=0; cnt<MaxSnd; cnt++)
    DestroyVOC(&InSnd[cnt]);
  }

void Intro(void)
  {
  if (SDON) InSndGen();
  if (!RedWolfDesign()) ClonkCredits();
  while (CTStatus) if (SDON) InSndDegen();
  }

void Credits(void)
  {
  DLClPage();
  DLSOutF("RedWolf Design",160,20,CRD,0,1);
  DLSOutF("CLONK 2 Debakel",160,30,15,0,1);
  DLSOutF("Shareware Version 1.0",160,40,WG1,0,1);
  DLSOutF("Design, Code, Grafik, Sound",160,60,WG1,0,1);
  DLSOutF("Matthes Bender",160,70,15,0,1);
  DLSOutF("Alpha Test",160,90,WG1,0,1);
  DLSOutF("Dierk Meinrenken",160,100,15,0,1);
  DLSOutF("Jan Logemann",160,106,15,0,1);
  DLSOutF("Markus Wichitill",160,112,15,0,1);
  DLSOutF("Beta Test",160,132,WG1,0,1);
  DLSOutF("Tillmann Lohse",160,142,15,0,1);
  DLSOutF("Slawomir Sroczynski",160,148,15,0,1);
  DLSOutF("Lars Schneider",160,154,15,0,1);
  ClearIcons();
  CreateZone(0,0,0,319,199,0);
  EIcIncom(0);
  }

extern int FTextOut(char *txt, int tx, int ty, int opw);

void ShareNotice(void)
  {
  char swtxt[600]={"\263\330\324\342\324\342\217\302\337\330\324\333\217\330\342\343\217\302\327\320\341\324\346\320\341\324\235\217\264\342\217\323\320\341\325\217\330\335\217\335\330\322\327\343\217\341\324\326\330\342\343\341\330\324\341\343\324\334\217\311\344\342\343\320\335\323\217\325\341\324\330\217\332\336\337\330\324\341\343\217\346\324\341\323\324\335\233\217\342\336\217\333\320\335\326\324\217\335\330\322\327\343\342\217\320\335\217\323\324\335\217\351\344\334\217\277\341\336\326\341\320\334\334\217\326\324\327\003\341\330\326\324\335\217\265\330\333\324\342\217\345\324\341\363\335\323\324\341\343\217\346\330\341\323\235\217\306\324\341\217\262\273\276\275\272\217\241\217\321\324\327\363\333\343\217\344\335\323\217\342\337\330\324\333\343\233\217\334\344\342\342\217\342\330\322\327\217\320\333\342\217\260\335\346\324\335\323\324\341\217\341\324\326\330\342\343\341\330\324\341\324\335\217\333\320\342\342\324\335\235\217\263\320\351\344\217\275\320\334\324\233\217\260\335\342\322\327\341\330\325\343\217\344\335\323\217\323\324\335\217\325\363\333\333\330\326\324\335\217\261\324\343\341\320\326\217\345\336\335\217\263\274\217\241\237\233\234\217\227\325\360\341\217\341\324\326\330\342\343\341\330\324\341\343\324\217\262\273\276\275\272\234\302\337\330\324\333\324\341\217\335\344\341\217\263\274\217\240\237\233\234\230\217\320\335\217\344\335\343\324\335\217\342\343\324\327\324\335\323\324\217\260\323\341\324\342\342\324\217\342\322\327\330\322\332\324\335\235\353\263\330\324\217\263\320\343\324\330\217\262\273\276\275\272\241\235\263\276\262\217\324\335\343\327\363\333\343\217\346\324\330\343\324\341\326\324\327\324\335\323\324\217\270\335\325\336\341\334\320\343\330\336\335\324\335\217\342\336\346\330\324\217\324\330\335\324\217\302\337\330\324\333\320\335\333\324\330\343\344\335\326\235\353\305\330\324\333\217\302\337\320\342\342\217\321\324\330\334\217\262\333\336\335\332\324\335\220\353\353\301\324\326\330\342\343\341\330\324\341\344\335\326\324\335\217\336\323\324\341\217\334\324\327\341\217\270\335\325\336\341\334\320\343\330\336\335\251\353\353\301\324\323\306\336\333\325\217\263\324\342\330\326\335\353\322\236\336\217\274\320\343\343\327\324\342\217\261\324\335\323\324\341\353\260\334\217\261\320\341\332\327\336\325\217\241\237\353\241\247\241\237\250\217\261\341\324\334\324\335\353\266\324\341\334\320\335\350"};
  char *sptr=swtxt; while (*sptr) { *sptr-=111; sptr++; }
  DrawWindowT(60,20,260,180,"CLONK 2 Debakel");
  FTextOut(swtxt,67,35,47);
  ClearIcons();
  CreateIcon(0,140,167,40,"OK");
  EIcIncom(0);
  }