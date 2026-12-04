/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 2.0 Debakel Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

/* Ported to modern systems (SDL2) in 2026. The game code is kept as close
   to the 1994 original as possible; the DOS and VGA specific parts live
   in dl/. Changes are marked with "Port:". */

#pragma pack(push,1) // Port: keep the 32 byte DEBAKEL.CFG layout of the DOS version
typedef struct { BYTE id[3]; char kcom[20]; DWRD regd; BYTE sfxa; WORD sirq,sprt; } CNFGTYPE;
#pragma pack(pop)
static_assert(sizeof(CNFGTYPE)==32,"DEBAKEL.CFG layout");

CNFGTYPE conf; char ctvpath[256];

void DefConfig(BYTE setall)
  {
  conf.id[0]='C'; conf.id[1]='F'; conf.id[2]='G';
  conf.kcom[0]=121; conf.kcom[1]=120; conf.kcom[2]=99;
  conf.kcom[3]=97;  conf.kcom[4]=115; conf.kcom[5]=100;
  conf.kcom[6]=113; conf.kcom[7]=119; conf.kcom[8]=101;
  conf.kcom[9]=27;
  conf.kcom[10]=49; conf.kcom[11]=50; conf.kcom[12]=51;
  conf.kcom[13]=52; conf.kcom[14]=53; conf.kcom[15]=54;
  conf.kcom[16]=55; conf.kcom[17]=56; conf.kcom[18]=57;
  conf.kcom[19]=45;
  DLLocalizeKeys(conf.kcom); // Port: same key positions on non-German keyboards
  if (setall)
    {
    conf.regd=0;
    conf.sfxa=1; // Port: sound works without any setup now
    conf.sirq=5;
    conf.sprt=220;
    ctvpath[0]=0;
    }
  }

BYTE LoadConfig(void)
  {
  int fhnd;
  unsigned fcnt;
  if (!DOSOpen("DEBAKEL.CFG",&fhnd)) return 0;
  if (!DOSRead(fhnd,&conf,sizeof(CNFGTYPE))) { DOSClose(fhnd); return 0; }
  fcnt=DOSReadMax(fhnd,ctvpath,255); // Port: was _dos_read
  ctvpath[fcnt]=0;
  DOSClose(fhnd);
  if (!DLSEqual(conf.id,"CFG")) return 0;
  return 1;
  }

BYTE SaveConfig(void)
  {
  int fhnd,cnt;
  if (!DOSCreate("DEBAKEL.CFG",&fhnd)) return 0;
  if (!DOSWrite(fhnd,&conf,sizeof(CNFGTYPE))) { DOSClose(fhnd); return 0; }
  if (!DOSWrite(fhnd,ctvpath,DLSLen(ctvpath))) { DOSClose(fhnd); return 0; }
  DOSClose(fhnd);
  return 1;
  }

// Port: the game is free now and starts registered. With --shareware it
// behaves like the 1994 shareware version (time limit, no saving, only the
// "Debakel" scenarios until the password is entered).
BYTE Shareware=0;

BYTE Regd(void)
  {
  if (!Shareware) return 1;
  if (conf.regd==3222987523) return 1;
  return 0;
  }