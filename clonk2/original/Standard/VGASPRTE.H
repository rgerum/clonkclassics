/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard VGA sprites */

/* This is purely nostalgic. Use at your own risk. No support. */

//--------------------------- Type Defintions -------------------------------

typedef struct { BYTE spge; int sx, sy, sw, sh; BYTE *smask; } BSPRITE;
typedef struct { BSPRITE shift[4]; } ASPRITE;

//-------------------------- Program Functions ------------------------------

WORD MaskSize(int wdt, int hgt)
  {
  return (wdt*hgt+7)/8;
  }

void CreateMask(BYTE *mbuf, BYTE spge, int sx, int sy, int wdt, int hgt)
  {
  WORD bmsize,bcnt,btcnt,pxn;
  bmsize=MaskSize(wdt,hgt);
  pxn=0; DLLPage(spge);
  for (bcnt=0; bcnt<bmsize; bcnt++)
    {
    *(mbuf+bcnt)=0;
    for (btcnt=0; btcnt<8; btcnt++)
      {
      *(mbuf+bcnt)>>=1;
      if (DLGPixF(sx+pxn%wdt,sy+pxn/wdt) && (pxn/wdt<=hgt))
	*(mbuf+bcnt)|=128;
      pxn++;
      }
    }
  }

BYTE TBMove(BYTE fpge, int frx, int fry, BYTE tpge, int tox, int toy, BYTE wdt, BYTE hgt)
  {
  WORD bmsize,bcnt,btcnt,pxn;
  BYTE *bmskp;
  bmsize=MaskSize(wdt,hgt);
  if (!(bmskp=(BYTE *) malloc(bmsize))) bmskp=0;
  else CreateMask(bmskp,fpge,frx,fry,wdt,hgt);
  BMove(fpge,frx,fry,tpge,tox,toy,wdt,hgt,FP_SEG(bmskp),FP_OFF(bmskp));
  if (bmskp) { free(bmskp); return 1; }
  return 0;
  }

void CreateCSprite(BYTE pge, int sx, int sy, int sw, int sh)
  {
  int cnt;
  DLLPage(pge); DLBoxF(sx+sw,sy,sx+4*(sw+4)-1,sy+sh-1,0);
  for (cnt=0; cnt<3; cnt++)
    DLCopyF(pge,sx,sy,pge,sx+sw+4+(sw+4)*cnt+1+cnt,sy,sw,sh,0);
  }

inline void CSprite(BYTE fpge, int sx, int sy, BYTE tpge, int tx, int ty, BYTE sw, BYTE sh)
  {
  TBMove(fpge,sx+(sw+4)*(tx%4),sy,tpge,(tx/4)*4,ty,sw+4,sh);
  }

BYTE CreateBSprite(BSPRITE *bsptr, BYTE spge, int sx, int sy, int sw, int sh)
  {
  WORD bmsize,bcnt,btcnt,pxn;
  bsptr->spge=spge;
  bsptr->sx=sx;
  bsptr->sy=sy;
  bsptr->sw=sw;
  bsptr->sh=sh;
  bmsize=MaskSize(sw,sh);
  if (!(bsptr->smask=(BYTE *) malloc(bmsize))) { bsptr->smask=0; return 0; }
  CreateMask(bsptr->smask,spge,sx,sy,sw,sh);
  return 1;
  }

void DestroyBSprite(BSPRITE *bsptr)
  {
  if (bsptr->smask) free(bsptr->smask);
  }

inline void BSprite(BSPRITE *bsptr, BYTE tpge, int tx, int ty)
  {
  BMove(bsptr->spge,bsptr->sx,bsptr->sy,tpge,BoundBy(tx,0,320-bsptr->sw),BoundBy(ty,0,200-bsptr->sh),bsptr->sw,bsptr->sh,FP_SEG(bsptr->smask),FP_OFF(bsptr->smask));
  }

void CreateASprite(ASPRITE *asptr, BYTE spge, int sx, int sy, int sw, int sh)
  {
  int cnt;
  CreateCSprite(spge,sx,sy,sw,sh);
  for (cnt=0; cnt<4; cnt++)
    CreateBSprite(&(asptr->shift[cnt]),spge,sx+(sw+4)*cnt,sy,sw+4,sh);
  }

void DestroyASprite(ASPRITE *asptr)
  {
  int cnt;
  for (cnt=0; cnt<4; cnt++) DestroyBSprite(&(asptr->shift[cnt]));
  }

void ASprite(ASPRITE *asptr, BYTE tpage, int tx, int ty)
  {
  BSprite(&(asptr->shift[tx%4]),tpage,(tx/4)*4,ty);
  }