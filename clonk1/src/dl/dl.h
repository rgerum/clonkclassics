/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Modern replacement for the DynaLogic DOS/VGA helper library that
   Clonk 1.0 was built against (STANDARD, VGACON, VGADAC, VGAFONT,
   VGASPRTE, VGAMOUSE, VGAICON, SOUND and the assembly modules that were
   never released). The API follows the 1994 version used by CLONK.CPP;
   the implementation sits on top of SDL2. */

#pragma once

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

//------------------------------ Basic types ---------------------------------

typedef uint8_t  BYTE;
typedef uint16_t WORD;
typedef uint32_t DWRD;

//------------------------------- STANDARD -----------------------------------

BYTE Inside(long ival, long lbound, long rbound);
long BoundBy(long bval, long lbound, long rbound);
void Swap(int &int1, int &int2);
long Max(long val1, long val2);
long Min(long val1, long val2);
long Abs(long val);

int  DLSLen(const char *sptr);
void DLSCopy(const char *src, char *trg, int maxn=500);
void DLSCopyB(const char *src, char *trg, int maxn=500);
BYTE DLSEqual(const char *str1, const char *str2);
BYTE LIValidCh(char chr);

// Real time clock: 0x00 seconds, 0x02 minutes, 0x04 hours. Counts from
// program start so that a round spanning midnight does not break the timer.
BYTE RTCTime(BYTE address);

// DOS style file handles. Reading searches the preferences directory first
// (for CLONK.CFG) and then the data directories; files are always created
// in the per-user preferences directory.
BYTE DOSOpen(const char *fname, int *fhnd);
BYTE DOSCreate(const char *fname, int *fhnd);
void DOSClose(int fhnd);
BYTE DOSRead(int fhnd, void *fbuf, unsigned fbtr);
BYTE DOSWrite(int fhnd, const void *fbuf, unsigned fbtw);
unsigned DOSReadMax(int fhnd, void *fbuf, unsigned fbtr); // returns bytes read

//------------------------- Borland runtime library --------------------------

int  kbhit(void);
int  getch(void);
void delay(unsigned ms);
int  dl_random(int num); // Borland random(): 0..num-1, same generator
void randomize(void);
#define random(n) dl_random(n)

//------------------------------- VGA DAC ------------------------------------

typedef union { struct { BYTE red, green, blue; } b; BYTE RGB[3]; } DACREG;
typedef DACREG DACARRAY[256];

void GetDAC(int first, int num, void *bufptr);
void SetDAC(int first, int num, const void *bufptr);
BYTE LoadPalette(const char *fname, DACARRAY *tpal, int num);
void SetColor(BYTE col, BYTE red, BYTE green, BYTE blue);
void FadeDAC(const DACREG *fpal, const DACREG *tpal, int wait);

//------------------------- VGA (4 page "mode X") ----------------------------

const int MxVPX1=0, MxVPY1=0, MxVPX2=319, MxVPY2=199;
extern int VPX1, VPY1, VPX2, VPY2;

int  IsVGA(void);
void InitVGA(void);
void CloseVGA(void);
void DLSPixA(int x, int y, BYTE color);
BYTE DLGPixA(int x, int y);
void DLLPage(BYTE page);              // page used by DLSPixA/DLGPixA
void DLPPage(BYTE page);              // page shown on screen (waits for retrace)
void WaitRetrace(void);               // 70 Hz vertical retrace
void BMove(BYTE fpge, int fx, int fy, BYTE tpge, int tx, int ty, int wdt, int hgt, const BYTE *mask);
void DLCPage(BYTE fpge, BYTE tpge);
void DLCPageY(BYTE fpge, int fy, BYTE tpge, int ty, int hgt);

void DLSPixF(int pxx, int pxy, BYTE pxc);
BYTE DLGPixF(int pxx, int pxy);
void DLLineF(int x1, int y1, int x2, int y2, BYTE color);
void DLFrameF(int x1, int y1, int x2, int y2, BYTE color);
void DLBoxF(int x1, int y1, int x2, int y2, BYTE color);
void DLClPage(int page=-1);
void DLCopyF(BYTE fpge, int fx, int fy, BYTE tpge, int tx, int ty, int wdt, int hgt, BYTE trs);
BYTE LoadDLG(const char *fname, BYTE tpge, BYTE pcnt=1);

// Called when the window is closed, before the program exits.
void DLSetQuitHook(void (*hook)(void));

// Replace the default QWERTZ letter keys (Y X C / A S D / Q W E) in a
// CLONK.CFG key table by the keys at the same physical position on the
// active keyboard layout.
void DLLocalizeKeys(char *kcom);

//-------------------------------- VGAFONT -----------------------------------

extern BYTE SolidCol;

void DefFont(void);
BYTE DLCOut(BYTE chrt, int cox, int coy, BYTE color, BYTE solid);
void DLSOut(const char *sptr, int sox, int soy, BYTE color=5, BYTE solid=0);
void DLSOutS(const char *sptr, int sox, int soy, BYTE col, BYTE scol);
void DLSOutF(const char *sptr, int sox, int soy, BYTE color, BYTE solid, BYTE form);
void DLSOutSF(const char *sptr, int sox, int soy, BYTE col, BYTE scol, BYTE form);

//------------------------------- VGASPRTE -----------------------------------

typedef struct { BYTE spge; int sx, sy, sw, sh; BYTE *smask; } BSPRITE;
typedef struct { BSPRITE shift[4]; } ASPRITE;

BYTE TBMove(BYTE fpge, int frx, int fry, BYTE tpge, int tox, int toy, int wdt, int hgt);
BYTE CreateBSprite(BSPRITE *bsptr, BYTE spge, int sx, int sy, int sw, int sh);
void DestroyBSprite(BSPRITE *bsptr);
void BSprite(BSPRITE *bsptr, BYTE tpge, int tx, int ty);
void CreateASprite(ASPRITE *asptr, BYTE spge, int sx, int sy, int sw, int sh);
void DestroyASprite(ASPRITE *asptr);
void ASprite(ASPRITE *asptr, BYTE tpage, int tx, int ty);

//------------------------------- VGAMOUSE -----------------------------------

extern BYTE MSON;

int  InitMouse(void);
BYTE Mousebut(void);
int  MouseX(void);
int  MouseY(void);

//-------------------------------- VGAICON -----------------------------------

extern BYTE WB1, WB2, WG1, WG2, WT1, WT2, MC1, MC2, WS1;

typedef struct { int x, y, b; char cn, xn; } COMMAND;

void DefCBA(int cnum);
void DrawWindow(int x1, int y1, int x2, int y2);
void DrawWindowT(int x1, int y1, int x2, int y2, const char *tx);
void CreateIcon(int num, int xco, int yco, int width, const char *text, BYTE actv=0);
void CreateFlag(int num, int xco, int yco, BYTE *val, int icw, const char *ictx);
void CreateValB(int num, int xco, int yco, int rg1, int rg2, int stp, int *val, const char *tx);
void ClearIcons(void);
COMMAND InCom(BYTE wfm=1);
int  IconIn(int iix, int iiy);
int  IcIncom(int defic);
int  EIcIncom(int defic);
int  FormAlert(const char *lbuf, const char *ibuf, int idef);
int  FormMenu(const char *lbuf, const char *ibuf, int idef);
void Message(const char *mstx);
BYTE LineInput(const char *desc, char *txt, int len);
void DefColors(void);
void EmMessage(const char *emtxt);

//--------------------------------- SOUND ------------------------------------

typedef struct { void *start; DWRD size; } VOCTYPE; // raw VOC data blocks

extern BYTE SDON;

int  SoundBusy(void);
#define CTStatus (SoundBusy())  // nonzero while a sound is playing

BYTE InitSound(const char *dfname, WORD irq, WORD prt);
void CloseCTDriver(void);
void DestroyVOC(VOCTYPE *vptr);
void DoSound(VOCTYPE voc);
