/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard Visual Interface sound module */

/* This is purely nostalgic. Use at your own risk. No support. */

//---------------------------- Sound Support ---------------------------------

#include <sound.h>

//-------------------------- Type Definitions --------------------------------

typedef struct { int x,y,b;
		 char cn,xn;
	       } COMMAND;

typedef struct { int icn;
		 COMMAND com;
	       } AICOM;

//-------------------------- Global Variables -------------------------------

extern BYTE WB1=1,WB2=2,WG1=3,WG2=4,WT1=5,WT2=6,MC1=7,MC2=8,WS1=9,CRD=10,CGN=11,CBL=12,CYL=13,CLB=14;
BYTE imsgl=0;

VOCTYPE SVISoundData[2];

//------------------------ Function declarations ----------------------------

extern int  InitMouse(void);
extern BYTE Mousebut(void);
extern int  MouseX(void);
extern int  MouseY(void);
extern void DefCBA(int cnum);
extern void DrawMouse(int dmx, int dmy);
extern void DrawWindow(int x1, int y1, int x2, int y2);
extern void DrawWindowT(int x1, int y1, int x2, int y2, char *tx);
extern void CreateZone(int num, int xco, int yco, int wdt, int hgt, BYTE acc);
extern void CreateIcon(int num, int xco, int yco, int width, char *text);
extern void DrawIcon(int nm, BYTE prsd);
extern void CreateFlag(int num, int xco, int yco, BYTE *val, int icw, char *ictx);
extern void CreateValB(int num, int xco, int yco, int rg1, int rg2, int stp, int *val, char *tx);
extern void CreateLstB(int num, int xco, int yco, int wdt, int hgt, int enn, int pos, int *enc, char *desc, char *enptr, BYTE *lcol, int itrodc);
extern void CreateTxtB(int num, int xco, int yco, int wdt, int crs, char *txt);
extern void ClearIcons(void);
extern int  IconIn(int iix, int iiy);
extern COMMAND InCom(BYTE wfm);
extern int  EIcIncom(int *defic);
extern AICOM AIcIncom(BYTE mdef=1);
extern int  FormAlert(char *lbuf, char *ibuf, int idef);
extern int  FormMenu(char *lbuf, char *ibuf, int idef);
extern void Message(char *mstx);
extern BYTE Confirm(char *cftx);
extern BYTE Decision(char *dctx);
extern BYTE LineInput(char *desc, char *txt, int len);
extern void LineInput2(char *desc, char *txt, int len);
extern void DefColors(void);
extern void EmMessage(char *emtxt);
extern void CheckLanguage(void);
extern void SetLanguage(BYTE nlang);
extern BYTE FileSelect(char *msg, char *pth, char *fle);
extern void GetPath(char *pth);
extern void AddPath(char *filen, char *pathn);
extern void EnforceExtension(char *fname, char *xtn);
extern void GetFileName(char *fstr, char *tstr);
extern void CreatePBox(BYTE opge, char *mesg);
extern void UpdatePBox(BYTE opge, int pcnt);

//--------------------- Initialization Functions ----------------------------

void IMsgOut(char *msgt)
  {
  DLSOut(msgt,0,6*imsgl,2);
  imsgl++;
  }

BYTE SVILoadSound(void)
  {
  BYTE error=0;
  if (LoadVOC("CLICKON.VOC",&SVISoundData[0])) error=1;
  if (LoadVOC("CLICKOFF.VOC",&SVISoundData[1])) error=1;
  return error;
  }

void SVIClearSound(void)
  {
  int cnt;
  for (cnt=0; cnt<2; cnt++) DestroyVOC(&SVISoundData[cnt]);
  }

void SVISound(BYTE num)
  {
  DoSound(SVISoundData[num]);
  }

BYTE InitSVIS(char *sdname, WORD sirq, WORD sprt, BYTE lang=0) // 0 English
  {							       // 1 German
  if (!IsVGA()) return 0;
  InitVGA();
  DLLPage(0); DLPPage(0); DLClPage();
  DefColors();
  DefCBA(1);
  SetLanguage(lang);
  SolidCol=WG1;
  IMsgOut("SVI 1.3");
  if (!InitMouse()) IMsgOut("Mouse not available");
  if (sdname[0]) if (!InitSound(sdname,sirq,sprt)) IMsgOut("Sound driver not available");
  if (SDON) { IMsgOut("Loading Sounds"); if (!SVILoadSound()) IMsgOut("Sounds not available"); }
  return 1;
  }

void CloseSVI(void)
  {
  if (SDON) { SVIClearSound(); CloseSound(); }
  SolidCol=0;
  CloseVGA();
  }