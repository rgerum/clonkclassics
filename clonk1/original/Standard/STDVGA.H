/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* More standard VGA stuff */

/* This is purely nostalgic. Use at your own risk. No support. */

//------------------------------- DAC ----------------------------------------

typedef union { struct { BYTE red, green, blue; } b; BYTE RGB[3]; } COLOR;
//typedef COLORTYPE CPALTYPE[256];

extern void GetDAC(int first, int num, void far *bufptr);
extern void SetDAC(int first, int num, void far *bufptr);

//extern BYTE SaveDAC(char *fname);
//extern BYTE LoadDAC(char *fname);
extern BYTE LoadCPal(char *fname, COLOR *tpal, int num);
//extern void SetColor(BYTE col, BYTE red, BYTE green, BYTE blue);

extern void SetColor(COLOR *pal, BYTE col, BYTE red, BYTE green, BYTE blue);
extern void FadeColor(COLOR *pal, BYTE fcol, BYTE tcol);
extern void InitFadeDAC(COLOR *tpal, int steps);
extern BYTE FadeDAC(void);

//------------------------ Graphic Functions --------------------------------

extern void Viewport(int vpx1, int vpy1, int vpx2, int vpy2);
extern void NoViewport(void);
extern void SPixF(int pxx, int pxy, BYTE pxc);
extern BYTE GPixF(int pxx, int pxy);
extern void DLine(int x1, int y1, int x2, int y2, BYTE color);
extern void DFrame(int x1,int y1,int x2,int y2,BYTE color);
extern void DBox(int x1,int y1,int x2,int y2,BYTE color);
extern void DFill(int fx, int fy, BYTE col);
extern void ClPage(void);
extern BYTE SaveAGC(char *fname, BYTE fpge, int fx, int fy, WORD wdt, WORD hgt, BYTE *palptr, BYTE *scram);
extern BYTE LoadAGC(char *fname, BYTE tpge, int tx, int ty, WORD *wdt, WORD *hgt, BYTE *palptr, BYTE *scram);
extern BYTE LoadAGCStd(char *fname, BYTE tpge);

//----------------------------- VGAFONT --------------------------------------

extern BYTE COut(BYTE chr, int tx, int ty, BYTE fcol, int bcol);
extern int  CSLen(BYTE *sptr);
extern void SOut(BYTE *sptr, int tx, int ty, BYTE fcol, int bcol=-1, BYTE form=0);
extern void SOutS(BYTE *sptr, int tx, int ty, BYTE fcol, BYTE bcol, BYTE form=0);
extern void TOut(BYTE *tptr, int tx, int ty, BYTE fcol, int bcol=-1, BYTE form=0);
extern void TOutS(BYTE *tptr, int tx, int ty, BYTE fcol, int bcol, BYTE form=0);
extern void TOutSt(BYTE *tptr, int *mwdt, int *mhgt);
extern void FTOut(BYTE *tptr, int tx, int ty, int wdt, int hgt, BYTE fcol, int bcol=-1, BYTE form=0);