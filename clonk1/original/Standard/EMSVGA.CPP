/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard VGA code with some EMS support? */

/* This is purely nostalgic. Use at your own risk. No support. */

//--------------------------- Include Headers --------------------------------

#include <dos.h>
#include <stdio.h>

#include <standard.h>
#include <ems.h>

extern void IMsgOut(char *txt); // This version works with SVI only.

//--------------------------- Type Definitions -------------------------------

typedef struct PAGETYPE { BYTE status; // 0 Inactive  1 BaseMem  2 EMS
			  int emshnd;
			  BYTE *ptr;
			};

//------------------------------ Constants -----------------------------------

const BYTE MaxPage=200;

//--------------------------- Global Variables -------------------------------

PAGETYPE Page[MaxPage];
BYTE CPage;

//---------------------------- STDVGA Functions ------------------------------

int MaxX=319,MaxY=199; // VGASTD Screen Resolution

BYTE IsVGA(void)
  {
  union REGS Regs;
  Regs.x.ax=0x1A00;
  int86(0x10,&Regs,&Regs);
  if (Regs.h.al==0x1A) return 1;
  return 0;
  }

void InitVGA(void)
  {
  int cnt;
  union REGS Regs;
  Regs.h.ah=0x00;
  Regs.h.al=0x13;
  int86(0x10,&Regs,&Regs);

  Page[0].ptr=(BYTE *)MK_FP(0xA000,0x0000); // Page 0 is standard VGA RAM
  Page[0].status=1;
  for (cnt=1; cnt<MaxPage; cnt++) { Page[cnt].status=0; Page[cnt].ptr=0; Page[cnt].emshnd=-1; }
  CPage=0;
  }

void CloseVGA(void) // Does not deinit pages
  {
  int cnt;
  union REGS Regs;
  Regs.x.ax=0x0003;
  int86(0x10,&Regs,&Regs);
  }

void SPixA(int tx, int ty, BYTE col)
  {
  Page[CPage].ptr[(ty<<8)+(ty<<6)+tx]=col;
  }

BYTE GPixA(int fx, int fy)
  {
  return Page[CPage].ptr[(fy<<8)+(fy<<6)+fx];
  }

void LPage(BYTE tpge)
  {
  if (Inside(tpge,0,MaxPage-1))
  switch (Page[tpge].status)
    {
    case 1: CPage=tpge; break;
    case 2:
      EMSMap(Page[tpge].emshnd,0,0);
      EMSMap(Page[tpge].emshnd,1,1);
      EMSMap(Page[tpge].emshnd,2,2);
      EMSMap(Page[tpge].emshnd,3,3);
      Page[tpge].ptr=PageAdr(0); CPage=tpge;
      break;
    }
  }

void PPage(BYTE tpge) // Physicalizes DoubleBuffer Pages
  {
  DWRD cnt;			// ASM!!!
  BYTE *fptr,*tptr;
  LPage(tpge); // only if not mapped
  if (Inside(tpge,1,MaxPage-1) && Page[tpge].status)
    for (cnt=0,fptr=Page[tpge].ptr,tptr=Page[0].ptr; cnt<64000L; cnt++,fptr++,tptr++)
      *tptr=*fptr;
  }

//---------------------------- EMSVGA Functions ------------------------------

BYTE InitPage(void)
  {
  BYTE npge;
  for (npge=1; (npge<MaxPage) && Page[npge].status; npge++);
  if (npge>=MaxPage) return 0; // No page available
  if (!(Page[npge].ptr=new BYTE[64000L]))
    {
    Page[npge].emshnd=EMSAlloc(4);
    if (Page[npge].emshnd==-1) return 0;
    Page[npge].status=2; // EMS Init OK
    }
  else
    Page[npge].status=1; // BaseMem Init OK
  return 1;
  }

int InitPages(int num)
  {
  int cnt,rval=0;
  for (cnt=0; cnt<num; cnt++) if (InitPage()) rval++;
  return rval;
  }

void DeInitPage(BYTE pge)
  {
  if (!Inside(pge,1,MaxPage-1)) return;
  switch (Page[pge].status)
    {
    case 1: delete [] Page[pge].ptr;   Page[pge].status=0; break;
    case 2: EMSFree(Page[pge].emshnd); Page[pge].status=0; break;
    }
  }

void DeInitAllPages(void)
  {
  int cnt;
  for (cnt=1; cnt<MaxPage; cnt++) DeInitPage(cnt);
  }

BYTE EMSVGAInit(BYTE pnum) // 1 Page 64K = 4 EMS Pages 16K
  {
  char ostr[50];
  int pinit;
  int cnt,basec=0,emsc=0;
  IMsgOut("Init EMSVGA 1.0");
  if (!pnum) return 1;
  pnum--;
  if (!EMSInst()) { IMsgOut("No EMM installed"); return 0; }
  sprintf(ostr,"EMM %d.%d detected",EMSVersion()/10,EMSVersion()%10);
  IMsgOut(ostr);
  sprintf(ostr,"Free EMS Pages: %d/%d (%d/%d)",EMSFreePages(),EMSPages(),EMSFreePages()/4,EMSPages()/4);
  IMsgOut(ostr);
  pinit=InitPages(pnum);
  if (pinit!=pnum)
    {
    sprintf(ostr,"%d pages allocated",pinit); IMsgOut(ostr);
    IMsgOut("Insufficient Base/EMS memory");
    DeInitAllPages();
    return 0;
    }
  for (cnt=0; cnt<MaxPage; cnt++)
    switch (Page[cnt].status)
      {
      case 1: basec++; break;
      case 2: emsc++; break;
      }
  sprintf(ostr,"Pages allocated: %d+1 Base %d EMS",basec-1,emsc);
  IMsgOut(ostr);
  return 1;
  }

void EMSVGADeInit(void)
  {
  DeInitAllPages();
  }

