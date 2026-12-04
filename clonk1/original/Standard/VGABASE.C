/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* C-Library for standard VGA mode access VGABASE Header is also used by VGA4PGE lib and obj */

/* This is purely nostalgic. Use at your own risk. No support. */

#include <dos.h>

typedef unsigned char BYTE;

int MaxX=319,MaxY=199; // standard VGA Screen Resolution

BYTE *VGARam;

int IsVGA(void)
  {
  union REGS Regs;
  Regs.x.ax=0x1a00;
  int86(0x10, &Regs, &Regs);
  if (Regs.h.al==0x1a) return 1;
  return 0;
  }

void InitVGA(void) // Initializes standard VGA mode (screen address A000h)
  {
  union REGS Regs;
  Regs.h.ah=0x00;
  Regs.h.al=0x13;
  int86(0x10,&Regs,&Regs);
  VGARam=MK_FP(0xA000,0x0000);
  }

void CloseVGA(void) // Back to textmode
  {
  union REGS Regs;
  Regs.x.ax=0x0003;
  int86(0x10,&Regs,&Regs);
  }

void LPage(BYTE pge) // A dummy function (since SVI EmFuncs use LPage)
  {
  pge++;
  }

void PPage(BYTE pge) // A dummy function
  {
  pge++;
  }

void SPixA(int tx, int ty, BYTE col)
  {
  VGARam[(ty<<8)+(ty<<6)+tx]=col;
  }

BYTE GPixA(int fx, int fy)
  {
  return   VGARam[(fy<<8)+(fy<<6)+fx];

  }
