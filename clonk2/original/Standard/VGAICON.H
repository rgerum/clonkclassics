/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard VGA snippets */

/* This is purely nostalgic. Use at your own risk. No support. */

//---------------------------- Constants ------------------------------------

const int MaxIctx=50;
const int MaxIcon=100;
const int MaxFlag=20;
const int MaxValB=20;
const int MaxLstB=5;
const int MaxTxtB=10;

//--------------------------- Language Data ---------------------------------

const BYTE English=0,German=1; BYTE Language=0;
static char *ButtonText[2][4]={"OK","OK|Cancel","Yes|No","Cancel","OK","OK|Abbruch","Ja|Nein","Abbruch"};

//-------------------------- Type Definitions -------------------------------

typedef struct { int x,y,b;
		 char cn,xn;
	       } COMMAND;

typedef struct { int icx,icy,icw,ich;
		 char ictx[MaxIctx];
		 BYTE icac; } ICONTYPE;

typedef struct { int fbx,fby;
		 BYTE *fbval;
		 int fbic; } FLAGTYPE;

typedef struct { int vbx,vby,vbr1,vbr2,vbst;
		 int *vbval;
		 char vbtx[MaxIctx];
		 int vbic1,vbic2; } VALBTYPE;

typedef struct { int lbx,lby,lbw,lbh,lbn,lbp,lbc,lbic1,lbic2,lbzn1,lbzn2,lbdcri;
		 char lbtx[MaxSLen],*lben; BYTE *lbcl; } LSTBTYPE;

typedef struct { int tbx,tby,tbw,tbcr,tbzn; char *tbtx; } TXTBTYPE;

//------------------------- Global Variables --------------------------------

BYTE WB1=1,WB2=2,WG1=3,WG2=4,WT1=5,WT2=6,MC1=7,MC2=8,WS1=9;

ICONTYPE Icon[MaxIcon];
FLAGTYPE Flag[MaxFlag];
VALBTYPE ValB[MaxValB];
LSTBTYPE LstB[MaxLstB];
TXTBTYPE TxtB[MaxTxtB];

BYTE CBA[8];                  // Mouse cursor buffer area
BYTE CBAX,CBAY;               // Mouse cursor pointer coordinates

//--------------------------- Mouse Functions -------------------------------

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
      if (*(line+bcnt)!=32)
	CBA[lcnt]|=1;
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
  register int lcnt, bcnt;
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

void DrawWindowT(int x1, int y1, int x2, int y2, char *tx)
  {
  DrawWindow(x1,y1,x2,y2);
  DLSOutF(tx,(x1+x2)/2,y1+3,WT1,0,1);
  DLLineF((x1+x2)/2-DLSLen(tx)*2,y1+9,(x1+x2)/2+DLSLen(tx)*2-2,y1+9,WT1);
  }

void DrawIcon(int nm)
  {
  if (!Icon[nm].ictx[0]) return;
  DLBoxF(Icon[nm].icx,Icon[nm].icy,Icon[nm].icx+Icon[nm].icw,Icon[nm].icy+6,Icon[nm].icac ? WG2 : WG1);
  DLFrameF(Icon[nm].icx,Icon[nm].icy,Icon[nm].icx+Icon[nm].icw,Icon[nm].icy+Icon[nm].ich,Icon[nm].icac ? WB1 : WB2);
  DLLineF(Icon[nm].icx,Icon[nm].icy+6,Icon[nm].icx,Icon[nm].icy,Icon[nm].icac ? WB2 : WB1);
  DLLineF(Icon[nm].icx,Icon[nm].icy,Icon[nm].icx+Icon[nm].icw,Icon[nm].icy,Icon[nm].icac ? WB2 : WB1);
  DLSOutF(Icon[nm].ictx,Icon[nm].icx+Icon[nm].icw/2+1,Icon[nm].icy+1,Icon[nm].icac ? WT2 : WT1,0,1);
  }

BYTE SetIcon(int num, int xco, int yco, int width, int hgt, char *text, BYTE actv)
  {
  if (Icon[num].icx>=0) return 0;
  Icon[num].icx=xco; Icon[num].icy=yco;
  Icon[num].icw=width; Icon[num].ich=hgt;
  Icon[num].icac=actv;
  DLSCopy(text,Icon[num].ictx,MaxIctx);
  return 1;
  }

void CreateZone(int num, int xco, int yco, int wdt, int hgt)
  {
  if (Inside(num,0,MaxIcon))
    SetIcon(num,xco,yco,wdt,hgt,"",0);
  }


void CreateIcon(int num, int xco, int yco, int width, char *text)
  {
  if (Inside(num,0,MaxIcon))
    if (SetIcon(num,xco,yco,width,6,text,0))
      DrawIcon(num);
  }

void DestroyIcon(int num)
  {
  if (Icon[num].icx>=0)
    Icon[num].icx=-1;
  }

BYTE SetFlag(int num, int xco, int yco, BYTE *val, int icw, char *ictx)
  {
  int cnt;
  if (Flag[num].fbx>=0) return 0;
  Flag[num].fbx=-1;
  Flag[num].fbic=-1;
  for (cnt=0; (cnt<MaxIcon) && (Flag[num].fbic==-1); cnt++)
    if (Icon[cnt].icx<0) Flag[num].fbic=cnt;
  if (Flag[num].fbic==-1) return 0;
  Flag[num].fbx=xco; Flag[num].fby=yco; Flag[num].fbval=val;
  SetIcon(Flag[num].fbic,xco+8,yco,icw,6,ictx,0);
  return 1;
  }

void DrawFlag(int num)
  {
  DLFrameF(Flag[num].fbx,Flag[num].fby,Flag[num].fbx+6,Flag[num].fby+6,WT1);
  DLBoxF(Flag[num].fbx+1,Flag[num].fby+1,Flag[num].fbx+5,Flag[num].fby+5,WG1);
  if (*Flag[num].fbval)
    {
    DLLineF(Flag[num].fbx,Flag[num].fby,Flag[num].fbx+6,Flag[num].fby+6,WT1);
    DLLineF(Flag[num].fbx+6,Flag[num].fby,Flag[num].fbx,Flag[num].fby+6,WT1);
    }
  DrawIcon(Flag[num].fbic);
  }

void DestroyFlag(int num)
  {
  if (Flag[num].fbx>=0)
    {
    Flag[num].fbx=-1;
    DestroyIcon(Flag[num].fbic);
    }
  }

void CreateFlag(int num, int xco, int yco, BYTE *val, int icw, char *ictx)
  {
  if (Inside(num,0,MaxFlag))
    if (SetFlag(num,xco,yco,val,icw,ictx))
      DrawFlag(num);
  }

BYTE SetValB(int num, int xco, int yco, int rg1, int rg2, int stp, int *val, char *tx)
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
  ValB[num].vbval=val;
  DLSCopy(tx,ValB[num].vbtx,MaxIctx);
  SetIcon(ValB[num].vbic1,xco+13,yco+16,6,6,"#",0);
  SetIcon(ValB[num].vbic2,xco+21,yco+16,6,6,"$",0);
  return 1;
  }

void DrawValB(int num)
  {
  char ostr[100];
  DLSOutF(ValB[num].vbtx,ValB[num].vbx+27,ValB[num].vby,WT1,0,2);
  DLFrameF(ValB[num].vbx,ValB[num].vby+6,ValB[num].vbx+27,ValB[num].vby+14,WB2);
  DLBoxF(ValB[num].vbx+1,ValB[num].vby+7,ValB[num].vbx+26,ValB[num].vby+13,WB1);
  sprintf(ostr,"%d",*ValB[num].vbval);
  DLSOutF(ostr,ValB[num].vbx+25,ValB[num].vby+8,WT1,0,2);
  DrawIcon(ValB[num].vbic1);
  DrawIcon(ValB[num].vbic2);
  }

void CreateValB(int num, int xco, int yco, int rg1, int rg2, int stp, int *val, char *tx)
  {
  if (Inside(num,0,MaxValB))
    if (SetValB(num,xco,yco,rg1,rg2,stp,val,tx))
      DrawValB(num);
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

BYTE SetLstB(int num, int xco, int yco, int wdt, int hgt, int enn, int pos, int enc, char *desc, char *enptr, BYTE *lcol, int itrodc)
  {
  int cnt;
  if (LstB[num].lbx>=0) return 0;
  LstB[num].lbx=-1;
  LstB[num].lbic1=LstB[num].lbic2=LstB[num].lbzn1=LstB[num].lbzn2=-1;
  for (cnt=0; (cnt<MaxIcon) && (LstB[num].lbic1==-1); cnt++)
    if (Icon[cnt].icx<0)
      LstB[num].lbic1=cnt;
  for (cnt=0; (cnt<MaxIcon) && (LstB[num].lbic2==-1); cnt++)
    if ((Icon[cnt].icx<0) && (cnt!=LstB[num].lbic1))
      LstB[num].lbic2=cnt;
  for (cnt=0; (cnt<MaxIcon) && (LstB[num].lbzn1==-1); cnt++)
    if ((Icon[cnt].icx<0) && (cnt!=LstB[num].lbic1) && (cnt!=LstB[num].lbic2))
      LstB[num].lbzn1=cnt;
  for (cnt=0; (cnt<MaxIcon) && (LstB[num].lbzn2==-1); cnt++)
    if ((Icon[cnt].icx<0) && (cnt!=LstB[num].lbic1) && (cnt!=LstB[num].lbic2) && (cnt!=LstB[num].lbzn1))
      LstB[num].lbzn2=cnt;
  if (!((LstB[num].lbic1!=-1) && (LstB[num].lbic2!=-1) && (LstB[num].lbzn1!=-1)) && (LstB[num].lbzn2!=-1)) return 0;
  LstB[num].lbx=xco; LstB[num].lby=yco;
  LstB[num].lbw=wdt; LstB[num].lbh=hgt;
  LstB[num].lbn=enn; LstB[num].lbc=enc; LstB[num].lbp=pos;
  DLSCopy(desc,LstB[num].lbtx,MaxSLen);
  LstB[num].lben=enptr; LstB[num].lbcl=lcol;
  LstB[num].lbdcri=itrodc;
  SetIcon(LstB[num].lbic1,xco+wdt*4+6,yco+8,6,6,"#",0);
  SetIcon(LstB[num].lbic2,xco+wdt*4+6,yco+hgt*6+4,6,6,"$",0);
  SetIcon(LstB[num].lbzn1,xco+wdt*4+7,yco+17,4,hgt*6-16,"",0);
  SetIcon(LstB[num].lbzn2,xco+1,yco+10,wdt*4+2,hgt*6-2,"",0);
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
      DLBoxF(xc+1,yc+1,xc+wd*4+3,yc+7,WB1);
      DLFrameF(xc,yc,xc+wd*4+4,yc+8,WT1);
      DLSOut(LstB[num].lbtx,xc+2,yc+2,WT1,0);
      }
    DLBoxF(xc+1,yc+9,xc+wd*4+3,yc+ht*6+9,WB1);
    DLFrameF(xc,yc+8,xc+wd*4+4,yc+ht*6+10,WT1);
    DLFrameF(xc+wd*4+6,yc+16,xc+wd*4+12,yc+ht*6+2,WT1);
    DrawIcon(LstB[num].lbic1);
    DrawIcon(LstB[num].lbic2);
    }
  for (cnt=0; cnt<ht; cnt++)
    {
    DLBoxF(xc+1,yc+10+6*cnt,xc+wd*4+3,yc+14+6*cnt,(LstB[num].lbc==cnt+LstB[num].lbp) ? WG2 : WB1);
    if (LstB[num].lbp+cnt<LstB[num].lbn)
      {
      DLSCopy(LstB[num].lben+wd*(LstB[num].lbp+cnt),ostr,wd);
      if (LstB[num].lbcl)
	DLSOut(ostr,xc+2,yc+10+6*cnt,LstB[num].lbcl[LstB[num].lbp+cnt],0);
      else
	DLSOut(ostr,xc+2,yc+10+6*cnt,WT1,0);
      }
    }
  DLBoxF(xc+wd*4+7,yc+17,xc+wd*4+11,yc+ht*6+1,WB1);
  if (LstB[num].lbn>0)
    DLBoxF(xc+wd*4+7,yc+17+((ht*6-16)*LstB[num].lbp)/LstB[num].lbn,xc+wd*4+11,yc+17+((ht*6-16)*LstB[num].lbp)/LstB[num].lbn+BoundBy((6*ht*ht)/LstB[num].lbn-(16*ht)/LstB[num].lbn,0,(ht*6-16)),WB2);
  }

void CreateLstB(int num, int xco, int yco, int wdt, int hgt, int enn, int pos, int enc, char *desc, char *enptr, BYTE *lcol, int itrodc)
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
  TxtB[num].tbcr=crs;
  TxtB[num].tbtx=txt;
  SetIcon(TxtB[num].tbzn,xco,yco,wdt*4+3,9,"",0);
  return 1;
  }

void DrawTxtB(int num, BYTE all)
  {
  int tscol=SolidCol;
  if (all)
    {
    DLFrameF(TxtB[num].tbx,TxtB[num].tby,TxtB[num].tbx+TxtB[num].tbw*4+2,TxtB[num].tby+9,WB2);
    DLBoxF(TxtB[num].tbx+1,TxtB[num].tby+1,TxtB[num].tbx+TxtB[num].tbw*4+1,TxtB[num].tby+8,WB1);
    }
  SolidCol=WB1;
  DLSOut(TxtB[num].tbtx,TxtB[num].tbx+2,TxtB[num].tby+2,WT1,1);
  if (DLSLen(TxtB[num].tbtx)<TxtB[num].tbw)
    DLBoxF(TxtB[num].tbx+2+4*DLSLen(TxtB[num].tbtx),TxtB[num].tby+2,TxtB[num].tbx+TxtB[num].tbw*4+1,TxtB[num].tby+6,WB1);
  DLFrameF(TxtB[num].tbx+2,TxtB[num].tby+7,TxtB[num].tbx+TxtB[num].tbw*4+1,TxtB[num].tby+7,WB1);
  if (TxtB[num].tbcr>=0)
    DLFrameF(TxtB[num].tbx+2+4*TxtB[num].tbcr,TxtB[num].tby+7,TxtB[num].tbx+4+4*TxtB[num].tbcr,TxtB[num].tby+7,WB2);
  SolidCol=tscol;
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
  mstat.cn=0; mstat.xn=0;
  do
    {
    mstat.x=MouseX(); mstat.y=MouseY();
    for (ycnt=0; ycnt<9; ycnt++)
      for (xcnt=0; xcnt<9; xcnt++)
	msbk[ycnt*9+xcnt]=DLGPixF(mstat.x+xcnt-CBAX,mstat.y+ycnt-CBAY);
    DrawMouse(mstat.x,mstat.y);
    while ((MouseX()==mstat.x) && (MouseY()==mstat.y) && (!Mousebut()) && (!kbhit()));
    for (ycnt=0; ycnt<9; ycnt++)
      for (xcnt=0; xcnt<9; xcnt++)
	DLSPixF(mstat.x+xcnt-CBAX,mstat.y+ycnt-CBAY,msbk[ycnt*9+xcnt]);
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
  while (!((Icon[*cic].icx>=0) && Icon[*cic].ictx[0]));
  }

void NextIcUp(int *cic)
  {
  do
    { (*cic)++; if (*cic>=MaxIcon) *cic=0; }
  while (!((Icon[*cic].icx>=0) && Icon[*cic].ictx[0]));
  }

void MarkIcon(int cic)
  {
  DLFrameF(Icon[cic].icx-1,Icon[cic].icy-1,Icon[cic].icx+Icon[cic].icw+1,Icon[cic].icy+Icon[cic].ich+1,WT1);
  }

void UnmarkIcon(int cic)
  {
  DLFrameF(Icon[cic].icx-1,Icon[cic].icy-1,Icon[cic].icx+Icon[cic].icw+1,Icon[cic].icy+Icon[cic].ich+1,WG1);
  }

void UnmarkAllTxtB(void)
  {
  int cnt;
  for (cnt=0; cnt<MaxTxtB; cnt++)
    if (TxtB[cnt].tbx>=0)
      DLFrameF(TxtB[cnt].tbx+2,TxtB[cnt].tby+7,TxtB[cnt].tbx+TxtB[cnt].tbw*4+1,TxtB[cnt].tby+7,WB1);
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
      if (rval!=-2) { Icon[rval].icac=1; DrawIcon(rval); while (Mousebut()); Icon[rval].icac=0; DrawIcon(rval); }
      }
    if (iinc.cn==27) rval=-1;
    if (iinc.cn==13) rval=*cicn;
    if ((iinc.xn==CRSUP) && (*cicn!=-1))
      { UnmarkIcon(*cicn); NextIcDwn(cicn); MarkIcon(*cicn); rval=-2; }
    if ((iinc.xn==CRSDN) && (*cicn!=-1))
      { UnmarkIcon(*cicn); NextIcUp(cicn);  MarkIcon(*cicn); rval=-2; }
    while (Mousebut());
    }
  while (rval==-2);
  return rval;
  }

int EIcIncom(int *defic)
  {
  int rval=-2,trval,cnt;
  char cn,xn;
  int CurTxtB=-1;
  int dummy=0;
  if (!defic) defic=&dummy;
  if (TxtB[0].tbx>=0) { CurTxtB=0; UnmarkAllTxtB(); DrawTxtB(CurTxtB,0); }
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
	  DrawFlag(cnt);
	  rval=-2;
	  }
      for (cnt=0; cnt<MaxValB; cnt++) // ValB Hit
	if (ValB[cnt].vbx>=0)
	  {
	  if (ValB[cnt].vbic1==rval)
	    { *ValB[cnt].vbval=BoundBy(*ValB[cnt].vbval+ValB[cnt].vbst,ValB[cnt].vbr1,ValB[cnt].vbr2); DrawValB(cnt); rval=-2; }
	  if (ValB[cnt].vbic2==rval)
	    { *ValB[cnt].vbval=BoundBy(*ValB[cnt].vbval-ValB[cnt].vbst,ValB[cnt].vbr1,ValB[cnt].vbr2); DrawValB(cnt); rval=-2; }
	  }
      for (cnt=0; cnt<MaxLstB; cnt++) // LstB Hit
	if (LstB[cnt].lbx>=0)
	  {
	  if (LstB[cnt].lbic1==rval)
	    { if (LstB[cnt].lbp>0) { LstB[cnt].lbp--; DrawLstB(cnt,0); } rval=-2; }
	  if (LstB[cnt].lbic2==rval)
	    { if (LstB[cnt].lbp<LstB[cnt].lbn-LstB[cnt].lbh) { LstB[cnt].lbp++; DrawLstB(cnt,0); } rval=-2; }
	  if (LstB[cnt].lbzn1==rval) // Scroll Bar
	    {
	    LstB[cnt].lbp=BoundBy((LstB[cnt].lbn*(MouseY()-Icon[rval].icy))/Icon[rval].ich-LstB[cnt].lbh/2,0,BoundBy(LstB[cnt].lbn-LstB[cnt].lbh,0,LstB[cnt].lbn-LstB[cnt].lbh));
	    DrawLstB(cnt,0); rval=-2;
	    }
	  if (LstB[cnt].lbzn2==rval) // Entry Chosen
	    {
	    trval=rval; rval=-2;
	    if ((MouseY()-Icon[trval].icy)/6+LstB[cnt].lbp<LstB[cnt].lbn)
	      if ((LstB[cnt].lbdcri>=0) && (LstB[cnt].lbc==(MouseY()-Icon[trval].icy)/6+LstB[cnt].lbp))
		rval=LstB[cnt].lbdcri;
	      else
		{ LstB[cnt].lbc=(MouseY()-Icon[trval].icy)/6+LstB[cnt].lbp; DrawLstB(cnt,0); }
	    }
	  }
      for (cnt=0; cnt<MaxTxtB; cnt++) // TxtB Hit
	if ((TxtB[cnt].tbx>=0) && (TxtB[cnt].tbzn==rval))
	  {
	  CurTxtB=cnt; UnmarkAllTxtB();
	  TxtB[cnt].tbcr=BoundBy((MouseX()-Icon[rval].icx-2)/4,0,Min(DLSLen(TxtB[cnt].tbtx),TxtB[cnt].tbw-1));
	  DrawTxtB(cnt,0);
	  rval=-2;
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
	if (xn==DELET) { if (TxtB[CurTxtB].tbcr<DLSLen(TxtB[CurTxtB].tbtx)) DLSCopyB(TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr+1,TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr); rval=-2; }
	if (cn==8) { if (TxtB[CurTxtB].tbcr>0) { DLSCopyB(TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr,TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr-1); TxtB[CurTxtB].tbcr--; } rval=-2; }
	if (cn==9) { UnmarkAllTxtB(); NextTxtBUp(&CurTxtB); rval=-2; }
	if ((rval==-3) && (cn)) if (DLSLen(TxtB[CurTxtB].tbtx)<TxtB[CurTxtB].tbw)
	  { DLSCopyB(TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr,TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr+1); *(TxtB[CurTxtB].tbtx+TxtB[CurTxtB].tbcr)=cn; TxtB[CurTxtB].tbcr++; rval=-2; }
	if (rval==-2) { TxtB[CurTxtB].tbcr=BoundBy(TxtB[CurTxtB].tbcr,0,Min(DLSLen(TxtB[CurTxtB].tbtx),TxtB[CurTxtB].tbw-1)); DrawTxtB(CurTxtB,0); }
	}
      rval=-2;
      }
    }
  while (rval==-2);
  return rval;
  }

//-------------------------- Instant Windows ---------------------------------

int FormAlert(char *lbuf, char *ibuf, int idef)
  {
  char lntx[10][80],ictx[3][10],*sptr;
  BYTE lnum=0,inum=0;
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
  return EIcIncom(&idef);
  }

int FormMenu(char *lbuf, char *ibuf, int idef)
  {
  char ictx[10][MaxIctx],*sptr;
  BYTE inum=0;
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
  return EIcIncom(&idef);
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
  int wwdt;
  wwdt=Max(Max(DLSLen(desc)*4+3,len*4+6),90);
  DrawWindow(160-wwdt/2,85,160-wwdt/2+wwdt,114);
  DLSOut(desc,160-wwdt/2+2,87,WT1,0);
  ClearIcons();
  CreateIcon(0,160-wwdt/2+wwdt-86,105,40,ButtonText[Language][0]);
  CreateIcon(1,160-wwdt/2+wwdt-43,105,40,ButtonText[Language][3]);
  CreateTxtB(0,160-wwdt/2+2,93,len,0,txt);
  if (EIcIncom(0)==0) return 1;
  return 0;
  }

void LineInput2(char *desc, char *txt, int len)
  {
  int wwdt;
  wwdt=Max(Max(DLSLen(desc)*4+3,len*4+6),90);
  DrawWindow(160-wwdt/2,85,160-wwdt/2+wwdt,114);
  DLSOut(desc,160-wwdt/2+2,87,WT1,0);
  ClearIcons();
  CreateIcon(0,160-wwdt/2+wwdt-43,105,40,ButtonText[Language][0]);
  CreateTxtB(0,160-wwdt/2+2,93,len,0,txt);
  if (EIcIncom(0)==-1) txt[0]=0;
  }

void DefColors(void)
  {
  SetColor(0,0,0,0); SetColor(15,63,63,63);
  SetColor(1,57,57,57); SetColor(2,24,24,24); SetColor(3,42,42,42);
  SetColor(4,40,40,40); SetColor(5,4,4,4);    SetColor(6,4,4,4);
  SetColor(7,63,63,63); SetColor(8,12,12,12); SetColor(9,12,12,12);
  }

void EmMessage(char *emtxt)
  {
  DLLPage(0); DLPPage(0);
  DefColors();
  Message(emtxt);
  }
