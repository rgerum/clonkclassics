/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Modern replacement for the RedWolf DOS/VGA helper libraries that
   Clonk 2 Debakel was built against: STANDARD, the DL graphics headers
   (VGACON, VGADAC, VGAFONT, VGASPRTE, VGAGRAPH), SPRITE, AGC, SOUND, the
   SVI 1.7 user interface and the assembly modules that were never
   released. The API follows the versions used by the Debakel source;
   the implementation sits on top of SDL2. */

#pragma once

#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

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
int  Sign(int val);
void Toggle(BYTE &tbyte);
void Capitalize(char *str);
void FillMem(BYTE *bptr, DWRD cnt, BYTE val);
void ZeroMem(BYTE *bptr, DWRD cnt);
void MemCopy(const BYTE *fptr, BYTE *tptr, DWRD cnt);

// Moves ival into [lbound,rbound) by adding or subtracting the range.
template <typename T> void WrapAround(T &ival, long lbound, long rbound)
  {
  long range=rbound-lbound;
  if (range<=0) return;
  while (ival<lbound) ival+=range;
  while (ival>=rbound) ival-=range;
  }

int  DLSLen(const char *sptr);
void DLSCopy(const char *src, char *trg, int maxn=500);
void DLSCopyB(const char *src, char *trg, int maxn=500);
BYTE DLSEqual(const char *str1, const char *str2);
inline BYTE DLSEqual(const BYTE *str1, const char *str2) { return DLSEqual((const char*) str1, str2); }

// Real time clock: 0x00 seconds, 0x02 minutes, 0x04 hours. Counts from
// program start so that a round spanning midnight does not break the timer.
BYTE RTCTime(BYTE address);

// DOS style file handles. Paths are DOS paths ("C:\CLONK2\EUROPA.SCN"); only
// the file name is used. Reading searches the per-user directory first
// (configuration, savegames, own scenarios) and then the game data
// directories; files are always created in the per-user directory.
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
#define cprintf printf

// The assembly modules took masks as segment:offset pairs.
#define FP_SEG(ptr) ((const BYTE*) (ptr))
#define FP_OFF(ptr) 0

//------------------------------- VGA DAC ------------------------------------

typedef union { struct { BYTE red, green, blue; } b; BYTE RGB[3]; } DACREG;
typedef DACREG DACARRAY[256];

void GetDAC(int first, int num, void *bufptr);
void SetDAC(int first, int num, const void *bufptr);
BYTE LoadDAC(const char *fname);
BYTE LoadPalette(const char *fname, DACARRAY *tpal, int num);
void SetColor(BYTE col, BYTE red, BYTE green, BYTE blue);
void FadeDAC(const DACREG *fpal, const DACREG *tpal, int wait);
BYTE FadeDAC(const DACREG *tpal, int wait); // A.P.E.: from the current DAC, 1 if a key was hit

//------------------------- VGA (4 page "mode X") ----------------------------

const int MaxX=319, MaxY=199;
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
inline void BMove(BYTE fpge, int fx, int fy, BYTE tpge, int tx, int ty, int wdt, int hgt, const BYTE *mskseg, int mskoff)
  {
  BMove(fpge,fx,fy,tpge,tx,ty,wdt,hgt,mskseg ? mskseg+mskoff : nullptr);
  }
void DLCPage(BYTE fpge, BYTE tpge);
void DLCPageY(BYTE fpge, int fy, BYTE tpge, int ty, int hgt);

void DLViewport(int vpx1, int vpy1, int vpx2, int vpy2);
void DLNoViewport(void);
void DLSPixF(int pxx, int pxy, BYTE pxc);
BYTE DLGPixF(int pxx, int pxy);
void DLLineF(int x1, int y1, int x2, int y2, BYTE color);
void DLFrameF(int x1, int y1, int x2, int y2, BYTE color);
void DLBoxF(int x1, int y1, int x2, int y2, BYTE color);
void DLClPage(int page=-1);
void DLCopyF(BYTE fpge, int fx, int fy, BYTE tpge, int tx, int ty, int wdt, int hgt, BYTE trs);
void RWCopy(BYTE fpge, int fx, int fy, BYTE tpge, int tx, int ty, int wdt, int hgt, BYTE trns);
void RWCopyE(BYTE fpge, int fx, int fy, BYTE tpge, int tx, int ty, int wdt, int hgt, BYTE trns, float scalex, float scaley);

// Called when the window is closed, before the program exits.
void DLSetQuitHook(void (*hook)(void));

// Replace the default QWERTZ letter keys (Y X C / A S D / Q W E) in a
// key table by the keys at the same physical position on the active
// keyboard layout.
void DLLocalizeKeys(char *kcom);

//---------------------------------- AGC -------------------------------------

// Loads an AGC picture (RedWolf "Alpha Graphics", version 1.0 or 1.1) to a
// page. The palette goes to palptr, or straight to the DAC if palptr is
// null. scram is the XOR password the picture was saved with.
// Returns 0 on success, otherwise an error code (see AGCErrMsg).
BYTE LoadAGC(const char *fname, BYTE tpge, int tx, int ty, WORD *iwdt, WORD *ihgt, BYTE *palptr, const char *scram);
const char *AGCErrMsg(BYTE errnum);
// Port: decodes a whole AGC file into memory instead of a VGA page.
BYTE LoadAGCImage(const char *fname, std::vector<BYTE> &pixels, WORD *iwdt, WORD *ihgt, BYTE *palptr, const char *scram);
// Port: uses a square part of an AGC picture as the window icon.
void DLSetWindowIcon(const char *fname, const char *scram, int x, int y, int size);

//-------------------------------- VGAFONT -----------------------------------

extern BYTE SolidCol;

void DefFont(void);
BYTE DLCOut(BYTE chrt, int cox, int coy, BYTE color, BYTE solid);
void DLSOut(const char *sptr, int sox, int soy, BYTE color=5, BYTE solid=0);
void DLSOutS(const char *sptr, int sox, int soy, BYTE col, BYTE scol);
void DLSOutF(const char *sptr, int sox, int soy, BYTE color, BYTE solid, BYTE form);
void DLSOutSF(const char *sptr, int sox, int soy, BYTE col, BYTE scol, BYTE form);

// The SVI text output: bcol<0 is transparent, byte 128 followed by a
// color changes the color, form 0 left 1 center 2 right.
BYTE COut(BYTE chr, int tx, int ty, BYTE fcol, int bcol);
void SOut(const char *sptr, int tx, int ty, BYTE fcol, int bcol=-1, BYTE form=0);
void SOutS(const char *sptr, int tx, int ty, BYTE fcol, BYTE scol, BYTE form=0); // with shadow

//--------------------------------- SPRITE -----------------------------------

typedef struct { BYTE spge; int sx, sy, sw, sh; BYTE *smask; } BSPRITE;
typedef struct { BSPRITE shift[4]; } ASPRITE;

int  MaskSize(int wdt, int hgt);
void CreateMask(BYTE *mbuf, BYTE spge, int sx, int sy, int wdt, int hgt);
BYTE TBMove(BYTE fpge, int frx, int fry, BYTE tpge, int tox, int toy, int wdt, int hgt);
BYTE CreateBSprite(BSPRITE *bsptr, BYTE spge, int sx, int sy, int sw, int sh);
void DestroyBSprite(BSPRITE *bsptr);
void BSprite(BSPRITE *bsptr, BYTE tpge, int tx, int ty);
void CreateASprite(ASPRITE *asptr, BYTE spge, int sx, int sy, int sw, int sh);
void DestroyASprite(ASPRITE *asptr);
void ASprite(ASPRITE *asptr, BYTE tpage, int tx, int ty);

//--------------------------------- Mouse ------------------------------------

extern BYTE MSON;

int  InitMouse(void);
BYTE Mousebut(void);
int  MouseX(void);
int  MouseY(void);
void DefCBA(int cnum);
void DrawMouse(int dmx, int dmy);

//--------------------------------- SVI 1.7 ----------------------------------

extern BYTE WB1, WB2, WG1, WG2, WT1, WT2, MC1, MC2, WS1, CRD, CGN, CBL, CYL, CLB;

typedef struct { int x, y, b; char cn, xn; } COMMAND;
typedef struct { int icn; COMMAND com; } AICOM;

void DrawWindow(int x1, int y1, int x2, int y2);
void DrawWindowT(int x1, int y1, int x2, int y2, const char *tx);
void CreateZone(int num, int xco, int yco, int wdt, int hgt, BYTE acc);
void CreateIcon(int num, int xco, int yco, int width, const char *text);
void PressIcon(int num);
void ReleaseIcon(int num);
void CreateFlag(int num, int xco, int yco, BYTE *val, const char *ictx);
void CreateValB(int num, int xco, int yco, int rg1, int rg2, int stp, int *val, const char *tx, BYTE ds=0);
void CreateLstB(int num, int xco, int yco, int wdt, int hgt, int enn, int pos, int *enc, const char *desc, const char *enptr, const BYTE *lcol, int itrodc);
void CreateTxtB(int num, int xco, int yco, int wdt, int crs, char *txt);
void ClearIcons(void);
int  IconIn(int iix, int iiy);
COMMAND InCom(BYTE wfm);
int  EIcIncom(int *defic, void (*excall)()=nullptr);
AICOM AIcIncom(BYTE mdef=1);
int  FormAlert(const char *lbuf, const char *ibuf, int idef);
int  FormMenu(const char *lbuf, const char *ibuf, int idef);
void Message(const char *mstx);
BYTE Confirm(const char *cftx);
BYTE Decision(const char *dctx);
BYTE LineInput(const char *desc, char *txt, int len);
void LineInput2(const char *desc, char *txt, int len);
void DefColors(void);
void EmMessage(const char *emtxt);
void SetLanguage(BYTE nlang); // 0 English  1 German

// The file selector lists the files of the one virtual game directory that
// GetPath returns (see DOSOpen).
BYTE FileSelect(const char *msg, char *pth, char *fle);
void GetPath(char *pth);
void AddPath(char *filen, const char *pathn);
void EnforceExtension(char *fname, const char *xtn);
void AddExtension(char *fname, const char *xtn);
void GetFileName(const char *fstr, char *tstr);
void CreatePBox(BYTE opge, const char *mesg);
void UpdatePBox(BYTE opge, int pcnt);

void IMsgOut(const char *msgt);
BYTE InitSVI(BYTE lang=0);
void CloseSVI(void);

// SVI HyperHelp (A.P.E.): F1 in any dialog shows the help file topic named
// by HelpIndex ("#TOPIC"); dialogs then return -4 and redraw themselves.
extern const char *HelpIndex;
extern BYTE HelpRunning;
void Help(void);
BYTE InitSVI(const char *prgname, const char *helpfile, BYTE lang=0);

//--------------------------------- SOUND ------------------------------------

typedef struct { void *start; DWRD size; } VOCTYPE; // raw VOC data blocks

extern BYTE SDON;

int  SoundBusy(void);
#define CTStatus (SoundBusy())  // nonzero while a sound is playing

BYTE InitSound(const char *dfname, WORD irq, WORD prt);
void CloseSound(void);
BYTE LoadMultiVOC(const char *fname, VOCTYPE *vptr, int vnum, const int *flens);
void DestroyVOC(VOCTYPE *vptr);
BYTE LoadVOC(const char *fname, VOCTYPE *vptr); // one VOC file, 0 on success
void DoSound(VOCTYPE voc);

//-------------------------------- Programs ----------------------------------

// Starts another program of the game (Setup starting the game) and returns
// without waiting for it. Returns 0 on failure.
BYTE DLRunProgram(const char *name);
