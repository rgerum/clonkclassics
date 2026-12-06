/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 2.0 Debakel Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

/* Ported to modern systems (SDL2) in 2026. The game code is kept as close
   to the 1994 original as possible; the DOS and VGA specific parts live
   in dl/. Changes are marked with "Port:". */

#include <stdio.h>

#include "dl/dl.h"

#include "debconf.h"

//-------------------------- Global variables --------------------------------

static const char *kcdef[10]= // Port: const
{"Captain nach links","Captain anhalten","Captain nach rechts",
			"Mannschaft nach links","Mannschaft anhalten","Mannschaft nach rechts",
			"Springen (alle)","Werfen (alle)","Graben (Captain)","R\201ckzug"};

//------------------------- Program functions --------------------------------

void SetCon(BYTE plr)
  {
  int cnt,cnt2;
  char ostr[100],cn,xn;
  DrawWindowT(55,50,265,144,plr ? "Verteidiger" : "Angreifer");
  DLSOut("Bitte neue Tastenkommandos eingeben:",65,65,WT1,0);
  for (cnt=0; cnt<10; cnt++) conf.kcom[cnt+10*plr]=0; // Port: NULL is a pointer
  for (cnt=0; cnt<10; cnt++)
    {
    sprintf(ostr,"%s:",kcdef[cnt]);
    DLSOutF(ostr,150,75+6*cnt,WT1,0,2);
    do
      {
      do
	{
	cn=xn=0;
	cn=getch();
	if (!cn) xn=getch();
	}
      while (!Inside(cn,30,128));
      conf.kcom[cnt+10*plr]=cn;
      for (cnt2=0; cnt2<20; cnt2++)
	if ((conf.kcom[cnt2]==cn) && (cnt2!=cnt+10*plr))
	  conf.kcom[cnt+10*plr]=0;
      }
    while (!conf.kcom[cnt+10*plr]);
    if (!DLCOut(conf.kcom[cnt+10*plr],163,75+6*cnt,WT1,0))
      {
      sprintf(ostr,"CHR %d",conf.kcom[cnt+10*plr]);
      DLSOutF(ostr,165,75+6*cnt,WT1,0,1);
      }
    }
  xn++;
  }

void RedefKeys(void)
  {
  int cnt;
  char ostr[10];
  BYTE eflag=0;
  do
    {
    DrawWindowT(50,45,270,173,"Tastatursteuerung umdefinieren");
    DLSOut("Kommando   Angreifer   Verteidiger",110,60,WT1,0);
    for (cnt=0; cnt<10; cnt++)
      {
      DLSOutF(kcdef[cnt],140,70+6*cnt,WT1,0,2);
      if (!DLCOut(conf.kcom[cnt],170,70+6*cnt,WT1,0))
	{
	sprintf(ostr,"CHR %d",conf.kcom[cnt]);
	DLSOutF(ostr,172,70+6*cnt,WT1,0,1);
	}
      if (!DLCOut(conf.kcom[cnt+10],222,70+6*cnt,WT1,0))
	{
	sprintf(ostr,"CHR %d",conf.kcom[cnt+10]);
	DLSOutF(ostr,224,70+6*cnt,WT1,0,1);
	}
      }
    ClearIcons();
    CreateIcon(0,85,138,150,"Steuerung Angreifer");
    CreateIcon(1,85,146,150,"Steuerung Verteidiger");
    CreateIcon(2,85,154,150,"Standardsteuerung");
    CreateIcon(3,85,162,150,"Zur\201ck zum Hauptmen\201");
    switch(EIcIncom(0))
      {
      case -1: eflag=1;      break;
      case  0: SetCon(0);    break;
      case  1: SetCon(1);    break;
      case  2: DefConfig(0); break;
      case  3: eflag=1;      break;
      }
    }
  while (!eflag);
  }

// Port: IsCTVoice and CheckCTVPath searched for the Sound Blaster driver
// CT-VOICE.DRV, which is not needed any more.

void SoundSet(void)
  {
  // Port: no Sound Blaster driver, IRQ and port address to set up any more
  DrawWindowT(100,50,220,150,"Soundkonfiguration");
  ClearIcons();
  DLSOut("Digitalisierte Soundeffekte",105,115,WT1,0);
  CreateIcon(0,110,140,100,"Zur\201ck zum Hauptmen\201");
  CreateFlag(0,110,67,&conf.sfxa,"Soundeffekte an");
  EIcIncom(0);
  }

BYTE MainPrg()
  {
  BYTE eflag=0;
  DLClPage();
  Message("RedWolf Design|CLONK 2 Debakel|SETUP 1.0|(C) October 1994 by M.Bender");
  do
    switch(FormMenu("Hauptmen\201","Tastatursteuerung|Soundkonfiguration|Speichern und beenden|Nicht speichern und beenden|Speichern und DEBAKEL laden",0))
      {
      case -1: eflag=2;     break;
      case  0: RedefKeys(); break;
      case  1: SoundSet();  break;
      case  2: eflag=1;     break;
      case  3: eflag=2;     break;
      case  4: eflag=3;     break;
      }
  while (!eflag);
  return eflag;
  }

#include <SDL_main.h> // Port: on Windows, SDL2main starts the program at main

int main(int, char **) // Port: int main
  {
  BYTE mainret;
  if (InitSVI(1))
    {
    if (!LoadConfig()) DefConfig(1);
    mainret=MainPrg();
    CloseSVI();
    if ((mainret==1) || (mainret==3))
      if (!SaveConfig()) cprintf("DEBAKEL.CFG konnte nicht gespeichert werden!\n\r");
    if (mainret==3) if (!DLRunProgram("debakel")) cprintf("Konnte DEBAKEL.EXE nicht laden.\r\n"); // Port: was execl
    }
  else
    cprintf("RedWolf-D CLONK 2 Debakel SETUP l\204uft nur unter VGA.");
  }