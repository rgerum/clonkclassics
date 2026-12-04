/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard VGA DAC access */

/* This is purely nostalgic. Use at your own risk. No support. */

//-------------------------- Type Definitions --------------------------------

typedef union { struct { BYTE red, green, blue; } b; BYTE RGB[3]; } DACREG;
typedef DACREG DACARRAY[256];

//-------------------------- Program Funtcions -------------------------------

void GetDAC(int first, int num, void far *bufptr)
  {
  union REGS Regs;
  struct SREGS SRegs;
  Regs.x.ax=0x1017;
  Regs.x.bx=first;
  Regs.x.cx=num;
  Regs.x.dx=FP_OFF(bufptr);
  SRegs.es=FP_SEG(bufptr);
  int86x(0x10,&Regs,&Regs,&SRegs);
  }

void SetDAC(int first, int num, void far *bufptr)
  {
  union REGS Regs;
  struct SREGS SRegs;
  Regs.x.ax=0x1012;
  Regs.x.bx=first;
  Regs.x.cx=num;
  Regs.x.dx=FP_OFF(bufptr);
  SRegs.es=FP_SEG(bufptr);
  int86x(0x10,&Regs,&Regs,&SRegs);
  }

BYTE SaveDAC(char *fname)
  {
  DACARRAY cpal;
  int fhnd; WORD fcnt;
  GetDAC(0,256,&cpal);
  if (_dos_creat(fname,_A_NORMAL,&fhnd)!=0) return 0;
  if (!((_dos_write(fhnd,cpal,768,&fcnt)==0) && (fcnt==768)))
    { _dos_close(fhnd); return 0; }
  _dos_close(fhnd);
  return 1;
  }

BYTE LoadDAC(char *fname)
  {
  DACARRAY cpal;
  int fhnd; WORD fcnt;
  if (_dos_open(fname,_A_NORMAL,&fhnd)!=0) return 0;
  if (!((_dos_read(fhnd,cpal,768,&fcnt)==0) && (fcnt==768)))
    { _dos_close(fhnd); return 0; }
  else
    SetDAC(0,256,&cpal);
  _dos_close(fhnd);
  return 1;
  }

BYTE LoadPalette(char *fname, DACARRAY *tpal, int num)
  {
  int fhnd,cnt; WORD fcnt;
  if (_dos_open(fname,_A_NORMAL,&fhnd)!=0) return 0;
  for (cnt=0; cnt<num; cnt++)
    if (!((_dos_read(fhnd,tpal+cnt,768,&fcnt)==0) && (fcnt==768)))
      { _dos_close(fhnd); return 0; }
  _dos_close(fhnd);
  return 1;
  }

void SetColor(BYTE col, BYTE red, BYTE green, BYTE blue)
  {
  DACREG scol;
  scol.RGB[0]=red; scol.RGB[1]=green; scol.RGB[2]=blue;
  SetDAC(col,1,&scol);
  }

void FadeColor(BYTE scol, BYTE ecol)
  {
  DACARRAY cpal;
  int cnt,rcnt,dist;
  BYTE temp;
  float stepd[3];
  if (ecol<scol) { temp=scol; scol=ecol; ecol=temp; }
  GetDAC(0,256,cpal);
  dist=(ecol-scol);
  if (dist) for (cnt=0; cnt<3; cnt++) stepd[cnt]=(cpal[ecol].RGB[cnt]-cpal[scol].RGB[cnt])/dist;
  if (dist>1)
    for (cnt=scol+1; cnt<ecol; cnt++)
      for (rcnt=0; rcnt<3; rcnt++)
	cpal[cnt].RGB[rcnt]=cpal[scol].RGB[rcnt]+stepd[rcnt]*(cnt-scol);
  SetDAC(0,256,cpal);
  }


void FadeDAC(DACARRAY fpal, DACARRAY tpal, int wait)
  {
  DACARRAY crpal;
  int cnt,cnt2,cnt3;
  for (cnt=0; (cnt<100) && !kbhit(); cnt++)
    {
    for (cnt2=0; cnt2<256; cnt2++)
      for (cnt3=0; cnt3<3; cnt3++)
	crpal[cnt2].RGB[cnt3]=fpal[cnt2].RGB[cnt3]+cnt*(tpal[cnt2].RGB[cnt3]-fpal[cnt2].RGB[cnt3])/100;
    SetDAC(0,256,&crpal);
    delay(wait);
    }
  }