/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Some CT-VOICE sound stuff */

/* This is purely nostalgic. Use at your own risk. No support. */

#include <dos.h>
#include <io.h>

#include <stdvga.h>

//-------------------- Extern Functions (SOUNDASM.OBJ) -----------------------

extern "C" void far CallCTVoice(struct REGPACK far *regptr);
extern "C" void far UserFunction(void interrupt far *intptr);
extern "C" void far CTVoiceAddress(char far *cptr,unsigned size);
extern "C" void far Variable(void far *StPt, void far *BsPt,void far *BlPt, void far *BtPt,void far *DoPt);

//--------------------------- Type Definitions -------------------------------

typedef struct { void *start;
		 DWRD size;
	       } VOCTYPE;

typedef struct { BYTE cvfx[20];
		 WORD doff;
		 BYTE ver1,ver2;
		 WORD idcd;
	       } VOCHEADTYPE;

//--------------------------- Global Variables -------------------------------

BYTE SDON=0;

BYTE *CTBlStart;
WORD CTStatus=0;
DWRD CTBlSize;
BYTE CTBlType;
BYTE CTContinue;
BYTE CTCardType;
void *CTAddress;

//------------------------------ Functions -----------------------------------

BYTE LoadCTDriver(char *fname) // LoadCTDriver 1.2  0: No error
  {			       //		    1: File not found
  int fhnd;		       // October 94	    2: File error
  WORD fcnt;		       //		    3: Not CT-VOICE.DRV file
  BYTE cthead[9];	       //		    4: Out of memory
  long ctsize;
  if (!DOSOpen(fname,&fhnd)) return 1;
  if (!DOSRead(fhnd,cthead,3)) { DOSClose(fhnd); return 2; } // advance to id
  if (!DOSRead(fhnd,cthead,8)) { DOSClose(fhnd); return 2; }
  cthead[8]=0;
  if (!DLSEqual(cthead,"CT-VOICE")) { DOSClose(fhnd); return 3; }
  ctsize=filelength(fhnd); if (ctsize==-1) { DOSClose(fhnd); return 2; }
  if (!(CTAddress=new BYTE [ctsize+16])) { DOSClose(fhnd); return 4; }
  DOSClose(fhnd);
  if (!DOSOpen(fname,&fhnd)) return 2;
  if (!DOSRead(fhnd,CTAddress,ctsize)) { DOSClose(fhnd); return 2; }
  DOSClose(fhnd);
  CTVoiceAddress((char far *) CTAddress, ctsize); // renew global variables
  return 0;
  }

void CloseCTDriver(void)
  {
  REGPACK RegP;
  RegP.r_bx=9;
  CallCTVoice(&RegP);
  delete [] CTAddress;
  }

BYTE SaveVOC(char *fname, VOCTYPE voc) // SaveVOC 1.0  0: No error
  {                                    //              1: Cannot create file
  int fhnd;                            // April 94     2: File error
  VOCHEADTYPE fhead;                   //              3: File too large
  DLSCopy("Creative Voice File",fhead.cvfx,19);
  fhead.cvfx[19]=0x1A;
  fhead.doff=0x1A; fhead.ver1=0x0A; fhead.ver2=0x01;
  fhead.idcd=(0x010A-0x1234)^0xFFFF;
  if (voc.size+26>65535) return 3;
  if (!DOSCreate(fname,&fhnd)) return 1;
  if (!DOSWrite(fhnd,&fhead,26)) { DOSClose(fhnd); return 2; }
  if (!DOSWrite(fhnd,voc.start,voc.size)) { DOSClose(fhnd); return 2; }
  DOSClose(fhnd);
  return 0;
  }

BYTE LoadVOC(char *fname, VOCTYPE *vptr) // LoadVOC 1.3  0: No error
  {                                      //		 1: File not found
  int fhnd; 				 // October 94   2: File error
  BYTE fbuf;				 //		 3: Not a VOC file
  VOCHEADTYPE fhead;			 //		 4: Out of memory
  long flen;                             //              5: File too large
  if (vptr->start) { delete [] vptr->start; vptr->start=0; vptr->size=0; }
  if (!DOSOpen(fname,&fhnd)) return 1;
  if (!DOSRead(fhnd,&fhead,26)) { DOSClose(fhnd); return 2; }
  // if not VOC file return 3
  flen=filelength(fhnd); if (flen==-1) { DOSClose(fhnd); return 2; }
  vptr->size=flen-fhead.doff;
  if (vptr->size>65535) { DOSClose(fhnd); return 5; }
  for (fhead.doff-=26; fhead.doff>0; fhead.doff--) // advance to first block
    if (!DOSRead(fhnd,&fbuf,1)) { DOSClose(fhnd); return 2; }
  if (!(vptr->start=new BYTE[vptr->size])) { DOSClose(fhnd); return 4; }
  if (!DOSRead(fhnd,vptr->start,vptr->size))
    { DOSClose(fhnd); delete [] vptr->start; return 2; }
  DOSClose(fhnd);
  return 0;
  }

BYTE LoadMultiVOC(char *fname, VOCTYPE *vptr, int vnum, int *flens)
  {
  int fhnd,cnt;
  BYTE fbuf;
  VOCHEADTYPE fhead;
  long flen;
  for (cnt=0; cnt<vnum; cnt++) if (vptr[cnt].start) { delete [] vptr[cnt].start; vptr[cnt].start=0; vptr[cnt].size=0; }
  if (!DOSOpen(fname,&fhnd)) return 1;
  for (cnt=0; cnt<vnum; cnt++)
    {
    if (!DOSRead(fhnd,&fhead,26)) { DOSClose(fhnd); return 2; }
    // if not VOC file return 3
    flen=flens[cnt];
    vptr[cnt].size=flen-fhead.doff;
    if (vptr[cnt].size>65535) { DOSClose(fhnd); return 5; }
    for (fhead.doff-=26; fhead.doff>0; fhead.doff--)
      if (!DOSRead(fhnd,&fbuf,1)) { DOSClose(fhnd); return 2; }
    if (!(vptr[cnt].start=new BYTE[vptr[cnt].size])) { DOSClose(fhnd); return 4; }
    if (!DOSRead(fhnd,vptr[cnt].start,vptr[cnt].size))
      { DOSClose(fhnd); delete [] vptr[cnt].start; vptr[cnt].start=0; return 2; }
    }
  DOSClose(fhnd);
  return 0;
  }

void DestroyVOC(VOCTYPE *vptr)
  {
  if (vptr->start) delete [] vptr->start;
  vptr->start=0;
  vptr->size=0;
  }

WORD CTVersion(void)
  {
  REGPACK RegP;
  RegP.r_bx=0;
  CallCTVoice(&RegP);
  return RegP.r_ax;
  }

BYTE SetPort(WORD port) // port may range from 210 to 280
  {
  REGPACK RegP;
  RegP.r_bx=1;
  RegP.r_ax=0x210+(port-210)/10*16;
  CallCTVoice(&RegP);
  if (RegP.r_ax) return 0;
  return 1;
  }

BYTE SetIRQ(WORD irq)
  {
  REGPACK RegP;
  RegP.r_bx=2;
  RegP.r_ax=irq;
  CallCTVoice(&RegP);
  if (RegP.r_ax) return 0;
  return 1;
  }

BYTE SetDMA(WORD dma)
  {
  REGPACK RegP;
  RegP.r_bx=19;
  RegP.r_ax=dma;
  CallCTVoice(&RegP);
  if (RegP.r_ax) return 0;
  return 1;
  }

BYTE InitCTDriver(void)
  {
  REGPACK RegP;
  RegP.r_bx=3;
  CallCTVoice(&RegP);
  if (RegP.r_ax) return 0;
  Variable(&CTStatus,&CTBlStart,&CTBlSize,&CTBlType,&CTContinue);
  RegP.r_bx=20;
  CallCTVoice(&RegP);
  CTCardType=RegP.r_ax & 0xff;
  return 1;
  }

void Speakers(WORD onoff)
  {
  REGPACK RegP;
  RegP.r_bx=4;
  RegP.r_ax=onoff;
  CallCTVoice(&RegP);
  }

void PlayVOC(VOCTYPE voc)
  {
  REGPACK RegP;
  RegP.r_bx=6;
  RegP.r_di=FP_OFF(voc.start);
  RegP.r_es=FP_SEG(voc.start);
  CallCTVoice(&RegP);
  }

BYTE InitSound(char *dfname, WORD irq, WORD prt)
  {
  if (LoadCTDriver(dfname)) return 0;
  if (!((SetPort(prt)==1) && (SetIRQ(irq)==1))) return 0;
  if (!InitCTDriver()) return 0;
  Speakers(1);
  SDON=1;
  return 1;
  }

void CloseSound(void)
  {
  CloseCTDriver();
  }

void DoSound(VOCTYPE voc)
  {
  if ((voc.start) && !CTStatus && SDON) PlayVOC(voc);
  }