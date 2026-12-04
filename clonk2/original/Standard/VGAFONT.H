/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* The good old 3x5 pixel font in standard VGA */

/* This is purely nostalgic. Use at your own risk. No support. */

//------------------------------ Constants ----------------------------------

const int MaxSOut=80;

//--------------------------- Global Variables ------------------------------

DWRD fnbas[35];
BYTE fntdef=0;
BYTE SolidCol=0;

//------------------------------ Functions ----------------------------------

void DefFont(void)
  {
  static char *lines2[35]={"nn    x x x  xx  x x    x   xx  ", // Chrs 32-41
			   "nn    x x x xxx    x    x  x  x ",
			   "nn    x    x xx x x        x  x ",
			   "nn           xxx x         x  x ",
			   "nn    x      xx  x x        xx  ",
			   "nn                 xxxx x xxxxxx", // Chrs 42-51
			   "nnx x x            xx xxx   x  x",
			   "nn x xxx   xxx    x x x x xxx xx",
			   "nnx x x  x       x  x x x x    x",
			   "nn      x      x x  xxxxxxxxxxxx",
			   "nnx  xxxxxxxxxxxxxxx        x   ", // Chrs 52-61
			   "nnx xx  x    xx xx x x  x  x xxx",
			   "nnxxxxxxxxx x xxxxxx      x     ",
			   "nn  x  xx x x x x  x x  x  x xxx",
			   "nn  xxxxxxx x xxx  x   x    x   ",
			   "nnx  xx  x  x xx xxxxx xxxxxxxxx", // Chrs 62-71
			   "nn x   xx xx xx xx  x xx  x  x  ",
			   "nn  x x  x x xxx x  x xxx xx x x",
			   "nn x       xxxx xx  x xx  x  x x",
			   "nnx   x    x xxxxxxxxx xxxx  xxx",
			   "nnx xxxxxxxx xx  x xx xxxxxxxxxx", // Chrs 72-81
			   "nnx x x   xx xx  xxxxxxx xx xx x",
			   "nnxxx x   xxx x  xxxxxxx xxxxx x",
			   "nnx x x x xx xx  x xxxxx xx  xxx",
			   "nnx xxxx x x xxxxx xx xxxxx  xxx",
			   "nnxxxxxxxxxx xx xx xx xx xxxx xx", // Chrs 82-91
			   "nnx xx   x x xx xx xx xx x  x x ",
			   "nnxxxxxx x x xx xxxx x  x  x  x ",
			   "nnxx   x x x xx xxxxx x x x   x ",
			   "nnx xxxx x xxx x x xx x x xxx xx",
			   "nnx  xx                x xx xx x", // Chrs 92-101
			   "nnx   x                 x       ",
			   "nn x  x                x xxxxx x",
			   "nn  x x                xxxx xx x",
			   "nn  xxx    xxx         x xxxxxxx"};

  int lcnt,bcnt;
  for (lcnt=0; lcnt<35; lcnt++)         // not used: 38,94,96,97,98
    {
    fnbas[lcnt]=0;
    for (bcnt=0; bcnt<32; bcnt++)
      {
      fnbas[lcnt]<<=1;
      if (*(lines2[lcnt]+bcnt)!=32)
	fnbas[lcnt]|=1;
      }
    }
  fntdef=1;
  }

//-------------------------- Character Output --------------------------------

BYTE DLCOut(BYTE chrt, int cox, int coy, BYTE color, BYTE solid)
  {
  int lcnt,bcnt;
  DWRD lbuf;
  if (!fntdef) DefFont();
  if (Inside(chrt,97,122)) chrt-=32;
  if ((chrt==132) || (chrt==142)) chrt=99;
  if ((chrt==148) || (chrt==153)) chrt=100;
  if ((chrt==129) || (chrt==154)) chrt=101;
  if (chrt==248) chrt=64;
  if (Inside(chrt,32,101))
    {
    chrt-=32;
    for (lcnt=0; lcnt<5; lcnt++)
      {
      lbuf=fnbas[(chrt/10)*5+lcnt];
      lbuf>>=((9-chrt%10)*3);
      for (bcnt=0; bcnt<3; bcnt++)
	{
	if (lbuf & 1)
	  DLSPixF(cox+2-bcnt,coy+lcnt,color);
	if ((!(lbuf & 1)) && solid)
	  DLSPixF(cox+2-bcnt,coy+lcnt,SolidCol);
	lbuf>>=1;
	}
      }
    if (solid) DLLineF(cox+3,coy,cox+3,coy+4,SolidCol);
    return 1;
    }
  return 0;
  }
						  // WT1
void DLSOut(BYTE *sptr, int sox, int soy, BYTE color=5, BYTE solid=0)
  {
  BYTE cdn=0;
  int lenchk=0;
  for (sptr; *sptr && (lenchk<=MaxSOut); sptr++, sox+=4, lenchk++)
    {
    if (*sptr==240) // temporary !!!
      {
      if (cdn) cdn=0; else cdn=1;
      sox-=4;
      }
    else
      DLCOut(*sptr-111*cdn,sox,soy,color,solid);
    }
  }

void DLSOutS(BYTE *sptr, int sox, int soy, BYTE col, BYTE scol)
  {
  DLSOut(sptr,sox+1,soy+1,scol,0);
  DLSOut(sptr,sox,soy,col,0);
  }

void DLSOutF(BYTE *sptr, int sox, int soy, BYTE color, BYTE solid, BYTE form)
  {
  if (form==1) sox-=DLSLen(sptr)*2;	// Form: 0 left  1 center  2 right
  if (form==2) sox-=DLSLen(sptr)*4-2;
  DLSOut(sptr,sox,soy,color,solid);
  }

void DLSOutSF(BYTE *sptr, int sox, int soy, BYTE col, BYTE scol, BYTE form)
  {
  DLSOutF(sptr,sox+1,soy+1,scol,0,form);
  DLSOutF(sptr,sox,soy,col,0,form);
  }