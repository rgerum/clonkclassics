/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* More old EMS stuff */

/* This is purely nostalgic. Use at your own risk. No support. */

extern BYTE EMMEC;

extern BYTE EMSInst();
extern int  EMSPages();
extern int  EMSFreePages();
extern WORD EMSFrameSeg();
extern BYTE *PageAdr(WORD pge);
extern int  EMSAlloc(int pages);
extern BYTE EMSMap(int handle, int logp, BYTE physp);
extern BYTE EMSFree(int handle);
extern BYTE EMSVersion();
extern BYTE EMSSaveMap(int handle);
extern BYTE EMSRestoreMap(int handle);