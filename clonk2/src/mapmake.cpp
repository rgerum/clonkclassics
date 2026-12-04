/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 2.0 Debakel Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

/* Ported to modern systems (SDL2) in 2026. The game code is kept as close
   to the 1994 original as possible; the DOS and VGA specific parts live
   in dl/. Changes are marked with "Port:". */

#include <stdlib.h>
#include <time.h>
#include <math.h>

#include "dl/dl.h"

extern void CMSubPercent(int pcnt);

void DLDisc(int cx, int cy, int rds, BYTE col)
  {
  int cnt,pixn,dpx,dpy;
  pixn=2*M_PI*rds;
  for (cnt=0; cnt<pixn/2; cnt++)
    {
    dpx=sin(cnt*2*M_PI/pixn)*rds;
    dpy=cos(cnt*2*M_PI/pixn)*rds;
    DLLineF(cx+dpx,cy+dpy,cx-dpx,cy+dpy,col);
    }
  }

void CreateBase(BYTE tile, int amt, int tx, int ty, int wdt, int hgt)
  {
  int cnt,cnt2,amt2,cx,cy,cx2,cy2;
  for (cnt=0; cnt<amt; cnt++)
    {
    cx=random(wdt); cy=random(hgt); amt2=random(50)+50;
    for (cnt2=0; cnt2<amt2; cnt2++)
      {
      DLDisc(tx+cx,ty+cy,random(5),tile);
      cx+=random(3)-1; cy+=random(3)-1;
      cx=BoundBy(cx,0,wdt-1); cy=BoundBy(cy,0,hgt-1);
      }
    }
  }

void InlineBase(BYTE tile, int amt, int tx, int ty, int wdt, int hgt, BYTE bcol)
  {
  const BYTE tempcol=254;
  int cnt,xcnt,ycnt;
  BYTE dok;
  for (cnt=0; cnt<amt; cnt++)
    {
    for (xcnt=tx; xcnt<tx+wdt; xcnt++)
      for (ycnt=ty; ycnt<ty+hgt; ycnt++)
	if (DLGPixF(xcnt,ycnt)==bcol)
	  {
	  dok=0;
	  if (ycnt>ty)     if ((DLGPixF(xcnt,ycnt-1)!=bcol) && (DLGPixF(xcnt,ycnt-1)!=tempcol)) dok=1;
	  if (ycnt<ty+hgt) if ((DLGPixF(xcnt,ycnt+1)!=bcol) && (DLGPixF(xcnt,ycnt+1)!=tempcol)) dok=1;
	  if (xcnt>tx)     if ((DLGPixF(xcnt-1,ycnt)!=bcol) && (DLGPixF(xcnt-1,ycnt)!=tempcol)) dok=1;
	  if (xcnt<tx+wdt) if ((DLGPixF(xcnt+1,ycnt)!=bcol) && (DLGPixF(xcnt+1,ycnt)!=tempcol)) dok=1;
	  if (dok) if (!random(2)) DLSPixF(xcnt,ycnt,tempcol);
	  }
    for (xcnt=tx; xcnt<tx+wdt-1; xcnt++)
      for (ycnt=ty; ycnt<ty+hgt-1; ycnt++)
	if (DLGPixF(xcnt,ycnt)==tempcol)
	  DLSPixF(xcnt,ycnt,tile);
    }
  }

void ReplaceAll(BYTE bcol, BYTE tile, int tx, int ty, int wdt, int hgt)
  {
  int xcnt,ycnt;
  for (xcnt=tx; xcnt<tx+wdt; xcnt++)
    for (ycnt=ty; ycnt<ty+hgt; ycnt++)
      if (DLGPixF(xcnt,ycnt)==bcol)
	DLSPixF(xcnt,ycnt,tile);
  }

void SpotMap(BYTE bcol, BYTE tile, int amt, int tx, int ty, int wdt, int hgt)
  {
  int cnt,cx,cy;
  for (cnt=0; cnt<amt; cnt++)
    {
    cx=tx+random(wdt); cy=ty+random(hgt);
    if (DLGPixF(cx,cy)==bcol)
      if (!random(2)) DLLineF(cx,cy,cx+random(2)+1,cy-random(2)-1,tile);
      else DLLineF(cx,cy,cx+random(2)+1,cy+random(2)+1,tile);
    }
  }

void CreateMap(BYTE opge, int tx, int ty, int wdt, int hgt)
  {
  const BYTE BaseCol=255;
  DLLPage(opge);
  DLViewport(tx,ty,tx+wdt-1,ty+hgt-1);
  DLBoxF(tx,ty,tx+wdt,ty+hgt,BaseCol); CMSubPercent(5);
  CreateBase(0,25,tx,ty,wdt,hgt); CMSubPercent(20);
  InlineBase(1,12,tx,ty,wdt,hgt,BaseCol); CMSubPercent(40);
  InlineBase(3,9,tx,ty,wdt,hgt,BaseCol); CMSubPercent(60);
  InlineBase(4,9,tx,ty,wdt,hgt,BaseCol); CMSubPercent(80);
  ReplaceAll(BaseCol,1,tx,ty,wdt,hgt); CMSubPercent(90);
  SpotMap(1,2,200+random(200),tx,ty,wdt,hgt); CMSubPercent(95);
  SpotMap(1,3,150+random(100),tx,ty,wdt,hgt); CMSubPercent(100);
  DLNoViewport();
  }