/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A wrapper to DirectDraw */

/* 4.07: "DDrawX", free functions on globals (the globals are defined in
   C4Globals.cpp). Port: DirectDraw and GDI are emulated in memory (the
   first part of this file, see StdDDrawPort.h); the 4.07 functions below
   call the emulated methods the way they called the COM methods, with the
   same SfcCall retry loops. */

#include <Standard.h>
#include <StdDDraw.h>
#include <StdDDrawPort.h>
#include <StdFont.h>
#include <C4Log.h>

#include <climits>
#include <cmath>

StdDDrawVideo *DDrawVideo=NULL;

//====================== Port: DirectDraw in memory ===========================

static void PrimaryChanged(SURFACE sfcSurface, BOOL fFlip)
  {
  if (sfcSurface && sfcSurface->fPrimary && DDrawVideo && DDrawVideo->PrimaryChanged)
    DDrawVideo->PrimaryChanged(sfcSurface,fFlip);
  }

static SURFACE NewSurface(int iWdt, int iHgt)
  {
  if ((iWdt<1) || (iHgt<1)) return NULL;
  SURFACE sfc = new StdSurface;
  ZeroMem(sfc,sizeof(StdSurface));
  sfc->Wdt=iWdt; sfc->Hgt=iHgt;
  sfc->Pitch=DWordAligned(iWdt);
  sfc->Bits=new BYTE [sfc->Pitch*iHgt];
  ZeroMem(sfc->Bits,sfc->Pitch*iHgt);
  return sfc;
  }

HRESULT DDCreateSurface(int iWdt, int iHgt, SURFACE *lpSurface)
  {
  if (!(*lpSurface=NewSurface(iWdt,iHgt))) return DDERR_INVALIDOBJECT;
  return DD_OK;
  }

HRESULT DDCreatePrimary(int iWdt, int iHgt, SURFACE *lpPrimary)
  {
  SURFACE sfcPrimary,sfcBack;
  if (!(sfcPrimary=NewSurface(iWdt,iHgt))) return DDERR_INVALIDOBJECT;
  if (!(sfcBack=NewSurface(iWdt,iHgt))) { DDSurfaceRelease(sfcPrimary); return DDERR_INVALIDOBJECT; }
  sfcPrimary->fPrimary=TRUE;
  sfcPrimary->BackBuffer=sfcBack;
  *lpPrimary=sfcPrimary;
  return DD_OK;
  }

void DDSurfaceRelease(SURFACE sfcSurface)
  {
  if (!sfcSurface) return;
  if (sfcSurface->BackBuffer) DDSurfaceRelease(sfcSurface->BackBuffer);
  delete [] sfcSurface->Bits;
  delete sfcSurface;
  }

HRESULT DDSurfaceGetAttachedSurface(SURFACE sfcSurface, SURFACE *lpBack)
  {
  if (!sfcSurface || !sfcSurface->BackBuffer) return DDERR_INVALIDOBJECT;
  *lpBack=sfcSurface->BackBuffer;
  return DD_OK;
  }

HRESULT DDSurfaceSetColorKey(SURFACE sfcSurface, BYTE byKey)
  {
  if (!sfcSurface) return DDERR_INVALIDOBJECT;
  sfcSurface->fColorKey=TRUE; sfcSurface->ColorKey=byKey;
  return DD_OK;
  }

HRESULT DDSurfaceSetClipper(SURFACE sfcSurface, IDirectDrawClipper *pClipper)
  {
  if (!sfcSurface) return DDERR_INVALIDOBJECT;
  sfcSurface->Clipper=pClipper;
  return DD_OK;
  }

HRESULT DDSurfaceSetPalette(SURFACE sfcSurface, IDirectDrawPalette *pPalette)
  {
  if (!sfcSurface) return DDERR_INVALIDOBJECT;
  sfcSurface->Palette=pPalette;
  PrimaryChanged(sfcSurface,FALSE);
  return DD_OK;
  }

HRESULT DDSurfaceGetSurfaceDesc(SURFACE sfcSurface, int *piWdt, int *piHgt)
  {
  if (!sfcSurface) return DDERR_INVALIDOBJECT;
  *piWdt=sfcSurface->Wdt; *piHgt=sfcSurface->Hgt;
  return DD_OK;
  }

HRESULT DDSurfaceLock(SURFACE sfcSurface, BYTE **ppBits, int *piPitch, int *piWdt, int *piHgt)
  {
  if (!sfcSurface) return DDERR_INVALIDOBJECT;
  sfcSurface->LockCount++;
  *ppBits=sfcSurface->Bits; *piPitch=sfcSurface->Pitch;
  *piWdt=sfcSurface->Wdt; *piHgt=sfcSurface->Hgt;
  return DD_OK;
  }

HRESULT DDSurfaceUnlock(SURFACE sfcSurface)
  {
  if (!sfcSurface) return DDERR_INVALIDOBJECT;
  if (sfcSurface->LockCount>0) sfcSurface->LockCount--;
  // Pixels written into the front buffer are visible
  PrimaryChanged(sfcSurface,FALSE);
  return DD_OK;
  }

static BOOL RectInside(const RECT &rRect, int iWdt, int iHgt)
  {
  return (rRect.left>=0) && (rRect.top>=0) && (rRect.right<=iWdt) && (rRect.bottom<=iHgt);
  }

static BOOL RectEmpty(const RECT &rRect)
  {
  return (rRect.left>=rRect.right) || (rRect.top>=rRect.bottom);
  }

// The area of the target a blit may write: the clip list, or the surface
static BOOL TargetClip(SURFACE sfcTarget, RECT &rClip)
  {
  SetRect(rClip,0,0,sfcTarget->Wdt,sfcTarget->Hgt);
  if (sfcTarget->Clipper && sfcTarget->Clipper->fClipList)
    {
    const RECT &rList=sfcTarget->Clipper->ClipRect;
    rClip.left=Max(rClip.left,rList.left); rClip.top=Max(rClip.top,rList.top);
    rClip.right=Min(rClip.right,rList.right); rClip.bottom=Min(rClip.bottom,rList.bottom);
    }
  return !RectEmpty(rClip);
  }

HRESULT DDSurfaceBlt(SURFACE sfcTarget, const RECT *lpDestRect,
                     SURFACE sfcSource, const RECT *lpSrcRect,
                     DWORD dwFlags, BYTE byFillColor)
  {
  RECT rDest,rSrc,rClip;
  if (!sfcTarget) return DDERR_INVALIDOBJECT;
  // Target rect
  if (lpDestRect) rDest=*lpDestRect; else SetRect(rDest,0,0,sfcTarget->Wdt,sfcTarget->Hgt);
  if (RectEmpty(rDest)) return DDERR_INVALIDRECT;
  // Without a clipper the target rect must lie inside the surface
  if (!sfcTarget->Clipper && !RectInside(rDest,sfcTarget->Wdt,sfcTarget->Hgt))
    return DDERR_INVALIDRECT;
  // Colour fill
  if (dwFlags & DDBLT_COLORFILL)
    {
    if (!TargetClip(sfcTarget,rClip)) return DD_OK;
    int x1=Max(rDest.left,rClip.left),x2=Min(rDest.right,rClip.right);
    int y1=Max(rDest.top,rClip.top),y2=Min(rDest.bottom,rClip.bottom);
    for (int y=y1; y<y2; y++)
      memset(sfcTarget->Bits+sfcTarget->Pitch*y+x1,byFillColor,Max(x2-x1,0));
    PrimaryChanged(sfcTarget,FALSE);
    return DD_OK;
    }
  // Source rect
  if (!sfcSource) return DDERR_INVALIDOBJECT;
  if (lpSrcRect) rSrc=*lpSrcRect; else SetRect(rSrc,0,0,sfcSource->Wdt,sfcSource->Hgt);
  if (RectEmpty(rSrc) || !RectInside(rSrc,sfcSource->Wdt,sfcSource->Hgt))
    return DDERR_INVALIDRECT;
  BOOL fKey=FALSE; BYTE byKey=0;
  if (dwFlags & DDBLT_KEYSRC)
    {
    // 4.07? DirectDraw would fail without a source colour key; 4.07 only
    // keys surfaces made by CreateSurface, which always have one.
    fKey=sfcSource->fColorKey; byKey=sfcSource->ColorKey;
    }
  // Clip
  if (!TargetClip(sfcTarget,rClip)) return DD_OK;
  int x1=Max(rDest.left,rClip.left),x2=Min(rDest.right,rClip.right);
  int y1=Max(rDest.top,rClip.top),y2=Min(rDest.bottom,rClip.bottom);
  if ((x1>=x2) || (y1>=y2)) return DD_OK;
  int iDWdt=rDest.right-rDest.left,iDHgt=rDest.bottom-rDest.top;
  int iSWdt=rSrc.right-rSrc.left,iSHgt=rSrc.bottom-rSrc.top;
  // Source pixels, copied first if source and target are the same surface
  const BYTE *pSrc=sfcSource->Bits; int iSPitch=sfcSource->Pitch;
  BYTE *pCopy=NULL;
  if (sfcSource==sfcTarget)
    {
    pCopy=new BYTE [iSWdt*iSHgt];
    for (int y=0; y<iSHgt; y++)
      MemCopy(sfcSource->Bits+iSPitch*(rSrc.top+y)+rSrc.left,pCopy+iSWdt*y,iSWdt);
    pSrc=pCopy; iSPitch=iSWdt;
    rSrc.right-=rSrc.left; rSrc.bottom-=rSrc.top; rSrc.left=rSrc.top=0;
    }
  // Copy (stretched with the nearest pixel)
  BOOL fStretch=(iDWdt!=iSWdt) || (iDHgt!=iSHgt);
  for (int y=y1; y<y2; y++)
    {
    int sy = rSrc.top + (fStretch ? (int)((long long)(y-rDest.top)*iSHgt/iDHgt) : (y-rDest.top));
    const BYTE *pSLine=pSrc+iSPitch*sy;
    BYTE *pT=sfcTarget->Bits+sfcTarget->Pitch*y+x1;
    for (int x=x1; x<x2; x++,pT++)
      {
      int sx = rSrc.left + (fStretch ? (int)((long long)(x-rDest.left)*iSWdt/iDWdt) : (x-rDest.left));
      BYTE byPix=pSLine[sx];
      if (fKey && (byPix==byKey)) continue;
      *pT=byPix;
      }
    }
  delete [] pCopy;
  PrimaryChanged(sfcTarget,FALSE);
  return DD_OK;
  }

HRESULT DDSurfaceBltFast(SURFACE sfcTarget, int tx, int ty,
                         SURFACE sfcSource, const RECT *lpSrcRect, DWORD dwTrans)
  {
  RECT rSrc,rDest;
  if (!sfcTarget || !sfcSource) return DDERR_INVALIDOBJECT;
  // BltFast does not clip
  if (sfcTarget->Clipper) return DDERR_BLTFASTCANTCLIP;
  if (lpSrcRect) rSrc=*lpSrcRect; else SetRect(rSrc,0,0,sfcSource->Wdt,sfcSource->Hgt);
  if (RectEmpty(rSrc) || !RectInside(rSrc,sfcSource->Wdt,sfcSource->Hgt))
    return DDERR_INVALIDRECT;
  SetRect(rDest,tx,ty,tx+rSrc.right-rSrc.left,ty+rSrc.bottom-rSrc.top);
  if (!RectInside(rDest,sfcTarget->Wdt,sfcTarget->Hgt))
    return DDERR_INVALIDRECT;
  return DDSurfaceBlt(sfcTarget,&rDest,sfcSource,&rSrc,(dwTrans & DDBLTFAST_SRCCOLORKEY) ? DDBLT_KEYSRC : 0);
  }

HRESULT DDSurfaceFlip(SURFACE sfcPrimary)
  {
  if (!sfcPrimary || !sfcPrimary->BackBuffer) return DDERR_INVALIDOBJECT;
  // The surfaces keep their roles; their memory changes places
  BYTE *pBits=sfcPrimary->Bits;
  sfcPrimary->Bits=sfcPrimary->BackBuffer->Bits;
  sfcPrimary->BackBuffer->Bits=pBits;
  PrimaryChanged(sfcPrimary,TRUE);
  return DD_OK;
  }

HRESULT DDSurfaceRestore(SURFACE sfcSurface)
  {
  if (!sfcSurface) return DDERR_INVALIDOBJECT;
  return DD_OK;
  }

HRESULT DDCreateClipper(IDirectDrawClipper **lpClipper)
  {
  *lpClipper=new IDirectDrawClipper;
  ZeroMem(*lpClipper,sizeof(IDirectDrawClipper));
  return DD_OK;
  }

HRESULT DDClipperSetClipRect(IDirectDrawClipper *pClipper, const RECT *pRect)
  {
  if (!pClipper) return DDERR_INVALIDOBJECT;
  if (pRect) { pClipper->ClipRect=*pRect; pClipper->fClipList=TRUE; }
  else pClipper->fClipList=FALSE;
  return DD_OK;
  }

void DDClipperRelease(IDirectDrawClipper *pClipper)
  {
  delete pClipper;
  }

HRESULT DDCreatePalette(const BYTE *pEntries, IDirectDrawPalette **lpPalette)
  {
  *lpPalette=new IDirectDrawPalette;
  MemCopy(pEntries,(*lpPalette)->Entries,256*4);
  return DD_OK;
  }

HRESULT DDPaletteSetEntries(IDirectDrawPalette *pPalette, int iFirst, int iCount, const BYTE *pEntries)
  {
  if (!pPalette || (iFirst<0) || (iCount<0) || (iFirst+iCount>256)) return DDERR_INVALIDOBJECT;
  MemCopy(pEntries,pPalette->Entries[iFirst],iCount*4);
  // The palette of the visible primary changes at once
  if (lpDDSPrimary && (lpDDSPrimary->Palette==pPalette)) PrimaryChanged(lpDDSPrimary,FALSE);
  return DD_OK;
  }

HRESULT DDPaletteGetEntries(IDirectDrawPalette *pPalette, int iFirst, int iCount, BYTE *pEntries)
  {
  if (!pPalette || (iFirst<0) || (iCount<0) || (iFirst+iCount>256)) return DDERR_INVALIDOBJECT;
  MemCopy(pPalette->Entries[iFirst],pEntries,iCount*4);
  return DD_OK;
  }

void DDPaletteRelease(IDirectDrawPalette *pPalette)
  {
  delete pPalette;
  }

// GDI on a palette device: an RGB colour becomes the first palette entry
// nearest to it (the text colours are given as palette entries' RGB).
static BYTE GDINearestPaletteIndex(DWORD dwRGB)
  {
  BYTE pe[256][4];
  if (!lpPalette) return 0;
  DDPaletteGetEntries(lpPalette,0,256,pe[0]);
  int r=dwRGB & 0xff, g=(dwRGB>>8) & 0xff, b=(dwRGB>>16) & 0xff;
  int iBest=0,iBestDist=INT_MAX;
  for (int i=0; i<256; i++)
    {
    int dr=pe[i][0]-r,dg=pe[i][1]-g,db=pe[i][2]-b;
    int iDist=dr*dr+dg*dg+db*db;
    if (iDist<iBestDist) { iBest=i; iBestDist=iDist; if (!iDist) break; }
    }
  return (BYTE) iBest;
  }

//============================ 4.07 DDrawX ===================================

// 4.07: 0x401060
void SetRect(RECT &rect, int left, int top, int right, int bottom)
  {
  rect.left=left; rect.top=top; rect.bottom=bottom; rect.right=right;
  }

// 4.07: 0x401080
void DeInitDirectDraw()
  {
  if (lpDDSPrimary) WipeSurface(lpDDSPrimary);
  if (lpDDSBack) WipeSurface(lpDDSBack);
  if (hFont) { DeleteFont(hFont); hFont=NULL; }
  if (lpDirectDraw)
    {
    if (lpPalette) { DDPaletteRelease(lpPalette); lpPalette=NULL; }
    if (lpClipper) { DDClipperRelease(lpClipper); lpClipper=NULL; }
    // The back buffer is attached and goes with the primary
    if (lpDDSPrimary) { DDSurfaceRelease(lpDDSPrimary); lpDDSPrimary=NULL; }
    // Port: 4.07 left lpDDSBack, lpPrimary, lpBack and lpTarget dangling
    lpDDSBack=NULL; lpPrimary=lpBack=lpTarget=NULL;
    // Release DirectDraw: Port: the video back end restores the window
    if (DDrawVideo && DDrawVideo->Close) DDrawVideo->Close();
    delete lpDirectDraw; lpDirectDraw=NULL;
    }
  }

// 4.07: 0x401120
BOOL CreateDirectDraw(HWND hWnd, int iResX, int iResY)
  {
  // DirectDrawCreate
  lpDirectDraw=new IDirectDraw;
  ZeroMem(lpDirectDraw,sizeof(IDirectDraw));
  // SetCooperativeLevel(hWnd,DDSCL_EXCLUSIVE|DDSCL_FULLSCREEN)
  // Port: a resizable window (SdlVideo.cpp); nothing to do here.
  // SetDisplayMode(iResX,iResY,8): the window's logical resolution
  lpDirectDraw->iDisplayWdt=iResX; lpDirectDraw->iDisplayHgt=iResY;
  if (DDrawVideo && DDrawVideo->SetDisplayMode)
    if (!DDrawVideo->SetDisplayMode(iResX,iResY))
      { Log("DDrawX: SetDisplayMode Failed"); return FALSE; }
  return TRUE;
  }

// 4.07: 0x4011a0
BOOL CreatePrimarySurfaces()
  {
  BYTE pe[256][4];
  int cnt;
  // Black palette, last entry white
  for (cnt=0; cnt<256; cnt++) { pe[cnt][0]=pe[cnt][1]=pe[cnt][2]=0; pe[cnt][3]=0; }
  pe[255][0]=pe[255][1]=pe[255][2]=0xff;
  // Primary surface (DDSCAPS_PRIMARYSURFACE|FLIP|COMPLEX, one back buffer)
  if (DDCreatePrimary(lpDirectDraw->iDisplayWdt,lpDirectDraw->iDisplayHgt,&lpDDSPrimary)!=DD_OK)
    { Log("DDrawX: Create lpDDSPrimary Failed"); return FALSE; }
  // Back buffer
  if (DDSurfaceGetAttachedSurface(lpDDSPrimary,&lpDDSBack)!=DD_OK)
    { Log("DDrawX: Attach lpDDSBack Failed"); return FALSE; }
  // Palette (DDPCAPS_8BIT)
  if (DDCreatePalette(pe[0],&lpPalette)!=DD_OK)
    { Log("DDrawX: Create Primary Palette Failed"); return FALSE; }
  DDSurfaceSetPalette(lpDDSPrimary,lpPalette);
  // Clipper
  if (DDCreateClipper(&lpClipper)!=DD_OK)
    { Log("DDrawX: Create Primary Clipper Failed"); return FALSE; }
  return TRUE;
  }

// 4.07: 0x401300
BOOL InitDirectDraw(HWND hWnd, int iResX, int iResY)
  {
  if (!CreateDirectDraw(hWnd,iResX,iResY)) return FALSE;
  if (!CreatePrimarySurfaces()) return FALSE;
  lpPrimary=lpDDSPrimary;
  lpBack=lpDDSBack;
  WipeSurface(lpDDSPrimary);
  WipeSurface(lpBack);
  lpTarget=lpPrimary;
  ResX=iResX;
  ResY=iResY;
  NoTextClipper();
  return TRUE;
  }

// 4.07: 0x401440
BOOL InitFont(const char *szFontName, int iSize)
  {
  // Port: no DC; the font is created for the back surface
  HDC hdc=NULL;
  hFont=CreateFont(hdc,szFontName,iSize*16/10*ResY/480);
  return TRUE;
  }

// 4.07: 0x4014d0
int SfcCall(HRESULT ddrval)
  {
  if (ddrval==DD_OK) return 1;
  if (ddrval==DDERR_WASSTILLDRAWING) return 0;
  if (ddrval==DDERR_SURFACELOST)
    {
    OnSurfaceRestore();
    if (DDSurfaceRestore(lpPrimary)==DD_OK) return 0;
    }
  return -1;
  }

// 4.07: 0x401510
BOOL SurfaceSetColorKey(SURFACE sfcSurface, BYTE byCol)
  {
  int iCall;
  // DDCKEY_SRCBLT
  while (!(iCall=SfcCall(DDSurfaceSetColorKey(sfcSurface,byCol))));
  return (iCall>=0);
  }

// 4.07: 0x401570
SURFACE CreateSurface(int iWdt, int iHgt)
  {
  SURFACE sfcSurface;
  // DDSD_CAPS|DDSD_HEIGHT|DDSD_WIDTH, DDSCAPS_OFFSCREENPLAIN|DDSCAPS_SYSTEMMEMORY
  if (DDCreateSurface(iWdt,iHgt,&sfcSurface)!=DD_OK) return NULL;
  if (!SurfaceSetColorKey(sfcSurface,0))
    { DestroySurface(sfcSurface); return NULL; }
  SurfaceMemory+=iWdt*iHgt;
  SurfacesCreated++;
  SurfacesActive++;
  return sfcSurface;
  }

// 4.07: 0x401630
void DestroySurface(SURFACE sfcSurface)
  {
  int iWdt=0,iHgt=0;
  GetSurfaceSize(sfcSurface,iWdt,iHgt);
  DDSurfaceRelease(sfcSurface);
  SurfacesDestroyed++;
  SurfacesActive--;
  SurfaceMemory-=iWdt*iHgt;
  }

// 4.07: 0x401690
BOOL WipeSurface(SURFACE sfcSurface)
  {
  int iCall;
  // Blt(NULL,NULL,NULL,DDBLT_COLORFILL) with dwFillColor 0
  while (!(iCall=SfcCall(DDSurfaceBlt(sfcSurface,NULL,NULL,NULL,DDBLT_COLORFILL,0))));
  return (iCall>=0);
  }

// 4.07: 0x401700
SURFACE DuplicateSurface(SURFACE sfcSurface)
  {
  SURFACE sfcNew;
  int iWdt,iHgt;
  if (!GetSurfaceSize(sfcSurface,iWdt,iHgt)) return NULL;
  if (!(sfcNew=CreateSurface(iWdt,iHgt))) return NULL;
  if (!BlitSurface(sfcSurface,sfcNew,0,0))
    { DestroySurface(sfcNew); return NULL; }
  return sfcNew;
  }

// 4.07: 0x401770
BOOL SetPrimaryPalette(BYTE *pBuf)
  {
  int cnt;
  BYTE newpal[256][4];
  for (cnt=0; cnt<256; cnt++)
    {
    newpal[cnt][0] = pBuf[cnt*3+0];
    newpal[cnt][1] = pBuf[cnt*3+1];
    newpal[cnt][2] = pBuf[cnt*3+2];
    newpal[cnt][3] = 0;
    }
  DDPaletteSetEntries(lpPalette,0,256,newpal[0]);
  return TRUE;
  }

// 4.07: 0x4017d0
BOOL SetPrimaryClipper(int iX1, int iY1, int iX2, int iY2)
  {
  // 4.07 filled a static RGNDATA (0x44ac70) with the one rect as both
  // bounds and clip rect.
  RECT rClip;
  SetRect(rClip,iX1,iY1,iX2+1,iY2+1);
  DDClipperSetClipRect(lpClipper,&rClip);
  DDSurfaceSetClipper(lpDDSBack,lpClipper);
  return TRUE;
  }

// 4.07: 0x401860
BOOL NoPrimaryClipper()
  {
  DDSurfaceSetClipper(lpDDSBack,NULL);
  return TRUE;
  }

// 4.07: 0x401870
void PageFlip()
  {
  int iCall;
  while (!(iCall=SfcCall(DDSurfaceFlip(lpDDSPrimary))));
  }

// 4.07: 0x4018b0
BYTE *LockSurface(SURFACE sfcSurface, int &lPitch, int *lpSfcWdt, int *lpSfcHgt)
  {
  int iCall;
  BYTE *pBits; int iPitch,iWdt,iHgt;
  while (!(iCall=SfcCall(DDSurfaceLock(sfcSurface,&pBits,&iPitch,&iWdt,&iHgt))));
  if (iCall<0) return NULL;
  if (lpSfcWdt) *lpSfcWdt=iWdt;
  if (lpSfcHgt) *lpSfcHgt=iHgt;
  // 4.07: the pitch is the width unless the description has DDSD_PITCH (always)
  lPitch=iWdt;
  lPitch=iPitch;
  return pBits;
  }

// 4.07: 0x401950
void UnLockSurface(SURFACE sfcSurface)
  {
  DDSurfaceUnlock(sfcSurface);
  }

// 4.07: 0x401960
BOOL GetSurfaceSize(SURFACE sfcSurface, int &iWdt, int &iHgt)
  {
  int iCall;
  int iDescWdt,iDescHgt;
  while (!(iCall=SfcCall(DDSurfaceGetSurfaceDesc(sfcSurface,&iDescWdt,&iDescHgt))));
  if (iCall<0) return FALSE;
  iWdt=iDescWdt;
  iHgt=iDescHgt;
  return TRUE;
  }

// 4.07: 0x4019d0
BOOL BlitFast(SURFACE sfcSource, int fx, int fy,
              SURFACE sfcTarget, int tx, int ty, int wdt, int hgt)
  {
  int iCall;
  RECT frect;
  SetRect(frect,fx,fy,fx+wdt,fy+hgt);
  while (!(iCall=SfcCall(DDSurfaceBltFast(sfcTarget,tx,ty,sfcSource,&frect,DDBLTFAST_NOCOLORKEY))));
  return (iCall>=0);
  }

// 4.07: 0x401a60
BOOL Blit(SURFACE sfcSource, int fx, int fy, int fwdt, int fhgt,
          SURFACE sfcTarget, int tx, int ty, int twdt, int thgt,
          BOOL fSrcColKey)
  {
  int iCall;
  RECT frect,trect;
  SetRect(frect,fx,fy,fx+fwdt,fy+fhgt);
  SetRect(trect,tx,ty,tx+twdt,ty+thgt);
  while (!(iCall=SfcCall(DDSurfaceBlt(sfcTarget,&trect,sfcSource,&frect,fSrcColKey ? DDBLT_KEYSRC : 0))));
  return (iCall>=0);
  }

// 4.07: 0x401b20
BOOL BlitRotate(SURFACE sfcSource, int fx, int fy, int fwdt, int fhgt,
                SURFACE sfcTarget, int tx, int ty, int twdt, int thgt,
                int iAngle)
  {
  BYTE *pbySrc,*pbyTrg,*bypSrc;
  int iSrcPitch,iTrgPitch,iTrgWdt,iTrgHgt;
  int xcnt,ycnt,iSize,fcx,fcy,tcx,tcy,iDX,iDY,iRX,iRY,iOffset;
  BYTE byPix;
  double dAngle,dCos,dSin;
  // Safety
  if (!fwdt || !fhgt || !twdt || !thgt) return FALSE;
  // Lock the surfaces
  if (!(pbySrc=LockSurface(sfcSource,iSrcPitch))) return FALSE;
  if (!(pbyTrg=LockSurface(sfcTarget,iTrgPitch,&iTrgWdt,&iTrgHgt)))
    { UnLockSurface(sfcSource); return FALSE; }
  // Rotation (4.07: the constant at 0x444000 is a slightly short pi/18000)
  iSize=iTrgHgt*iTrgPitch;
  dAngle=(double)iAngle*0.00017453292519444447;
  dCos=cos(dAngle); dSin=sin(dAngle);
  fcx=fwdt/2; fcy=fhgt/2; tcx=twdt/2; tcy=thgt/2;
  // Every non-transparent source pixel is written twice (x and x+1) to
  // close the gaps; the target offset is clamped to the surface memory.
  for (ycnt=0; ycnt<fhgt; ycnt++)
    {
    bypSrc=pbySrc+iSrcPitch*(fy+ycnt)+fx;
    for (xcnt=0; xcnt<fwdt; xcnt++,bypSrc++)
      if ((byPix=*bypSrc))
        {
        iDX=(xcnt*twdt-fcx*twdt)/fwdt;
        iDY=(ycnt-fcy)*thgt/fhgt;
        iRX=(int)(dCos*(double)iDX-dSin*(double)iDY);
        iRY=(int)(dSin*(double)iDX+dCos*(double)iDY);
        iOffset=iTrgPitch*(iRY+tcy+ty)+iRX+tcx+tx;
        pbyTrg[BoundBy(iOffset,0,iSize-1)]=byPix;
        iOffset=iTrgPitch*(iRY+tcy+ty)+iRX+tcx+tx+1;
        pbyTrg[BoundBy(iOffset,0,iSize-1)]=*bypSrc;
        }
    }
  // Unlock the surfaces
  UnLockSurface(sfcSource);
  UnLockSurface(sfcTarget);
  return TRUE;
  }

// 4.07: 0x401db0
BOOL BlitSurface(SURFACE sfcSurface, SURFACE sfcTarget, int tx, int ty)
  {
  int iCall;
  int iWdt,iHgt;
  RECT frect,trect;
  if (!GetSurfaceSize(sfcSurface,iWdt,iHgt)) return FALSE;
  SetRect(frect,0,0,iWdt,iHgt);
  SetRect(trect,tx,ty,tx+iWdt,ty+iHgt);
  while (!(iCall=SfcCall(DDSurfaceBlt(sfcTarget,&trect,sfcSurface,&frect,0))));
  return (iCall>=0);
  }

// 4.07: 0x401e70
BOOL BlitSurfaceTile(SURFACE sfcSurface, SURFACE sfcTarget, int iToX, int iToY, int iToWdt, int iToHgt)
  {
  int iSfcWdt,iSfcHgt,iX,iY,iBlitWdt,iBlitHgt;
  if (!GetSurfaceSize(sfcSurface,iSfcWdt,iSfcHgt)) return FALSE;
  // 4.07 bug: the loops stop one pixel early (a last row or column of one
  // pixel is not drawn, nor is anything if iToHgt is 1).
  for (iY=iToY; iY<iToY+iToHgt-1; iY+=iBlitHgt)
    {
    iBlitHgt=Min(iSfcHgt,iToY+iToHgt-iY);
    for (iX=iToX; iX<iToX+iToWdt-1; iX+=iBlitWdt)
      {
      iBlitWdt=Min(iSfcWdt,iToX+iToWdt-iX);
      if (!Blit(sfcSurface,0,0,iBlitWdt,iBlitHgt,sfcTarget,iX,iY,iBlitWdt,iBlitHgt,FALSE))
        return FALSE;
      }
    }
  return TRUE;
  }

// 4.07: 0x402280
void SetTextClipper(int iX, int iY, int iWdt, int iHgt)
  {
  TextClipRect.left=iX;
  TextClipRect.right=iX+iWdt;
  TextClipRect.top=iY;
  TextClipRect.bottom=iY+iHgt;
  }

// 4.07: 0x4022b0
void NoTextClipper()
  {
  TextClipRect.right=ResX;
  TextClipRect.left=0;
  TextClipRect.top=0;
  TextClipRect.bottom=ResY;
  }

// 4.07: 0x402310
BOOL TextExtent(const char *szString, LONG *lpWdt, LONG *lpHgt)
  {
  // Port: GetDC on the back surface, SelectObject(hFont), GetTextExtentPoint32
  LONG cx,cy;
  BOOL fResult=FontTextExtent(hFont,szString,SLenUntil(szString,'|'),&cx,&cy);
  if (fResult)
    { *lpWdt=cx; *lpHgt=cy; }
  return fResult;
  }

// 4.07: 0x4023a0
BOOL StringOut(SURFACE sfcDest, const char *szText, int iTx, int iTy, int iFCol, int iBCol, BYTE byForm)
  {
  // Port: GDI on the surface's DC (GetDC fails only on a missing surface)
  if (!sfcDest) return FALSE;
  // SetTextAlign: TA_LEFT, TA_CENTER (6), TA_RIGHT (2); else left as it was (TA_LEFT)
  int iAlign=0;
  switch (byForm)
    {
    case ALeft: iAlign=0; break;
    case ACenter: iAlign=6; break;
    case ARight: iAlign=2; break;
    }
  // SetTextColor with the palette entry's colour
  BYTE pe[4];
  DDPaletteGetEntries(lpPalette,iFCol,1,pe);
  BYTE byFCol=GDINearestPaletteIndex(pe[0] | (pe[1]<<8) | (pe[2]<<16));
  // SetBkMode TRANSPARENT (1) or OPAQUE (2) with SetBkColor
  int iBkCol=-1;
  if (iBCol!=-1)
    {
    DDPaletteGetEntries(lpPalette,iBCol,1,pe);
    iBkCol=GDINearestPaletteIndex(pe[0] | (pe[1]<<8) | (pe[2]<<16));
    }
  // ExtTextOut(ETO_CLIPPED, TextClipRect) up to '|'
  int iLen=SLenUntil(szText,'|');
  LONG lWdt=0,lHgt=0;
  if (iAlign) FontTextExtent(hFont,szText,iLen,&lWdt,&lHgt);
  if (iAlign==6) iTx-=lWdt/2;
  if (iAlign==2) iTx-=lWdt;
  FontTextOut(hFont,sfcDest,iTx,iTy,&TextClipRect,szText,iLen,byFCol,iBkCol);
  PrimaryChanged(sfcDest,FALSE);
  return TRUE;
  }

// 4.07: 0x407660
BOOL DefinePattern(SURFACE sfcSource)
  {
  BYTE *sfcbuf;
  int sfcpitch,sfcwdt,sfchgt;
  int twdt,thgt,cy;
  // Clear existing pattern
  NoPattern();
  // Determine width and height
  if (!(sfcbuf=LockSurface(sfcSource,sfcpitch,&sfcwdt,&sfchgt))) return FALSE;
  // 4.07: power-of-2 patterns only
  for (twdt=1; twdt<sfcwdt; twdt<<=1);
  for (thgt=1; thgt<sfchgt; thgt<<=1);
  if ((twdt==sfcwdt) && (thgt==sfchgt))
    if ((Pattern=new BYTE [thgt*twdt]))
      {
      PatWdtMod=twdt-1; PatHgtMod=thgt-1; PatWdt=twdt;
      for (cy=0; cy<thgt; cy++)
        MemCopy(sfcbuf+sfcpitch*cy,Pattern+PatWdt*cy,PatWdt);
      UnLockSurface(sfcSource);
      return TRUE;
      }
  UnLockSurface(sfcSource);
  return FALSE;
  }

// 4.07: 0x407750
void NoPattern()
  {
  if (Pattern) delete [] Pattern;
  Pattern=NULL;
  }

// 4.07: 0x407770
void SetDrawClipper(int iX1, int iY1, int iX2, int iY2)
  {
  ClipX1=iX1; ClipY1=iY1; ClipX2=iX2; ClipY2=iY2;
  }

// 4.07: 0x4077a0
void NoDrawClipper()
  {
  ClipX1=ClipY1=INT_MIN;
  ClipX2=ClipY2=INT_MAX;
  }

// 4.07: 0x4077c0
BOOL SetPixel(SURFACE sfcDest, int tx, int ty, BYTE col)
  {
  BYTE *bypBuf;
  int lPitch,lWdt,lHgt;
  if (!Inside(tx,ClipX1,ClipX2) || !Inside(ty,ClipY1,ClipY2)) return FALSE;
  if (!(bypBuf=LockSurface(sfcDest,lPitch,&lWdt,&lHgt))) return FALSE;
  // (The decompile shows a degenerate bounds test; the disassembly has
  // the Planet one.)
  if (!Inside(tx,0,lWdt-1) || !Inside(ty,0,lHgt-1))
    { UnLockSurface(sfcDest); return TRUE; }
  bypBuf[lPitch*ty+tx]=col;
  UnLockSurface(sfcDest);
  return TRUE;
  }

// 4.07: 0x407870
BYTE GetPixel(SURFACE sfcSource, int fx, int fy)
  {
  BYTE *bypBuf,byRVal;
  int lPitch,lWdt,lHgt;
  if (!(bypBuf=LockSurface(sfcSource,lPitch,&lWdt,&lHgt))) return 0;
  if (!Inside(fx,0,lWdt-1) || !Inside(fy,0,lHgt-1))
    { UnLockSurface(sfcSource); return 0; }
  byRVal=bypBuf[lPitch*fy+fx];
  UnLockSurface(sfcSource);
  return byRVal;
  }

// 4.07: 0x4078f0
void DrawBox(SURFACE sfcDest, int iX1, int iY1, int iX2, int iY2, BYTE byCol)
  {
  BYTE *bypBuf;
  int iPitch,iSfcWdt,iSfcHgt,xcnt,ycnt;
  // Lock surface
  if (!(bypBuf=LockSurface(sfcDest,iPitch,&iSfcWdt,&iSfcHgt))) return;
  // Outside of surface (4.07: the draw clipper is not used)
  if ((iX2<0) || (iX1>=iSfcWdt) || (iY2<0) || (iY1>=iSfcHgt))
    { UnLockSurface(sfcDest); return; }
  // Clip to surface
  if (iX1<0) iX1=0; if (iX2>=iSfcWdt) iX2=iSfcWdt-1;
  if (iY1<0) iY1=0; if (iY2>=iSfcHgt) iY2=iSfcHgt-1;
  // Advance to starting pixel
  bypBuf+=iPitch*iY1+iX1;
  // Set lines
  if (!Pattern) // Solid color
    for (ycnt=iY2-iY1; ycnt>=0; ycnt--)
      {
      for (xcnt=iX2-iX1; xcnt>=0; xcnt--) { *bypBuf=byCol; bypBuf++; }
      bypBuf+=iPitch-(iX2-iX1+1);
      }
  else // Pattern
    for (ycnt=0; ycnt<=iY2-iY1; ycnt++)
      {
      for (xcnt=0; xcnt<=iX2-iX1; xcnt++,bypBuf++)
        *bypBuf= Pattern[ PatWdt * ((iY1+ycnt) & PatHgtMod) + ((iX1+xcnt) & PatWdtMod) ] + byCol;
      bypBuf+=iPitch-(iX2-iX1+1);
      }
  // Unlock surface
  UnLockSurface(sfcDest);
  }

// 4.07: 0x407ab0
void DrawHorizontalLine(SURFACE sfcDest, int x1, int x2, int y, BYTE col)
  {
  BYTE *bypBuf,*bypPatLine;
  int lPitch,lWdt,lHgt,xcnt;
  // Lock surface
  if (!(bypBuf=LockSurface(sfcDest,lPitch,&lWdt,&lHgt))) return;
  // Determine clip (4.07: no Swap(x1,x2))
  int clpx1,clpx2,clpy1,clpy2;
  clpx1=Max(0,ClipX1); clpy1=Max(0,ClipY1);
  clpx2=Min(lWdt-1,ClipX2); clpy2=Min(lHgt-1,ClipY2);
  // Outside clip check
  if ((x2<clpx1) || (x1>clpx2) || (y<clpy1) || (y>clpy2))
    { UnLockSurface(sfcDest); return; }
  // Clip to clip
  if (x1<clpx1) x1=clpx1; if (x2>clpx2) x2=clpx2;
  // Advance to starting pixel
  bypBuf+=lPitch*y+x1;
  // Set line
  if (!Pattern) // Solid color
    for (xcnt=x2-x1; xcnt>=0; xcnt--) { *bypBuf=col; bypBuf++; }
  else // Pattern
    {
    bypPatLine=Pattern+PatWdt*(y & PatHgtMod);
    // 4.07 bug: the pattern column is (x+x1), not x
    for (xcnt=x1; xcnt<=x2; xcnt++)
      { *bypBuf=bypPatLine[(xcnt+x1) & PatWdtMod]+col; bypBuf++; }
    }
  // Unlock surface
  UnLockSurface(sfcDest);
  }

// 4.07: 0x407c20
void DrawVerticalLine(SURFACE sfcDest, int x, int y1, int y2, BYTE col)
  {
  BYTE *bypBuf,*bypPatColumn;
  int lPitch,lWdt,lHgt,ycnt;
  // Lock surface
  if (!(bypBuf=LockSurface(sfcDest,lPitch,&lWdt,&lHgt))) return;
  // Determine clip (4.07: no Swap(y1,y2))
  int clpx1,clpx2,clpy1,clpy2;
  clpx1=Max(0,ClipX1); clpy1=Max(0,ClipY1);
  clpx2=Min(lWdt-1,ClipX2); clpy2=Min(lHgt-1,ClipY2);
  // Outside clip check
  if ((x<clpx1) || (x>clpx2) || (y2<clpy1) || (y1>clpy2))
    { UnLockSurface(sfcDest); return; }
  // Clip to clip
  if (y1<clpy1) y1=clpy1; if (y2>clpy2) y2=clpy2;
  // Advance to starting pixel
  bypBuf+=lPitch*y1+x;
  // Set line
  if (!Pattern) // Solid color
    for (ycnt=y1; ycnt<=y2; ycnt++) { *bypBuf=col; bypBuf+=lPitch; }
  else // Pattern
    {
    bypPatColumn=Pattern+(x & PatWdtMod);
    // 4.07 bug: the pattern row is (y1+y), as in Planet
    for (ycnt=y1; ycnt<=y2; ycnt++)
      { *bypBuf=bypPatColumn[PatWdt*((ycnt+y1) & PatHgtMod)]+col; bypBuf+=lPitch; }
    }
  // Unlock surface
  UnLockSurface(sfcDest);
  }

// 4.07: 0x407d80
void DrawFrame(SURFACE sfcDest, int x1, int y1, int x2, int y2, BYTE col)
  {
  DrawHorizontalLine(sfcDest,x1,x2,y1,col);
  DrawHorizontalLine(sfcDest,x1,x2,y2,col);
  // 4.07: the vertical lines leave out the corners
  if (y2-y1>1)
    {
    DrawVerticalLine(sfcDest,x1,y1+1,y2-1,col);
    DrawVerticalLine(sfcDest,x2,y1+1,y2-1,col);
    }
  }

// Globally locked surface variables - for DrawLine callback crap
static int GLSWdt;   // 4.07: 0x44b354
static int GLSPitch; // 4.07: 0x44b358
static int GLSHgt;   // 4.07: 0x44b360

// 4.07: 0x407df0
BYTE *LockSurfaceGlobal(SURFACE sfcTarget)
  {
  if (GLSBuffer) return NULL;
  GLSBuffer=LockSurface(sfcTarget,GLSPitch,&GLSWdt,&GLSHgt);
  return GLSBuffer;
  }

// 4.07: 0x407e20
BOOL UnLockSurfaceGlobal(SURFACE sfcTarget)
  {
  if (!GLSBuffer) return FALSE;
  UnLockSurface(sfcTarget);
  GLSBuffer=NULL;
  return TRUE;
  }

// 4.07: 0x407e50 (a label, not a TSV function)
static BOOL DLineSPix(int x, int y, int col)
  {
  if (!GLSBuffer) return FALSE;
  int clpx1,clpx2,clpy1,clpy2;
  clpx1=Max(0,ClipX1); clpy1=Max(0,ClipY1);
  clpx2=Min(GLSWdt-1,ClipX2); clpy2=Min(GLSHgt-1,ClipY2);
  if (!Inside(x,clpx1,clpx2) || !Inside(y,clpy1,clpy2)) return TRUE;
  GLSBuffer[GLSPitch*y+x]=col;
  return TRUE;
  }

// 4.07: 0x407ef0
BOOL DrawLine(SURFACE sfcTarget, int x1, int y1, int x2, int y2, BYTE byCol)
  {
  if (!LockSurfaceGlobal(sfcTarget)) return FALSE;
  ForLine(x1,y1,x2,y2,&DLineSPix,byCol);
  UnLockSurfaceGlobal(sfcTarget);
  return TRUE;
  }

// 4.07: 0x407f50
void SurfaceShiftColorRange(SURFACE sfcSfc, int iRngLo, int iRngHi, int iShift)
  {
  BYTE *sfcbuf,*lbuf;
  int xcnt,ycnt,pitch,wdt,hgt;
  if (!(sfcbuf=LockSurface(sfcSfc,pitch,&wdt,&hgt))) return;
  for (ycnt=0; ycnt<hgt; ycnt++)
    {
    lbuf=sfcbuf+pitch*ycnt;
    for (xcnt=0; xcnt<wdt; xcnt++,lbuf++)
      if (Inside(*lbuf,iRngLo,iRngHi)) *lbuf+=iShift;
    }
  UnLockSurface(sfcSfc);
  }

// 4.07: 0x408000
void SurfaceShiftColor(SURFACE sfcSfc, int iShift)
  {
  SurfaceShiftColorRange(sfcSfc,0,255,iShift);
  }

// 4.07: 0x408020
void SurfaceAllowColor(SURFACE sfcSfc, BYTE iRngLo, BYTE iRngHi, BOOL fAllowZero)
  {
  BYTE *sfcbuf,*lbuf;
  int xcnt,ycnt,pitch,wdt,hgt;
  if (iRngHi<iRngLo) return;
  if (!(sfcbuf=LockSurface(sfcSfc,pitch,&wdt,&hgt))) return;
  for (ycnt=0; ycnt<hgt; ycnt++)
    {
    lbuf=sfcbuf+pitch*ycnt;
    for (xcnt=0; xcnt<wdt; xcnt++,lbuf++)
      if ((*lbuf!=0) || !fAllowZero)
        if ((*lbuf<iRngLo) || (*lbuf>iRngHi))
          *lbuf= iRngLo + *lbuf % (iRngHi-iRngLo+1);
    }
  UnLockSurface(sfcSfc);
  }

/* Polygon drawing code extracted from ALLEGRO by Shawn Hargreaves */

#define POLYGON_FIX_SHIFT     16

// 4.07: 0x408300
void fill_edge_structure(CPolyEdge *edge, int *i1, int *i2)
  {
  if (i2[1] < i1[1]) // Swap
    { int *t=i1; i1=i2; i2=t; }
  edge->top = i1[1];
  edge->bottom = i2[1] - 1;
  edge->dx = ((i2[0] - i1[0]) << POLYGON_FIX_SHIFT) / (i2[1] - i1[1]);
  edge->x = (i1[0] << POLYGON_FIX_SHIFT) + (1<<(POLYGON_FIX_SHIFT-1)) - 1;
  edge->prev = NULL;
  edge->next = NULL;
  if (edge->dx < 0)
    edge->x += Min(edge->dx+(1<<POLYGON_FIX_SHIFT), 0);
  edge->w = Max(Abs(edge->dx)-(1<<POLYGON_FIX_SHIFT), 0);
  }

// 4.07: 0x4083a0
CPolyEdge *add_edge(CPolyEdge *list, CPolyEdge *edge, int sort_by_x)
  {
  CPolyEdge *pos = list;
  CPolyEdge *prev = NULL;
  if (sort_by_x)
    {
    while ((pos) && (pos->x+pos->w/2 < edge->x+edge->w/2))
      { prev = pos; pos = pos->next; }
    }
  else
    {
    while ((pos) && (pos->top < edge->top))
      { prev = pos; pos = pos->next; }
    }
  edge->next = pos;
  edge->prev = prev;
  if (pos) pos->prev = edge;
  if (prev) { prev->next = edge; return list; }
  else return edge;
  }

// 4.07: 0x408420
CPolyEdge *remove_edge(CPolyEdge *list, CPolyEdge *edge)
  {
  if (edge->next) edge->next->prev = edge->prev;
  if (edge->prev) { edge->prev->next = edge->next; return list; }
  else return edge->next;
  }

// 4.07: 0x4080f0
void DrawPolygon(int iNum, int *ipVtx, BYTE byCol)
  {
  // Variables for polygon drawer
  int c,x1,x2,y;
  int top = INT_MAX;
  int bottom = INT_MIN;
  int *i1, *i2;
  CPolyEdge *edge, *next_edge, *edgebuf;
  CPolyEdge *active_edges = NULL;
  CPolyEdge *inactive_edges = NULL;
  BOOL use_qpb=FALSE;

  // Poly Buf
  if (iNum<=DDrawMaxStaticPolyEdges)
    { edgebuf=PolyEdgeBuffer; use_qpb=TRUE; }
  else
    if (!(edgebuf = new CPolyEdge [iNum])) { return; }

  // Fill the edge table
  edge = edgebuf;
  i1 = ipVtx;
  i2 = ipVtx + (iNum-1) * 2;
  for (c=0; c<iNum; c++)
    {
    if (i1[1] != i2[1])
      {
      fill_edge_structure(edge, i1, i2);
      if (edge->bottom >= edge->top)
        {
        if (edge->top < top)  top = edge->top;
        if (edge->bottom > bottom) bottom = edge->bottom;
        inactive_edges = add_edge(inactive_edges, edge, FALSE);
        edge++;
        }
      }
    i2 = i1; i1 += 2;
    }

  // For each scanline in the polygon...
  for (c=top; c<=bottom; c++)
    {
    // Check for newly active edges
    edge = inactive_edges;
    while ((edge) && (edge->top == c))
      {
      next_edge = edge->next;
      inactive_edges = remove_edge(inactive_edges, edge);
      active_edges = add_edge(active_edges, edge, TRUE);
      edge = next_edge;
      }

    // Draw horizontal line segments
    edge = active_edges;
    while ((edge) && (edge->next))
      {
      x1=edge->x>>POLYGON_FIX_SHIFT;
      x2=(edge->next->x+edge->next->w)>>POLYGON_FIX_SHIFT;
      y=c;
      DrawHorizontalLine(lpTarget,x1,x2,y,byCol);
      edge = edge->next->next;
      }

    // Update edges, sorting and removing dead ones
    edge = active_edges;
    while (edge)
      {
      next_edge = edge->next;
      if (c >= edge->bottom)
        {
        active_edges = remove_edge(active_edges, edge);
        }
      else
        {
        edge->x += edge->dx;
        while ((edge->prev) && (edge->x+edge->w/2 < edge->prev->x+edge->prev->w/2))
          {
          if (edge->next) edge->next->prev = edge->prev;
          edge->prev->next = edge->next;
          edge->next = edge->prev;
          edge->prev = edge->prev->prev;
          edge->next->prev = edge;
          if (edge->prev) edge->prev->next = edge;
          else active_edges = edge;
          }
        }
      edge = next_edge;
      }
    }

  // Clear scratch memory
  if (!use_qpb) delete [] edgebuf;
  }

// 4.07: 0x408450
int TextHeight(const char *szText)
  {
  // 4.07: any argument only resets the cached height of "X"
  LONG lWdt;
  if (szText) TextLineHeight=-1;
  if (TextLineHeight<0)
    {
    LONG lHgt=TextLineHeight;
    TextExtent("X",&lWdt,&lHgt);
    TextLineHeight=lHgt;
    }
  return TextLineHeight;
  }

// 4.07: 0x408490
BOOL StringOut(const char *szText, int iTx, int iTy, int iFCol, int iBCol, BYTE byForm)
  {
  return StringOut(lpTarget,szText,iTx,iTy,iFCol,iBCol,byForm);
  }

// 4.07: 0x4084c0
void StringOutShadow(const char *szText, int iTx, int iTy, int iFCol, int iShadowCol, BYTE byForm)
  {
  StringOut(szText,iTx+1,iTy+1,iShadowCol,-1,byForm);
  StringOut(szText,iTx,iTy,iFCol,-1,byForm);
  }

// 4.07: 0x408510
void TextOut(const char *szText, int iTx, int iTy, int iFCol, int iBCol, BYTE byForm, BOOL fShadow)
  {
  int iLen;
  do
    {
    // Skip line separators
    while (*szText=='|') szText++;
    // Line length
    iLen=SCharPos('|',szText);
    if (iLen==-1) iLen=SLen(szText);
    if (iLen<1) break;
    // Line
    if (fShadow) StringOutShadow(szText,iTx,iTy,iFCol,iBCol,byForm);
    else StringOut(szText,iTx,iTy,iFCol,iBCol,byForm);
    szText+=iLen;
    iTy+=TextHeight();
    }
  while (iLen>0);
  }

// 4.07: 0x408590
void TextExtent(const char *szText, int &rWdt, int &rHgt)
  {
  int iLen;
  LONG lWdt=0,lHgt=0;
  rHgt=0;
  rWdt=0;
  do
    {
    // Skip line separators
    while (*szText=='|') szText++;
    // Line length
    iLen=SCharPos('|',szText);
    if (iLen==-1) iLen=SLen(szText);
    if (iLen<1) break;
    // Line extent
    TextExtent(szText,&lWdt,&lHgt);
    rWdt=Max(rWdt,lWdt);
    szText+=iLen;
    rHgt+=lHgt;
    }
  while (iLen>0);
  }

// 4.07: 0x4184e0
int Distance(int iX1, int iY1, int iX2, int iY2)
  {
  // 4.07: the squares are summed as int (wrapping) and fild/fsqrt/__ftol
  int dx=iX1-iX2,dy=iY1-iY2;
  int iSq=dx*dx+dy*dy;
  return (int) sqrt((double)iSq);
  }
