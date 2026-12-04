/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CDib: a packed DIB (BITMAPINFO, colour table, bits) from a resource, a
   .bmp file, a group entry, or external 8-bit bits (the map preview),
   drawn with StretchDIBits under theApp's palette. */

#include "stdafx.h"
#include "Dib.h"
#include "ClonkApp.h"

#include <C4Group.h>
#include <StdFile.h>

// 4.07: 0x41a95f
CDib::CDib()
  {
  m_pBMI=NULL;
  m_pBMIH=NULL;
  m_pBits=NULL;
  m_bOwned=false;
  }

// 4.07: 0x41a96f
CDib::~CDib()
  {
  Clear();
  }

// 4.07: 0x41a974
void CDib::Clear()
  {
  if (m_bOwned && m_pBMI) delete [] (BYTE*)m_pBMI;
  m_pBMI=NULL;
  m_pBMIH=NULL;
  m_pBits=NULL;
  m_bOwned=false;
  }

// 4.07: 0x41a99c
BYTE *CDib::GetBits()
  {
  // The bits follow the header and the full colour table
  switch (m_pBMIH->biBitCount)
    {
    case 4: return (BYTE*)m_pBMI+sizeof(BITMAPINFOHEADER)+16*sizeof(RGBQUAD);
    case 8: return (BYTE*)m_pBMI+sizeof(BITMAPINFOHEADER)+256*sizeof(RGBQUAD);
    case 24: return (BYTE*)m_pBMI+sizeof(BITMAPINFOHEADER);
    }
  return NULL;
  }

// 4.07: 0x41a9c9
bool CDib::LoadResource(UINT nID, HMODULE hModule)
  {
  Clear();
  if (!hModule)
    if (!(hModule=((CClonkApp*)AfxGetApp())->m_hResBitmaps))
      return false;
  HRSRC hResInfo=FindResource(hModule,MAKEINTRESOURCE(nID),RT_BITMAP);
  if (!hResInfo) return false;
  HGLOBAL hResData=::LoadResource(hModule,hResInfo);
  if (!hResData) return false;
  // Points into the resource: not owned
  if (!(m_pBMI=(BITMAPINFO*)LockResource(hResData))) return false;
  m_pBMIH=(BITMAPINFOHEADER*)m_pBMI;
  m_pBits=GetBits();
  return (m_pBits!=NULL);
  }

// 4.07: 0x41aa30
bool CDib::LoadFromBuffer(BYTE *pFile, int iSize)
  {
  Clear();
  if (!pFile) return false;
  // Without the BITMAPFILEHEADER
  if (!(m_pBMI=(BITMAPINFO*)new BYTE[iSize-14])) return false;
  memcpy(m_pBMI,pFile+14,iSize-14);
  m_pBMIH=(BITMAPINFOHEADER*)m_pBMI;
  m_bOwned=true;
  m_pBits=GetBits();
  return (m_pBits!=NULL);
  }

// 4.07: 0x41aa86
bool CDib::LoadFromFile(CString strFilename)
  {
  // Port: the path to the OS form
  char szOSPath[StdOSMaxPath];
  FILE *fhFile=fopen(StdOSPath(strFilename,szOSPath),"rb");
  if (!fhFile) return false;
  int iSize=_filelength(_fileno(fhFile));
  BYTE *pBuffer=new BYTE[iSize];
  if (!pBuffer) return false; // 4.07 bug: the file stays open
  fread(pBuffer,iSize,1,fhFile);
  fclose(fhFile);
  if (!LoadFromBuffer(pBuffer,iSize)) return false; // 4.07 bug: the buffer is leaked
  delete [] pBuffer;
  return true;
  }

// 4.07: 0x41ab20
bool CDib::LoadFromGroup(C4Group &hGroup, CString strEntry)
  {
  int iSize;
  if (!hGroup.AccessEntry(strEntry,&iSize)) return false;
  BYTE *pBuffer=new BYTE[iSize];
  if (!hGroup.Read(pBuffer,iSize))
    {
    // 4.07: hGroup.GetError() passed to the empty 0x41051f (a removed log call)
    }
  LoadFromBuffer(pBuffer,iSize); // 4.07: the result is ignored
  delete [] pBuffer;
  return true;
  }

// 4.07: 0x41abb2
bool CDib::SetBits(BYTE *pBits, int iWdt, int iHgt, RGBQUAD *pPalette)
  {
  if (!pBits) return false;
  if (!m_pBMI)
    {
    // First call: header and palette
    if (!(m_pBMI=(BITMAPINFO*)new BYTE[sizeof(BITMAPINFOHEADER)+256*sizeof(RGBQUAD)])) return false;
    m_bOwned=true;
    m_pBMIH=(BITMAPINFOHEADER*)m_pBMI;
    memset(m_pBMIH,0,sizeof(BITMAPINFOHEADER));
    m_pBMIH->biSize=sizeof(BITMAPINFOHEADER);
    m_pBMIH->biWidth=iWdt;
    m_pBMIH->biHeight=-iHgt; // top-down
    m_pBMIH->biPlanes=1;
    m_pBMIH->biBitCount=8;
    m_pBits=pBits;
    for (int cnt=0; cnt<256; cnt++)
      m_pBMI->bmiColors[cnt]=pPalette[cnt];
    }
  else
    {
    m_pBMIH->biWidth=iWdt;
    m_pBMIH->biHeight=-iHgt;
    m_pBits=pBits;
    }
  return true;
  }

// 4.07: 0x41ac58
bool CDib::StretchToWindow(CDC *pDC, CWnd *pWnd)
  {
  CRect rect;
  ::GetClientRect(pWnd->m_hWnd,&rect);
  Draw(pDC->m_hDC,0,0,rect.right,rect.bottom,true);
  return true; // 4.07?: the function returns nothing useful (void in 1998)
  }

// 4.07: 0x41ac8f
bool CDib::Draw(HDC hDC, int iX, int iY, int iWdt, int iHgt, bool bStretch)
  {
  if (!m_pBMI) return false;
  int iSrcWdt=m_pBMIH->biWidth;
  int iSrcHgt=abs(m_pBMIH->biHeight);
  if (!iWdt) iWdt=iSrcWdt;
  if (!iHgt) iHgt=iSrcHgt;
  HPALETTE hOldPalette=SelectPalette(hDC,(HPALETTE)((CClonkApp*)AfxGetApp())->m_Palette,FALSE);
  RealizePalette(hDC);
  // Not stretched: the part of the bitmap that fits
  if (!bStretch) { iSrcWdt=iWdt; iSrcHgt=iHgt; }
  StretchDIBits(hDC,iX,iY,iWdt,iHgt,0,0,iSrcWdt,iSrcHgt,m_pBits,m_pBMI,DIB_RGB_COLORS,SRCCOPY);
  SelectPalette(hDC,hOldPalette,FALSE);
  return true;
  }

// 4.07: 0x41ad43
bool CDib::Tile(CDC *pDC, CWnd *pWnd)
  {
  if (!m_pBMI) return false;
  CRect rect;
  ::GetClientRect(pWnd->m_hWnd,&rect);
  int iWdt=m_pBMIH->biWidth;
  int iHgt=m_pBMIH->biHeight; // 4.07: not abs(); the skins are bottom-up
  CPalette *pOldPalette=pDC->SelectPalette(&((CClonkApp*)AfxGetApp())->m_Palette,FALSE);
  ::RealizePalette(pDC->m_hDC);
  int iX,iY,iTX,iTY;
  for (iTX=0,iX=0; iTX<rect.right/iWdt+1; iTX++,iX+=iWdt)
    for (iTY=0,iY=0; iTY<rect.bottom/iHgt+1; iTY++,iY+=iHgt)
      StretchDIBits(pDC->GetSafeHdc(),iX,iY,iWdt,iHgt,0,0,iWdt,iHgt,m_pBits,m_pBMI,DIB_RGB_COLORS,SRCCOPY);
  pDC->SelectPalette(pOldPalette,FALSE);
  return true;
  }

// 4.07: 0x41ae26
bool CDib::DrawFitted(CDC *pDC, CRect rcTarget, SIZE *pSize)
  {
  if (!m_pBMI) return false;
  int iBmpWdt=m_pBMIH->biWidth;
  int iBmpHgt=abs(m_pBMIH->biHeight);
  int iTgtHgt=rcTarget.bottom-rcTarget.top;
  int iTgtWdt=rcTarget.right-rcTarget.left;
  int iWdt,iHgt;
  // Wide bitmap: full width
  if (iBmpHgt<iBmpWdt)
    {
    iWdt=iTgtWdt;
    iHgt=iTgtWdt*iBmpHgt/iBmpWdt;
    if (iTgtHgt<=iHgt) iHgt=iTgtHgt;
    }
  // High bitmap: full height
  else
    {
    iWdt=iTgtHgt*iBmpWdt/iBmpHgt;
    if (iTgtWdt<=iWdt) iWdt=iTgtWdt;
    iHgt=iTgtHgt;
    }
  if (pSize) { pSize->cx=iWdt; pSize->cy=iHgt; }
  // Through a memory DC: white background, bitmap at the top left
  CDC dcMem;
  dcMem.CreateCompatibleDC(pDC);
  CBitmap bmpMem;
  bmpMem.CreateCompatibleBitmap(pDC,rcTarget.right-rcTarget.left,rcTarget.bottom-rcTarget.top);
  CBitmap *pOldBitmap=dcMem.SelectObject(&bmpMem);
  dcMem.FillSolidRect(&rcTarget,0xffffff); // 4.07: target coordinates in the memory DC
  Draw(dcMem.GetSafeHdc(),0,0,iWdt,iHgt,true);
  BitBlt(pDC->m_hDC,rcTarget.left,rcTarget.top,rcTarget.right-rcTarget.left,rcTarget.bottom-rcTarget.top,
         dcMem.GetSafeHdc(),0,0,SRCCOPY);
  dcMem.SelectObject(pOldBitmap);
  bmpMem.DeleteObject();
  return true;
  }
