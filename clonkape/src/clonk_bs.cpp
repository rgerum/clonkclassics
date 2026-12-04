/* Clonk A.P.E. (Advanced Players Edition), RedWolf Design 1995 */

/* The battle sequence (CLONK_BS.CPP).

   Reconstructed from the CLONK.EXE of the freeware release; no source of
   this version was ever published. Function and global variable names come
   from the debug symbol table left in the executable, everything else
   (local variables, static variables, struct fields, constants) is named
   after Clonk 2 Debakel and Clonk 3 Radikal, which share most of this code.

   The code follows the 16 bit original instruction by instruction where it
   matters: the order of random() calls, int being 16 bit, signed char.
   Deviations are marked with "Port:". */

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#include "clonk.h"

// Port: A.P.E. has its own random() in this module (see below).
#undef random

//-------------------------- Type Definitions ----------------------------------

typedef struct { int x, y, tx, act, phase, strn, fdur, fwin, rck; BYTE onf; } MANTYPE;
typedef struct { int x, y, act, phase, fdur, fwin, type; } ROCKTYPE;
typedef struct { int act, lx[40], ly[40]; } LIGHTYPE;
typedef struct { int x, y, act, type, bdur; } TREETYPE;
typedef struct { int act, x, y; } EXPLTYPE;
typedef struct { int act, x, y, xs; } COMETYPE;
typedef struct { BYTE type; int x, y, p; } PXSTYPE;

//------------------------------ Constants ------------------------------------

const int MaxMan=21;
const int MaxRck=250;
const int MaxTree=20;
const int MaxMons=5;
const int MaxWipf=15;

const int MaxSound=15;

const int PXSChunkSize=200,PXSMaxChunk=15;

// PXS types (as in Clonk 3)
const BYTE PXSINACTIVE=0,PXSWATER=1,PXSSMOKE=2,PXSMASSWATER=3,PXSSNOW=4,PXSZAP=5;

// Man activities (MANTYPE.act)
//  0 walk, 1 jump, 2 dig, 3 bridge?, 4 swim, 5 throw?, 6 fall/tumble,
//  7.. see MoveMan. 11 dead. -1 inactive.

//-------------------------- Global Variables ---------------------------------

PXSTYPE *PXSChunk[PXSMaxChunk];
PXSTYPE PXSCChunk1[PXSChunkSize];

BSPRITE TreeSpr[6];
BSPRITE CatSpr[2][6];
BSPRITE CarSpr;
BSPRITE EggSpr[4];
ASPRITE ManSpr[96];
ASPRITE FireSpr[4];
ASPRITE RckSpr[16];
ASPRITE MonSpr[7];
ASPRITE WipfSpr[9];

MANTYPE  Men1[MaxMan],Men2[MaxMan];
TREETYPE Trees[MaxTree];
ROCKTYPE Rocks[MaxRck];
EXPLTYPE Expln;
COMETYPE Comet;
LIGHTYPE Lgtn;
MANTYPE  Mons[MaxMons];
MANTYPE  Wipf[MaxWipf];

int Wind,Temp;
BYTE FPhase;
int CatS1,CatS2,CatL1,CatL2;
int CarS1,CarS2,CarL1,CarL2;
int caphas1,caphas2;

BSSTATUS BSA;

BYTE Tick2,Tick3;

DACARRAY CPal[2];

int FPS;
BYTE LowFPS,LowMem;
int STP;
BYTE SNDLoaded=0;

VOCTYPE Sound[MaxSound]; // Port: was BYTE far *Sound[15], the raw VOC files

int FRndBuf[500];
int FRndPtr=0;

//------------------------ Forward declarations ------------------------------

void Randomize3(void);
int  Rnd3(void);
void DrawSkyPix(int x, int y);
void DrawGroundPix(int x, int y);
void DrawLoamPix(int x, int y);
BYTE PXSPixFree(int x, int y);
void DrawTree(TREETYPE *tptr);
void DrawComet(void);
void DrawMan(MANTYPE *mptr, BYTE plyr);
void DrawRock(ROCKTYPE *rptr);
void DrawMonster(int mnum);
void DrawCat(BYTE plyr, int cstat, int dx, int dy);
void DrawCar(BYTE plyr, int cstat, int cht);
void ReleaseWater(int x, int y);
void CheckMenHit(int hx, int hy, MANTYPE *mptr, int range);
void CheckTreeHit(int hx, int hy);
void Explode(int x, int y);
void ZapNest(int x, int y, BYTE type);
void NewRockOut(int x, int y, int act, int phase, int fdur, int fwin, int type);
BYTE NewManOut(MANTYPE *men, int x, int y, int tx, int phase, int strn, int act, int fdur, int fwin, int rck, int onf);
void CheckWipf(MANTYPE *mptr);

//----------------------------- Utilities -----------------------------------

// Is a player taking part? The original tested the first character of the
// name (a null far pointer read harmless memory under DOS).
// Port: also accept a null pointer.
static BYTE PlrIn(const char *name)
  {
  return name && name[0];
  }

// Port: the help topic of the next SVI dialog (HelpIndex in SVI.CPP).
#define HELPTOPIC(topic) (HelpIndex=(topic))

// A.P.E.'s own random(): Borland's random() macro of STDLIB.H, compiled
// into this module as a function.
// Port: uses the Borland generator emulated in dl.
int random(int num)
  {
  return dl_random(num);
  }

void Randomize3(void)
  {
  int cnt;
  for (cnt=0; cnt<500; cnt++) FRndBuf[cnt]=random(3)-1;
  }

int Rnd3(void)
  {
  FRndPtr++; if (FRndPtr==500) FRndPtr=0;
  return FRndBuf[FRndPtr];
  }

//-------------------------------- Sound -------------------------------------

// Port: read one sound (a WORD length and a complete VOC file) from the
// open CLONK_BS.SND. The original allocated DOS memory for the whole VOC
// file and handed it to the driver; dl wants the data blocks only.
BYTE LoadSound(int fhnd, VOCTYPE *sptr)
  {
  WORD sndlen;
  BYTE *buf;
  int doff;
  sptr->start=NULL; sptr->size=0;
  if (!DOSRead(fhnd,&sndlen,2)) return 0;
  if (!(buf=(BYTE*) malloc(sndlen+1))) return 0;
  if (!DOSRead(fhnd,buf,sndlen)) { free(buf); return 0; }
  doff=(sndlen>=26) ? buf[20] | (buf[21]<<8) : sndlen;
  if (doff>sndlen) doff=sndlen;
  sptr->size=sndlen-doff;
  if (!(sptr->start=malloc(sptr->size+1))) { free(buf); sptr->size=0; return 0; }
  memcpy(sptr->start,buf+doff,sptr->size);
  free(buf);
  return 1;
  }

void BatSeqSoundGen(void)
  {
  int fhnd,cnt;
  BYTE loaded=0;
  HELPTOPIC("#SOUND LOADING ERROR");
  if (!DOSOpen("CLONK_BS.SND",&fhnd))
    { EmMessage("Sound file CLONK_BS.SND not found!"); return; }
  for (cnt=0; cnt<MaxSound; cnt++)
    {
    if (!LoadSound(fhnd,&Sound[cnt])) break;
    loaded++;
    }
  DOSClose(fhnd);
  if (loaded<MaxSound)
    {
    sprintf(OSTR,"File/Memory error|%d sounds not available",MaxSound-loaded);
    EmMessage(OSTR);
    }
  SNDLoaded=1;
  }

void BatSeqSoundDeGen(void)
  {
  int cnt;
  for (cnt=0; cnt<MaxSound; cnt++)
    DestroyVOC(&Sound[cnt]);
  }

//------------------------------ Sprites -------------------------------------

void BatSeqSpriteGen(void)
  {
  int cnt,cnt2;
  for (cnt=0; cnt<88; cnt++)
    CreateASprite(&ManSpr[cnt],2,128+48*(cnt%4),9*(cnt/4),8,9);   // Men
  CreateASprite(&ManSpr[88],2,0,132,8,9);                         // Dead men
  CreateASprite(&ManSpr[92],2,0,141,8,9);
  for (cnt=0; cnt<4; cnt++)
    {
    CreateASprite(&FireSpr[cnt],2,0,92+10*cnt,8,10);              // Fire
    CreateBSprite(&EggSpr[cnt],2,112,92+10*cnt,16,10);            // Egg
    CreateASprite(&RckSpr[cnt],2,0,150+4*cnt,4,4);                // Rocks
    CreateASprite(&RckSpr[cnt+4],2,32,150+4*cnt,4,4);
    CreateASprite(&RckSpr[cnt+8],2,0,166+4*cnt,4,4);
    CreateASprite(&RckSpr[cnt+12],2,32,166+4*cnt,4,4);
    }
  for (cnt=0; cnt<6; cnt++)
    CreateBSprite(&TreeSpr[cnt],2,16*cnt,72,16,20);               // Trees
  for (cnt2=0; cnt2<2; cnt2++)
    for (cnt=0; cnt<6; cnt++)
      CreateBSprite(&CatSpr[cnt2][cnt],2,16*cnt,40+16*cnt2,16,16); // Catapults
  CreateBSprite(&CarSpr,2,0,20,16,10);                            // Car
  for (cnt=0; cnt<2; cnt++)                                       // Monster
    {
    CreateASprite(&MonSpr[cnt*3],2,48,92+15*cnt,12,6);
    CreateASprite(&MonSpr[cnt*3+1],2,48,98+15*cnt,12,7);
    CreateASprite(&MonSpr[cnt*3+2],2,48,105+15*cnt,8,2);
    }
  for (cnt=0; cnt<9; cnt++)                                       // Wipfs
    CreateASprite(&WipfSpr[cnt],2,64,130+7*cnt,8,7);
  CreateASprite(&MonSpr[6],2,48,122,12,8);
  }

void BatSeqSpriteDeGen(void)
  {
  int cnt,cnt2;
  for (cnt=0; cnt<6; cnt++)
    DestroyBSprite(&TreeSpr[cnt]);
  for (cnt2=0; cnt2<2; cnt2++)
    for (cnt=0; cnt<6; cnt++)
      DestroyBSprite(&CatSpr[cnt2][cnt]);
  for (cnt=0; cnt<96; cnt++)
    DestroyASprite(&ManSpr[cnt]);
  for (cnt=0; cnt<4; cnt++)
    {
    DestroyASprite(&FireSpr[cnt]);
    DestroyBSprite(&EggSpr[cnt]);
    }
  for (cnt=0; cnt<16; cnt++)
    DestroyASprite(&RckSpr[cnt]);
  for (cnt=0; cnt<7; cnt++)
    DestroyASprite(&MonSpr[cnt]);
  for (cnt=0; cnt<9; cnt++)
    DestroyASprite(&WipfSpr[cnt]);
  DestroyBSprite(&CarSpr);
  }

//---------------------- Background Graphics ---------------------------------

void DrawSkyBack(BYTE tpge)
  {
  int x,y;
  DLLPage(tpge);
  for (y=20; y<180; y++)
    for (x=0; x<320; x++)
      DrawSkyPix(x,y);
  }

void DrawGroundBack(BYTE tpge, int *sh1, int *sh2)
  {
  int cnt,cnt2,tend,swp;
  float chgt,nhgt;
  BYTE side;
  DLLPage(tpge);
  side=random(2);
  chgt=random(100)+30;
  tend=random(30);
  DLLineF(300*side,(int)(chgt+20.0f),300*side+19,(int)(chgt+20.0f),128);
  *sh1=(int)chgt;
  for (cnt=0; cnt<279; cnt++)
    {
    tend+=random(10)-4;
    if (chgt<40.0f) tend+=3;
    if (chgt>120.0f) tend-=3;
    if (tend<0) tend=0;
    if (tend>29) tend=29;
    nhgt=chgt+tend/10.0f-1.9;
    if (nhgt<30.0f) nhgt=30.0f;
    if (nhgt>129.0f) nhgt=129.0f;
    DLLineF(side ? 299-cnt : 20+cnt,(int)(chgt+20.0f),side ? 298-cnt : 21+cnt,(int)(nhgt+20.0f),128);
    chgt=nhgt;
    }
  DLLineF(300-300*side,(int)(chgt+20.0f),319-300*side,(int)(chgt+20.0f),128);
  *sh2=(int)chgt;
  for (cnt=0; cnt<320; cnt++)
    for (cnt2=179; (DLGPixA(cnt,cnt2)!=128) && (cnt2>0); cnt2--)
      DrawGroundPix(cnt,cnt2);
  if (side) { swp=*sh2; *sh2=*sh1; *sh1=swp; }
  }

void TitleBars(BYTE tpge)
  {
  int rph,rtp;
  DLLPage(tpge);
  if (PlrIn(BSA.pn1))
    {
    DLSOutSF(BSA.pn1,1,1,4*BSA.col1+227,0,0);
    DLSOutSF("Captain",1,8,15,0,0);
    DLBoxF(1,14,100,18,0);
    if (BSA.cstr1>0) DLBoxF(2,15,Min(BSA.cstr1,99),17,CRD);
    DLBoxF(1,181,11,187,0);
    DLSOutSF("Clonks",14,182,15,0,0);
    sprintf(OSTR,"%02d",BSA.clonks1); SOut(OSTR,3,182,15,-1,0);
    RWCopy(tpge,36,9,tpge,31,9,4,4,0);
    if (DBSP.caploadind && (Men1[0].rck>=0))
      {
      rtp=Men1[0].rck; rph=0;
      if (Men1[0].rck>2) { rph=Men1[0].rck-3; rtp=3; }
      ASprite(&RckSpr[rph+4*rtp],tpge,31,9);
      }
    }
  if (PlrIn(BSA.pn2))
    {
    DLSOutSF(BSA.pn2,318,1,4*BSA.col2+227,0,2);
    DLSOutSF("Captain",318,8,15,0,2);
    DLBoxF(219,14,318,18,0);
    if (BSA.cstr2>0) DLBoxF(220,15,Min(BSA.cstr2,99)+218,17,CRD);
    DLBoxF(308,181,318,187,0);
    DLSOutSF("Clonks",304,182,15,0,2);
    sprintf(OSTR,"%02d",BSA.clonks2); SOut(OSTR,310,182,15,-1,0);
    RWCopy(tpge,275,9,tpge,285,9,4,4,0);
    if (DBSP.caploadind && (Men2[0].rck>=0))
      {
      rtp=Men2[0].rck; rph=0;
      if (Men2[0].rck>2) { rph=Men2[0].rck-3; rtp=3; }
      ASprite(&RckSpr[rph+4*rtp],tpge,285,9);
      }
    }
  DLFrameF(139,181,180,187,0); DLFrameF(140,181,180,187,0);
  sprintf(OSTR,"Round %d: %s",BSA.round,ModeName[BSA.mode]);
  DLSOutSF(OSTR,160,191,15,0,1);
  }

BYTE CreateBack(BYTE tpge)
  {
  BYTE palbuf[768];
  if (LoadAGC("CLONKBSB.AGC",tpge,0,0,NULL,NULL,palbuf,"CLONK-APE-SCRAM")) return 0;
  BMove(3,0,20,3,0,180,320,20,NULL); // Port: was B4Move(3,0,20,3,0,180,80,20)
  DrawSkyBack(tpge);
  TitleBars(tpge);
  DrawGroundBack(tpge,&BSA.sh1,&BSA.sh2);
  if (PlrIn(BSA.pn1) && BSA.castle1) TBMove(2,20*BSA.castle1-20,0,tpge,0,BSA.sh1,20,20);
  if (PlrIn(BSA.pn2) && BSA.castle2) TBMove(2,20*BSA.castle2-20,0,tpge,300,BSA.sh2,20,20);
  return 1;
  }

void TimeSpeed(unsigned rsec, BYTE spd)
  {
  sprintf(OSTR,"%02lu:%02lu (%02d)",(unsigned long) BoundBy(rsec/60,0,59),(unsigned long) BoundBy(rsec%60,0,59),spd);
  DLLPage(3);
  SOut(OSTR,161,182,15,0,1);
  LowFPS=(FPS<15);
  }

//------------------------- PXS (pixel system) --------------------------------

// Port: the extra chunks were DOS memory blocks (DOSAllocmem/DOSFreemem).
static BYTE PXSAllocChunk(int cnum)
  {
  PXSChunk[cnum]=(PXSTYPE*) malloc(PXSChunkSize*sizeof(PXSTYPE));
  return PXSChunk[cnum]!=NULL;
  }

static void PXSFreeChunk(int cnum)
  {
  free(PXSChunk[cnum]); PXSChunk[cnum]=NULL;
  }

void InitPXS(void)
  {
  int cnt;
  for (cnt=1; cnt<PXSMaxChunk; cnt++) PXSChunk[cnt]=NULL;
  PXSChunk[0]=PXSCChunk1;
  for (cnt=0; cnt<PXSChunkSize; cnt++) PXSChunk[0][cnt].type=PXSINACTIVE;
  }

void DeInitPXS(void)
  {
  int cnt;
  for (cnt=1; cnt<PXSMaxChunk; cnt++)
    if (PXSChunk[cnt]) PXSFreeChunk(cnt);
  }

void ChunkMsg(void)
  {
  int cnt;
  for (cnt=0; cnt<PXSMaxChunk; cnt++) OSTR[cnt]=PXSChunk[cnt] ? 'A' : '_';
  OSTR[PXSMaxChunk]=0;
  SOut(OSTR,190,194,15,0,0);
  }

void PXSOut(BYTE type, int x, int y, int p)
  {
  int cnt,cnt2;
  PXSTYPE *pxp;
  if ((type==PXSSMOKE) && !DBSP.smoke) return;
  for (cnt=0; cnt<PXSMaxChunk; cnt++)
    {
    if (!PXSChunk[cnt])
      {
      if (!PXSAllocChunk(cnt)) { LowMem=1; return; }
      for (cnt2=0,pxp=PXSChunk[cnt]; cnt2<PXSChunkSize; cnt2++,pxp++) pxp->type=PXSINACTIVE;
      }
    for (cnt2=0,pxp=PXSChunk[cnt]; cnt2<PXSChunkSize; cnt2++,pxp++)
      if (!pxp->type)
        {
        pxp->type=type; pxp->x=x; pxp->y=y; pxp->p=p;
        return;
        }
    }
  }

void MoveWater(PXSTYPE *pxp)
  {
  int nx,ny,dist;
  BYTE lfree,rfree,moved,bpix;
  nx=pxp->x; if (Tick2) nx+=Wind/23;
  ny=pxp->y+1;
  if ((nx<0) || (nx>319) || (ny<0) || (ny>159)) { pxp->type=PXSINACTIVE; return; }
  if (PXSPixFree(nx,ny)) { pxp->x=nx; pxp->y=ny; return; }
  moved=0; rfree=lfree=1; dist=1;
  while ((lfree+rfree) && !moved)
    {
    if (pxp->x<dist) lfree=0;
    if (pxp->x+dist>319) rfree=0;
    if (lfree)
      {
      if (!PXSPixFree(pxp->x-dist,pxp->y)) lfree=0;
      if (PXSPixFree(pxp->x-dist,ny))
        { pxp->x-=dist; pxp->y=ny; moved=1; }
      }
    if (rfree && !moved)
      {
      if (!PXSPixFree(pxp->x+dist,pxp->y)) rfree=0;
      if (PXSPixFree(pxp->x+dist,ny))
        { pxp->x+=dist; pxp->y=ny; moved=1; }
      }
    dist++;
    }
  if (!moved)
    if ((pxp->x-dist<0) || (pxp->x+dist>319)) { pxp->type=PXSINACTIVE; return; }
  if (moved) return;
  if (Inside(DLGPixA(nx,ny+20),0x7e,0x7f)) { pxp->type=PXSSNOW; return; }
  bpix=DLGPixA(pxp->x,pxp->y+20);
  if (Inside(bpix,0x90,0x94)) { DLSPixA(pxp->x,pxp->y+20,0x86); pxp->type=PXSINACTIVE; }
  else if (Inside(bpix,0xc0,0xdf)) { DLSPixA(pxp->x,pxp->y+20,0x85); pxp->type=PXSINACTIVE; }
  else if (!Inside(bpix,0x85,0x86)) pxp->type=PXSINACTIVE;
  else pxp->y--;
  }

void MoveSnow(PXSTYPE *pxp)
  {
  int nx,ny;
  BYTE bpix;
  nx=pxp->x; if (Tick2) nx+=Wind/20;
  ny=pxp->y+1;
  if (nx>=319)
    { if (PXSPixFree(1,pxp->y)) pxp->x=1; else pxp->type=PXSINACTIVE; return; }
  if (nx<1)
    { if (PXSPixFree(318,pxp->y)) pxp->x=318; else pxp->type=PXSINACTIVE; return; }
  if ((ny<0) || (ny>159)) { pxp->type=PXSINACTIVE; return; }
  if (PXSPixFree(nx,ny)) { pxp->x=nx; pxp->y=ny; return; }
  if (PXSPixFree(nx-1,ny)) { pxp->x=nx-1; pxp->y=ny; return; }
  if (PXSPixFree(nx+1,ny)) { pxp->x=nx+1; pxp->y=ny; return; }
  if (Inside(DLGPixA(nx,ny+20),0x85,0x86)) { pxp->type=PXSWATER; return; }
  bpix=DLGPixA(pxp->x,pxp->y+20);
  if (Inside(bpix,0x90,0x94)) { DLSPixA(pxp->x,pxp->y+20,0x7e); pxp->type=PXSINACTIVE; }
  else if (Inside(bpix,0xc0,0xdf)) { DLSPixA(pxp->x,pxp->y+20,0x7f); pxp->type=PXSINACTIVE; }
  else pxp->type=PXSINACTIVE;
  }

void MoveSmoke(PXSTYPE *pxp)
  {
  int nx,ny,lx,rx;
  ny=pxp->y-1;
  nx=pxp->x+(Tick2 ? Wind/18 : Tick3-1);
  if ((nx<1) || (nx>318) || (ny<1) || (ny>158)) { pxp->type=PXSINACTIVE; return; }
  if (PXSPixFree(nx,ny)) { pxp->x=nx; pxp->y=ny; return; }
  lx=rx=pxp->x;
  while ((lx>1) || (rx<318))
    {
    if (lx>1)
      {
      lx--;
      if (!PXSPixFree(lx,pxp->y)) lx=0;
      else if (PXSPixFree(lx,ny)) { nx=lx; lx=0; }
      }
    if (rx<318)
      {
      rx++;
      if (!PXSPixFree(rx,pxp->y)) rx=319;
      else if (PXSPixFree(rx,ny)) { nx=rx; rx=319; }
      }
    }
  if (PXSPixFree(nx,ny)) { pxp->x=nx; pxp->y=ny; }
  }

void CheckMenSting(MANTYPE *men, int x, int y)
  {
  MANTYPE *mptr;
  for (mptr=men; mptr<men+MaxMan; mptr++)
    if (!Rnd3() && (mptr->act!=6) && Inside(mptr->act,0,10))
      if (Inside(x-mptr->x,1,7) && Inside(y-mptr->y,1,8))
        {
        mptr->strn-=10;
        mptr->fwin=0; mptr->fdur=15; mptr->act=6;
        if (!Rnd3()) STP=14; else STP=random(3)+7;
        return;
        }
  }

void MoveZap(PXSTYPE *pxp)
  {
  int nx,ny;
  pxp->p--; if (pxp->p<1) pxp->type=PXSINACTIVE;
  nx=BoundBy(random(3)+pxp->x-1,0,319);
  ny=BoundBy(random(3)+pxp->y-1,0,159);
  if (!Tick3)
    {
    if (!Rnd3()) CheckMenSting(Men1,pxp->x,pxp->y);
    if (!Rnd3()) CheckMenSting(Men2,pxp->x,pxp->y);
    }
  if (PXSPixFree(nx,ny)) { pxp->x=nx; pxp->y=ny; }
  else if (!PXSPixFree(pxp->x,pxp->y)) pxp->type=PXSINACTIVE;
  }

void ExecPXS(void)
  {
  int cnt,cnt2,cnt3;
  PXSTYPE *pxp;
  BYTE empty,zapon=0;
  DLLPage(3);
  for (cnt=0; cnt<PXSMaxChunk; cnt++)
    if (PXSChunk[cnt])
      {
      empty=1;
      for (cnt2=0,pxp=PXSChunk[cnt]; cnt2<PXSChunkSize; cnt2++,pxp++)
        if (pxp->type)
          {
          switch (pxp->type)
            {
            case PXSWATER: MoveWater(pxp); break;
            case PXSSMOKE:
              MoveSmoke(pxp);
              if (pxp->p>0) pxp->p--; else pxp->type=PXSINACTIVE;
              break;
            case PXSMASSWATER:
              for (cnt3=0; (cnt3<50) && pxp->type; cnt3++) MoveWater(pxp);
              break;
            case PXSSNOW: if (Rnd3()) MoveSnow(pxp); break;
            case PXSZAP: MoveZap(pxp); zapon=1; break;
            }
          empty=0;
          }
      if (empty && (cnt>0)) PXSFreeChunk(cnt);
      }
  if (zapon && !Tick3)
    if (!random(100)) STP=14;
  }

void DrawPXS(void)
  {
  int cnt,cnt2,cnt3,ry,rx;
  PXSTYPE *pxp;
  BYTE col,rc;
  for (cnt=0; cnt<PXSMaxChunk; cnt++)
    if (PXSChunk[cnt])
      for (cnt2=0,pxp=PXSChunk[cnt]; cnt2<PXSChunkSize; cnt2++,pxp++)
        if (pxp->type)
          switch (pxp->type)
            {
            case PXSWATER: case PXSMASSWATER:
              DLSPixA(pxp->x,pxp->y+20,0x85);
              break;
            case PXSSMOKE:
              col=pxp->p/10+0x88;
              for (cnt3=0; cnt3<4; cnt3++)
                { // Port: the original evaluated the arguments from right to left
                rc=col+random(2); ry=pxp->y+Rnd3()+19; rx=pxp->x+Rnd3();
                DLSPixA(rx,ry,rc);
                }
              break;
            case PXSSNOW: DLSPixA(pxp->x,pxp->y+20,0x7f); break;
            case PXSZAP: DLSPixA(pxp->x,pxp->y+20,0x6d); break;
            }
  }

//--------------------------- Game Graphics ----------------------------------

void DrawWipf(int wnum)
  {
  MANTYPE *wptr=&Wipf[wnum];
  int spr=0;
  if (wptr->onf)
    ASprite(&FireSpr[random(4)],CPGE,wptr->x+Tick2,wptr->y+18);
  switch (wptr->act)
    {
    case 0: case 7:
      spr=wptr->phase/4+2; if (wptr->tx==wptr->x) spr-=2;
      break;
    case 1: case 8:
      spr=wptr->phase/4+4; if (wptr->tx==wptr->x) spr-=4;
      break;
    case 6: spr=(wptr->fwin==-1)+6; break;
    case 11: spr=8; break;
    }
  ASprite(&WipfSpr[spr],CPGE,wptr->x,wptr->y+22);
  }

void DrawLightning(void)
  {
  int cnt;
  DLLPage(CPGE);
  for (cnt=1; cnt<=Lgtn.act; cnt++)
    if (Lgtn.ly[cnt-1]<Lgtn.ly[cnt])
      DLLineF(Lgtn.lx[cnt-1],Lgtn.ly[cnt-1]+20,Lgtn.lx[cnt],Lgtn.ly[cnt]+20,135);
  }

void DrawExplosion(void)
  {
  int cnt;
  if (Expln.act>-1)
    for (cnt=0; cnt<10; cnt++)
      ASprite(&FireSpr[(Expln.act/2+cnt)%4],CPGE,
              (int) (Expln.x-sin(cnt)*BoundBy(Expln.act-cnt+2,0,15)),
              (int) (Expln.y-cos(cnt)*BoundBy(Expln.act-cnt+2,0,15)+20.0f));
  }

void DrawScr(void)
  {
  int cnt;
  MANTYPE *mptr1,*mptr2;
  DLCPage(3,CPGE);
  DLLPage(CPGE);
  DrawPXS();
  if (BSA.castle1>1) TBMove(2,84-8*(FPhase/2),10*BSA.col1,CPGE,12,BSA.sh1,8,10);
  if (BSA.castle2>1) TBMove(2,84-8*((FPhase/2+2)%4),10*BSA.col2,CPGE,312,BSA.sh2,8,10);
  for (cnt=0; cnt<MaxTree; cnt++)
    if (Trees[cnt].act>-1) DrawTree(&Trees[cnt]);
  DrawExplosion();
  DrawComet();
  for (cnt=0,mptr1=Men1,mptr2=Men2; cnt<MaxMan; cnt++,mptr1++,mptr2++)
    {
    if (Inside(mptr1->act,0,11)) DrawMan(mptr1,0);
    if (Inside(mptr2->act,0,11)) DrawMan(mptr2,1);
    }
  for (cnt=0; cnt<MaxRck; cnt++)
    if (Rocks[cnt].act>-1) DrawRock(&Rocks[cnt]);
  for (cnt=0; cnt<MaxMons; cnt++)
    if (Mons[cnt].act>-1) DrawMonster(cnt);
  for (cnt=0; cnt<MaxWipf; cnt++)
    if (Wipf[cnt].act>-1) DrawWipf(cnt);
  if (CatS1>-1) DrawCat(0,CatS1,0,BSA.sh1+5);
  if (CatS2>-1) DrawCat(1,CatS2,304,BSA.sh2+5);
  if (CarS1>-1) DrawCar(0,CarS1,BSA.sh1);
  if (CarS2>-1) DrawCar(1,CarS2,BSA.sh2);
  DrawLightning();
  DLCPageY(3,0,CPGE,0,20);
  FPS++;
  }

void DrawSkyPix(int x, int y)
  {
  int rnd=random(5);
  DLSPixA(x,y,(y-20)/5+(rnd<(y-20)%5)+0xc0);
  }

void DrawGroundPix(int x, int y)
  {
  DLSPixA(x,y,random(4)+0x81);
  }

void DrawLoamPix(int x, int y)
  {
  DLSPixA(x,y,random(2)+0x83);
  }

BYTE PXSPixFree(int x, int y)
  {
  return !Inside(DLGPixA(x,y+20),0x7e,0x86);
  }

void DrawTree(TREETYPE *tptr)
  {
  BSprite(&TreeSpr[tptr->type],CPGE,tptr->x,tptr->y+20);
  }

void DrawComet(void)
  {
  if (Comet.act>-1)
    {
    ASprite(&FireSpr[random(4)],CPGE,Comet.x-2,Comet.y+14);
    ASprite(&RckSpr[8],CPGE,Comet.x,Comet.y+20);
    }
  }

void DrawMan(MANTYPE *mptr, BYTE plyr)
  {
  if (mptr->onf) ASprite(&FireSpr[random(4)],CPGE,mptr->x+Tick2,mptr->y+18);
  ASprite(&ManSpr[mptr->act*8+plyr*4+(mptr->phase>>1)],CPGE,mptr->x,mptr->y+20);
  }

void DrawRock(ROCKTYPE *rptr)
  {
  int rtp=rptr->type,rph=rptr->phase;
  if (rtp>2) { rph=rtp-3; rtp=3; }
  ASprite(&RckSpr[rph+4*rtp],CPGE,rptr->x,rptr->y+20);
  }

void DrawMonster(int mnum)
  {
  MANTYPE *mptr=&Mons[mnum];
  int dact,foot;
  if (Inside(mptr->act,0,10))
    {
    if (mptr->rck<0)
      BSprite(&EggSpr[(mptr->rck+8)>>1],CPGE,mptr->x+2,mptr->y+20);
    else
      {
      dact=mptr->act; if (dact>6) dact++;
      if (dact==6) if (mptr->tx<mptr->x) dact=7;
      dact=(dact+1)%2;
      foot=mptr->phase>>2; if (foot==3) foot=1; foot--;
      if (dact) foot*=-1;
      ASprite(&MonSpr[1+3*dact],CPGE,mptr->x+8-8*dact-6,mptr->y+22);
      ASprite(&MonSpr[3*dact],CPGE,mptr->x+8*dact-6,mptr->y+mptr->phase/4+17);
      if (mptr->act==6) ASprite(&MonSpr[2+3*dact],CPGE,mptr->x,mptr->y+24);
      else ASprite(&MonSpr[2+3*dact],CPGE,mptr->x+foot,mptr->y+10-mptr->phase/4+17);
      }
    }
  if (mptr->act==11)
    ASprite(&MonSpr[6],CPGE,mptr->x,mptr->y+24);
  }

void DrawCat(BYTE plyr, int cstat, int dx, int dy)
  {
  BYTE phase=0;
  if (Inside(cstat,0,59)) phase=5-cstat/10;
  else if (Inside(cstat,60,65)) phase=cstat-60;
  BSprite(&CatSpr[plyr][phase],CPGE,dx,dy);
  }

void DrawCar(BYTE plyr, int cstat, int cht)
  {
  if (Inside(cstat,0,14))
    RWCopy(2,2,20,CPGE,(cstat-13)*(plyr ? -1 : 1)+308*plyr,cht+11,12,10,1);
  if (cstat==15)
    BSprite(&CarSpr,CPGE,304*plyr,cht+11);
  if (Inside(cstat,16,33))
    RWCopy(2,2,20,CPGE,(cstat-18)*(plyr ? 1 : -1)+308*plyr,cht+11,12,10,1);
  }

//--------------------------- Ground and water --------------------------------

void ReleaseWater(int x, int y)
  {
  if ((x<0) || (x>319) || (y<0)) return;
  switch (DLGPixA(x,y+20))
    {
    case 0x85: // Water in the sky
      DrawSkyPix(x,y+20);
      PXSOut(PXSMASSWATER,x,y,0);
      ReleaseWater(x,y-1); ReleaseWater(x-1,y); ReleaseWater(x+1,y);
      break;
    case 0x86: // Water in a tunnel
      DLSPixA(x,y+20,random(5)+0x90);
      PXSOut(PXSMASSWATER,x,y,0);
      ReleaseWater(x,y-1); ReleaseWater(x-1,y); ReleaseWater(x+1,y);
      break;
    case 0x7f: // Snow in the sky
      DrawSkyPix(x,y+20);
      PXSOut(PXSSNOW,x,y,0);
      ReleaseWater(x,y-1); ReleaseWater(x-1,y-1); ReleaseWater(x+1,y-1);
      break;
    case 0x7e: // Snow in a tunnel
      DLSPixA(x,y+20,random(5)+0x90);
      PXSOut(PXSSNOW,x,y,0);
      ReleaseWater(x,y-1); ReleaseWater(x-1,y-1); ReleaseWater(x+1,y-1);
      break;
    }
  }

BYTE DigFree(int x, int y, int rad)
  {
  int cnt,cx,dx,dy,circ;
  circ=(int) (rad*6.283185307179586);
  for (cnt=0; cnt<circ/2; cnt++)
    {
    dx=(int) (sin(cnt*2*3.141592653589793/circ)*rad);
    dy=(int) (cos(cnt*2*3.141592653589793/circ)*rad);
    for (cx=x-dx; cx<=x+dx; cx++)
      if (Inside(cx,0,319) && Inside(y+dy,0,157))
        {
        if (Inside(DLGPixA(cx,y+dy+20),0x80,0x84))
          DLSPixA(cx,y+dy+20,random(5)+0x90);
        ReleaseWater(cx,y+dy-1);
        ReleaseWater(cx-1,y+dy);
        ReleaseWater(cx+1,y+dy);
        }
    }
  return 1;
  }

void MeltFree(int x, int y, int rad)
  {
  int cy,cx,wdt,tx,ty;
  for (cy=-rad; cy<rad; cy++)
    {
    wdt=(int) sqrt((double) (short) (rad*rad-cy*cy));
    ty=y+cy;
    for (cx=-wdt; cx<wdt; cx++)
      {
      tx=x+cx;
      if (Inside(tx,0,319) && Inside(ty,0,157))
        if (Inside(DLGPixA(tx,ty+20),0x7e,0x7f))
          ReleaseWater(tx,ty);
      }
    }
  }

//------------------------------- Men -----------------------------------------

// plr: 1 left player, 2 right player (castles regenerate their own men,
// or everybody's in modes > 1). wipf: 1 for wipfs, which use the same code.
void MoveMan(MANTYPE *mptr, BYTE plr, BYTE wipf)
  {
  int fdis,dir;
  DLLPage(3);
  if (Tick2 && Inside(DLGPixA(mptr->x+4,mptr->y+25),0x85,0x86)) mptr->onf=0;
  if (mptr->onf)
    {
    if (!Tick3) mptr->strn--;
    PXSOut(PXSSMOKE,mptr->x+Tick3+2,mptr->y+3,random(20)+10);
    }
  if (mptr->strn<=0) { mptr->strn=0; if (mptr->act!=6) mptr->act=11; }
  switch (mptr->act)
    {
    case 0: case 1: // Walk
      if (BSA.castle1 && ((plr==1) || (BSA.mode>1)) && (mptr->x<20) && Inside(mptr->y+20,BSA.sh1,BSA.sh1+16))
        if ((mptr->strn<100) && !FPhase) mptr->strn++;
      if (BSA.castle2 && ((plr==2) || (BSA.mode>1)) && (mptr->x>299) && Inside(mptr->y+20,BSA.sh2,BSA.sh2+16))
        if ((mptr->strn<100) && !FPhase) mptr->strn++;
      for (fdis=0; !Inside(DLGPixA(mptr->x+3,mptr->y+fdis+29),0x7e,0x84); fdis++);
      if (fdis>3) { mptr->act=6; mptr->fdur=30; mptr->fwin=0; break; }
      mptr->y+=fdis;
      if ((mptr->tx>mptr->x) && !Inside(DLGPixA(mptr->x+6,mptr->y+22),0x7e,0x84) && !Inside(DLGPixA(mptr->x+6,mptr->y+21),0x7e,0x86))
        { mptr->x++; mptr->phase++; if (mptr->phase>7) mptr->phase=0; mptr->act=0; }
      if ((mptr->tx<mptr->x) && !Inside(DLGPixA(mptr->x+1,mptr->y+22),0x7e,0x84) && !Inside(DLGPixA(mptr->x+1,mptr->y+21),0x7e,0x86))
        { mptr->x--; mptr->phase++; if (mptr->phase>7) mptr->phase=0; mptr->act=1; }
      while (Inside(DLGPixA(mptr->x+4,mptr->y+28),0x7e,0x84)) mptr->y--;
      if (Inside(DLGPixA(mptr->x+3,mptr->y+23),0x85,0x86))
        { mptr->act+=7; mptr->phase=0; mptr->fdur=200; }
      break;
    case 2: case 3: // Fight
      mptr->phase++; if (mptr->phase>7) mptr->phase=0;
      mptr->fdur--;
      if (mptr->fdur>0) break;
      if (mptr->fwin)
        { mptr->act+=2; mptr->phase=0; mptr->strn-=5; break; }
      mptr->strn-=10;
      if (mptr->act==2) mptr->fwin=-1;
      if (mptr->act==3) mptr->fwin=+1;
      mptr->act=6; mptr->phase=0; mptr->fdur=0;
      if (Inside(DLGPixA(mptr->x+4,mptr->y+18),0x7e,0x84)) { mptr->fdur=15; mptr->fwin=0; }
      STP=random(3)+7;
      break;
    case 4: case 5: // Won a fight
      mptr->phase++;
      if (mptr->phase>7) { mptr->act-=4; mptr->phase=0; }
      break;
    case 6: // Fly
      mptr->phase++; if (mptr->phase>7) mptr->phase=0;
      mptr->fdur++;
      fdis=BoundBy(mptr->x+mptr->fwin,2,311);
      while (mptr->x!=fdis)
        {
        mptr->x+=1-2*(mptr->x>fdis);
        if (Inside(DLGPixA(mptr->x+1,mptr->y+24),0x7e,0x84)) { mptr->x+=3; fdis=mptr->x; mptr->fwin=0; mptr->fdur=20; }
        if (Inside(DLGPixA(mptr->x+6,mptr->y+24),0x7e,0x84)) { mptr->x-=3; fdis=mptr->x; mptr->fwin=0; mptr->fdur=20; }
        }
      fdis=BoundBy(mptr->y+(mptr->fdur-15)/10,-15,154);
      while (mptr->y!=fdis)
        {
        mptr->y+=1-2*(mptr->y>fdis);
        if (Inside(DLGPixA(mptr->x+3,mptr->y+19),0x7e,0x84)) { fdis=mptr->y; mptr->fdur=25; }
        if (Inside(DLGPixA(mptr->x+3,mptr->y+24),0x85,0x86))
          {
          fdis=mptr->y; mptr->act=7; mptr->fdur=200;
          if (mptr->tx<mptr->x) mptr->act=8;
          if (!Tick2) STP=3;
          }
        if (mptr->fdur>10)
          if (Inside(DLGPixA(mptr->x+1,mptr->y+29),0x7e,0x84) || Inside(DLGPixA(mptr->x+6,mptr->y+29),0x7e,0x84))
            { fdis=mptr->y; mptr->act=0; if (mptr->tx<mptr->x) mptr->act=1; }
        }
      mptr->y=Min(mptr->y,148);
      break;
    case 7: case 8: // Swim
      mptr->phase++; if (mptr->phase>7) mptr->phase=0;
      if (!Inside(DLGPixA(mptr->x+4,mptr->y+24),0x85,0x86)) mptr->y++;
      if ((mptr->tx>mptr->x) && !Inside(DLGPixA(mptr->x+6,mptr->y+23),0x7e,0x84))
        { mptr->x++; mptr->act=7; }
      if ((mptr->tx<mptr->x) && !Inside(DLGPixA(mptr->x+1,mptr->y+23),0x7e,0x84))
        { mptr->x--; mptr->act=8; }
      if (Inside(DLGPixA(mptr->x+4,mptr->y+23),0x85,0x86)) mptr->y--;
      if (Inside(DLGPixA(mptr->x+4,mptr->y+22),0x7e,0x84)) mptr->strn--;
      if (Inside(DLGPixA(mptr->x+4,mptr->y+28),0x7e,0x84)) { mptr->act-=7; mptr->phase=0; }
      if (mptr->fdur>0) mptr->fdur--; else mptr->strn--;
      break;
    case 9: case 10: // Dig (fdur -1) or build a bridge (fdur counts the length)
      mptr->phase++; if (mptr->phase>7) mptr->phase=0;
      if (mptr->phase==7)
        {
        if (mptr->fdur==-1)
          {
          DigFree(mptr->x+5-3*(mptr->act==10),mptr->y+3+2*mptr->fwin,5);
          mptr->x+=1-2*(mptr->act==10);
          if ((mptr->fwin!=-1) || !(mptr->x%2)) mptr->y+=mptr->fwin;
          }
        else
          {
          dir=1; if (mptr->act==10) dir=-1;
          DrawLoamPix(mptr->x+dir*mptr->fdur+4,mptr->y+9-mptr->fdur+20);
          DrawLoamPix(mptr->x+dir*mptr->fdur+3,mptr->y+9-mptr->fdur+20);
          DrawLoamPix(mptr->x+dir*mptr->fdur+5,mptr->y+9-mptr->fdur+20);
          mptr->fdur++;
          if (mptr->fdur==DBSP.bridgelen)
            { mptr->act-=9; mptr->phase=0; mptr->tx=mptr->x; break; }
          }
        }
      if (!Inside(mptr->x,1,310)
       || (!Inside(DLGPixA(mptr->x+4-(2*mptr->act-18),mptr->y+30),0x7e,0x84)
        && !Inside(DLGPixA(mptr->x+3,mptr->y+30),0x7e,0x84)))
        { mptr->act-=9; mptr->phase=0; mptr->tx=mptr->x; break; }
      if ((mptr->y>148) && (mptr->fwin>0)) mptr->fwin=0;
      if (Inside(DLGPixA(mptr->x+3,mptr->y+23),0x85,0x86))
        { mptr->act-=2; mptr->phase=0; mptr->fdur=200; }
      break;
    case 11: // Dead
      mptr->phase=0;
      mptr->onf=0;
      if (!wipf)
        {
        if (mptr->rck==1) { mptr->rck=0; BSA.gold--; }
        if (mptr->fdur!=4444) { STP=10; mptr->fdur=4444; }
        }
      if (!Inside(DLGPixA(mptr->x+3,mptr->y+29),0x7e,0x84) && (mptr->y<150)) mptr->y++;
      break;
    case 12: // Wait for the catapult
      mptr->phase--;
      if (mptr->phase<=0) { mptr->act=6; STP=4; }
      break;
    }
  }

BYTE MoveMen(void)
  {
  int cnt,alive;
  BYTE redraw=0,chg;
  alive=0;
  for (cnt=0; cnt<MaxMan; cnt++)
    if (Men1[cnt].act>-1)
      {
      MoveMan(&Men1[cnt],1,0);
      if ((Men1[cnt].act!=11) && (cnt!=0)) alive++;
      }
  if (!Tick3)
    {
    chg=(alive!=BSA.clonks1); if (chg) BSA.clonks1=alive;
    redraw=(Men1[0].strn!=BSA.cstr1); if (redraw) BSA.cstr1=Men1[0].strn;
    redraw=redraw || chg;
    if (DBSP.caploadind && (Men1[0].rck!=caphas1)) { caphas1=Men1[0].rck; redraw=1; }
    }
  alive=0;
  for (cnt=0; cnt<MaxMan; cnt++)
    if (Men2[cnt].act>-1)
      {
      MoveMan(&Men2[cnt],2,0);
      if ((Men2[cnt].act!=11) && (cnt!=0)) alive++;
      }
  if (!Tick3)
    {
    if (alive!=BSA.clonks2) { BSA.clonks2=alive; redraw=1; }
    if (Men2[0].strn!=BSA.cstr2) { BSA.cstr2=Men2[0].strn; redraw=1; }
    if (DBSP.caploadind && (Men2[0].rck!=caphas2)) { caphas2=Men2[0].rck; redraw=1; }
    }
  return redraw;
  }

void CheckMenHit(int hx, int hy, MANTYPE *men, int range)
  {
  MANTYPE *mptr;
  for (mptr=men; mptr<men+MaxMan; mptr++)
    if (Inside(mptr->act,0,10) && Inside(mptr->x,hx-range,hx+range) && Inside(mptr->y,hy-range,hy+range))
      {
      mptr->strn-=15;
      if (mptr->act%2==0) mptr->fwin=-1;
      if (mptr->act%2!=0) mptr->fwin=1;
      mptr->act=6; mptr->phase=0; mptr->fdur=0;
      STP=random(3)+7;
      }
  }

void CheckTreeHit(int hx, int hy)
  {
  int cnt;
  for (cnt=0; cnt<MaxTree; cnt++)
    if ((Trees[cnt].act>=0) && Inside(Trees[cnt].type,0,1))
      if (Inside(Trees[cnt].x+8,hx-10,hx+10) && Inside(Trees[cnt].y+10,hy-10,hy+10))
        { Trees[cnt].type=3; Trees[cnt].bdur=300-random(50); }
  }

void Explode(int x, int y)
  {
  int cnt,rp,ry,rx;
  DigFree(x,y,DBSP.exprad);
  for (cnt=0; cnt<20; cnt++)
    { // Port: the original evaluated the arguments from right to left
    rp=random(30); ry=random(20)+y-10; rx=random(20)+x-10;
    PXSOut(PXSSMOKE,rx,ry,rp);
    }
  CheckMenHit(x,y,Men1,12);
  CheckMenHit(x,y,Men2,12);
  CheckTreeHit(x,y);
  Expln.act=7; Expln.x=x; Expln.y=y;
  STP=1;
  }

// type 0 zap nest, 1 zup nest
void ZapNest(int x, int y, BYTE type)
  {
  int cnt,zx,zy;
  for (cnt=0; cnt<75-50*type; cnt++)
    {
    zx=BoundBy(random(11)+x-5,0,319);
    zy=BoundBy(random(11)+y-5,0,159);
    if (PXSPixFree(zx,zy)) PXSOut(PXSZAP,zx,zy,random(200)+500);
    }
  STP=14;
  }

//------------------------------ Rocks ----------------------------------------

// Rock types: 0 rock, 1 gold, 2 flint, 3 zap nest, 4 zup nest, 5 loam
void MoveRocks(void)
  {
  ROCKTYPE *rptr;
  int fdis,dir,best;
  for (rptr=Rocks; rptr<Rocks+MaxRck; rptr++)
    if (rptr->act>-1)
      {
      DLLPage(3);
      switch (rptr->act)
        {
        case 0: // Flying
          rptr->phase++; if (rptr->phase==4) rptr->phase=0;
          rptr->fdur+=2;
          fdis=BoundBy(rptr->x+rptr->fwin,4,312);
          while (rptr->x!=fdis)
            {
            rptr->x+=1-2*(rptr->x>fdis);
            if (Inside(DLGPixA(rptr->x-1,rptr->y+21),0x7e,0x84)) { fdis=rptr->x; rptr->fwin=0; rptr->fdur=35; }
            if (Inside(DLGPixA(rptr->x+4,rptr->y+21),0x7e,0x84)) { fdis=rptr->x; rptr->fwin=0; rptr->fdur=35; }
            }
          fdis=BoundBy(rptr->y+(rptr->fdur-20)/10,-15,154);
          while (rptr->y!=fdis)
            {
            rptr->y+=1-2*(rptr->y>fdis);
            if (Inside(DLGPixA(rptr->x+1,rptr->y+19),0x7e,0x84)) { fdis=rptr->y; rptr->fdur=35; }
            if (Inside(DLGPixA(rptr->x,rptr->y+24),0x7e,0x84) || Inside(DLGPixA(rptr->x+3,rptr->y+24),0x7e,0x84))
              switch (rptr->type)
                {
                case 0: case 1: case 5:
                  fdis=rptr->y; rptr->act=1; STP=2;
                  break;
                case 2:
                  Explode(rptr->x,rptr->y); rptr->act=-1;
                  break;
                case 3: case 4:
                  ZapNest(rptr->x+1,rptr->y+1,rptr->type-3); rptr->act=-1;
                  break;
                }
            }
          if (rptr->act==-1) break;
          if ((CarS1==15) && Inside(rptr->y+21,BSA.sh1+12,BSA.sh1+17) && Inside(rptr->x+1,3,14))
            switch (rptr->type)
              {
              case 0: CarL1++; rptr->act=-1; STP=0; break;
              case 1: CarL1+=5; rptr->act=-1; STP=0; BSA.gold--; break;
              case 3: case 4: ZapNest(rptr->x+1,rptr->y+1,rptr->type-3); rptr->act=-1; break;
              }
          if ((CarS2==15) && Inside(rptr->y+21,BSA.sh2+12,BSA.sh2+17) && Inside(rptr->x+1,306,317))
            switch (rptr->type)
              {
              case 0: CarL2++; rptr->act=-1; STP=0; break;
              case 1: CarL2+=5; rptr->act=-1; STP=0; BSA.gold--; break;
              case 3: case 4: ZapNest(rptr->x+1,rptr->y+1,rptr->type-3); rptr->act=-1; break;
              }
          break;
        case 1: // Rolling
          if (!Inside(DLGPixA(rptr->x+2,rptr->y+24),0x7e,0x84)) { rptr->y++; break; }
          best=100;
          for (dir=-1; dir<2; dir++)
            if (Inside(rptr->x+dir+2,4,312) && !Inside(DLGPixA(rptr->x+dir+2,rptr->y+24),0x7e,0x84))
              best=dir;
          if (best==100)
            for (dir=-2; dir<3; dir++)
              if (Inside(rptr->x+dir+2,4,312) && !Inside(DLGPixA(rptr->x+dir+2,rptr->y+24),0x7e,0x84))
                best=dir;
          if (best!=100)
            { rptr->x+=best; rptr->phase++; if (rptr->phase==4) rptr->phase=0; }
          else
            rptr->act=2;
          break;
        case 2: // Lying
          if (!Inside(DLGPixA(rptr->x+1,rptr->y+24),0x7e,0x84))
            {
            rptr->y++;
            if (rptr->type==4) { ZapNest(rptr->x+1,rptr->y+1,1); rptr->act=-1; }
            }
          break;
        }
      }
  }

//------------------------------ Weather --------------------------------------

static BYTE LightFlash=0;

// Port: with CT-VOICE, the original left the palette alone while a sound
// was playing.
static BYTE PalChangeOK(void)
  {
  return 1;
  }

void MoveLight(void)
  {
  int hx,hy,back;
  if (Lgtn.act>=39)
    {
    Lgtn.act=-1;
    if (PalChangeOK()) { SetDAC(0,256,CPal[0]); LightFlash=0; }
    }
  if (Lgtn.act>-1)
    {
    DLLPage(3);
    if (Inside(DLGPixA(Lgtn.lx[Lgtn.act],Lgtn.ly[Lgtn.act]+20),0x7e,0x86))
      {
      if (PalChangeOK()) { SetDAC(0,256,CPal[0]); LightFlash=0; }
      while (Inside(DLGPixA(Lgtn.lx[Lgtn.act],Lgtn.ly[Lgtn.act]+20),0x7e,0x86)) Lgtn.ly[Lgtn.act]--;
      Lgtn.ly[Lgtn.act]++;
      hx=Lgtn.lx[Lgtn.act]; hy=Lgtn.ly[Lgtn.act];
      CheckMenHit(hx,hy,Men1,10);
      CheckMenHit(hx,hy,Men2,10);
      CheckTreeHit(hx,hy);
      while (Inside(DLGPixA(hx,hy+20),0x85,0x86)) // Conducted by water
        {
        hx--;
        if (Inside(DLGPixA(hx,hy+20),0x85,0x86)) hy++;
        CheckMenHit(hx,hy,Men1,2);
        CheckMenHit(hx,hy,Men2,2);
        }
      hx=Lgtn.lx[Lgtn.act]; hy=Lgtn.ly[Lgtn.act];
      while (Inside(DLGPixA(hx,hy+20),0x85,0x86))
        {
        hx++;
        if (Inside(DLGPixA(hx,hy+20),0x85,0x86)) hy++;
        CheckMenHit(hx,hy,Men1,2);
        CheckMenHit(hx,hy,Men2,2);
        }
      Lgtn.act=-1;
      }
    }
  if (Lgtn.act<0)
    {
    if (LightFlash && PalChangeOK()) { SetDAC(0,256,CPal[0]); LightFlash=0; }
    if (!Tick3)
      if (!random(150-10*BSA.lightning))
        { Lgtn.act=0; Lgtn.lx[0]=random(320); Lgtn.ly[0]=0; }
    }
  if (Lgtn.act>-1)
    {
    Lgtn.act++;
    if ((Lgtn.act%10==0) && PalChangeOK()) { SetDAC(0,256,CPal[1]); LightFlash=1; }
    if ((Lgtn.act%15==0) && PalChangeOK())
      { SetDAC(0,256,CPal[0]); LightFlash=0; if (Tick2) STP=6; }
    if (!random(8) && (Lgtn.act>=2))
      {
      back=BoundBy(random(Lgtn.act-2),0,3)+2;
      Lgtn.lx[Lgtn.act]=BoundBy(Lgtn.lx[Lgtn.act-back],0,319);
      Lgtn.ly[Lgtn.act]=BoundBy(Lgtn.ly[Lgtn.act-back],0,159);
      }
    else
      {
      Lgtn.lx[Lgtn.act]=BoundBy(Lgtn.lx[Lgtn.act-1]+random(40)-19,0,319);
      Lgtn.ly[Lgtn.act]=BoundBy(Lgtn.ly[Lgtn.act-1]+random(5)+5,0,159);
      }
    }
  }

void MoveTrees(void)
  {
  TREETYPE *tptr;
  int rp,ry,rx;
  for (tptr=Trees; tptr<Trees+MaxTree; tptr++)
    if ((tptr->act>=0) && Inside(tptr->type,3,5)) // Burning
      {
      DLLPage(3);
      if (Tick2) tptr->type=random(3)+3;
      tptr->bdur--;
      if (tptr->bdur%20==0) MeltFree(tptr->x+8,tptr->y+9,9);
      if (tptr->bdur<1) tptr->type=2;
      if (Inside(DLGPixA(tptr->x+8,tptr->y+32),0x85,0x86)) tptr->type=2;
      // Port: the original evaluated the arguments from right to left
      rp=random(40)+30; ry=random(6)+tptr->y+2; rx=random(11)+tptr->x+3;
      PXSOut(PXSSMOKE,rx,ry,rp);
      }
  }

static void NewComet(void)
  {
  Comet.x=random(200)+60; Comet.y=-15; Comet.xs=random(7)-3;
  }

void MoveComet(void)
  {
  if (Comet.act>=0)
    {
    DLLPage(3);
    if (Inside(DLGPixA(Comet.x+2,Comet.y+22),0x7e,0x84))
      {
      Comet.act--;
      Explode(Comet.x+2,Comet.y+2);
      NewComet();
      }
    Comet.y+=4; Comet.x+=Comet.xs;
    if (!Inside(Comet.y,-15,155) || !Inside(Comet.x,0,315))
      { Comet.act--; NewComet(); }
    }
  else
    if (Tick3 && !random((short) ((3600-400*BSA.comet)*3)))
      { Comet.act=0; NewComet(); }
  }

//----------------------------- Monsters --------------------------------------

void MoveMonster(int mnum)
  {
  MANTYPE *mptr=&Mons[mnum];
  int oldx=mptr->x;
  MoveMan(mptr,0,1);
  mptr->x=BoundBy(mptr->x,6,305);
  if (mptr->rck>-1)
    { if (mptr->x==oldx) mptr->rck++; else mptr->rck=0; }
  else
    {
    mptr->x=oldx;
    if (Inside(mptr->act,0,1)) { if (mptr->rck==-8) STP=11; mptr->rck++; }
    }
  if (mptr->rck>10)
    {
    switch (mptr->act)
      {
      case 0: case 7: mptr->tx=6; break;
      case 1: case 8: mptr->tx=305; break;
      }
    mptr->rck=0;
    }
  if (Inside(mptr->act,7,8)) mptr->fdur=100;
  if (mptr->x==mptr->tx) mptr->tx=random(280)+10;
  if (Inside(mptr->act,0,1) && !random(150))
    if (!Inside(DLGPixA(mptr->x+4,mptr->y+18),0x7e,0x86))
      {
      mptr->fwin=1-2*mptr->act;
      mptr->fdur=-7;
      mptr->act=6; mptr->phase=0;
      STP=11;
      }
  }

void NewRockOut(int type, int act, int x, int y, int phase, int fdur, int fwin)
  {
  int cnt;
  for (cnt=0; cnt<MaxRck; cnt++)
    if (Rocks[cnt].act<0)
      {
      Rocks[cnt].act=act; Rocks[cnt].phase=phase;
      Rocks[cnt].x=x; Rocks[cnt].y=y;
      Rocks[cnt].fdur=fdur; Rocks[cnt].fwin=fwin;
      Rocks[cnt].type=type;
      return;
      }
  }

//---------------------------- Commands ---------------------------------------

void CaptStop(MANTYPE *mptr)
  {
  mptr->tx=mptr->x;
  if (Inside(mptr->act,9,10)) mptr->act-=9;
  }

void CaptLeft(MANTYPE *mptr)
  {
  mptr->tx=0;
  if (Inside(mptr->act,9,10) && (mptr->fdur==-1))
    { mptr->act=10; mptr->fwin=Max(mptr->fwin-1,-1); }
  }

void CaptRight(MANTYPE *mptr)
  {
  mptr->tx=311;
  if (Inside(mptr->act,9,10) && (mptr->fdur==-1))
    { mptr->act=9; mptr->fwin=Max(mptr->fwin-1,-1); }
  }

void CaptDigBuild(MANTYPE *mptr)
  {
  if (Inside(mptr->act,9,10)) mptr->fwin=Min(mptr->fwin+1,1);
  if (Inside(mptr->act,0,1))
    {
    mptr->act+=9; mptr->phase=0;
    mptr->fwin=1; mptr->fdur=-1;
    if (mptr->rck==5) { mptr->rck=-1; mptr->fdur=0; } // Loam: build a bridge
    }
  }

void AllMenTo(MANTYPE *men, int tx)
  {
  MANTYPE *mptr;
  for (mptr=men+1; mptr<men+MaxMan; mptr++)
    if (mptr->act>-1)
      mptr->tx=BoundBy(random(10)+tx-5,0,311);
  }

void AllMenStop(MANTYPE *men)
  {
  MANTYPE *mptr;
  int cnt=0,sum=0;
  for (mptr=men+1; mptr<men+MaxMan; mptr++)
    if (Inside(mptr->act,0,10)) { cnt++; sum+=mptr->x; }
  if (cnt>0) AllMenTo(men,sum/cnt);
  }

void AllMenThrow(MANTYPE *men)
  {
  MANTYPE *mptr;
  int dir;
  for (mptr=men; mptr<men+MaxMan; mptr++)
    if (Inside(mptr->act,0,1) && (mptr->rck>-1))
      {
      mptr->act+=4; mptr->phase=0;
      dir=-1; if (mptr->act==4) dir=1;
      NewRockOut(mptr->rck,0,mptr->x+4,mptr->y-2,random(4),0,dir);
      mptr->rck=-1;
      }
  }

void AllMenJump(MANTYPE *men)
  {
  MANTYPE *mptr;
  DLLPage(3);
  for (mptr=men; mptr<men+MaxMan; mptr++)
    if (Inside(mptr->act,0,1))
      if (!Inside(DLGPixA(mptr->x+4,mptr->y+18),0x7e,0x86))
        {
        mptr->fwin=1-2*mptr->act;
        mptr->fdur=-7;
        mptr->act=6; mptr->phase=0;
        }
  }

//------------------------------ Checks ---------------------------------------

void CheckFight(void)
  {
  MANTYPE *mptr1,*mptr2;
  int fdur;
  for (mptr1=Men1; mptr1<Men1+MaxMan; mptr1++)
    for (mptr2=Men2; mptr2<Men2+MaxMan; mptr2++)
      if ((Inside(mptr2->act,0,1) || Inside(mptr2->act,9,10)) && (Inside(mptr1->act,0,1) || Inside(mptr1->act,9,10)))
        if (Inside(mptr2->x,mptr1->x+1,mptr1->x+5) && Inside(mptr2->y,mptr1->y-5,mptr1->y+7))
          {
          mptr1->act=2; mptr2->act=3;
          if (mptr1->tx<mptr2->tx) { mptr1->act=3; mptr2->act=2; }
          if (mptr1->onf) mptr2->onf=1;
          if (mptr2->onf) mptr1->onf=1;
          if (mptr2->strn<mptr1->strn)
            { fdur=mptr2->strn/5; mptr2->fdur=mptr1->fdur=fdur; mptr1->fwin=1; mptr2->fwin=0; }
          if (mptr1->strn<mptr2->strn)
            { fdur=mptr1->strn/5; mptr2->fdur=mptr1->fdur=fdur; mptr1->fwin=0; mptr2->fwin=1; }
          if (mptr1->strn==mptr2->strn)
            { fdur=mptr1->strn/5; mptr2->fdur=mptr1->fdur=fdur; mptr1->fwin=0; mptr2->fwin=0; }
          STP=random(3)+7;
          }
  }

void CheckRocks(MANTYPE *men)
  {
  MANTYPE *mptr;
  ROCKTYPE *rptr;
  for (mptr=men; mptr<men+MaxMan; mptr++)
    if (Inside(mptr->act,0,1) || Inside(mptr->act,7,10))
      for (rptr=Rocks; rptr<Rocks+MaxRck; rptr++)
        {
        if ((rptr->act==2) && (rptr->x==mptr->x+2) && Inside(rptr->y,mptr->y,mptr->y+8) && (mptr->rck==-1))
          { mptr->rck=rptr->type; rptr->act=-1; } // Pick up
        if (Inside(rptr->act,0,1) && Inside(rptr->x,mptr->x+1,mptr->x+3) && Inside(rptr->y,mptr->y,mptr->y+6))
          { // Hit
          mptr->strn-=5; if (mptr->strn<1) mptr->strn=0;
          if (mptr->act%2==0) mptr->fwin=-1; else mptr->fwin=1;
          mptr->act=6; mptr->phase=0; mptr->fdur=0;
          if (rptr->type!=2) STP=random(3)+7;
          }
        }
  }

void CheckMonster(int mnum, MANTYPE *men)
  {
  MANTYPE *mon=&Mons[mnum],*mptr;
  int cnt;
  if (!Inside(mon->act,0,1) && !Inside(mon->act,7,8)) return;
  for (mptr=men; mptr<men+MaxMan; mptr++)
    if (Inside(mptr->act,0,1) || Inside(mptr->act,7,10))
      if (Inside(mptr->x,mon->x-6,mon->x+14) && Inside(mptr->y,mon->y-4,mon->y+6))
        {
        mptr->strn-=5;
        switch (mon->act)
          {
          case 0: case 7: mptr->fwin=-1; break;
          case 1: case 8: mptr->fwin=1; break;
          }
        mptr->act=6; mptr->phase=0; mptr->fdur=0;
        STP=random(3)+7;
        }
  for (cnt=0; cnt<MaxRck; cnt++)
    if (Rocks[cnt].act==0)
      if (Inside(Rocks[cnt].x,mon->x-6,mon->x+10) && Inside(Rocks[cnt].y,mon->y-2,mon->y+4))
        {
        mon->strn-=5;
        if (Rocks[cnt].fwin<0) mon->tx=random(mon->x-6)+6;
        else mon->tx=random(304-mon->x)+mon->x;
        Rocks[cnt].act=1;
        if (Rocks[cnt].type==2)
          {
          Explode(Rocks[cnt].x+2,Rocks[cnt].y+2);
          Rocks[cnt].act=-1;
          mon->strn-=15;
          }
        }
  }

void MoveMonsters(void)
  {
  int cnt;
  BSA.monsters=0;
  for (cnt=0; cnt<MaxMons; cnt++)
    if (Mons[cnt].act>-1)
      {
      MoveMonster(cnt);
      if (Inside(Mons[cnt].act,0,10))
        {
        CheckMonster(cnt,Men1);
        CheckMonster(cnt,Men2);
        BSA.monsters++;
        }
      }
  }

//------------------------------- Wipfs ---------------------------------------

// A burning wipf sets clonks on fire.
void CheckWipf(MANTYPE *wptr)
  {
  MANTYPE *mptr;
  if (!wptr->onf || !Inside(wptr->act,0,1)) return;
  for (mptr=Men1; mptr<Men1+MaxMan; mptr++)
    if (Inside(mptr->act,0,1) || Inside(mptr->act,7,10))
      if (Inside(mptr->x+4-wptr->x,0,8) && Inside(mptr->y+4-wptr->y,0,7))
        mptr->onf=1;
  for (mptr=Men2; mptr<Men2+MaxMan; mptr++)
    if (Inside(mptr->act,0,1) || Inside(mptr->act,7,10))
      if (Inside(mptr->x+4-wptr->x,0,8) && Inside(mptr->y+4-wptr->y,0,7))
        mptr->onf=1;
  }

void MoveWipfs(void)
  {
  MANTYPE *wptr;
  int oldx;
  BSA.wipfs=0;
  for (wptr=Wipf; wptr<Wipf+MaxWipf; wptr++)
    if (wptr->act>-1)
      {
      oldx=wptr->x;
      MoveMan(wptr,0,2);
      if (wptr->act>=11) continue;
      if (wptr->tx==wptr->x)
        {
        if (!Inside(wptr->act,7,8))
          { // Sit and squeak
          if (wptr->rck<1) { wptr->rck=random(40)+30; if (!Tick3) STP=12; }
          wptr->phase++; if (wptr->phase>7) wptr->phase=0;
          wptr->rck--;
          if (wptr->rck<1) wptr->tx=random(312);
          }
        else
          wptr->tx=random(312);
        }
      else if (wptr->x==oldx) // Stuck
        {
        if (!random(2)) wptr->tx=random(312);
        else wptr->tx=random(2)*311;
        }
      else if ((wptr->act<2) && !random(DBSP.wipfjump))
        if (!Inside(DLGPixA(wptr->x+4,wptr->y+18),0x7e,0x86))
          {
          wptr->fwin=1-2*wptr->act;
          wptr->fdur=-2;
          if (Inside(DLGPixA(wptr->x+4,wptr->y+25),0x90,0x94)) wptr->fdur=-7;
          wptr->act=6; wptr->phase=0;
          }
      if ((CarS1==15) && Inside(wptr->y+21,BSA.sh1+10,BSA.sh1+19) && (wptr->x<9))
        { wptr->act=-1; BSA.gain1++; CarS1++; STP=13; }
      if ((CarS2==15) && Inside(wptr->y+21,BSA.sh2+10,BSA.sh2+19) && (wptr->x>302))
        { wptr->act=-1; BSA.gain2++; CarS2++; STP=13; }
      if (!Tick3) CheckWipf(wptr);
      BSA.wipfs++;
      }
  }

void MoveWeather(void)
  {
  int cnt;
  Wind=BoundBy(random(11)+Wind-5,-50,50);
  for (cnt=0; cnt<2; cnt++)
    if (BSA.rain>0)
      {
      if (Temp<0) PXSOut(PXSSNOW,random(320),0,0);
      else PXSOut(PXSWATER,random(320),0,0);
      BSA.rain--;
      }
  }

//------------------------- Catapults and cars --------------------------------

void MoveCat(BYTE plyr, BYTE ctype, int &cstat, int crock, int cht)
  {
  int cnt,rfdur,rphase;
  for (cnt=0; cnt<(ctype==2)*3+1; cnt++)
    {
    cstat++;
    if ((cstat==63) && (crock>-1)) STP=5;
    if ((cstat==65) && (crock>-1))
      { // Port: the original evaluated the arguments from right to left
      rfdur=random(50)-70; rphase=random(4);
      NewRockOut(crock,0,298*plyr+10,cht-14,rphase,rfdur,4-8*plyr);
      }
    }
  if (cstat>65) cstat=0;
  }

void CheckCat(BYTE plyr, BYTE ctype, MANTYPE *men, int &cstat, int &crock, int cht)
  {
  MANTYPE *mptr;
  for (mptr=men; (mptr<men+MaxMan) && !cstat; mptr++)
    if ((mptr->rck>-1) && Inside(mptr->act,0,1) && Inside(mptr->x,303*plyr,303*plyr+16) && Inside(mptr->y+20-cht,0,20))
      {
      if (!random(15) && (mptr!=men))
        { // Shoot the clonk instead
        mptr->act=12; mptr->phase=62; if (ctype==2) mptr->phase=16;
        mptr->x=298*plyr+10; mptr->y=cht-14;
        mptr->fdur=random(20)-30; mptr->fwin=4-8*plyr;
        crock=-1;
        }
      else
        { crock=mptr->rck; mptr->rck=-1; }
      cstat=1;
      }
  }

BYTE NewManOut(MANTYPE *men, int x, int y, int tx, int phase, int strn, int act, int fdur, int fwin, int rck, int onf)
  {
  MANTYPE *mptr;
  for (mptr=men; (mptr<men+MaxMan) && (mptr->act>-1); mptr++);
  if (mptr>=men+MaxMan)
    for (mptr=men; (mptr<men+MaxMan) && (mptr->act!=11); mptr++);
  if (mptr>=men+MaxMan) return 0;
  mptr->x=x; mptr->y=y; mptr->tx=tx; mptr->phase=phase; mptr->strn=strn;
  mptr->act=act; mptr->fdur=fdur; mptr->fwin=fwin; mptr->rck=rck; mptr->onf=onf;
  return 1;
  }

void CheckCar(int *cstat, int *cload, MANTYPE *men, int cht, BYTE plyr)
  {
  if (Inside(*cstat,0,14)) (*cstat)++;
  if ((*cstat==15) && (*cload>4)) *cstat=16;
  if (Inside(*cstat,16,31)) (*cstat)++;
  if (*cstat==32)
    {
    if (*cload<5) (*cstat)++;
    else
      { // Buy a new clonk for five rocks
      if (!NewManOut(men,306*plyr+3,cht-13,239*plyr+40,63,95,12,-3,1-2*plyr,-1,0)) *cload=0;
      else *cload-=5;
      (*cstat)++;
      if (!plyr) BSA.gain1++; else BSA.gain2++;
      }
    }
  if (Inside(*cstat,32,80)) (*cstat)++;
  if (*cstat==81) *cstat=0;
  }

void CheckTrees(MANTYPE *men, int num)
  {
  MANTYPE *mptr;
  TREETYPE *tptr;
  for (mptr=men; mptr<men+num; mptr++)
    if (Inside(mptr->act,0,1))
      for (tptr=Trees; tptr<Trees+MaxTree; tptr++)
        if ((tptr->act>=0) && Inside(tptr->type,3,5))
          if (Inside(mptr->x,tptr->x-2,tptr->x+10) && Inside(mptr->y,tptr->y,tptr->y+16))
            mptr->onf=1;
  }

//------------------------------- Set up --------------------------------------

void SetUpMen(MANTYPE *men, int num, int cstr, int x1, int x2, int y, int act, BYTE rock)
  {
  MANTYPE *mptr;
  for (mptr=men; mptr<men+num; mptr++)
    {
    mptr->x=x1+random(x2-x1);
    mptr->y=y;
    mptr->tx=mptr->x;
    mptr->phase=random(8);
    mptr->act=act;
    mptr->strn=random(10)+80;
    mptr->fwin=0; mptr->fdur=0;
    if (!rock) mptr->rck=-1; else mptr->rck=0;
    mptr->onf=0;
    }
  men[0].strn=cstr;
  }

void PlaceRock(int type, int phase)
  {
  int x,y;
  DLLPage(3);
  x=random(310);
  for (y=0; !Inside(DLGPixA(x+3,y+20),0x7e,0x84); y++);
  NewRockOut(type,2,x+3,random(150-y)+y+5,phase,0,0);
  }

// Ingredients: BSA.rocks .. BSA.loam hold the number of rocks of each type.
void SetUpIngr(void)
  {
  ROCKTYPE *rptr;
  int type,cnt;
  int rnum[6]={BSA.rocks,BSA.gold,BSA.flint,BSA.zapnests,BSA.zupnests,BSA.loam};
  for (rptr=Rocks; rptr<Rocks+MaxRck; rptr++) rptr->act=-1;
  for (type=0; type<6; type++)
    for (cnt=0; cnt<rnum[type]; cnt++)
      PlaceRock(type,random(4));
  }

void SetUpTrees(int num, BYTE tloc)
  {
  int cnt,x,y;
  for (cnt=0; cnt<MaxTree; cnt++) Trees[cnt].act=-1;
  for (cnt=0; cnt<num; cnt++)
    {
    Trees[cnt].act=0;
    Trees[cnt].type=random(2);
    x=(random(tloc ? 33 : 66)+33*(tloc==2))*4;
    y=0;
    DLLPage(3);
    while (!Inside(DLGPixA(x+27,y+35),0x7e,0x86)) y++;
    Trees[cnt].x=x+20; Trees[cnt].y=y;
    Trees[cnt].bdur=0;
    }
  }

void SetUpMonsters(BYTE num)
  {
  int cnt;
  for (cnt=0; cnt<MaxMons; cnt++) Mons[cnt].act=-1;
  for (cnt=0; cnt<num; cnt++)
    {
    Mons[cnt].act=6;
    Mons[cnt].x=random(50)*4+48; Mons[cnt].y=-15;
    Mons[cnt].phase=0;
    Mons[cnt].tx=Mons[cnt].x+1;
    Mons[cnt].fdur=-30; Mons[cnt].fwin=0;
    Mons[cnt].strn=100;
    Mons[cnt].rck=-8; // Egg
    Mons[cnt].onf=0;
    }
  }

void SetUpWipfs(BYTE num, BYTE dig)
  {
  int cnt,dx;
  MANTYPE *wptr;
  DLLPage(3);
  for (cnt=0; cnt<MaxWipf; cnt++) Wipf[cnt].act=-1;
  for (cnt=0; cnt<num; cnt++)
    {
    wptr=&Wipf[cnt];
    wptr->act=0;
    wptr->x=random(292)+10; wptr->y=150;
    while (Inside(DLGPixA(wptr->x+3,wptr->y+29),0x7e,0x84)) wptr->y--;
    if (dig) // Buried in a cave
      {
      wptr->y=Min(random(140-wptr->y)+wptr->y+20,145);
      for (dx=-5; dx<5; dx++) DigFree(wptr->x+dx+4,wptr->y+4,5);
      }
    wptr->phase=0;
    wptr->tx=wptr->x;
    wptr->fdur=0; wptr->fwin=0;
    wptr->strn=50;
    wptr->onf=0;
    wptr->rck=random(30)+30;
    }
  }

void SetUpWeather(void)
  {
  Wind=random(100)-50;
  Temp=10-20*BSA.winter;
  }

//----------------------------- Game control ----------------------------------

BYTE GameControl(char inc, char xinc)
  {
  BYTE redraw=0;
  if (inc==Conf.kcom[0]) CaptLeft(Men1);
  if (inc==Conf.kcom[1]) CaptStop(Men1);
  if (inc==Conf.kcom[2]) CaptRight(Men1);
  if (inc==Conf.kcom[3]) AllMenTo(Men1,-10);
  if (inc==Conf.kcom[4]) AllMenStop(Men1);
  if (inc==Conf.kcom[5]) AllMenTo(Men1,320);
  if (inc==Conf.kcom[6]) AllMenJump(Men1);
  if (inc==Conf.kcom[7]) AllMenThrow(Men1);
  if (inc==Conf.kcom[8]) CaptDigBuild(Men1);
  if (inc==Conf.kcom[10]) CaptLeft(Men2);
  if (inc==Conf.kcom[11]) CaptStop(Men2);
  if (inc==Conf.kcom[12]) CaptRight(Men2);
  if (inc==Conf.kcom[13]) AllMenTo(Men2,-10);
  if (inc==Conf.kcom[14]) AllMenStop(Men2);
  if (inc==Conf.kcom[15]) AllMenTo(Men2,320);
  if (inc==Conf.kcom[16]) AllMenJump(Men2);
  if (inc==Conf.kcom[17]) AllMenThrow(Men2);
  if (inc==Conf.kcom[18]) CaptDigBuild(Men2);
  switch (xinc)
    {
    case 63: if (DBSP.speed<10) DBSP.speed++; redraw=1; break; // F5
    case 64: if (DBSP.speed>1)  DBSP.speed--; redraw=1; break; // F6
    }
  return redraw;
  }

BYTE SeqOptions(BYTE cpge)
  {
  int cnt;
  BYTE rval=0;
  HELPTOPIC("#BATTLE SEQUENCE OPTIONS");
  DLLPage(cpge);
  do
    {
    DrawWindowT(50,45,270,167,"Control");
    SOut(" Command  Left Player Right Player",110,60,WT1,-1,0);
    for (cnt=0; cnt<9; cnt++)
      {
      SOut(KCDef[cnt],140,70+6*cnt,WT1,-1,2);
      if (!COut(Conf.kcom[cnt],170,70+6*cnt,WT1,-1))
        { sprintf(OSTR,"CHR %d",Conf.kcom[cnt]); SOut(OSTR,172,70+6*cnt,WT1,-1,1); }
      if (!COut(Conf.kcom[cnt+10],222,70+6*cnt,WT1,-1))
        { sprintf(OSTR,"CHR %d",Conf.kcom[cnt+10]); SOut(OSTR,224,70+6*cnt,WT1,-1,1); }
      }
    SOut("F5: Faster  F6: Slower",160,129,WT1,-1,1);
    SOut("Press F1 for help at any time",160,136,WT1,-1,1);
    sprintf(OSTR,"Current level of difficulty: %d%%",Difficulty(BSA));
    SOut(OSTR,160,143,WT1,-1,1);
    ClearIcons();
    CreateIcon(0,85,155,45,"Continue");
    CreateIcon(1,140,155,45,"Abort");
    CreateIcon(2,195,155,45,"Prefs");
    switch (EIcIncom(NULL))
      {
      case -1: case 1: rval=2; break;
      case 0: rval=1; break;
      case 2: SetPreferences(); break;
      }
    }
  while (!rval);
  if (rval==2)
    if (Decision("Abort this battle?"))
      { BSA.aborted=1; return 1; }
  return 0;
  }

void WaitSoundOff(void)
  {
  if (SNDLoaded)
    while (SoundBusy());
  }

static WORD RunSecs(void)
  { // 16 bit arithmetic as in the original
  return (WORD) (3600*RTCTime(0x04)+60*RTCTime(0x02)+RTCTime(0x00));
  }

void PlayRound(void)
  {
  WORD startsec,runsec,lastsec;
  char inc,exinc;
  BYTE gover=0,redraw;
  MANTYPE *mptr;

  Comet.act=-1; Expln.act=-1; Lgtn.act=-1;
  CarS1=CarS2=-1; CatS1=CatS2=-1;
  CarL1=CarL2=0; CatL1=CatL2=0;
  for (mptr=Men1; mptr<Men1+MaxMan; mptr++) mptr->act=-1;
  for (mptr=Men2; mptr<Men2+MaxMan; mptr++) mptr->act=-1;
  InitPXS();
  if (!PlrIn(BSA.pn1)) BSA.castle1=0;
  else
    {
    if (BSA.cat1) CatS1=0;
    if (BSA.car1) CarS1=0;
    SetUpMen(Men1,BSA.clonks1+1,BSA.cstr1,1,12,BSA.sh1-9,0,1);
    }
  if (!PlrIn(BSA.pn2)) BSA.castle2=0;
  else
    {
    if (BSA.cat2) CatS2=0;
    if (BSA.car2) CarS2=0;
    SetUpMen(Men2,BSA.clonks2+1,BSA.cstr2,303,311,BSA.sh2-9,1,1);
    }
  SetUpIngr();
  SetUpTrees(BSA.trees,0);
  SetUpMonsters(BSA.monsters);
  SetUpWipfs(BSA.wipfs,BSA.cavewipfs);
  SetUpWeather();

  SetDAC(0,256,CPal[0]);
  startsec=RunSecs(); lastsec=0;
  TimeSpeed(0,DBSP.speed); // Port: the original passed an uninitialized variable
  Tick2=Tick3=0;
  runsec=0;

  do
    {
    Toggle(CPGE);
    DrawScr(); DLPPage(CPGE);
    ExecPXS();
    if (MoveMen()) TitleBars(3);
    MoveRocks();
    MoveTrees();
    if (BSA.comet) MoveComet();
    MoveMonsters();
    MoveWipfs();
    CheckRocks(Men1); CheckRocks(Men2);
    if (BSA.cat1 && CatS1) MoveCat(0,BSA.cat1,CatS1,CatL1,BSA.sh1);
    if (BSA.cat2 && CatS2) MoveCat(1,BSA.cat2,CatS2,CatL2,BSA.sh2);
    if (BSA.car1) CheckCar(&CarS1,&CarL1,Men1,BSA.sh1,0);
    if (BSA.car2) CheckCar(&CarS2,&CarL2,Men2,BSA.sh2,1);
    if (BSA.lightning) MoveLight();
    if (Expln.act>-1) Expln.act--;
    FPhase++; if (FPhase>7) FPhase=0;
    if ((!LowFPS || (LowFPS && !Tick2)) && (BSA.mode==1)) CheckFight();
    if (Tick2)
      {
      MoveWeather();
      if (BSA.trees)
        { CheckTrees(Men1,MaxMan); CheckTrees(Men2,MaxMan); CheckTrees(Wipf,MaxWipf); }
      if (BSA.cat1 && !CatS1)
        {
        CheckCat(0,BSA.cat1,Men1,CatS1,CatL1,BSA.sh1);
        if (!CatS1 && (BSA.mode>1)) CheckCat(0,BSA.cat1,Men2,CatS1,CatL1,BSA.sh1);
        }
      if (BSA.cat2 && !CatS2)
        {
        CheckCat(1,BSA.cat2,Men2,CatS2,CatL2,BSA.sh2);
        if (!CatS2 && (BSA.mode>1)) CheckCat(1,BSA.cat2,Men1,CatS2,CatL2,BSA.sh2);
        }
      }
    if (PlrIn(BSA.pn1) && (Men1[0].act==11)) gover=1;
    if (PlrIn(BSA.pn2) && (Men2[0].act==11)) gover=1;
    Toggle(Tick2);
    Tick3++; if (Tick3==3) Tick3=0;

    runsec=RunSecs()-startsec;
    if (runsec!=lastsec)
      {
      TimeSpeed(runsec,DBSP.speed);
      lastsec=runsec;
      if (runsec%5==0)
        switch (BSA.mode)
          {
          case 2: if (!BSA.gold) gover=1; break;      // Gold mine: all gold collected
          case 3: if (!BSA.monsters) gover=1; break; // Monsterkill
          case 4: if (!BSA.wipfs) gover=1; break;      // Wipf rescue
          }
      }

    if (DBSP.speed!=10) delay(200/DBSP.speed);

    if (SNDLoaded && Inside(STP,0,MaxSound-1))
      if (!SoundBusy()) DoSound(Sound[STP]);
    STP=-1;

    inc=exinc=0;
    if (kbhit()) { inc=getch(); if (!inc) exinc=getch(); }
    if (inc==27)
      {
      WaitSoundOff();
      gover=SeqOptions(CPGE);
      TitleBars(3);
      }
    if (exinc==59) // F1
      {
      HELPTOPIC("#THE BATTLE SEQUENCE");
      DLLPage(CPGE);
      WaitSoundOff();
      Help();
      }
    redraw=GameControl(inc,exinc);
    if (redraw==1) TimeSpeed(runsec,DBSP.speed);
    if (redraw==2) TitleBars(3);
    }
  while (!gover);
  WaitSoundOff();
  while (kbhit()) getch();
  SetDAC(0,256,CPal[0]);
  DLLPage(CPGE); DLPPage(CPGE);
  DeInitPXS();
  BSA.playtime=lastsec; // Playing time
  }

//---------------------------- Main interface ---------------------------------

BYTE InitBS(void)
  {
  IMsgOut("Init game graphics...");
  if (LoadAGC("CLONK_BS.AGC",2,0,0,NULL,NULL,NULL,"CLONK-APE-SCRAM")) return 0;
  if (!LoadPalette("CLONK_BS.PAL",CPal,2)) return 0;
  BatSeqSpriteGen();
  Randomize3();
  return 1;
  }

void DeInitBS(void)
  {
  if (SNDLoaded) BatSeqSoundDeGen();
  BatSeqSpriteDeGen();
  }

static const char *WaitMsg[3]={"Please wait...","Creating background...","Just a second..."};

BYTE BattleSequence(BSSTATUS &bsa)
  {
  int cnt;
  LowMem=0;
  DrawWindow(95,92,225,106);
  SOut(WaitMsg[random(3)],160,97,WT1,-1,1);
  BSA=bsa;
  for (cnt=0; cnt<2; cnt++) // Player colors
    {
    MemCopy((BYTE*) &CPal[cnt][32+8*BSA.col1],(BYTE*) &CPal[cnt][64],24);
    MemCopy((BYTE*) &CPal[cnt][32+8*BSA.col2],(BYTE*) &CPal[cnt][72],24);
    }
  if (!CreateBack(3)) return 0;
  // Port: the CT-VOICE (sfxa 1) and timer DSP (sfxa 2) sound methods are
  // both replaced by the SDL sound of dl.
  if (Conf.sfxa)
    {
    HELPTOPIC("#SOUND CARD INIT ERROR");
    if (!InitSound(Conf.sbpath,Conf.sirq,Conf.sprt)) EmMessage("Sound init error");
    else if (!SNDLoaded) BatSeqSoundGen();
    }
  PlayRound();
  if (Conf.sfxa) CloseSound();
  if (LowMem)
    EmMessage("Note: During the battle sequence,|errors have occurred due to|insufficient memory.");
  bsa=BSA;
  return 1;
  }
