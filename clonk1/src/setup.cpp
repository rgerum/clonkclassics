/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* This is the setup program for Clonk 1.0 */

/* This is purely nostalgic. Use at your own risk. No support. */

/* Ported to modern systems (SDL2) in 2026. Sound Blaster setup is gone:
   sound now works without a driver, so only the on/off switch is left.
   Changes to this file are marked with "Port:". */

//------------------------ Standard Headers ---------------------------------

#include <stdio.h>
#include <math.h>
#include <string>
#ifdef _WIN32
#include <process.h>
#else
#include <unistd.h>
#endif

//---- Utility Headers (rewritten for SDL2, see dl/dl.h) --------------------

#include "dl/dl.h"
#include <SDL.h>

//-------------------------- Type definitions --------------------------------

#pragma pack(push,1) // Port: keep the 30 byte CLONK.CFG layout of the DOS version
typedef struct { BYTE id[3];
		 char kcom[18];
		 DWRD regd;
		 BYTE sfxa;
		 WORD sirq,sprt;
	       } CNFGTYPE;
#pragma pack(pop)
static_assert(sizeof(CNFGTYPE)==30,"CLONK.CFG layout");

//-------------------------- Global variables --------------------------------

CNFGTYPE conf;
char ctvpath[256];

static const char *kcdef[9]={"Captain move left","Captain stop","Captain move right",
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
  DLLocalizeKeys(conf.kcom); // Port: same key positions on non-German keyboards
  if (setall)
    {
    conf.regd=0;
    conf.sfxa=1; // Port: sound on by default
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
    conf.kcom[cnt+9*plr]=0;
  for (cnt=0; cnt<9; cnt++)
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
      while (!Inside((BYTE) cn,30,128)); (void) xn;
      conf.kcom[cnt+9*plr]=cn;
      for (cnt2=0; cnt2<18; cnt2++)
	if ((conf.kcom[cnt2]==cn) && (cnt2!=cnt+9*plr))
	  conf.kcom[cnt+9*plr]=0;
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

void SoundSet(void) // Port: no CT-VOICE.DRV, port or IRQ to set up any more
  {
  DrawWindowT(100,70,220,130,"Sound Setup");
  DLSOut("Digitized sound effects",105,100,WT1,0);
  ClearIcons();
  CreateIcon(0,110,115,100,"Return to main menu",0);
  CreateFlag(0,110,85,&conf.sfxa,90,"Sound effects on");
  EIcIncom(0);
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
  int fhnd;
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

void RunClonk(void) // Port: replaces execl("CLONK.EXE")
  {
  std::string game;
  if (char *base=SDL_GetBasePath()) { game=base; SDL_free(base); }
#ifdef _WIN32
  game+="clonk.exe";
  _execl(game.c_str(),game.c_str(),(char*) NULL);
#else
  game+="clonk";
  execl(game.c_str(),game.c_str(),(char*) NULL);
#endif
  printf("Error executing %s\n",game.c_str());
  }

#include <SDL_main.h> // Port: on Windows, SDL2main starts the program at main

int main(int argc, char **argv) // Port: was void main(void)
  {
  BYTE mainret;
  (void) argc; (void) argv;
  InitMouse();
  if (IsVGA())
    {
    InitVGA();
    DefColors();
    if (!LoadConfig()) DefConfig(1);
    mainret=MainPrg();
    CloseVGA();
    if ((mainret==1) || (mainret==3))
      if (!SaveConfig()) printf("Error: Cannot create CLONK.CFG\n");
    if (mainret==3) RunClonk();
    }
  else
    printf("VGA card not installed!\n");
  return 0;
  }
