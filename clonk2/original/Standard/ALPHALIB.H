/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* More graphics stuff */

/* This is purely nostalgic. Use at your own risk. No support. */

//--------------------------- Global Variables -------------------------------

extern int VPX1,VPX2,VPY1,VPY2;
extern int LnW,PnO;
extern BYTE ChM;
extern BYTE ChangeMap[256];

//------------------------------- Functions ----------------------------------

extern void DLSPix(int pxx, int pxy, BYTE pxc);
extern void DLLine(int x1, int y1, int x2, int y2, BYTE color);
extern void DLFrame(int x1, int y1, int x2, int y2, BYTE lfcol);
extern void DLCircle(int cx, int cy, int rds, BYTE ccol);
extern void DLBox(int x1,int y1,int x2,int y2,BYTE color);
extern void DLDisc(int cx, int cy, int rds, BYTE col);
extern void DLFill(int fx, int fy, BYTE col);
extern void DLCopy(BYTE frpage, int frx, int fry, BYTE topage, int tox, int toy, int width, int height, BYTE trans, int bcol);
extern void DLXCopy(BYTE fpge, int fx, int fy, BYTE tpge, int tx, int ty, int wd, int ht, float xz, float yz, BYTE trn);
extern void DLXRCopy(BYTE fpge, int fx, int fy, BYTE tpge, int tcx, int tcy, int wd, int ht, float zm, float ang, BYTE trn);
extern void DLRCopy(BYTE fpge, int fx, int fy, BYTE tpge, int tcx, int tcy, int wd, int ht, float ang, BYTE trn, int* nwd, int* nht);
extern BYTE UserLMode(DWRD iwidth, DWRD iheight, BYTE tpge);
extern BYTE SaveBMP(char *fname, BYTE fpge, BYTE dpge);
extern BYTE LoadBMP(char *fname, BYTE tpge, BYTE dpge);
