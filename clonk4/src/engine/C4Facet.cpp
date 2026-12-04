/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A piece of a DirectDraw surface */

#include <C4Include.h>
#include <StdDDrawPort.h>

// 4.07: 0x401f60
void C4Facet::Set(C4Facet &rFct, SURFACE nsfc, int nx, int ny, int nwdt, int nhgt)
  {
  rFct.Surface=nsfc; rFct.X=nx; rFct.Y=ny; rFct.Wdt=nwdt; rFct.Hgt=nhgt;
  // 4.07: an empty facet has no surface
  if ((nwdt<1) || (nhgt<1)) rFct.Surface=NULL;
  }

// 4.07: 0x401fa0
void C4Facet::DrawFast(C4Facet &rFct, SURFACE sfcTarget, int iX, int iY)
  {
  BlitFast(rFct.Surface,rFct.X,rFct.Y,sfcTarget,iX,iY,rFct.Wdt,rFct.Hgt);
  }

// 4.07: 0x401fd0
BOOL C4Facet::DrawTile(C4Facet &rFct, SURFACE sfcTarget, int iX, int iY, int iWdt, int iHgt)
  {
  int iTX,iTY,iBlitWdt,iBlitHgt;
  // 4.07 bug: as in BlitSurfaceTile, the loops stop one pixel early
  for (iTY=iY; iTY<iY+iHgt-1; iTY+=iBlitHgt)
    {
    iBlitHgt=Min(rFct.Hgt,iY+iHgt-iTY);
    for (iTX=iX; iTX<iX+iWdt-1; iTX+=iBlitWdt)
      {
      iBlitWdt=Min(rFct.Wdt,iX+iWdt-iTX);
      if (!Blit(rFct.Surface,rFct.X,rFct.Y,iBlitWdt,iBlitHgt,sfcTarget,iTX,iTY,iBlitWdt,iBlitHgt,FALSE))
        return FALSE;
      }
    }
  return TRUE;
  }

// 4.07: 0x4020a0
BOOL C4Facet::Draw(C4Facet &rFct, SURFACE sfcTarget, int iPhaseX, int iPhaseY, int iX, int iY)
  {
  int iCall;
  RECT frect,trect;
  // 4.07: calls the surface's Blt directly (DDBLT_KEYSRC)
  SetRect(frect,rFct.X+rFct.Wdt*iPhaseX,rFct.Y+rFct.Hgt*iPhaseY,
                rFct.X+rFct.Wdt*(iPhaseX+1),rFct.Y+rFct.Hgt*(iPhaseY+1));
  SetRect(trect,iX,iY,iX+rFct.Wdt,iY+rFct.Hgt);
  while (!(iCall=SfcCall(DDSurfaceBlt(sfcTarget,&trect,rFct.Surface,&frect,DDBLT_KEYSRC))));
  return (iCall>=0);
  }

// 4.07: 0x402170
BOOL C4Facet::DrawX(C4Facet &rFct, SURFACE sfcTarget, int iPhaseX, int iPhaseY, int iX, int iY, int iWdt, int iHgt)
  {
  return Blit(rFct.Surface,
              rFct.X+rFct.Wdt*iPhaseX,rFct.Y+rFct.Hgt*iPhaseY,rFct.Wdt,rFct.Hgt,
              sfcTarget,
              iX,iY,iWdt,iHgt,TRUE);
  }

// 4.07: 0x4021c0
BOOL C4Facet::DrawAspect(C4Facet &rFct, SURFACE sfcTarget, int iPhaseX, int iPhaseY, int iX, int iY, int iWdt, int iHgt)
  {
  // Valid parameter check
  if ((rFct.Wdt<1) || (rFct.Hgt<1)) return FALSE;
  // Adjust for fixed aspect ratio
  int iRatioWdt=100*iWdt/rFct.Wdt, iRatioHgt=100*iHgt/rFct.Hgt;
  // By height
  if (iRatioWdt<iRatioHgt)
    {
    int iNewHgt=iWdt*rFct.Hgt/rFct.Wdt;
    iY+=(iHgt-iNewHgt)/2;
    iHgt=iNewHgt;
    }
  // By width
  else if (iRatioHgt<iRatioWdt)
    {
    int iNewWdt=iHgt*rFct.Wdt/rFct.Hgt;
    iX+=(iWdt-iNewWdt)/2;
    iWdt=iNewWdt;
    }
  // Draw
  return DrawX(rFct,sfcTarget,iPhaseX,iPhaseY,iX,iY,iWdt,iHgt);
  }
