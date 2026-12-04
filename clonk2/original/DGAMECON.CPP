/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 2.0 Debakel Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

//------------------------------- Headers ------------------------------------

#include <dos.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include <stdvga.h>
#include <svi.h>

#include "debakel.h"

//------------------------------- DefNames -----------------------------------

const int DANNum=39,DCNNum=44,DMNNum=8;

char *DefAName[DANNum]={"Ivan","Baltasar","Erik","Hardy","Balduin","JÅrgen","Hagen","Henry","Thor","Loki",
			"Luzifer","Falk","Hugo","Edward","Hermann","Torge","Ulf","Kurt","Horst","Harald",
			"Friedrich","Bert","Konrad","Rudi","Jansen","Hader","Patrik","Kalle","Zodiak","Ruprecht",
			"Wolf","Dieter","Karl","Achim","Dietmar","Oskar","Rudolph","Volker","Helmut"};
BYTE DefANameU[DANNum];
char *DefCName[DCNNum]={"Bîkelberg","Hausendorf","Schwarzstein","Baumstadt","Geierburg","Reierbach","Rotwald",
			"Gamsmark","Vornholz","Waldheim","Apfeldorn","Moosfelsen","Fuchstal","Hirschwald","Kornstadt",
			"Unterholz","Oberholz","Gîbelfeld","BrandhÅgel","Fleddermoor","Marderstedt","Haudeich",
			"Lammspringe","Falkenhorst","Altenberge","Bodenburg","MÅhlhausen","Brakeldorf","Alswede",
			"Wolkenstein","Lîwenstein","Tannhausen","Wiesenfeld","Erdhausen","Wolfhagen","Morskirchen",
			"Winterbach","Dorningen","Betzenstein","Ransbach","Hohenburg","Wolfrat","SteinbrÅck","Wolfenstein"};
BYTE DefCNameU[DCNNum];
char *DefMName[DMNNum]={"Reisswolf","Zerfetzer","KrÅmel","Berserker","Backenzahn","Tunichtgut","Zahnstein","Predator"};
BYTE DefMNameU[DMNNum];

void ClearDefNames(void)
  {
  ZeroMem(DefANameU,DANNum);
  ZeroMem(DefCNameU,DCNNum);
  ZeroMem(DefMNameU,DMNNum);
  }

char *GetDefAName(void)
  {
  int cptr;
  BYTE allused=1;
  for (cptr=0; cptr<DANNum; cptr++) if (!DefANameU[cptr]) allused=0;
  if (allused) ZeroMem(DefANameU,DANNum);
  cptr=random(DANNum);
  while (DefANameU[cptr]) { cptr++; if (cptr>=DANNum) cptr=0; }
  DefANameU[cptr]=1;
  return DefAName[cptr];
  }

char *GetDefCName(void)
  {
  int cptr;
  BYTE allused=1;
  for (cptr=0; cptr<DCNNum; cptr++) if (!DefCNameU[cptr]) allused=0;
  if (allused) ZeroMem(DefCNameU,DCNNum);
  cptr=random(DCNNum);
  while (DefCNameU[cptr]) { cptr++; if (cptr>=DCNNum) cptr=0; }
  DefCNameU[cptr]=1;
  return DefCName[cptr];
  }

char *GetDefMName(void)
  {
  int cptr;
  BYTE allused=1;
  for (cptr=0; cptr<DMNNum; cptr++) if (!DefMNameU[cptr]) allused=0;
  if (allused) ZeroMem(DefMNameU,DMNNum);
  cptr=random(DMNNum);
  while (DefMNameU[cptr]) { cptr++; if (cptr>=DMNNum) cptr=0; }
  DefMNameU[cptr]=1;
  return DefMName[cptr];
  }

//-------------------------- Extern Functions --------------------------------

extern PLAYERTYPE Player[4];
extern ARMYTYPE *FirstArmy,*LastArmy;
extern CITYTYPE *FirstCity,*LastCity;
extern int Round;
extern BYTE CPlr;
extern WEATHERTYPE Weather;
extern BYTE *MapBuf,*PolMapBuf;
extern int MapSize;
extern int GameLevel;
extern char SGFile[20],SGPath[256],SCPath[256];
extern char UPCurrency[11];
extern BYTE UPMapInfo,UPPolMap,UPWeather,UPSpeed,UPAutoBat;
extern BYTE CPGE;

extern void CreateMap(BYTE tpge, int tx, int ty, int wdt, int hgt);
extern BYTE HexTile(HEXLOC mpos);

extern BYTE Regd(void);
extern void EnterPassword(void);

//--------------------------- Game Functions -------------------------------

ARMYTYPE *ArmyAtHex(HEXLOC hloc)
  {
  ARMYTYPE *aptr=FirstArmy;
  while (aptr)
    {
    if ((aptr->cx==hloc.x) && (aptr->cy==hloc.y)) return aptr;
    aptr=(ARMYTYPE *) aptr->next;
    }
  return 0;
  }

CITYTYPE *CityAtHex(HEXLOC hloc)
  {
  CITYTYPE *aptr=FirstCity;
  while (aptr)
    {
    if ((aptr->cx==hloc.x) && (aptr->cy==hloc.y)) return aptr;
    aptr=(CITYTYPE *) aptr->next;
    }
  return 0;
  }

HEXLOC RandomLoc(int ttype=-1)
  {
  int cnt;
  HEXLOC tval,rval;
  tval.x=random(MapSize-2)+1; tval.y=random(MapSize-2)+1;
  for (cnt=0; cnt<MapSize; cnt++)
    {
    rval.x=BoundBy(tval.x-cnt,1,MapSize-1); rval.y=BoundBy(tval.y-cnt,1,MapSize-1);
    if ((ttype>=0) ? (HexTile(rval)==ttype) : HexTile(rval)) return rval;
    rval.x=BoundBy(tval.x+cnt,1,MapSize-1); rval.y=BoundBy(tval.y-cnt,1,MapSize-1);
    if ((ttype>=0) ? (HexTile(rval)==ttype) : HexTile(rval)) return rval;
    rval.x=BoundBy(tval.x-cnt,1,MapSize-1); rval.y=BoundBy(tval.y+cnt,1,MapSize-1);
    if ((ttype>=0) ? (HexTile(rval)==ttype) : HexTile(rval)) return rval;
    rval.x=BoundBy(tval.x+cnt,1,MapSize-1); rval.y=BoundBy(tval.y+cnt,1,MapSize-1);
    if ((ttype>=0) ? (HexTile(rval)==ttype) : HexTile(rval)) return rval;
    }
  rval.x=-1; rval.y=-1;
  return rval;
  }

DWRD PlrPeople(BYTE plr, BYTE all)
  {
  DWRD rval=0;
  CITYTYPE *city=FirstCity;
  ARMYTYPE *army=FirstArmy;
  while (city) { if (city->owner==plr) rval+=city->pop; city=(CITYTYPE *) city->next; }
  if (all) while (army) { if (army->owner==plr)  rval+=army->clonks+1; army=(ARMYTYPE *) army->next; }
  return rval;
  }

int PlrCities(BYTE plr)
  {
  int rval=0; CITYTYPE *city=FirstCity;
  while (city) { if ((plr>3) || (city->owner==plr)) rval++; city=(CITYTYPE *) city->next; } return rval;
  }

WORD PlrLand(BYTE plr)
  {
  WORD rval=0;
  int xcnt,ycnt;
  DLLPage(MAPPage);
  for (xcnt=0; xcnt<MapSize; xcnt++)
    for (ycnt=0; ycnt<MapSize; ycnt++)
      if (DLGPixF(200+xcnt,ycnt)==plr)
	rval++;
  DLLPage(CPGE);
  return rval;
  }

WORD PlrArmies(BYTE plr)
  {
  WORD rval=0; ARMYTYPE *army=FirstArmy;
  while (army) { if ((plr>3) || (army->owner==plr)) rval++; army=(ARMYTYPE *) army->next; } return rval;
  }

WORD PlrSoldiers(BYTE plr)
  {
  WORD rval=0; ARMYTYPE *army=FirstArmy;
  while (army) { if (army->owner==plr) rval+=army->clonks+1; army=(ARMYTYPE *) army->next; } return rval;
  }

BYTE LoadGame(BYTE type) // Type: 0 SVG  1 SCN
  {
  int cnt,fhnd;
  SAVEGAMEHEADER sgh;
  CITYTYPE *ccity;
  ARMYTYPE *carmy;
  char tstr[256]; tstr[0]=0;
  ClearDefNames();
  if (!FileSelect(type ? "Szenario laden" : "Altes Spiel laden",type ? SCPath : SGPath,tstr) || !tstr[0]) return 0;
  EnforceExtension(tstr,type ? ".SCN" : ".SVG"); GetFileName(tstr,SGFile);
  if (!DOSOpen(tstr,&fhnd)) { Message("Datei nicht gefunden"); return 0; }
  if (!DOSRead(fhnd,&sgh,sizeof(SAVEGAMEHEADER)) || !DOSRead(fhnd,MapBuf,10000L) || !DOSRead(fhnd,PolMapBuf,10000L))
    { DOSClose(fhnd); Message("Diskettenfehler!"); return 0; }
  if (type) { if (!DLSEqual(sgh.id,"CL2Scn")) { DOSClose(fhnd); Message("Datei enthÑlt kein|Clonk 2 Debakel-Szenario"); return 0; } }
  else { if (!DLSEqual(sgh.id,"CL2Svg")) { DOSClose(fhnd); Message("Datei enthÑlt keinen|Clonk 2 Debakel-Spielstand"); return 0; } }
  GameLevel=sgh.glev; Round=sgh.rnd; CPlr=sgh.cplr; MapSize=sgh.msiz;
  Weather=sgh.weather;
  DLSCopy(sgh.upcur,UPCurrency,10);
  UPMapInfo=sgh.upinf; UPPolMap=sgh.uppol; UPWeather=sgh.upwet; UPSpeed=sgh.upspd;
  for (cnt=0; cnt<4; cnt++) Player[cnt]=sgh.player[cnt];
  for (cnt=0; cnt<sgh.cnum; cnt++)
    {
    if (!(ccity=new CITYTYPE)) { DOSClose(fhnd); Message("Nicht genug Speicher!"); return 0; }
    if (!DOSRead(fhnd,ccity,sizeof(CITYTYPE)))
      { DOSClose(fhnd); Message("Diskettenfehler!"); return 0; }
    if (!LastCity) LastCity=ccity;
    if (FirstCity) FirstCity->prev=ccity;
    ccity->next=FirstCity; ccity->prev=0; FirstCity=ccity;
    }
  for (cnt=0; cnt<sgh.anum; cnt++)
    {
    if (!(carmy=new ARMYTYPE)) { DOSClose(fhnd); Message("Nicht genug Speicher!"); return 0; }
    if (!DOSRead(fhnd,carmy,sizeof(ARMYTYPE)))
      { DOSClose(fhnd); Message("Diskettenfehler!"); return 0; }
    if (!LastArmy) LastArmy=carmy;
    if (FirstArmy) FirstArmy->prev=carmy;
    carmy->next=FirstArmy; carmy->prev=0; FirstArmy=carmy;
    }
  UPAutoBat=0;
  DOSClose(fhnd);
  return 1;
  }

void SaveGame(BYTE type) // Type: 0 SVG  1 SCN
  {
  int cnt,fhnd;
  SAVEGAMEHEADER sgh;
  ARMYTYPE *carmy=FirstArmy;
  CITYTYPE *ccity=FirstCity;
  char tstr[256]; DLSCopy(SGFile,tstr,12); if (SGFile[0]) EnforceExtension(tstr,type ? ".SCN" : ".SVG");
  if (!FileSelect(type ? "Szenario speichern" : "Spielstand speichern",type ? SCPath : SGPath,tstr) || !tstr[0])
    { if (!type) BMove(CPGE ? 0 : 1,220,0,CPGE,220,0,100,200,0,0); return; }
  EnforceExtension(tstr,type ? ".SCN" : ".SVG"); GetFileName(tstr,SGFile);
  DLSCopy(type ? "CL2Scn" : "CL2Svg",sgh.id,6);
  sgh.glev=GameLevel; sgh.msiz=MapSize;
  sgh.rnd=Round; sgh.cplr=CPlr;
  sgh.weather=Weather;
  DLSCopy(UPCurrency,sgh.upcur,10);
  sgh.upinf=UPMapInfo; sgh.uppol=UPPolMap; sgh.upwet=UPWeather; sgh.upspd=UPSpeed;
  for (cnt=0; cnt<4; cnt++) sgh.player[cnt]=Player[cnt];
  sgh.cnum=sgh.anum=0;
  while (ccity) { sgh.cnum++; ccity=(CITYTYPE *) ccity->next; } ccity=FirstCity;
  while (carmy) { sgh.anum++; carmy=(ARMYTYPE *) carmy->next; } carmy=FirstArmy;
  if (!type)
    {
    DLLPage(MAPPage); for (cnt=0; cnt<MapSize*MapSize; cnt++)
      { MapBuf[cnt]=DLGPixF(cnt%MapSize,cnt/MapSize); PolMapBuf[cnt]=DLGPixF(200+cnt%MapSize,cnt/MapSize); }
    }
  DLLPage(CPGE);
  if (!DOSCreate(tstr,&fhnd)) { Message("Diskettenfehler!"); return; }
  if (!DOSWrite(fhnd,&sgh,sizeof(SAVEGAMEHEADER)) || !DOSWrite(fhnd,MapBuf,10000L) || !DOSWrite(fhnd,PolMapBuf,10000L))
    { DOSClose(fhnd); Message("Diskettenfehler!"); return; }
  while (ccity)
    if (!DOSWrite(fhnd,ccity,sizeof(CITYTYPE)))
      { DOSClose(fhnd); Message("Diskettenfehler!"); return; }
    else ccity=(CITYTYPE *) ccity->next;
  while (carmy)
    if (!DOSWrite(fhnd,carmy,sizeof(ARMYTYPE)))
      { DOSClose(fhnd); Message("Diskettenfehler!"); return; }
    else carmy=(ARMYTYPE *) carmy->next;
  DOSClose(fhnd);
  Message(type ? "Szenario wurde gespeichert" : "Spielstand wurde gespeichert.");
  if (!type) BMove(CPGE ? 0 : 1,220,0,CPGE,220,0,100,200,0,0);
  }

void InitWeather(void)
  {
  int cnt;
  Weather.wdir=random(360); Weather.wstr=random(100);
  ZeroMem(Weather.clstat,MaxCloud);
  for (cnt=0; cnt<MaxCloud*MapSize/100; cnt++)
    {
    Weather.clstat[cnt]=random(10)+1;
    Weather.clloc[cnt].x=random(MapSize); Weather.clloc[cnt].y=random(MapSize);
    }
  }

ARMYTYPE *NewArmy(BYTE owner, int cx, int cy, int acp, int exp, char *name, BYTE rank, BYTE cstr, BYTE clonks, BYTE face, BYTE hair)
  {
  ARMYTYPE *newarmy;
  int cnt;
  if (!(newarmy=new ARMYTYPE)) return NULL;
  newarmy->owner=owner;
  newarmy->cx=cx; newarmy->cy=cy;
  newarmy->acp=acp; newarmy->exp=exp;
  DLSCopy(name,newarmy->name,15);
  newarmy->rank=rank; newarmy->cstr=cstr; newarmy->clonks=clonks;
  for (cnt=0; cnt<6; cnt++) newarmy->load[cnt]=-1;
  newarmy->since=Round; newarmy->won=newarmy->retr=0;
  newarmy->face=face; newarmy->hair=hair;
  newarmy->gfxs=0;
  if (!LastArmy) LastArmy=newarmy;
  if (FirstArmy) FirstArmy->prev=newarmy;
  newarmy->prev=0; newarmy->next=FirstArmy; FirstArmy=newarmy;
  return newarmy;
  }

void DeleteArmy(ARMYTYPE *army)
  {
  if (army->prev && army->next)
    { ((ARMYTYPE *) army->prev)->next=army->next; ((ARMYTYPE *) army->next)->prev=army->prev; }
  if (army->prev && !army->next)
    { ((ARMYTYPE *) army->prev)->next=0; LastArmy=(ARMYTYPE *) army->prev; }
  if (!army->prev && army->next)
    { ((ARMYTYPE *) army->next)->prev=0; FirstArmy=(ARMYTYPE *) army->next; }
  if (!army->prev && !army->next)
    { FirstArmy=0; LastArmy=0; }
  delete army;
  }

CITYTYPE *NewCity(int owner, int cx, int cy, char *name, BYTE type)
  {
  CITYTYPE *newcity;
  if (!(newcity=new CITYTYPE)) return NULL;
  newcity->owner=owner;
  newcity->cx=cx; newcity->cy=cy;
  DLSCopy(name,newcity->name,15);
  newcity->type=type;
  switch (type)
    {
    case 0: newcity->pop=300+random(500); break;
    case 1: newcity->pop=1000+random(200); break;
    case 2: newcity->pop=200+random(100); break;
    }
  newcity->fields=newcity->wmills=0;
  newcity->ocby=-1; newcity->ocdur=0;
  if (!LastCity) LastCity=newcity;
  if (FirstCity) FirstCity->prev=newcity;
  newcity->prev=0; newcity->next=FirstCity;
  FirstCity=newcity;
  return newcity;
  }

void DeleteCity(CITYTYPE *city)
  {
  if (city->prev && city->next)
    { ((CITYTYPE *) city->prev)->next=city->next; ((CITYTYPE *) city->next)->prev=city->prev; }
  if (city->prev && !city->next)
    { ((CITYTYPE *) city->prev)->next=0; LastCity=(CITYTYPE *) city->prev; }
  if (!city->prev && city->next)
    { ((CITYTYPE *) city->next)->prev=0; FirstCity=(CITYTYPE *) city->next; }
  if (!city->prev && !city->next)
    { FirstCity=0; LastCity=0; }
  delete city;
  }

void PlotRndCity(BYTE type)
  {
  HEXLOC tloc=RandomLoc();
  if (!Inside(tloc.x,2,MapSize-3) || !Inside(tloc.y,2,MapSize-3)) return;
  DLLPage(MAPPage);
  DLSPixF(tloc.x,tloc.y,5+type);
  }

void CMSubPercent(int pcnt)
  {
  DLNoViewport(); UpdatePBox(0,pcnt);
  DLLPage(MAPPage); DLViewport(0,0,100,100);
  }

void NewMap(void)
  {
  int cnt,cnum;
  CreatePBox(0,"Erstelle Spielwelt...");
  CreateMap(MAPPage,0,0,110,110);
  cnum=random(10); for (cnt=0; cnt<(30+cnum)*MapSize/100; cnt++) PlotRndCity(0);
  cnum=random(10); for (cnt=0; cnt<(25+cnum)*MapSize/100; cnt++) PlotRndCity(1);
  cnum=random(10); for (cnt=0; cnt<(20+cnum)*MapSize/100; cnt++) PlotRndCity(2);
  }

HEXLOC PlayerLoc(BYTE plr)
  {
  int cnt;
  int safety=0;
  HEXLOC rval,cloc;
  rval.x=MapSize/4+(MapSize/2)*(plr%2);
  rval.y=MapSize/4+(MapSize/2)*(plr/2);
  for (cnt=0; cnt<MapSize/4-2; cnt++)
    {
    cloc.x=rval.x-cnt; cloc.y=rval.y-cnt;
    if (HexTile(cloc) && !Inside(HexTile(cloc),5,7)) return cloc;
    cloc.x=rval.x+cnt; cloc.y=rval.y+cnt;
    if (HexTile(cloc) && !Inside(HexTile(cloc),5,7)) return cloc;
    }
  while ((!HexTile(rval) || Inside(HexTile(rval),5,7)) && (safety<10000))
    { rval.x++; if (rval.x>=MapSize-1) { rval.x=1; rval.y++; if (rval.y>=MapSize-1) rval.y=0; } safety++; }
  if (safety>=10000) EmMessage("Programmfehler|Konnte Spieler nicht plazieren!");
  return rval;
  }

int GetMapSize(void)
  {
  int rval=70,lstdrv=rval;
  int cic=0;
  char ostr[10];
  BYTE exok=0;
  DrawWindowT(100,20,220,110,"Kartengrîsse");
  ClearIcons();
  CreateIcon(0,150,100,20,"OK");
  CreateIcon(1,109,90,40,"Kleiner");
  CreateIcon(2,170,90,40,"Grîsser");
  DLFrameF(134,34,185,85,WB2);
  do
    {
    sprintf(ostr,"%03d",rval); DLSOutF(ostr,160,91,WT1,1,1);
    if (rval>=lstdrv) DLBoxF(135,35,135+rval/2-1,35+rval/2-1,CBL);
    if (rval<=lstdrv) if (rval<100) { DLBoxF(135,35+rval/2,184,84,WB1); DLBoxF(135+rval/2,35,184,84,WB1); }
    lstdrv=rval;
    switch (EIcIncom(&cic))
      {
      case -1: return -1;
      case  0: exok=1; break;
      case  1: if (rval>50) rval-=10; break;
      case  2: if (rval<100) rval+=10; break;
      }
    }
  while (!exok);
  return rval;
  }

BYTE NewGame(void)
  {
  int cnt,cnt2;
  BYTE pnum;
  HEXLOC tloc;
  char tstr[20],tstr2[256];
  ClearDefNames();
  pnum=FormAlert("Wieviele Spieler treten|zum Debakel an?","2|3|4",0)+2;
  if (!Inside(pnum,2,4)) return 0;
  GameLevel=FormAlert("Schwierigkeitsgrad","Leicht|Mittel|Schwer",0);
  if (GameLevel==-1) return 0;
  MapSize=GetMapSize();
  if (MapSize==-1) return 0;
  Round=1;
  NewMap();
  DLLPage(MAPPage);
  for (cnt=0; cnt<MapSize; cnt++) for (cnt2=0; cnt2<MapSize; cnt2++)
    if (Inside(DLGPixF(cnt,cnt2),5,7))
      if (!NewCity(-1,cnt,cnt2,GetDefCName(),DLGPixF(cnt,cnt2)-5))
	{ EmMessage("Nicht genug Speicher|Spiel abgebrochen"); return 0; }
  for (cnt=0; cnt<4; cnt++) { Player[cnt].name[0]=0; Player[cnt].status=0; }
  for (cnt=0; cnt<pnum; cnt++)
    {
    DLLPage(0);
    sprintf(tstr2,"Spieler %d, wie ist Ihr Name?",cnt+1);
    if (!LineInput(tstr2,Player[cnt].name,20)) return 0;
    if (!Player[cnt].name[0]) sprintf(Player[cnt].name,"Spieler %d",cnt+1);
    Player[cnt].status=1;
    Player[cnt].money=1000; Player[cnt].income=Player[cnt].lincome=0;
    Player[cnt].rank=0;
    Player[cnt].tax=20-5*GameLevel;
    Player[cnt].pmood=50;
    Player[cnt].popb=Player[cnt].popd=Player[cnt].popj=Player[cnt].popm=0;
    Player[cnt].prel[0]=Player[cnt].prel[1]=Player[cnt].prel[2]=Player[cnt].prel[3]=50;
    tloc=PlayerLoc(cnt); DLSPixF(tloc.x,tloc.y,7); DLLPage(0);
    sprintf(tstr2,"%s, wie heisst Ihre Heimatstadt?",Player[cnt].name); tstr[0]=0;
    if (!LineInput(tstr2,tstr,15)) return 0;
    if (!tstr[0]) DLSCopy(GetDefCName(),tstr,15);
    if (!NewCity(cnt,tloc.x,tloc.y,tstr,2) || !NewArmy(cnt,tloc.x,tloc.y,7,0,GetDefAName(),0,100,10,random(MaxFace),random(MaxHair)))
      { EmMessage("Nicht genug Speicher|Spiel abgebrochen"); return 0; }
    }
  CPlr=0;
  InitWeather();
  DLLPage(MAPPage); for (cnt=0; cnt<MapSize*MapSize; cnt++)
    { MapBuf[cnt]=DLGPixF(cnt%MapSize,cnt/MapSize); PolMapBuf[cnt]=4; }
  UPMapInfo=2; UPPolMap=0; UPWeather=0; UPSpeed=7; UPAutoBat=0;
  DLSCopy("Taler",UPCurrency,15);
  SGFile[0]=0;
  return 1;
  }

BYTE LoadScenario(void)
  {
  int cnt,cnt2;
  BYTE pnum;
  HEXLOC tloc;
  ARMYTYPE *carmy;
  CITYTYPE *ccity;
  char tstr[20],tstr2[256];
  if (!LoadGame(1)) return 0;
  if (!Regd())
    if (!(DLSEqual(Player[0].name,"kleines debakel") || DLSEqual(Player[0].name,"mittleres debakel") || DLSEqual(Player[0].name,"grosses debakel")))
      { if (Decision("In der nicht registrierten Version|sind nur die drei 'Debakel' Szenarien verfÅgbar.|Passwort jetzt eingeben?")) EnterPassword(); return 0; }
  DLLPage(MAPPage); for (cnt=0; cnt<MapSize; cnt++) for (cnt2=0; cnt2<MapSize; cnt2++) DLSPixF(cnt2,cnt,MapBuf[cnt2+cnt*MapSize]); DLLPage(0);
  ClearDefNames();
  sprintf(tstr2,"Wieviele Spieler treten|zum Szenario %s an?",Player[0].name);
  pnum=FormAlert(tstr2,"2|3|4",0)+2;
  if (!Inside(pnum,2,4)) return 0;
  GameLevel=FormAlert("Schwierigkeitsgrad","Leicht|Mittel|Schwer",0);
  if (GameLevel==-1) return 0;
  for (cnt=0; cnt<4; cnt++) { Player[cnt].name[0]=0; Player[cnt].status=0; }
  for (cnt=0; cnt<pnum; cnt++)
    {
    DLLPage(0);
    sprintf(tstr2,"Spieler %d, wie ist Ihr Name?",cnt+1);
    if (!LineInput(tstr2,Player[cnt].name,20)) return 0;
    if (!Player[cnt].name[0]) sprintf(Player[cnt].name,"Spieler %d",cnt+1);
    Player[cnt].status=1;
    Player[cnt].income=Player[cnt].lincome=0;
    Player[cnt].tax=20-5*GameLevel;
    Player[cnt].pmood=50;
    Player[cnt].popb=Player[cnt].popd=Player[cnt].popj=Player[cnt].popm=0;
    Player[cnt].prel[0]=Player[cnt].prel[1]=Player[cnt].prel[2]=Player[cnt].prel[3]=50;
    if (!PlrArmies(cnt))
      {
      tloc=PlayerLoc(cnt);
      if (!NewArmy(cnt,tloc.x,tloc.y,7,0,GetDefAName(),0,100,10,random(MaxFace),random(MaxHair)))
	{ EmMessage("Nicht genug Speicher|Spiel abgebrochen"); return 0; }
      }
    }
  for (cnt=0; cnt<4; cnt++)
    if (!Player[cnt].status)
      {
      carmy=FirstArmy; while (carmy) { if (carmy->owner==cnt) DeleteArmy(carmy); carmy=(ARMYTYPE *) carmy->next; }
      ccity=FirstCity; while (ccity) { if (ccity->owner==cnt) ccity->owner=-1;   ccity=(CITYTYPE *) ccity->next; }
      }
  UPMapInfo=2; UPPolMap=0; UPWeather=0; UPAutoBat=0;
  return 1;
  }

void ClearGame(void)
  {
  ARMYTYPE *nextarmy;
  CITYTYPE *nextcity;
  if (FirstArmy)
    while (FirstArmy->next)
      {
      nextarmy=(ARMYTYPE *) FirstArmy->next;
      delete FirstArmy;
      FirstArmy=nextarmy;
      }
  FirstArmy=0; LastArmy=0;
  if (FirstCity)
    while (FirstCity->next)
      {
      nextcity=(CITYTYPE *) FirstCity->next;
      delete FirstCity;
      FirstCity=nextcity;
      }
  FirstCity=0; LastCity=0;
  }

//---------------------------- Code Message ---------------------------------

const char *codemsg2="Password: HOKUSPOKUS";