/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Some stuff for accessing the Alpha Graphics file format. */

/* This is purely nostalgic. Use at your own risk. No support. */

//-------------------------- Type Definitions --------------------------------

typedef struct AGCHEADER { char id[3];
			   BYTE ver[2];
			   WORD wdt,hgt;
			   BYTE cpal[768];
			 };

typedef struct AGCTYPE { AGCHEADER head;
			 BYTE *buf;
		       };

//------------------------------ Functions -----------------------------------

extern BYTE NewAGC(AGCTYPE *agc, DWRD iwdt, DWRD ihgt, BYTE ver);
extern void DestroyAGC(AGCTYPE *agc);
extern BYTE CopyAGC(AGCTYPE *fagc, AGCTYPE *tagc);
extern void AGCSPix(AGCTYPE *agc, WORD x, WORD y, BYTE nval);
extern BYTE AGCGPix(AGCTYPE *agc, WORD x, WORD y);
extern void ScrambleAGC(AGCTYPE *agc, BYTE *scram);
extern BYTE LoadAGC(char *fname, AGCTYPE *agc, BYTE *scram);
extern BYTE SaveAGC(char *fname, AGCTYPE *agc, BYTE *scram, BYTE ver);
extern char *AGCErrMsg(BYTE errnum);

extern void AGC2Page(AGCTYPE *agc, BYTE tpge, WORD tx, WORD ty);
extern BYTE Page2AGC(AGCTYPE *agc, BYTE fpge, WORD fx, WORD fy, WORD wdt, WORD hgt);
extern BYTE LoadAGC2Page(char *fname, BYTE tpge, WORD tx, WORD ty, WORD *iwdt, WORD *ihgt, BYTE *palptr, BYTE *scram);
extern BYTE SaveAGCFrPage(char *fname, BYTE fpge, WORD fx, WORD fy, WORD iwdt, WORD ihgt, BYTE *scram, BYTE ver);

extern BYTE SaveAGCFrPageOld(char *fname, BYTE fpge, int fx, int fy, WORD wdt, WORD hgt, BYTE *palptr, BYTE *scram);
extern BYTE LoadAGC2PageOld(char *fname, BYTE tpge, int tx, int ty, WORD *iwdt, WORD *ihgt, BYTE *palptr, BYTE *scram);
extern BYTE LoadAGC2PageStdOld(char *fname, BYTE tpge);
