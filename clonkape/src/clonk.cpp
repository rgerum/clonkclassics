/* Clonk A.P.E. (Advanced Players Edition), RedWolf Design 1995 */

/* CLONK.CPP: configuration, player log, roster, sessions, round settings,
   scores, options and main.

   Reconstructed from the CLONK.EXE of the freeware release (overlay
   segment 271b). Function and global variable names are from the debug
   symbol table; local names are made up. Changes for the port are marked
   with "Port:". */

#include <stdio.h>
#include <string.h>

#include "clonk.h"

//------------------------------ Constants -----------------------------------

const int MaxPlayer=20;
const int MaxRankName=40;
const int MaxTutorial=8;

//--------------------------- Type Definitions -------------------------------

#pragma pack(push,1) // Port: keep the 42 byte entries of CLONK.LOG
typedef struct { char name[19];   // +00
                 char quote[16];  // +13
                 BYTE rank;       // +23
                 BYTE color;      // +24 0 red 1 blue 2 green 3 yellow
                 BYTE side;       // +25 preferred side, 0 left 1 right
                 WORD score;      // +26
                 WORD rounds;     // +28
               } PLAYERTYPE;
#pragma pack(pop)
static_assert(sizeof(PLAYERTYPE)==42,"CLONK.LOG layout");

typedef struct { const char *name;
                 int clonks,rain,lightning,comet,monsters,wipfs;
                 BYTE winter,cat,car,castle;
               } TUTORIALTYPE;

//--------------------------- Global Variables -------------------------------

const char *DefQuote[9]={"Yeah!","Clonk is cool!","Me? No way!","Sure, baby!",
                         "It was great!","No comment.","Yahoo!","N\224.","Mirdochegal."};

const char *KCDef[10]={"Captain move left","Captain stop","Captain move right",
                       "Crew move left","Crew stop","Crew move right",
                       "Jump (all)","Throw (all)","Dig (Captain)","Retreat"};

const char *ModeName[5]={"Tutorial","Melee","Gold Mine","Monsterkill","Wipf rescue"};

BYTE TutoDone[MaxTutorial];

static TUTORIALTYPE Tutorial[MaxTutorial]={
  { "The captain",              0,   0,0,0,0,0, 0,0,0,0 },
  { "The crew",                 6,   0,0,0,0,0, 0,0,0,0 },
  { "A castle and a catapult", 10,   0,0,0,0,0, 0,1,0,3 },
  { "Some gold",                5,   0,0,0,0,0, 0,0,1,0 },
  { "Then the rain fell",       8,3000,1,1,0,0, 0,0,1,0 },
  { "Merry christmas",          5,5000,4,4,0,0, 1,1,1,0 },
  { "Monster attack",          10,   0,0,4,1,0, 0,0,0,3 },
  { "What's a wipf?",           0,   0,2,5,0,5, 0,0,1,0 } };

char RankName[MaxRankName][11];
PLAYERTYPE Players[MaxPlayer];
BSSTATUS DBSA;
PREFTYPE DBSP;
char OSTR[500];
BYTE CPGE=0;
BYTE CustomAGCOk=0;
CNFGTYPE Conf;

static PLAYERTYPE WorldPlayer={"WORLD","NOQUOTE",0,0,0,0,0};

static const char *DefRankName[19]={"Novice","D\224del","Wipfel","Goofy","Supergoof",
                                    "Smuffle","Clumsi","Humpdi","Dumpdi","Zocker","Bonzo",
                                    "Hagibaki","Gonzo","Hero","Superhero","Terminator",
                                    "Chef","Meister","Winner"};

static const char *Password="SAVEAWIPF-APE"; // Port: stored reversed and shifted in the original

// Port: the game is free now and starts registered. With --shareware it
// behaves like the 1995 shareware version until the password is entered.
static BYTE Shareware=0;

//---------------------- Port: CLONK.CFG serialization -----------------------

// Port: DBSA (66 bytes) and DBSP (10 bytes) are saved in the layout of
// the 16 bit original.

static BYTE EmptyName[2][1];

static void PutB(BYTE *&ptr, int val) { *ptr++=(BYTE) val; }
static void PutW(BYTE *&ptr, int val) { *ptr++=(BYTE) val; *ptr++=(BYTE) (val>>8); }
static BYTE GetB(const BYTE *&ptr) { return *ptr++; }
static int  GetW(const BYTE *&ptr) { int val=(short) (ptr[0] | (ptr[1]<<8)); ptr+=2; return val; }

static void PackBSA(BSSTATUS &bsa, BYTE *buf)
  {
  BYTE *ptr=buf;
  PutB(ptr,bsa.mode); PutB(ptr,bsa.aborted); PutW(ptr,bsa.round); PutW(ptr,bsa.playtime);
  PutW(ptr,0); PutW(ptr,0); PutW(ptr,0); PutW(ptr,0); // name pointers
  PutB(ptr,bsa.col1); PutB(ptr,bsa.col2);
  PutW(ptr,bsa.cstr1); PutW(ptr,bsa.cstr2); PutW(ptr,bsa.clonks1); PutW(ptr,bsa.clonks2);
  PutW(ptr,bsa.gain1); PutW(ptr,bsa.gain2); PutW(ptr,bsa.sh1); PutW(ptr,bsa.sh2);
  PutW(ptr,bsa.rain); PutW(ptr,bsa.lightning); PutW(ptr,bsa.comet);
  PutW(ptr,bsa.trees); PutW(ptr,bsa.rocks); PutW(ptr,bsa.gold); PutW(ptr,bsa.flint);
  PutW(ptr,bsa.zapnests); PutW(ptr,bsa.zupnests); PutW(ptr,bsa.loam); PutW(ptr,bsa.w34);
  PutW(ptr,bsa.monsters); PutW(ptr,bsa.wipfs);
  PutB(ptr,bsa.winter); PutB(ptr,bsa.cavewipfs); PutB(ptr,bsa.cat1); PutB(ptr,bsa.cat2);
  PutB(ptr,bsa.car1); PutB(ptr,bsa.car2); PutB(ptr,bsa.castle1); PutB(ptr,bsa.castle2);
  }

static void UnpackBSA(BSSTATUS &bsa, const BYTE *buf)
  {
  const BYTE *ptr=buf;
  memset(&bsa,0,sizeof(bsa));
  bsa.mode=GetB(ptr); bsa.aborted=GetB(ptr); bsa.round=GetW(ptr); bsa.playtime=GetW(ptr);
  ptr+=8; bsa.pn1=(char*) EmptyName[0]; bsa.pn2=(char*) EmptyName[1];
  bsa.col1=GetB(ptr); bsa.col2=GetB(ptr);
  bsa.cstr1=GetW(ptr); bsa.cstr2=GetW(ptr); bsa.clonks1=GetW(ptr); bsa.clonks2=GetW(ptr);
  bsa.gain1=GetW(ptr); bsa.gain2=GetW(ptr); bsa.sh1=GetW(ptr); bsa.sh2=GetW(ptr);
  bsa.rain=GetW(ptr); bsa.lightning=GetW(ptr); bsa.comet=GetW(ptr);
  bsa.trees=GetW(ptr); bsa.rocks=GetW(ptr); bsa.gold=GetW(ptr); bsa.flint=GetW(ptr);
  bsa.zapnests=GetW(ptr); bsa.zupnests=GetW(ptr); bsa.loam=GetW(ptr); bsa.w34=GetW(ptr);
  bsa.monsters=GetW(ptr); bsa.wipfs=GetW(ptr);
  bsa.winter=GetB(ptr); bsa.cavewipfs=GetB(ptr); bsa.cat1=GetB(ptr); bsa.cat2=GetB(ptr);
  bsa.car1=GetB(ptr); bsa.car2=GetB(ptr); bsa.castle1=GetB(ptr); bsa.castle2=GetB(ptr);
  }

static void PackBSP(PREFTYPE &bsp, BYTE *buf)
  {
  BYTE *ptr=buf;
  PutW(ptr,bsp.exprad); PutW(ptr,bsp.wipfjump); PutW(ptr,bsp.bridgelen);
  PutB(ptr,bsp.smoke); PutB(ptr,bsp.caploadind); PutW(ptr,bsp.speed);
  }

static void UnpackBSP(PREFTYPE &bsp, const BYTE *buf)
  {
  const BYTE *ptr=buf;
  bsp.exprad=GetW(ptr); bsp.wipfjump=GetW(ptr); bsp.bridgelen=GetW(ptr);
  bsp.smoke=GetB(ptr); bsp.caploadind=GetB(ptr); bsp.speed=GetW(ptr);
  }

// The default round settings and preferences (2729:4dcd and 2729:4e0f).
static const BYTE DefBSA[66]={
  0x00,0x00,0x00,0x00,0x00,0x00,0x2c,0x50,0x29,0x17,0x2d,0x50,0x29,0x17,0x01,0x00,
  0x64,0x00,0x64,0x00,0x0a,0x00,0x0a,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x04,0x00,0x0a,0x00,0x1e,0x00,0x00,0x00,0x14,0x00,0x00,0x00,
  0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x01,0x00,0x00,
  0x00,0x00 };
static const BYTE DefBSP[10]={ 0x0c,0x00,0x0f,0x00,0x0a,0x00,0x01,0x00,0x0a,0x00 };

//----------------------------- Configuration --------------------------------

void DefConfig(BYTE keysonly)
  {
  Conf.id[0]='C'; Conf.id[1]='F'; Conf.id[2]='G';
  Conf.kcom[0]='y';  Conf.kcom[1]='x';  Conf.kcom[2]='c';
  Conf.kcom[3]='a';  Conf.kcom[4]='s';  Conf.kcom[5]='d';
  Conf.kcom[6]='q';  Conf.kcom[7]='w';  Conf.kcom[8]='e';
  Conf.kcom[9]=27;
  Conf.kcom[10]='1'; Conf.kcom[11]='2'; Conf.kcom[12]='3';
  Conf.kcom[13]='4'; Conf.kcom[14]='5'; Conf.kcom[15]='6';
  Conf.kcom[16]='7'; Conf.kcom[17]='8'; Conf.kcom[18]='9';
  Conf.kcom[19]='-';
  DLLocalizeKeys(Conf.kcom); // Port: same key positions on non-German keyboards
  if (!keysonly)
    {
    Conf.sfxa=1; // Port: was 0, sound works without any setup now
    // Port: AutodetectBlaster read the BLASTER environment variable
    // ("SoundBlaster variables autodetected."). The values are not used.
    Conf.sprt=0x220; Conf.sirq=5; Conf.sbpath[0]=0;
    UnpackBSA(DBSA,DefBSA);
    UnpackBSP(DBSP,DefBSP);
    Conf.regd2=0; Conf.regd1=0;
    ZeroMem(TutoDone,MaxTutorial);
    }
  }

BYTE LoadConfig(void)
  {
  BYTE buf[66];
  int fhnd;
  if (!DOSOpen("CLONK.CFG",&fhnd)) return 0;
  if (!DOSRead(fhnd,&Conf,63)) { DOSClose(fhnd); return 0; }
  if (!DOSRead(fhnd,buf,66)) { DOSClose(fhnd); return 0; }
  UnpackBSA(DBSA,buf);
  if (!DOSRead(fhnd,buf,10)) { DOSClose(fhnd); return 0; }
  UnpackBSP(DBSP,buf);
  if (!DOSRead(fhnd,TutoDone,8)) { DOSClose(fhnd); return 0; }
  DOSClose(fhnd);
  if (!DLSEqual((char*) Conf.id,"CFG")) return 0;
  return 1;
  }

BYTE SaveConfig(void)
  {
  BYTE buf[66];
  int fhnd;
  if (!DOSCreate("CLONK.CFG",&fhnd)) return 0;
  if (!DOSWrite(fhnd,&Conf,63)) { DOSClose(fhnd); return 0; }
  PackBSA(DBSA,buf);
  if (!DOSWrite(fhnd,buf,66)) { DOSClose(fhnd); return 0; }
  PackBSP(DBSP,buf);
  if (!DOSWrite(fhnd,buf,10)) { DOSClose(fhnd); return 0; }
  if (!DOSWrite(fhnd,TutoDone,8)) { DOSClose(fhnd); return 0; }
  DOSClose(fhnd);
  return 1;
  }

//--------------------------- Keyboard Controls ------------------------------

void SetCon(BYTE plr)
  {
  char ostr[100];
  int cnt,cnt2;
  char inc,exinc;
  DrawWindowT(55,50,265,144,plr ? "Right Player" : "Left Player");
  SOut("Enter new keyboard commands:",65,65,WT1,-1,0);
  for (cnt=0; cnt<10; cnt++) Conf.kcom[plr*10+cnt]=0;
  for (cnt=0; cnt<9; cnt++)
    {
    sprintf(ostr,"%s:",KCDef[cnt]);
    SOut(ostr,150,75+6*cnt,WT1,-1,2);
    do
      {
      do
        {
        inc=exinc=0;
        inc=getch(); if (!inc) exinc=getch();
        }
      while (!Inside(inc,30,128));
      Conf.kcom[plr*10+cnt]=inc;
      for (cnt2=0; cnt2<20; cnt2++)
        if ((Conf.kcom[cnt2]==inc) && (plr*10+cnt!=cnt2))
          Conf.kcom[plr*10+cnt]=0;
      }
    while (!Conf.kcom[plr*10+cnt]);
    if (!COut(Conf.kcom[plr*10+cnt],163,75+6*cnt,WT1,-1))
      {
      sprintf(ostr,"CHR %d",Conf.kcom[plr*10+cnt]);
      SOut(ostr,165,75+6*cnt,WT1,-1,1);
      }
    }
  exinc++;
  }

void RedefKeys(void)
  {
  int cnt;
  BYTE fin=0;
  do
    {
    HelpIndex="#KEYBOARD CONTROLS";
    DrawWindowT(50,45,270,173,"Redefine keyboard control");
    SOut(" Command  Left Player  Right Player",110,60,WT1,-1,0);
    for (cnt=0; cnt<9; cnt++)
      {
      SOut(KCDef[cnt],140,70+6*cnt,WT1,-1,2);
      if (!COut(Conf.kcom[cnt],170,70+6*cnt,WT1,-1))
        {
        sprintf(OSTR,"CHR %d",Conf.kcom[cnt]);
        SOut(OSTR,172,70+6*cnt,WT1,-1,1);
        }
      if (!COut(Conf.kcom[10+cnt],222,70+6*cnt,WT1,-1))
        {
        sprintf(OSTR,"CHR %d",Conf.kcom[10+cnt]);
        SOut(OSTR,224,70+6*cnt,WT1,-1,1);
        }
      }
    ClearIcons();
    CreateIcon(0,100,138,120,"Edit left player");
    CreateIcon(1,100,146,120,"Edit right player");
    CreateIcon(2,100,154,120,"Reset to standard");
    CreateIcon(3,100,162,120,"Return to options menu");
    switch (EIcIncom(0))
      {
      case -1: fin=1; break;
      case 0: SetCon(0); break;
      case 1: SetCon(1); break;
      case 2: DefConfig(1); break;
      case 3: fin=1; break;
      }
    }
  while (!fin);
  }

//----------------------------- Registration ---------------------------------

BYTE Registered(void)
  {
  if (!Shareware) return 1; // Port
  if ((Conf.regd2==0x8596) && (Conf.regd1==0x5562)) return 1;
  return 0;
  }

BYTE EnterPassword(void)
  {
  OSTR[0]=0;
  if (LineInput("Enter password:",OSTR,20))
    if (OSTR[0])
      {
      Capitalize(OSTR);
      if ((DLSLen(OSTR)==13) && DLSEqual(OSTR,Password))
        {
        Conf.regd2=0x8596; Conf.regd1=0x5562;
        Message("Thank you for registering!");
        return 1;
        }
      Message("Nice try. How about registering?");
      }
  return 0;
  }

BYTE RegCheck(void)
  {
  HelpIndex="#ADDITIONAL FEATURES";
  if (Registered()) return 1;
  sprintf(OSTR,"Sorry, this feature is available in|the registered version only!|\200%c(Press F1 for detailed information)\200%c|Enter password now?",WB2,WT1);
  if (Decision(OSTR))
    if (EnterPassword()) return 1;
  return 0;
  }

//------------------------------- Player Log ---------------------------------

BYTE SetPlayer(PLAYERTYPE *plr)
  {
  int rval;
  if (!LineInput("Name:",plr->name,18) || !plr->name[0]) return 0;
  if ((rval=FormMenu("Color:","Red|Blue|Green|Yellow",plr->color))==-1) return 0;
  plr->color=rval;
  if ((rval=FormAlert("Preferred side:","Left|Right",plr->side))==-1) return 0;
  plr->side=rval;
  return 1;
  }

void NewPlayer(PLAYERTYPE *plr)
  {
  int cnt;
  for (cnt=0; plr[cnt].name[0] && (cnt<MaxPlayer); cnt++);
  if (cnt<MaxPlayer)
    {
    plr[cnt].name[0]=0;
    plr[cnt].rank=0;
    plr[cnt].score=0;
    plr[cnt].color=0;
    plr[cnt].side=0;
    plr[cnt].rounds=0;
    plr[cnt].quote[0]=0;
    if (!SetPlayer(&plr[cnt])) plr[cnt].name[0]=0;
    }
  else
    Message("Sorry, player log full");
  }

void DeletePlayer(PLAYERTYPE *plr, int pnum)
  {
  int cnt;
  sprintf(OSTR,"Delete player %s?",plr[pnum].name);
  if (Confirm(OSTR))
    {
    for (cnt=pnum; cnt<MaxPlayer-1; cnt++) plr[cnt]=plr[cnt+1];
    plr[MaxPlayer-1].name[0]=0;
    }
  }

void EditPlayer(PLAYERTYPE *plr, int pnum)
  {
  PLAYERTYPE backup=plr[pnum];
  if (!SetPlayer(&plr[pnum])) plr[pnum]=backup;
  }

void InitPLog(PLAYERTYPE *plr)
  {
  int cnt;
  for (cnt=0; cnt<MaxPlayer; cnt++) plr[cnt].name[0]=0;
  plr[0]=WorldPlayer;
  }

BYTE LoadPLog(PLAYERTYPE *plr)
  {
  int fhnd,cnt;
  BYTE pnum,rnum;
  InitPLog(plr);
  for (cnt=0; cnt<MaxRankName; cnt++)
    if (cnt<19) DLSCopy(DefRankName[cnt],RankName[cnt],10);
    else RankName[cnt][0]=0;
  if (!DOSOpen("CLONK.LOG",&fhnd)) return 0;
  if (!DOSRead(fhnd,&pnum,1)) { DOSClose(fhnd); return 0; }
  pnum=Min(pnum,MaxPlayer); // Port: guard the array
  if (!DOSRead(fhnd,plr,pnum*sizeof(PLAYERTYPE))) { DOSClose(fhnd); return 0; }
  if (!DOSRead(fhnd,&rnum,1)) { DOSClose(fhnd); return 0; }
  rnum=Min(rnum,MaxRankName); // Port: guard the array
  if (!DOSRead(fhnd,RankName,rnum*11)) { DOSClose(fhnd); return 0; }
  DOSClose(fhnd);
  return 1;
  }

BYTE SavePLog(PLAYERTYPE *plr)
  {
  int fhnd;
  BYTE pnum=0,rnum=0;
  if (!DOSCreate("CLONK.LOG",&fhnd)) return 0;
  while ((pnum<MaxPlayer) && plr[pnum].name[0]) pnum++; // Port: index check first
  if (!DOSWrite(fhnd,&pnum,1)) { DOSClose(fhnd); return 0; }
  if (!DOSWrite(fhnd,plr,pnum*sizeof(PLAYERTYPE))) { DOSClose(fhnd); return 0; }
  while ((rnum<MaxRankName) && RankName[rnum][0]) rnum++;
  if (!DOSWrite(fhnd,&rnum,1)) { DOSClose(fhnd); return 0; }
  if (!DOSWrite(fhnd,RankName,rnum*11)) { DOSClose(fhnd); return 0; }
  DOSClose(fhnd);
  return 1;
  }

//-------------------------------- Scores ------------------------------------

int Difficulty(BSSTATUS &bsa)
  {
  int diff=0;
  diff-=Max(bsa.clonks1,bsa.clonks2);
  diff+=bsa.rain/1000;
  diff+=bsa.lightning*5;
  diff+=bsa.zupnests;
  diff+=bsa.monsters*10;
  diff+=bsa.wipfs/2;
  diff-=(bsa.castle1 ? 1 : 0)*25;
  diff-=bsa.loam;
  diff+=bsa.comet*2;
  switch (bsa.mode)
    {
    case 2: diff+=bsa.gold*2; break;
    case 4: diff+=bsa.wipfs*3; break;
    }
  diff=BoundBy((long) ((diff+45)/2.78),0,100);
  return diff;
  }

void PromotePlayer(PLAYERTYPE *plr)
  {
  HelpIndex="#PROMOTION";
  if (plr->rank>=MaxRankName-1) return;
  if (plr->rank>=plr->score/300) return;
  plr->rank++;
  do
    {
    if (!RankName[plr->rank][0])
      {
      LineInput2("Please enter a new rank name:",RankName[plr->rank],10);
      if (!RankName[plr->rank][0]) DLSCopy("Undefined",RankName[plr->rank],10);
      }
    sprintf(OSTR,"%s achieves a new rank: %s",plr->name,RankName[plr->rank]);
    DrawWindowT(40,75,280,126,OSTR);
    sprintf(OSTR,"Please comment on your promotion!");
    SOut(OSTR,160,90,WT1,-1,1);
    ClearIcons();
    CreateIcon(0,138,115,45,"OK");
    plr->quote[0]=0;
    CreateTxtB(0,130,100,15,0,plr->quote);
    }
  while (EIcIncom(0)==-4);
  if (!plr->quote[0]) DLSCopy(DefQuote[random(9)],plr->quote,15);
  }

void RoundEval(PLAYERTYPE *plr, int plr1, int plr2, BSSTATUS bsa)
  {
  int csb1,csb2,cgb1,cgb2,mkb1,mkb2,tot1,tot2,diff,tpen;
  float dmod;
  HelpIndex="#SCORES";
  if (!plr1) bsa.cstr1=0;
  if (!plr2) bsa.cstr2=0;
  if (plr1 && (bsa.cstr1<1))
    { sprintf(OSTR,"%s, your captain|has been killed!",bsa.pn1); Message(OSTR); }
  if (plr2 && (bsa.cstr2<1))
    { sprintf(OSTR,"%s, your captain|has been killed!",bsa.pn2); Message(OSTR); }
  if (((bsa.cstr1>0) || !plr1) && ((bsa.cstr2>0) || !plr2))
    Message("You have completed your mission!");
  // Captain survival bonus
  csb1=(bsa.cstr1>0)*20; csb2=(bsa.cstr2>0)*20;
  // Clonk/Wipf gain bonus
  if (bsa.mode>1) cgb1=cgb2=bsa.gain1+bsa.gain2;
  else { cgb1=bsa.gain1; cgb2=bsa.gain2; }
  // Monster kill bonus
  mkb1=mkb2=(DBSA.monsters-bsa.monsters)*10;
  if (!plr1) { plr[plr1].score=0; mkb1=csb1=cgb1=0; }
  if (!plr2) { plr[plr2].score=0; mkb2=csb2=cgb2=0; }
  tot1=cgb1+csb1+mkb1;
  tot2=cgb2+csb2+mkb2;
  diff=Difficulty(DBSA);
  tpen=BoundBy((WORD) bsa.playtime/60,0,30);
  if (bsa.mode==1) tpen=0;
  dmod=diff/25.0f;
  if (bsa.mode==1) dmod=1.0f;
  plr[plr1].score+=Max((long) (tot1*(double) dmod-tpen),0);
  plr[plr2].score+=Max((long) (tot2*(double) dmod-tpen),0);
  do
    {
    sprintf(OSTR,"%s scores",ModeName[bsa.mode]);
    DrawWindowT(60,40,260,161,OSTR);
    sprintf(OSTR,"%s vs. %s",plr[plr1].name,plr[plr2].name);
    SOut(OSTR,160,55,WT2,-1,1);
    sprintf(OSTR,"Captain survival bonus   %3d   %3d ",csb1,csb2);
    SOut(OSTR,160,66,WT1,-1,1);
    sprintf(OSTR," Clonk/Wipf gain bonus   %3d   %3d ",cgb1,cgb2);
    SOut(OSTR,160,72,WT1,-1,1);
    sprintf(OSTR,"    Monster kill bonus   %3d   %3d ",mkb1,mkb2);
    SOut(OSTR,160,78,WT1,-1,1);
    DLFrameF(90,84,224,84,WT1);
    sprintf(OSTR,"     Total round bonus   %03d   %03d ",tot1,tot2);
    SOut(OSTR,160,86,WT1,-1,1);
    sprintf(OSTR,"          Playing time     %02d:%02d   ",(WORD) bsa.playtime/60,(WORD) bsa.playtime%60);
    SOut(OSTR,160,96,WT1,-1,1);
    sprintf(OSTR,"          Time Penalty      %03d    ",tpen);
    SOut(OSTR,160,102,WT1,-1,1);
    sprintf(OSTR,"   Level of difficulty     %3d%%    ",diff);
    SOut(OSTR,160,110,WT1,-1,1);
    sprintf(OSTR,"  Difficulty  modifier      %3.1f    ",dmod);
    SOut(OSTR,160,116,WT1,-1,1);
    sprintf(OSTR,"           Round score   %03d   %03d ",(int) Max((long) (tot1*(double) dmod-tpen),0),(int) Max((long) (tot2*(double) dmod-tpen),0));
    SOut(OSTR,160,126,WT1,-1,1);
    sprintf(OSTR,"           Total score  %05d %05d",plr[plr1].score,plr[plr2].score);
    SOut(OSTR,160,138,WT1,-1,1);
    ClearIcons();
    CreateIcon(0,140,151,40,"OK");
    }
  while (EIcIncom(0)==-4);
  PromotePlayer(&plr[plr1]);
  PromotePlayer(&plr[plr2]);
  plr[plr1].rounds++;
  plr[plr2].rounds++;
  }

//---------------------------- Round Settings --------------------------------

void SetPreferences(void)
  {
  BYTE fin=0;
  int rval;
  if (!RegCheck()) return;
  do
    {
    HelpIndex="#PREFERENCES";
    DrawWindowT(60,40,260,145,"Preferences");
    ClearIcons();
    CreateIcon(0,140,133,40,"OK");
    CreateValB(0,70,60,5,25,1,&DBSP.exprad,"Explosion rds",1);
    CreateValB(1,70,90,4,50,2,&DBSP.wipfjump,"Wipf jump prb",1);
    CreateValB(2,130,60,1,10,1,&DBSP.speed,"Game Speed",1);
    CreateValB(3,130,90,5,20,1,&DBSP.bridgelen,"Bridge length",1);
    CreateFlag(0,190,60,&DBSP.smoke,"Smoke");
    CreateFlag(1,190,70,&DBSP.caploadind,"Captain-Load");
    SOut("Indicator",199,77,WT1,-1,0);
    rval=EIcIncom(0);
    if ((rval==-1) || (rval==0)) fin=1;
    }
  while (!fin);
  }

void CRSDiffOut(void)
  {
  sprintf(OSTR," %d%% ",Difficulty(DBSA));
  SOut(OSTR,48,119,WT1,WG1,1);
  }

BYTE CustomRoundSetting(PLAYERTYPE *plr, int plr1, int plr2)
  {
  int icn=0,cnt;
  BYTE rval;
  if (!CustomAGCOk)
    {
    if (LoadAGC("CUSTOM.AGC",!CPGE,0,0,NULL,NULL,NULL,"CLONK-APE-SCRAM"))
      {
      DLLPage(!CPGE); DLClPage();
      DLLPage(CPGE);
      Message("Error loading CUSTOM.AGC");
      }
    CustomAGCOk=1;
    DLLPage(CPGE);
    }
  if (DBSA.mode==0) DBSA.mode=1;
  if (((plr1==0) || (plr2==0)) && (DBSA.mode==1)) DBSA.mode=random(3)+2;
  DBSA.clonks2=0;
  DBSA.gold=15;
  DBSA.rain=(DBSA.rain/1000)*1000;
  do
    {
    HelpIndex="#CUSTOM ROUND SETTINGS";
    DrawWindowT(10,28,310,170,"Custom Round Settings");
    sprintf(OSTR,"%s vs. %s",plr[plr1].name,plr[plr2].name);
    SOut(OSTR,160,41,WT2,-1,1);
    SOut("Game mode",48,50,WT1,-1,1);
    SOut("Difficulty",48,113,WT1,-1,1);
    ClearIcons();
    CreateIcon(0,82,157,45,"Play");
    CreateIcon(1,137,157,45,"Cancel");
    CreateIcon(2,192,157,45,"Prefs");
    CreateIcon(3,20,103,26,"<<");
    CreateIcon(4,49,103,25,">>");
    for (cnt=0; cnt<5; cnt++)
      CreateZone(cnt+5,20+30*cnt,127,24,24,1);
    for (cnt=0; cnt<9; cnt++)
      RWCopy(!CPGE,125+20*cnt,45,CPGE,114+60*(cnt/3),52+25*(cnt%3),20,20,0);
    CreateValB(0,85,50,0,20,1,&DBSA.clonks1,"Clonks",0);
    CreateValB(1,85,75,0,5,1,&DBSA.monsters,"Monsters",0);
    CreateValB(2,85,100,0,15,1,&DBSA.wipfs,"Wipfs",0);
    CreateValB(3,145,50,0,20000,1000,&DBSA.rain,"Rainfall",0);
    CreateValB(4,145,75,0,8,1,&DBSA.lightning,"Lightning",0);
    CreateValB(5,145,100,0,8,1,&DBSA.comet,"Comet",0);
    CreateValB(6,205,50,0,10,1,&DBSA.zapnests,"Zap nests",0);
    CreateValB(7,205,75,0,10,1,&DBSA.zupnests,"Zup nests",0);
    CreateValB(8,205,100,0,20,1,&DBSA.loam,"Loam",0);
    do
      {
      rval=2;
      CRSDiffOut();
      RWCopy(!CPGE,55*DBSA.mode-55,0,CPGE,20,56,55,45,0);
      SOutS(ModeName[DBSA.mode],48,95,15,0,1); // FGC, BGC
      RWCopy(!CPGE,0,DBSA.cat1*25+45,CPGE,20,127,25,25,0);
      RWCopy(!CPGE,25,DBSA.car1*25+45,CPGE,50,127,25,25,0);
      RWCopy(!CPGE,50,(DBSA.castle1==3)*25+45,CPGE,80,127,25,25,0);
      RWCopy(!CPGE,75,DBSA.winter*25+45,CPGE,110,127,25,25,0);
      RWCopy(!CPGE,100,(DBSA.cavewipfs==0)*25+45,CPGE,140,127,25,25,0);
      switch (EIcIncom(&icn,CRSDiffOut))
        {
        case -1: rval=0; break;
        case 0: rval=1; break;
        case 1: rval=0; break;
        case 2: SetPreferences(); break;
        case 3: DBSA.mode=Max(DBSA.mode-1,((plr1==0) || (plr2==0)) ? 2 : 1); rval=3; break;
        case 4: DBSA.mode=Min(DBSA.mode+1,4); rval=3; break;
        case 5: DBSA.cat1++; DBSA.cat1%=3; rval=3; break;
        case 6: Toggle(DBSA.car1); rval=3; break;
        case 7: Toggle(DBSA.castle1); DBSA.castle1*=3; rval=3; break;
        case 8: Toggle(DBSA.winter); rval=3; break;
        case 9: Toggle(DBSA.cavewipfs); rval=3; break;
        }
      }
    while (rval==3);
    }
  while (rval==2);
  DBSA.clonks2=DBSA.clonks1;
  DBSA.car2=DBSA.car1;
  DBSA.cat2=DBSA.cat1;
  if (DBSA.castle1) DBSA.castle1=3;
  DBSA.castle2=DBSA.castle1;
  if (rval==1) if (!RegCheck()) rval=0;
  return rval;
  }

void RandomRoundSetting(int plr1, int plr2)
  {
  int rnd;
  if ((plr1==0) || (plr2==0))
    DBSA.mode=random(3)+2;
  else
    {
    DBSA.mode=1;
    if (!random(10)) DBSA.mode=random(3)+2;
    }
  rnd=random(21); DBSA.clonks2=DBSA.clonks1=rnd/(random(3)+1);
  if (DBSA.mode>1) DBSA.clonks2=DBSA.clonks1=random(21)/2;
  DBSA.rain=0;
  if (!random(2)) DBSA.rain=random(20000);
  DBSA.lightning=0;
  if ((DBSA.rain && !random(2)) || !random(12)) DBSA.lightning=random(9);
  DBSA.monsters=0;
  if (!random(8)) { rnd=random(5); DBSA.monsters=rnd*(!random(3))+1; }
  DBSA.wipfs=0;
  if (!random(8)) DBSA.wipfs=random(15)+1;
  DBSA.cat2=DBSA.cat1=random(3);
  DBSA.car2=DBSA.car1=!random(4-2*(DBSA.clonks1<5));
  DBSA.castle2=DBSA.castle1=(!random(3))*3;
  DBSA.winter=random(2);
  DBSA.comet=random(4);
  if (!random(3)) DBSA.comet=random(9);
  DBSA.cavewipfs=1;
  if (!random(3)) DBSA.cavewipfs=0;
  DBSA.loam=DBSA.zupnests=DBSA.zapnests=0;
  if (Registered())
    {
    if (!random(3)) DBSA.zapnests=random(10)+1;
    if (!random(3)) DBSA.zupnests=random(10)+1;
    if (!random(2)) DBSA.loam=random(20)+1;
    }
  }

BYTE TutorialRoundSetting(void)
  {
  int icn=1,cnt,rnd;
  const int ty1=56,ty2=144;
  while (1)
    {
    HelpIndex="#TUTORIAL ROUNDS";
    DrawWindowT(80,ty1,240,ty2,"Tutorial Rounds");
    SOut("Please choose a round to play:",160,ty1+13,WB2,-1,1);
    for (cnt=0; cnt<MaxTutorial; cnt++)
      {
      SOut(Tutorial[cnt].name,90,ty1+21+6*cnt,WT1,-1,0);
      if (TutoDone[cnt]) SOut("Played",230,ty1+21+6*cnt,WT2,-1,2);
      }
    ClearIcons();
    CreateZone(0,90,ty1+21,139,46,0);
    CreateIcon(1,135,ty2-11,50,"Cancel");
    switch (EIcIncom(&icn))
      {
      case -1: case 1:
        return 0;
      case 0:
        rnd=BoundBy((MouseY()-ty1-21)/6,0,7);
        sprintf(OSTR,"#TUTORIAL ROUND %d",rnd+1);
        HelpIndex=OSTR;
        Help();
        TutoDone[rnd]=1;
        DBSA.mode=0;
        DBSA.clonks1=Tutorial[rnd].clonks;
        DBSA.rain=Tutorial[rnd].rain;
        DBSA.lightning=Tutorial[rnd].lightning;
        DBSA.comet=Tutorial[rnd].comet;
        DBSA.monsters=Tutorial[rnd].monsters;
        DBSA.wipfs=Tutorial[rnd].wipfs;
        DBSA.winter=Tutorial[rnd].winter;
        DBSA.cat1=Tutorial[rnd].cat;
        DBSA.car1=Tutorial[rnd].car;
        DBSA.castle1=Tutorial[rnd].castle;
        DBSA.cavewipfs=1;
        DBSA.clonks2=DBSA.clonks1;
        DBSA.cat2=DBSA.cat1;
        DBSA.car2=DBSA.car1;
        DBSA.castle2=DBSA.castle1;
        return 1;
      }
    }
  }

void PlayRound(BYTE rtype, PLAYERTYPE *plr, int plr1, int plr2)
  {
  BSSTATUS bsa;
  switch (rtype)
    {
    case 0: if (!TutorialRoundSetting()) return; break;
    case 1: RandomRoundSetting(plr1,plr2); break;
    case 2: if (!CustomRoundSetting(plr,plr1,plr2)) return; break;
    }
  switch (DBSA.mode)
    {
    case 2:
      DBSA.car2=DBSA.car1=1;
      break;
    case 3:
      if (!DBSA.monsters)
        { int rnd=random(2); DBSA.monsters=((plr1>0) && (plr2>0))*2+3-rnd; }
      break;
    case 4:
      DBSA.wipfs=random(6)+10;
      DBSA.cavewipfs=1;
      DBSA.car2=DBSA.car1=1;
      if (Registered())
        if (!DBSA.loam) DBSA.loam=random(20)+1;
      break;
    }
  DBSA.cstr2=DBSA.cstr1=100;
  DBSA.gain2=DBSA.gain1=0;
  DBSA.trees=random(20);
  DBSA.rocks=random(40)+30;
  DBSA.gold=0;
  if (DBSA.car1)
    if ((DBSA.mode!=4) || (DBSA.mode==2))
      {
      DBSA.gold=random(15)+10;
      if ((plr1>0) && (plr2>0)) DBSA.gold+=10;
      DBSA.rocks-=20;
      }
  DBSA.flint=random(40);
  if (DBSA.monsters) DBSA.flint=random(30)+20;
  if (DBSA.mode==2)
    { int rnd=random(6); DBSA.flint=Max(DBSA.flint-15-rnd,0); }
  bsa=DBSA;
  if (plr1==0)
    { bsa.pn1[0]=0; bsa.cat1=bsa.car1=bsa.castle1=0; }
  if (plr2==0)
    { bsa.pn2[0]=0; bsa.cat2=bsa.car2=bsa.castle2=0; }
  if (!BattleSequence(bsa))
    EmMessage("Error: Cannot execute battle sequence");
  CustomAGCOk=0;
  if (!bsa.pn1[0]) DLSCopy("WORLD",bsa.pn1,255);
  if (!bsa.pn2[0]) DLSCopy("WORLD",bsa.pn2,255);
  if (bsa.mode && !bsa.aborted)
    RoundEval(plr,plr1,plr2,bsa);
  }

//------------------------------- Sessions -----------------------------------

BYTE NextOpponent(PLAYERTYPE *plr, BYTE *marked, int *pl1, int *pl2)
  {
  do
    {
    (*pl2)++; *pl2%=MaxPlayer;
    if (*pl2==*pl1) return 0;
    }
  while (!plr[*pl2].name[0] || !marked[*pl2]);
  return 1;
  }

void GetContestants(PLAYERTYPE *plr, BYTE *marked, int *con1, int *con2, int *pl1, int *pl2)
  {
  int cnt;
  *con1=*con2=-1;
  if (*pl1==-1)
    {
    for (cnt=0; cnt<MaxPlayer; cnt++)
      if (plr[cnt].name[0] && marked[cnt])
        { *pl1=cnt; break; }
    *pl2=*pl1;
    }
  if (!NextOpponent(plr,marked,pl1,pl2))
    {
    do
      {
      do { (*pl1)++; *pl1%=MaxPlayer; } while (!plr[*pl1].name[0]);
      }
    while (!marked[*pl1]);
    *pl2=*pl1;
    NextOpponent(plr,marked,pl1,pl2);
    }
  *con1=*pl1; *con2=*pl2;
  }

void PlaySession(PLAYERTYPE *plr, BYTE *marked)
  {
  int con1,con2,pl1=-1,pl2=-1,icn=0;
  BYTE fin;
  DBSA.round=0;
  do
    {
    HelpIndex="#SESSION";
    DBSA.round++;
    GetContestants(plr,marked,&con1,&con2,&pl1,&pl2);
    if (con1==0) { plr[0].side=!plr[con2].side; plr[0].color=!plr[con2].color; }
    if (con2==0) { plr[0].side=!plr[con1].side; plr[0].color=!plr[con1].color; }
    if (plr[con1].side==plr[con2].side)
      { if (!random(2)) Swap(con1,con2); }
    else
      if (plr[con1].side) Swap(con1,con2);
    DBSA.pn1=plr[con1].name;
    DBSA.pn2=plr[con2].name;
    DBSA.col1=plr[con1].color;
    DBSA.col2=plr[con2].color;
    if (DBSA.col1==DBSA.col2)
      {
      if (!random(2)) DBSA.col1=(DBSA.col1+1)%4;
      else DBSA.col2=(DBSA.col2+1)%4;
      }
    do
      {
      fin=0;
      sprintf(OSTR,"Round %d",DBSA.round);
      DrawWindowT(100,50,220,139,OSTR);
      SOut(plr[con1].name,160,65,WT1,-1,1);
      SOut("vs.",160,73,WT1,-1,1);
      SOut(plr[con2].name,160,81,WT1,-1,1);
      ClearIcons();
      CreateIcon(0,120,92,80,"Play Tutorial Round");
      CreateIcon(1,120,101,80,"Play Random Round");
      CreateIcon(2,120,110,80,"Play Custom Round");
      CreateIcon(3,120,119,80,"Preferences");
      CreateIcon(4,120,128,80,"End Session");
      switch (EIcIncom(&icn))
        {
        case -4: fin=2; break;
        case -1: fin=1; break;
        case 0: PlayRound(0,plr,con1,con2); icn=0; break;
        case 1: PlayRound(1,plr,con1,con2); icn=1; break;
        case 2: PlayRound(2,plr,con1,con2); icn=2; break;
        case 3: SetPreferences(); break;
        case 4: fin=1; break;
        }
      }
    while (fin==2);
    }
  while (!fin);
  }

void SortPLog(PLAYERTYPE *plr)
  {
  PLAYERTYPE tplr;
  int pnum=0,cnt;
  BYTE swapped;
  for (cnt=0; cnt<MaxPlayer-1; cnt++) // Close gaps
    if (!plr[cnt].name[0])
      {
      memmove(&plr[cnt],&plr[cnt+1],(MaxPlayer-1-cnt)*sizeof(PLAYERTYPE));
      plr[MaxPlayer-1].name[0]=0;
      }
    else
      pnum++;
  do // Sort by score, the world stays first
    {
    swapped=0;
    for (cnt=1; cnt<pnum-1; cnt++)
      if (plr[cnt].score<plr[cnt+1].score)
        {
        tplr=plr[cnt]; plr[cnt]=plr[cnt+1]; plr[cnt+1]=tplr;
        swapped=1;
        }
    }
  while (swapped);
  }

//-------------------------------- Options -----------------------------------

void GameInfo(void)
  {
  HelpIndex="#GAME INFO";
  sprintf(OSTR,"RedWolf Design|CLONK|Advanced Players Edition|(C) May 1995|by Matthes Bender|\200%cPress F1 for help at any time",WB2);
  Message(OSTR);
  }

// Port: the original tested the timer driven DSP sound (DSP-DTSS.CPP) and
// the CT-VOICE.DRV driver (CT-VOICE.CPP). Both now play through SDL.
static BYTE TestSound(void)
  {
  VOCTYPE voc={nullptr,0};
  DrawWindow(95,92,225,106);
  SOut("Playing a sound...",160,97,WT1,-1,1);
  if (LoadVOC("TEST.VOC",&voc))
    {
    HelpIndex="#SOUND TEST SAMPLE ERROR";
    Message("Error loading TEST.VOC");
    return 0;
    }
  if (!InitSound(Conf.sbpath,Conf.sirq,Conf.sprt))
    {
    HelpIndex="#SOUND CARD INIT ERROR";
    Message("Sound card DSP init error");
    DestroyVOC(&voc);
    return 0;
    }
  DoSound(voc);
  while (SoundBusy());
  DestroyVOC(&voc);
  HelpIndex="#SOUND SETUP";
  return Decision("Did the sound play okay?");
  }

void InitTestDSPMethod(void)
  {
  if (TestSound()) Conf.sfxa=2;
  else Conf.sfxa=0;
  }

void InitTestCTVMethod(void)
  {
  Conf.sfxa=0;
  if (TestSound()) Conf.sfxa=1;
  }

void SoundSetup(void)
  {
  int icn=3,bval,irq;
  BYTE fin=0;
  do
    {
    HelpIndex="#SOUND SETUP";
    bval=((WORD) ((Conf.sprt-0x210)*10)>>4)+210; // the hex address as decimal
    irq=Conf.sirq;
    DrawWindowT(85,30,235,150,"Sound Setup");
    SOut("Sound is currently",160,45,WT1,-1,1);
    switch (Conf.sfxa)
      {
      case 0: SOut("OFF",160,53,WT1,-1,1); break;
      case 1: SOut("using CT-VOICE",160,53,WT2,-1,1); break;
      case 2: SOut("using TIMER",160,53,WT2,-1,1); break;
      }
    ClearIcons();
    CreateIcon(0,110,110,100,"Init/Test CT-VOICE");
    CreateIcon(1,110,119,100,"Init/Test Timer Sound");
    CreateIcon(2,110,128,100,"Sound off");
    CreateIcon(3,110,137,100,"Exit");
    CreateValB(0,114,63,210,260,10,&bval,"Base Address",1);
    CreateValB(1,176,63,2,7,1,&irq,"IRQ",1);
    SOut("SoundBlaster directory:",100,89,WT1,-1,0);
    CreateTxtB(0,100,95,30,DLSLen(Conf.sbpath),Conf.sbpath);
    icn=EIcIncom(&icn);
    if ((irq!=2) && (irq!=3) && (irq!=5) && (irq!=7))
      {
      Message("Warning! This is not a legal|IRQ setting!|Autodefault IRQ 5");
      irq=5;
      }
    Conf.sprt=(bval*16-0xd20)/10+0x210;
    Conf.sirq=irq;
    switch (icn)
      {
      case -1: fin=1; break;
      case 0: InitTestCTVMethod(); break;
      case 1: InitTestDSPMethod(); break;
      case 2: Conf.sfxa=0; break;
      case 3: fin=1; break;
      }
    }
  while (!fin);
  }

void Options(void)
  {
  BYTE fin=0;
  do
    {
    HelpIndex="#GAME OPTIONS";
    switch (FormMenu("Options","About CLONK|Help|Keyboard Controls|Sound setup|Return to roster",0))
      {
      case -1: fin=1; break;
      case 0: GameInfo(); break;
      case 1: HelpIndex="#CONTENTS"; Help(); break;
      case 2: RedefKeys(); break;
      case 3: SoundSetup(); break;
      case 4: fin=1; break;
      }
    }
  while (!fin);
  }

//------------------------------- Main Program -------------------------------

void MainPrg(void)
  {
  char lines[MaxPlayer*60+1]; // Port: +1, the last line's terminator
  BYTE lcol[MaxPlayer];
  BYTE marked[MaxPlayer];
  int icn=5,sel=-1,cnt,lnum,mnum,avg;
  BYTE fin;
  ZeroMem(marked,MaxPlayer);
  DefColors();
  DLClPage();
  if (!LoadPLog(Players))
    {
    InitPLog(Players);
    GameInfo();
    HelpIndex="#WELCOME TO CLONK";
    Help();
    }
  do
    {
    HelpIndex="#ROSTER";
    DrawWindowT(20,20,300,180,"CLONK - Advanced Players Edition");
    SOut("Please mark all players who want to join the session:",160,35,WT1,-1,1);
    if (!Registered()) SOut("Unregistered copy!",210,150,CRD,-1,0);
    do
      {
      fin=0;
      SortPLog(Players);
      lnum=mnum=0;
      for (cnt=1; cnt<MaxPlayer; cnt++)
        if (Players[cnt].name[0])
          {
          avg=0;
          if (Players[cnt].rounds) avg=Players[cnt].score/Players[cnt].rounds;
          sprintf(lines+lnum*60,"%-18s %-10s %5d %4d %3d %-15s",Players[cnt].name,RankName[Players[cnt].rank],Players[cnt].score,Players[cnt].rounds,avg,Players[cnt].quote);
          lcol[lnum]=marked[cnt] ? CRD : WT1;
          if (marked[cnt]) mnum++;
          lnum++;
          }
      ClearIcons();
      CreateIcon(0,35,160,59,"Mark Player");
      CreateIcon(1,99,160,59,"New Player");
      CreateIcon(2,163,160,59,"Delete Player");
      CreateIcon(3,227,160,59,"Edit Player");
      CreateIcon(4,35,170,80,"Options");
      CreateIcon(5,120,170,80,"Start Session");
      CreateIcon(6,205,170,81,"Quit Game");
      sel=BoundBy(sel,-1,lnum-1);
      CreateLstB(0,35,45,60,15,lnum,0,&sel,"Player Name        Rank       Score Rnds Avg Quote",lines,lcol,0);
      sprintf(OSTR,"Players marked: %02d",mnum);
      SOut(OSTR,160,150,WT1,WG1,1);
      switch (EIcIncom(&icn))
        {
        case -4: fin=2; break;
        case -1: fin=1; break;
        case 0: // Mark Player
          if (sel<0) { Message("No player selected"); fin=2; break; }
          Toggle(marked[sel+1]);
          break;
        case 1: // New Player
          NewPlayer(Players);
          fin=2;
          break;
        case 2: // Delete Player
          if (sel<0) Message("No player selected");
          else { DeletePlayer(Players,sel+1); ZeroMem(marked,MaxPlayer); }
          fin=2;
          break;
        case 3: // Edit Player
          if (sel<0) Message("No player selected");
          else EditPlayer(Players,sel+1);
          fin=2;
          break;
        case 4: // Options
          Options();
          fin=2;
          break;
        case 5: // Start Session
          if (mnum<1)
            Message("At least one player needs|to join the session");
          else
            {
            if (mnum==1) marked[0]=1; // play against the world
            PlaySession(Players,marked);
            ZeroMem(marked,MaxPlayer);
            }
          fin=2;
          break;
        case 6: // Quit Game
          fin=1;
          break;
        }
      }
    while (!fin);
    }
  while (fin==2);
  HelpIndex="#REGISTRATIONS";
  if (!Registered()) Message("Please register your copy of CLONK!");
  }

extern BYTE Intro(void);

//-------------------------- Port: window icon --------------------------------

// Port: in the style of the Clonk 4 logo: the stone C from the CLONK lettering
// of the title picture, with A, P and E from its red "ADVANCED PLAYERS
// EDITION" line over the upper right. The sky and the meadow behind them are
// keyed out by color.

static void SetIcon(void)
  {
  const int isize=64;
  std::vector<BYTE> pix;
  BYTE pal[768];
  WORD wdt,hgt;
  if (LoadAGCImage("TITLE.AGC",pix,&wdt,&hgt,pal,"CLONK-APE-SCRAM") || (wdt<320) || (hgt<200)) return;
  auto rgb=[&](int x, int y) { return pal+3*pix[y*wdt+x]; };
  auto argb=[](const BYTE *c) { return 0xFF000000u | ((c[0]*255/63)<<16) | ((c[1]*255/63)<<8) | (c[2]*255/63); };
  std::vector<uint32_t> icon(isize*isize,0);
  // The C (x 16-72, y 2-52), everything but the blue sky
  for (int y=0; y<51; y++)
    for (int x=0; x<57; x++)
      {
      const BYTE *c=rgb(16+x,2+y);
      if (!(c[2]>c[0]+15)) icon[(13+y)*isize+x]=argb(c);
      }
  // A, P and E (y 177-191), the red parts with a black outline
  static const int letter[3][2]={{6,19},{125,137},{223,235}};
  std::vector<uint32_t> text(isize*isize,0);
  int tx=22;
  for (auto &l : letter)
    {
    for (int y=0; y<15; y++)
      for (int x=0; x<=l[1]-l[0]; x++)
        {
        const BYTE *c=rgb(l[0]+x,177+y);
        if ((c[0]>c[1]+12) && (tx+x<isize)) text[(9+y)*isize+tx+x]=argb(c);
        }
    tx+=l[1]-l[0]+2; // 1 pixel gap
    }
  for (int y=0; y<isize; y++)
    for (int x=0; x<isize; x++)
      if (text[y*isize+x]) icon[y*isize+x]=text[y*isize+x];
      else
        for (int dy=-1; dy<=1; dy++)
          for (int dx=-1; dx<=1; dx++)
            if (Inside(x+dx,0,isize-1) && Inside(y+dy,0,isize-1) && text[(y+dy)*isize+x+dx])
              icon[y*isize+x]=0xFF000000u;
  DLSetWindowIcon(icon.data(),isize,isize);
  }

static void QuitSave(void) { SaveConfig(); SavePLog(Players); } // Port: closing the window keeps the data

int main(int argc, char **argv) // Port: int main, command line
  {
  for (int cnt=1; cnt<argc; cnt++)
    if (DLSEqual(argv[cnt],"--shareware") && !argv[cnt][11]) Shareware=1;
    else if (DLSEqual(argv[cnt],"-psn")) ; // macOS Finder process serial number
    else { printf("Usage: clonkape [--shareware]\n  --shareware  play the original shareware version\n"); return 1; }
  randomize();
  if (InitSVI("RedWolf Design CLONK A.P.E.","CLONK.HLP",0))
    {
    SetIcon(); // Port
    IMsgOut("Configuration check...");
    if (!LoadConfig()) DefConfig(0);
    DLSetQuitHook(QuitSave); // Port
    IMsgOut("Init battle sequence...");
    if (!InitBS())
      EmMessage("File or memory error|Program terminated");
    else
      {
      IMsgOut("Ready...");
      Intro();
      MainPrg();
      DeInitBS();
      }
    CloseSVI();
    if (!SaveConfig()) cprintf("Unable to save configuration file CLONK.CFG\n\r");
    if (!SavePLog(Players)) cprintf("Unable to save player log CLONK.LOG\n\r");
    cprintf("Thanks for playing CLONK!");
    }
  else
    cprintf("RedWolf Design CLONK A.P.E. requires a VGA card and a mouse.\n\r");
  return 0;
  }
