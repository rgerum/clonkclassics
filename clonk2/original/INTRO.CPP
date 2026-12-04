/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 2.0 Debakel Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

#include <dos.h>
#include <conio.h>

#include <stdvga.h>
#include <svi.h>
#include <sprite.h>
#include <sound.h>

const int MaxSnd=5;
VOCTYPE InSnd[MaxSnd];

BYTE *cagcpass="BURG";
BYTE *rwagcpass="WOLFENSTEIN";
BYTE *tagcpass="WINDMšHLE";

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
  char swtxt[600]={"³ØÔâÔâÂßØÔÛØâãÂ×ÐáÔæÐáÔ´âÓÐáÕØÝÝØÒ×ãáÔÖØâãáØÔáãÔÜÉäâãÐÝÓÕáÔØÚÞßØÔáãæÔáÓÔÝ›âÞÛÐÝÖÔÝØÒ×ãâÐÝÓÔÝéäÜ¿áÞÖáÐÜÜÖÔ×áØÖÔÝµØÛÔâåÔáóÝÓÔáãæØáÓÆÔá²»¾½º¡ÑÔ×óÛãäÝÓâßØÔÛã›ÜäâââØÒ×ÐÛâ°ÝæÔÝÓÔááÔÖØâãáØÔáÔÝÛÐââÔÝ³Ðéä½ÐÜÔ›°ÝâÒ×áØÕãäÝÓÓÔÝÕóÛÛØÖÔÝ±ÔãáÐÖåÞÝ³¼¡Ÿ›œ—ÕðááÔÖØâãáØÔáãÔ²»¾½ºœÂßØÔÛÔáÝäá³¼ Ÿ›œ˜ÐÝäÝãÔÝâãÔ×ÔÝÓÔ°ÓáÔââÔâÒ×ØÒÚÔÝë³ØÔ³ÐãÔØ²»¾½º¡³¾²ÔÝã×óÛãæÔØãÔáÖÔ×ÔÝÓÔ¸ÝÕÞáÜÐãØÞÝÔÝâÞæØÔÔØÝÔÂßØÔÛÐÝÛÔØãäÝÖëÅØÔÛÂßÐââÑÔØÜ²ÛÞÝÚÔÝëëÁÔÖØâãáØÔáäÝÖÔÝÞÓÔáÜÔ×á¸ÝÕÞáÜÐãØÞÝ©ëëÁÔÓÆÞÛÕ³ÔâØÖÝëÒžÞ¼Ðãã×Ôâ±ÔÝÓÔáë°Ü±ÐáÚ×ÞÕ¡Ÿë¡§¡Ÿ¨±áÔÜÔÝë¶ÔáÜÐÝè"};
  char *sptr=swtxt; while (*sptr) { *sptr-=111; sptr++; }
  DrawWindowT(60,20,260,180,"CLONK 2 Debakel");
  FTextOut(swtxt,67,35,47);
  ClearIcons();
  CreateIcon(0,140,167,40,"OK");
  EIcIncom(0);
  }