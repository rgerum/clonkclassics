/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 2.0 Debakel Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

typedef struct { BYTE id[3]; char kcom[20]; DWRD regd; BYTE sfxa; WORD sirq,sprt; } CNFGTYPE;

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
  if (setall)
    {
    conf.regd=0;
    conf.sfxa=0;
    conf.sirq=5;
    conf.sprt=220;
    ctvpath[0]=0;
    }
  }

BYTE LoadConfig(void)
  {
  int fhnd;
  WORD fcnt;
  if (!DOSOpen("DEBAKEL.CFG",&fhnd)) return 0;
  if (!DOSRead(fhnd,&conf,sizeof(CNFGTYPE))) { DOSClose(fhnd); return 0; }
  if (_dos_read(fhnd,ctvpath,255,&fcnt)!=0) { DOSClose(fhnd); ctvpath[0]=0; return 0; }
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

BYTE Regd(void)
  {
  if (conf.regd==3222987523) return 1;
  return 0;
  }