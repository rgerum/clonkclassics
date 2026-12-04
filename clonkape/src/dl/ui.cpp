/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard Visual Interface 1.7: windows, icons, flags, value boxes, list
   boxes, text boxes, instant dialogs and the file selector (from SVI.CPP).
   Drawing goes through the DL page functions; the DOS directory access
   is replaced by the virtual game directory of DOSOpen. */

#include "platform.h"

//----------------------------- Constants ------------------------------------

const int MaxSLen=255;

const int MaxIctx=30;
const int MaxIcon=100;
const int MaxFlag=10;
const int MaxValB=10;
const int MaxLstB=3;
const int MaxTxtB=5;

const BYTE CRSUP=72;
const BYTE CRSDN=80;
const BYTE CRSLF=75;
const BYTE CRSRT=77;
const BYTE BEGIN=71;
const BYTE TOEND=79;
const BYTE DELET=83;

const int RepDel=100;

//--------------------------- Language Data ----------------------------------

static BYTE Language=0;
static const char *ButtonText[2][4]={{"OK","OK|Cancel","Yes|No","Cancel"},{"OK","OK|Abbruch","Ja|Nein","Abbruch"}};

//-------------------------- Type Definitions -------------------------------

typedef struct { int icx,icy,icw,ich;
                 char ictx[MaxIctx+1];
                 BYTE acc,act; } ICONTYPE;

typedef struct { int fbx,fby;
                 BYTE *fbval;
                 int fbic;
                 char fbtx[MaxIctx+1]; } FLAGTYPE;

typedef struct { int vbx,vby,vbr1,vbr2,vbst;
                 int *vbval;
                 char vbtx[MaxIctx+1];
                 int vbic1,vbic2;
                 BYTE vbds; } VALBTYPE;

typedef struct { int lbx,lby,lbw,lbh,lbn,lbp,*lbc,lbic1,lbic2,lbzn1,lbzn2,lbdcri,azn;
                 char lbtx[MaxSLen]; const char *lben; const BYTE *lbcl; } LSTBTYPE;

typedef struct { int tbx,tby,tbw,tbcr,tbzn; char *tbtx; } TXTBTYPE;

//------------------------- Global Variables ---------------------------------

BYTE WB1=1,WB2=2,WG1=3,WG2=4,WT1=5,WT2=6,MC1=7,MC2=8,WS1=9;
BYTE CRD=10,CGN=11,CBL=12,CYL=13,CLB=14;

static ICONTYPE Icon[MaxIcon];
static FLAGTYPE Flag[MaxFlag];
static VALBTYPE ValB[MaxValB];
static LSTBTYPE LstB[MaxLstB];
static TXTBTYPE TxtB[MaxTxtB];

BYTE HelpRunning=0;
const char *HelpIndex="#CONTENTS";

static BYTE CBA[8];
static BYTE CBAX,CBAY;

static void InitIcons(void) // the DOS globals started out zeroed, -1 means unused
  {
  static bool done=false;
  if (done) return;
  for (auto &icn : Icon) icn.icx=-1;
  for (auto &flg : Flag) flg.fbx=-1;
  for (auto &vlb : ValB) vlb.vbx=-1;
  for (auto &lsb : LstB) lsb.lbx=-1;
  for (auto &txb : TxtB) txb.tbx=-1;
  done=true;
  }

static void SCopy(const char *src, char *trg, int maxn) { DLSCopy(src,trg,maxn); }
static void SCopyB(const char *src, char *trg) { DLSCopyB(src,trg); }
static int  SLen(const char *sptr) { return DLSLen(sptr); }

static float PathC(int fc, int tc, float pc)
  {
  return fc+(tc-fc)*pc;
  }

//--------------------------- Mouse Functions --------------------------------

void DefCBA(int cnum)
  {
  static const char *def[72]={"   x    ","   x    ","   x    ","xxx xxx ",
                              "   x    ","   x    ","   x    ","        ",
                              "xxxx    ","xx      ","x x     ","x  x    ",
                              "    x   ","        ","        ","        ",
                              "xxxxx   ","x   x   ","x   x   ","x   x   ",
                              "xxxxx   ","        ","        ","        ",
                              "x     x "," x   x  ","  x x   ","   x    ",
                              "  x x   "," x   x  ","x     x ","        ",
                              "        "," xxxxx  "," x  xx  "," x   x  ",
                              " xx  x  "," xxxxx  ","        ","        ",
                              "xxxxxx  ","x       ","x       ","x       ",
                              "x       ","x       ","        ","        ",
                              "xxxxx   ","x       ","x       ","x       ",
                              "xxxxx   ","        ","        ","        ",
                              "xxxxx   ","    x   ","    x   ","    x   ",
                              "xxxxx   ","        ","        ","        ",
                              "  xxx   "," x   x  ","x     x ","x     x ",
                              "x     x "," x   x  ","  xxx   ","        "};
  const char *line;
  int lcnt,bcnt;
  cnum=BoundBy(cnum,0,8); // Port: the table holds 9 shapes
  for (lcnt=0; lcnt<8; lcnt++)
    {
    CBA[lcnt]=0;
    line=def[8*cnum+lcnt];
    for (bcnt=0; bcnt<8; bcnt++)
      {
      CBA[lcnt]<<=1;
      if (*(line+bcnt)!=32) CBA[lcnt]|=1;
      }
    }
  CBAX=3; CBAY=3;
  switch(cnum)
    {
    case 1: CBAX=0; CBAY=0; break;
    case 2: CBAX=2; CBAY=2; break;
    case 3: CBAX=3; CBAY=3; break;
    case 4: CBAX=3; CBAY=3; break;
    case 5: CBAX=0; CBAY=0; break;
    case 6: CBAX=2; CBAY=2; break;
    case 7: CBAX=2; CBAY=2; break;
    case 8: CBAX=3; CBAY=3; break;
    }
  }

void DrawMouse(int dmx, int dmy)
  {
  BYTE lcnt,bcnt,lbuf;
  for (lcnt=0; lcnt<8; lcnt++)
    {
    lbuf=CBA[lcnt];
    for (bcnt=0; bcnt<8; bcnt++)
      {
      if (lbuf & 128)
        {
        DLSPixF(dmx+bcnt-CBAX+1,dmy+lcnt-CBAY+1,MC2);
        DLSPixF(dmx+bcnt-CBAX,dmy+lcnt-CBAY,MC1);
        }
      lbuf<<=1;
      }
    }
  }

//-------------------------- RFrame Operation --------------------------------

const int RFMorphS=10,RFMorphD=10;

static BYTE RFBackBuf[1036+4*320]; // Port: room for frames of any size on the screen

static void DrawRFrame(int tx, int ty, int wdt, int hgt, BYTE col)
  {
  BYTE *bufptr=RFBackBuf;
  int cnt;
  for (cnt=tx; cnt<=tx+wdt-1; cnt++)
    { *bufptr=DLGPixF(cnt,ty); bufptr++; *bufptr=DLGPixF(cnt,ty+hgt-1); bufptr++; }
  for (cnt=ty+1; cnt<=ty+hgt-2; cnt++)
    { *bufptr=DLGPixF(tx,cnt); bufptr++; *bufptr=DLGPixF(tx+wdt-1,cnt); bufptr++; }
  for (cnt=tx; cnt<=tx+wdt-1; cnt++)
    { DLSPixF(cnt,ty,col); DLSPixF(cnt,ty+hgt-1,col); }
  for (cnt=ty+1; cnt<=ty+hgt-2; cnt++)
    { DLSPixF(tx,cnt,col); DLSPixF(tx+wdt-1,cnt,col); }
  }

static void RemoveRFrame(int tx, int ty, int wdt, int hgt)
  {
  BYTE *bufptr=RFBackBuf;
  int cnt;
  for (cnt=tx; cnt<=tx+wdt-1; cnt++)
    {
    DLSPixF(cnt,ty,*bufptr); bufptr++;
    DLSPixF(cnt,ty+hgt-1,*bufptr); bufptr++;
    }
  for (cnt=ty+1; cnt<=ty+hgt-2; cnt++)
    {
    DLSPixF(tx,cnt,*bufptr); bufptr++;
    DLSPixF(tx+wdt-1,cnt,*bufptr); bufptr++;
    }
  }

void RFrameMorph(int fx, int fy, int fwdt, int fhgt, int tx, int ty, int twdt, int thgt, BYTE rfc)
  {
  int cnt;
  float mrat;
  for (cnt=0; cnt<RFMorphS; cnt++)
    {
    mrat=1.0*cnt/RFMorphS;
    DrawRFrame(PathC(fx,tx,mrat),PathC(fy,ty,mrat),PathC(fwdt,twdt,mrat),PathC(fhgt,thgt,mrat),rfc);
    delay(RFMorphD);
    RemoveRFrame(PathC(fx,tx,mrat),PathC(fy,ty,mrat),PathC(fwdt,twdt,mrat),PathC(fhgt,thgt,mrat));
    }
  }

//--------------------------- Window Display ---------------------------------

void DrawWindow(int x1, int y1, int x2, int y2)
  {
  DLBoxF(x1,y1,x2,y2,WG1);
  DLFrameF(x1,y1,x2,y2,WB2);
  DLBoxF(x1+2,y2+1,x2+2,y2+2,WS1);
  DLBoxF(x2+1,y1+2,x2+2,y2+2,WS1);
  DLLineF(x1,y2,x1,y1,WB1); DLLineF(x1,y1,x2,y1,WB1);
  }

void DrawWindowT(int x1, int y1, int x2, int y2, const char *tx)
  {
  DrawWindow(x1,y1,x2,y2);
  SOut(tx,(x1+x2)/2,y1+3,WT1,-1,1);
  DLLineF((x1+x2)/2-SLen(tx)*2,y1+9,(x1+x2)/2+SLen(tx)*2-2,y1+9,WT1);
  }

//--------------------------- Icon & Zones -----------------------------------

static BYTE ReserveIcons(int num, int *icptr)
  {
  int cnt,cnt2;
  for (cnt=0; cnt<num; cnt++)
    {
    icptr[cnt]=-1;
    for (cnt2=0; (cnt2<MaxIcon) && (icptr[cnt]==-1); cnt2++)
      if (Icon[cnt2].icx<0)
        { icptr[cnt]=cnt2; Icon[cnt2].icx=100; }
    if (icptr[cnt]==-1)
      {
      for (cnt2=0; cnt2<cnt; cnt2++) Icon[icptr[cnt2]].icx=-1;
      return 0;
      }
    }
  for (cnt=0; cnt<num; cnt++) Icon[icptr[cnt]].icx=-1;
  return 1;
  }

static BYTE SetIcon(int num, int xco, int yco, int width, int hgt, const char *text, BYTE acc)
  {
  InitIcons();
  if (Icon[num].icx>=0) return 0;
  Icon[num].icx=xco; Icon[num].icy=yco;
  Icon[num].icw=width; Icon[num].ich=hgt;
  Icon[num].acc=acc; Icon[num].act=0;
  SCopy(text,Icon[num].ictx,MaxIctx);
  return 1;
  }

static void DrawIcon(int nm)
  {
  BYTE prsd=Icon[nm].act;
  if (!Icon[nm].ictx[0]) return;
  DLBoxF(Icon[nm].icx,Icon[nm].icy,Icon[nm].icx+Icon[nm].icw,Icon[nm].icy+6,prsd ? WG2 : WG1);
  DLFrameF(Icon[nm].icx,Icon[nm].icy,Icon[nm].icx+Icon[nm].icw,Icon[nm].icy+Icon[nm].ich,prsd ? WB1 : WB2);
  DLLineF(Icon[nm].icx,Icon[nm].icy+6,Icon[nm].icx,Icon[nm].icy,prsd ? WB2 : WB1);
  DLLineF(Icon[nm].icx,Icon[nm].icy,Icon[nm].icx+Icon[nm].icw,Icon[nm].icy,prsd ? WB2 : WB1);
  SOut(Icon[nm].ictx,Icon[nm].icx+Icon[nm].icw/2+1,Icon[nm].icy+1,prsd ? WT2 : WT1,-1,1);
  }

void PressIcon(int num)
  {
  if (Inside(num,0,MaxIcon-1) && (Icon[num].icx>=0))
    if (!Icon[num].act)
      { Icon[num].act=1; DrawIcon(num); }
  }

void ReleaseIcon(int num)
  {
  if (Inside(num,0,MaxIcon-1) && (Icon[num].icx>=0))
    if (Icon[num].act)
      { Icon[num].act=0; DrawIcon(num); }
  }

void CreateIcon(int num, int xco, int yco, int width, const char *text)
  {
  if (Inside(num,0,MaxIcon-1))
    if (SetIcon(num,xco,yco,width,6,text,1))
      DrawIcon(num);
  }

static void DestroyIcon(int num)
  {
  if (Icon[num].icx>=0)
    Icon[num].icx=-1;
  }

void CreateZone(int num, int xco, int yco, int wdt, int hgt, BYTE acc)
  {
  if (Inside(num,0,MaxIcon-1))
    SetIcon(num,xco,yco,wdt,hgt,"",acc);
  }

//------------------------------ Flags ---------------------------------------

static BYTE SetFlag(int num, int xco, int yco, BYTE *val, const char *ictx)
  {
  int cnt;
  InitIcons();
  if (Flag[num].fbx>=0) return 0;
  Flag[num].fbx=-1;
  Flag[num].fbic=-1;
  for (cnt=0; (cnt<MaxIcon) && (Flag[num].fbic==-1); cnt++)
    if (Icon[cnt].icx<0) Flag[num].fbic=cnt;
  if (Flag[num].fbic==-1) return 0;
  Flag[num].fbx=xco; Flag[num].fby=yco; Flag[num].fbval=val;
  SCopy(ictx,Flag[num].fbtx,MaxIctx);
  SetIcon(Flag[num].fbic,xco,yco,6,6,"",1);
  return 1;
  }

static void DrawFlag(int num, BYTE dall)
  {
  if (dall) SOut(Flag[num].fbtx,Flag[num].fbx+9,Flag[num].fby+1,WT1);
  DLFrameF(Flag[num].fbx,Flag[num].fby,Flag[num].fbx+6,Flag[num].fby+6,WT1);
  DLBoxF(Flag[num].fbx+1,Flag[num].fby+1,Flag[num].fbx+5,Flag[num].fby+5,WG1);
  if (*Flag[num].fbval)
    {
    DLLineF(Flag[num].fbx,Flag[num].fby,Flag[num].fbx+6,Flag[num].fby+6,CRD);
    DLLineF(Flag[num].fbx+6,Flag[num].fby,Flag[num].fbx,Flag[num].fby+6,CRD);
    }
  }

static void DestroyFlag(int num)
  {
  if (Flag[num].fbx>=0)
    {
    Flag[num].fbx=-1;
    DestroyIcon(Flag[num].fbic);
    }
  }

void CreateFlag(int num, int xco, int yco, BYTE *val, const char *ictx)
  {
  if (Inside(num,0,MaxFlag-1))
    if (SetFlag(num,xco,yco,val,ictx))
      DrawFlag(num,1);
  }

//---------------------------- Value Boxes -----------------------------------

static BYTE SetValB(int num, int xco, int yco, int rg1, int rg2, int stp, int *val, const char *tx, BYTE ds)
  {
  int cnt;
  InitIcons();
  if (ValB[num].vbx>=0) return 0;
  ValB[num].vbx=-1;
  ValB[num].vbic1=-1; ValB[num].vbic2=-1;
  for (cnt=0; (cnt<MaxIcon) && (ValB[num].vbic1==-1); cnt++)
    if (Icon[cnt].icx<0) ValB[num].vbic1=cnt;
  for (cnt=0; (cnt<MaxIcon) && (ValB[num].vbic2==-1); cnt++)
    if ((Icon[cnt].icx<0) && (cnt!=ValB[num].vbic1)) ValB[num].vbic2=cnt;
  if (!((ValB[num].vbic1!=-1) && (ValB[num].vbic2!=-1))) return 0;
  ValB[num].vbx=xco; ValB[num].vby=yco;
  ValB[num].vbr1=rg1; ValB[num].vbr2=rg2; ValB[num].vbst=stp;
  ValB[num].vbval=val; ValB[num].vbds=ds;
  SCopy(tx,ValB[num].vbtx,MaxIctx);
  SetIcon(ValB[num].vbic1,xco+13,yco+16,6,6,"#",1);
  SetIcon(ValB[num].vbic2,xco+21,yco+16,6,6,"$",1);
  return 1;
  }

static void DrawValB(int num, BYTE dall)
  {
  char ostr[100];
  if (dall)
    {
    if (ValB[num].vbds) SOut(ValB[num].vbtx,ValB[num].vbx,ValB[num].vby,WT1);
    else SOut(ValB[num].vbtx,ValB[num].vbx+27,ValB[num].vby,WT1,-1,2);
    DLFrameF(ValB[num].vbx,ValB[num].vby+6,ValB[num].vbx+27,ValB[num].vby+14,WB2);
    DLBoxF(ValB[num].vbx+1,ValB[num].vby+7,ValB[num].vbx+26,ValB[num].vby+13,WB1);
    snprintf(ostr,sizeof(ostr),"%d",*ValB[num].vbval);
    SOut(ostr,ValB[num].vbx+26,ValB[num].vby+8,WT1,-1,2);
    DrawIcon(ValB[num].vbic1);
    DrawIcon(ValB[num].vbic2);
    }
  DLBoxF(ValB[num].vbx+1,ValB[num].vby+7,ValB[num].vbx+26,ValB[num].vby+13,WB1);
  snprintf(ostr,sizeof(ostr),"%d",*ValB[num].vbval);
  SOut(ostr,ValB[num].vbx+25,ValB[num].vby+8,WT1,-1,2);
  }

void CreateValB(int num, int xco, int yco, int rg1, int rg2, int stp, int *val, const char *tx, BYTE ds)
  {
  if (Inside(num,0,MaxValB-1))
    if (SetValB(num,xco,yco,rg1,rg2,stp,val,tx,ds))
      DrawValB(num,1);
  }

static void DestroyValB(int num)
  {
  if (ValB[num].vbx>=0)
    {
    ValB[num].vbx=-1;
    DestroyIcon(ValB[num].vbic1);
    DestroyIcon(ValB[num].vbic2);
    }
  }

//------------------------------ List Boxes ----------------------------------

static BYTE SetLstB(int num, int xco, int yco, int wdt, int hgt, int enn, int pos, int *enc, const char *desc, const char *enptr, const BYTE *lcol, int itrodc)
  {
  int icptr[5];
  InitIcons();
  if (LstB[num].lbx>=0) return 0;
  if (!ReserveIcons(5,icptr)) return 0;
  LstB[num].lbic1=icptr[0]; LstB[num].lbic2=icptr[1];
  LstB[num].lbzn1=icptr[2]; LstB[num].lbzn2=icptr[3];
  LstB[num].azn=icptr[4];
  LstB[num].lbx=xco; LstB[num].lby=yco;
  LstB[num].lbw=wdt; LstB[num].lbh=hgt;
  LstB[num].lbn=enn; LstB[num].lbc=enc; LstB[num].lbp=pos;
  SCopy(desc,LstB[num].lbtx,MaxSLen-1);
  LstB[num].lben=enptr; LstB[num].lbcl=lcol;
  LstB[num].lbdcri=itrodc;
  SetIcon(LstB[num].lbic1,xco+wdt*4+6,yco+8,6,6,"#",0);
  SetIcon(LstB[num].lbic2,xco+wdt*4+6,yco+hgt*6+4,6,6,"$",0);
  CreateZone(LstB[num].lbzn1,xco+wdt*4+7,yco+17,4,hgt*6-16,0);
  CreateZone(LstB[num].lbzn2,xco+1,yco+10,wdt*4+2,hgt*6-2,0);
  CreateZone(LstB[num].azn,xco,yco,wdt*4+4,hgt*6+10,0);
  return 1;
  }

static void DrawLstB(int num, BYTE all)
  {
  int cnt,xc,yc,wd,ht;
  char ostr[MaxSLen];
  xc=LstB[num].lbx; yc=LstB[num].lby; wd=LstB[num].lbw; ht=LstB[num].lbh;
  if (all)
    {
    if (LstB[num].lbtx[0])
      {
      DLBoxF(xc+1,yc+1,xc+wd*4+3,yc+7,WB1);
      DLFrameF(xc,yc,xc+wd*4+4,yc+8,WT1);
      SOut(LstB[num].lbtx,xc+2,yc+2,WT1);
      }
    DLBoxF(xc+1,yc+9,xc+wd*4+3,yc+ht*6+9,WB1);
    DLFrameF(xc,yc+8,xc+wd*4+4,yc+ht*6+10,WT1);
    DLFrameF(xc+wd*4+6,yc+16,xc+wd*4+12,yc+ht*6+2,WT1);
    DrawIcon(LstB[num].lbic1);
    DrawIcon(LstB[num].lbic2);
    }
  for (cnt=0; cnt<ht; cnt++)
    {
    DLBoxF(xc+1,yc+10+6*cnt,xc+wd*4+3,yc+14+6*cnt,(*LstB[num].lbc==cnt+LstB[num].lbp) ? WG1 : WB1);
    if (LstB[num].lbp+cnt<LstB[num].lbn)
      {
      SCopy(LstB[num].lben+wd*(LstB[num].lbp+cnt),ostr,Min(wd,MaxSLen-1));
      if (LstB[num].lbcl)
        SOut(ostr,xc+2,yc+10+6*cnt,LstB[num].lbcl[LstB[num].lbp+cnt]);
      else
        SOut(ostr,xc+2,yc+10+6*cnt,WT1);
      }
    }
  DLBoxF(xc+wd*4+7,yc+17,xc+wd*4+11,yc+ht*6+1,WB1);
  if (LstB[num].lbn>0)
    DLBoxF(xc+wd*4+7,yc+17+((ht*6-16)*LstB[num].lbp)/LstB[num].lbn,xc+wd*4+11,yc+17+((ht*6-16)*LstB[num].lbp)/LstB[num].lbn+BoundBy((6*ht*ht)/LstB[num].lbn-(16*ht)/LstB[num].lbn,0,(ht*6-16)),WB2);
  }

void CreateLstB(int num, int xco, int yco, int wdt, int hgt, int enn, int pos, int *enc, const char *desc, const char *enptr, const BYTE *lcol, int itrodc)
  {
  if (Inside(num,0,MaxLstB-1))
    if (SetLstB(num,xco,yco,wdt,hgt,enn,pos,enc,desc,enptr,lcol,itrodc))
      DrawLstB(num,1);
  }

static void DestroyLstB(int num)
  {
  if (LstB[num].lbx>=0)
    {
    LstB[num].lbx=-1;
    DestroyIcon(LstB[num].lbic1);
    DestroyIcon(LstB[num].lbic2);
    }
  }

//---------------------------- Text Boxes ------------------------------------

static BYTE SetTxtB(int num, int xco, int yco, int wdt, int crs, char *txt)
  {
  int cnt;
  InitIcons();
  if (TxtB[num].tbx>=0) return 0;
  TxtB[num].tbx=-1;
  TxtB[num].tbzn=-1;
  for (cnt=0; (cnt<MaxIcon) && (TxtB[num].tbzn==-1); cnt++)
    if (Icon[cnt].icx<0)
      TxtB[num].tbzn=cnt;
  if (TxtB[num].tbzn==-1) return 0;
  TxtB[num].tbx=xco; TxtB[num].tby=yco;
  TxtB[num].tbw=wdt;
  TxtB[num].tbcr=Min(crs,wdt-1);
  TxtB[num].tbtx=txt;
  CreateZone(TxtB[num].tbzn,xco,yco,wdt*4+2,9,1);
  return 1;
  }

static void DrawTxtB(int num, BYTE all)
  {
  if (all)
    {
    DLFrameF(TxtB[num].tbx,TxtB[num].tby,TxtB[num].tbx+TxtB[num].tbw*4+2,TxtB[num].tby+9,WB2);
    DLBoxF(TxtB[num].tbx+1,TxtB[num].tby+1,TxtB[num].tbx+TxtB[num].tbw*4+1,TxtB[num].tby+8,WB1);
    }
  SOut(TxtB[num].tbtx,TxtB[num].tbx+2,TxtB[num].tby+2,WT1,WB1);
  if (SLen(TxtB[num].tbtx)<TxtB[num].tbw)
    DLBoxF(TxtB[num].tbx+2+4*SLen(TxtB[num].tbtx),TxtB[num].tby+2,TxtB[num].tbx+TxtB[num].tbw*4+1,TxtB[num].tby+6,WB1);
  DLFrameF(TxtB[num].tbx+2,TxtB[num].tby+7,TxtB[num].tbx+TxtB[num].tbw*4+1,TxtB[num].tby+7,WB1);
  if (TxtB[num].tbcr>=0)
    DLFrameF(TxtB[num].tbx+2+4*TxtB[num].tbcr,TxtB[num].tby+7,TxtB[num].tbx+4+4*TxtB[num].tbcr,TxtB[num].tby+7,WB2);
  }

void CreateTxtB(int num, int xco, int yco, int wdt, int crs, char *txt)
  {
  if (Inside(num,0,MaxTxtB-1))
    if (SetTxtB(num,xco,yco,wdt,crs,txt))
      DrawTxtB(num,1);
  }

static void DestroyTxtB(int num)
  {
  if (TxtB[num].tbx>=0)
    TxtB[num].tbx=-1;
  }

void ClearIcons(void)
  {
  int cnt;
  InitIcons();
  for (cnt=0; cnt<MaxIcon; cnt++)
    DestroyIcon(cnt);
  for (cnt=0; cnt<MaxFlag; cnt++)
    DestroyFlag(cnt);
  for (cnt=0; cnt<MaxValB; cnt++)
    DestroyValB(cnt);
  for (cnt=0; cnt<MaxLstB; cnt++)
    DestroyLstB(cnt);
  for (cnt=0; cnt<MaxTxtB; cnt++)
    DestroyTxtB(cnt);
  }

//--------------------------- User Interface --------------------------------

COMMAND InCom(BYTE wfm)
  {
  BYTE msbk[81];
  COMMAND mstat;
  int xcnt,ycnt;
  mstat.cn=0; mstat.xn=0; mstat.b=Mousebut(); mstat.x=MouseX(); mstat.y=MouseY();
  if (mstat.b) return mstat;
  do
    {
    mstat.x=MouseX(); mstat.y=MouseY();
    for (ycnt=0; ycnt<9; ycnt++)
      for (xcnt=0; xcnt<9; xcnt++)
        msbk[ycnt*9+xcnt]=DLGPixF(mstat.x+xcnt-CBAX,mstat.y+ycnt-CBAY);
    DrawMouse(mstat.x,mstat.y);
    while ((MouseX()==mstat.x) && (MouseY()==mstat.y) && !(mstat.b=Mousebut()) && !kbhit())
      DLIdle();
    for (ycnt=0; ycnt<9; ycnt++)
      for (xcnt=0; xcnt<9; xcnt++)
        DLSPixF(mstat.x+xcnt-CBAX,mstat.y+ycnt-CBAY,msbk[ycnt*9+xcnt]);
    }
  while (!mstat.b && !kbhit());  // Port: keep the click that ended the wait
  if (!mstat.b)
    { mstat.cn=getch(); if (!mstat.cn) mstat.xn=getch(); }
  if (wfm) while (Mousebut()) {}
  return mstat;
  }

static BYTE IconHit(int ihn, int ihx, int ihy)
  {
  if (Icon[ihn].icx>=0)
    if (Inside(ihx,Icon[ihn].icx,Icon[ihn].icx+Icon[ihn].icw) && Inside(ihy,Icon[ihn].icy,Icon[ihn].icy+Icon[ihn].ich)) return 1;
  return 0;
  }

int IconIn(int iix, int iiy)
  {
  int cnt;
  InitIcons();
  for (cnt=0; cnt<MaxIcon; cnt++)
    if (IconHit(cnt,iix,iiy))
      return cnt;
  return -1;
  }

static BYTE AnySelectable(void) // Port: the loops below never ended without one
  {
  for (int cnt=0; cnt<MaxIcon; cnt++) if ((Icon[cnt].icx>=0) && Icon[cnt].acc) return 1;
  return 0;
  }

static void NextIcDwn(int *cic)
  {
  if (!AnySelectable()) return;
  do
    { (*cic)--; if (*cic<0) *cic=MaxIcon-1; }
  while (!((Icon[*cic].icx>=0) && Icon[*cic].acc));
  }

static void NextIcUp(int *cic)
  {
  if (!AnySelectable()) return;
  do
    { (*cic)++; if (*cic>=MaxIcon) *cic=0; }
  while (!((Icon[*cic].icx>=0) && Icon[*cic].acc));
  }

static void MarkIcon(int cic)
  {
  DLFrameF(Icon[cic].icx-1,Icon[cic].icy-1,Icon[cic].icx+Icon[cic].icw+1,Icon[cic].icy+Icon[cic].ich+1,WT1);
  }

static void UnmarkIcon(int cic)
  {
  DLFrameF(Icon[cic].icx-1,Icon[cic].icy-1,Icon[cic].icx+Icon[cic].icw+1,Icon[cic].icy+Icon[cic].ich+1,WG1);
  }

static void UnmarkAllTxtB(void)
  {
  int cnt;
  for (cnt=0; cnt<MaxTxtB; cnt++)
    if (TxtB[cnt].tbx>=0)
      DLFrameF(TxtB[cnt].tbx+2,TxtB[cnt].tby+7,TxtB[cnt].tbx+TxtB[cnt].tbw*4+1,TxtB[cnt].tby+7,WB1);
  }

static void NextTxtBUp(int *ct)
  {
  do
    { (*ct)++; if (*ct>=MaxTxtB) *ct=0; }
  while (TxtB[*ct].tbx<0);
  }

// Returns an icon number, -1 for escape, -3 for an unhandled key.
static int IcIncom(int *cicn, char *ccn, char *xxn)
  {
  COMMAND iinc;
  int rval;
  DefCBA(1);
  if ((*cicn!=-1) && (Icon[*cicn].icx>=0)) MarkIcon(*cicn);
  do
    {
    rval=-3;
    iinc=InCom(0); *ccn=iinc.cn; *xxn=iinc.xn;
    if (iinc.b==1)
      {
      rval=IconIn(iinc.x,iinc.y); if (rval==-1) rval=-2;
      if (rval!=-2) PressIcon(rval);
      }
    if (iinc.cn==27) rval=-1;
    if (iinc.cn==13) rval=*cicn;
    if ((iinc.xn==CRSUP) && (*cicn!=-1))
      { UnmarkIcon(*cicn); NextIcDwn(cicn); MarkIcon(*cicn); rval=-2; }
    if ((iinc.xn==CRSDN) && (*cicn!=-1))
      { UnmarkIcon(*cicn); NextIcUp(cicn);  MarkIcon(*cicn); rval=-2; }
    if ((iinc.xn==59) && !HelpRunning) // F1
      { Help(); rval=-4; }
    if (rval==-2) while (Mousebut()) {}
    }
  while (rval==-2);
  return rval;
  }

int EIcIncom(int *defic, void (*excall)())
  {
  int rval=-2,trval,cnt;       /// also CurLstB w/ PgUp/PgDn to choose
  char cn,xn;                  /// shift-tab to switch LstBs
  int CurTxtB=-1;
  int dummy=0;
  InitIcons();
  if (!defic) defic=&dummy;
  UnmarkAllTxtB(); for (cnt=0; (cnt<MaxTxtB) && (CurTxtB==-1); cnt++) if (TxtB[cnt].tbx>=0) if (TxtB[cnt].tbcr>=0) { CurTxtB=cnt; DrawTxtB(CurTxtB,0); }
  do
    {
    cn=xn=1;
    rval=IcIncom(defic,&cn,&xn);
    if (rval>=0)
      {
      for (cnt=0; cnt<MaxFlag; cnt++) // Flag Hit
        if ((Flag[cnt].fbx>=0) && (Flag[cnt].fbic==rval))
          {
          if (*Flag[cnt].fbval) *Flag[cnt].fbval=0; else *Flag[cnt].fbval=1;
          DrawFlag(cnt,0);
          rval=-2; while (Mousebut()) {}
          }
      for (cnt=0; cnt<MaxValB; cnt++) // ValB Hit
        if (ValB[cnt].vbx>=0)
          {
          if (ValB[cnt].vbic1==rval)
            while (Mousebut() || (rval!=-2))
              { *ValB[cnt].vbval=BoundBy(*ValB[cnt].vbval+ValB[cnt].vbst,ValB[cnt].vbr1,ValB[cnt].vbr2); DrawValB(cnt,0); rval=-2; delay(RepDel); }
          if (ValB[cnt].vbic2==rval)
            while (Mousebut() || (rval!=-2))
              { *ValB[cnt].vbval=BoundBy(*ValB[cnt].vbval-ValB[cnt].vbst,ValB[cnt].vbr1,ValB[cnt].vbr2); DrawValB(cnt,0); rval=-2; delay(RepDel); }
          }
      for (cnt=0; cnt<MaxLstB; cnt++) // LstB Hit
        if (LstB[cnt].lbx>=0)
          {
          if (LstB[cnt].lbic1==rval) // Scroll Up Icon
            while (Mousebut() || (rval!=-2))
              { if (LstB[cnt].lbp>0) { LstB[cnt].lbp--; DrawLstB(cnt,0); } rval=-2; delay(RepDel); }
          if (LstB[cnt].lbic2==rval) // Scroll Down Icon
            while (Mousebut() || (rval!=-2))
              { if (LstB[cnt].lbp<LstB[cnt].lbn-LstB[cnt].lbh) { LstB[cnt].lbp++; DrawLstB(cnt,0); } rval=-2; delay(RepDel); }
          if (LstB[cnt].lbzn1==rval) // Scroll Bar
            {
            LstB[cnt].lbp=BoundBy((LstB[cnt].lbn*(MouseY()-Icon[rval].icy))/Icon[rval].ich-LstB[cnt].lbh/2,0,BoundBy(LstB[cnt].lbn-LstB[cnt].lbh,0,LstB[cnt].lbn-LstB[cnt].lbh));
            DrawLstB(cnt,0); rval=-2; while (Mousebut()) {}
            }
          if (LstB[cnt].lbzn2==rval) // Entry Chosen
            {
            trval=rval; rval=-2;
            if ((MouseY()-Icon[trval].icy)/6+LstB[cnt].lbp<LstB[cnt].lbn)
              {
              if ((LstB[cnt].lbdcri>=0) && (*LstB[cnt].lbc==(MouseY()-Icon[trval].icy)/6+LstB[cnt].lbp))
                rval=LstB[cnt].lbdcri;
              else
                { *LstB[cnt].lbc=(MouseY()-Icon[trval].icy)/6+LstB[cnt].lbp; DrawLstB(cnt,0); }
              }
            while (Mousebut()) {}
            }
          if (LstB[cnt].azn==rval) // Access Zone
            {
            rval=-2; // CurTxtB has to be set
            while (Mousebut()) {}
            }
          }
      for (cnt=0; cnt<MaxTxtB; cnt++) // TxtB Hit
        if ((TxtB[cnt].tbx>=0) && (TxtB[cnt].tbzn==rval))
          {
          CurTxtB=cnt; UnmarkAllTxtB();
          if (!cn && !xn) TxtB[cnt].tbcr=BoundBy((MouseX()-Icon[rval].icx-2)/4,0,Min(SLen(TxtB[cnt].tbtx),TxtB[cnt].tbw-1));
          if (TxtB[cnt].tbcr==-1) TxtB[cnt].tbcr=0;
          DrawTxtB(cnt,0);
          rval=-2; while (Mousebut()) {}
          }
      }
    if (rval==-3) // Keyboard Hit for TxtB
      {
      if (CurTxtB>=0)
        {
        char *ttx=TxtB[CurTxtB].tbtx;
        if (xn==CRSLF) { TxtB[CurTxtB].tbcr--; rval=-2; }
        if (xn==CRSRT) { TxtB[CurTxtB].tbcr++; rval=-2; }
        if (xn==BEGIN) { TxtB[CurTxtB].tbcr=0; rval=-2; }
        if (xn==TOEND) { TxtB[CurTxtB].tbcr=1000; rval=-2; }
        if (xn==DELET) { if (TxtB[CurTxtB].tbcr<SLen(ttx)) SCopyB(ttx+TxtB[CurTxtB].tbcr+1,ttx+TxtB[CurTxtB].tbcr); rval=-2; }
        if (cn==8) { if (TxtB[CurTxtB].tbcr>0) { SCopyB(ttx+TxtB[CurTxtB].tbcr,ttx+TxtB[CurTxtB].tbcr-1); TxtB[CurTxtB].tbcr--; } rval=-2; }
        if (cn==9) { UnmarkAllTxtB(); NextTxtBUp(&CurTxtB); rval=-2; }
        if ((rval==-3) && (cn)) if (SLen(ttx)<TxtB[CurTxtB].tbw)
          { SCopyB(ttx+TxtB[CurTxtB].tbcr,ttx+TxtB[CurTxtB].tbcr+1); *(ttx+TxtB[CurTxtB].tbcr)=cn; TxtB[CurTxtB].tbcr++; rval=-2; }
        if (rval==-2) { TxtB[CurTxtB].tbcr=BoundBy(TxtB[CurTxtB].tbcr,0,Min(SLen(TxtB[CurTxtB].tbtx),TxtB[CurTxtB].tbw-1)); DrawTxtB(CurTxtB,0); }
        }
      rval=-2;
      }
    while (Mousebut()) {} for (cnt=0; cnt<MaxIcon; cnt++) ReleaseIcon(cnt);
    if (excall) excall();
    }
  while (rval==-2);
  return rval;
  }

AICOM AIcIncom(BYTE mdef)
  {
  AICOM rval;
  InitIcons();
  DefCBA(mdef);
  do
    {
    rval.icn=-1;
    rval.com=InCom(0);
    if (rval.com.b)
      {
      rval.icn=IconIn(rval.com.x,rval.com.y);
      if (rval.icn==-1)
        {
        if (rval.com.b==1) { rval.icn=-2; while (Mousebut()) {} }
        }
      else
        {
        if (Icon[rval.icn].ictx[0]) { PressIcon(rval.icn); while (Mousebut()) {} ReleaseIcon(rval.icn); }
        rval.com.x-=Icon[rval.icn].icx; rval.com.y-=Icon[rval.icn].icy;
        }
      }
    }
  while (rval.icn==-2);
  return rval;
  }

//-------------------------- Instant Windows ---------------------------------

int FormAlert(const char *lbuf, const char *ibuf, int idef)
  {
  char lntx[10][80],ictx[3][10];
  const char *sptr;
  BYTE lnum=0,inum=0;
  int slcnt=0,wwdt=0,whgt=0;
  int eicn;
  for (sptr=lbuf; *sptr; sptr++)
    {
    if (*sptr=='|') { lntx[lnum][slcnt]=0; slcnt=0; if (lnum<9) lnum++; }
    else if (slcnt<79) { lntx[lnum][slcnt]=*sptr; slcnt++; }
    }
  lntx[lnum][slcnt]=0; slcnt=0;
  for (sptr=ibuf; *sptr; sptr++)
    {
    if (*sptr=='|') { ictx[inum][slcnt]=0; slcnt=0; if (inum<2) inum++; }
    else if (slcnt<9) { ictx[inum][slcnt]=*sptr; slcnt++; }
    }
  ictx[inum][slcnt]=0;
  for (slcnt=0; slcnt<=lnum; slcnt++) wwdt=Max(wwdt,SLen(lntx[slcnt])*4);
  wwdt=Max(wwdt+10,170);
  whgt=13+(lnum+1)*6;
  do
    {
    DrawWindow(159-wwdt/2,99-whgt/2,160+wwdt/2,100+whgt/2);
    for (slcnt=0; slcnt<=lnum; slcnt++)
      SOut(lntx[slcnt],160,102-whgt/2+6*slcnt,WT1,-1,1);
    ClearIcons();
    for (slcnt=0; slcnt<=inum; slcnt++)
      CreateIcon(slcnt,160-25*(inum+1)+50*slcnt,91+whgt/2,48,ictx[slcnt]);
    eicn=EIcIncom(&idef);
    }
  while (eicn==-4); // Help loop
  return eicn;
  }

int FormMenu(const char *lbuf, const char *ibuf, int idef)
  {
  char ictx[10][MaxIctx+1];
  const char *sptr;
  BYTE inum=0;
  int slcnt=0,wwdt=0,whgt=0;
  int eicn;
  for (sptr=ibuf; *sptr; sptr++)
    {
    if (*sptr=='|') { ictx[inum][slcnt]=0; slcnt=0; if (inum<9) inum++; }
    else if (slcnt<MaxIctx-1) { ictx[inum][slcnt]=*sptr; slcnt++; }
    }
  ictx[inum][slcnt]=0;
  for (slcnt=0; slcnt<=inum; slcnt++)
    wwdt=Max(wwdt,20+SLen(ictx[slcnt])*4);
  wwdt=Max(wwdt,10+SLen(lbuf)*4);
  whgt=18+(inum+1)*8;
  do
    {
    DrawWindow(159-wwdt/2,99-whgt/2,160+wwdt/2,100+whgt/2);
    SOut(lbuf,160,104-whgt/2,WT1,-1,1);
    ClearIcons();
    for (slcnt=0; slcnt<=inum; slcnt++)
      CreateIcon(slcnt,164-wwdt/2,114-whgt/2+8*slcnt,wwdt-10,ictx[slcnt]);
    eicn=EIcIncom(&idef);
    }
  while (eicn==-4);
  return eicn;
  }

void Message(const char *mstx)
  {
  FormAlert(mstx,ButtonText[Language][0],0);
  }

BYTE Confirm(const char *cftx)
  {
  if (FormAlert(cftx,ButtonText[Language][1],0)==0) return 1;
  return 0;
  }

BYTE Decision(const char *dctx)
  {
  if (FormAlert(dctx,ButtonText[Language][2],0)==0) return 1;
  return 0;
  }

BYTE LineInput(const char *desc, char *txt, int len)
  {
  int wwdt,eicn;
  wwdt=Max(Max(SLen(desc)*4+3,len*4+6),90);
  do
    {
    DrawWindow(160-wwdt/2,85,160-wwdt/2+wwdt,114);
    SOut(desc,160-wwdt/2+2,87,WT1);
    ClearIcons();
    CreateIcon(0,160-wwdt/2+wwdt-86,105,40,ButtonText[Language][0]);
    CreateIcon(1,160-wwdt/2+wwdt-43,105,40,ButtonText[Language][3]);
    CreateTxtB(0,160-wwdt/2+2,93,len,0,txt);
    eicn=EIcIncom(0);
    }
  while (eicn==-4);
  if (!eicn) return 1;
  return 0;
  }

void LineInput2(const char *desc, char *txt, int len)
  {
  int wwdt,eicn;
  wwdt=Max(Max(SLen(desc)*4+3,len*4+6),90);
  do
    {
    DrawWindow(160-wwdt/2,85,160-wwdt/2+wwdt,114);
    SOut(desc,160-wwdt/2+2,87,WT1);
    ClearIcons();
    CreateIcon(0,160-wwdt/2+wwdt-43,105,40,ButtonText[Language][0]);
    CreateTxtB(0,160-wwdt/2+2,93,len,0,txt);
    eicn=EIcIncom(0);
    }
  while (eicn==-4);
  }

//-------------------------- Miscellaneous -----------------------------------

void CreatePBox(BYTE opge, const char *mesg)
  {
  DLLPage(opge);
  DrawWindow(55,85,265,110);
  SOut(mesg,60,90,WT1);
  DLFrameF(60,100,260,105,WT1);
  DLBoxF(61,101,259,104,WB1);
  }

void UpdatePBox(BYTE opge, int pcnt)
  {
  char ostr[10];
  DLLPage(opge);
  pcnt=BoundBy(pcnt,0,100);
  snprintf(ostr,sizeof(ostr),"%3d%%",pcnt);
  SOut(ostr,260,90,WT1,WG1,2);
  DLBoxF(61,101,Min(61+pcnt*2,259),104,CRD);
  DLPresentIfDue(); // Port: the screen only updates when the program waits
  }

void DefColors(void)
  {
  static BYTE defc[16][3]={{0, 0, 0},{57,57,57},{24,24,24},{42,42,42},
                           {40,40,40},{ 4, 4, 4},{30, 0, 0},{63,63,63},
                           {12,12,12},{12,12,12},{63, 0, 0},{ 0,45, 0},
                           { 0, 0,36},{50,45,10},{ 0,35,63},{63,63,63}};
  SetDAC(0,16,defc);
  }

void EmMessage(const char *emtxt)
  {
  DLLPage(0); DLPPage(0); DefColors();
  Message(emtxt);
  }

void SetLanguage(BYTE nlang)
  {
  Language=nlang ? 1 : 0;
  }

//--------------------------- File Select ------------------------------------

// The game directory as the program sees it. All files live in it (see
// DOSOpen), so the selector shows no subdirectories.
static const char *GameDir="C:\\CLONK2";

void GetPath(char *pth) // returned path never ends on a backslash
  {
  strcpy(pth,GameDir);
  }

void AddPath(char *filen, const char *pathn)
  {
  char tstr[256],tstr2[300];
  int cnt,ptlb=-1;
  for (cnt=0; pathn[cnt]; cnt++) if (pathn[cnt]==92) ptlb=cnt;
  for (cnt=0; (cnt<=ptlb) && (cnt<255); cnt++) tstr[cnt]=pathn[cnt];
  tstr[cnt]=0;
  snprintf(tstr2,sizeof(tstr2),"%s%s",tstr,filen); SCopy(tstr2,filen,255);
  }

void EnforceExtension(char *fname, const char *xtn) // Period is to be part of xtn
  {
  char *dot=nullptr;
  for (char *cp=fname; *cp; cp++) // Port: the period of the file name, not of a directory
    {
    if (*cp=='.') dot=cp;
    if ((*cp=='\\') || (*cp=='/')) dot=nullptr;
    }
  if (!dot) dot=fname+SLen(fname);
  SCopy(xtn,dot,4);
  }

void AddExtension(char *fname, const char *xtn)
  {
  const char *sptr=fname; BYTE perds=0;
  while (*sptr) { if (*sptr=='.') perds++; sptr++; }
  if (!perds) EnforceExtension(fname,xtn);
  }

void GetFileName(const char *fstr, char *tstr)
  {
  const char *lstb=fstr;
  *tstr=0;
  while (*fstr) { if (*fstr==92) lstb=fstr+1; fstr++; }
  if (*lstb) SCopy(lstb,tstr,13);
  }

const int MaxEntry=256;

static void SearchPath(const char *path, char *lbuf, BYTE *lcol, int ewdt, int mxen, int &noen)
  {
  noen=0;
  for (const std::string &name : DLListFiles(path))
    {
    if (noen>=mxen) break;
    SCopy(name.c_str(),lbuf+ewdt*noen,ewdt-1);
    lcol[noen]=WT1;
    noen++;
    }
  }

BYTE FileSelect(const char *msg, char *pth, char *fle)
  {
  static char lstbuf[MaxEntry*32];
  static BYTE lstcol[MaxEntry];
  int lbenc,enf;
  int inc,idef=1;
  char ostr[100];
  BYTE rval;
  do
    {
    lbenc=-1;
    SearchPath(pth,lstbuf,lstcol,32,MaxEntry,enf);
    ClearIcons();
    DrawWindowT(60,50,260,147,msg);
    SOut("SVI FS1 2.1",207,122,WT1);
    CreateIcon(0,207,86,50,Language ? "Suchen" : "Search Path");
    CreateIcon(1,207,129,50,ButtonText[Language][0]);
    CreateIcon(2,207,138,50,ButtonText[Language][3]);
    snprintf(ostr,sizeof(ostr),"%d %s",enf,Language ? "Dateien gefunden" : "files found");
    CreateLstB(0,63,74,32,10,enf,0,&lbenc,ostr,lstbuf,lstcol,10);
    CreateTxtB(0,63,62,48,-1,pth);
    CreateTxtB(1,207,74,12,SLen(fle),fle);
    inc=EIcIncom(&idef);
    if ((inc==1) && !fle[0] && (lbenc!=-1)) inc=10;
    if (inc==10) { SCopy(lstbuf+32*lbenc,fle,12); inc=1; }
    if (inc==-4) inc=0;
    }
  while (!((inc<0) || Inside(inc,1,2)));
  if ((inc==1) && fle[0]) { AddPath(fle,pth); rval=1; }
  else { fle[0]=0; rval=0; }
  return rval;
  }

//------------------------- SVI HyperHelp -----------------------------------

// From the A.P.E. SVI.CPP ("SVI Help 1.0"). The help file is a text file
// with every byte stored as (byte+111)%255. A topic starts with a line
// "#TOPIC" and runs to the next '#'. Links are written between two 0xE2
// characters and lead to the topic of the same name.

static FILE *HelpFile=nullptr;
static BYTE HelpOK=0;
static const char *HPrgName="";

typedef struct HLINK { int start,end; char name[31]; HLINK *next; } HLINK;

static void Decode(int &chr)
  {
  if (chr!=-1) { chr-=111; if (chr<0) chr+=255; }
  }

// Positions the help file behind the line with the index. The search wraps
// around to the beginning of the file once.
static BYTE SearchFile(FILE *fhnd, const char *index)
  {
  int chr,mcnt=0,icnt=0,ilen=SLen(index),wraps=0;
  BYTE found=0;
  do
    {
    chr=fgetc(fhnd); Decode(chr);
    if (chr==-1)
      {
      rewind(fhnd);
      chr=fgetc(fhnd); Decode(chr);
      wraps++; if (wraps>=2) found=2;
      }
    if (index[icnt]==chr)
      { mcnt++; icnt++; if (mcnt==ilen) found=1; }
    else
      icnt=mcnt=0;
    }
  while (!found);
  if (found==1)
    { // Skip the line end
    if (fgetc(fhnd)==-1) rewind(fhnd);
    if (fgetc(fhnd)==-1) rewind(fhnd);
    return 1;
    }
  return 0;
  }

static HLINK *NewHLink(HLINK *next)
  {
  HLINK *nlnk=new HLINK;
  nlnk->next=next;
  return nlnk;
  }

static void ClearHLinks(HLINK *lnk)
  {
  while (lnk) { HLINK *next=lnk->next; delete lnk; lnk=next; }
  }

void Help(void)
  {
  char cindex[30],pindex[30],tindex[30];
  int chr,hcx,hcy,lnkpos=0,icn=0;
  BYTE exit;
  HLINK *flink,*clink;
  HelpRunning=1;
  if (!HelpOK) { Message("Help not available|due to errors"); return; }
  SCopy(HelpIndex,cindex,29); SCopy("#NO INDEX",pindex,29); // Port: room for the terminator
  DrawWindow(15,26,305,174);
  SOut("SVI Help 1.0",20,30,WT1,-1,0);
  SOut(HPrgName,300,30,WT1,-1,2);
  DLFrameF(20,37,300,160,WB2);
  do
    {
    clink=flink=nullptr;
    Capitalize(cindex);
    DLBoxF(21,38,299,159,0); // BGC
    SOut(cindex+1,22,39,WT1,-1,0);
    DLFrameF(21,45,299,45,WB2);
    if (!SearchFile(HelpFile,cindex))
      SOut("Index not found in help file.",22,47,WT1,-1,0);
    else
      {
      hcx=hcy=0;
      while (1)
        {
        chr=fgetc(HelpFile); Decode(chr);
        if ((chr==-1) || (chr=='#') || (hcy*69+hcx>=1242)) break;
        switch (chr)
          {
          case 10: hcx=0; hcy++; break;
          case 0xE2:
            if (clink)
              { clink->end=hcy*69+hcx-1; clink->name[lnkpos]=0; clink=nullptr; }
            else
              {
              clink=NewHLink(flink); flink=clink;
              clink->start=hcy*69+hcx; clink->name[0]='#'; lnkpos=1;
              }
            break;
          default:
            COut((BYTE) chr,hcx*4+22,hcy*6+47,clink ? CRD : WT1,-1);
            if (clink && (lnkpos<30)) { clink->name[lnkpos]=chr; lnkpos++; }
            hcx++;
            break;
          }
        }
      if (chr==-1) rewind(HelpFile);
      if (clink) { clink->end=hcy*69+hcx-1; clink->name[lnkpos]=0; clink=nullptr; }
      }
    ClearIcons();
    CreateIcon(0,240,164,59,"Exit");
    CreateZone(1,22,47,274,106,0);
    CreateIcon(2,20,164,60,"Previous");
    CreateIcon(3,83,164,60,"Contents");
    do
      {
      exit=2;
      switch (EIcIncom(&icn))
        {
        case -1: case 0: exit=1; break;
        case 1:
          {
          int pos=BoundBy((MouseY()-47)/6,0,17)*69+BoundBy((MouseX()-22)/4,0,68);
          for (clink=flink; clink; clink=clink->next)
            if (Inside(pos,clink->start,clink->end))
              { SCopy(cindex,pindex,29); SCopy(clink->name,cindex,29); exit=0; }
          break;
          }
        case 2:
          SCopy(cindex,tindex,29); SCopy(pindex,cindex,29); SCopy(tindex,pindex,29);
          exit=0; break;
        case 3:
          SCopy(cindex,pindex,29); SCopy("#CONTENTS",cindex,29);
          exit=0; break;
        }
      }
    while (exit==2);
    ClearHLinks(flink);
    }
  while (!exit);
  HelpRunning=0;
  }

static BYTE InitHelp(const char *prgname, const char *helpfile)
  {
  int fhnd;
  if (!DOSOpen(helpfile,&fhnd)) return 0;
  HelpFile=DLFileOf(fhnd); // Port: the handle stays open for the whole run
  HelpOK=1;
  HPrgName=prgname;
  return 1;
  }

//--------------------- Initialization Functions ----------------------------

static BYTE imsgl=0;

void IMsgOut(const char *msgt)
  {
  DLSOut(msgt,0,6*imsgl,2);
  imsgl++;
  DLPresentIfDue();
  }

BYTE InitSVI(BYTE lang)
  {
  if (!IsVGA()) return 0;
  InitVGA();
  DLLPage(0); DLPPage(0); DLClPage();
  DefColors();
  DefCBA(1);
  SetLanguage(lang);
  SolidCol=WG1;
  InitIcons();
  IMsgOut("SVI 1.7");
  if (!InitMouse()) IMsgOut("Mouse not available");
  return 1;
  }

// A.P.E. SVI: InitSVI(char *prgname, char *helpfile, BYTE lang).
BYTE InitSVI(const char *prgname, const char *helpfile, BYTE lang)
  {
  if (!IsVGA()) return 0;
  InitVGA();
  DLLPage(0); DLPPage(0); DLClPage();
  DefColors();
  DefCBA(1);
  SetLanguage(lang);
  SolidCol=WG1;
  InitIcons();
  IMsgOut("SVI 1.7");
  IMsgOut(prgname);
  if (!InitHelp(prgname,helpfile)) IMsgOut("Hyperhelp not available");
  if (!InitMouse()) IMsgOut("Mouse not available");
  return 1;
  }

void CloseSVI(void)
  {
  SolidCol=0;
  CloseVGA();
  }
