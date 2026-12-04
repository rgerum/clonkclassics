/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard Visual Interface Version 1.7 from 1994-1995 */

/* This is purely nostalgic. Use at your own risk. No support. */

//--------------------------- Include Headers --------------------------------

#include <dos.h>
#include <conio.h>
#include <stdio.h>

#include <standard.h>
#include <vgabase.h>
#include <stdvga.h>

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

BYTE Language=0;
static char *ButtonText[2][4]={"OK","OK|Cancel","Yes|No","Cancel","OK","OK|Abbruch","Ja|Nein","Abbruch"};

//-------------------------- Type Definitions -------------------------------

typedef struct { int x,y,b;
		 char cn,xn;
	       } COMMAND;

typedef struct { int icn;
		 COMMAND com;
	       } AICOM;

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
		 char lbtx[MaxSLen],*lben; BYTE *lbcl; } LSTBTYPE;

typedef struct { int tbx,tby,tbw,tbcr,tbzn; char *tbtx; } TXTBTYPE;

typedef struct { BYTE reserved[21];
		 BYTE attr;
		 WORD time;
		 WORD date;
		 DWRD size;
		 char name[13];
	       } DTAENTRYTYPE;

//------------------------- Global Variables ---------------------------------

BYTE BGC=0,FGC=15;
BYTE WB1=1,WB2=2,WG1=3,WG2=4,WT1=5,WT2=6,MC1=7,MC2=8,WS1=9;
BYTE WFR=2,WGR=1;
BYTE CRD=10,CGN=11,CBL=12,CYL=13,CLB=14;

ICONTYPE Icon[MaxIcon];
FLAGTYPE Flag[MaxFlag];
VALBTYPE ValB[MaxValB];
LSTBTYPE LstB[MaxLstB];
TXTBTYPE TxtB[MaxTxtB];

BYTE CBA[8];
BYTE CBAX,CBAY;

BYTE MSON;

BYTE HelpRunning=0;

//----------------------------- Prototype ------------------------------------

void Help(void);

//--------------------------- Mouse Functions --------------------------------

int InitMouse(void)
  {
  union REGS Regs;
  Regs.x.ax=0x0000;
  int86(0x33,&Regs,&Regs);
  if (Regs.x.ax==0xffff)
    { MSON=1; return (Regs.x.bx); } // returns number of mousebuttons
  MSON=0;
  return 0; // zero if failed
  }

BYTE Mousebut(void)
  {
  union REGS Regs;
  if (MSON)
    { Regs.x.ax=0x0003; int86(0x33,&Regs,&Regs); return (Regs.x.bx); }
  return 0;
  }

int MouseX(void)
  {
  union REGS Regs;
  if (MSON)
    { Regs.x.ax=0x0003; int86(0x33,&Regs,&Regs); return (Regs.x.cx/2); }
  return 0;
  }

int MouseY(void)
  {
  union REGS Regs;
  if (MSON)
    { Regs.x.ax=0x0003; int86(0x33,&Regs,&Regs); return (Regs.x.dx); }
  return 0;
  }

void DefCBA(int cnum)
  {
  static char *def[92]={"   x    ","   x    ","   x    ","xxx xxx ",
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
  char *line;
  int lcnt,bcnt;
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
	SPixF(dmx+bcnt-CBAX+1,dmy+lcnt-CBAY+1,MC2);
	SPixF(dmx+bcnt-CBAX,dmy+lcnt-CBAY,MC1);
	}
      lbuf<<=1;
      }
    }
  }

//-------------------------- RFrame Operation --------------------------------

const int RFMorphS=10,RFMorphD=10;

BYTE RFBackBuf[1036];

void DrawRFrame(int tx, int ty, int wdt, int hgt, BYTE col)
  {
  BYTE *bufptr=RFBackBuf;
  int cnt;
  for (cnt=tx; cnt<=tx+wdt-1; cnt++)
    { *bufptr=GPixF(cnt,ty); bufptr++; *bufptr=GPixF(cnt,ty+hgt-1); bufptr++; }
  for (cnt=ty+1; cnt<=ty+hgt-2; cnt++)
    { *bufptr=GPixF(tx,cnt); bufptr++; *bufptr=GPixF(tx+wdt-1,cnt); bufptr++; }
  for (cnt=tx; cnt<=tx+wdt-1; cnt++)
    { SPixF(cnt,ty,col); SPixF(cnt,ty+hgt-1,col); }
  for (cnt=ty+1; cnt<=ty+hgt-2; cnt++)
    { SPixF(tx,cnt,col); SPixF(tx+wdt-1,cnt,col); }
  }

void RemoveRFrame(int tx, int ty, int wdt, int hgt)
  {
  BYTE *bufptr=RFBackBuf;
  int cnt;
  for (cnt=tx; cnt<=tx+wdt-1; cnt++)
    {
    SPixF(cnt,ty,*bufptr); bufptr++;
    SPixF(cnt,ty+hgt-1,*bufptr); bufptr++;
    }
  for (cnt=ty+1; cnt<=ty+hgt-2; cnt++)
    {
    SPixF(tx,cnt,*bufptr); bufptr++;
    SPixF(tx+wdt-1,cnt,*bufptr); bufptr++;
    }
  }

void RFramePlacement(int wdt, int hgt, int moffx, int moffy, int *tx, int *ty, int znx1, int zny1, int znx2, int zny2, BYTE rfc)
  {
  int msx,msy;
  do
    {
    msx=MouseX(); msy=MouseY();
    *tx=BoundBy(msx+moffx,znx1,znx2-wdt); *ty=BoundBy(msy+moffy,zny1,zny2-hgt);
    DrawRFrame(*tx,*ty,wdt,hgt,rfc);
    while (!Mousebut() && (msx==MouseX()) && (msy==MouseY()));
    RemoveRFrame(*tx,*ty,wdt,hgt);
    }
  while (!Mousebut());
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

void RFrameSize(int x, int y, int mnwdt, int mnhgt, int mxwdt, int mxhgt, int coffx, int coffy, int *wdt, int *hgt, BYTE rfc)
  {
  int msx,msy;
  BYTE msbst=Mousebut();
  do
    {
    msx=MouseX(); msy=MouseY();
    *wdt=BoundBy(BoundBy(msx+coffx,0,MaxX)-x+1,mnwdt,mxwdt);
    *hgt=BoundBy(BoundBy(msy+coffy,0,MaxY)-y+1,mnhgt,mxhgt);
    DrawRFrame(x,y,*wdt,*hgt,rfc);
    while ((Mousebut()==msbst) && (msx==MouseX()) && (msy==MouseY()));
    RemoveRFrame(x,y,*wdt,*hgt);
    }
  while (Mousebut()==msbst);
  }

//--------------------------- Window Display ---------------------------------

void DrawWindow(int x1, int y1, int x2, int y2)
  {
  DBox(x1,y1,x2,y2,WG1);
  DFrame(x1,y1,x2,y2,WB2);
  DBox(x1+2,y2+1,x2+2,y2+2,WS1);
  DBox(x2+1,y1+2,x2+2,y2+2,WS1);
  DLine(x1,y2,x1,y1,WB1); DLine(x1,y1,x2,y1,WB1);
  }

void DrawWindowT(int x1, int y1, int x2, int y2, char *tx)
  {
  DrawWindow(x1,y1,x2,y2);
  SOut(tx,(x1+x2)/2,y1+3,WT1,-1,1);
  DLine((x1+x2)/2-SLen(tx)*2,y1+9,(x1+x2)/2+SLen(tx)*2-2,y1+9,WT1);
  }

//--------------------------- Icon & Zones -----------------------------------

BYTE ReserveIcons(int num, int *icptr)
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

BYTE SetIcon(int num, int xco, int yco, int width, int hgt, char *text, BYTE acc)
  {
  if (Icon[num].icx>=0) return 0;
  Icon[num].icx=xco; Icon[num].icy=yco;
  Icon[num].icw=width; Icon[num].ich=hgt;
  Icon[num].acc=acc; Icon[num].act=0;
  SCopy(text,Icon[num].ictx,MaxIctx);
  return 1;
  }

void DrawIcon(int nm)
  {
  BYTE prsd=Icon[nm].act;
  if (!Icon[nm].ictx[0]) return;
  DBox(Icon[nm].icx,Icon[nm].icy,Icon[nm].icx+Icon[nm].icw,Icon[nm].icy+6,prsd ? WG2 : WG1);
  DFrame(Icon[nm].icx,Icon[nm].icy,Icon[nm].icx+Icon[nm].icw,Icon[nm].icy+Icon[nm].ich,prsd ? WB1 : WB2);
  DLine(Icon[nm].icx,Icon[nm].icy+6,Icon[nm].icx,Icon[nm].icy,prsd ? WB2 : WB1);
  DLine(Icon[nm].icx,Icon[nm].icy,Icon[nm].icx+Icon[nm].icw,Icon[nm].icy,prsd ? WB2 : WB1);
  SOut(Icon[nm].ictx,Icon[nm].icx+Icon[nm].icw/2+1,Icon[nm].icy+1,prsd ? WT2 : WT1,-1,1);
  }

void PressIcon(int num)
  {
  if (Icon[num].icx>=0)
    if (!Icon[num].act)
      { Icon[num].act=1; DrawIcon(num); }
  }

void ReleaseIcon(int num)
  {
  if (Icon[num].icx>=0)
    if (Icon[num].act)
      { Icon[num].act=0; DrawIcon(num); }
  }

void CreateIcon(int num, int xco, int yco, int width, char *text)
  {
  if (Inside(num,0,MaxIcon))
    if (SetIcon(num,xco,yco,width,6,text,1))
      DrawIcon(num);
  }

void DestroyIcon(int num)
  {
  if (Icon[num].icx>=0)
    Icon[num].icx=-1;
  }

void CreateZone(int num, int xco, int yco, int wdt, int hgt, BYTE acc)
  {
  if (Inside(num,0,MaxIcon))
    SetIcon(num,xco,yco,wdt,hgt,"",acc);
  }

//------------------------------ Flags ---------------------------------------

BYTE SetFlag(int num, int xco, int yco, BYTE *val, char *ictx)
  {
  int cnt;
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

void DrawFlag(int num, BYTE dall)
  {
  if (dall) SOut(Flag[num].fbtx,Flag[num].fbx+9,Flag[num].fby+1,WT1);
  DFrame(Flag[num].fbx,Flag[num].fby,Flag[num].fbx+6,Flag[num].fby+6,WT1);
  DBox(Flag[num].fbx+1,Flag[num].fby+1,Flag[num].fbx+5,Flag[num].fby+5,WG1);
  if (*Flag[num].fbval)
    {
    DLine(Flag[num].fbx,Flag[num].fby,Flag[num].fbx+6,Flag[num].fby+6,CRD);
    DLine(Flag[num].fbx+6,Flag[num].fby,Flag[num].fbx,Flag[num].fby+6,CRD);
    }
  }

void DestroyFlag(int num)
  {
  if (Flag[num].fbx>=0)
    {
    Flag[num].fbx=-1;
    DestroyIcon(Flag[num].fbic);
    }
  }

void CreateFlag(int num, int xco, int yco, BYTE *val, char *ictx)
  {
  if (Inside(num,0,MaxFlag))
    if (SetFlag(num,xco,yco,val,ictx))
      DrawFlag(num,1);
  }

//---------------------------- Value Boxes -----------------------------------

BYTE SetValB(int num, int xco, int yco, int rg1, int rg2, int stp, int *val, char *tx, BYTE ds)
  {
  int cnt;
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

void DrawValB(int num, BYTE dall)
  {
  char ostr[100];
  if (dall)
    {
    if (ValB[num].vbds) SOut(ValB[num].vbtx,ValB[num].vbx,ValB[num].vby,WT1);
    else SOut(ValB[num].vbtx,ValB[num].vbx+27,ValB[num].vby,WT1,-1,2);
    DFrame(ValB[num].vbx,ValB[num].vby+6,ValB[num].vbx+27,ValB[num].vby+14,WB2);
    DBox(ValB[num].vbx+1,ValB[num].vby+7,ValB[num].vbx+26,ValB[num].vby+13,WB1);
    sprintf(ostr,"%d",*ValB[num].vbval);
    SOut(ostr,ValB[num].vbx+26,ValB[num].vby+8,WT1,-1,2);
    DrawIcon(ValB[num].vbic1);
    DrawIcon(ValB[num].vbic2);
    }
  DBox(ValB[num].vbx+1,ValB[num].vby+7,ValB[num].vbx+26,ValB[num].vby+13,WB1);
  sprintf(ostr,"%d",*ValB[num].vbval);
  SOut(ostr,ValB[num].vbx+25,ValB[num].vby+8,WT1,-1,2);
  }

void CreateValB(int num, int xco, int yco, int rg1, int rg2, int stp, int *val, char *tx, BYTE ds=0)
  {
  if (Inside(num,0,MaxValB))
    if (SetValB(num,xco,yco,rg1,rg2,stp,val,tx,ds))
      DrawValB(num,1);
  }

void DestroyValB(int num)
  {
  if (ValB[num].vbx>=0)
    {
    ValB[num].vbx=-1;
    DestroyIcon(ValB[num].vbic1);
    DestroyIcon(ValB[num].vbic2);
    }
  }

//------------------------------ List Boxes ----------------------------------

BYTE SetLstB(int num, int xco, int yco, int wdt, int hgt, int enn, int pos, int *enc, char *desc, char *enptr, BYTE *lcol, int itrodc)
  {
  int cnt;
  int icptr[5];
  if (LstB[num].lbx>=0) return 0;
  if (!ReserveIcons(5,icptr)) return 0;
  LstB[num].lbic1=icptr[0]; LstB[num].lbic2=icptr[1];
  LstB[num].lbzn1=icptr[2]; LstB[num].lbzn2=icptr[3];
  LstB[num].azn=icptr[4];
  LstB[num].lbx=xco; LstB[num].lby=yco;
  LstB[num].lbw=wdt; LstB[num].lbh=hgt;
  LstB[num].lbn=enn; LstB[num].lbc=enc; LstB[num].lbp=pos;
  SCopy(desc,LstB[num].lbtx,MaxSLen);
  LstB[num].lben=enptr; LstB[num].lbcl=lcol;
  LstB[num].lbdcri=itrodc;
  SetIcon(LstB[num].lbic1,xco+wdt*4+6,yco+8,6,6,"#",0);
  SetIcon(LstB[num].lbic2,xco+wdt*4+6,yco+hgt*6+4,6,6,"$",0);
  CreateZone(LstB[num].lbzn1,xco+wdt*4+7,yco+17,4,hgt*6-16,0);
  CreateZone(LstB[num].lbzn2,xco+1,yco+10,wdt*4+2,hgt*6-2,0);
  CreateZone(LstB[num].azn,xco,yco,wdt*4+4,hgt*6+10,0);
  return 1;
  }

void DrawLstB(int num, BYTE all)
  {
  int cnt,xc,yc,wd,ht;
  char ostr[MaxSLen];
  xc=LstB[num].lbx; yc=LstB[num].lby; wd=LstB[num].lbw; ht=LstB[num].lbh;
  if (all)
    {
    if (LstB[num].lbtx[0])
      {
      DBox(xc+1,yc+1,xc+wd*4+3,yc+7,WB1);
      DFrame(xc,yc,xc+wd*4+4,yc+8,WT1);
      SOut(LstB[num].lbtx,xc+2,yc+2,WT1);
      }
    DBox(xc+1,yc+9,xc+wd*4+3,yc+ht*6+9,WB1);
    DFrame(xc,yc+8,xc+wd*4+4,yc+ht*6+10,WT1);
    DFrame(xc+wd*4+6,yc+16,xc+wd*4+12,yc+ht*6+2,WT1);
    DrawIcon(LstB[num].lbic1);
    DrawIcon(LstB[num].lbic2);
    }
  for (cnt=0; cnt<ht; cnt++)
    {
    DBox(xc+1,yc+10+6*cnt,xc+wd*4+3,yc+14+6*cnt,(*LstB[num].lbc==cnt+LstB[num].lbp) ? WG1 : WB1);
    if (LstB[num].lbp+cnt<LstB[num].lbn)
      {
      SCopy(LstB[num].lben+wd*(LstB[num].lbp+cnt),ostr,wd);
      if (LstB[num].lbcl)
	SOut(ostr,xc+2,yc+10+6*cnt,LstB[num].lbcl[LstB[num].lbp+cnt]);
      else
	SOut(ostr,xc+2,yc+10+6*cnt,WT1);
      }
    }
  DBox(xc+wd*4+7,yc+17,xc+wd*4+11,yc+ht*6+1,WB1);
  if (LstB[num].lbn>0)
    DBox(xc+wd*4+7,yc+17+((ht*6-16)*LstB[num].lbp)/LstB[num].lbn,xc+wd*4+11,yc+17+((ht*6-16)*LstB[num].lbp)/LstB[num].lbn+BoundBy((6*ht*ht)/LstB[num].lbn-(16*ht)/LstB[num].lbn,0,(ht*6-16)),WB2);
  }

void CreateLstB(int num, int xco, int yco, int wdt, int hgt, int enn, int pos, int *enc, char *desc, char *enptr, BYTE *lcol, int itrodc)
  {
  if (Inside(num,0,MaxLstB))
    if (SetLstB(num,xco,yco,wdt,hgt,enn,pos,enc,desc,enptr,lcol,itrodc))
      DrawLstB(num,1);
  }

void DestroyLstB(int num)
  {
  if (LstB[num].lbx>=0)
    {
    LstB[num].lbx=-1;
    DestroyIcon(LstB[num].lbic1);
    DestroyIcon(LstB[num].lbic2);
    }
  }

//---------------------------- Text Boxes ------------------------------------

BYTE SetTxtB(int num, int xco, int yco, int wdt, int crs, char *txt)
  {
  int cnt;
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

void DrawTxtB(int num, BYTE all)
  {
  if (all)
    {
    DFrame(TxtB[num].tbx,TxtB[num].tby,TxtB[num].tbx+TxtB[num].tbw*4+2,TxtB[num].tby+9,WB2);
    DBox(TxtB[num].tbx+1,TxtB[num].tby+1,TxtB[num].tbx+TxtB[num].tbw*4+1,TxtB[num].tby+8,WB1);
    }
  SOut(TxtB[num].tbtx,TxtB[num].tbx+2,TxtB[num].tby+2,WT1,WB1);
  if (SLen(TxtB[num].tbtx)<TxtB[num].tbw)
    DBox(TxtB[num].tbx+2+4*SLen(TxtB[num].tbtx),TxtB[num].tby+2,TxtB[num].tbx+TxtB[num].tbw*4+1,TxtB[num].tby+6,WB1);
  DFrame(TxtB[num].tbx+2,TxtB[num].tby+7,TxtB[num].tbx+TxtB[num].tbw*4+1,TxtB[num].tby+7,WB1);
  if (TxtB[num].tbcr>=0)
    DFrame(TxtB[num].tbx+2+4*TxtB[num].tbcr,TxtB[num].tby+7,TxtB[num].tbx+4+4*TxtB[num].tbcr,TxtB[num].tby+7,WB2);
  }

void CreateTxtB(int num, int xco, int yco, int wdt, int crs, char *txt)
  {
  if (Inside(num,0,MaxTxtB))
    if (SetTxtB(num,xco,yco,wdt,crs,txt))
      DrawTxtB(num,1);
  }

void DestroyTxtB(int num)
  {
  if (TxtB[num].tbx>=0)
    TxtB[num].tbx=-1;
  }

void ClearIcons(void)
  {
  int cnt;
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
  char ostr[10];
  mstat.cn=0; mstat.xn=0; mstat.b=Mousebut(); mstat.x=MouseX(); mstat.y=MouseY();
  if (Mousebut()) return mstat;
  do
    {
    mstat.x=MouseX(); mstat.y=MouseY();
    for (ycnt=0; ycnt<9; ycnt++)
      for (xcnt=0; xcnt<9; xcnt++)
	msbk[ycnt*9+xcnt]=GPixF(mstat.x+xcnt-CBAX,mstat.y+ycnt-CBAY);
    DrawMouse(mstat.x,mstat.y);
    while ((MouseX()==mstat.x) && (MouseY()==mstat.y) && (!Mousebut()) && (!kbhit()));
    for (ycnt=0; ycnt<9; ycnt++)
      for (xcnt=0; xcnt<9; xcnt++)
	SPixF(mstat.x+xcnt-CBAX,mstat.y+ycnt-CBAY,msbk[ycnt*9+xcnt]);
    }
  while (!Mousebut() && !kbhit());
  mstat.b=Mousebut();
  if (!mstat.b)
    { mstat.cn=getch(); if (!mstat.cn) mstat.xn=getch(); }
  if (wfm) while (Mousebut());
  return mstat;
  }

BYTE IconHit(int ihn, int ihx, int ihy)
  {
  if (Icon[ihn].icx>=0)
    if (Inside(ihx,Icon[ihn].icx,Icon[ihn].icx+Icon[ihn].icw) && Inside(ihy,Icon[ihn].icy,Icon[ihn].icy+Icon[ihn].ich)) return 1;
  return 0;
  }

int IconIn(int iix, int iiy)
  {
  int cnt;
  for (cnt=0; cnt<MaxIcon; cnt++)
    if (IconHit(cnt,iix,iiy))
      return cnt;
  return -1;
  }

void NextIcDwn(int *cic)
  {
  do
    { (*cic)--; if (*cic<0) *cic=MaxIcon-1; }
  while (!((Icon[*cic].icx>=0) && Icon[*cic].acc));
  }

void NextIcUp(int *cic)
  {
  do
    { (*cic)++; if (*cic>=MaxIcon) *cic=0; }
  while (!((Icon[*cic].icx>=0) && Icon[*cic].acc));
  }

void MarkIcon(int cic)
  {
  DFrame(Icon[cic].icx-1,Icon[cic].icy-1,Icon[cic].icx+Icon[cic].icw+1,Icon[cic].icy+Icon[cic].ich+1,WT1);
  }

void UnmarkIcon(int cic)
  {
  DFrame(Icon[cic].icx-1,Icon[cic].icy-1,Icon[cic].icx+Icon[cic].icw+1,Icon[cic].icy+Icon[cic].ich+1,WG1);
  }

void UnmarkAllTxtB(void)
  {
  int cnt;
  for (cnt=0; cnt<MaxTxtB; cnt++)
    if (TxtB[cnt].tbx>=0)
      DFrame(TxtB[cnt].tbx+2,TxtB[cnt].tby+7,TxtB[cnt].tbx+TxtB[cnt].tbw*4+1,TxtB[cnt].tby+7,WB1);
  }

void NextTxtBUp(int *ct)
  {
  do
    { (*ct)++; if (*ct>=MaxTxtB) *ct=0; }
  while (TxtB[*ct].tbx<0);
  }

int IcIncom(int *cicn, char *ccn, char *xxn)
  {
  COMMAND iinc;
  int rval;
  DefCBA(1);
  if (*cicn!=-1) MarkIcon(*cicn);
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
    if ((iinc.xn==59) && !HelpRunning)
      { Help(); rval=-4; } // return needed, icons have been destroyed
    if (rval==-2) while (Mousebut());
    }
  while (rval==-2);
  return rval;
  }

int EIcIncom(int *defic, void (*excall)()=NULL)
  {
  int rval=-2,trval,cnt;       /// also CurLstB w/ PgUp/PgDn to choose
  char cn,xn;                  /// shift-tab to switch LstBs
  int CurTxtB=-1;
  int dummy=0;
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
	  rval=-2; while (Mousebut());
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
	    DrawLstB(cnt,0); rval=-2; while (Mousebut());
	    }
	  if (LstB[cnt].lbzn2==rval) // Entry Chosen
	    {
	    trval=rval; rval=-2;
	    if ((MouseY()-Icon[trval].icy)/6+LstB[cnt].lbp<LstB[cnt].lbn)
	      if ((LstB[cnt].lbdcri>=0) && (*LstB[cnt].lbc==(MouseY()-Icon[trval].icy)/6+LstB[cnt].lbp))
		rval=LstB[cnt].lbdcri;
	      else
		{ *LstB[cnt].lbc=(MouseY()-Icon[trval].icy)/6+LstB[cnt].lbp; DrawLstB(cnt,0); }
	    while (Mousebut());
	    }
	  if (LstB[cnt].azn==rval) // Access Zone
	    {
	    rval=-2; // CurTxtB has to be set
	    while (Mousebut());
	    }
	  }
      for (cnt=0; cnt<MaxTxtB; cnt++) // TxtB Hit
	if ((TxtB[cnt].tbx>=0) && (TxtB[cnt].tbzn==rval))
	  {
	  CurTxtB=cnt; UnmarkAllTxtB();
	  if (!cn && !xn) TxtB[cnt].tbcr=BoundBy((MouseX()-Icon[rval].icx-2)/4,0,Min(SLen(TxtB[cnt].tbtx),TxtB[cnt].tbw-1));
	  if (TxtB[cnt].tbcr==-1) TxtB[cnt].tbcr=0;
	  DrawTxtB(cnt,0);
	  rval=-2; while (Mousebut());
	  }
      }
    if (rval==-3) // Keyboard Hit for TxtB
      {
      if (CurTxtB>=0)
	{
	if (xn==CRSLF) { TxtB[CurTxtB].tbcr--; rval=-2; }
	if (xn==CRSRT) { TxtB[CurTxtB].tbcr++; rval=-2; }
	if (xn==BEGIN) { TxtB[CurTxtB].tbcr=0; rval=-2; }
	if (xn==TOEND) { TxtB[CurTxtB].tbcr=1000; rval=-2; }
	if (xn==DELET) { if (TxtB[CurTxtB].tbcr<SLen(TxtB[CurTxtB].tbtx)) SCopyB(TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr+1,TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr); rval=-2; }
	if (cn==8) { if (TxtB[CurTxtB].tbcr>0) { SCopyB(TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr,TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr-1); TxtB[CurTxtB].tbcr--; } rval=-2; }
	if (cn==9) { UnmarkAllTxtB(); NextTxtBUp(&CurTxtB); rval=-2; }
	if ((rval==-3) && (cn)) if (SLen(TxtB[CurTxtB].tbtx)<TxtB[CurTxtB].tbw)
	  { SCopyB(TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr,TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr+1); *(TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr)=cn; TxtB[CurTxtB].tbcr++; rval=-2; }
	if (rval==-2) { TxtB[CurTxtB].tbcr=BoundBy(TxtB[CurTxtB].tbcr,0,Min(SLen(TxtB[CurTxtB].tbtx),TxtB[CurTxtB].tbw-1)); DrawTxtB(CurTxtB,0); }
	}
      rval=-2;
      }
    while (Mousebut()); for (cnt=0; cnt<MaxIcon; cnt++) ReleaseIcon(cnt);
    if (excall) excall();
    }
  while (rval==-2);
  return rval;
  }

AICOM AIcIncom(BYTE mdef=1)
  {
  AICOM rval;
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
	if (rval.com.b==1) { rval.icn=-2; while (Mousebut()); }
	}
      else
	{
	if (Icon[rval.icn].ictx[0]) { PressIcon(rval.icn); while (Mousebut()); ReleaseIcon(rval.icn); }
	rval.com.x-=Icon[rval.icn].icx; rval.com.y-=Icon[rval.icn].icy;
	}
      }
    }
  while (rval.icn==-2);
  return rval;
  }

//-------------------------- Instant Windows ---------------------------------

int FormAlert(char *lbuf, char *ibuf, int idef)
  {
  char lntx[10][80],ictx[3][10],*sptr;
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

int FormMenu(char *lbuf, char *ibuf, int idef)
  {
  char ictx[10][MaxIctx+1],*sptr;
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

void Message(char *mstx)
  {
  FormAlert(mstx,ButtonText[Language][0],0);
  }

BYTE Confirm(char *cftx)
  {
  if (FormAlert(cftx,ButtonText[Language][1],0)==0) return 1;
  return 0;
  }

BYTE Decision(char *dctx)
  {
  if (FormAlert(dctx,ButtonText[Language][2],0)==0) return 1;
  return 0;
  }

BYTE LineInput(char *desc, char *txt, int len)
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

void LineInput2(char *desc, char *txt, int len)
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

void CreatePBox(BYTE opge, char *mesg)
  {
  LPage(opge);
  DrawWindow(55,85,265,110);
  SOut(mesg,60,90,WT1);
  DFrame(60,100,260,105,WT1);
  DBox(61,101,259,104,WB1);
  }

void UpdatePBox(BYTE opge, int pcnt)
  {
  char ostr[10];
  LPage(opge);
  pcnt=BoundBy(pcnt,0,100);
  sprintf(ostr,"%3d%%",pcnt);
  SOut(ostr,260,90,WT1,WG1,2);
  DBox(61,101,Min(61+pcnt*2,259),104,CRD);
  }

void DefColors(void)
  {
  static BYTE defc[16][3]={0, 0, 0, 57,57,57,24,24,24,42,42,42,
			   40,40,40, 4, 4, 4,30, 0, 0,63,63,63,
			   12,12,12,12,12,12,63, 0, 0, 0,45, 0,
			   0, 0, 36,50,45,10, 0,35,63,63,63,63};
  SetDAC(0,16,defc);
  }

void EmMessage(char *emtxt)
  {
  LPage(0); PPage(0); DefColors();
  Message(emtxt);
  }

BYTE CheckLanguage(void)
  {
  return Language;
  }

void SetLanguage(BYTE nlang)
  {
  Language=nlang;
  }

//--------------------------- File Select ------------------------------------

const int MaxEntry=256;

BYTE DTAFirstEntry(char *path, BYTE atr)
  {
  union REGS Regs;
  struct SREGS SRegs;
  Regs.h.ah=0x4E;
  Regs.x.cx=atr;
  SRegs.ds=FP_SEG(path);
  Regs.x.dx=FP_OFF(path);
  intdosx(&Regs,&Regs,&SRegs);
  return !Regs.x.cflag;
  }

BYTE DTANextEntry(void)
  {
  union REGS Regs;
  Regs.h.ah=0x4F;
  intdos(&Regs,&Regs);
  return !Regs.x.cflag;
  }

void DTASet(DTAENTRYTYPE *dptr)
  {
  union REGS Regs;
  struct SREGS SRegs;
  Regs.h.ah=0x1A;
  SRegs.ds=FP_SEG(dptr);
  Regs.x.dx=FP_OFF(dptr);
  intdosx(&Regs,&Regs,&SRegs);
  }

char *GeneralPath(char *path) // old one
  {
  char *strcnt,*ptlb,*sptr;
  char tstr[256];
  BYTE bis=0;
  int cnt;
  for (sptr=path; *sptr; sptr++) if (*sptr==92) bis=1;
  if (!bis) { SCopy("*.*",path,3); return path; }
  for (strcnt=path; *strcnt; strcnt++) if (*strcnt==92) ptlb=strcnt;
  for (cnt=0; (path+cnt<=ptlb); cnt++) tstr[cnt]=path[cnt];
  SCopy("*.*",tstr+cnt,3); SCopy(tstr,path,255);
  return path;
  }

BYTE DiskReadOK(char *path)
  {
  union REGS regs;
  struct SREGS sregs;
  BYTE *buf;
  int cnt,drive;
  drive=path[0]-65; if (drive>=32) drive-=32;
  if (drive>1) return 1; // floppies are tested only
  if (!DOSAllocmem(&buf,512)) return 1; // no test if no buffer (no failsafe)
  for (cnt=0; cnt<6; cnt++) // read sector (6 attempts)
    {
    regs.x.ax=0x0201;      // read sector 1
    regs.x.cx=0x0001;      // cylinder 0, sector 1
    regs.x.dx=drive;       // head 0 and drive
    regs.x.bx=FP_OFF(buf); // buffer address
    sregs.es=FP_SEG(buf);
    int86x(0x13,&regs,&regs,&sregs);
    if (regs.x.ax==0x0001) break; // reading successfull
    }
  DOSFreemem(&buf);
  if (cnt==6) return 0; // failed
  return 1; // ok
  }

BYTE SearchPath(char *path, BYTE attr, BYTE *lbuf, BYTE *lcol, BYTE ewdt, int mxen, int &noen)
  {
  DTAENTRYTYPE dtaen;
  char path2[256];
  if (!DiskReadOK(path)) return 0;
  SCopy(path,path2,255);
  noen=0;
  DTASet(&dtaen);
  if (DTAFirstEntry(GeneralPath(path2),31))
    do
      if (dtaen.attr & 16)
	{
	SCopy(dtaen.name,lbuf+ewdt*noen,32);
	lcol[noen]=CBL;
	noen++;
	}
    while (DTANextEntry() && (noen<mxen));
  if (noen>=mxen) return 1;
  if (DTAFirstEntry(path,attr))
    do
      if (!(dtaen.attr & 16))
	{
	SCopy(dtaen.name,lbuf+ewdt*noen,32);
	lcol[noen]=WT1;
	if (dtaen.attr & 1)  lcol[noen]=CGN;
	if (dtaen.attr & 2)  lcol[noen]=CLB;
	if (dtaen.attr & 4)  lcol[noen]=CRD;
	if (dtaen.attr & 8)  lcol[noen]=CYL;
	noen++;
	}
    while (DTANextEntry() && (noen<mxen));
  return 1;
  }

void FSClearUpPath(char *path) // old one
  {
  char tstr[256];
  char *strptr;
  int tstrptr=0;
  BYTE cwb=0;
  for (strptr=path; *strptr; strptr++);
  for (strptr--; strptr>=path; strptr--)
    {
    if (*strptr==92)
      {
      if (cwb>0) cwb--;
      if (strptr-1>=path) if (*(strptr-1)=='.')
	{
	cwb++;
	if (strptr-2>=path) if (*(strptr-2)=='.')
	  cwb++;
	}
      }
    if (cwb==0) { tstr[tstrptr]=*strptr; tstrptr++; }
    }
  for (tstrptr--, strptr=path; tstrptr>=0; tstrptr--, strptr++)
    *strptr=tstr[tstrptr];
  *strptr=0;
  }

void FSChangePath(char *path, char *npath) // old one
  {
  char tstr[256],tstr2[256];
  int cnt,ptlb=-1;
  for (cnt=0; path[cnt]; cnt++) if (path[cnt]==92) ptlb=cnt;
  for (cnt=0; cnt<=ptlb; cnt++) tstr[cnt]=path[cnt];
  tstr[cnt]=0;
  sprintf(tstr2,"%s%s\\",tstr,npath);
  for (cnt=0; path[cnt+ptlb+1]; cnt++) tstr[cnt]=path[cnt+ptlb+1];
  tstr[cnt]=0;
  sprintf(path,"%s%s",tstr2,tstr);
  FSClearUpPath(path);
  }

void AddPath(char *filen, char *pathn) // old one
  {
  char tstr[256],tstr2[256];
  int cnt,ptlb=-1;
  for (cnt=0; pathn[cnt]; cnt++) if (pathn[cnt]==92) ptlb=cnt;
  for (cnt=0; cnt<=ptlb; cnt++) tstr[cnt]=pathn[cnt]; tstr[cnt]=0;
  sprintf(tstr2,"%s%s",tstr,filen); sprintf(filen,"%s",tstr2);
  }

void EnforceExtension(char *fname, char *xtn) // Period is to be part of xtn
  {
  while (*fname && (*fname!=46)) fname++;
  SCopy(xtn,fname,4);
  }

void AddExtension(char *fname, char *xtn)
  {
  char *sptr=fname; BYTE perds=0;
  while (*sptr) { if (*sptr=='.') perds++; sptr++; }
  if (!perds) EnforceExtension(fname,xtn);
  }

void GetFileName(char *fstr, char *tstr)
  {
  char *lstb=fstr;
  *tstr=0;
  while (*fstr) { if (*fstr==92) lstb=fstr+1; fstr++; }
  if (*lstb) SCopy(lstb,tstr,13);
  }

void GetFileName2(char *fstr, char *tstr)
  {
  char *lstb=fstr;
  *tstr=0;
  while (*fstr) { if (*fstr==92) lstb=fstr+1; fstr++; }
  if (*lstb) SCopy(lstb,tstr,8);
  for (lstb=tstr; *lstb; lstb++) if (*lstb==46) *lstb=0;
  }

BYTE FileSelect(char *msg, char *pth, char *fle) // Will not work with
  {                                              // DOSAllocmem-Applications
  BYTE *lstbuf,*lstcol;
  if (!(lstbuf=new BYTE [MaxEntry*32])) { Message(Language ? "Nicht genug Speicher" : "Insufficient memory"); return 0; }
  if (!(lstcol=new BYTE [MaxEntry])) { delete [] lstbuf; Message(Language ? "Nicht genug Speicher" : "Insufficient memory"); return 0; }
  int lbenc,enf;
  int inc,idef=1;
  char ostr[100];
  BYTE rval;
  do
    {
    lbenc=-1;
    while (!SearchPath(pth,31,lstbuf,lstcol,32,MaxEntry,enf))
      LineInput2("Drive error. Path invalid. Enter new path:",pth,48);
    ClearIcons();
    DrawWindowT(60,50,260,147,msg);
    SOut("SVI FS1 2.1",207,122,WT1);
    CreateIcon(0,207,86,50,Language ? "Suchen" : "Search Path");
    CreateIcon(1,207,129,50,ButtonText[Language][0]);
    CreateIcon(2,207,138,50,ButtonText[Language][3]);
    sprintf(ostr,"%d %s",enf,Language ? "Dateien gefunden" : "files found");
    CreateLstB(0,63,74,32,10,enf,0,&lbenc,ostr,lstbuf,lstcol,10);
    CreateTxtB(0,63,62,48,-1,pth);
    CreateTxtB(1,207,74,12,SLen(fle),fle); // keep tbcr + CurTxtB in mind ??!!??
    inc=EIcIncom(&idef);
    if ((inc==1) && !fle[0] && (lbenc!=-1)) inc=10;
    if (inc==10)
      if (lstcol[lbenc]==CBL) FSChangePath(pth,lstbuf+32*lbenc);
      else { SCopy(lstbuf+32*lbenc,fle,12); inc=1; }
    if (inc==-4) inc=0;
    }
  while (!((inc<0) || Inside(inc,1,2)));
  if ((inc==1) && fle[0]) { AddPath(fle,pth); rval=1; }
  else { fle[0]=0; rval=0; }
  delete [] lstbuf; delete [] lstcol;
  return rval;
  }

BYTE FileSelect2(char *msg, char *pth, char *fle, char *tplist, int tpnum, int *curtp)
  {
  BYTE *lstbuf,*lstcol;
  if (!(lstbuf=new BYTE [MaxEntry*32])) { Message(Language ? "Nicht genug Speicher" : "Insufficient memory"); return 0; }
  if (!(lstcol=new BYTE [MaxEntry])) { delete [] lstbuf; Message(Language ? "Nicht genug Speicher" : "Insufficient memory"); return 0; }
  int lbenc,enf,tpenc=*curtp;
  int inc,idef=1;
  char ostr[100];
  BYTE rval;
  do
    {
    lbenc=-1;
    while (!SearchPath(pth,31,lstbuf,lstcol,32,MaxEntry,enf))
      LineInput2("Drive error. Path invalid. Enter new path:",pth,48);
    ClearIcons();
    DrawWindowT(60,30,260,158,msg);
    SOut("SVI FS2 1.1",207,102,WT1);
    CreateIcon(0,207,66,50,Language ? "Suchen" : "Search Path");
    CreateIcon(1,207,109,50,ButtonText[Language][0]);
    CreateIcon(2,207,118,50,ButtonText[Language][3]);
    sprintf(ostr,"%d %s",enf,Language ? "Dateien gefunden" : "files found");
    CreateLstB(0,63,54,32,10,enf,0,&lbenc,ostr,lstbuf,lstcol,20);
    CreateLstB(1,63,127,45,3,tpnum,0,&tpenc,Language ? "Dateiformat" : "File Format",tplist,0,21);
    CreateTxtB(0,63,42,48,-1,pth);
    CreateTxtB(1,207,54,12,SLen(fle),fle);
    inc=EIcIncom(&idef);
    if (inc==-1) inc=2;
    if ((inc==1) && !fle[0] && (lbenc!=-1)) inc=20;
    if (inc==20)
      if (lstcol[lbenc]==CBL) FSChangePath(pth,lstbuf+32*lbenc);
      else { SCopy(lstbuf+32*lbenc,fle,12); inc=1; }
    if (inc==21)
      {
      *curtp=tpenc;
      ostr[0]='.'; SCopy(tplist+45*(*curtp),ostr+1,3);
      EnforceExtension(pth,ostr);
      }
    }
  while (!Inside(inc,1,2));
  if ((inc==1) && fle[0]) { AddPath(fle,pth); rval=1; }
  else { fle[0]=0; rval=0; }
  delete [] lstbuf; delete [] lstcol;
  return rval;
  }

void GetPath(char *pth) // returned path never ends on a backslash
  {
  union REGS Regs;
  struct SREGS SRegs;
  char tstr[256];
  BYTE cdrv;
  Regs.h.ah=0x19;
  intdos(&Regs,&Regs);
  cdrv=Regs.h.al;
  Regs.h.ah=0x47;
  Regs.h.dl=cdrv+1;
  SRegs.ds=FP_SEG(tstr);
  Regs.x.si=FP_OFF(tstr);
  intdosx(&Regs,&Regs,&SRegs);
  if (Regs.x.cflag) { pth[0]=0; return; }
  if (tstr[0]) sprintf(pth,"%c:\\%s",cdrv+65,tstr);
  else sprintf(pth,"%c:",cdrv+65);
  }

//-------------------------- SVI HELP System 1.0 -----------------------------

const int MaxHLinkLen=30;

typedef struct HLINK { int start,end;
		       char link[MaxHLinkLen+1];
		       HLINK *next;
		     };

char *HelpIndex="#NO INDEX",*HPrgName;
BYTE HelpOK=0;
FILE *HelpFile;

/*void Decode(int &fchr)
  {
  if (fchr!=EOF) { fchr-=111; if (fchr<0) fchr+=255; }
  }*/

BYTE SearchFile(FILE *file, char *index)
  {
  int fchr,cntok,needok,inptr,loops=0;
  long lpos;
  BYTE exok=0;
  needok=SLen(index); cntok=inptr=0;
  do
    {
    fchr=fgetc(file);
    if (fchr==EOF) { rewind(file); fchr=fgetc(file); loops++; if (loops>=2) exok=2; }
    if (fchr==index[inptr])
      { cntok++; inptr++; if (cntok==needok) exok=1; }
    else
      { cntok=inptr=0; }
    }
  while (!exok);
  if (exok==1) // index found
    {							// v v ??
//    fchr=fgetc(file); if (fchr==EOF) rewind(file); // Advance one, assumably
    fchr=fgetc(file); if (fchr==EOF) rewind(file); // Advance one, assumably
    return 1;                                      // next line (jump 0x0A)
    }
  return 0;
  }

HLINK *NewHLink(HLINK *fhlink)
  {
  HLINK *rval;
  if (!(rval=new HLINK)) return 0;
  //if (!DOSAllocmem(&((BYTE*)rval),sizeof(HLINK))) return 0; // DOSAllocmem ver
  rval->next=fhlink;
  return rval;
  }

void ClearHLinks(HLINK *fhlink)
  {
  HLINK *nxtl;
  while (fhlink)
    {
    nxtl=fhlink->next;
    delete fhlink;
    //DOSFreemem(&((BYTE*)fhlink));
    fhlink=nxtl;
    }
  }

void Help(void)
  {
  int cic=0,fchr,tox,toy,clsptr;
  BYTE exok;
  HLINK *fhlink,*clink;
  char cindex[MaxHLinkLen],lindex[MaxHLinkLen],tindex[MaxHLinkLen];
  if (!HelpOK) { Message("Help not available|due to errors"); return; }
  HelpRunning=1;
  SCopy(HelpIndex,cindex,MaxHLinkLen);
  SCopy("#NO INDEX",lindex,MaxHLinkLen);
  DrawWindow(15,26,305,174);
  SOut("SVI Help 1.0",20,30,WT1);
  SOut(HPrgName,300,30,WT1,-1,2);
  DFrame(20,37,300,160,WB2);
  do
    {
    fhlink=clink=0;
    Capitalize(cindex);
    DBox(21,38,299,159,WB1);
    SOut(cindex+1,22,39,WT1);
    DFrame(21,45,299,45,WB2);
    if (!SearchFile(HelpFile,cindex))
      SOut("Index not found in help file.",22,47,WT1);
    else
      {
      tox=toy=0;
      fchr=fgetc(HelpFile);
      while ((fchr!=EOF) && (fchr!='#') && (tox+toy*69<69*18))
	{
	switch (fchr)
	  {
	  case 0x0A: // Line feed
	    tox=0; toy++;
	    break;
	  case 0xE2: // HLink on/off
	    if (clink)
	      { clink->end=tox-1+toy*69; clink->link[clsptr]=0; clink=0; }
	    else
	      {
	      if (!(clink=NewHLink(fhlink)))
		{ Message("Insufficient memory for HLinks|Help aborted"); ClearHLinks(fhlink); return; }
	      fhlink=clink;
	      clink->start=tox+toy*69;
	      clink->link[0]='#'; clsptr=1;
	      }
	    break;
	  default:   // Char out
	    if (tox>68) { tox=0; toy++; }
	    COut((char)fchr,22+4*tox,47+6*toy,(clink) ? CRD : WT1,-1);
	    if (clink)
	      if (clsptr<MaxHLinkLen) clink->link[clsptr++]=fchr;
	    tox++;
	    break;
	  }
	fchr=fgetc(HelpFile);
	}
      if (fchr==EOF) rewind(HelpFile);
      if (clink) { clink->end=tox-1+toy*69; clink->link[clsptr]=0; clink=0; }
      }
    ClearIcons();
    CreateIcon(0,240,164,59,"Exit");
    CreateZone(1,22,47,274,106,0);
    CreateIcon(2,20,164,60,"Previous");
    CreateIcon(3,83,164,60,"Contents");

    do
      {
      exok=2;
      switch (EIcIncom(&cic))
	{
	case -1: case 0: exok=1; break;
	case  1:
	  tox=BoundBy((MouseX()-22)/4,0,68)+69*BoundBy((MouseY()-47)/6,0,17);
	  clink=fhlink;
	  while (clink)
	    {
	    if (Inside(tox,clink->start,clink->end))
	      {
	      SCopy(cindex,lindex,MaxHLinkLen);
	      SCopy(clink->link,cindex,MaxHLinkLen);
	      exok=0;
	      }
	    clink=clink->next;
	    }
	  break;
	case 2:
	  SCopy(cindex,tindex,MaxHLinkLen);
	  SCopy(lindex,cindex,MaxHLinkLen);
	  SCopy(tindex,lindex,MaxHLinkLen);
	  exok=0;
	  break;
	case 3:
	  SCopy(cindex,lindex,MaxHLinkLen);
	  SCopy("#CONTENTS",cindex,MaxHLinkLen);
	  exok=0;
	  break;
	}
      }
    while (exok==2);
    ClearHLinks(fhlink);
    }
  while (!exok);
  HelpRunning=0;
  }

BYTE InitHelp(char *prgname, char *fname)
  {
  if (!(HelpFile=fopen(fname,"r"))) return 0;
  HelpOK=1;
  HPrgName=prgname;
  return 1;
  }

void DeInitHelp(void)
  {
  if (HelpOK) fclose(HelpFile);
  }

//---------------------- Initialization Functions ----------------------------

BYTE imsgl=0;

void IMsgOut(char *msgt)
  {
  LPage(0);
  SOut(msgt,0,6*imsgl,2);
  imsgl++;
  }

BYTE InitSVI(char *prgname, char *hfname, BYTE lang=0) // 0 English 1 German
  {
  if (!IsVGA()) return 0;
  InitVGA();
  LPage(0); PPage(0); ClPage();
  DefColors();
  DefCBA(1);
  SetLanguage(lang);
  IMsgOut("SVI 1.7");
  IMsgOut(prgname);
  if (!InitHelp(prgname,hfname)) IMsgOut("Hyperhelp not available");
  if (!InitMouse()) IMsgOut("Mouse not available");
  return 1;
  }

void CloseSVI(void)
  {
  DeInitHelp();
  CloseVGA();
  }

//-------------------------- End of SVI Code ---------------------------------
