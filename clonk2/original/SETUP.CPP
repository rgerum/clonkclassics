/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 2.0 Debakel Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

#include <dos.h>
#include <conio.h>
#include <stdio.h>
#include <process.h>

#include <stdvga.h>
#include <svi.h>

#include "debconf.h"

//-------------------------- Global variables --------------------------------

static char *kcdef[10]={"Captain nach links","Captain anhalten","Captain nach rechts",
			"Mannschaft nach links","Mannschaft anhalten","Mannschaft nach rechts",
			"Springen (alle)","Werfen (alle)","Graben (Captain)","RÅckzug"};

//------------------------- Program functions --------------------------------

void SetCon(BYTE plr)
  {
  int cnt,cnt2;
  char ostr[100],cn,xn;
  DrawWindowT(55,50,265,144,plr ? "Verteidiger" : "Angreifer");
  DLSOut("Bitte neue Tastenkommandos eingeben:",65,65,WT1,0);
  for (cnt=0; cnt<10; cnt++) conf.kcom[cnt+10*plr]=NULL;
  for (cnt=0; cnt<10; cnt++)
    {
    sprintf(ostr,"%s:",kcdef[cnt]);
    DLSOutF(ostr,150,75+6*cnt,WT1,0,2);
    do
      {
      do
	{
	cn=xn=NULL;
	cn=getch();
	if (!cn) xn=getch();
	}
      while (!Inside(cn,30,128));
      conf.kcom[cnt+10*plr]=cn;
      for (cnt2=0; cnt2<20; cnt2++)
	if ((conf.kcom[cnt2]==cn) && (cnt2!=cnt+10*plr))
	  conf.kcom[cnt+10*plr]=NULL;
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
    CreateIcon(3,85,162,150,"ZurÅck zum HauptmenÅ");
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

BYTE IsCTVoice(char *fname)
  {
  int fhnd;
  BYTE fbuf[12];
  if (!DOSOpen(fname,&fhnd)) return 0;
  if (!DOSRead(fhnd,fbuf,11)) { DOSClose(fhnd); return 0; }
  DOSClose(fhnd);
  fbuf[12]=0;
  if (!DLSEqual(&fbuf[3],"CT-VOICE")) return 0;
  return 1;
  }

void CheckCTVPath(void)
  {
  int fhnd;
  char ctpath[256];
  if (IsCTVoice(ctvpath)) { DOSClose(fhnd); return; }
  DLSCopy("C:\\SB\\VOXKIT\\CT-VOICE.DRV",ctvpath,256);
  if (IsCTVoice(ctvpath)) { DOSClose(fhnd); return; }
  DLSCopy("C:\\SBPRO\\DRV\\CT-VOICE.DRV",ctvpath,256);
  if (IsCTVoice(ctvpath)) { DOSClose(fhnd); return; }
  ctvpath[0]=0;
  if (!Confirm("SETUP kann die Datei CT-VOICE.DRV nicht auf ihrem System finden.|Bitte geben Sie den genauen Pfad und Dateinamen an.")) return;
  DLSCopy("C:\\CT-VOICE.DRV",ctpath,255);
  do
    {
    if (!FileSelect("CT-VOICE.DRV",ctpath,ctvpath) || !ctvpath[0]) { ctvpath[0]=0; return; }
    if (IsCTVoice(ctvpath)) { DOSClose(fhnd); return; }
    else Message("Die angegebene Datei existiert nicht|oder ist kein CT-VOICE Treiber.");
    }
  while (ctvpath[0]);
  Message("Soundeffekte Åber DMA nicht verfÅgbar.|Siehe CLONK2.DOC fÅr mehr Information.");
  conf.sfxa=0;
  }

void SoundSet(void)
  {
  char ostr[256];
  Message("FÅr die SoundunterstÅtzung Åber DMA|wird der Kartentreiber CT-VOICE.DRV benîtitgt.");
  CheckCTVPath();
  if (!ctvpath[0]) return;
  sprintf(ostr,"CT-VOICE.DRV wurde im Verzeichnis|%s gefunden.",ctvpath);
  Message(ostr);
  DrawWindowT(100,50,220,150,"Soundkonfiguration");
  ClearIcons();
  DLSOut("Digitalisierte Soundeffekte",105,115,WT1,0);
  DLSOut("sind fÅr Sound Blaster und",105,121,WT1,0);
  DLSOut("kompatible Karten erhÑltlich",105,127,WT1,0);
  CreateIcon(0,110,140,100,"ZurÅck zum HauptmenÅ");
  CreateFlag(0,110,67,&conf.sfxa,"Soundeffekte an");
  CreateValB(0,110,83,1,7,1,(int *) &conf.sirq,"IRQ");
  CreateValB(1,180,83,210,280,10,(int *) &conf.sprt,"Port Adresse");
  EIcIncom(0);
  }

BYTE MainPrg()
  {
  BYTE eflag=0;
  DLClPage();
  Message("RedWolf Design|CLONK 2 Debakel|SETUP 1.0|(C) October 1994 by M.Bender");
  do
    switch(FormMenu("HauptmenÅ","Tastatursteuerung|Soundkonfiguration|Speichern und beenden|Nicht speichern und beenden|Speichern und DEBAKEL laden",0))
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

void main(void)
  {
  BYTE mainret;
  if (InitSVI(1))
    {
    if (!LoadConfig()) DefConfig(1);
    mainret=MainPrg();
    CloseSVI();
    if ((mainret==1) || (mainret==3))
      if (!SaveConfig()) cprintf("DEBAKEL.CFG konnte nicht gespeichert werden!\n\r");
    if (mainret==3) if (execl("DEBAKEL.EXE",NULL)==-1) cprintf("Konnte DEBAKEL.EXE nicht laden.\r\n");
    }
  else
    cprintf("RedWolf-D CLONK 2 Debakel SETUP lÑuft nur unter VGA.");
  }