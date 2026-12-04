/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Access header for asm modules */

/* This is purely nostalgic. Use at your own risk. No support. */

extern int MaxX,MaxY;

extern BYTE *VGARam;

extern "C" int IsVGA(void);
extern "C" void InitVGA(void);
extern "C" void CloseVGA(void);
extern "C" void SPixA(int x, int y, BYTE col);
extern "C" BYTE GPixA(int x, int y);
extern "C" void LPage(BYTE page); // dummy
extern "C" void PPage(BYTE page); // dummy