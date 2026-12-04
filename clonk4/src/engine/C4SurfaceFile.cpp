/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Another C4Group bitmap-to-surface loader */

/* 4.07: GroupReadSurface, and the C4Group members that read a bitmap into
   a GDI device dependent bitmap (C4Def Picture and Image). 4.07 has no
   SaveSurface.

   Port: an HBITMAP is the 8-bit DIB with its colour table (HBITMAP__ in
   StdDDrawPort.h); there is no device context. */

#include <C4Include.h>
#include <StdDDrawPort.h>

// Port: CreateDIBitmap(hdc,&bmih,CBM_INIT,pBits,&bmi,DIB_RGB_COLORS)
static HBITMAP CreateDIBitmap(HDC hdc, const BITMAPINFOHEADER *pbmih, const BYTE *pBits, const RGBQUAD *pColors)
  {
  if ((pbmih->biWidth<1) || (pbmih->biHeight<1)) return NULL;
  HBITMAP hbmp=new HBITMAP__;
  hbmp->Wdt=pbmih->biWidth;
  hbmp->Hgt=pbmih->biHeight;
  hbmp->Pitch=DWordAligned(hbmp->Wdt);
  hbmp->Bits=new BYTE [hbmp->Pitch*hbmp->Hgt];
  // The DIB rows (bottom up, DWORD aligned), as far as the buffer goes
  int iSize=Min(hbmp->Pitch*hbmp->Hgt,(int)pbmih->biSizeImage);
  ZeroMem(hbmp->Bits,hbmp->Pitch*hbmp->Hgt);
  MemCopy(pBits,hbmp->Bits,iSize);
  MemCopy(pColors,hbmp->Colors,sizeof(hbmp->Colors));
  return hbmp;
  }

// 4.07: 0x403340
void DeleteBitmap(HBITMAP hbmp)
  {
  // DeleteObject
  if (!hbmp) return;
  delete [] hbmp->Bits;
  delete hbmp;
  }

// 4.07: 0x4054f0
HBITMAP C4Group::SubReadDDB(HDC hdc,
                            int sx, int sy, int swdt, int shgt,
                            int twdt, int thgt,
                            BOOL transcol)
  {
  HBITMAP hbmp;
  BITMAPFILEHEADER fhead;
  BITMAPINFOHEADER bmih;
  RGBQUAD bmiColors[256];
  int bfoffs;
  BYTE fbuf;
  BYTE *bmpbits;

  // Read and check file header
  if (!Read(&fhead,sizeof(fhead))) return NULL;
  if (fhead.bfType!= *((WORD*)"BM") ) return NULL;

  // Read and check bitmap info header
  if (!Read(&bmih,sizeof(BITMAPINFOHEADER))) return NULL;
  if (bmih.biBitCount!=8) return NULL;
  if (bmih.biCompression!=0) return NULL;
  if (!bmih.biSizeImage) return NULL;

  // Read colors
  if (!Read(bmiColors,256*sizeof(RGBQUAD))) return NULL;

  if (transcol)
    {
    bmiColors[0].rgbGreen=0x00;
    bmiColors[0].rgbRed=0xFF;
    bmiColors[0].rgbBlue=0xFF;
    }

  // Read offset to pixels
  for (bfoffs=fhead.bfOffBits-0x436; bfoffs>0; bfoffs--)
    if (!Read(&fbuf,1))
      return NULL;

  // Read the pixels (4.07: biSizeImage bytes)
  if (!(bmpbits=new BYTE [bmih.biSizeImage])) return NULL;
  if (!Read(bmpbits,bmih.biSizeImage))
    { delete [] bmpbits; return NULL; }

  // Cut bitmap to section if desired
  if ((sx>-1) && (sy>-1) && (swdt>-1) && (shgt>-1))
    {
    if (twdt==-1) twdt=swdt; if (thgt==-1) thgt=shgt;

    // (4.07 leaked the pixel buffer on these two returns)
    if (sx+swdt>bmih.biWidth) { delete [] bmpbits; return NULL; }
    if (sy+shgt>bmih.biHeight) { delete [] bmpbits; return NULL; }

    int tbufwdt=twdt; DWordAlign(tbufwdt);
    int tbufhgt=thgt;
    int sbufwdt=bmih.biWidth; DWordAlign(sbufwdt);
    int sbufhgt=bmih.biHeight;
    BYTE *tbuf;
    if ((tbuf = new BYTE [tbufhgt*tbufwdt]))
      {
      ZeroMem(tbuf,tbufhgt*tbufwdt);
      BufferBlitAspect(bmpbits,sbufwdt,sbufhgt, sx,sy,swdt,shgt,
                       tbuf,tbufwdt,tbufhgt, 0,0,twdt,thgt);
      delete [] bmpbits;
      bmpbits=tbuf;
      bmih.biWidth=twdt;
      bmih.biHeight=thgt;
      bmih.biSizeImage=tbufwdt*tbufhgt;
      }
    }

  // Create the bitmap
  hbmp=CreateDIBitmap(hdc,&bmih,bmpbits,bmiColors);

  delete [] bmpbits;

  return hbmp;
  }

// 4.07: 0x4057d0
BOOL C4Group::ReadDDBSection(HBITMAP *lphBitmap, HDC hdc,
                             int iSecX, int iSecY, int iSecWdt, int iSecHgt,
                             int iImgWdt, int iImgHgt, BOOL fTransCol)
  {
  // Init & argument check
  if (!lphBitmap) return FALSE;
  // 4.07: GetDC(NULL) if hdc is NULL, ReleaseDC after. Port: no DCs.
  // Read bitmap
  *lphBitmap=SubReadDDB(hdc,iSecX,iSecY,iSecWdt,iSecHgt,iImgWdt,iImgHgt,fTransCol);
  return (*lphBitmap!=NULL);
  }

// 4.07: 0x405a30
SURFACE GroupReadSurface(C4Group &hGroup, BYTE *bpPalette)
  {
  SURFACE tsurf;
  int cnt,lcnt,ladd,pitch;
  BYTE fbuf[4];
  BYTE *timgbuf;

  CBitmap256Info BitmapInfo;

  // Read and check bitmap info
  if (!hGroup.Read(&BitmapInfo,sizeof(BitmapInfo))) return NULL;
  if (!BitmapInfo.Valid()) return NULL;

  // Copy colors to target palette
  if (bpPalette)
    for (cnt=0; cnt<256; cnt++)
      {
      bpPalette[cnt*3+0]=BitmapInfo.Colors[cnt].rgbRed;
      bpPalette[cnt*3+1]=BitmapInfo.Colors[cnt].rgbGreen;
      bpPalette[cnt*3+2]=BitmapInfo.Colors[cnt].rgbBlue;
      }

  // Read offset
  if (!hGroup.Advance(BitmapInfo.FileBitsOffset())) return NULL;

  // Image line data in file is extended to be multiple of 4
  ladd=0; if (BitmapInfo.Info.biWidth%4!=0) ladd=4-BitmapInfo.Info.biWidth%4;

  // Create and lock sfcSurface
  if (!(tsurf=CreateSurface(BitmapInfo.Info.biWidth,BitmapInfo.Info.biHeight))) return NULL;
  if (!(timgbuf=LockSurface(tsurf,pitch)))
    { DestroySurface(tsurf); return NULL; }

  for (lcnt=BitmapInfo.Info.biHeight-1; lcnt>=0; lcnt--)
    {
    // Read lines
    if (!hGroup.Read(timgbuf+(pitch*lcnt),BitmapInfo.Info.biWidth))
      {
      UnLockSurface(tsurf); DestroySurface(tsurf);
      return NULL;
      }

    if (ladd>0)
      if (!hGroup.Read(fbuf,ladd))
        {
        UnLockSurface(tsurf); DestroySurface(tsurf);
        return NULL;
        }
    }

  UnLockSurface(tsurf);

  return tsurf;
  }
