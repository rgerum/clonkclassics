/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* More standard VGA and EMS stuff */

/* This is purely nostalgic. Use at your own risk. No support. */

//--------------------------- STDVGA Functions ------------------------------

extern int MaxX,MaxY;
extern BYTE IsVGA(void);
extern void InitVGA(void);
extern void CloseVGA(void);
extern void SPixA(int tx, int ty, BYTE col);
extern BYTE GPixA(int fx, int fy);
extern void LPage(BYTE tpge);
extern void PPage(BYTE tpge);

//--------------------------- EMSVGA Functions ------------------------------

extern int  InitPages(int num);
extern void DeInitPage(BYTE pge);
extern void DeInitAllPages(void);
extern BYTE EMSVGAInit(BYTE pnum);
extern void EMSVGADeInit(void);
