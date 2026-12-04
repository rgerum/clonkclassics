/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard VGA mouse */

/* This is purely nostalgic. Use at your own risk. No support. */

//-------------------------- Type Definitions --------------------------------

typedef unsigned char BYTE;

//-------------------------- Global Variables --------------------------------

BYTE MSON;                    // Mouse availability flag

//----------------------------- Functions ------------------------------------

int InitMouse(void)
  {
  union REGS Regs;
  Regs.x.ax=0x0000;           // Initialize Mouse Driver
  int86(0x33,&Regs,&Regs);    // Interrupt 33h Function 00h
  if (Regs.x.ax==0xffff)
    {
    MSON=1;
    return (Regs.x.bx);	      // Returns Number of Mousebuttons if Successfull
    }
  MSON=0;
  return 0;		      // Returns 0 if Failed
  }

void MouseOn(void)            // Display Mouse Cursor
  {                           // (Regular video modes only)
  union REGS Regs;
  if (MSON)
    {
    Regs.x.ax=0x0001;
    int86(0x33,&Regs,&Regs);
    }
  }

void MouseOff(void)           // Hide Mouse Cursor
  {			      // (Regular video modes only)
  union REGS Regs;
  if (MSON)
    {
    Regs.x.ax=0x0002;
    int86(0x33,&Regs,&Regs);
    }
  }

BYTE Mousebut(void)           // Returns Mouse Button Status
  { 			      // Bit 0 Left    (Value 1)
  union REGS Regs;            // Bit 1 Right   (Value 2)
  if (MSON)		      // Bit 2 Middle  (Value 4)
    {
    Regs.x.ax=0x0003;
    int86(0x33,&Regs,&Regs);
    return (Regs.x.bx);
    }
  return 0;
  }

int MouseX(void)  	      // Returns Current X Coordinate
  {
  union REGS Regs;
  if (MSON)
    {
    Regs.x.ax=0x0003;
    int86(0x33,&Regs,&Regs);
    return (Regs.x.cx/2);
    }
  return 0;
  }

int MouseY(void)              // Returns Current Y Coordinate
  {
  union REGS Regs;
  if (MSON)
    {
    Regs.x.ax=0x0003;
    int86(0x33,&Regs,&Regs);
    return (Regs.x.dx);
    }
  return 0;
  }