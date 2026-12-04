/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard helpers and utilities */

/* This is purely nostalgic. Use at your own risk. No support. */

typedef unsigned char     BYTE;
typedef unsigned int      WORD;
typedef unsigned long int DWRD;

extern BYTE Inside(long ival, long lbound, long rbound);
extern long BoundBy(long bval, long lbound, long rbound);
extern void Swap(int &int1, int &int2);
extern long Max(long val1, long val2);
extern long Min(long val1, long val2);
extern long Max3(long val1, long val2, long val3);
extern long Min3(long val1, long val2, long val3);
extern long Max4(long val1, long val2, long val3, long val4);
extern long Min4(long val1, long val2, long val3, long val4);
extern long Abs(long val);
extern int  Sign(int val);
extern void Toggle(BYTE &tbyte);
extern void SetBit(BYTE &tbyte, BYTE bit);
extern void UnSetBit(BYTE &tbyte, BYTE bit);
extern BYTE GetBit(BYTE tbyte, BYTE bit);
extern void ToggleBit(BYTE &tbyte, BYTE bit);
extern void SetBBit(BYTE *buf, WORD bitn);
extern BYTE GetBBit(BYTE *buf, WORD bitn);
extern void ToggleBBit(BYTE *buf, WORD bitn);
extern void FillMem(BYTE *bptr, DWRD cnt, BYTE val);
extern void ZeroMem(BYTE *bptr, DWRD cnt);
extern BYTE MemEqual(BYTE *ptr1, BYTE *ptr2, DWRD cnt);
extern void MemCopy(BYTE *fptr, BYTE *tptr, DWRD cnt);
extern float PathC(int fc, int tc, float pc);

extern int  SLen(char *sptr);
extern void SCopy(char *src, char *trg, int maxn=500);
extern void SCopyB(char *src, char *trg, int maxn=500);
extern BYTE SEqual(char *str1, char *str2);
extern void Capitalize(char *str);

extern BYTE RTCRead(BYTE address);
extern void RTCWrite(BYTE address, BYTE contents);
extern BYTE RTCTime(BYTE address);

extern BYTE DOSAllocmem(BYTE **bufptr, DWRD size);
extern void DOSFreemem(BYTE **bufptr);

extern BYTE DOSOpen(char *fname, int *fhnd);
extern BYTE DOSCreate(char *fname, int *fhnd);
extern void DOSClose(int fhnd);
extern BYTE DOSRead(int fhnd, void *fbuf, WORD fbtr);
extern BYTE DOSWrite(int fhnd, void *fbuf, WORD fbtw);
extern BYTE DeleteFile(char *fname);
extern BYTE FloppyProtected(int drive);
