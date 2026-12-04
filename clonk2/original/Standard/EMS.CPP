/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* EMS library */

/* This is purely nostalgic. Use at your own risk. No support. */

//-------------------------- Include Headers --------------------------------

#include <dos.h>

#include <stdvga.h>

//-------------------------- Global variables -------------------------------

BYTE EMMEC; // EMM error code buffer

//------------------------ EMS Access Functions -----------------------------

BYTE EMSInst() // Determines whether EMS and EMM are installed
  {
  static char *emm_name={"EMMXXXX0"};
  union REGS regs;
  struct SREGS sregs;
  regs.x.ax=0x3567;
  intdosx(&regs,&regs,&sregs);
  return DLSEqual((char*)MK_FP(sregs.es,10),emm_name);
  }

int EMSPages() // Determines the total number of EMS pages
  {
  union REGS regs;
  regs.h.ah=0x42;                      //    -1  error (->EMMEC)
  int86(0x67,&regs,&regs);             // other  number of pages
  if ((int) (EMMEC=regs.h.ah))
    return -1;
  else
    return regs.x.dx;
  }

int EMSFreePages() // Determines the number of free EMS pages
  {
  union REGS regs;
  regs.h.ah=0x42;
  int86(0x67,&regs,&regs);
  if ((int) (EMMEC=regs.h.ah))		//    -1  error (->EMMEC)
    return -1;                          // other  number of free pages
  else
    return regs.x.bx;
  }

WORD EMSFrameSeg() // Determines the segment address of the EMS page frame
  {
  union REGS regs;
  regs.h.ah=0x41;
  int86(0x67,&regs,&regs);
  if ((int) (EMMEC=regs.h.ah))		//    -1  error (->EMMEC)
    return -1;                          // other  page frame segment address
  else
    return regs.x.bx;
  }

BYTE *PageAdr(WORD pge) // Returns address of a physical page (0-3)
  {                     // in the EMS frame segment
  return ((BYTE*)MK_FP(EMSFrameSeg()+(pge<<10),0));
  }

int EMSAlloc(int pages) // Allocates given number of EMS pages
  {
  union REGS regs;
  regs.h.ah=0x43;
  regs.x.bx=pages;
  int86(0x67,&regs,&regs);
  if ((int) (EMMEC=regs.h.ah))		//    -1  error (->EMMEC)
    return -1;                          // other  EMS handle
  else
    return regs.x.dx;
  }

BYTE EMSMap(int handle, int logp, BYTE physp) // Sets logical page (handle, 0 to pages-1)
  {					      // to physical page (page frame, 0 to 3)
  union REGS regs;
  regs.h.ah=0x44;
  regs.h.al=physp;
  regs.x.bx=logp;                    // 0  error (->EMMEC)
  regs.x.dx=handle;                  // 1  no error
  int86(0x67,&regs,&regs);
  return !(EMMEC=regs.h.ah);
  }

BYTE EMSFree(int handle) // Frees pages allocated under handle with EMSAlloc
  {
  union REGS regs;
  regs.h.ah=0x45;
  regs.x.dx=handle;                   // 0  error (->EMMEC)
  int86(0x67,&regs,&regs);            // 1  no error
  return !(EMMEC=regs.h.ah);
  }

BYTE EMSVersion() // Return EMM version number
  {
  union REGS regs;
  regs.h.ah=0x46;
  int86(0x67,&regs,&regs);
  if ((int) (EMMEC = regs.h.ah))	//    -1  error (->EMMEC)
    return -1;                          // other  version*10
  else
    return ((regs.h.al & 15)+(regs.h.al>>4)*10);
  }

BYTE EMSSaveMap(int handle) // Saves mapping of log. and phys. pages
  {
  union REGS regs;
  regs.h.ah=0x47;
  regs.x.dx=handle;			// 0  error (->EMMEC)
  int86(0x67,&regs,&regs);		// 1  no error
  return !(EMMEC=regs.h.ah);
  }

BYTE EMSRestoreMap(int handle) // Restore page mapping
  {
  union REGS regs;
  regs.h.ah=0x48;
  regs.x.dx=handle;        		// 0  error (->EMMEC)
  int86(0x67,&regs,&regs);              // 1  no error
  return !(EMMEC=regs.h.ah);
  }
