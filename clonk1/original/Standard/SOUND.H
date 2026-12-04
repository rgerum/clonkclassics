/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Really old sound lib */

/* This is purely nostalgic. Use at your own risk. No support. */

typedef struct { void *start;
		 DWRD size;
	       } VOCTYPE;

extern BYTE SDON;
extern WORD CTStatus;

extern BYTE LoadVOC(char *fname, VOCTYPE *vptr);
extern BYTE LoadMultiVOC(char *fname, VOCTYPE *vptr, int vnum, int *flens);
extern BYTE SaveVOC(char *fname, VOCTYPE voc);
extern void DestroyVOC(VOCTYPE *vptr);
extern BYTE InitSound(char *dfname, WORD irq, WORD prt);
extern void CloseSound(void);
extern void DoSound(VOCTYPE voc);
