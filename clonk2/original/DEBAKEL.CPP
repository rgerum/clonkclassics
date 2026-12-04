/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 2.0 Debakel Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

/* Clonk 2 was coded from 09-21-1994 through 11-15-1994 in 55 days */

//------------------------------- Headers ------------------------------------

#include <dos.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include <stdvga.h>
#include <svi.h>
#include <sprite.h>
#include <sound.h>

#include "debakel.h"
#include "debconf.h"

//----------------------- Global Output Buffer Array ------------------------

char ostr[500];

//----------------------- Global Game Data Variables -------------------------

PLAYERTYPE Player[4];
ARMYTYPE *FirstArmy=0,*LastArmy=0;
CITYTYPE *FirstCity=0,*LastCity=0;
WEATHERTYPE Weather;
int Round; BYTE CPlr;
int MapSize; BYTE *MapBuf,*PolMapBuf;
int GameLevel;

char UPCurrency[11]={"Taler"};
BYTE UPMapInfo=2,UPPolMap=0,UPWeather=0,UPAutoBat=0;
BYTE UPSpeed=7;

BYTE CPGE; int CMX,CMY;

char SGFile[20],SGPath[256],SCPath[256];

int StartTime,PlayTime;

//----------------------------- Sprite Data ----------------------------------

BSPRITE ArmySpr[16];
BSPRITE MonsSpr;

//------------------------------ Sound Data ----------------------------------

const MaxSound=4;
VOCTYPE DSound[MaxSound];

//------------------------------ Data Bank -----------------------------------

LOADTYPE LoadData[MaxLoad]={"Katapult",1500,0,2,"Schnellfeuerkatapult",3000,2,2,"Boot",1000,1,2,"Heissluftballon",3000,3,0};
char *RankName[MaxRank+1]={"FÑhnrich","Lieutenant","Hauptmann","Major","Oberst","General","Monsterhorde"};
int   RankAdvance[MaxRank]={15,30,80,150,300,0};
char *PRankName[MaxPRank]={"Freiherr","Baron","Graf","Burggraf","Landgraf","Markgraf","Herzog","Grossherzog","Erzherzog","Kînig"};
char *TileName[MaxTile]={"Meer","Ebene","HÅgel","Wald","Gebirge","Dorf","Stadt","Burg","Felder","WindmÅhle","Goldmine"};
BYTE  TileACP[MaxTile]={1,1,2,2,4,1,2,3,2,2,4};
int   TileHgt[MaxTile]={0,20,80,35,130,20,30,50,25,30,120};
int   TileVal[MaxTile]={0,1,1,2,1,3,5,7,10,15,100};
char *MoodName[10]={"wÅtend","zornig","verÑrgert","enttÑuscht","pessimistisch","zufrieden","wohlgesonnen","heiter","frîhlich","glÅcklich"};
char *PRelName[10]={"Krieg","verfeindet","konflikttrÑchtig","gespannt","belanglos","friedlich","entspannt","befreundet","kooperativ","Allianz"};

//------------------------- Extern Program Parts -----------------------------

extern BYTE BattleSequence(BSSTATUS &bsa);
extern void AutomaticBattle(BSSTATUS &bsa, BYTE tile1, BYTE tile2);
extern void Intro(void);
extern void Credits(void);
extern void ShareNotice(void);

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

//---------------------- Password and Registration ---------------------------

void EnterPassword(void)
  {
  static BYTE passwb[15]={183,176,169,175,165,166,169,168,183,169,168,182,182,169,172};
  char *sptr,passw[16];
  int cnt;
  for (cnt=0; cnt<15; cnt++) passw[cnt]=passwb[14-cnt]-100; passw[15]=0;
  ostr[0]=0;
  if (LineInput("Passwort:",ostr,20) && ostr[0])
    {
    sptr=ostr; while (*sptr) { if (Inside(*sptr,97,122)) *sptr-=32; sptr++; }
    if ((DLSLen(ostr)==15) && DLSEqual(ostr,passw))
      { conf.regd=3222987523; Message("Vielen Dank fÅr Eure aufrichtige|UnterstÅtzung des Shareware-Markts|und seiner Programmierer!"); }
    else if ((DLSLen(ostr)==10) && DLSEqual(ostr,"HOKUSPOKUS")) Message("Mann, so einen schlauen Hacker wie Dich|hat die Welt noch nicht gesehen!");
	 else Message("Und tschÅss...");
    }
  }

int RunMinutes(void)
  {
  return RTCTime(0x02);
  }

int ElapsedTime(void)
  {
  int runtime;
  runtime=RunMinutes();
  if (runtime<StartTime) runtime+=60;
  return (runtime-StartTime);
  }

//-------------------------------- HexMap ------------------------------------

void HexMap(BYTE tpge, int tx, int ty, BYTE wdt, BYTE hgt, BYTE mspge, int msx, int msy, int msx2, int msy2, BYTE tspge)
  {
  static BYTE tmask[32]; // have prepared globally to incr. speed
  int xcnt,ycnt;
  BYTE mtile,mptile,bct,bcb,bcl,bcr;
  CreateMask(tmask,tspge,0,16,16,16);
  for (ycnt=0; ycnt<hgt; ycnt++)
    for (xcnt=0; xcnt<wdt; xcnt++)
      {
      bct=bcb=bcl=bcr=0;
      if (!ycnt && !(xcnt%2)) bct=1;
      if ((ycnt==hgt-1) && (xcnt%2)) bcb=1;
      if (!xcnt) bcl=1;
      if (xcnt==wdt-1) bcr=1;
      DLLPage(mspge); mtile=DLGPixF(msx+xcnt,msy+ycnt);
      if (UPPolMap && (mtile<MaxTile)) { mptile=DLGPixF(msx2+xcnt,msy2+ycnt); if (mptile<4) mtile+=MaxTile*(mptile+2); }
      if (!(bct+bcb+bcl+bcr))
	BMove(tspge,16*(mtile%MaxTile),16+16*(mtile/MaxTile),tpge,tx-12+12*xcnt,ty-8+16*ycnt+8*(xcnt%2),16,16,FP_SEG(tmask),FP_OFF(tmask));
      else
	if (bcl+bcr)
	  TBMove(tspge,16*(mtile%MaxTile)+12*bcl,16+8*bct+16*(mtile/MaxTile),tpge,tx-12+12*xcnt+12*bcl,ty-8+16*ycnt+8*(xcnt%2)+8*bct,16-12*(bcl+bcr),16-8*(bct+bcb));
	else
	  BMove(tspge,16*(mtile%MaxTile),16+8*bct+16*(mtile/MaxTile),tpge,tx-12+12*xcnt,ty-8+16*ycnt+8*(xcnt%2)+8*bct,16,16-8*(bct+bcb),FP_SEG(tmask+16*bct),FP_OFF(tmask+16*bct));
      }
  }

BYTE C2HSubNT(int cx, int cy)
  {
  if (cy>7) cy=15-cy;
  cy/=2;
  return (cx>cy);
  }

HEXLOC Com2Hex(int cmx, int cmy, int mx, int my)
  {
  HEXLOC rval;
  rval.x=(mx+8)/12;
  if ((mx+8)%12>7)
    if (C2HSubNT(((mx+8)%12)-8,(my+8*(rval.x%2==0))%16)) rval.x+=1;
  rval.y=(my+8-8*(rval.x%2))/16;
  rval.x+=cmx; rval.y+=cmy;
  return rval;
  }

BYTE HexTile(HEXLOC mpos)
  {
  DLLPage(MAPPage);
  return DLGPixF(mpos.x,mpos.y);
  }

int HexDistance(int x1, int y1, int x2, int y2)
  {
  return sqrt((x1-x2)*(x1-x2)+(y1-y2)*(y1-y2));
  }

int HexDis(HEXLOC loc1, HEXLOC loc2)
  {
  return HexDistance(loc1.x,loc1.y,loc2.x,loc2.y);
  }

//------------------------- Supporting Functions -----------------------------

void CreateNOIcons(void)
  {
  ClearIcons();
  CreateZone(0,0,16,219,183,0);
  CreateZone(1,0,0,219,15,0);
  CreateZone(2,269,149,49,49,0);
  CreateZone(3,224,100,15,15,0);
  CreateZone(4,221,41,39,39,0);
  CreateZone(5,220,82,95,15,0);
  CreateZone(6,220,0,99,39,0);
  CreateIcon(10,221,133,31,"ZurÅck");
  CreateIcon(11,254,133,31,"Karte");
  CreateIcon(12,287,133,31,"Weiter");
  CreateIcon(13,221,141,31,"Info");
  CreateIcon(14,254,141,31,"Polit");
  CreateIcon(15,287,141,31,"Wetter");
  CreateIcon(20,221,184,46,"Optionen");
  CreateIcon(21,221,192,46,"Fertig");
  CreateIcon(22,221,149,46,"Status");
  }

void ClearGFXStati(void)
  {
  ARMYTYPE *carmy=FirstArmy;
  while (carmy) { carmy->gfxs=0; carmy=(ARMYTYPE *) carmy->next; }
  }

int RainAtHex(HEXLOC hloc)
  {
  long rain=0;
  int cnt,dist;
  for (cnt=0; cnt<MaxCloud; cnt++)
    if (Weather.clstat[cnt])
      {
      dist=HexDis(hloc,Weather.clloc[cnt])+1;
      if (dist<5)
	if (dist==0) EmMessage("Programmfehler|Division durch Null");
	else rain+=1000*Weather.clstat[cnt]/dist;
      }
  return BoundBy(rain,0,10000);
  }

//-------------------- Supporting Drawing Functions -------------------------------

void DrawCities(BYTE tpge, int mx, int my)
  {
  CITYTYPE *ccity;
  ccity=FirstCity;
  int dtx,dty;
  while (ccity)
    {
    if (Inside(ccity->cx,mx+1,mx+18) && Inside(ccity->cy,my+1-(ccity->cx%2),my+11-(ccity->cx%2)))
      {
      DLLPage(tpge);
      dtx=-12+12*(ccity->cx-mx); dty=16-8+16*(ccity->cy-my)+8*((ccity->cx-mx)%2);
      if (ccity->owner>=0) { DLFrameF(dtx+4,dty,dtx+8,dty+3,WT1); DLBoxF(dtx+5,dty+1,dtx+7,dty+2,32+4*ccity->owner+1); }
      }
    ccity=(CITYTYPE *) ccity->next;
    }
  }

void DrawArmies(BYTE tpge, int mx, int my)
  {
  ARMYTYPE *carmy;
  carmy=FirstArmy;
  BYTE sptd;
  HEXLOC cloc;
  while (carmy)
    {
    if (Inside(carmy->cx,mx+1,mx+18) && Inside(carmy->cy,my+1-(carmy->cx%2),my+11-(carmy->cx%2)))
      if (carmy->rank==MaxRank)
	BSprite(&MonsSpr,tpge,-12+12*(carmy->cx-mx),16-8+16*(carmy->cy-my)+8*((carmy->cx-mx)%2));
      else
	{
	cloc.x=carmy->cx; cloc.y=carmy->cy;
	sptd=carmy->owner;
	if (carmy->gfxs==2) sptd+=12;
	else if (HexTile(cloc)%MaxTile==0) sptd+=8;
	     else sptd+=4*carmy->gfxs;
	BSprite(&ArmySpr[sptd],tpge,-12+12*(carmy->cx-mx),16-8+16*(carmy->cy-my)+8*((carmy->cx-mx)%2));
	if (UPMapInfo>=2)
	  {
	  sprintf(ostr,"%d",carmy->clonks); DLLPage(tpge);
	  DLSOutSF(ostr,-12+12*(carmy->cx-mx)+8,16-8+16*(carmy->cy-my)+8*((carmy->cx-mx)%2)+10,32+4*carmy->owner+3,BGC,1);
	  }
	}
    carmy=(ARMYTYPE *) carmy->next;
    }
  }

void FullMapMark(BYTE tpge, int tx, int ty)
  {
  int wdt,hgt;
  wdt=10*100/MapSize; hgt=6*100/MapSize;
  DLLPage(tpge);
  DLSPixF(tx,ty,MC1); DLSPixF(tx+1,ty,MC1); DLSPixF(tx,ty+1,MC1);
  DLSPixF(tx+wdt-1,ty,MC1); DLSPixF(tx+wdt-2,ty,MC1); DLSPixF(tx+wdt-1,ty+1,MC1);
  DLSPixF(tx,ty+hgt-1,MC1); DLSPixF(tx+1,ty+hgt-1,MC1); DLSPixF(tx,ty+hgt-2,MC1);
  DLSPixF(tx+wdt-1,ty+hgt-1,MC1); DLSPixF(tx+wdt-2,ty+hgt-1,MC1); DLSPixF(tx+wdt-1,ty+hgt-2,MC1);
  }

void FullMapCities(BYTE tpge)
  {
  CITYTYPE *ccity=FirstCity;
  DLLPage(tpge);
  while (ccity)
    {
    DLSPixF(269+ccity->cx*50/MapSize,149+ccity->cy*50/MapSize,(ccity->owner>=0) ? (32+4*ccity->owner+1) : 28);
    ccity=(CITYTYPE *) ccity->next;
    }
  }

void FullMapArmies(BYTE tpge)
  {
  ARMYTYPE *carmy=FirstArmy;
  DLLPage(tpge);
  while (carmy)
    {
    if (carmy->rank<MaxRank)
      DLSPixF(269+carmy->cx*50/MapSize,149+carmy->cy*50/MapSize,32+4*carmy->owner+3);
    carmy=(ARMYTYPE *) carmy->next;
    }
  }

void DrawFullMap(BYTE tpge, int mx, int my)
  {
  BMove(MAPPage,0,100,tpge,268,149,52,50,0,0);
  if (UPMapInfo>=1) FullMapCities(tpge);
  FullMapArmies(tpge);
  FullMapMark(tpge,269+mx*50/MapSize,149+my*50/MapSize);
  }

void DrawHexMark(BYTE tpge, int mtx, int mty, BYTE col)
  {
  int tx,ty;
  tx=12*mtx-12; ty=16*mty+8*(mtx%2)-8+16;
  DLLPage(tpge);
  DLLineF(tx+4,ty,tx+11,ty,col); DLLineF(tx+11,ty,tx+15,ty+7,col);
  DLLineF(tx+15,ty+8,tx+11,ty+15,col); DLLineF(tx+11,ty+15,tx+4,ty+15,col);
  DLLineF(tx+4,ty+15,tx,ty+8,col); DLLineF(tx,ty+7,tx+4,ty,col);
  }

void DrawCloud(BYTE tpge, int tx, int ty, BYTE clst)
  {
  BYTE pixv;
  int xcnt,ycnt;
  for (xcnt=0; xcnt<100; xcnt++) for (ycnt=0; ycnt<20; ycnt++)
    {
    DLLPage(GFXPage); pixv=DLGPixF(220+xcnt,120+ycnt);
    if (pixv) { DLLPage(tpge); DLSPixF(tx+xcnt,ty+ycnt,79-clst); }
    }
  DLLPage(tpge);
  }

float Rad(int deg)
  { return M_PI*deg/180.0; }

void DrawWind(int tx, int ty)
  {
  int ddeg=Weather.wdir; BYTE dcol=21+Weather.wstr/10;
  tx++; ty++;
  DLLineF(tx+sin(Rad(ddeg))*10,ty-cos(Rad(ddeg))*10,tx+sin(Rad(ddeg+165))*10,ty-cos(Rad(ddeg+165))*10,BGC);
  DLLineF(tx+sin(Rad(ddeg))*10,ty-cos(Rad(ddeg))*10,tx+sin(Rad(ddeg+195))*10,ty-cos(Rad(ddeg+195))*10,BGC);
  DLLineF(tx+sin(Rad(ddeg+195))*10,ty-cos(Rad(ddeg+195))*10,tx+sin(Rad(ddeg+165))*10,ty-cos(Rad(ddeg+165))*10,BGC);
  tx--; ty--;
  DLLineF(tx+sin(Rad(ddeg))*10,ty-cos(Rad(ddeg))*10,tx+sin(Rad(ddeg+165))*10,ty-cos(Rad(ddeg+165))*10,dcol);
  DLLineF(tx+sin(Rad(ddeg))*10,ty-cos(Rad(ddeg))*10,tx+sin(Rad(ddeg+195))*10,ty-cos(Rad(ddeg+195))*10,dcol);
  DLLineF(tx+sin(Rad(ddeg+195))*10,ty-cos(Rad(ddeg+195))*10,tx+sin(Rad(ddeg+165))*10,ty-cos(Rad(ddeg+165))*10,dcol);
  }

void DrawWeather(BYTE tpge, int mx, int my)
  {
  int cnt;
  DLViewport(0,16,219,199);
  for (cnt=0; cnt<MaxCloud; cnt++)
    if (Weather.clstat[cnt])
      if (Inside(Weather.clloc[cnt].x,mx-3,mx+18+3) && Inside(Weather.clloc[cnt].y,my-3,my+11+3))
	DrawCloud(tpge,-12+12*(Weather.clloc[cnt].x-mx-3),16-8+16*(Weather.clloc[cnt].y-my)+8*((Weather.clloc[cnt].x-mx-3+200)%2),Weather.clstat[cnt]);
  DrawWind(20,185);
  DLNoViewport();
  }

void DrawMap(BYTE tpge, int mx, int my)
  {
  HexMap(tpge,0,16,20,12,MAPPage,mx,my,200+mx,my,GFXPage);
  if (UPMapInfo>=1) DrawCities(tpge,mx,my);
  DrawArmies(tpge,mx,my);
  DrawFullMap(tpge,mx,my);
  if (UPWeather>=1) DrawWeather(tpge,mx,my);
  }

void CreateFullMap(void)
  {
  int cnt,cnt2;
  BYTE mtile,mpol;
  DLLPage(MAPPage);
  for (cnt=0; cnt<50; cnt++)
    for (cnt2=0; cnt2<50; cnt2++)
      {
      mtile=DLGPixF(cnt*MapSize/50,cnt2*MapSize/50);
      mpol=DLGPixF(200+cnt*MapSize/50,cnt2*MapSize/50);
      if (UPPolMap && (mpol<4) && mtile) mtile=87+8*mpol-BoundBy(mtile-1,0,3);
      else mtile=192+mtile+MaxTile*random(2);
      DLSPixF(1+cnt,100+cnt2,mtile);
      }
  }

void PrepTravelMaps(void)
  {
  int xcnt,ycnt;
  BMove(MAPPage,0,0,MAPPage,100,100,100,100,0,0);
  BMove(MAPPage,0,0,MAPPage,200,100,100,100,0,0);
  DLLPage(MAPPage);
  for (xcnt=0; xcnt<MapSize; xcnt++) for (ycnt=0; ycnt<MapSize; ycnt++) DLSPixF(xcnt+200,ycnt+100,DLGPixF(xcnt,ycnt)+MaxTile);
  }

void DrawMainBack(void)
  {
  DLLPage(0); DLClPage();
  BMove(GFXPage,220,0,0,220,0,100,120,0,0);
  BMove(GFXPage,220,40,0,220,120,100,80,0,0);
  DLLPage(0); CreateNOIcons(); DLCPage(0,1);
  BMove(0,268,149,MAPPage,0,100,52,50,0,0); CreateFullMap();
  PrepTravelMaps();
  }

void DrawMaterialBox(BYTE tpge, ARMYTYPE *army, int tx, int ty)
  {
  int cnt;
  DLLPage(tpge); DLBoxF(tx,ty,tx+95,ty+15,WG2);
  for (cnt=0; cnt<6; cnt++) if (army->load[cnt]>=0) TBMove(GFXPage,112+16*army->load[cnt],144,tpge,tx+16*cnt,ty,16,16);
  }

void SetHairCol(BYTE hair)
  {
  static DACREG hcol[MaxHair][4]={21,17,6,26,21,10,31,25,14,36,29,18,
				  11,7,3,14,10,7,17,14,11,21,18,15,
				  26,7,7,32,10,9,38,14,12,45,18,15};
  int cnt;
  SetDAC(228,4,hcol[hair]);
  }

void MarkPlayer(int plr)
  {
  int cnt;
  for (cnt=0; cnt<2; cnt++) BMove(GFXPage,0,0,cnt,0,0,220,16,0,0);
  if (plr<0) return;
  for (cnt=0; cnt<2; cnt++)
    {
    DLLPage(cnt);
    sprintf(ostr,"%s %s",PRankName[Player[plr].rank],Player[plr].name);
    DLSOutS(ostr,1,2,32+4*plr+3,BGC);
    sprintf(ostr,"Zug %d",Round);
    DLSOutSF(ostr,217,2,32+4*plr+3,BGC,2);
    sprintf(ostr,"%lu %s",Player[plr].money,UPCurrency);
    DLSOutS(ostr,1,9,FGC,BGC);
    }
  }

void MarkTileInfo(BYTE tpge, HEXLOC cloc, int tx, int ty)
  {
  int ctile;
  CITYTYPE *city;
  ctile=HexTile(cloc)%MaxTile;
  TBMove(GFXPage,16*ctile,16,tpge,tx+4,ty,16,16);
  DLLPage(tpge);
  sprintf(ostr,"%s (%d)",TileName[ctile],TileACP[ctile]);
  DLSOutS(ostr,tx+24,ty,FGC,BGC);
  if (Inside(ctile,5,7))
    {
    city=CityAtHex(cloc);
    if (!city) { EmMessage("Programmfehler|Stadt nicht gefunden"); return; }
    DLSOutS(city->name,tx+24,ty+6,32+4*city->owner+3,BGC);
    sprintf(ostr,"Einwohner: %d",city->pop);
    DLSOutS(ostr,tx+24,ty+12,FGC,BGC);
    }
  }

void MarkArmy(ARMYTYPE *army)
  {
  int cnt,cnt2;
  DACREG colbuf[8];
  HEXLOC cloc;
  for (cnt=0; cnt<2; cnt++) { BMove(GFXPage,220,40,cnt,220,40,100,80,0,0); BMove(GFXPage,220,40,cnt,220,120,100,12,0,0); }
  if (!army->cstr) return;
  ClearGFXStati();
  army->gfxs=1;
  while (CTStatus);
  cloc.x=army->cx; cloc.y=army->cy;
  for (cnt=0; cnt<2; cnt++)
    {
    GetDAC(80+8*army->owner,8,colbuf); SetDAC(216,8,colbuf); SetHairCol(army->hair);
    TBMove(GFXPage,40*army->face,160,cnt,220,41,40,40);
    DLLPage(cnt);
    DLSOutS(RankName[army->rank],260,41,FGC,BGC);
    DLSOutS(army->name,260,47,FGC,BGC);
    if (army->cstr)
      {
      DLBoxF(261,54,Min(261+army->cstr*0.6,318),57,BGC);
      DLBoxF(260,53,Min(260+army->cstr*0.6,317),56,CRD);
      }
    sprintf(ostr,"mit %d Clonks",army->clonks);
    DLSOutS(ostr,260,59,FGC,BGC);
    sprintf(ostr,"EXP: %d",army->exp);
    DLSOutS(ostr,260,65,FGC,BGC);
    sprintf(ostr,"ACP: %d/%d",army->acp,7+army->rank*2);
    DLSOutS(ostr,260,71,(army->acp) ? FGC : CRD,BGC);
    for (cnt2=0; cnt2<6; cnt2++) if (army->load[cnt2]>=0) TBMove(GFXPage,112+16*army->load[cnt2],144,cnt,220+16*cnt2,82,16,16);
    MarkTileInfo(cnt,cloc,220,100);
    }
  }

void SpriteGeneration(void)
  {
  int cnt;
  for (cnt=0; cnt<4; cnt++) CreateBSprite(&ArmySpr[cnt],GFXPage,16*cnt,112,16,16);
  for (cnt=0; cnt<4; cnt++) CreateBSprite(&ArmySpr[cnt+4],GFXPage,16*cnt,128,16,16);
  for (cnt=0; cnt<4; cnt++) CreateBSprite(&ArmySpr[cnt+8],GFXPage,64+16*cnt,112,16,16);
  for (cnt=0; cnt<4; cnt++) CreateBSprite(&ArmySpr[cnt+12],GFXPage,64+16*cnt,128,16,16);
  CreateBSprite(&MonsSpr,GFXPage,128,112,16,16);
  }

void SpriteDegeneration(void)
  {
  int cnt;
  for (cnt=0; cnt<16; cnt++) DestroyBSprite(&ArmySpr[cnt]);
  DestroyBSprite(&MonsSpr);
  }

void SoundGeneration(void)
  {
  int fvlens[MaxSound]={7545,5371,6705,7203};
  if (LoadMultiVOC("DEBAKEL.SND",DSound,MaxSound,fvlens))
    EmMessage("Dateifehler: DEBAKEL.SND|Sound nicht vollstÑndig verfÅgbar.");
  }

void SoundDegeneration(void)
  {
  int cnt;
  for (cnt=0; cnt<MaxSound; cnt++) DestroyVOC(&DSound[cnt]);
  }

BYTE RestoreGameData(void)
  {
  int cnt;
  if (LoadAGC("DEBAKEL.AGC",GFXPage,0,0,0,0,0,"CAPTAIN")) return 0;
  DLLPage(MAPPage);
  for (cnt=0; cnt<MapSize*MapSize; cnt++)
    { DLSPixF(cnt%MapSize,cnt/MapSize,MapBuf[cnt]); DLSPixF(200+cnt%MapSize,cnt/MapSize,PolMapBuf[cnt]); }
  DrawMainBack();
  SpriteGeneration();
  if (SDON) SoundGeneration();
  return 1;
  }

void SoundFX(int num)
  {
  DoSound(DSound[num]);
  }

//---------------------------- Functions -------------------------------------

void ScrollMapTo(BYTE &cpge, int &cmx, int &cmy, int tx, int ty, BYTE scr)
  {
  cmx=BoundBy(cmx-cmx%2,0,MapSize-20);
  cmy=BoundBy(cmy,0,MapSize-12);
  tx=BoundBy(tx-tx%2,0,MapSize-20);
  ty=BoundBy(ty,0,MapSize-12);
  if (!scr) { cmx=tx; cmy=ty; }
  do
    {
    cmx+=2*Sign(tx-cmx);
    cmy+=Sign(ty-cmy);
    Toggle(cpge);
    DrawMap(cpge,cmx,cmy);
    DLPPage(cpge);
    }
  while ((cmx!=tx) || (cmy!=ty));
  }

HEXLOC SelectHex(void)
  {
  int msx,msy;
  HEXLOC mmark;
  BYTE mcol;
  while (Mousebut())
    {
    msx=BoundBy(MouseX(),0,219); msy=BoundBy(MouseY()-16,0,199);
    mmark=Com2Hex(CMX,CMY,msx,msy);
    mcol=(HexTile(mmark)<MaxTile) ? FGC : WT1;
    mmark.x-=CMX; mmark.y-=CMY;
    if (mmark.y==0) CMY-=1; if (mmark.y==11) CMY+=1;
    if (mmark.x==0) CMX-=2; if (mmark.x==19) CMX+=2;
    CMX=BoundBy(CMX-CMX%2,0,MapSize-20); CMY=BoundBy(CMY,0,MapSize-12);
    Toggle(CPGE);
    DrawMap(CPGE,CMX,CMY);
    DLViewport(0,16,219,199);
    DrawHexMark(CPGE,mmark.x,mmark.y,mcol);
    DrawMouse(MouseX(),MouseY());
    DLNoViewport();
    DLPPage(CPGE);
    }
  mmark.x+=CMX; mmark.y+=CMY;
  return mmark;
  }

BYTE SeaGoing(ARMYTYPE *army)
  {
  int cnt; BYTE snum=0;
  for (cnt=0; cnt<6; cnt++) if (army->load[cnt]==2) snum++;
  if (army->clonks+1>snum*10) return 0;
  return 1;
  }

BYTE AirGoing(ARMYTYPE *army)
  {
  int cnt; BYTE snum=0;
  for (cnt=0; cnt<6; cnt++) if (army->load[cnt]==3) snum++;
  if (army->clonks+1>snum*5) return 0;
  return 1;
  }

int TMSubTravelCost(int fx, int fy, int tx, int ty)
  {
  int rval=0;
  while ((fx!=tx) || (fy!=ty))
    {
    fx+=Sign(tx-fx); fy+=Sign(ty-fy);
    rval+=TileACP[DLGPixF(fx,fy)%MaxTile];
    }
  return rval;
  }

int TMSubReachP(int cx, int cy, BYTE sego)
  {
  int sls=-1; if (cx%2) sls=1;
  int rval=0;
  rval=Max(DLGPixF(100+cx,cy-1),rval);
  rval=Max(DLGPixF(100+cx,cy+1),rval);
  rval=Max(DLGPixF(100+cx-1,cy),rval);
  rval=Max(DLGPixF(100+cx+1,cy),rval);
  rval=Max(DLGPixF(100+cx-1,cy+sls),rval);
  rval=Max(DLGPixF(100+cx+1,cy+sls),rval);
  rval-=TileACP[DLGPixF(cx,cy)%MaxTile];
  if (!sego) if (DLGPixF(cx,cy)%MaxTile==0) rval=-1;
  return rval;
  }

void TravelMap(ARMYTYPE *army)
  {
  int xcnt,ycnt;
  int reachp; BYTE cm;
  BYTE sego=SeaGoing(army);
  DLLPage(MAPPage); DLBoxF(100,0,199,99,0);
  BMove(MAPPage,200,100,MAPPage,0,0,100,100,0,0);
  DLSPixF(army->cx+100,army->cy,army->acp); DLSPixF(army->cx,army->cy,DLGPixF(army->cx,army->cy)-MaxTile);
  do
    {
    cm=0;
    for (xcnt=Max(army->cx-army->acp-1,1); xcnt<Min(army->cx+army->acp+1,MapSize-1); xcnt++)
      for (ycnt=Max(army->cy-army->acp-1,0); ycnt<Min(army->cy+army->acp+1,MapSize); ycnt++)
	if ((xcnt%2==0) ? Inside(ycnt,1,MapSize-1) : Inside(ycnt,0,MapSize-2))
	  if (DLGPixF(xcnt,ycnt)>=MaxTile)
	    {
	    reachp=TMSubReachP(xcnt,ycnt,sego);
	    if (reachp>=0) { DLSPixF(xcnt+100,ycnt,reachp); DLSPixF(xcnt,ycnt,DLGPixF(xcnt,ycnt)-MaxTile); cm=1; }
	    }
    }
  while (cm);
  }

void BalloonTravelMap(ARMYTYPE *army)
  {
  int rcnt,dcnt,tawdt;
  HEXLOC ctloc;
  DLLPage(MAPPage);
  BMove(MAPPage,200,100,MAPPage,0,0,100,100,0,0);
  DLSPixF(army->cx,army->cy,DLGPixF(army->cx,army->cy)-MaxTile);
  tawdt=15-Weather.wstr/10;
  for (rcnt=Weather.wdir-tawdt; rcnt<=Weather.wdir+tawdt; rcnt++)
    for (dcnt=0; dcnt<Weather.wstr/2+3; dcnt++)
      {
      ctloc.x=army->cx+sin(Rad(rcnt))*dcnt;
      ctloc.y=army->cy-cos(Rad(rcnt))*dcnt;
      if (Inside(ctloc.x,1,MapSize-2) && Inside(ctloc.y,1,MapSize-2))
	if (HexTile(ctloc)>=MaxTile)
	  if ((HexTile(ctloc)%MaxTile>0) && !Inside(HexTile(ctloc)%MaxTile,5,7))
	    if (!ArmyAtHex(ctloc))
	      DLSPixF(ctloc.x,ctloc.y,DLGPixF(ctloc.x,ctloc.y)-MaxTile);
      }
  }

void EraseTravelMap(void)
  {
  BMove(MAPPage,100,100,MAPPage,0,0,100,100,0,0);
  }

int MonsNum(void)
  {
  int rval=0; ARMYTYPE *army=FirstArmy;
  while (army) { if (army->rank==MaxRank) rval++; army=(ARMYTYPE *) army->next; } return rval;
  }

void CheckDownLoad(ARMYTYPE *army)
  {
  int cnt; for (cnt=0; cnt<5; cnt++) if (army->load[cnt]==-1) { army->load[cnt]=army->load[cnt+1]; army->load[cnt+1]=-1; }
  }

void PRelChange(BYTE ctype, BYTE par1=0, BYTE par2=0)
  {
  int cnt,cnt2;
  switch (ctype)
    {
    case 0: // Normalization
      for (cnt=0; cnt<4; cnt++)
	if (Player[cnt].status)
	  for (cnt2=0; cnt2<4; cnt2++)
	    if ((cnt2!=cnt) && Player[cnt2].status)
	      Player[cnt].prel[cnt2]+=Sign(50-Player[cnt].prel[cnt2]);
      break;
    case 1: // par1 attacks par2
      Player[par1].prel[par2]=BoundBy(Player[par1].prel[par2]-15,0,99);
      Player[par2].prel[par1]=BoundBy(Player[par2].prel[par1]-15,0,99);
      // affect pars' allies (+/-)
      break;
    case 2: // par1 occupies par2's city
      Player[par1].prel[par2]=BoundBy(Player[par1].prel[par2]-5,0,99);
      Player[par2].prel[par1]=BoundBy(Player[par2].prel[par1]-5,0,99);
      // affect pars' allies (+/-)
      break;
    }
  }

//------------------------- Game Functions -----------------------------------

void UserPrefs(void)
  {
  DrawWindowT(8,50,210,110,"Einstellungen");
  DLSOut("WÑhrung",15,64);
  ClearIcons();
  CreateIcon(0,90,98,40,"OK");
  CreateTxtB(0,15,70,10,DLSLen(UPCurrency),UPCurrency);
  CreateFlag(0,90,64,&UPAutoBat,"Normale KÑmpfe automatisch");
  EIcIncom(0);
  MarkPlayer(CPlr);
  }

BYTE GameOptions(void)
  {
  switch (FormMenu("Spieloptionen","Weiterspielen|Einstellungen|Spielstand speichern|Spiel beenden",0))
    {
    case 0: return 1;
    case 1: UserPrefs(); return 1;
    case 2:
      if (Regd()) SaveGame(0);
      else if (Decision("Abspeichern ist nur in der|registrierten Version mîglich.|Passwort eingeben?")) EnterPassword();
      return 1;
    case -1: case 3: if (Decision("Spiel wirklich beenden?")) return 0; else return 1;
    }
  return 1;
  }

ARMYTYPE *PrevArmy(ARMYTYPE *army)
  {
  BYTE plr=army->owner;
  do
    {
    army=(ARMYTYPE *) army->prev;
    if (!army) army=LastArmy;
    }
  while (army->owner!=plr);
  return army;
  }

ARMYTYPE *NextArmy(ARMYTYPE *army)
  {
  BYTE plr=army->owner;
  do
    {
    army=(ARMYTYPE *) army->next;
    if (!army) army=FirstArmy;
    }
  while (army->owner!=plr);
  return army;
  }

BYTE AESubTradeMat(ARMYTYPE *farmy, ARMYTYPE *tarmy, BYTE trobn)
  {
  int cnt,trob;
  trob=farmy->load[trobn];
  if (trob<0) return 0;
  for (cnt=0; cnt<6; cnt++) if (tarmy->load[cnt]<0) break; if (cnt==6) return 0;
  if (LoadData[trob].frank+GameLevel>tarmy->rank) return 0;
  farmy->load[trobn]=-1; CheckDownLoad(farmy);
  tarmy->load[cnt]=trob;
  return 1;
  }

void ArmyExchange(ARMYTYPE *army1, ARMYTYPE *army2)
  {
  int cnt,cic=0,change=0;
  BYTE exok;
  int oldload[2][6];
  for (cnt=0; cnt<6; cnt++) oldload[0][cnt]=army1->load[cnt];
  for (cnt=0; cnt<6; cnt++) oldload[1][cnt]=army2->load[cnt];
  DLLPage(CPGE);
  DrawWindowT(8,50,210,150,"Armeeaustausch");
  DLSOutF("Armee von",70,65,WT1,0,1);
  DLSOutF(RankName[army1->rank],70,71,32+army1->owner*4+2,0,1);
  DLSOutF(army1->name,70,77,32+army1->owner*4+2,0,1);
  DLSOutF("Armee von",150,65,WT1,0,1);
  DLSOutF(RankName[army2->rank],150,71,32+army2->owner*4+2,0,1);
  DLSOutF(army2->name,150,77,32+army2->owner*4+2,0,1);
  ClearIcons();
  CreateIcon(0,60,138,45,"OK");
  CreateIcon(1,115,138,45,"Abbruch");
  CreateIcon(2,86,89,12,"<<");
  CreateIcon(3,102,89,6,"<");
  CreateIcon(4,112,89,6,">");
  CreateIcon(5,122,89,12,">>");
  CreateZone(6,12,105,95,15,0);
  CreateZone(7,112,105,95,15,0);
  do
    {
    exok=0;
    DrawMaterialBox(CPGE,army1,12,105);
    DrawMaterialBox(CPGE,army2,112,105);
    do
      {
      DLLPage(CPGE);
      sprintf(ostr,"%03d",army1->clonks+change); DLSOutF(ostr,70,90,WT1,1,1);
      sprintf(ostr,"%03d",army2->clonks-change); DLSOutF(ostr,150,90,WT1,1,1);
      switch (EIcIncom(&cic))
	{
	case -1: case 1: exok=1; break;
	case 0: exok=2; break;
	case 2: while ((army1->clonks+change+1<=MaxClonk) && (army2->clonks-change>0)) change++; break;
	case 3: if ((army1->clonks+change+1<=MaxClonk) && (army2->clonks-change>0)) change++; break;
	case 4: if ((army2->clonks-change+1<=MaxClonk) && (army1->clonks+change>0)) change--; break;
	case 5: while ((army2->clonks-change+1<=MaxClonk) && (army1->clonks+change>0)) change--; break;
	case 6: if (AESubTradeMat(army1,army2,BoundBy((MouseX()-12)/16,0,5))) exok=3; break;
	case 7: if (AESubTradeMat(army2,army1,BoundBy((MouseX()-112)/16,0,5))) exok=3; break;
	}
      }
    while (!exok);
    }
  while (exok==3);
  if (exok==2) { army1->clonks+=change; army2->clonks-=change; }
  else
    {
    for (cnt=0; cnt<6; cnt++) army1->load[cnt]=oldload[0][cnt];
    for (cnt=0; cnt<6; cnt++) army2->load[cnt]=oldload[1][cnt];
    }
  }

void ConArmyExchange(ARMYTYPE *army1, ARMYTYPE *army2)
  {
  MarkPlayer(army2->owner);
  sprintf(ostr,"%s %s, wollt ihr mit|%s %s Handel treiben?",PRankName[Player[army2->owner].rank],Player[army2->owner].name,PRankName[Player[army1->owner].rank],Player[army1->owner].name);
  DLLPage(CPGE);
  if (Decision(ostr)) ArmyExchange(army1,army2);
  MarkPlayer(army1->owner);
  }

BYTE MatInfo(ARMYTYPE *army, BYTE num) // first Info, then discard
  {
  BYTE seag;
  HEXLOC cloc; cloc.x=army->cx; cloc.y=army->cy;
  while (Mousebut());
  num=BoundBy(num,0,5);
  if (army->load[num]==-1) return 0;
  if ((army->load[num]==2) && !HexTile(cloc))
    {
    army->load[num]=-1; seag=SeaGoing(army); army->load[num]=2;
    if (!seag) { DLLPage(CPGE); Message("Das Boot ist im Augenblick in Gebrauch!"); return 1; }
    }
  DLLPage(CPGE);
  sprintf(ostr,"%s aufgeben?",LoadData[army->load[num]].name);
  if (Decision(ostr))
    {
    army->load[num]=-1;
    CheckDownLoad(army);
    }
  return 1;
  }

BYTE CheckPromotion(ARMYTYPE *army)
  {
  BYTE oldrank=army->rank;
  if ((army->rank>=MaxRank-1) || !army->cstr) return 0;
  ostr[0]=0;
  while (army->exp>=RankAdvance[army->rank])
    {
    sprintf(ostr,"%s %s wird zum|%s befîrdert.",RankName[oldrank],army->name,RankName[army->rank+1]);
    army->rank++;
    }
  if (ostr[0]) { Message(ostr); return 1; }
  return 0;
  }

BYTE CRSubRetrOK(int rx, int ry, BYTE plr)
  {
  CITYTYPE *ccity;
  HEXLOC rloc;
  rloc.x=rx; rloc.y=ry;
  ccity=CityAtHex(rloc);
  if (Inside(rx,1,MapSize-1) && Inside(ry,1-rx%2,MapSize-1-rx%2))
    if (HexTile(rloc)%MaxTile)
      if ((DLGPixF(200+rx,ry)==plr) || (DLGPixF(200+rx,ry)==4))
	if (!ArmyAtHex(rloc))
	  if (!ccity || (ccity->owner==plr))
	    return 1;
  return 0;
  }

BYTE CanRetreat(HEXLOC aloc, BYTE plr)
  {
  int sls=-1; if (aloc.x%2) sls=1;
  BYTE rval=0;
  if (CRSubRetrOK(aloc.x,aloc.y-1,plr)) rval=1;
  if (CRSubRetrOK(aloc.x,aloc.y+1,plr)) rval=1;
  if (CRSubRetrOK(aloc.x-1,aloc.y,plr)) rval=1;
  if (CRSubRetrOK(aloc.x+1,aloc.y,plr)) rval=1;
  if (CRSubRetrOK(aloc.x-1,aloc.y+sls,plr)) rval=1;
  if (CRSubRetrOK(aloc.x+1,aloc.y+sls,plr)) rval=1;
  return rval;
  }

BYTE DBSubUseWeapon(ARMYTYPE *army)
  {
  int cnt;
  BYTE wcount=0,choice;
  for (cnt=0; cnt<6; cnt++) if (army->load[cnt]>=0) wcount++;
  if (wcount==0) return 0;
  DLLPage(CPGE);
  DrawWindow(40,50,180,106);
  sprintf(ostr,"%s %s,",PRankName[Player[army->owner].rank],Player[army->owner].name);
  DLSOutF(ostr,110,54,WT1,0,1);
  DLSOutF("was soll im Kampf",110,60,WT1,0,1);
  DLSOutF("zum Einsatz kommen?",110,66,WT1,0,1);
  DrawMaterialBox(CPGE,army,62,76); DLLPage(CPGE);
  ClearIcons();
  CreateIcon(0,90,96,40,"Nichts");
  CreateZone(1,62,76,95,15,0);
  do
    {
    if (EIcIncom(0)==0) return 0;
    choice=BoundBy((MouseX()-62)/16,0,5);
    }
  while (!Inside(army->load[choice],0,1));
  switch (army->load[choice])
    {
    case 0: return 1;
    case 1: return 2;
    }
  return 0;
  }

BYTE DoBattle(ARMYTYPE *army1, ARMYTYPE *army2, BYTE bats) // 0 regular
  {                                                        // 1 city attack
  int cnt;                                                 // 2 monster attack
  BSSTATUS bpar;
  HEXLOC aloc1,aloc2;
  CITYTYPE *ccity;
  int clover1,clover2;
  aloc1.x=army1->cx; aloc1.y=army1->cy; aloc2.x=army2->cx; aloc2.y=army2->cy;
  // Player/Army (not changed)
  bpar.pn1=Player[army1->owner].name;
  if (army2->owner<5) bpar.pn2=Player[army2->owner].name; else bpar.pn2="";
  bpar.plrn1=army1->owner;            bpar.plrn2=army2->owner;
  bpar.cn1=army1->name;               bpar.cn2=army2->name;
  bpar.crank1=army1->rank;            bpar.crank2=army2->rank;
  // Army (changed)
  bpar.cstr1=army1->cstr;             bpar.cstr2=army2->cstr;
  bpar.clonks1=army1->clonks;         bpar.clonks2=army2->clonks;
  bpar.retr1=1;
  bpar.retr2=CanRetreat(aloc2,army2->owner);
  bpar.clonksr1=0;                    bpar.clonksr2=0;
  if (bats==1) bpar.retr2=0;
  // (changed maybe)
  bpar.car1=(HexTile(aloc1)==10);     bpar.car2=(HexTile(aloc2)==10);
  bpar.cat1=DBSubUseWeapon(army1);    bpar.cat2=DBSubUseWeapon(army2);
  if (Inside(HexTile(aloc1),5,7)) bpar.cst1=(HexTile(aloc1)-4); else bpar.cst1=0;
  if (Inside(HexTile(aloc2),5,7)) bpar.cst2=(HexTile(aloc2)-4); else bpar.cst2=0;
  bpar.fc1=bpar.fc2=0; bpar.ctn1=bpar.ctn2=0;
  if (bpar.cst1) { ccity=CityAtHex(aloc1); if (ccity) { bpar.fc1=ccity->owner; bpar.ctn1=ccity->name; } }
  if (bpar.cst2) { ccity=CityAtHex(aloc2); if (ccity) { bpar.fc2=ccity->owner; bpar.ctn2=ccity->name; } }
  // (Scenery)
  bpar.sh1=TileHgt[HexTile(aloc1)]; bpar.sh2=TileHgt[HexTile(aloc2)];
  bpar.trees=random(4)+8*(HexTile(aloc1)==3)+8*(HexTile(aloc2)==3); bpar.treloc=0;
  if ((HexTile(aloc1)==3) && (HexTile(aloc2)!=3)) bpar.treloc=1;
  if ((HexTile(aloc1)!=3) && (HexTile(aloc2)==3)) bpar.treloc=2;
  bpar.rain=RainAtHex(aloc1); bpar.lightn=random(50)*(bpar.rain>3000);
  bpar.rckig=30; bpar.flnig=15; bpar.cryig=0;
  bpar.gldig=(HexTile(aloc1)==10)*20+(HexTile(aloc2)==10)*20;
  bpar.night=(!random(10));
  bpar.monster=0; if (!random(20)) bpar.monster=1+random(2);
  if (bats==2) bpar.monster=army2->clonks;
  bpar.monsf=0; if (bats==2) bpar.monsf=1;
  bpar.speed=UPSpeed;
  if (UPAutoBat && (bats!=2))
    AutomaticBattle(bpar,HexTile(aloc1),HexTile(aloc2));
  else
    {
    DLLPage(MAPPage); for (cnt=0; cnt<MapSize*MapSize; cnt++) MapBuf[cnt]=DLGPixF(cnt%MapSize,cnt/MapSize)%MaxTile;
    DLLPage(MAPPage); for (cnt=0; cnt<MapSize*MapSize; cnt++) PolMapBuf[cnt]=DLGPixF(200+cnt%MapSize,cnt/MapSize)%MaxTile;
    SpriteDegeneration(); if (SDON) SoundDegeneration();
    DLLPage(0); DLPPage(0); DLClPage();
    if (!BattleSequence(bpar)) EmMessage("Programmfehler|Kampfsequenz kann nicht|ausgefÅhrt werden!");
    }
  // Army changes
  army1->cstr=bpar.cstr1; army2->cstr=bpar.cstr2;
  if (!army1->cstr) { sprintf(ostr,"%s %s wurde|im Kampf getîtet.",RankName[army1->rank],army1->name); Message(ostr); }
  if (bats!=2) { if (!army2->cstr) { sprintf(ostr,"%s %s wurde|im Kampf getîtet.",RankName[army2->rank],army2->name); Message(ostr); } }
  else { if (!bpar.monster) { sprintf(ostr,"Die Monsterhorde %s|wurde vernichtet.",army2->name); Message(ostr); } }
  clover1=bpar.clonks1+bpar.clonksr1;
  clover2=bpar.clonks2+bpar.clonksr2; if (bats==2) clover2=bpar.monster;
  army1->exp=BoundBy(army1->exp+(army2->clonks-clover2)*((bats==2)?10:1)+10*(!army2->cstr)-(6+2*GameLevel)*(bpar.retr1==2),0,1000);
  army2->exp=BoundBy(army2->exp+(army1->clonks-clover1)+10*(!army1->cstr)-(6+2*GameLevel)*(bpar.retr2==2),0,1000);
  if (bpar.retr1==2) army1->retr++; if (bpar.retr2==2) army2->retr++;
  army1->clonks=clover1; army2->clonks=clover2;
  CheckPromotion(army1); if (!bats) CheckPromotion(army2);
  UPSpeed=bpar.speed;
  // Return to regular game
  if (!UPAutoBat || (bats==2))
    {
    DLLPage(0); DLPPage(0); DLClPage();
    if (!RestoreGameData()) EmMessage("Programmfehler|Grafikdatenverlust");
    }
  if (!army1->cstr)
    {
    Player[army2->owner].pmood=Min(Player[army2->owner].pmood+5,99);
    Player[army1->owner].pmood=Max(Player[army1->owner].pmood-5,0);
    army2->won++;
    }
  if (bats==2) { if (army2->clonks) army2->cstr=100; else army2->cstr=0; }
  if (!army2->cstr)
    {
    Player[army1->owner].pmood=Min(Player[army1->owner].pmood+5,99);
    if (army2->owner<5) Player[army2->owner].pmood=Max(Player[army2->owner].pmood-5,0);
    army1->won++;
    }
  if (bats==1) { if (bpar.retr1==2) return 1; return 0; }
  if ((bpar.retr2==2) && army2->cstr) return 1;
  if (!army2->cstr) DeleteArmy(army2);
  return 0;
  }

void MASubSubTraceBack(HEXLOC floc, HEXLOC &tloc)
  {
  int sls=-1; if (floc.x%2) sls=1;
  int tval,cmax=DLGPixF(100+floc.x,floc.y);
  tloc=floc;
  tval=DLGPixF(100+floc.x,floc.y-1); if (tval>cmax) { tloc.x=floc.x; tloc.y=floc.y-1; cmax=tval; }
  tval=DLGPixF(100+floc.x,floc.y+1); if (tval>cmax) { tloc.x=floc.x; tloc.y=floc.y+1; cmax=tval; }
  tval=DLGPixF(100+floc.x-1,floc.y); if (tval>cmax) { tloc.x=floc.x-1; tloc.y=floc.y; cmax=tval; }
  tval=DLGPixF(100+floc.x+1,floc.y); if (tval>cmax) { tloc.x=floc.x+1; tloc.y=floc.y; cmax=tval; }
  tval=DLGPixF(100+floc.x-1,floc.y+sls); if (tval>cmax) { tloc.x=floc.x-1; tloc.y=floc.y+sls; cmax=tval; }
  tval=DLGPixF(100+floc.x+1,floc.y+sls); if (tval>cmax) { tloc.x=floc.x+1; tloc.y=floc.y+sls; cmax=tval; }
  }

void RetreatMap(ARMYTYPE *army)
  {
  HEXLOC aloc;
  aloc.x=army->cx; aloc.y=army->cy;
  int sls=-1; if (aloc.x%2) sls=1;
  DLLPage(MAPPage);
  BMove(MAPPage,200,100,MAPPage,0,0,100,100,0,0);
  if (CRSubRetrOK(aloc.x,aloc.y-1,army->owner)) DLSPixF(aloc.x,aloc.y-1,DLGPixF(aloc.x,aloc.y-1)-MaxTile);
  if (CRSubRetrOK(aloc.x,aloc.y+1,army->owner)) DLSPixF(aloc.x,aloc.y+1,DLGPixF(aloc.x,aloc.y+1)-MaxTile);
  if (CRSubRetrOK(aloc.x-1,aloc.y,army->owner)) DLSPixF(aloc.x-1,aloc.y,DLGPixF(aloc.x-1,aloc.y)-MaxTile);
  if (CRSubRetrOK(aloc.x+1,aloc.y,army->owner)) DLSPixF(aloc.x+1,aloc.y,DLGPixF(aloc.x+1,aloc.y)-MaxTile);
  if (CRSubRetrOK(aloc.x-1,aloc.y+sls,army->owner)) DLSPixF(aloc.x-1,aloc.y+sls,DLGPixF(aloc.x-1,aloc.y+sls)-MaxTile);
  if (CRSubRetrOK(aloc.x+1,aloc.y+sls,army->owner)) DLSPixF(aloc.x+1,aloc.y+sls,DLGPixF(aloc.x+1,aloc.y+sls)-MaxTile);
  }

void RetreatArmy(ARMYTYPE *army, BYTE rmsg)
  {
  AICOM inc;
  HEXLOC tloc;
  BYTE rdone=0;
  ClearGFXStati();
  RetreatMap(army);
  MarkPlayer(army->owner); MarkArmy(army); ScrollMapTo(CPGE,CMX,CMY,army->cx-10,army->cy-6,0);
  if (rmsg) { sprintf(ostr,"%s's Armee muss sich zurÅckziehen!",army->name); Message(ostr); }
  MarkArmy(army);
  ClearIcons(); CreateZone(0,0,16,219,199,0);
  while (!rdone)
    {
    ScrollMapTo(CPGE,CMX,CMY,army->cx-10,army->cy-6,1);
    inc=AIcIncom();
    if ((inc.icn==0) && (inc.com.b==1))
      if (HexTile(Com2Hex(CMX,CMY,inc.com.x,inc.com.y))<MaxTile)
	{
	tloc=SelectHex();
	if (HexTile(tloc)<MaxTile)
	  {
	  army->cx=tloc.x; army->cy=tloc.y;
	  rdone=1;
	  }
	}
    while (Mousebut());
    }
  EraseTravelMap();
  }

void MAOCSubSurroundT(int tx, int ty, BYTE plr, int rds)
  {
  HEXLOC cloc; cloc.x=tx; cloc.y=ty;
  int sls=-1; if (tx%2) sls=1;
  if (Inside(tx,0,MapSize-1) && Inside(ty,0,MapSize-1) && (HexTile(cloc)%10)) DLSPixF(200+tx,ty,plr);
  if (rds>0)
    {
    MAOCSubSurroundT(tx,ty-1,plr,rds-1);
    MAOCSubSurroundT(tx,ty+1,plr,rds-1);
    MAOCSubSurroundT(tx-1,ty,plr,rds-1);
    MAOCSubSurroundT(tx+1,ty,plr,rds-1);
    MAOCSubSurroundT(tx-1,ty+sls,plr,rds-1);
    MAOCSubSurroundT(tx+1,ty+sls,plr,rds-1);
    }
  }

void MASubOccTerr(HEXLOC loc, BYTE plr)
  {
  CITYTYPE *ccity;
  BYTE ctile=HexTile(loc);
  if (ctile)
    {
    if (Inside(ctile,5,7))
      {
      ccity=CityAtHex(loc); if (!ccity) { EmMessage("Programmfehler|Stadt nicht gefunden!"); return; }
      if (ccity->owner==plr) MAOCSubSurroundT(loc.x,loc.y,plr,ccity->type+1);
      }
    else
      DLSPixF(200+loc.x,loc.y,plr);
    }
  }

BYTE MASubCityDefence(ARMYTYPE *army, CITYTYPE *city)
  {
  int cnt;
  ARMYTYPE darmy;
  if (!city) return 0;
  if ((city->owner==-1) || (city->owner==army->owner)) return 0;
  darmy.clonks=BoundBy(city->pop/100+5*(city->type==2),0,20);
  if (darmy.clonks<5) return 0;
  DLSCopy(GetDefAName(),darmy.name,15);
  DLLPage(CPGE);
  sprintf(ostr,"%s wird verteidigt|von %s mit %d Clonks.",city->name,darmy.name,darmy.clonks);
  if (FormAlert(ostr,"Angriff|Weiter",0)!=0) return 1;
  darmy.owner=city->owner; darmy.cx=city->cx; darmy.cy=city->cy;
  darmy.rank=0; darmy.cstr=100;
  for (cnt=0; cnt<6; cnt++) darmy.load[cnt]=-1;
  darmy.acp=darmy.exp=0; darmy.gfxs=darmy.face=darmy.hair=0; darmy.next=darmy.prev=0;
  city->pop=BoundBy(city->pop-darmy.clonks-1,0,50000);
  PRelChange(1,army->owner,city->owner);
  if (DoBattle(army,&darmy,1)) { MarkPlayer(army->owner); return 1; }
  city->pop+=darmy.clonks+1;
  MarkPlayer(army->owner);
  if (army->cstr) return 0;
  return 1;
  }

void MASubMoveArmy(ARMYTYPE *army, int tx, int ty)
  {
  ARMYTYPE *meet;
  HEXLOC path[50]; int pptr=0,wcost=0;
  CITYTYPE *oncity;
  BYTE onsea=0;
  ScrollMapTo(CPGE,CMX,CMY,army->cx-10,army->cy-6,1);
  if ((army->cx==tx) && (army->cy==ty)) return;
  DLLPage(MAPPage); path[pptr].x=tx; path[pptr].y=ty;
  do
    {
    pptr++; if (pptr==50) { EmMessage("Programmfehler|Weg nicht gefunden"); return; }
    MASubSubTraceBack(path[pptr-1],path[pptr]);
    wcost+=TileACP[DLGPixF(path[pptr-1].x,path[pptr-1].y)];
    }
  while (!((path[pptr].x==army->cx) && (path[pptr].y==army->cy)));
//  if (army->acp-wcost!=DLGPixF(tx+100,ty)) { EmMessage("Programmfehler|GÅnstigsten Weg nicht gefunden"); return; }
  if (wcost>army->acp) { EmMessage("Programmfehler|Rechten weg nicht gefunden"); return; }
  do
    {
    pptr--;
    meet=ArmyAtHex(path[pptr]);
    if (meet) // Meet Army
      {
      if ((HexTile(path[pptr+1])%MaxTile==0) || (HexTile(path[pptr])%MaxTile==0)) onsea=1;
      MarkArmy(army);
      DLLPage(CPGE);
      if (meet->owner==army->owner) // Meet Own Army
	{
	sprintf(ostr,"%s's Armee begegnet|%s's Armee.",army->name,meet->name);
	if (onsea) Message(ostr);
	else if (FormAlert(ostr,"Weiter|Austausch",0)==1) ArmyExchange(army,meet);
	}
      else // Meet Enemy's Army or Monsters
	{
	if (meet->rank<MaxRank) sprintf(ostr,"%s's Armee trifft auf|%s's Armee von %s.",army->name,meet->name,Player[meet->owner].name);
	else sprintf(ostr,"%s's Armee trifft auf|die Monserhorde %s.",army->name,meet->name);
	if (onsea) Message(ostr);
	else // On Land
	  {
	  if (meet->rank<MaxRank) // Enemy Army
	    {
	    if (army->acp<4) { if (FormAlert(ostr,"Weiter|Austausch",0)==1) ConArmyExchange(army,meet); }
	    else // Attack/Exchange
	      {
	      switch (FormAlert(ostr,"Angriff|Weiter|Austausch",0))
		{
		case 0: army->acp-=4; PRelChange(1,army->owner,meet->owner); if (DoBattle(army,meet,0)) RetreatArmy(meet,1); break;
		case 2: ConArmyExchange(army,meet); break;
		}
	      MarkPlayer(CPlr); MarkArmy(army);
	      if (army->cstr) ScrollMapTo(CPGE,CMX,CMY,army->cx-10,army->cy-6,1);
	      }
	    }
	  else // Monsterhorde
	    {
	    if (army->acp<4) FormAlert(ostr,"Weiter",0);
	    else
	      {
	      if (FormAlert(ostr,"Angriff|Weiter",0)==0)
		{ army->acp-=4; DoBattle(army,meet,2); }
	      MarkPlayer(CPlr); MarkArmy(army);
	      if (army->cstr) ScrollMapTo(CPGE,CMX,CMY,army->cx-10,army->cy-6,1);
	      }
	    }
	  }
	}
      pptr=0;
      }
    else // No Army To Meet
      {
      if (Inside(HexTile(path[pptr]),5,7)) oncity=CityAtHex(path[pptr]); else oncity=0;
      if (!MASubCityDefence(army,oncity)) // Defending City ?
	{ // Move
	army->cx=path[pptr].x; army->cy=path[pptr].y; MASubOccTerr(path[pptr],army->owner);
	army->acp-=TileACP[HexTile(path[pptr])];
	if (oncity && (oncity->owner==army->owner)) army->cstr=100;
	if (Inside(army->cx,CMX+1,CMX+18) && Inside(army->cy,CMY+1,CMY+10))
	  { Toggle(CPGE); DrawMap(CPGE,CMX,CMY); DLPPage(CPGE); }
	else
	  ScrollMapTo(CPGE,CMX,CMY,army->cx-10,army->cy-6,1);
	delay(75);
	}
      else
	pptr=0;
      }
    }
  while (pptr);
  MarkArmy(army);
  }

void MoveArmy(ARMYTYPE *army)
  {
  AICOM inc;
  HEXLOC tloc; BYTE ttile;
  ClearGFXStati();
  TravelMap(army);
  ScrollMapTo(CPGE,CMX,CMY,army->cx-10,army->cy-6,1);
  ClearIcons();
  CreateZone(0,0,16,219,199,0);
  CreateZone(1,0,0,319,199,0);
  inc=AIcIncom();
  if ((inc.icn==0) && (inc.com.b==1))
    if (HexTile(Com2Hex(CMX,CMY,inc.com.x,inc.com.y))<MaxTile)
      {
      tloc=SelectHex(); ttile=HexTile(tloc);
      EraseTravelMap();
      if (ttile<MaxTile) { SoundFX(3); MASubMoveArmy(army,tloc.x,tloc.y); }
      while (Mousebut());
      }
  EraseTravelMap();
  if (army) army->gfxs=1;
  }

void BTSubMoveArmy(ARMYTYPE *army, int tx, int ty)
  {
  EraseTravelMap();
  do
    {   // fly more directly ?
    army->cx+=Sign(tx-army->cx); army->cy+=Sign(ty-army->cy);
    if (Inside(army->cx,CMX+1,CMX+18) && Inside(army->cy,CMY+1,CMY+10))
      { Toggle(CPGE); DrawMap(CPGE,CMX,CMY); DLPPage(CPGE); }
    else
      ScrollMapTo(CPGE,CMX,CMY,army->cx-10,army->cy-6,1);
    delay(75);
    }
  while ((army->cx!=tx) || (army->cy!= ty));
  }

void BalloonTravel(ARMYTYPE *army)
  {
  AICOM inc;
  HEXLOC tloc;
  if (army->acp<5) { Message("Eine Ballonreise kostet 5 Aktionspunkte."); return; }
  ClearGFXStati();
  BalloonTravelMap(army);
  MarkArmy(army); army->gfxs=2;
  ScrollMapTo(CPGE,CMX,CMY,army->cx-10,army->cy-6,1);
  ClearIcons();
  CreateZone(0,0,16,219,199,0);
  CreateZone(1,0,0,319,199,0);
  inc=AIcIncom();
  if ((inc.icn==0) && (inc.com.b==1))
    if (HexTile(Com2Hex(CMX,CMY,inc.com.x,inc.com.y))<MaxTile)
      {
      tloc=SelectHex();
      if ((HexTile(tloc)<MaxTile) && ((tloc.x!=army->cx) || (tloc.y!=army->cy)))
	{ SoundFX(3); army->acp-=5; MarkArmy(army); army->gfxs=2; BTSubMoveArmy(army,tloc.x,tloc.y); }
      while (Mousebut());
      }
  army->gfxs=1;
  EraseTravelMap();
  }

void MACSubTileInfo(HEXLOC ctile, int ocmx, int ocmy)
  {
  ARMYTYPE *aptr;
  BYTE ocol;
  ScrollMapTo(CPGE,CMX,CMY,CMX,CMY,0);
  if ((CMX!=ocmx) || (CMY!=ocmy)) return;
  DrawWindow(80,50,180,100); DLBoxF(82,52,178,86,25);
  aptr=ArmyAtHex(ctile);
  if (aptr)
    {
    ocol=((aptr->owner<4) ? 32+4*aptr->owner+3 : FGC);
    DLSOutSF(RankName[aptr->rank],130,54,ocol,BGC,1);
    DLSOutSF(aptr->name,130,60,ocol,BGC,1);
    sprintf(ostr,"mit %d %s",aptr->clonks,(aptr->rank==MaxRank) ? "Monstern" : "Clonks");
    DLSOutSF(ostr,130,66,FGC,BGC,1);
    }
  else
    MarkTileInfo(CPGE,ctile,80,54);
  ClearIcons(); CreateIcon(0,120,90,20,"OK"); EIcIncom(0);
  }

ARMYTYPE *MapAction(ARMYTYPE *army, AICOM inc)
  {
  int ocmx,ocmy;
  ARMYTYPE *aptr;
  ocmx=CMX; ocmy=CMY;
  aptr=ArmyAtHex(Com2Hex(CMX,CMY,inc.com.x,inc.com.y));
  if (!(aptr && (aptr->owner==CPlr)))
    MACSubTileInfo(SelectHex(),ocmx,ocmy);
  else
    {
    while (Mousebut());
    if (army!=aptr) { army=aptr; MarkArmy(army); Toggle(CPGE); DrawMap(CPGE,CMX,CMY); DLPPage(CPGE); SoundFX(random(3)); return army; }
    MoveArmy(army);
    }
  ScrollMapTo(CPGE,CMX,CMY,CMX,CMY,0); CreateNOIcons();
  return army;
  }

void MatUse(ARMYTYPE *army, BYTE num)
  {
  while (Mousebut());
  num=BoundBy(num,0,5);
  switch (army->load[num])
    {
    case -1: return;
    case  0: Message("Das Katapult kann nur|im Kampf eingesetzt werden."); break;
    case  1: Message("Das Schnellfeuerkatapult kann nur|im Kampf eingesetzt werden."); break;
    case  2: sprintf(ostr,"%s %s kann derzeit %s machen.",RankName[army->rank],army->name,SeaGoing(army) ? "Seereisen" : "keine Seereise"); Message(ostr); break;
    case  3: if (!AirGoing(army)) { sprintf(ostr,"%s %s kann derzeit keine Ballonreise machen.",RankName[army->rank],army->name); Message(ostr); }
	     else if (Decision("Ballonreise machen?")) BalloonTravel(army);
	     break;
    }
  MarkArmy(army); ScrollMapTo(CPGE,CMX,CMY,CMX,CMY,0); CreateNOIcons();
  }

void CASubHireClonks(ARMYTYPE *army, CITYTYPE *city)
  {
  int cic=0;
  int change=0,price;
  BYTE exok=0;
  price=BoundBy(200-(city->pop/30),50,200);
  DrawWindowT(30,50,190,150,"Clonks anwerben");
  DLSOutF("Armee von",70,65,WT1,0,1);
  DLSOutF(RankName[army->rank],70,71,WT1,0,1);
  DLSOutF(army->name,70,77,WT1,0,1);
  DLSOutF(TileName[5+city->type],150,71,WT1,0,1);
  DLSOutF(city->name,150,77,WT1,0,1);
  DLSOutF("Anwerben:",110,105,WT1,0,2);
  DLSOutF("Zum Preis von:",110,111,WT1,0,2);
  DLSOutF("Kosten:",110,117,WT1,0,2);
  DLSOutF("Vermîgen:",110,123,WT1,0,2);
  ClearIcons();
  CreateIcon(0,60,135,45,"OK");
  CreateIcon(1,115,135,45,"Abbruch");
  CreateIcon(2,86,89,12,"<<");
  CreateIcon(3,102,89,6,"<");
  CreateIcon(4,112,89,6,">");
  CreateIcon(5,122,89,12,">>");
  do
    {
    sprintf(ostr,"%03d",army->clonks+change); DLSOutF(ostr,70,90,WT1,1,1);
    sprintf(ostr,"%04d",city->pop-change); DLSOutF(ostr,150,90,WT1,1,1);
    sprintf(ostr,"%d ",change); DLSOut(ostr,112,105,WT1,1);
    sprintf(ostr,"%d %s",price,UPCurrency); DLSOut(ostr,112,111,WT1,1);
    sprintf(ostr,"%d   ",change*price); DLSOut(ostr,112,117,WT1,1);
    sprintf(ostr,"%lu %s",Player[army->owner].money,UPCurrency); DLSOut(ostr,112,123,WT1,1);
    switch (EIcIncom(&cic))
      {
      case -1: case 1: exok=1; break;
      case 0: exok=2; break;
      case 2: while ((army->clonks+change+1<=MaxClonk) && ((change+1)*price<=Player[army->owner].money) && (city->pop-change>0)) change++; break;
      case 3: if ((army->clonks+change+1<=MaxClonk) && ((change+1)*price<=Player[army->owner].money) && (city->pop-change>0)) change++; break;
      case 4: if (change>0) change--; break;
      case 5: while (change>0) change--; break;
      }
    }
  while (!exok);
  if (exok==2) { army->clonks+=change; city->pop-=change; Player[army->owner].money-=change*price; }
  }

void CASubHireCaptain(ARMYTYPE *army, CITYTYPE *city)
  {
  DACREG colbuf[8];
  HEXLOC cloc;
  BYTE nface, nhair; char *nname; WORD nprice; ARMYTYPE *narmy;
  cloc.x=city->cx; cloc.y=city->cy;
  if (city->pop<1)
    { sprintf(ostr,"Es sind keine Leute mehr|in %s.",city->name); DLLPage(CPGE); Message(ostr); return; }
  if (!CanRetreat(cloc,army->owner))
    { sprintf(ostr,"Um %s findet sich nicht genug Platz,|um eine neue Armee zusammenzuziehen.",city->name); DLLPage(CPGE); Message(ostr); return; }
  nface=random(MaxFace); nhair=random(MaxHair);
  nname=GetDefAName(); nprice=1000;
  DLLPage(CPGE);
  DrawWindow(150,41,270,122);
  GetDAC(70,8,colbuf); SetDAC(216,8,colbuf); SetHairCol(nhair);
  TBMove(GFXPage,40*nface,160,CPGE,188,46,40,40);
  DLLPage(CPGE);
  sprintf(ostr,"%s bietet Euch an,",nname); DLSOutF(ostr,210,90,WT1,0,1);
  sprintf(ostr,"fÅr %d %s",nprice,UPCurrency); DLSOutF(ostr,210,96,WT1,0,1);
  DLSOutF("in Euren Dienst zu treten.",210,102,WT1,0,1);
  ClearIcons();
  CreateIcon(0,160,111,45,"Anwerben");
  CreateIcon(1,215,111,45,"Abbruch");
  if (EIcIncom(0)==0)
    {
    if (nprice>Player[army->owner].money) { Message("Ihr habt nicht genug Geld!"); return; }
    narmy=NewArmy(army->owner,city->cx,city->cy,7,0,nname,0,100,0,nface,nhair);
    if (!narmy) { Message("Nicht genug Speicher|Es kann keine weitere Armee|aufgestellt werden"); return ; }
    city->pop--; Player[army->owner].money-=nprice;
    RetreatArmy(narmy,0);
    ScrollMapTo(CPGE,CMX,CMY,narmy->cx-10,narmy->cy-6,0);
    }
  }

void CASubBuyMaterial(ARMYTYPE *army)
  {
  static char *genart[3]={"einen","eine","ein"};
  int cnt; BYTE wchos=0;
  DLLPage(CPGE);
  for (cnt=0; cnt<6; cnt++) if (army->load[cnt]==-1) wchos=1;
  if (!wchos) { sprintf(ostr,"%s kann nicht noch mehr|Material mit sich fÅhren.",army->name); Message(ostr); return; }
  DrawWindowT(41,30,208,170,"Material kaufen");
  DLSOutF(RankName[army->rank],125,42,WT1,0,1);
  DLSOutF(army->name,125,48,WT1,0,1);
  sprintf(ostr,"Vermîgen: %lu %s",Player[army->owner].money,UPCurrency);
  DLSOutF(ostr,125,56,WT1,0,1);
  for (cnt=0; cnt<MaxLoad; cnt++)
    {
    TBMove(GFXPage,112+16*cnt,144,CPGE,44,64+16*cnt,16,16);
    DLLPage(CPGE); DLSOut(LoadData[cnt].name,62,67+16*cnt);
    sprintf(ostr,"Preis: %d %s (%s)",LoadData[cnt].price+500*GameLevel,UPCurrency,RankName[LoadData[cnt].frank+GameLevel]);
    DLSOut(ostr,62,73+16*cnt);
    }
  ClearIcons();
  CreateIcon(0,100,159,50,"Abbruch");
  CreateZone(1,44,64,156,16*MaxLoad-1,0);
  if (EIcIncom(0)==1)
    {
    wchos=BoundBy((MouseY()-64)/16,0,MaxLoad-1);
    if (army->rank<LoadData[wchos].frank+GameLevel)
      { sprintf(ostr,"Muss mindestens %s sein,|um %s %s mit sich zu fÅhren.",RankName[LoadData[wchos].frank+GameLevel],genart[LoadData[wchos].genus],LoadData[wchos].name);
	Message(ostr); return; }
    if (LoadData[wchos].price+500*GameLevel>Player[army->owner].money) { Message("Ihr habt nicht genug Geld!"); return; }
    Player[army->owner].money-=LoadData[wchos].price+500*GameLevel;
    for (cnt=0; cnt<6; cnt++) if (army->load[cnt]==-1) { army->load[cnt]=wchos; break; }
    sprintf(ostr,"%s kauft|%s %s",army->name,genart[LoadData[wchos].genus],LoadData[wchos].name);
    Message(ostr);
    }
  }

void CASubSellMaterial(ARMYTYPE *army)
  {
  int cnt; BYTE wchos=0;
  DLLPage(CPGE);
  for (cnt=0; cnt<6; cnt++) if (army->load[cnt]>=0) wchos=1;
  if (!wchos) { sprintf(ostr,"%s hat kein Material.",army->name); Message(ostr); return; }
  DrawWindowT(49,70,150,130,"Material verkaufen");
  DLSOutF(RankName[army->rank],100,82,WT1,0,1);
  DLSOutF(army->name,100,88,WT1,0,1);
  DrawMaterialBox(CPGE,army,52,97);
  DLLPage(CPGE);
  ClearIcons();
  CreateIcon(0,80,118,40,"Abbruch");
  CreateZone(1,52,97,95,15,0);
  if (EIcIncom(0)==1)
    {
    wchos=BoundBy((MouseX()-52)/16,0,5);
    if (army->load[wchos]>=0)
      {
      sprintf(ostr,"%s verkaufen|fÅr %d %s?",LoadData[army->load[wchos]].name,(LoadData[army->load[wchos]].price+500*GameLevel)*8/10,UPCurrency);
      if (Decision(ostr))
	{
	Player[army->owner].money+=(LoadData[army->load[wchos]].price+500*GameLevel)*8/10;
	army->load[wchos]=-1; CheckDownLoad(army);
	}
      }
    }
  }

BYTE CityAction(ARMYTYPE *army)
  {
  CITYTYPE *city;
  HEXLOC cloc;
  BYTE exok=0;
  while (Mousebut());
  cloc.x=army->cx; cloc.y=army->cy;
  city=CityAtHex(cloc);
  if (!city) return 0;
  if (city->owner!=army->owner)
    {
    if (city->owner<0) sprintf(ostr,"%s ist neutral!",city->name);
    else sprintf(ostr,"%s gehîrt %s!",city->name,Player[city->owner].name);
    Message(ostr); return 1;
    }
  do
    {
    MarkPlayer(army->owner); DLLPage(CPGE);
    sprintf(ostr,"%s (%d)",city->name,city->pop);
    switch (city->type)
      {
      case 0: switch (FormMenu(ostr,"Clonks anwerben|Fertig",1))
		{
		case -1: case 1: exok=1; break;
		case 0: CASubHireClonks(army,city); break;
		}
	      break;
      case 1: switch (FormMenu(ostr,"Clonks anwerben|Material verkaufen|Fertig",2))
		{
		case -1: case 2: exok=1; break;
		case 0: CASubHireClonks(army,city); break;
		case 1: CASubSellMaterial(army); break;
		}
	      break;
      case 2: switch (FormMenu(ostr,"Captain anwerben|Material kaufen|Material verkaufen|Fertig",3))
		{
		case -1: case 3: exok=1; break;
		case 0: CASubHireCaptain(army,city); break;
		case 1: CASubBuyMaterial(army); break;
		case 2: CASubSellMaterial(army); break;
		}
	      break;
      }
    }
  while (!exok);
  return 1;
  }

BYTE CityList(BYTE plr)
  {
  static BYTE ctypecol[3]={41,33,20};
  int cnt;
  CITYTYPE *city;
  char *lstbuf; BYTE *colbuf;
  int pos=0,enc=-1,enn=PlrCities(plr);
  int saptr,*cnumbuf;
  if (!(lstbuf=new char[42*enn])) { EmMessage("Programmfehler|Nicht genug Speicher"); return 0; }
  if (!(colbuf=new BYTE[enn])) { delete [] lstbuf; EmMessage("Programmfehler|Nicht genug Speicher"); return 0; }
  if (!(cnumbuf=new int[enn])) { delete [] lstbuf; delete [] colbuf; EmMessage("Programmfehler|Nicht genug Speicher"); return 0; }
  for (cnt=0; cnt<3; cnt++)
    {
    city=FirstCity; saptr=0;
    while (city)
      {
      if (city->owner==plr)
	{
	if (city->type==cnt)
	  {
	  sprintf((lstbuf+(pos*42)),"%-15s %5d",city->name,city->pop);
	  colbuf[pos]=ctypecol[cnt];
	  cnumbuf[pos]=saptr;
	  pos++;
	  }
	saptr++;
	}
      city=(CITYTYPE *) city->next;
      }
    }
  pos=0;
  DrawWindowT(10,26,209,189,"StÑdte");
  ClearIcons();
  CreateIcon(0,65,175,40,"OK");
  CreateIcon(1,115,175,40,"Karte");
  CreateLstB(0,20,38,42,20,enn,pos,&enc,"Name        Einwohner",lstbuf,colbuf,1);
  if ((EIcIncom(0)==1) && (enc>=0))
    {
    city=FirstCity; saptr=0;
    while (city)
      {
      if ((city->owner==plr) && (saptr==cnumbuf[enc]))
	{
	CMX=city->cx-10; CMY=city->cy-6;
	delete [] lstbuf; delete [] colbuf; delete [] cnumbuf;
	return 1;
	}
      if (city->owner==plr) saptr++;
      city=(CITYTYPE *) city->next;
      }
    }
  delete [] lstbuf; delete [] colbuf; delete [] cnumbuf;
  return 0;
  }

void ECISubDisbClnks(ARMYTYPE *army)
  {
  int cic=0,change=0;
  BYTE exok=0;
  DrawWindowT(30,50,190,125,"Clonks entlassen");
  DLSOutF("Armee von",70,65,WT1,0,1);
  DLSOutF(RankName[army->rank],70,71,WT1,0,1);
  DLSOutF(army->name,70,77,WT1,0,1);
  DLSOutF("Entlassen",150,77,WT1,0,1);
  ClearIcons();
  CreateIcon(0,60,110,45,"OK");
  CreateIcon(1,115,110,45,"Abbruch");
  CreateIcon(2,86,89,12,"<<");
  CreateIcon(3,102,89,6,"<");
  CreateIcon(4,112,89,6,">");
  CreateIcon(5,122,89,12,">>");
  do
    {
    sprintf(ostr,"%03d",army->clonks+change); DLSOutF(ostr,70,90,WT1,1,1);
    sprintf(ostr,"%03d",-change); DLSOutF(ostr,150,90,WT1,1,1);
    switch (EIcIncom(&cic))
      {
      case -1: case 1: exok=1; break;
      case 0: exok=2; break;
      case 2: while (change<0) change++; break;
      case 3: if (change<0) change++; break;
      case 4: if (change>0-army->clonks) change--; break;
      case 5: while (change>0-army->clonks) change--; break;
      }
    }
  while (!exok);
  if (exok==2) army->clonks+=change;
  }

void ExactCaptainInfo(ARMYTYPE *army)
  {
  BYTE exok; int cic=0;
  do
    {
    exok=0;
    DrawWindow(47,50,167,142);
    DLSOut("Name:",52,58);
    sprintf(ostr,"Rang: %s",RankName[army->rank]); DLSOut(ostr,52,68);
    sprintf(ostr,"Armee: %d Clonks",army->clonks); DLSOut(ostr,52,74);
    sprintf(ostr,"Dienstzeit: %d ZÅge",Round-army->since); DLSOut(ostr,52,80);
    sprintf(ostr,"Erfolge/RÅckzÅge: %d/%d",army->won,army->retr); DLSOut(ostr,52,86);
    sprintf(ostr,"Erfahrung: %d",army->exp); DLSOut(ostr,52,92);
    sprintf(ostr,"Aktionspunkte: %d/%d",army->acp,7+army->rank*2); DLSOut(ostr,52,98);
    DLSOut("Material:",52,104);
    DrawMaterialBox(CPGE,army,52,110); DLLPage(CPGE);
    ClearIcons();
    CreateIcon(0,52,131,35,"OK");
    CreateIcon(1,92,131,70,"Clonks entlassen");
    CreateZone(2,52,110,95,15,0);
    CreateTxtB(0,76,56,15,Min(DLSLen(army->name),14),army->name);
    do
      switch (EIcIncom(&cic))
	{
	case -1: case 0: exok=1; break;
	case 1: ECISubDisbClnks(army); exok=2; break;
	case 2: if (MatInfo(army,(MouseX()-52)/16)) exok=2; break;
	}
    while (!exok);
    }
  while (exok==2);
  }

ARMYTYPE *ArmyList(BYTE plr, ARMYTYPE *army)
  {
  ARMYTYPE *carmy;
  int saptr,cnt;
  char *lstbuf; BYTE *colbuf;
  int pos=0,enc=-1,enn=PlrArmies(plr);
  char matstr[7];
  lstbuf=new char[42*enn]; if (!lstbuf) { EmMessage("Programmfehler|Nicht genug Speicher"); return 0; }
  colbuf=new BYTE[enn]; if (!colbuf) { delete [] lstbuf; EmMessage("Programmfehler|Nicht genug Speicher"); return 0; }
  carmy=FirstArmy;
  while (carmy)
    {
    if (carmy->owner==plr)
      {
      for (cnt=0; cnt<6; cnt++) if (carmy->load[cnt]>=0) matstr[cnt]=*LoadData[carmy->load[cnt]].name; else matstr[cnt]=32; matstr[6]=0;
      sprintf((lstbuf+(pos*42)),"%-15s %5d %3d %3d %s",carmy->name,carmy->clonks,carmy->exp,carmy->acp,matstr);
      colbuf[pos]=22-carmy->rank;
      if (carmy==army) enc=pos;
      pos++;
      }
    carmy=(ARMYTYPE *) carmy->next;
    }
  pos=0;
  DrawWindowT(10,26,209,189,"Armeen");
  ClearIcons();
  CreateIcon(0,65,175,40,"OK");
  CreateIcon(1,115,175,40,"AuswÑhlen");
  CreateLstB(0,20,38,42,20,enn,pos,&enc,"Name           Clonks EXP ACP Material",lstbuf,colbuf,1);
  army=0;
  if (EIcIncom(0)==1)
    {
    carmy=FirstArmy; saptr=0;
    while (carmy)
      {
      if ((carmy->owner==plr) && (saptr==enc))
	{
	CMX=carmy->cx-10; CMY=carmy->cy-6;
	delete [] lstbuf; delete [] colbuf;
	return carmy;
	}
      if (carmy->owner==plr) saptr++;
      carmy=(ARMYTYPE *) carmy->next;
      }
    }
  delete [] lstbuf; delete [] colbuf;
  return 0;
  }

void LandStatus(BYTE plr)
  {
  int cnt,xcnt,ycnt,lmass[MaxTile];
  DWRD tlmass=0,tlinc=0;
  DrawWindowT(10,26,209,189,"Landbesitz");
  sprintf(ostr,"%s %s",PRankName[Player[plr].rank],Player[plr].name); DLSOutF(ostr,110,38,WT1,0,1);
  for (cnt=1; cnt<MaxTile; cnt++) lmass[cnt]=0;
  DLLPage(MAPPage); for (xcnt=0; xcnt<MapSize; xcnt++) for (ycnt=0; ycnt<MapSize; ycnt++) if (DLGPixF(200+xcnt,ycnt)==plr) lmass[DLGPixF(xcnt,ycnt)]++; DLLPage(CPGE);
  for (cnt=1; cnt<MaxTile; cnt++)
    {
    tlmass+=lmass[cnt]; tlinc+=lmass[cnt]*TileVal[cnt];
    sprintf(ostr,"%10s %5d Hektar %5d %s",TileName[cnt],lmass[cnt],lmass[cnt]*TileVal[cnt],UPCurrency);
    DLSOut(ostr,20,44+6*cnt);
    }
  sprintf(ostr," Insgesamt %5lu Hektar %5lu %s",tlmass,tlinc,UPCurrency); DLSOut(ostr,20,50+6*MaxTile);
  ClearIcons();
  CreateIcon(0,100,175,20,"OK");
  EIcIncom(0);
  }

void PolitStatus(BYTE plr)
  {
  int cnt,tmark;
  DrawWindowT(10,26,209,189,"Politik");
  sprintf(ostr,"%s %s",PRankName[Player[plr].rank],Player[plr].name); DLSOutF(ostr,110,38,WT1,0,1);
  DLSOut("Beziehungen:",20,50);
  for (cnt=0, tmark=56; cnt<4; cnt++)
    if ((cnt!=plr) && Player[cnt].status)
      {
      sprintf(ostr,"zu Ä%c%s %sÄ%c: Ä%c%s",32+4*cnt+2,PRankName[Player[cnt].rank],Player[cnt].name,WT1,236+Player[plr].prel[cnt]/10,PRelName[Player[plr].prel[cnt]/10]);
      DLSOut(ostr,20,tmark);
      tmark+=6;
      }
  ClearIcons();
  CreateIcon(0,100,175,20,"OK");
  EIcIncom(0);
  }

ARMYTYPE *PlayerStatus(BYTE plr, ARMYTYPE *army)
  {
  ARMYTYPE *newarmy;
  int cic=0;
  BYTE exok;
  do
    {
    exok=0;
    DrawWindowT(10,26,209,189,"Status");
    sprintf(ostr,"%s %s",PRankName[Player[plr].rank],Player[plr].name); DLSOutF(ostr,110,38,WT1,0,1);
    sprintf(ostr,"Vermîgen: %lu %s",Player[plr].money,UPCurrency); DLSOut(ostr,20,50);
    sprintf(ostr,"    Volk: %lu Clonks",PlrPeople(plr,1)); DLSOut(ostr,20,56);
    sprintf(ostr,"  Armeen: %d (%d Clonks)",PlrArmies(plr),PlrSoldiers(plr)); DLSOut(ostr,20,62);
    sprintf(ostr,"  StÑdte: %d",PlrCities(plr)); DLSOut(ostr,20,68);
    sprintf(ostr,"    Land: %d Hektar",PlrLand(plr)); DLSOut(ostr,20,74);
    sprintf(ostr,"      Clonks geboren: %ld",Player[plr].popb); DLSOut(ostr,20,90);
    sprintf(ostr,"   Clonks verstorben: %ld",Player[plr].popd); DLSOut(ostr,20,96);
    sprintf(ostr,"Clonks angeschlossen: %ld",Player[plr].popj); DLSOut(ostr,20,102);
    sprintf(ostr,"           Migration: %ld",Player[plr].popm); DLSOut(ostr,20,108);
    sprintf(ostr,"           Insgesamt: %ld",Player[plr].popb-Player[plr].popd+Player[plr].popj+Player[plr].popm); DLSOut(ostr,20,114);
    sprintf(ostr,"  Stimmung des Volks: Ä%c%s",236+Player[plr].pmood/10,MoodName[BoundBy(Player[plr].pmood/10,0,9)]); DLSOut(ostr,20,126);
    sprintf(ostr,"     Steuereinnahmen: %lu %s",Player[plr].income,UPCurrency); DLSOut(ostr,45,140);
    sprintf(ostr,"         LandertrÑge: %lu %s",Player[plr].lincome,UPCurrency); DLSOut(ostr,45,146);
    ClearIcons();
    CreateIcon(0,100,175,20,"OK");
    CreateIcon(1,150,50,50,"Armeen");
    CreateIcon(2,150,58,50,"StÑdte");
    CreateIcon(3,150,66,50,"Land");
    CreateIcon(4,150,74,50,"Politik");
    CreateValB(1,20,140,1,30+5*Player[plr].rank,1,&Player[plr].tax,"Steuern"); DLSOut("%",50,148);
    do
      switch(EIcIncom(&cic))
	{
	case -1: case 0: exok=1; break;
	case 1: newarmy=ArmyList(plr,army); exok=2; if (newarmy) { army=newarmy; exok=1; } break;
	case 2: if (CityList(plr)) exok=1; else exok=2; break;
	case 3: LandStatus(plr); exok=2; break;
	case 4: PolitStatus(plr); exok=2; break;
	}
    while (!exok);
    }
  while (exok==2);
  return army;
  }

void GameInfo(void)
  {
  static char *glname[3]={"Leicht","Mittel","Schwer"};
  sprintf(ostr,"RedWolf Design CLONK 2 Debakel|Shareware Version 1.0|Ä%c%sÄ%c|Spiel: %s",
	  Regd() ? WT1 : CRD, Regd() ? "Registrierte Version" : "Nicht registriert!",WT1,glname[GameLevel]);
  Message(ostr);
  }

BYTE PlayerAction(void)
  {
  ARMYTYPE *army,*deadarmy;
  int ctx,cty;
  AICOM inc;
  BYTE nook;
  HEXLOC cloc;
  CITYTYPE *ccity;
  if (!Player[CPlr].status) return 1;
  army=FirstArmy; while (army && (army->owner!=CPlr)) army=(ARMYTYPE *) army->next;
  if (!army) return 1;
  MarkPlayer(CPlr);
  CMX=army->cx-10; CMY=army->cy-6; ctx=CMX; cty=CMY;
  do
    {
    nook=2;
    cloc.x=army->cx; cloc.y=army->cy;
    ccity=CityAtHex(cloc); if (ccity) if (ccity->owner==CPlr) army->cstr=100;
    MASubOccTerr(cloc,CPlr);
    MarkArmy(army); ScrollMapTo(CPGE,CMX,CMY,ctx,cty,1);
    if (CheckPromotion(army)) { MarkArmy(army); ScrollMapTo(CPGE,CMX,CMY,ctx,cty,1); }
    SoundFX(random(3));
    CreateNOIcons();
    do
      {
      inc=AIcIncom(1);
      switch (inc.com.cn)
	{
	case 13: inc.icn=21; break;
	case 27: inc.icn=20; break;
	case 32: inc.icn=12; break;
	}
      switch (inc.com.xn)
	{
	case 72: ScrollMapTo(CPGE,CMX,CMY,CMX,CMY-1,0); break;
	case 80: ScrollMapTo(CPGE,CMX,CMY,CMX,CMY+1,0); break;
	case 75: ScrollMapTo(CPGE,CMX,CMY,CMX-2,CMY,0); break;
	case 77: ScrollMapTo(CPGE,CMX,CMY,CMX+2,CMY,0); break;
	}
      switch (inc.icn)
	{
	case  0: army=MapAction(army,inc); break;
	case  1: case 22: army=PlayerStatus(CPlr,army); ctx=CMX; cty=CMY; nook=3; break;
	case  2: ScrollMapTo(CPGE,CMX,CMY,inc.com.x*MapSize/50-10,inc.com.y*MapSize/50-6,0); break;
	case  3: if (CityAction(army)) { ctx=army->cx-10; cty=army->cy-6; nook=3; } break;
	case  4: ExactCaptainInfo(army); ctx=CMX; cty=CMY; nook=3; break;
	case  5: MatUse(army,inc.com.x/16); break;
	case  6: GameInfo(); MarkArmy(army); ScrollMapTo(CPGE,CMX,CMY,CMX,CMY,0); CreateNOIcons(); break;
	case 10: army=PrevArmy(army); ctx=army->cx-10; cty=army->cy-6; nook=3; break;
	case 11: ScrollMapTo(CPGE,CMX,CMY,army->cx-10,army->cy-6,1); break;
	case 12: army=NextArmy(army); ctx=army->cx-10; cty=army->cy-6; nook=3; break;
	case 13: ++UPMapInfo%=3; ScrollMapTo(CPGE,CMX,CMY,CMX,CMY,0); break;
	case 14: Toggle(UPPolMap); CreateFullMap(); ScrollMapTo(CPGE,CMX,CMY,CMX,CMY,0); break;
	case 15: Toggle(UPWeather); ScrollMapTo(CPGE,CMX,CMY,CMX,CMY,0); break;
	case 20: if (!GameOptions()) nook=0; else { ctx=CMX; cty=CMY; nook=3; } break;
	case 21: nook=1; break;
	}
      if (!army->cstr)
	{
	nook=3; deadarmy=army;
	army=NextArmy(army); ctx=army->cx-10; cty=army->cy-6;
	if (army==deadarmy) nook=1;
	DeleteArmy(deadarmy);
	}
      }
    while (nook==2);
    }
  while (nook==3);
  return nook;
  }

//---------------------- End of Round Processing -----------------------------

int FTextOut(char *txt, int tx, int ty, int opw)
  {
  int hpos=0,vpos=0;
  char *advptr;
  BYTE ccol=BGC;
  while (*txt)
    {
    advptr=txt; while ((*advptr!=' ') && (*advptr!='|') && *advptr) advptr++;
    if (advptr-txt>opw) return vpos;
    if (advptr-txt<=opw-hpos)
      while (txt<advptr+1)
	{
	if (*txt=='|') { hpos=0; vpos++; txt++; }
	else if (*txt=='Ä') { ccol=*(txt+1); txt+=2; }
	     else { DLCOut(*txt,tx+4*hpos,ty+6*vpos,ccol,0); txt++; hpos++; }
	if (!*txt) return (vpos+1);
	}
    else
      { hpos=0; vpos++; }
    }
  return (vpos+1);
  }

void DrawHerald(void)
  {
  DrawWindow(10,10,209,189);
  DLBoxF(15,15,204,173,FGC);
  BMove(GFXPage,0,144,CPGE,52,20,112,16,0,0);
  sprintf(ostr,"Zug %d",Round); DLSOut(ostr,175,20);
  }

void HeraldOut(int &hmark, char *ostr)
  {
  hmark+=FTextOut(ostr,20,41+6*hmark,45);
  if (hmark>=20) { ClearIcons(); CreateIcon(0,90,178,40,"Weiter"); EIcIncom(0); DLBoxF(15,41,204,173,FGC); hmark=0; }
  }

void CheckOccupation(CITYTYPE *city, int &hmark)
  {
  ARMYTYPE *army;
  HEXLOC cloc;
  BYTE oocol;
  cloc.x=city->cx; cloc.y=city->cy;
  army=ArmyAtHex(cloc);
  if (!army || (army->rank==MaxRank)) { city->ocby=-1; city->ocdur=0; return; }
  if (army->owner!=city->owner)
    {
    if (army->owner!=city->ocby) { city->ocby=army->owner; city->ocdur=0; }
    else
      {
      city->ocdur++;
      if (city->ocdur==1+GameLevel)
	{
	oocol=(city->owner>=0) ? 32+4*city->owner+2 : BGC;
	if (city->owner>=0) PRelChange(2,army->owner,city->owner);
	Player[city->owner].popj-=city->pop;
	city->owner=army->owner;
	Player[city->owner].popj+=city->pop;
	army->exp=BoundBy(army->exp+1+city->type,0,1000);
	MASubOccTerr(cloc,city->owner);
	DLLPage(CPGE);
	sprintf(ostr,"Die BÅrger von Ä%c%sÄ%c schliessen sich %s dem Volk von Ä%c%s %sÄ%c an.",
	  oocol,city->name,BGC,(!random(2)) ? "bereitwillig" : "widerwillig",32+city->owner*4+2,PRankName[Player[city->owner].rank],Player[city->owner].name,BGC);
	HeraldOut(hmark,ostr);
	}
      }
    }
  }

BYTE CheckElimination(int &hmark, BYTE plr)
  {
  int cnt,xcnt,ycnt; BYTE pnum=0;
  CITYTYPE *city=FirstCity;
  if (!PlrArmies(plr) && Player[plr].status)
    {
    sprintf(ostr,"Ä%c%s %s wurde eliminiert!",32+plr*4+2,PRankName[Player[plr].rank],Player[plr].name);
    HeraldOut(hmark,ostr);
    Player[plr].status=0;
    while (city) { if (city->owner==plr) city->owner=-1; city=(CITYTYPE *) city->next; }
    DLLPage(MAPPage); for (xcnt=0; xcnt<MapSize; xcnt++) for (ycnt=0; ycnt<MapSize; ycnt++) if (DLGPixF(200+xcnt,ycnt)==plr) DLSPixF(200+xcnt,ycnt,4); DLLPage(CPGE);
    }
  for (cnt=0; cnt<4; cnt++) if (Player[cnt].status) pnum++;
  if (pnum<2) return 0;
  return 1;
  }

BYTE ExpandCity(int &hmark, CITYTYPE *city, BYTE extp)
  {
  int tcnt=0;
  HEXLOC tloc;
  tloc.x=city->cx+random(3)-1; tloc.y=city->cy+random(3)-1;
  while (!Inside(tloc.x,0,MapSize) || !Inside(tloc.y,0,MapSize) || !Inside(HexTile(tloc),1,3))
    {
    tloc.x++; if (tloc.x==city->cx+2) { tloc.x=city->cx-1; tloc.y++; if (tloc.y==city->cy+2) tloc.y=city->cy-1; }
    tcnt++; if (tcnt==9) break;
    }
  if (tcnt<9)
    {
    DLSPixF(tloc.x,tloc.y,8+extp);
    DLLPage(CPGE);
    if (Round!=1)
      {
      if (!extp && !random(3)) { sprintf(ostr,"Ä%c%sÄ%c legt neues Ackerland an.",(city->owner>=0) ? 32+4*city->owner+2 : WT1,city->name,WT1); HeraldOut(hmark,ostr); }
      if (extp && !random(2)) { sprintf(ostr,"Ä%c%sÄ%c baut eine WindmÅhle.",(city->owner>=0) ? 32+4*city->owner+2 : WT1,city->name,WT1); HeraldOut(hmark,ostr); }
      }
    return 1;
    }
  DLLPage(CPGE);
  return 0;
  }

void CheckPPromotion(BYTE plr, int &hmark)
  {
  DWRD pscore=0;
  CITYTYPE *ccity=FirstCity;
  ARMYTYPE *carmy=FirstArmy;
  if (Player[plr].rank==MaxPRank-1) return;
  while (ccity) { if (ccity->owner==plr) pscore+=ccity->type+1; ccity=(CITYTYPE *) ccity->next; }
  while (carmy) { if (carmy->owner==plr) pscore+=carmy->rank+1; carmy=(ARMYTYPE *) carmy->next; }
  pscore+=PlrLand(plr)/25;
  if (pscore/30>Player[plr].rank)
    {
    sprintf(ostr,"Ä%c%s %s wird %s!",32+4*plr+2,PRankName[Player[plr].rank],Player[plr].name,PRankName[Player[plr].rank+1]);
    HeraldOut(hmark,ostr);
    Player[plr].rank++;
    }
  }

void NewMonsterHorde(int &hmark)
  {
  ARMYTYPE *nmons;
  CITYTYPE *tcity=FirstCity,*ccity=FirstCity;
  HEXLOC tloc=RandomLoc(); if (tloc.x<0) return;
  DLLPage(CPGE);
  if (ArmyAtHex(tloc) || CityAtHex(tloc)) return;
  nmons=NewArmy(5,tloc.x,tloc.y,0,0,GetDefMName(),MaxRank,100,random(5)+1,0,0);
  if (!nmons) { HeraldOut(hmark,"Der Speicher wird knapp..."); return; }
  if (FirstCity)
    {
    while (ccity) { if (HexDistance(nmons->cx,nmons->cy,ccity->cx,ccity->cy)<HexDistance(nmons->cx,nmons->cy,tcity->cx,tcity->cy)) tcity=ccity; ccity=(CITYTYPE *) ccity->next; }
    sprintf(ostr,"Monsterhorde von %d Monstern gesichtet bei Ä%c%sÄ%c!",nmons->clonks,(tcity->owner>=0) ? 32+4*tcity->owner+2 : WT1,tcity->name,WT1);
    HeraldOut(hmark,ostr);
    }
  }

BYTE FoundNewCity(int &hmark)
  {
  static char *setadv[4]={"Hoffnungsvolle","Fleissige","Durchtriebene","Einige"};
  CITYTYPE *ncity,*tcity=FirstCity,*ccity=FirstCity;
  HEXLOC tloc=RandomLoc(); if (tloc.x<0) return 0;
  if (ArmyAtHex(tloc) || CityAtHex(tloc)) return 0;
  ncity=NewCity(-1,tloc.x,tloc.y,GetDefCName(),0);
  DLLPage(CPGE);
  if (!ncity) { HeraldOut(hmark,"Der Speicher wird knapp..."); return 0; }
  if (FirstCity)
    {
    while (ccity) { if (HexDistance(ncity->cx,ncity->cy,ccity->cx,ccity->cy)<HexDistance(ncity->cx,ncity->cy,tcity->cx,tcity->cy)) tcity=ccity; ccity=(CITYTYPE *) ccity->next; }
    sprintf(ostr,"%s Siedler lassen sich bei Ä%c%sÄ%c nieder und grÅnden %s.",
	    setadv[random(4)],(tcity->owner>=0) ? 32+4*tcity->owner+2 : WT1,tcity->name,WT1,ncity->name);
    HeraldOut(hmark,ostr);
    }
  DLLPage(MAPPage); DLSPixF(ncity->cx,ncity->cy,5); DLLPage(CPGE);
  return 1;
  }

BYTE FoundNewMine(int &hmark)
  {
  CITYTYPE *tcity=FirstCity,*ccity=FirstCity;
  HEXLOC tloc=RandomLoc(4);
  if (!Inside(tloc.x,2,MapSize-3) || !Inside(tloc.y,2,MapSize-3)) return 0;
  if (ArmyAtHex(tloc) || CityAtHex(tloc)) return 0;
  DLLPage(CPGE);
  if (FirstCity)
    {
    while (ccity) { if (HexDistance(tloc.x,tloc.y,ccity->cx,ccity->cy)<HexDistance(tloc.x,tloc.y,tcity->cx,tcity->cy)) tcity=ccity; ccity=(CITYTYPE *) ccity->next; }
    sprintf(ostr,"Gold gefunden bei Ä%c%sÄ%c!",(tcity->owner>=0) ? 32+4*tcity->owner+2 : WT1,tcity->name,WT1);
    HeraldOut(hmark,ostr);
    }
  DLLPage(MAPPage); DLSPixF(tloc.x,tloc.y,10); DLLPage(CPGE);
  return 1;
  }

void MoveMonster(ARMYTYPE *mons, int &hmark)
  {
  CITYTYPE *tcity=FirstCity,*ccity=FirstCity;
  HEXLOC tloc;
  int mkill;
  mons->acp=5;
  switch (mons->face) // face=order type   hair=order dur
    {
    case 0: // attack closest city
      if (!FirstCity) mons->face=random(4)+1;
      else
	while (mons->acp)
	  {
	  while (ccity) { if (HexDistance(mons->cx,mons->cy,ccity->cx,ccity->cy)<HexDistance(mons->cx,mons->cy,tcity->cx,tcity->cy)) tcity=ccity; ccity=(CITYTYPE *) ccity->next; }
	  tloc.x=mons->cx+Sign(tcity->cx-mons->cx); tloc.y=mons->cy+Sign(tcity->cy-mons->cy);
	  if ((tloc.x==tcity->cx) && (tloc.y==tcity->cy))
	    {
	    if (!ArmyAtHex(tloc))
	      {
	      mkill=Min(random(20*mons->clonks)+3,tcity->pop);
	      tcity->pop-=mkill; Player[tcity->owner].popd+=mkill;
	      sprintf(ostr,"Monsterhorde %s terrorisiert die Einwohner von Ä%c%sÄ%c! Verluste: %d.",mons->name,(tcity->owner>=0) ? 32+4*tcity->owner+2 : WT1,tcity->name,WT1,mkill);
	      DLLPage(CPGE); HeraldOut(hmark,ostr);
	      if (tcity->owner>=0) Player[tcity->owner].pmood=BoundBy(Player[tcity->owner].pmood-5,0,99);
	      }
	    mons->face=random(4)+1; mons->hair=random(10)+1; mons->acp=0;
	    }
	  else
	    {
	    if (HexTile(tloc) && !ArmyAtHex(tloc))
	      { if (TileACP[HexTile(tloc)]<=mons->acp) { mons->acp-=TileACP[HexTile(tloc)]; mons->cx=tloc.x; mons->cy=tloc.y; } else mons->acp=0; }
	    else
	      { mons->face=random(4)+1; mons->hair=random(10)+1; mons->acp=0; }
	    }
	  }
      break;
    case 1: case 2: case 3: case 4: // Move
      while (mons->acp)
	{
	switch (mons->face)
	  {
	  case 1: tloc.x=mons->cx; tloc.y=mons->cy-1; break;
	  case 2: tloc.x=mons->cx; tloc.y=mons->cy+1; break;
	  case 3: tloc.x=mons->cx-1; tloc.y=mons->cy; break;
	  case 4: tloc.x=mons->cx+1; tloc.y=mons->cy; break;
	  }
	if (!Inside(tloc.x,1,MapSize-2) || !Inside(tloc.y,1,MapSize-2) || !HexTile(tloc) || ArmyAtHex(tloc) || CityAtHex(tloc) || !mons->hair)
	  { mons->face=random(5); mons->hair=random(10)+1; mons->acp=0; }
	else
	  { if (TileACP[HexTile(tloc)]<=mons->acp) { mons->acp-=TileACP[HexTile(tloc)]; mons->cx=tloc.x; mons->cy=tloc.y; mons->hair--; } else mons->acp=0; }
	}
      break;
    }
  DLLPage(CPGE);
  }

void WeatherChange(int &hmark)
  {
  static char *wstrname[10]={"Sehr schwache","Schwache","Leichte","Auffrischende","In Bîen auffrischende","In Bîen starke","Starke","Sehr starke","StÅrmische","Orkanartige"};
  static char *wdirname[8]={"nîrdlichen","nordîstlichen","îstlichen","sÅdîstlichen","sÅdlichen","sÅdwestlichen","westlichen","nordwestlichen"};
  int cnt,wdnmark;
  Weather.wdir+=(random(31)-15)*3; WrapAround(Weather.wdir,0,359);
  if (!random(6)) Weather.wdir=random(360);
  Weather.wstr=BoundBy(Weather.wstr+random(31)-15,0,99);
  if (!random(6)) Weather.wstr=random(100);
  for (cnt=0; cnt<MaxCloud; cnt++)
    if (Weather.clstat[cnt])
      {
      Weather.clloc[cnt].x+=sin(Rad(Weather.wdir))*Weather.wstr/10;
      WrapAround(Weather.clloc[cnt].x,-3,MapSize+3);
      Weather.clloc[cnt].y-=cos(Rad(Weather.wdir))*Weather.wstr/10;
      WrapAround(Weather.clloc[cnt].y,-3,MapSize+3);
      }
  wdnmark=Weather.wdir+22+180; WrapAround(wdnmark,0,359); wdnmark/=45;
  sprintf(ostr,"Wetter: %s Winde aus %s Richtungen.",wstrname[Weather.wstr/10],wdirname[wdnmark]);
  if (!random(3)) HeraldOut(hmark,ostr);
  }

void EORSubStBar(DWRD val, DWRD maxval, BYTE plr, int ty)
  {
  DLBoxF(20,ty,21+180*Min(val,maxval)/maxval,ty+4,32+4*plr+3);
  sprintf(ostr,"%lu",val); DLSOut(ostr,21,ty);
  }

void EORStatistic(void)
  {
  int cnt,omark,cic=0;
  BYTE cstat=0;
  DLBoxF(149,177,201,186,WG1);
  do
    {
    DLBoxF(15,41,204,173,FGC);
    DLSOutF("Statistik",110,41,BGC,0,1); // show happiness
    switch (cstat)
      {
      case 0:
	DLSOut("Vermîgen",20,50);
	for (cnt=0,omark=0; cnt<4; cnt++) if (Player[cnt].status) EORSubStBar(Player[cnt].money,50000L,cnt,56+6*omark++);
	DLSOut("Volk",20,80);
	for (cnt=0,omark=0; cnt<4; cnt++) if (Player[cnt].status) EORSubStBar(PlrPeople(cnt,1),50000L,cnt,86+6*omark++);
	DLSOut("Armeen",20,110);
	for (cnt=0,omark=0; cnt<4; cnt++) if (Player[cnt].status) EORSubStBar(PlrArmies(cnt),100,cnt,116+6*omark++);
	DLSOut("StÑdte",20,140);
	for (cnt=0,omark=0; cnt<4; cnt++) if (Player[cnt].status) EORSubStBar(PlrCities(cnt),100,cnt,146+6*omark++);
	break;
      case 1:
	DLSOut("Landbesitz",20,50);
	for (cnt=0,omark=0; cnt<4; cnt++) if (Player[cnt].status) EORSubStBar(PlrLand(cnt),MapSize*MapSize/2,cnt,56+6*omark++);
	break;
      }
    DLLPage(CPGE); ClearIcons(); CreateIcon(0,90,178,40,"OK"); CreateIcon(1,150,178,50,"Mehr");
    cstat++; cstat%=2;
    }
  while (EIcIncom(&cic)==1);
  }

BYTE EndOfRound(void)
  {
  int cnt,cnt2,hmark=0;
  ARMYTYPE *army=FirstArmy;
  CITYTYPE *city=FirstCity;
  BYTE gamecon=1;
  long mdch,cpopb,cpopd,cpopm;
  BYTE redrm=0;
  BYTE pnum; DACARRAY palbuf;
  ClearGFXStati();
  DrawHerald();
  DLLPage(MAPPage);
  Player[0].lincome=Player[1].lincome=Player[2].lincome=Player[3].lincome=0;
  for (cnt=0; cnt<MapSize; cnt++) for (cnt2=0; cnt2<MapSize; cnt2++)
    if (DLGPixF(200+cnt,cnt2)<4)
      Player[DLGPixF(200+cnt,cnt2)].lincome+=TileVal[DLGPixF(cnt,cnt2)];
  DLLPage(CPGE);
  for (cnt=0; cnt<4; cnt++)
    {
    Player[cnt].income=(PlrPeople(cnt,0)*Player[cnt].tax)/100;
    Player[cnt].money+=Player[cnt].income+Player[cnt].lincome;
    mdch=(((35-Player[cnt].tax-5*GameLevel)*3.34)-Player[cnt].pmood)/3;
    Player[cnt].pmood=BoundBy(Player[cnt].pmood+mdch,0,99);
    Player[cnt].popb=Player[cnt].popd=Player[cnt].popj=Player[cnt].popm=0;
    gamecon=CheckElimination(hmark,cnt);
    }
  while (army)
    {
    if (army->rank==MaxRank) MoveMonster(army,hmark);
    army->acp=7+army->rank*2;
    army=(ARMYTYPE *) army->next;
    }
  while (city)
    {
    CheckOccupation(city,hmark);
    cpopb=city->pop/50+1-GameLevel;
    cpopd=Min(city->pop/75,city->pop);
    cpopm=0;
    if (city->owner>=0) cpopm=Max(city->pop*(Player[city->owner].pmood-55L)/2500L,-(city->pop-cpopd));
    city->pop=BoundBy(city->pop+cpopb-cpopd+cpopm,0,50000);
    if (city->owner>=0)
      {
      Player[city->owner].popb+=cpopb;
      Player[city->owner].popd+=cpopd;
      Player[city->owner].popm+=cpopm;
      }
    if (Inside(city->type,0,1))
      {
      if ((city->pop*(2-city->type))/800>city->fields) if (city->fields<10) { city->fields++; if (ExpandCity(hmark,city,0)) redrm=1; }
      if ((city->pop*(2-city->type))/1500>city->wmills) if (city->wmills<5) { city->wmills++; if (ExpandCity(hmark,city,1)) redrm=1; }
      }
    if ((city->type==0) && (city->pop>=1000))
      {
      sprintf(ostr,"Ä%c%sÄ%c wird das Stadtrecht verliehen.",(city->owner>=0) ? 32+4*city->owner+2 : WT1,city->name,WT1);
      HeraldOut(hmark,ostr);
      city->type=1;
      DLLPage(MAPPage); DLSPixF(city->cx,city->cy,6); DLLPage(CPGE); redrm=1;
      }
    city=(CITYTYPE *) city->next;
    }
  PRelChange(0);
  for (cnt=0; cnt<4; cnt++) CheckPPromotion(cnt,hmark);
  if (!Regd() && !random(BoundBy(30-ElapsedTime(),1,30)))
    switch (random(3))
      {
      case 0: HeraldOut(hmark,"CLONK 2 Debakel registrieren zu lassen kostet jetzt nur noch DM 20,-"); break;
      case 1: HeraldOut(hmark,"Da spielt doch wieder jemand, der noch nicht registriert ist..."); break;
      case 2: HeraldOut(hmark,"Monsterhorde Reisswolf zerfetzt alle nicht registrierten CLONK-Spieler."); break;
      }
  if ((MonsNum()<3+GameLevel) && !random(4)) NewMonsterHorde(hmark);
  if (!random(8+GameLevel)) if (FoundNewCity(hmark)) redrm=1;
  if (!random(7+GameLevel)) if (FoundNewMine(hmark)) redrm=1;
  DLLPage(CPGE); WeatherChange(hmark);
  if (redrm) { CreateFullMap(); PrepTravelMaps(); DLLPage(CPGE); }
  DLLPage(CPGE); ClearIcons(); CreateIcon(0,90,178,40,"OK"); CreateIcon(1,150,178,50,"Statistik");
  if (EIcIncom(0)==1) EORStatistic();
  if (!gamecon)
    {
    pnum=0; for (cnt=0; cnt<4; cnt++) if (Player[cnt].status) pnum++;
    if (!pnum) Message("Keiner gewinnt das Debakel.");
    if (pnum==1)
      {
      for (cnt=0; cnt<4; cnt++) if (Player[cnt].status) pnum=cnt;
      DrawWindow(55,5,265,195);
      GetDAC(80+8*pnum,8,palbuf); SetDAC(216,8,palbuf);
      LoadAGC("VICTORY.AGC",CPGE,60,10,0,0,(BYTE *) palbuf,"ZORNIG");
      sprintf(ostr,"%s %s gewinnt das Debakel!",PRankName[Player[pnum].rank],Player[pnum].name);
      DLSOutF(ostr,160,173,WT1,0,1);
      ClearIcons();
      CreateIcon(0,140,182,40,"OK");
      EIcIncom(0);
      }
    }
  if (!Regd() && (ElapsedTime()>PlayTime))
    {
    if (Decision("Ihr habt Euer Interesse an diesem Spiel unter Beweis gestellt|und Euch als wÅrdig erwiesen,|in den Kreis der CLONK-Spieler aufgenommen zu werden.|Leider ist dies nur in der registrierten Version mîglich.|Passwort jetzt eingeben ?")) EnterPassword();
    if (!Regd()) gamecon=0;
    }
  return gamecon;
  }

//------------------------- Main Functions -----------------------------------

void PlayGame(void)
  {
  BYTE gover=0;
  StartTime=RunMinutes(); PlayTime=30+random(20);
  DLClPage();
  if (!RestoreGameData()) { EmMessage("Programmfehler|Grafikdaten nicht verfÅgbar"); return; }
  do
    {
    if (!PlayerAction()) gover=1;
    else { CPlr++; if (CPlr==4) { if (!EndOfRound()) gover=1; CPlr=0; Round++; } }
    }
  while (!gover);
  SpriteDegeneration(); if (SDON) SoundDegeneration();
  }

void MainPrg(void)
  {
  BYTE endgame=0,firstmenu=1;
  GetPath(ostr); sprintf(SGPath,"%s\\*.SVG",ostr); sprintf(SCPath,"%s\\*.SCN",ostr); SGFile[0]=0;
  DLLPage(0); DLPPage(0); DLClPage();
  if (!MapBuf || !PolMapBuf) { EmMessage("Nicht genug Speicher!|Programm abgebrochen."); return; }
  Intro();
  DefColors();
  do
    {
    DLLPage(0); DLPPage(0); DLClPage();
    if (!Regd()) if (firstmenu) { ShareNotice(); firstmenu=0; } else Message("Bitte unterstÅtzt den Shareware-Markt|und lasst Euer Debakel registrieren!");
    switch(FormMenu("Debakel-Optionen","Neues Spiel starten|Altes Spiel laden|Szenario spielen|Credits|Ende",0))
      {
      case -1:
	endgame=1;
	break;
      case  0:
	if (NewGame()) PlayGame(); ClearGame();
	break;
      case  1:
	if (LoadGame(0)) PlayGame(); ClearGame();
	break;
      case  2:
	if (LoadScenario()) PlayGame(); ClearGame();
	break;
      case  3:
	Credits();
	break;
      case  4:
	endgame=1;
	break;
      }
    }
  while (!endgame);
  }

//--------------------------- void main(void) --------------------------------

void main(void)
  {
  if (!LoadConfig()) DefConfig(1);
  if (InitSVI(1))
    {
    IMsgOut("RedWolf Design CLONK 2 Debakel Version 1.0");
    IMsgOut("Allocating Map Memory..."); MapBuf=new BYTE [10000L]; PolMapBuf=new BYTE [10000L];
    if (conf.sfxa) { IMsgOut("Initializing Sound..."); InitSound(ctvpath,conf.sirq,conf.sprt); }
    if (!SDON) IMsgOut("Sound effects not available");
    randomize();
    MainPrg();
    if (SDON) CloseSound();
    if (MapBuf) delete [] MapBuf; if (PolMapBuf) delete [] PolMapBuf;
    CloseSVI();
    if (!SaveConfig()) cprintf("DEBAKEL.CFG konnte nicht gespeichert werden.\n\r");
    cprintf("Clonk mal wieder!\n\r");
    }
  else
    cprintf("RedWolf-D CLONK 2 Debakel lÑuft nur mit VGA-Karte und Mouse.\n\r");
  }
