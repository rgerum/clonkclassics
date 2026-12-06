/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 2.0 Debakel Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

/* Ported to modern systems (SDL2) in 2026. The game code is kept as close
   to the 1994 original as possible; the DOS and VGA specific parts live
   in dl/. Changes are marked with "Port:". */

//---------------------------- Headers ---------------------------------------

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "dl/dl.h"

#include "debakel.h"
//#include "debconf.h" later

//------------------------- Extern Program Parts -----------------------------

extern void ClearDefNames(void);
extern char *GetDefAName(void);
extern char *GetDefCName(void);
extern char *GetDefMName(void);

extern void InitWeather(void);

extern ARMYTYPE *ArmyAtHex(HEXLOC hloc);
extern CITYTYPE *CityAtHex(HEXLOC hloc);
extern ARMYTYPE *NewArmy(BYTE owner, int cx, int cy, int acp, int exp, char *name, BYTE rank, BYTE cstr, BYTE clonks, BYTE face, BYTE hair);
extern void DeleteArmy(ARMYTYPE *army);
extern CITYTYPE *NewCity(int owner, int cx, int cy, char *name, BYTE type);
extern void DeleteCity(CITYTYPE *city);

extern HEXLOC RandomLoc(int ttype=-1);

extern int GetMapSize(void);
extern void NewMap(void);
extern BYTE NewGame(void);
extern void ClearGame(void);
extern BYTE LoadGame(BYTE type);
extern void SaveGame(BYTE type);
extern BYTE LoadScenario(void);

extern DWRD PlrPeople(BYTE plr, BYTE all);
extern int PlrCities(BYTE plr);
extern WORD PlrLand(BYTE plr);
extern WORD PlrArmies(BYTE plr);
extern WORD PlrSoldiers(BYTE plr);

//----------------------- Global Game Data Variables -------------------------

PLAYERTYPE Player[4];
ARMYTYPE *FirstArmy=0,*LastArmy=0;
CITYTYPE *FirstCity=0,*LastCity=0;
WEATHERTYPE Weather;
int Round; BYTE CPlr;
int MapSize; BYTE *MapBuf,*PolMapBuf;
int GameLevel;

char UPCurrency[11]={"Taler"};
BYTE UPMapInfo=2,UPPolMap=0,UPWeather=0;
BYTE UPSpeed=7;
BYTE UPAutoBat=0; // Port: used by DGAMECON.CPP, which the editor shares with the game

BYTE CPGE; int CMX,CMY;

char SGFile[20],SGPath[256],SCPath[256];


char AGCPath[256];

//------------------------------ Functions -----------------------------------

void EnterPassword(void) {} // Port: used by DGAMECON.CPP, the editor has no registration

BYTE Regd(void)
  {
  return 1;
  }

BYTE HexTile(HEXLOC mpos)
  {
  DLLPage(MAPPage);
  return DLGPixF(mpos.x,mpos.y);
  }

//------------------------------- Program ------------------------------------

BYTE LoadMap(void)
  {
  char fname[256]; fname[0]=0;
  DACARRAY palbuf,palbuf2;
  int iwdt,ihgt,msx,msy,msx1,msy1;
  BYTE mbut;
  if (FileSelect("AGC als Landkarte laden",AGCPath,fname) && fname[0])
    {
    DLLPage(1); DLClPage();
    GetDAC(0,256,palbuf2);
    if (!LoadAGC(fname,1,0,0,0,0,(BYTE *) palbuf,0)) // Port: iwdt,ihgt were passed as pointers
      {
      DLLPage(0); Message("Kartenausschnitt w\204hlen");
      SetDAC(0,256,palbuf);
      do
	{
	DLCPage(1,0);
	msx1=MouseX(); msy1=MouseY();
	msx=BoundBy(msx1,0,320-MapSize); msy=BoundBy(msy1,0,200-MapSize);
	DLFrameF(msx-1,msy-1,msx+MapSize,msy+MapSize,FGC);
	while ((MouseX()==msx1) && (MouseY()==msy1) && !Mousebut());
	mbut=Mousebut();
	}
      while (!mbut);
      DLCopyF(0,msx,msy,MAPPage,0,0,MapSize,MapSize,0);
      DLLPage(0); DLClPage(); SetDAC(0,256,palbuf2);
      if (mbut==2) return 0;
      }
    return 1;
    }
  return 0;
  }

BYTE NewScen(void)
  {
  int cnt,cnt2;
  MapSize=GetMapSize(); if (MapSize==-1) return 0;
  switch (FormAlert("Karte","Zufall|AGC",0))
    {
    case -1: return 0;
    case  0: NewMap(); break;
    case  1: if (!LoadMap()) return 0; break;
    }
  for (cnt=0; cnt<10000; cnt++) PolMapBuf[cnt]=4;
  DLLPage(MAPPage);
  for (cnt=0; cnt<MapSize; cnt++) for (cnt2=0; cnt2<MapSize; cnt2++)
    {
    MapBuf[cnt*MapSize+cnt2]=BoundBy(DLGPixF(cnt2,cnt),0,MaxTile-1);
    if (Inside(DLGPixF(cnt,cnt2),5,7))
      if (!NewCity(-1,cnt,cnt2,GetDefCName(),DLGPixF(cnt,cnt2)-5))
	{ EmMessage("Zu viele St\204dte|Nicht genug Speicher|Programm abgebrochen"); return 0; }
    }
  DLSCopy("Neu",Player[0].name,15);
  Player[0].rank=0;
  Player[0].money=1000;
  InitWeather();
  Round=1; CPlr=0;
  GameLevel=0;
  DLSCopy("Taler",UPCurrency,10); UPMapInfo=2,UPPolMap=0,UPWeather=0;
  SGFile[0]=0;
  DLLPage(0);
  return 1;
  }

void SmallMap(int tx, int ty, char *txt, int mx=-1, int my=-1)
  {
  int cnt,cnt2;
  ARMYTYPE *army=FirstArmy; CITYTYPE *city=FirstCity;
  DrawWindowT(tx,ty,tx+110,ty+117,txt);
  DLBoxF(tx+5,ty+13,tx+104,ty+112,WG2);
  for (cnt=0; cnt<MapSize; cnt++) for (cnt2=0; cnt2<MapSize; cnt2++) DLSPixF(tx+5+cnt2,ty+13+cnt,64+MapBuf[cnt2+MapSize*cnt]);
  while (city) { DLSPixF(tx+5+city->cx,ty+13+city->cy,132+city->owner+1); city=(CITYTYPE *) city->next; }
  while (army) { DLSPixF(tx+5+army->cx,ty+13+army->cy,128+army->owner); army=(ARMYTYPE *) army->next; }
  if (mx>=0) DLFrameF(tx+4+mx,ty+12+my,tx+6+mx,ty+14+my,16);
  }

void CitySettings(CITYTYPE *city)
  {
  int ctype;
  SmallMap(5,43,city->name,city->cx,city->cy);
  ctype=city->type+1;
  city->owner++;
  DrawWindowT(120,43,240,125,city->type ? ((city->type==1) ? "Stadt" : "Burg") : "Dorf");
  ClearIcons();
  CreateIcon(0,160,113,40,"OK");
  CreateTxtB(0,125,55,15,DLSLen(city->name),city->name);
  CreateValB(0,125,68,0,4,1,&city->owner,"Besitzer",1);
//  CreateValB(1,140,68,1,3,1,&ctype,"Typ",1);
  EIcIncom(0);
  city->type=ctype-1;
  city->owner--;
  }

BYTE ArmySettings(ARMYTYPE *army)
  {
  static int AchieveRankACP[MaxRank]={0,15,30,80,150,300};
  int cown=army->owner+1;
  int crnk=army->rank+1;
  int ccln=army->clonks;
  DrawWindowT(100,43,220,125,"Armee");
  ClearIcons();
  CreateIcon(0,120,113,38,"OK");
  CreateIcon(1,161,113,38,"L\224schen");
  CreateTxtB(0,105,55,15,DLSLen(army->name),army->name);
  CreateValB(0,105,68,1,4,1,&cown,"Besitzer",1);
  CreateValB(1,140,68,1,MaxRank,1,&crnk,"Rang",1);
  CreateValB(2,175,68,0,MaxClonk,1,&ccln,"Clonks",1);
  if (EIcIncom(0)==1) { DeleteArmy(army); return 0; }
  army->owner=cown-1; army->rank=crnk-1; army->clonks=ccln;
  army->acp=7+army->rank*2; army->exp=AchieveRankACP[army->rank];
  return 1;
  }

BYTE MapAction(int mx, int my)
  {
  HEXLOC mloc; mloc.x=mx; mloc.y=my;
  CITYTYPE *ccity; ccity=CityAtHex(mloc);
  ARMYTYPE *carmy; carmy=ArmyAtHex(mloc);
  BYTE rval=0;
  if (carmy) { ArmySettings(carmy); rval=1; }
  if (ccity) { CitySettings(ccity); rval=1; }
  return rval;
  }

void SetNewArmy(ARMYTYPE *defarmy)
  {
  ARMYTYPE *narmy=NewArmy(0,0,0,0,0,"New",0,100,10,0,0);
  ARMYTYPE *army; CITYTYPE *city;
  int cic=-1,cnt,cnt2;
  if (!narmy) { Message("Nicht genug Speicher!"); return; }
  DLSCopy(GetDefAName(),defarmy->name,15);
  defarmy->face=random(MaxFace); defarmy->hair=random(MaxHair);
  defarmy->prev=narmy->prev; defarmy->next=narmy->next;
  *narmy=*defarmy;
  if (!ArmySettings(narmy)) return;
  *defarmy=*narmy;
  DrawWindowT(50,58,160,175,"Armee plazieren");
  DLBoxF(55,71,154,170,WG2);
  for (cnt=0; cnt<MapSize; cnt++) for (cnt2=0; cnt2<MapSize; cnt2++) DLSPixF(55+cnt2,71+cnt,64+MapBuf[cnt2+MapSize*cnt]);
  city=FirstCity; while (city) { DLSPixF(55+city->cx,71+city->cy,132+city->owner+1); city=(CITYTYPE *) city->next; }
  army=FirstArmy; while (army) { if (army!=narmy) DLSPixF(55+army->cx,71+army->cy,128+army->owner); army=(ARMYTYPE *) army->next; }
  ClearIcons();
  CreateZone(0,55,71,MapSize-1,MapSize-1,0);
  if (EIcIncom(&cic)==-1) { DeleteArmy(narmy); return; }
  narmy->cx=BoundBy(MouseX()-55,0,MapSize-1);
  narmy->cy=BoundBy(MouseY()-71,0,MapSize-1);
  }

void CityList(void)
  {
  static const char *ctypename[3]={"Drf","Std","Brg"}; // Port: typename is a keyword now
  int cnt,cnt2;
  CITYTYPE *city;
  char *lstbuf; BYTE *colbuf;
  int pos=0,enc,enn=PlrCities(4);
  int saptr,*cnumbuf;
  BYTE exok=0;
  if (!(lstbuf=new char[42*enn])) { EmMessage("Programmfehler|Nicht genug Speicher"); return; }
  if (!(colbuf=new BYTE[enn])) { delete [] lstbuf; EmMessage("Programmfehler|Nicht genug Speicher"); return; }
  if (!(cnumbuf=new int[enn])) { delete [] lstbuf; delete [] colbuf; EmMessage("Programmfehler|Nicht genug Speicher"); return; }
  do
  {
  enc=-1;
  for (cnt=0; cnt<3; cnt++)
    for (cnt2=-1; cnt2<4; cnt2++)
      {
      city=FirstCity; saptr=0;
      while (city)
	{
	if ((city->type==cnt) && (city->owner==cnt2))
	  {
	  sprintf((lstbuf+(pos*42)),"%-15s %5d %s",city->name,city->pop,ctypename[city->type]);
	  colbuf[pos]=140+city->owner+1;
	  cnumbuf[pos]=saptr;
	  pos++;
	  }
	saptr++;
	city=(CITYTYPE *) city->next;
	}
      }
  pos=0;
  DrawWindowT(10,26,209,189,"St\204dte");
  ClearIcons();
  CreateIcon(0,65,175,40,"OK");
  CreateIcon(1,115,175,40,"Edit");
  CreateLstB(0,20,38,42,20,enn,pos,&enc,"Name        Einwohner Typ",lstbuf,colbuf,1);
  if ((EIcIncom(0)==1) && (enc>=0))
    {
    city=FirstCity; saptr=0;
    while (city)
      {
      if (saptr==cnumbuf[enc]) CitySettings(city);
      saptr++;
      city=(CITYTYPE *) city->next;
      }
    }
  else exok=1;
  }
  while (!exok);
  delete [] lstbuf; delete [] colbuf; delete [] cnumbuf;
  return;
  }

void EditScen(void)
  {
  int cnt,cnt2;
  int scap=Player[0].money;
  int srnk=Player[0].rank+1;
  char ostr[100];
  BYTE sarm=1,scit=1;
  ARMYTYPE *army;
  CITYTYPE *city;
  ARMYTYPE defarmy={0,0,0,7,0,"Def",0,100,10,-1,-1,-1,-1,-1,-1,1,0,0,0,0,0,0,0};
  BYTE exok;
  do
    {
    DrawWindowT(0,0,317,197,"Szenario bearbeiten");
    sprintf(ostr,"Landkarte (Gr\224sse %d):",MapSize);
    DLSOut(ostr,5,15); DLBoxF(5,21,104,120,WG2);
    for (cnt=0; cnt<MapSize; cnt++) for (cnt2=0; cnt2<MapSize; cnt2++) DLSPixF(5+cnt2,21+cnt,64+MapBuf[cnt2+MapSize*cnt]);
    DLSOut("Name",110,15);
    DLSOut("W\204hrung",140,32);
    sprintf(ostr,"St\204dte: %d (%d/%d/%d/%d)",PlrCities(4),PlrCities(0),PlrCities(1),PlrCities(2),PlrCities(3));
    DLSOut(ostr,110,60);
    sprintf(ostr,"Armeen: %d (%d/%d/%d/%d)",PlrArmies(4),PlrArmies(0),PlrArmies(1),PlrArmies(2),PlrArmies(3));
    DLSOut(ostr,110,66);
    ClearIcons();
    CreateIcon(0,5,186,50,"Fertig");
    CreateZone(1,5,21,MapSize-1,MapSize-1,0);
    CreateIcon(2,5,125,48,"St\204dte");
    CreateIcon(3,56,125,48,"Armeen");
    CreateIcon(4,110,75,50,"Neue Armee");
    CreateIcon(10,5,133,48,"Liste");
    CreateTxtB(0,110,21,20,DLSLen(Player[0].name),Player[0].name);
    CreateValB(0,110,32,1000,20000,1000,&scap,"Kapital",1);
    CreateTxtB(1,140,38,10,DLSLen(UPCurrency),UPCurrency);
    CreateValB(1,185,32,1,MaxPRank,1,&srnk,"Rang",1);
    do
      {
      exok=0;
      for (cnt=0; cnt<MapSize; cnt++) for (cnt2=0; cnt2<MapSize; cnt2++) DLSPixF(5+cnt2,21+cnt,64+MapBuf[cnt2+MapSize*cnt]);
      if (scit) { city=FirstCity; while (city) { DLSPixF(5+city->cx,21+city->cy,132+city->owner+1); city=(CITYTYPE *) city->next; } }
      if (sarm) { army=FirstArmy; while (army) { DLSPixF(5+army->cx,21+army->cy,128+army->owner);   army=(ARMYTYPE *) army->next; } }
      switch (EIcIncom(0))
	{
	case -1: case 0: exok=1; break;
	case  1: if (!MapAction(BoundBy(MouseX()-5,0,MapSize-1),BoundBy(MouseY()-21,0,MapSize-1))) exok=2; break;
	case  2: Toggle(scit); exok=2; break;
	case  3: Toggle(sarm); exok=2; break;
	case  4: SetNewArmy(&defarmy); break;
	case 10: CityList();           break;
	}
      }
    while (exok==2);
    }
  while (exok!=1);
  Player[0].money=scap; Player[0].rank=srnk-1;
  Player[1]=Player[2]=Player[3]=Player[0];
  if (Decision("\216nderungen speichern?"))
    SaveGame(1);
  }

// Port: SZENMAKE.PAL was not part of the source release. When it is missing,
// set up the colors the editor uses: the SVI colors, the map tiles at 64+,
// armies at 128+, cities at 132+ (no owner first) and list entries at 140+
// (no owner first), with the player colors of DEBAKEL.AGC.
void DefEditorPalette(void)
  {
  static const BYTE tile[MaxTile][3]={{ 0,10,40},{10,42,10},{30,40,12},{ 0,26, 0},{34,34,34},  // sea plain hill forest mountain
                                      {50,30,18},{56,40,24},{48,48,48},{58,54,16},{60,60,60},  // village town castle fields windmill
                                      {63,50, 0}};                                            // gold mine
  static const BYTE plr[5][3]={{63,63,63},{56,0,0},{0,30,59},{0,49,0},{61,54,0}};
  int cnt;
  DefColors();
  for (cnt=0; cnt<MaxTile; cnt++) SetColor(64+cnt,tile[cnt][0],tile[cnt][1],tile[cnt][2]);
  for (cnt=0; cnt<4; cnt++) SetColor(128+cnt,plr[cnt+1][0],plr[cnt+1][1],plr[cnt+1][2]);
  for (cnt=0; cnt<5; cnt++) SetColor(132+cnt,plr[cnt][0],plr[cnt][1],plr[cnt][2]);
  for (cnt=0; cnt<5; cnt++) SetColor(140+cnt,cnt ? plr[cnt][0]*3/4 : 0,cnt ? plr[cnt][1]*3/4 : 0,cnt ? plr[cnt][2]*3/4 : 0);
  }

void MainPrg(void)
  {
  BYTE exok=0;
  char tstr[256];
  DLLPage(0); DLPPage(0); DLClPage();
  GetPath(tstr); sprintf(SGPath,"%s\\*.SVG",tstr); sprintf(SCPath,"%s\\*.SCN",tstr); SGFile[0]=0;
  sprintf(AGCPath,"%s\\*.AGC",tstr);
  if (!MapBuf || !PolMapBuf) { EmMessage("Nicht genug Speicher!|Programm abgebrochen."); return; }
  if (!LoadDAC("SZENMAKE.PAL")) DefEditorPalette(); // Port: was an error
  Message("RedWolf Design|CLONK 2 Debakel Szenario Editor 1.0|(C) Oktober 1994 M.Bender");
  do
    {
    switch (FormMenu("Szenario Editor","Neues Szenario erstellen|Altes Szenario bearbeiten|Ende",0))
      {
      case -1: case 2: exok=1; break;
      case 0: if (NewScen()) EditScen(); ClearGame(); break;
      case 1: if (LoadGame(1)) EditScen(); ClearGame(); break;
      }
    }
  while (!exok);
  }

//---------------------------- void main(void) -------------------------------

#include <SDL_main.h> // Port: on Windows, SDL2main starts the program at main

int main(int, char **) // Port: int main
  {
  if (InitSVI(1))
    {
    IMsgOut("RedWolf Design CLONK 2 Debakel Szenario Editor 1.0");
    IMsgOut("Allocating Map Memory..."); MapBuf=new BYTE [10000L]; PolMapBuf=new BYTE [10000L];
    randomize();
    MainPrg();
    if (MapBuf) delete [] MapBuf; if (PolMapBuf) delete [] PolMapBuf;
    CloseSVI();
    }
  }