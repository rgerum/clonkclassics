/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Windows, icons, flags, value boxes and text input (from VGAICON.H, in
   the 1994 version with the API that CLONK.CPP and SETUP.CPP expect). */

#include "platform.h"

//---------------------------- Constants ------------------------------------

const int MaxIctx=50;
const int MaxIcon=100;
const int MaxFlag=20;
const int MaxValB=20;
const int MaxTxtB=10;

const BYTE CRSUP=72, CRSDN=80, CRSLF=75, CRSRT=77, BEGIN=71, TOEND=79, DELET=83;

//-------------------------- Type Definitions -------------------------------

typedef struct { int icx,icy,icw,ich; char ictx[MaxIctx]; BYTE icac; } ICONTYPE;
typedef struct { int fbx,fby; BYTE *fbval; int fbic; } FLAGTYPE;
typedef struct { int vbx,vby,vbr1,vbr2,vbst; int *vbval; char vbtx[MaxIctx]; int vbic1,vbic2; } VALBTYPE;
typedef struct { int tbx,tby,tbw,tbcr,tbzn; char *tbtx; } TXTBTYPE;

//------------------------- Global Variables --------------------------------

BYTE WB1=1,WB2=2,WG1=3,WG2=4,WT1=5,WT2=6,MC1=7,MC2=8,WS1=9;

static ICONTYPE Icon[MaxIcon];
static FLAGTYPE Flag[MaxFlag];
static VALBTYPE ValB[MaxValB];
static TXTBTYPE TxtB[MaxTxtB];

static BYTE CBA[8];   // Mouse cursor shape
static BYTE CBAX,CBAY; // Mouse cursor hot spot

static void InitIcons(void)
  {
  static bool done=false;
  if (done) return;
  for (auto &icn : Icon) icn.icx=-1;
  for (auto &flg : Flag) flg.fbx=-1;
  for (auto &vlb : ValB) vlb.vbx=-1;
  for (auto &txb : TxtB) txb.tbx=-1;
  done=true;
  }

//--------------------------- Mouse Cursor ----------------------------------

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
  int lcnt,bcnt;
  cnum=BoundBy(cnum,0,8);
  for (lcnt=0; lcnt<8; lcnt++)
    {
    CBA[lcnt]=0;
    const char *line=def[8*cnum+lcnt];
    for (bcnt=0; bcnt<8; bcnt++)
      {
      CBA[lcnt]<<=1;
      if (line[bcnt]!=32) CBA[lcnt]|=1;
      }
    }
  CBAX=3; CBAY=3;
  switch (cnum)
    {
    case 1: case 5: CBAX=0; CBAY=0; break;
    case 2: case 6: case 7: CBAX=2; CBAY=2; break;
    }
  }

static void DrawMouse(int dmx, int dmy)
  {
  int lcnt,bcnt;
  BYTE linebuf;
  for (lcnt=0; lcnt<8; lcnt++)
    {
    linebuf=CBA[lcnt];
    for (bcnt=0; bcnt<8; bcnt++)
      {
      if (linebuf & 128)
        {
        DLSPixF(dmx+bcnt-CBAX+1,dmy+lcnt-CBAY+1,MC2);
        DLSPixF(dmx+bcnt-CBAX,dmy+lcnt-CBAY,MC1);
        }
      linebuf<<=1;
      }
    }
  }

//--------------------------- Icon Functions --------------------------------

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
  DLSOutF(tx,(x1+x2)/2,y1+3,WT1,0,1);
  DLLineF((x1+x2)/2-DLSLen(tx)*2,y1+9,(x1+x2)/2+DLSLen(tx)*2-2,y1+9,WT1);
  }

static void DrawIcon(int nm)
  {
  ICONTYPE &icn=Icon[nm];
  if (!icn.ictx[0]) return;
  DLBoxF(icn.icx,icn.icy,icn.icx+icn.icw,icn.icy+6,icn.icac ? WG2 : WG1);
  DLFrameF(icn.icx,icn.icy,icn.icx+icn.icw,icn.icy+icn.ich,icn.icac ? WB1 : WB2);
  DLLineF(icn.icx,icn.icy+6,icn.icx,icn.icy,icn.icac ? WB2 : WB1);
  DLLineF(icn.icx,icn.icy,icn.icx+icn.icw,icn.icy,icn.icac ? WB2 : WB1);
  DLSOutF(icn.ictx,icn.icx+icn.icw/2+1,icn.icy+1,icn.icac ? WT2 : WT1,0,1);
  }

static BYTE SetIcon(int num, int xco, int yco, int width, int hgt, const char *text, BYTE actv)
  {
  InitIcons();
  if (Icon[num].icx>=0) return 0;
  Icon[num].icx=xco; Icon[num].icy=yco;
  Icon[num].icw=width; Icon[num].ich=hgt;
  Icon[num].icac=actv;
  DLSCopy(text,Icon[num].ictx,MaxIctx-1);
  return 1;
  }

void CreateIcon(int num, int xco, int yco, int width, const char *text, BYTE actv)
  {
  if (Inside(num,0,MaxIcon-1))
    if (SetIcon(num,xco,yco,width,6,text,actv))
      DrawIcon(num);
  }

static int FreeIcon(int except=-1)
  {
  for (int cnt=0; cnt<MaxIcon; cnt++)
    if ((Icon[cnt].icx<0) && (cnt!=except)) return cnt;
  return -1;
  }

static void DrawFlag(int num)
  {
  FLAGTYPE &flg=Flag[num];
  DLFrameF(flg.fbx,flg.fby,flg.fbx+6,flg.fby+6,WT1);
  DLBoxF(flg.fbx+1,flg.fby+1,flg.fbx+5,flg.fby+5,WG1);
  if (*flg.fbval)
    {
    DLLineF(flg.fbx,flg.fby,flg.fbx+6,flg.fby+6,WT1);
    DLLineF(flg.fbx+6,flg.fby,flg.fbx,flg.fby+6,WT1);
    }
  DrawIcon(flg.fbic);
  }

void CreateFlag(int num, int xco, int yco, BYTE *val, int icw, const char *ictx)
  {
  InitIcons();
  if (!Inside(num,0,MaxFlag-1) || (Flag[num].fbx>=0)) return;
  int icn=FreeIcon();
  if (icn<0) return;
  Flag[num].fbx=xco; Flag[num].fby=yco; Flag[num].fbval=val; Flag[num].fbic=icn;
  SetIcon(icn,xco+8,yco,icw,6,ictx,0);
  DrawFlag(num);
  }

// The surviving VGAICON.H is a later version whose value boxes are 23
// pixels high, but CLONK.CPP and SETUP.CPP place them 18-20 pixels apart.
// This compact layout (label, then the value with its arrows to the right)
// fits the spacing used by the game.
static void DrawValB(int num)
  {
  char ostr[100];
  VALBTYPE &vlb=ValB[num];
  DLSOut(vlb.vbtx,vlb.vbx,vlb.vby,WT1,0);
  DLFrameF(vlb.vbx,vlb.vby+6,vlb.vbx+27,vlb.vby+14,WB2);
  DLBoxF(vlb.vbx+1,vlb.vby+7,vlb.vbx+26,vlb.vby+13,WB1);
  snprintf(ostr,sizeof(ostr),"%d",*vlb.vbval);
  DLSOutF(ostr,vlb.vbx+25,vlb.vby+8,WT1,0,2);
  DrawIcon(vlb.vbic1);
  DrawIcon(vlb.vbic2);
  }

void CreateValB(int num, int xco, int yco, int rg1, int rg2, int stp, int *val, const char *tx)
  {
  InitIcons();
  if (!Inside(num,0,MaxValB-1) || (ValB[num].vbx>=0)) return;
  int ic1=FreeIcon(), ic2=FreeIcon(ic1);
  if ((ic1<0) || (ic2<0)) return;
  VALBTYPE &vlb=ValB[num];
  vlb.vbx=xco; vlb.vby=yco;
  vlb.vbr1=rg1; vlb.vbr2=rg2; vlb.vbst=stp;
  vlb.vbval=val; vlb.vbic1=ic1; vlb.vbic2=ic2;
  DLSCopy(tx,vlb.vbtx,MaxIctx-1);
  SetIcon(ic1,xco+30,yco+7,6,6,"#",0); // "#" and "$" are the arrow glyphs
  SetIcon(ic2,xco+38,yco+7,6,6,"$",0);
  DrawValB(num);
  }

static void CreateTxtB(int num, int xco, int yco, int wdt, int crs, char *txt)
  {
  InitIcons();
  if (!Inside(num,0,MaxTxtB-1) || (TxtB[num].tbx>=0)) return;
  int zone=FreeIcon();
  if (zone<0) return;
  TxtB[num].tbx=xco; TxtB[num].tby=yco;
  TxtB[num].tbw=wdt; TxtB[num].tbcr=crs;
  TxtB[num].tbtx=txt; TxtB[num].tbzn=zone;
  SetIcon(zone,xco,yco,wdt*4+3,9,"",0);
  }

static void DrawTxtB(int num, BYTE all)
  {
  TXTBTYPE &txb=TxtB[num];
  BYTE tscol=SolidCol;
  if (all)
    {
    DLFrameF(txb.tbx,txb.tby,txb.tbx+txb.tbw*4+2,txb.tby+9,WB2);
    DLBoxF(txb.tbx+1,txb.tby+1,txb.tbx+txb.tbw*4+1,txb.tby+8,WB1);
    }
  SolidCol=WB1;
  DLSOut(txb.tbtx,txb.tbx+2,txb.tby+2,WT1,1);
  if (DLSLen(txb.tbtx)<txb.tbw)
    DLBoxF(txb.tbx+2+4*DLSLen(txb.tbtx),txb.tby+2,txb.tbx+txb.tbw*4+1,txb.tby+6,WB1);
  DLFrameF(txb.tbx+2,txb.tby+7,txb.tbx+txb.tbw*4+1,txb.tby+7,WB1);
  if (txb.tbcr>=0)
    DLFrameF(txb.tbx+2+4*txb.tbcr,txb.tby+7,txb.tbx+4+4*txb.tbcr,txb.tby+7,WB2);
  SolidCol=tscol;
  }

void ClearIcons(void)
  {
  InitIcons();
  for (auto &icn : Icon) icn.icx=-1;
  for (auto &flg : Flag) flg.fbx=-1;
  for (auto &vlb : ValB) vlb.vbx=-1;
  for (auto &txb : TxtB) txb.tbx=-1;
  }

//--------------------------- User Interface --------------------------------

// Wait for a mouse click or a key press, showing the mouse cursor.
COMMAND InCom(BYTE wfm)
  {
  BYTE msbk[81];
  COMMAND mstat;
  int xcnt,ycnt;
  BYTE but=0;
  mstat.cn=0; mstat.xn=0;
  do
    {
    mstat.x=MouseX(); mstat.y=MouseY();
    for (ycnt=0; ycnt<9; ycnt++)
      for (xcnt=0; xcnt<9; xcnt++)
        msbk[ycnt*9+xcnt]=DLGPixF(mstat.x+xcnt-CBAX,mstat.y+ycnt-CBAY);
    DrawMouse(mstat.x,mstat.y);
    while ((MouseX()==mstat.x) && (MouseY()==mstat.y) && !(but=Mousebut()) && !kbhit())
      DLIdle();
    for (ycnt=0; ycnt<9; ycnt++)
      for (xcnt=0; xcnt<9; xcnt++)
        DLSPixF(mstat.x+xcnt-CBAX,mstat.y+ycnt-CBAY,msbk[ycnt*9+xcnt]);
    }
  while (!but && !kbhit());
  mstat.b=but;
  if (!mstat.b)
    { mstat.cn=getch(); if (!mstat.cn) mstat.xn=getch(); }
  if (wfm) while (Mousebut()) DLIdle();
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
  for (int cnt=0; cnt<MaxIcon; cnt++)
    if (IconHit(cnt,iix,iiy))
      return cnt;
  return -1;
  }

static BYTE Selectable(int cic)
  {
  return (Icon[cic].icx>=0) && Icon[cic].ictx[0];
  }

static void NextIcDwn(int *cic)
  {
  int start=*cic;
  do { (*cic)--; if (*cic<0) *cic=MaxIcon-1; }
  while (!Selectable(*cic) && (*cic!=start));
  }

static void NextIcUp(int *cic)
  {
  int start=*cic;
  do { (*cic)++; if (*cic>=MaxIcon) *cic=0; }
  while (!Selectable(*cic) && (*cic!=start));
  }

static void MarkIcon(int cic, BYTE col)
  {
  DLFrameF(Icon[cic].icx-1,Icon[cic].icy-1,Icon[cic].icx+Icon[cic].icw+1,Icon[cic].icy+Icon[cic].ich+1,col);
  }

// Returns the icon that was clicked (or chosen with cursor keys and
// Enter), -1 for Escape, -3 for any other key.
static int IcIncomX(int *cicn, char *ccn, char *xxn)
  {
  COMMAND iinc;
  int rval;
  DefCBA(1);
  if (*cicn!=-1) MarkIcon(*cicn,WT1);
  do
    {
    rval=-3;
    iinc=InCom(0); *ccn=iinc.cn; *xxn=iinc.xn;
    if (iinc.b & 1)
      {
      rval=IconIn(iinc.x,iinc.y); if (rval==-1) rval=-2;
      if (rval>=0)
        {
        Icon[rval].icac=1; DrawIcon(rval);
        while (Mousebut()) DLIdle();
        Icon[rval].icac=0; DrawIcon(rval);
        }
      }
    else if (iinc.b) rval=-2;
    if (iinc.cn==27) rval=-1;
    if (iinc.cn==13) rval=*cicn; // without a default icon Enter closes like Escape
    if ((iinc.xn==CRSUP) && (*cicn!=-1))
      { MarkIcon(*cicn,WG1); NextIcDwn(cicn); MarkIcon(*cicn,WT1); rval=-2; }
    if ((iinc.xn==CRSDN) && (*cicn!=-1))
      { MarkIcon(*cicn,WG1); NextIcUp(cicn); MarkIcon(*cicn,WT1); rval=-2; }
    while (Mousebut()) DLIdle();
    }
  while (rval==-2);
  return rval;
  }

int IcIncom(int defic)
  {
  char cn,xn;
  int rval;
  do rval=IcIncomX(&defic,&cn,&xn);
  while (rval==-3);
  return rval;
  }

int EIcIncom(int defic)
  {
  int rval,cnt;
  char cn,xn;
  int CurTxtB=-1;
  if (TxtB[0].tbx>=0) { CurTxtB=0; DrawTxtB(CurTxtB,1); }
  do
    {
    cn=xn=1;
    rval=IcIncomX(&defic,&cn,&xn);
    if (rval>=0)
      {
      for (cnt=0; cnt<MaxFlag; cnt++) // Flag hit
        if ((Flag[cnt].fbx>=0) && (Flag[cnt].fbic==rval))
          {
          *Flag[cnt].fbval=!*Flag[cnt].fbval;
          DrawFlag(cnt);
          rval=-2;
          }
      for (cnt=0; cnt<MaxValB; cnt++) // Value box hit
        if (ValB[cnt].vbx>=0)
          {
          if (ValB[cnt].vbic1==rval)
            { *ValB[cnt].vbval=BoundBy(*ValB[cnt].vbval+ValB[cnt].vbst,ValB[cnt].vbr1,ValB[cnt].vbr2); DrawValB(cnt); rval=-2; }
          else if (ValB[cnt].vbic2==rval)
            { *ValB[cnt].vbval=BoundBy(*ValB[cnt].vbval-ValB[cnt].vbst,ValB[cnt].vbr1,ValB[cnt].vbr2); DrawValB(cnt); rval=-2; }
          }
      for (cnt=0; cnt<MaxTxtB; cnt++) // Text box hit
        if ((TxtB[cnt].tbx>=0) && (TxtB[cnt].tbzn==rval))
          {
          CurTxtB=cnt;
          TxtB[cnt].tbcr=BoundBy((MouseX()-Icon[rval].icx-2)/4,0,Min(DLSLen(TxtB[cnt].tbtx),TxtB[cnt].tbw-1));
          DrawTxtB(cnt,0);
          rval=-2;
          }
      }
    if (rval==-3) // Keyboard input for the text box
      {
      if (CurTxtB>=0)
        {
        TXTBTYPE &txb=TxtB[CurTxtB];
        BYTE done=0;
        if (cn==0)
          {
          if (xn==CRSLF) txb.tbcr--;
          if (xn==CRSRT) txb.tbcr++;
          if (xn==BEGIN) txb.tbcr=0;
          if (xn==TOEND) txb.tbcr=1000;
          if ((xn==DELET) && (txb.tbcr<DLSLen(txb.tbtx))) DLSCopyB(txb.tbtx+txb.tbcr+1,txb.tbtx+txb.tbcr);
          done=1;
          }
        if (!done && (cn==8))
          {
          if (txb.tbcr>0) { DLSCopyB(txb.tbtx+txb.tbcr,txb.tbtx+txb.tbcr-1); txb.tbcr--; }
          done=1;
          }
        if (!done && (cn==13)) { rval=defic; done=1; }
        if (!done && LIValidCh(cn) && (DLSLen(txb.tbtx)<txb.tbw))
          {
          DLSCopyB(txb.tbtx+txb.tbcr,txb.tbtx+txb.tbcr+1);
          txb.tbtx[txb.tbcr]=cn; txb.tbcr++;
          }
        if (!done && (cn==' ') && (DLSLen(txb.tbtx)<txb.tbw))
          {
          DLSCopyB(txb.tbtx+txb.tbcr,txb.tbtx+txb.tbcr+1);
          txb.tbtx[txb.tbcr]=cn; txb.tbcr++;
          }
        txb.tbcr=BoundBy(txb.tbcr,0,Min(DLSLen(txb.tbtx),txb.tbw-1));
        DrawTxtB(CurTxtB,0);
        }
      if (rval==-3) rval=-2;
      }
    }
  while (rval==-2);
  return rval;
  }

//-------------------------- Instant Windows ---------------------------------

int FormAlert(const char *lbuf, const char *ibuf, int idef)
  {
  char lntx[10][80],ictx[3][10];
  const char *sptr;
  int lnum=0,inum=0;
  int slcnt=0,wwdt=0,whgt=0;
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
  for (slcnt=0; slcnt<=lnum; slcnt++)
    wwdt=Max(wwdt,10+DLSLen(lntx[slcnt])*4);
  wwdt=Max(wwdt,160);
  whgt=13+(lnum+1)*6;
  DrawWindow(159-wwdt/2,99-whgt/2,160+wwdt/2,100+whgt/2);
  for (slcnt=0; slcnt<=lnum; slcnt++)
    DLSOutF(lntx[slcnt],160,102-whgt/2+6*slcnt,WT1,0,1);
  ClearIcons();
  for (slcnt=0; slcnt<=inum; slcnt++)
    CreateIcon(slcnt,160-25*(inum+1)+50*slcnt,91+whgt/2,48,ictx[slcnt]);
  return EIcIncom(idef);
  }

int FormMenu(const char *lbuf, const char *ibuf, int idef)
  {
  char ictx[10][MaxIctx];
  const char *sptr;
  int inum=0;
  int slcnt=0,wwdt=0,whgt=0;
  for (sptr=ibuf; *sptr; sptr++)
    {
    if (*sptr=='|') { ictx[inum][slcnt]=0; slcnt=0; if (inum<9) inum++; }
    else if (slcnt<MaxIctx-1) { ictx[inum][slcnt]=*sptr; slcnt++; }
    }
  ictx[inum][slcnt]=0;
  for (slcnt=0; slcnt<=inum; slcnt++)
    wwdt=Max(wwdt,20+DLSLen(ictx[slcnt])*4);
  wwdt=Max(wwdt,10+DLSLen(lbuf)*4);
  whgt=18+(inum+1)*8;
  DrawWindow(159-wwdt/2,99-whgt/2,160+wwdt/2,100+whgt/2);
  DLSOutF(lbuf,160,104-whgt/2,WT1,0,1);
  ClearIcons();
  for (slcnt=0; slcnt<=inum; slcnt++)
    CreateIcon(slcnt,164-wwdt/2,114-whgt/2+8*slcnt,wwdt-10,ictx[slcnt]);
  return EIcIncom(idef);
  }

void Message(const char *mstx)
  {
  FormAlert(mstx,"OK",0);
  }

BYTE LineInput(const char *desc, char *txt, int len)
  {
  int wwdt;
  wwdt=Max(Max(DLSLen(desc)*4+3,len*4+6),90);
  DrawWindow(160-wwdt/2,85,160-wwdt/2+wwdt,114);
  DLSOut(desc,160-wwdt/2+2,87,WT1,0);
  ClearIcons();
  CreateIcon(0,160-wwdt/2+wwdt-86,105,40,"OK");
  CreateIcon(1,160-wwdt/2+wwdt-43,105,40,"Cancel");
  CreateTxtB(0,160-wwdt/2+2,93,len,0,txt);
  TxtB[0].tbcr=Min(DLSLen(txt),len-1);
  if (EIcIncom(0)==0) return 1;
  txt[0]=0;
  return 0;
  }

void DefColors(void)
  {
  SetColor(0,0,0,0); SetColor(15,63,63,63);
  SetColor(1,57,57,57); SetColor(2,24,24,24); SetColor(3,42,42,42);
  SetColor(4,40,40,40); SetColor(5,4,4,4);    SetColor(6,4,4,4);
  SetColor(7,63,63,63); SetColor(8,12,12,12); SetColor(9,12,12,12);
  }

void EmMessage(const char *emtxt)
  {
  DLLPage(0); DLPPage(0);
  DefColors();
  Message(emtxt);
  }
