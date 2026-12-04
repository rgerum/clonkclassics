/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The object definitions as the frontend keeps them: the engine's
   C4DefList and an image list with one 32x32 picture per definition */

#include "stdafx.h"
#include "FrontendDefList.h"

// 4.07: 0x4024c2
CFrontendDefList::CFrontendDefList()
  {
  }

// 4.07: 0x402e87
CFrontendDefList::~CFrontendDefList()
  {
  // ~CImageList (m_imlPictures), then C4DefList::Clear (0x420a50, the
  // inline ~C4DefList)
  m_imlPictures.DeleteImageList();
  Clear();
  }

// 4.07: 0x4024f3
int CFrontendDefList::Load(CString strFilename, DWORD dwLoadWhat, CString strLanguage)
  {
  int iResult = C4DefList::Load(strFilename, dwLoadWhat, strLanguage);
  if (iResult)
    BuildImageList();
  return iResult;
  }

// 4.07: 0x40254d
int CFrontendDefList::RemoveTemporary()
  {
  int iResult = C4DefList::RemoveTemporary();
  BuildImageList();
  return iResult;
  }

// 4.07: 0x402564
void CFrontendDefList::BuildImageList()
  {
  m_imlPictures.DeleteImageList();
  m_imlPictures.Create(32, 32, ILC_COLOR|ILC_MASK, 0, 0x100);
  HDC hDC = ::GetDC(NULL);
  CDC *pDC = CDC::FromHandle(hDC);
  CBitmap bmpPicture;
  bmpPicture.Attach(::CreateCompatibleBitmap(pDC->m_hDC, 32, 32));
  CDC dcSource, dcTarget;
  dcSource.CreateCompatibleDC(pDC);
  dcTarget.CreateCompatibleDC(pDC);
  C4Def *pDef;
  for (int iDef = 0; (pDef = GetDef(iDef, C4D_All)); iDef++)
    {
    // The definition's Image is an engine bitmap (C4Group::ReadDDBSection)
    CBitmap *pOldSource = dcSource.SelectObject(CBitmap::FromHandle(pDef->Image));
    CBitmap *pOldTarget = dcTarget.SelectObject(&bmpPicture);
    dcTarget.BitBlt(0, 0, 32, 32, &dcSource, 0, 0, SRCCOPY);
    dcSource.SelectObject(pOldSource);
    dcTarget.SelectObject(pOldTarget);
    ImageList_AddMasked(m_imlPictures.m_hImageList, (HBITMAP)bmpPicture.m_hObject, RGB(255,0,255));
    }
  ::ReleaseDC(NULL, hDC);
  }
