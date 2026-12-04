/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 3.0 Radikal Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

// RedWolf Design VGA4_ASM  Header by M.Bender
// Version 1.0 January 1995 1.1 March 1995 1.2 June 1996

// The assembler routines of VGA4_ASM.ASM and VGA4.C are emulated by
// platform/vga.cpp on top of a linear copy of the VGA memory.

//------------------------------ VGA4 Functions ------------------------------

extern int MaxX,MaxY;

int IsVGA(void);
void InitVGA(void);
void CloseVGA(void);
void SPixA(int x, int y, BYTE col);
BYTE GPixA(int x, int y);
void LPage(BYTE page);
void PPage(BYTE page);
// bmask: one bit per pixel (LSB first), as created by CreateMask, or NULL
void BMove(BYTE fpge,int fx,int fy,BYTE tpge,int tx,int ty,BYTE wdt,BYTE hgt,const BYTE *bmask);
void B4Move(BYTE fpge,int fx,int fy,BYTE tpge,int tx,int ty,BYTE wdt,BYTE hgt);
void CPage(BYTE fpge, BYTE tpge);
void CPageY(BYTE fpge, BYTE fy, BYTE tpge, BYTE ty, BYTE hgt);

//------------------------------- DAC ----------------------------------------

typedef union { struct { BYTE red, green, blue; } b; BYTE RGB[3]; } COLOR;

void GetDAC(int first, int num, void *bufptr);
void SetDAC(int first, int num, void *bufptr);
void SetColor(COLOR *pal, BYTE col, BYTE red, BYTE green, BYTE blue);
void FadeColor(COLOR *pal, BYTE fcol, BYTE tcol);
void InitFadeDAC(COLOR *tpal, int steps);
BYTE FadeDAC(void);
