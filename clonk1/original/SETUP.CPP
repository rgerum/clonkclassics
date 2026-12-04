/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* This is the setup program for Clonk 1.0 */

/* This is purely nostalgic. Use at your own risk. No support. */

//------------------------ Standard Headers ---------------------------------

#include <dos.h>
#include <conio.h>
#include <stdio.h>
#include <math.h>
#include <process.h>

//---- Utility Headers - Warning: probably mismatched versions! -------------

#include "standard.h"
#include "vgadac.h"
#include "vgacon.h"
#include "vgafont.h"
#include "vgamouse.h"
#include "vgagraph.h"
#include "vgaicon.h"

//-------------------------- Type definitions --------------------------------

typedef struct { BYTE id[3];
		 char kcom[18];
		 DWRD regd;
		 BYTE sfxa;
		 WORD sirq,sprt;
	       } CNFGTYPE;

//-------------------------- Global variables --------------------------------

CNFGTYPE conf;
char ctvpath[256];

static char *kcdef[9]={"Captain move left","Captain stop","Captain move right",
		       "Crew move left","Crew stop and gather","Crew move right",
		       "Jump (All Clonks)","Throw (All Clonks)","Dig (Captain)"};

//------------------------- Program functions --------------------------------

void DefConfig(BYTE setall)
  {
  conf.id[0]='C'; conf.id[1]='F'; conf.id[2]='G';
  conf.kcom[0]=121; conf.kcom[1]=120; conf.kcom[2]=99;
  conf.kcom[3]=97;  conf.kcom[4]=115; conf.kcom[5]=100;
  conf.kcom[6]=113; conf.kcom[7]=119; conf.kcom[8]=101;
  conf.kcom[9]=49;  conf.kcom[10]=50; conf.kcom[11]=51;
  conf.kcom[12]=52; conf.kcom[13]=53; conf.kcom[14]=54;
  conf.kcom[15]=55; conf.kcom[16]=56; conf.kcom[17]=57;
  if (setall)
    {
    conf.regd=0;
    conf.sfxa=0;
    conf.sirq=5;
    conf.sprt=220;
    ctvpath[0]=0;
    }
  }

void SetCon(BYTE plr)
  {
  int cnt,cnt2;
  char ostr[100],cn,xn;
  DrawWindow(60,50,260,134);
  sprintf(ostr,"Keyboard controls for player %d",plr+1);
  DLSOutF(ostr,160,55,WT1,0,1);
  DLSOut("Please enter new keyboard commands:",65,65,WT1,0);
  for (cnt=0; cnt<9; cnt++)
    conf.kcom[cnt+9*plr]=NULL;
  for (cnt=0; cnt<9; cnt++)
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
      conf.kcom[cnt+9*plr]=cn;
      for (cnt2=0; cnt2<18; cnt2++)
	if ((conf.kcom[cnt2]==cn) && (cnt2!=cnt+9*plr))
	  conf.kcom[cnt+9*plr]=NULL;
      }
    while (!conf.kcom[cnt+9*plr]);
    if (LIValidCh(conf.kcom[cnt+9*plr])) sprintf(ostr,"%c",conf.kcom[cnt+9*plr]);
    else sprintf(ostr,"CHR %d",conf.kcom[cnt+9*plr]);
    DLSOutF(ostr,165,75+6*cnt,WT1,0,1);
    }
  }

void RedefKeys(void)
  {
  int cnt;
  char ostr[10];
  BYTE eflag=0;
  do
    {
    DrawWindowT(50,35,270,173,"Redefine keyboard controls");
    DLSOut("Command    Player 1     Player 2",112,60,WT1,0);
    for (cnt=0; cnt<9; cnt++)
      {
      DLSOutF(kcdef[cnt],140,70+6*cnt,WT1,0,2);
      if (LIValidCh(conf.kcom[cnt])) sprintf(ostr,"%c",conf.kcom[cnt]);
      else sprintf(ostr,"CHR %d",conf.kcom[cnt]);
      DLSOutF(ostr,172,70+6*cnt,WT1,0,1);
      if (LIValidCh(conf.kcom[cnt+9])) sprintf(ostr,"%c",conf.kcom[cnt+9]);
      else sprintf(ostr,"CHR %d",conf.kcom[cnt+9]);
      DLSOutF(ostr,224,70+6*cnt,WT1,0,1);
      }
    DLSOut("Commands Jump and Dig are not available in all rounds.",54,128,WT1,0);
    ClearIcons();
    CreateIcon(0,55,138,210,"Redefine controls for player 1",0);
    CreateIcon(1,55,146,210,"Redefine controls for player 2",0);
    CreateIcon(2,55,154,210,"Set all controls to default",0);
    CreateIcon(3,55,162,210,"Return to main menu",0);
    switch(IcIncom(0))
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
  if (IsCTVoice(ctvpath)) { DOSClose(fhnd); return; }
  DLSCopy("C:\\SB\\VOXKIT\\CT-VOICE.DRV",ctvpath,256);
  if (IsCTVoice(ctvpath)) { DOSClose(fhnd); return; }
  DLSCopy("C:\\SBPRO\\DRV\\CT-VOICE.DRV",ctvpath,256);
  if (IsCTVoice(ctvpath)) { DOSClose(fhnd); return; }
  ctvpath[0]=0;
  Message("Setup was unable to locate CT-VOICE.DRV on your system.|This driver comes with any Sound Blaster or compatible sound card|and is needed for the sound effects during the game.");
  do
    {
    LineInput("Please specify path and filename of your CT-VOICE.DRV:",ctvpath,75);
    if (ctvpath[0])
      {
      if (IsCTVoice(ctvpath)) { DOSClose(fhnd); return; }
      else Message("The file given by you could not be found|or is not a CT-VOICE driver.");
      }
    }
  while (ctvpath[0]);
  Message("Sound effects will not be available.|See CLONK.DOC for more details on how|to find your CT-VOICE driver.");
  conf.sfxa=0;
  }

void SoundSet(void)
  {
  char ostr[256];
  CheckCTVPath();
  if (!ctvpath[0]) return;
  sprintf(ostr,"CT-VOICE.DRV was located at:|%s",ctvpath); Message(ostr);
  DrawWindowT(100,50,220,150,"Sound Setup");
  DLSOut("Digitized sound effects are",105,115,WT1,0);
  DLSOut("available for Sound Blaster",105,121,WT1,0);
  DLSOut("and compatible cards.",105,127,WT1,0);
  ClearIcons();
  CreateIcon(0,110,140,100,"Return to main menu",0);
  CreateFlag(0,110,67,&conf.sfxa,90,"Sound effects on");
  CreateValB(0,110,77,1,7,1,(int *) &conf.sirq,"Sound card IRQ");
  CreateValB(1,110,95,210,280,10,(int *) &conf.sprt,"Sound card port address");
  EIcIncom(0);
  }

BYTE LoadConfig(void)
  {
  int fhnd;
  WORD fcnt;
  if (!DOSOpen("CLONK.CFG",&fhnd)) return 0;
  if (!DOSRead(fhnd,&conf,30)) { DOSClose(fhnd); return 0; }
  if (_dos_read(fhnd,ctvpath,255,&fcnt)!=0) { DOSClose(fhnd); ctvpath[0]=0; return 0; }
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

BYTE MainPrg()
  {
  BYTE eflag=0;
  Message("DynaLogic/298!||CLONK Setup 1.0||(C) April 1994 by M.Bender|");
  do
    switch(FormMenu("Please choose option:","Redefine keyboard controls|Sound setup|Save configuration and quit setup|Quit setup without saving configuration|Save configuration and play CLONK",0))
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
  InitMouse();
  if (IsVGA())
    {
    InitVGA();
    DefColors();
    if (!LoadConfig()) DefConfig(1);
    mainret=MainPrg();
    CloseVGA();
    if ((mainret==1) || (mainret==3))
      if (!SaveConfig()) cprintf("Error: Cannot create CLONK.CFG\n\rMake sure your disk is not write-protected. Then run SETUP again.\n\r");
    if (mainret==3) if (execl("CLONK.EXE",NULL)==-1) cprintf("Error executing CLONK.EXE\r\n");
    }
  else
    cprintf("VGA card not installed!");
  }