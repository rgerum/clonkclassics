/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Basic classes for rectangles and vertex outlines */

/* 4.07: no C4Shape constructor, Default, Clear, AddVertex or
   GetVertexX/Y, and C4Rect has only Overlap. */

#include <C4Include.h>
#include <C4LandscapeInline.h>
#include <math.h>

// 4.07: 0x42bd10
bool C4Rect::Overlap(C4Rect &rTarget)
  {
  if (x+Wdt-1<rTarget.x) return false;
  if (x>rTarget.x+rTarget.Wdt-1) return false;
  if (y+Hgt-1<rTarget.y) return false;
  if (y>rTarget.y+rTarget.Hgt-1) return false;
  return true;
  }

// 4.07: 0x42bd70
void C4Shape::Rotate(int iAngle)
  {
  int cnt,nvtx,nvty,rdia;
  double mtx[4],dang;
  // 4.07: one multiplication with the folded constant pi/180 (0x444220),
  // pi being 3.1415926535 as in Planet
  dang=(double)iAngle*(3.1415926535/180.0);

  // Calculate rotation matrix
  // Port: 4.07 keeps the matrix on the x87 stack in extended precision
  // (only the cosine used for nvty is rounded to double); here everything
  // is double. The truncated results only differ when a product lands
  // within ~1e-16 of an integer, which the inexact pi avoids at the
  // right angles.
  mtx[0]=cos(dang); mtx[1]=-sin(dang);
  mtx[2]=sin(dang); mtx[3]= cos(dang);
  // Rotate vertices
  for (cnt=0; cnt<VtxNum; cnt++)
    {
    nvty= (int) ( mtx[2]*VtxX[cnt] + mtx[3]*VtxY[cnt] );
    nvtx= (int) ( mtx[0]*VtxX[cnt] + mtx[1]*VtxY[cnt] );
    VtxX[cnt]=nvtx; VtxY[cnt]=nvty;
    }

  // Enlarge Rect
  rdia= (int) sqrt((double)(x*x+y*y)) + 2;
  x=-rdia;
  y=-rdia;
  Wdt=2*rdia;
  Hgt=2*rdia;
  }

// 4.07: 0x42be40
void C4Shape::Stretch(int iPercent)
  {
  int cnt;
  x=x*iPercent/100;
  y=y*iPercent/100;
  Wdt=Wdt*iPercent/100;
  Hgt=Hgt*iPercent/100;
  FireTop=FireTop*iPercent/100;
  for (cnt=0; cnt<VtxNum; cnt++)
    {
    VtxX[cnt]=VtxX[cnt]*iPercent/100;
    VtxY[cnt]=VtxY[cnt]*iPercent/100;
    }
  }

// 4.07: 0x42bf20
void C4Shape::Jolt(int iPercent)
  {
  int cnt;
  y=y*iPercent/100;
  Hgt=Hgt*iPercent/100;
  FireTop=FireTop*iPercent/100;
  for (cnt=0; cnt<VtxNum; cnt++)
    VtxY[cnt]=VtxY[cnt]*iPercent/100;
  }

// 4.07: 0x42bfb0
void C4Shape::GetVertexOutline(C4Rect &rRect)
  {
  int cnt;
  rRect.x=rRect.y=rRect.Wdt=rRect.Hgt=0;
  for (cnt=0; cnt<VtxNum; cnt++)
    {
		// Extend left
    if (VtxX[cnt]<rRect.x)
      {
      rRect.Wdt+=rRect.x-VtxX[cnt];
      rRect.x=VtxX[cnt];
      }
		// Extend right
    else if (VtxX[cnt]>rRect.x+rRect.Wdt)
      { rRect.Wdt=VtxX[cnt]-rRect.x; }

		// Extend up
    if (VtxY[cnt]<rRect.y)
      {
      rRect.Hgt+=rRect.y-VtxY[cnt];
      rRect.y=VtxY[cnt];
      }
		// Extend down
    else if (VtxY[cnt]>rRect.y+rRect.Hgt)
      { rRect.Hgt=VtxY[cnt]-rRect.y; }
    }

  rRect.Hgt+=rRect.y-y;
  rRect.y=y;

  }

// 4.07: 0x42c050
BOOL C4Shape::Attach(int &cx, int &cy, BYTE cnat_pos)
  {
	// Adjust given position to one pixel before contact
	// at vertices matching CNAT request.

  const int AttachRange=5;

  BOOL fAttached=FALSE;

  int vtx,xcnt,ycnt,xcrng,ycrng,xcd,ycd;
  int motion_x=0; BYTE cpix;

  for (vtx=0; vtx<VtxNum; vtx++)
    if (VtxCNAT[vtx] & cnat_pos)
      {
      xcd=ycd=0;
      switch (cnat_pos)
        {
        case CNAT_Top:    ycd=-1; break;
        case CNAT_Bottom: ycd=+1; break;
        case CNAT_Left:   xcd=-1; break;
        case CNAT_Right:  xcd=+1; break;
        }
      xcrng=AttachRange*xcd*(-1); ycrng=AttachRange*ycd*(-1);
      for (xcnt=xcrng,ycnt=ycrng; (xcnt!=-xcrng) || (ycnt!=-ycrng); xcnt+=xcd,ycnt+=ycd)
        if (GBackSolid(cx+VtxX[vtx]+xcnt+xcd,cy+VtxY[vtx]+ycnt+ycd))
          {
          cpix=GBackPix(cx+VtxX[vtx]+xcnt+xcd,cy+VtxY[vtx]+ycnt+ycd);
					AttachMat=PixCol2MatInline(cpix);
					// Vehicle material: the shade gives the motion (-1..+1)
          if (AttachMat==MVehic)
            motion_x=((PixCol2MatInline(cpix)==MNone) ? 0 : (cpix & (IFT-1)) % C4M_ColsPerMat)-1;

          cx+=xcnt; cy+=ycnt;
          fAttached=1;
          break;
          }
      }

  cx+=motion_x;

  return fAttached;
  }

// 4.07: 0x42c2d0
BOOL C4Shape::LineConnect(int tx, int ty, int cvtx, int ld)
	{
	if (VtxNum<2) return FALSE;

	// No modification
	if ((VtxX[cvtx]==tx) && (VtxY[cvtx]==ty)) return TRUE;

	// Check new path
	int ix,iy;
	if (PathFree(tx,ty,VtxX[cvtx+ld],VtxY[cvtx+ld],&ix,&iy))
		{
		// Okay, set vertex
		VtxX[cvtx]=tx; VtxY[cvtx]=ty;
		return TRUE;
		}
	else
		{
		// Intersected, find bend vertex
		int cix,ciy,irange=8;
		int cnt;
		for (cnt=0; cnt<4; cnt++)
			{
			cix=ix-irange/2+irange*(cnt%2);
			ciy=iy-irange/2+irange*(cnt/2);
			if (PathFree(cix,ciy,tx,ty)
			 && PathFree(cix,ciy,VtxX[cvtx+ld],VtxY[cvtx+ld]))
			  break;
			}
		if (cnt>=4) return FALSE; // Found no bend vertex
		// Insert bend vertex
		if (ld>0)
			{
		  if (!InsertVertex(cvtx+1,cix,ciy)) return FALSE;
			}
		else
			{
			if (!InsertVertex(cvtx,cix,ciy)) return FALSE;
			cvtx++;
			}
		// Okay, set vertex
		VtxX[cvtx]=tx; VtxY[cvtx]=ty;
		return TRUE;
		}
	}

// 4.07: 0x42c440
BOOL C4Shape::InsertVertex(int iPos, int tx, int ty)
	{
	if (VtxNum+1>C4D_MaxVertex) return FALSE;
	// Insert vertex before iPos
	for (int cnt=VtxNum; cnt>iPos; cnt--)
		{ VtxX[cnt]=VtxX[cnt-1]; VtxY[cnt]=VtxY[cnt-1]; }
	VtxX[iPos]=tx; VtxY[iPos]=ty;
	VtxNum++;
	return TRUE;
	}

// 4.07: 0x42c4a0
BOOL C4Shape::RemoveVertex(int iPos)
	{
	if (!Inside(iPos,0,VtxNum-1)) return FALSE;
	for (int cnt=iPos; cnt+1<VtxNum; cnt++)
		{ VtxX[cnt]=VtxX[cnt+1]; VtxY[cnt]=VtxY[cnt+1]; }
	VtxNum--;
	return TRUE;
	}

// 4.07: 0x42c4f0
BOOL C4Shape::CheckContact(int cx, int cy)
	{
	// Check all vertices at given object position.
	// Return TRUE on any contact.

  for (int cvtx=0; cvtx<VtxNum; cvtx++)
		if (GBackSolid(cx+VtxX[cvtx],cy+VtxY[cvtx]))
			return TRUE;

  return FALSE;
  }

// 4.07: 0x42c5c0
int C4Shape::ContactCheck(int cx, int cy)
	{
	// Check all vertices at given object position.
	// Set ContactCNAT and ContactCount.
	// Set VtxContactCNAT and VtxContactMat.
	// Return ContactCount.

  ContactCNAT=CNAT_None;
	ContactCount=0;

  for (int cvtx=0; cvtx<VtxNum; cvtx++)
    {

		VtxContactCNAT[cvtx]=CNAT_None;
    VtxContactMat[cvtx]=GBackMat(cx+VtxX[cvtx],cy+VtxY[cvtx]);

		// 4.07: the center and top tests call PixCol2Mat (0x4137d0), the
		// others inline it; both are the same function
		if (MatDensity(PixCol2Mat(GBackPix(cx+VtxX[cvtx],cy+VtxY[cvtx])))>=C4M_Solid)
      {
      ContactCNAT |= VtxCNAT[cvtx];
      VtxContactCNAT[cvtx]|=CNAT_Center;
      ContactCount++;
      // Vertex center contact, now check top,bottom,left,right
      if (MatDensity(PixCol2Mat(GBackPix(cx+VtxX[cvtx],cy+VtxY[cvtx]-1)))>=C4M_Solid)
        VtxContactCNAT[cvtx]|=CNAT_Top;
      if (GBackSolid(cx+VtxX[cvtx],cy+VtxY[cvtx]+1))
        VtxContactCNAT[cvtx]|=CNAT_Bottom;
      if (GBackSolid(cx+VtxX[cvtx]-1,cy+VtxY[cvtx]))
        VtxContactCNAT[cvtx]|=CNAT_Left;
      if (GBackSolid(cx+VtxX[cvtx]+1,cy+VtxY[cvtx]))
        VtxContactCNAT[cvtx]|=CNAT_Right;
      }
    }

  return ContactCount;
  }
