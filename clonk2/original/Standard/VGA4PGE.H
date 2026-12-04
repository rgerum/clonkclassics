/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Access header for asm modules */

/* This is purely nostalgic. Use at your own risk. No support. */

//---------------------------- VGA4PGE Functions -----------------------------

//extern int BMVX1,BMVX2,BMVY1,BMVY2;

extern "C" void BMove(BYTE fpge,int fx,int fy,BYTE tpge,int tx,int ty,BYTE wdt,BYTE hgt,WORD bmskps,WORD bmskpo);
extern "C" void B4Move(BYTE fpge,int fx,int fy,BYTE tpge,int tx,int ty,BYTE wdt,BYTE hgt);
extern "C" void CPage(BYTE fpge, BYTE tpge);
extern "C" void CPageTM(BYTE fpge, WORD memseg, WORD memoff);
extern "C" void CPageY(BYTE fpge, BYTE fy, BYTE tpge, BYTE ty, BYTE hgt);
