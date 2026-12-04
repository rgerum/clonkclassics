/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The version resource of a file (GetFileVersionInfo/VerQueryValue). */

#include "stdafx.h"
#include "VersionInfo.h"

// 4.07: 0x40cb01
CVersionInfo::CVersionInfo(LPCSTR szFilename)
  {
  m_pData=NULL;
  m_dwLangCodepage=0;
  if (szFilename) Load(szFilename);
  }

// 4.07: 0x40cb25 (CVersionInfo::Free in the TSV)
CVersionInfo::~CVersionInfo()
  {
  delete [] (BYTE*)m_pData;
  m_pData=NULL;
  m_dwLangCodepage=0;
  }

// 4.07: 0x40cb39
BOOL CVersionInfo::Load(LPCSTR szFilename)
  {
  DWORD dwHandle;
  DWORD dwLen=GetFileVersionInfoSize(szFilename,&dwHandle);
  if (!dwLen) return FALSE;
  m_pData=new BYTE[dwLen];
  DWORD *pTranslation; UINT uLen;
  if (GetFileVersionInfo(szFilename,dwHandle,dwLen,m_pData))
    if (VerQueryValue(m_pData,"\\VarFileInfo\\Translation",(LPVOID*)&pTranslation,&uLen))
      {
      // Language and code page swapped into the "%08lx" form of StringFileInfo
      m_dwLangCodepage=((DWORD)LOWORD(*pTranslation)<<16) | (*pTranslation>>16);
      return TRUE;
      }
  // 4.07: Free
  delete [] (BYTE*)m_pData;
  m_pData=NULL;
  m_dwLangCodepage=0;
  return FALSE;
  }

// 4.07: 0x40cbae
CString CVersionInfo::GetValue(LPCTSTR szName, DWORD dwLangCodepage)
  {
  if (!m_pData) return "";
  if (!dwLangCodepage) dwLangCodepage=m_dwLangCodepage;
  CString strValue;
  CString strSubBlock;
  strSubBlock.Format("\\StringFileInfo\\%08lx\\%s",dwLangCodepage,szName);
  LPVOID pBuffer; UINT uLen;
  if (VerQueryValue(m_pData,strSubBlock.GetBuffer(0),&pBuffer,&uLen))
    strValue=(LPCSTR)pBuffer;
  strSubBlock.ReleaseBuffer();
  return strValue;
  }

// 4.07: 0x40139c
CString CVersionInfo::GetFileVersion()
  {
  return GetValue("FileVersion");
  }
