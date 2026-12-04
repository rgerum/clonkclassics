/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* More standard VGA stuff */

/* This is purely nostalgic. Use at your own risk. No support. */

#include <dos.h>

typedef unsigned char BYTE;

//-------------------------- STDVGA Functions --------------------------------

int MaxX=319,MaxY=199; // VGA4PGE Screen Resolution

int IsVGA(void)
  {
  union REGS Regs;
  Regs.x.ax=0x1a00;
  int86(0x10, &Regs, &Regs);
  if (Regs.h.al==0x1a) return 1;
  return 0;
  }

void CloseVGA(void)
  {
  union REGS Regs;
  Regs.x.ax=0x0003;
  int86(0x10,&Regs,&Regs);
  }

//-------------------------- VGA4PGE Functions ------------------------------

extern void B4Move(BYTE fpge,int fx,int fy,BYTE tpge,int tx,int ty,BYTE wdt,BYTE hgt);

void CPageY(BYTE fpge, BYTE fy, BYTE tpge, BYTE ty, BYTE hgt)
  {
  B4Move(fpge,0,fy,tpge,0,ty,40,hgt);
  B4Move(fpge,40,fy,tpge,40,ty,40,hgt);
  }

/*int BMVX1=0,BMVX2=(MaxX+1)/4-1,BMVY1=0,BMVY2=MaxY;

void B4MoveV(BYTE fpge,int fx,int fy,BYTE tpge,int tx,int ty,BYTE wdt,BYTE hgt)
  {
  if (ty<BMVY1) if (ty+hgt>BMVY1) { hgt+=(ty-BMVY1); fy-=(ty-BMVY1); ty=BMVY1; } else return;
  if (ty>BMVY2) return; if (ty+hgt-1>BMVY2) hgt-=(ty+hgt-1-BMVY2);
  if (tx<BMVX1) if (tx+wdt>BMVX1) { wdt+=(tx-BMVX1); fx-=(tx-BMVX1); tx=BMVX1; } else return;
  if (tx>BMVX2) return; if (tx+wdt-1>BMVX2) wdt-=(tx+wdt-1-BMVX2);
  B4Move(fpge,fx,fy,tpge,tx,ty,wdt,hgt);
  }*/