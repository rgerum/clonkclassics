/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard Visual Interface */

/* This is purely nostalgic. Use at your own risk. No support. */

//-------------------------- Type Definitions --------------------------------

typedef struct { int x,y,b;
		 char cn,xn;
	       } COMMAND;

typedef struct { int icn;
		 COMMAND com;
	       } AICOM;

//-------------------------- Global Variables -------------------------------

extern BYTE WB1,WB2,WG1,WG2,WT1,WT2,MC1,MC2,WS1,CRD,CGN,CBL,CYL,CLB,BGC,FGC;
extern BYTE WFR,WGR;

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
extern void PressIcon(int num);
extern void ReleaseIcon(int num);
extern void CreateFlag(int num, int xco, int yco, BYTE *val, char *ictx);
extern void CreateValB(int num, int xco, int yco, int rg1, int rg2, int stp, int *val, char *tx, BYTE ds=0);
extern void CreateLstB(int num, int xco, int yco, int wdt, int hgt, int enn, int pos, int *enc, char *desc, char *enptr, BYTE *lcol, int itrodc);
extern void CreateTxtB(int num, int xco, int yco, int wdt, int crs, char *txt);
extern void ClearIcons(void);
extern int  IconIn(int iix, int iiy);
extern COMMAND InCom(BYTE wfm);
extern int  EIcIncom(int *defic, void (*excall)()=0);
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
extern BYTE FileSelect2(char *msg, char *pth, char *fle, char *tplist, int tpnum, int *curtp);
extern void GetPath(char *pth);
extern void AddPath(char *filen, char *pathn);
extern void EnforceExtension(char *fname, char *xtn);
extern void AddExtension(char *fname, char *xtn);
extern void GetFileName(char *fstr, char *tstr);
extern void GetFileName2(char *fstr, char *tstr);
extern void CreatePBox(BYTE opge, char *mesg);
extern void UpdatePBox(BYTE opge, int pcnt);
extern void RFramePlacement(int wdt, int hgt, int moffx, int moffy, int *tx, int *ty, int znx1, int zny1, int znx2, int zny2, BYTE rfc);
extern void RFrameMorph(int fx, int fy, int fwdt, int fhgt, int tx, int ty, int twdt, int thgt, BYTE rfc);
extern void RFrameSize(int x, int y, int mnwdt, int mnhgt, int mxwdt, int mxhgt, int coffx, int coffy, int *wdt, int *hgt, BYTE rfc);

//------------------------- SVI-Hyperhelp System ----------------------------

extern char *HelpIndex;
extern void Help();

//--------------------- Initialization Functions ----------------------------

extern BYTE imsgl;

extern void IMsgOut(char *msgt);
extern BYTE InitSVI(char *prgname, char *hfname, BYTE lang=0);
extern void CloseSVI(void);