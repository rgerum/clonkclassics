/* Port: mini MFC 4.2 for the Clonk 4 frontend: CFile, CArchive, CFileFind */

/* CFile on a C stream (MFC 4.2 uses a Win32 file handle; the port has no
   exceptions, so the CFile(name, flags) constructor and failing reads
   leave the file closed instead of throwing). CArchive reads and writes
   through its CFile directly; the counts and CStrings use MFC 4.2's
   format. CFileFind is MFC 4.2's filefind.cpp on FindFirstFile/
   FindNextFile (kernel.cpp), with the root in 1998 form. */

#include "stdafx.h"
#include "afxwnd_impl.h"

#include <string>

std::string AfxOSPath(LPCSTR lpPath); // kernel.cpp

//==================================================================================
// CFile
//==================================================================================

CFile::CFile()
  {
  m_hFile = (UINT)-1; // hFileNull
  m_bCloseOnDelete = FALSE;
  m_pStream = NULL;
  }

CFile::CFile(LPCTSTR lpszFileName, UINT nOpenFlags)
  {
  m_hFile = (UINT)-1;
  m_bCloseOnDelete = FALSE;
  m_pStream = NULL;
  // MFC throws a CFileException on failure; the port leaves the file closed
  Open(lpszFileName, nOpenFlags);
  }

CFile::~CFile()
  {
  if (m_pStream != NULL && m_bCloseOnDelete)
    Close();
  }

BOOL CFile::Open(LPCTSTR lpszFileName, UINT nOpenFlags, CException *)
  {
  // CFile objects are always binary and CreateFile does not need flag
  nOpenFlags &= ~(UINT)typeBinary;
  if (m_pStream) Close();
  m_bCloseOnDelete = FALSE;
  m_hFile = (UINT)-1;
  m_strFileName.Empty();
  // MFC: the full path of the file
  char szFullPath[MAX_PATH*2];
  if (GetFullPathName(lpszFileName, sizeof(szFullPath), szFullPath, NULL) && szFullPath[0])
    m_strFileName = szFullPath;
  else
    m_strFileName = lpszFileName;
  std::string strOS = AfxOSPath(lpszFileName);
  const char *szMode;
  switch (nOpenFlags & 3)
    {
    case modeRead: default:
      szMode = "rb"; break;
    case modeWrite:
      szMode = (nOpenFlags & modeCreate) ? ((nOpenFlags & modeNoTruncate) ? "r+b" : "wb") : "r+b"; break;
    case modeReadWrite:
      szMode = (nOpenFlags & modeCreate) ? ((nOpenFlags & modeNoTruncate) ? "r+b" : "w+b") : "r+b"; break;
    }
  m_pStream = fopen(strOS.c_str(), szMode);
  // modeCreate|modeNoTruncate: create the file if it does not exist
  if (!m_pStream && (nOpenFlags & modeCreate) && (nOpenFlags & modeNoTruncate))
    m_pStream = fopen(strOS.c_str(), ((nOpenFlags & 3) == modeReadWrite) ? "w+b" : "wb");
  if (!m_pStream)
    {
    m_strFileName.Empty();
    return FALSE;
    }
  m_hFile = (UINT)fileno(m_pStream);
  m_bCloseOnDelete = TRUE;
  return TRUE;
  }

UINT CFile::Read(void *lpBuf, UINT nCount)
  {
  if (nCount == 0 || !m_pStream)
    return 0; // avoid Win32 "null-read"
  fseek(m_pStream, 0, SEEK_CUR); // switching between writing and reading
  return (UINT)fread(lpBuf, 1, nCount, m_pStream);
  }

void CFile::Write(const void *lpBuf, UINT nCount)
  {
  if (nCount == 0 || !m_pStream)
    return; // avoid Win32 "null-write" option
  fseek(m_pStream, 0, SEEK_CUR);
  fwrite(lpBuf, 1, nCount, m_pStream);
  }

LONG CFile::Seek(LONG lOff, UINT nFrom)
  {
  if (!m_pStream) return -1;
  int iWhence = (nFrom == end) ? SEEK_END : ((nFrom == current) ? SEEK_CUR : SEEK_SET);
  if (fseek(m_pStream, lOff, iWhence) != 0) return -1;
  return (LONG)ftell(m_pStream);
  }

DWORD CFile::GetPosition() const
  {
  if (!m_pStream) return 0;
  return (DWORD)ftell(m_pStream);
  }

DWORD CFile::GetLength() const
  {
  if (!m_pStream) return 0;
  long lCur = ftell(m_pStream);
  fseek(m_pStream, 0, SEEK_END);
  long lLen = ftell(m_pStream);
  fseek(m_pStream, lCur, SEEK_SET);
  return (DWORD)lLen;
  }

void CFile::Flush()
  {
  if (m_pStream) fflush(m_pStream);
  }

void CFile::Close()
  {
  if (m_pStream != NULL)
    fclose(m_pStream);
  m_pStream = NULL;
  m_hFile = (UINT)-1;
  m_bCloseOnDelete = FALSE;
  m_strFileName.Empty();
  }

void CFile::Abort()
  {
  Close();
  }

//==================================================================================
// CArchive
//==================================================================================

CArchive::CArchive(CFile *pFile, UINT nMode, int, void *)
  {
  m_nMode = nMode;
  m_pFile = pFile;
  }

CArchive::~CArchive()
  {
  // Close makes m_pFile NULL; storing archives are flushed
  if (m_pFile != NULL && !(m_nMode & bNoFlushOnDelete))
    Close();
  }

UINT CArchive::Read(void *lpBuf, UINT nMax)
  {
  if (nMax == 0 || !m_pFile)
    return 0;
  return m_pFile->Read(lpBuf, nMax);
  }

void CArchive::Write(const void *lpBuf, UINT nMax)
  {
  if (nMax == 0 || !m_pFile)
    return;
  m_pFile->Write(lpBuf, nMax);
  }

void CArchive::Flush()
  {
  if (m_pFile && IsStoring())
    m_pFile->Flush();
  }

void CArchive::Close()
  {
  Flush();
  m_pFile = NULL;
  }

void CArchive::Abort()
  {
  m_pFile = NULL;
  }

// MFC 4.2: counts below 0xffff as a WORD, else 0xffff and a DWORD
void CArchive::WriteCount(DWORD dwCount)
  {
  if (dwCount < 0xFFFF)
    *this << (WORD)dwCount;
  else
    {
    *this << (WORD)0xFFFF;
    *this << dwCount;
    }
  }

DWORD CArchive::ReadCount()
  {
  WORD wCount = 0;
  *this >> wCount;
  if (wCount != 0xFFFF)
    return wCount;
  DWORD dwCount = 0;
  *this >> dwCount;
  return dwCount;
  }

// A text line with "\r\n" (MFC 4.2 writes the string as it is; the app
// adds the line ends)
void CArchive::WriteString(LPCTSTR lpsz)
  {
  Write(lpsz, lstrlen(lpsz) * sizeof(TCHAR));
  }

// Reads a line up to '\n' and strips "\r\n"; FALSE at the end of the file
BOOL CArchive::ReadString(CString &rString)
  {
  rString.Empty();
  BOOL fRead = FALSE;
  TCHAR ch;
  while (Read(&ch, 1) == 1)
    {
    fRead = TRUE;
    if (ch == '\n') break;
    rString += ch;
    }
  if (!rString.IsEmpty() && rString[rString.GetLength()-1] == '\r')
    rString = rString.Left(rString.GetLength()-1);
  return fRead;
  }

//==================================================================================
// CFileFind (filefind.cpp)
//==================================================================================

CFileFind::CFileFind()
  {
  m_pFoundInfo = NULL;
  m_pNextInfo = NULL;
  m_hContext = NULL;
  m_bGotLast = FALSE;
  m_chDirSeparator = '\\';
  }

CFileFind::~CFileFind()
  {
  Close();
  }

void CFileFind::Close()
  {
  if (m_pFoundInfo != NULL)
    {
    delete (WIN32_FIND_DATA*)m_pFoundInfo;
    m_pFoundInfo = NULL;
    }
  if (m_pNextInfo != NULL)
    {
    delete (WIN32_FIND_DATA*)m_pNextInfo;
    m_pNextInfo = NULL;
    }
  if (m_hContext != NULL && m_hContext != INVALID_HANDLE_VALUE)
    {
    CloseContext();
    m_hContext = NULL;
    }
  }

void CFileFind::CloseContext()
  {
  ::FindClose(m_hContext);
  }

BOOL CFileFind::FindFile(LPCTSTR pstrName, DWORD)
  {
  Close();
  m_pNextInfo = new WIN32_FIND_DATA;
  m_bGotLast = FALSE;
  if (pstrName == NULL)
    pstrName = "*.*";
  lstrcpyn(((WIN32_FIND_DATA*)m_pNextInfo)->cFileName, pstrName, MAX_PATH);
  m_hContext = ::FindFirstFile(pstrName, (WIN32_FIND_DATA*)m_pNextInfo);
  if (m_hContext == INVALID_HANDLE_VALUE)
    {
    DWORD dwTemp = ::GetLastError();
    Close();
    ::SetLastError(dwTemp);
    return FALSE;
    }
  // _tfullpath: the root is the full path of the pattern up to the last whack
  LPTSTR pstrRoot = m_strRoot.GetBufferSetLength(_MAX_PATH);
  DWORD dwLen = GetFullPathName(pstrName, _MAX_PATH, pstrRoot, NULL);
  if (dwLen == 0 || dwLen >= _MAX_PATH)
    {
    m_strRoot.ReleaseBuffer(0);
    Close();
    ::SetLastError(123); // ERROR_INVALID_NAME
    return FALSE;
    }
  else
    {
    // find the last forward or backward whack
    LPTSTR pstrBack = strrchr(pstrRoot, '\\');
    LPTSTR pstrFront = strrchr(pstrRoot, '/');
    if (pstrFront != NULL || pstrBack != NULL)
      {
      if (pstrFront == NULL)
        pstrFront = pstrRoot;
      if (pstrBack == NULL)
        pstrBack = pstrRoot;
      // from the start to the last whack is the root
      if (pstrFront >= pstrBack)
        *pstrFront = '\0';
      else
        *pstrBack = '\0';
      }
    m_strRoot.ReleaseBuffer(-1);
    }
  return TRUE;
  }

BOOL CFileFind::FindNextFile()
  {
  if (m_hContext == NULL)
    return FALSE;
  if (m_pFoundInfo == NULL)
    m_pFoundInfo = new WIN32_FIND_DATA;
  void *pTemp = m_pFoundInfo;
  m_pFoundInfo = m_pNextInfo;
  m_pNextInfo = pTemp;
  return ::FindNextFile(m_hContext, (LPWIN32_FIND_DATA)m_pNextInfo);
  }

DWORD CFileFind::GetLength() const
  {
  if (m_pFoundInfo != NULL)
    return ((LPWIN32_FIND_DATA)m_pFoundInfo)->nFileSizeLow;
  return 0;
  }

CString CFileFind::GetFileName() const
  {
  CString ret;
  if (m_pFoundInfo != NULL)
    ret = ((LPWIN32_FIND_DATA)m_pFoundInfo)->cFileName;
  return ret;
  }

CString CFileFind::GetFilePath() const
  {
  CString strResult = m_strRoot;
  if (strResult.IsEmpty() || (strResult[strResult.GetLength()-1] != '\\' && strResult[strResult.GetLength()-1] != '/'))
    strResult += m_chDirSeparator;
  strResult += GetFileName();
  return strResult;
  }

// _tsplitpath's fname: the name without its extension
CString CFileFind::GetFileTitle() const
  {
  CString strFullName = GetFileName();
  int iDot = strFullName.ReverseFind('.');
  if (iDot < 0)
    return strFullName;
  return strFullName.Left(iDot);
  }

CString CFileFind::GetFileURL() const
  {
  CString strResult("file://");
  strResult += GetFilePath();
  return strResult;
  }

CString CFileFind::GetRoot() const
  {
  return m_strRoot;
  }

BOOL CFileFind::GetLastWriteTime(FILETIME *pTimeStamp) const
  {
  if (m_pFoundInfo != NULL && pTimeStamp != NULL)
    {
    *pTimeStamp = ((LPWIN32_FIND_DATA)m_pFoundInfo)->ftLastWriteTime;
    return TRUE;
    }
  return FALSE;
  }

BOOL CFileFind::GetLastWriteTime(CTime &refTime) const
  {
  if (m_pFoundInfo != NULL)
    {
    const FILETIME &ft = ((LPWIN32_FIND_DATA)m_pFoundInfo)->ftLastWriteTime;
    uint64_t q = ((uint64_t)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
    refTime = CTime((afx_time_t)(q / 10000000ULL) - 11644473600LL);
    return TRUE;
    }
  return FALSE;
  }

BOOL CFileFind::IsDots() const
  {
  // return TRUE if the file name is "." or ".." and
  // the file is a directory
  BOOL bResult = FALSE;
  if (m_pFoundInfo != NULL && IsDirectory())
    {
    LPWIN32_FIND_DATA pFindData = (LPWIN32_FIND_DATA)m_pFoundInfo;
    if (pFindData->cFileName[0] == '.')
      {
      if (pFindData->cFileName[1] == '\0' ||
          (pFindData->cFileName[1] == '.' && pFindData->cFileName[2] == '\0'))
        bResult = TRUE;
      }
    }
  return bResult;
  }

BOOL CFileFind::MatchesMask(DWORD dwMask) const
  {
  if (m_pFoundInfo != NULL)
    return (!!(((LPWIN32_FIND_DATA)m_pFoundInfo)->dwFileAttributes & dwMask));
  else
    return FALSE;
  }
