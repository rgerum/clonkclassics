/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* Free helper functions: resources, strings, paths, file dialogs, value
   scaling. Paths use '\\' as in 1998. */

#include "stdafx.h"
#include "FrontendUtil.h"
#include "ClonkApp.h"
#include "resource.h"

//------------------------------------ Resources ----------------------------------

// 4.07: 0x41b362
void LoadPaletteResource(UINT nBitmapID, CPalette *pPalette)
  {
  HRSRC hResInfo=FindResource(((CClonkApp*)AfxGetApp())->m_hResBitmaps,MAKEINTRESOURCE(nBitmapID),RT_BITMAP);
  HGLOBAL hResData=LoadResource(((CClonkApp*)AfxGetApp())->m_hResBitmaps,hResInfo);
  BITMAPINFO *pBMI=(BITMAPINFO*)LockResource(hResData);
  // The colour table of the bitmap
  LOGPALETTE *pLogPal=(LOGPALETTE*)new BYTE[sizeof(LOGPALETTE)+255*sizeof(PALETTEENTRY)]; // 4.07: 0x404
  pLogPal->palVersion=0x300;
  pLogPal->palNumEntries=256;
  for (int cnt=0; cnt<256; cnt++)
    {
    pLogPal->palPalEntry[cnt].peRed=pBMI->bmiColors[cnt].rgbRed;
    pLogPal->palPalEntry[cnt].peGreen=pBMI->bmiColors[cnt].rgbGreen;
    pLogPal->palPalEntry[cnt].peBlue=pBMI->bmiColors[cnt].rgbBlue;
    pLogPal->palPalEntry[cnt].peFlags=0;
    }
  pPalette->CreatePalette(pLogPal);
  delete [] (BYTE*)pLogPal;
  }

// 4.07: 0x41b3f3
void LoadImageListResource(UINT nBitmapID, CImageList *pImageList, int cx, int cy)
  {
  CBitmap bmp;
  bmp.LoadBitmap(nBitmapID);
  pImageList->DeleteImageList();
  pImageList->Create(cx,cy,ILC_COLOR4|ILC_MASK,0,20);
  ImageList_AddMasked(pImageList->m_hImageList,(HBITMAP)bmp.GetSafeHandle(),RGB(255,0,255));
  bmp.DeleteObject();
  }

// 4.07: 0x41b473
int GetScreenBitsPerPixel()
  {
  HDC hDC=GetDC(NULL);
  int iBits=GetDeviceCaps(hDC,BITSPIXEL);
  ReleaseDC(NULL,hDC);
  return iBits;
  }

// 4.07: 0x41b498
BOOL DrawImageListIcon(CImageList *pImageList, CDC *pDC, CWnd *pCtrl, int iImage)
  {
  CRect rect;
  ::GetWindowRect(pCtrl->m_hWnd,&rect);
  CWnd *pParent=CWnd::FromHandle(::GetParent(pCtrl->m_hWnd));
  if (!pParent) return FALSE;
  pParent->ScreenToClient(&rect);
  return (ImageList_Draw(pImageList->m_hImageList,iImage,pDC->GetSafeHdc(),rect.left,rect.top,ILD_TRANSPARENT)==TRUE);
  }

// 4.07: 0x41bf49
int GetComCtlVersion()
  {
  int iVersion=0;
  HMODULE hComCtl=LoadLibrary("comctl32.dll");
  if (hComCtl)
    {
    DLLGETVERSIONPROC pDllGetVersion=(DLLGETVERSIONPROC)GetProcAddress(hComCtl,"DllGetVersion");
    if (!pDllGetVersion)
      iVersion=400;
    else
      {
      DLLVERSIONINFO dvi;
      memset(&dvi,0,sizeof(dvi));
      dvi.cbSize=sizeof(dvi);
      if (SUCCEEDED(pDllGetVersion(&dvi)))
        iVersion=dvi.dwMajorVersion*100+dvi.dwMinorVersion;
      }
    FreeLibrary(hComCtl);
    }
  return iVersion;
  }

//------------------------------------- Strings -----------------------------------

// 4.07: 0x41b511
CString LoadResString(UINT nID)
  {
  CString strText;
  strText.LoadString(nID);
  return strText;
  }

// 4.07: 0x472b30
static char LoadResStringBuffer[256];

// 4.07: 0x41b566
char *LoadResStringStatic(UINT nID)
  {
  LoadString(AfxGetResourceHandle(),nID,LoadResStringBuffer,256);
  return LoadResStringBuffer;
  }

// 4.07: 0x41b589
CString DescrambleResString(UINT nID, CString strKey)
  {
  return UnscrambleString(LoadResString(nID),strKey);
  }

// 4.07: 0x41b5f2
CString ScrambleString(CString strText, CString strKey)
  {
  if (strKey.GetLength()==0) strKey="+$-)&*#+,!";
  int iKeyLen=strKey.GetLength();
  int iLength=strText.GetLength();
  for (int iChar=0,iKey=0; iChar<iLength; iChar++,iKey++)
    {
    if (iKey==iKeyLen) iKey=0;
    char cChar=strText[iChar];
    if ((cChar>=0x20) && (cChar<=0x7e))
      strText.SetAt(iChar,(char)ScrambleChar(cChar,strKey[iKey]));
    }
  return strText;
  }

// 4.07: 0x41b6ae
CString UnscrambleString(CString strText, CString strKey)
  {
  if (strKey.GetLength()==0) strKey="+$-)&*#+,!";
  int iKeyLen=strKey.GetLength();
  int iLength=strText.GetLength();
  for (int iChar=0,iKey=0; iChar<iLength; iChar++,iKey++)
    {
    if (iKey==iKeyLen) iKey=0;
    char cChar=strText[iChar];
    if ((cChar>=0x20) && (cChar<=0x7e))
      strText.SetAt(iChar,(char)UnscrambleChar(cChar,strKey[iKey]));
    }
  return strText;
  }

// 4.07: 0x41b76a
int ScrambleChar(char cChar, char cKey)
  {
  int iChar=cChar+(char)(cKey-0x20);
  if (iChar>0x7e) iChar-=0x5e;
  return iChar;
  }

// 4.07: 0x41b783
int UnscrambleChar(char cChar, char cKey)
  {
  int iChar=cChar-(char)(cKey-0x20);
  if (iChar<0x20) iChar+=0x5e;
  return iChar;
  }

// 4.07: 0x41b79c
CString TimeString(int iSeconds)
  {
  CTimeSpan tsTime(iSeconds);
  CString strTime=tsTime.Format(":%M:%S");
  CString strHours;
  strHours.Format("%02i",iSeconds/3600);
  strTime=strHours+strTime;
  return strTime;
  }

// 4.07: 0x4197d7
CString &StrDelete(CString &rString, int nIndex, int nCount)
  {
  int nLength=rString.GetLength();
  if (nIndex<nLength)
    {
    int nBytes;
    if ((nCount<0) || (nLength-nIndex<nCount)) nBytes=nCount=nLength-nIndex;
    else nBytes=nLength-nIndex; // 4.07: one byte per deleted character too many (reads past the terminator for nCount>1)
    LPTSTR pBuffer=rString.GetBuffer(nLength);
    memmove(pBuffer+nIndex,pBuffer+nIndex+nCount,nBytes);
    rString.ReleaseBuffer(nLength-nCount);
    }
  return rString;
  }

// 4.07: 0x419839
CString StrGetSegment(const CString &rString, CString strSeparator, int iIndex)
  {
  LPCTSTR szData=rString;
  LPCTSTR szStart=szData;
  int iSepLen=lstrlen(strSeparator);
  int iSegLen;
  // Port: 4.07 takes Mid() of garbage values for a negative index
  if (iIndex<0) return "";
  for (LPCTSTR szPos=szData; iIndex>=0; iIndex--)
    {
    szStart=szPos;
    LPCTSTR szFound=(LPCTSTR)_mbsstr((const unsigned char*)szPos,(const unsigned char*)(LPCTSTR)strSeparator);
    // Last segment: the rest
    if (!szFound) { iSegLen=lstrlen(szPos); szPos+=iSegLen; }
    else { iSegLen=(int)(szFound-szPos); szPos=szFound+iSepLen; }
    }
  return rString.Mid((int)(szStart-szData),iSegLen);
  }

// 4.07: 0x4198e0
int StrSegmentCount(const CString &rString, LPCTSTR szSeparator)
  {
  const unsigned char *pPos=(const unsigned char*)(LPCTSTR)rString;
  int iSepLen=lstrlen(szSeparator);
  int iCount=1;
  while ((pPos=_mbsstr(pPos,(const unsigned char*)szSeparator)))
    { iCount++; pPos+=iSepLen; }
  return iCount;
  }

//-------------------------------------- Paths ------------------------------------

// 4.07: 0x41b854
void MakeValidFileName(CString &rstrName)
  {
  CString strName=rstrName;
  const char *szInvalid="\\\"/:*?<>|"; // 4.07: 0x469758
  for (int iChar=0; iChar<strName.GetLength(); iChar++)
    for (int iInv=0; iInv<(int)strlen(szInvalid); iInv++)
      if (strName[iChar]==szInvalid[iInv])
        { StrDelete(strName,iChar,1); iChar--; break; }
  strName.TrimLeft();
  strName.TrimRight();
  if (strName.GetLength()==0) strName=CString(LoadResString(IDS_NONAME));
  rstrName=strName;
  }

// 4.07: 0x41b946
CString GetFileName(CString strPath)
  {
  int iPos=strPath.ReverseFind('\\')+1;
  if (iPos<1) return strPath;
  return strPath.Mid(iPos);
  }

// 4.07: 0x41b9a7
CString GetPath(CString strPath)
  {
  // With the trailing backslash
  int iPos=strPath.ReverseFind('\\')+1;
  if (iPos<1) return "";
  return strPath.Left(iPos);
  }

// 4.07: 0x41ba09
CString AddBackslash(CString strPath)
  {
  if (_mbscmp((const unsigned char*)(LPCTSTR)strPath.Right(1),(const unsigned char*)"\\")==0) return strPath;
  return strPath+"\\";
  }

// 4.07: 0x41ba91
CString GetFileTitle(CString strPath)
  {
  int iNamePos=strPath.ReverseFind('\\')+1;
  int iExtPos=strPath.ReverseFind('.')+1;
  // A dot in a directory name is no extension
  if (iExtPos<iNamePos) iExtPos=0;
  if (iNamePos==0)
    {
    if (iExtPos==0) return strPath;
    return strPath.Left(iExtPos-1);
    }
  if (iExtPos==0) return strPath.Mid(iNamePos);
  return strPath.Mid(iNamePos,iExtPos-iNamePos-1);
  }

// 4.07: 0x41bb36
CString GetExtension(CString strPath)
  {
  int iPos=strPath.ReverseFind('.')+1;
  if (iPos<1) return "";
  return strPath.Mid(iPos);
  }

// 4.07: 0x41bb98
BOOL FileExists(CString strFilename)
  {
  CFileFind fFind;
  return (fFind.FindFile(strFilename)!=0);
  }

// 4.07: 0x41bbf2
BOOL IsDirWritable(CString strDir)
  {
  CString strTestFile=AddBackslash(strDir)+LoadResString(IDS_FILE_WRITETEST);
  DeleteFile(strTestFile);
  HANDLE hFile=CreateFile(strTestFile,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,NULL);
  if (hFile==INVALID_HANDLE_VALUE) return FALSE;
  CloseHandle(hFile);
  DeleteFile(strTestFile);
  return TRUE;
  }

//---------------------------------- File dialogs ---------------------------------

// 4.07: 0x41bcd1
CString OpenFileDialog(CString strFilter)
  {
  CFileDialog dlg(TRUE,NULL,NULL,OFN_HIDEREADONLY|OFN_NOCHANGEDIR|OFN_FILEMUSTEXIST,strFilter,NULL);
  if (dlg.DoModal()==IDOK) return dlg.GetPathName();
  return CString();
  }

// 4.07: 0x41bda6
CString SaveFileDialog(CString strFilter, LPCTSTR szFilename)
  {
  CFileDialog dlg(FALSE,NULL,szFilename,OFN_HIDEREADONLY|OFN_NOCHANGEDIR,strFilter,NULL);
  if (dlg.DoModal()==IDOK) return dlg.GetPathName();
  return CString();
  }

//-------------------------------------- Values -----------------------------------

// 4.07: 0x41be58
int ScaleValue(int iValue, int iFrom0, int iFrom1, int iTo0, int iTo1)
  {
  return RoundToInt((double)(iTo1-iTo0)*(double)(iValue-iFrom0)/(double)(iFrom1-iFrom0)+(double)iTo0);
  }

// 4.07: 0x41be90
int RoundToInt(double dValue)
  {
  int iValue=(int)dValue; // _ftol: truncates
  if (dValue-(double)iValue<0.5) return iValue;
  return iValue+1;
  }

// 4.07: 0x41bed3
int BoundEditValue(CWnd *pEdit, int iMin, int iMax)
  {
  CString strValue;
  pEdit->GetWindowText(strValue);
  int iValue=BoundBy(atoi(strValue),iMin,iMax);
  strValue.Format("%i",iValue);
  pEdit->SetWindowText(strValue);
  return iValue;
  }
