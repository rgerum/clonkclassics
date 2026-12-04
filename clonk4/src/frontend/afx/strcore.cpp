/* Port: mini MFC 4.2 for the Clonk 4 frontend: CString, CTime, CTimeSpan */

/* CString as in MFC 4.2 (strcore.cpp, strex.cpp, winstr.cpp): one pointer
   to the characters, behind a CStringData header with the reference
   count. Copies share the buffer until one of them is written to
   (CopyBeforeWrite); the empty string is the shared _afxInitData with
   nRefs -1, which is never freed. A locked buffer (LockBuffer) has nRefs
   -1 as well and is copied, not shared. Single-byte code page (_MBCS with
   the Windows-1252 ANSI code page): every character is one byte. The
   frontend is single-threaded, so the Interlocked* calls are plain
   increments. */

#include "stdafx.h"
#include "afxwnd_impl.h"

#include <cctype>
#include <clocale>

//==================================================================================
// The empty string
//==================================================================================

// MFC 4.2: _afxInitData {-1, 0, 0, 0}; the 0 after the header is the empty string
static long _afxInitData[] = { -1, 0, 0, 0 };
static CStringData *_afxDataNil = (CStringData*)&_afxInitData;
LPCTSTR _afxPchNil = (LPCTSTR)(((BYTE*)&_afxInitData) + sizeof(CStringData));

// MFC 4.2: afxEmptyString is a CString whose m_pchData is _afxPchNil. The
// object is built on first use (static initialization order).
const CString &AFXAPI AfxGetEmptyString()
  {
  static const CString strEmpty;
  return strEmpty;
  }

// _istspace etc. on single bytes (the char is signed in this build)
static inline BOOL AfxIsSpace(TCHAR ch) { return isspace((unsigned char)ch) != 0; }

//==================================================================================
// Construction, destruction, memory
//==================================================================================

CString::CString()
  {
  Init();
  }

CString::CString(const CString &stringSrc)
  {
  if (stringSrc.GetData()->nRefs >= 0)
    {
    m_pchData = stringSrc.m_pchData;
    ++GetData()->nRefs;
    }
  else
    {
    Init();
    *this = stringSrc.m_pchData;
    }
  }

CString::CString(TCHAR ch, int nLength)
  {
  Init();
  if (nLength >= 1)
    {
    AllocBuffer(nLength);
    memset(m_pchData, ch, nLength);
    }
  }

CString::CString(LPCSTR lpsz)
  {
  Init();
  // MFC: a string resource id in MAKEINTRESOURCE form loads the string
  if (lpsz != NULL && IS_INTRESOURCE(lpsz))
    LoadString(LOWORD((DWORD_PTR)lpsz));
  else
    {
    int nLen = SafeStrlen(lpsz);
    if (nLen != 0)
      {
      AllocBuffer(nLen);
      memcpy(m_pchData, lpsz, nLen*sizeof(TCHAR));
      }
    }
  }

CString::CString(LPCSTR lpch, int nLength)
  {
  Init();
  if (nLength != 0)
    {
    AllocBuffer(nLength);
    memcpy(m_pchData, lpch, nLength*sizeof(TCHAR));
    }
  }

CString::CString(const unsigned char *psz)
  {
  Init();
  *this = (LPCSTR)psz;
  }

CString::~CString()
  {
  if (GetData() != _afxDataNil)
    {
    if (--GetData()->nRefs <= 0)
      delete[] (BYTE*)GetData();
    }
  }

void CString::Init()
  {
  m_pchData = (LPTSTR)_afxPchNil;
  }

// Always allocates one extra character for the terminating zero
void CString::AllocBuffer(int nLen)
  {
  if (nLen == 0)
    Init();
  else
    {
    CStringData *pData = (CStringData*)new BYTE[sizeof(CStringData) + (nLen+1)*sizeof(TCHAR)];
    pData->nRefs = 1;
    pData->data()[nLen] = '\0';
    pData->nDataLength = nLen;
    pData->nAllocLength = nLen;
    m_pchData = pData->data();
    }
  }

void CString::Release()
  {
  if (GetData() != _afxDataNil)
    {
    if (--GetData()->nRefs <= 0)
      delete[] (BYTE*)GetData();
    Init();
    }
  }

void PASCAL CString::Release(CStringData *pData)
  {
  if (pData != _afxDataNil)
    {
    if (--pData->nRefs <= 0)
      delete[] (BYTE*)pData;
    }
  }

void CString::Empty()
  {
  if (GetData()->nDataLength == 0)
    return;
  if (GetData()->nRefs >= 0)
    Release();
  else
    *this = _afxPchNil;
  }

void CString::CopyBeforeWrite()
  {
  if (GetData()->nRefs > 1)
    {
    CStringData *pData = GetData();
    Release();
    AllocBuffer(pData->nDataLength);
    memcpy(m_pchData, pData->data(), (pData->nDataLength+1)*sizeof(TCHAR));
    }
  }

void CString::AllocBeforeWrite(int nLen)
  {
  if (GetData()->nRefs > 1 || nLen > GetData()->nAllocLength)
    {
    Release();
    AllocBuffer(nLen);
    }
  }

int PASCAL CString::SafeStrlen(LPCTSTR lpsz)
  {
  return (lpsz == NULL) ? 0 : lstrlen(lpsz);
  }

// Clones the data of 'this' into a new CString object (Mid, Left, Right)
void CString::AllocCopy(CString &dest, int nCopyLen, int nCopyIndex, int nExtraLen) const
  {
  int nNewLen = nCopyLen + nExtraLen;
  if (nNewLen == 0)
    dest.Init();
  else
    {
    dest.AllocBuffer(nNewLen);
    memcpy(dest.m_pchData, m_pchData+nCopyIndex, nCopyLen*sizeof(TCHAR));
    }
  }

//==================================================================================
// Assignment
//==================================================================================

void CString::AssignCopy(int nSrcLen, LPCTSTR lpszSrcData)
  {
  AllocBeforeWrite(nSrcLen);
  memcpy(m_pchData, lpszSrcData, nSrcLen*sizeof(TCHAR));
  GetData()->nDataLength = nSrcLen;
  m_pchData[nSrcLen] = '\0';
  }

const CString &CString::operator=(const CString &stringSrc)
  {
  if (m_pchData != stringSrc.m_pchData)
    {
    if ((GetData()->nRefs < 0 && GetData() != _afxDataNil) || stringSrc.GetData()->nRefs < 0)
      {
      // actual copy necessary since one of the strings is locked
      AssignCopy(stringSrc.GetData()->nDataLength, stringSrc.m_pchData);
      }
    else
      {
      // can just copy references around
      Release();
      m_pchData = stringSrc.m_pchData;
      ++GetData()->nRefs;
      }
    }
  return *this;
  }

const CString &CString::operator=(LPCSTR lpsz)
  {
  AssignCopy(SafeStrlen(lpsz), lpsz);
  return *this;
  }

const CString &CString::operator=(TCHAR ch)
  {
  AssignCopy(1, &ch);
  return *this;
  }

const CString &CString::operator=(const unsigned char *psz)
  {
  *this = (LPCSTR)psz;
  return *this;
  }

//==================================================================================
// Concatenation
//==================================================================================

// Creates a new buffer with both strings (the operators + and ConcatInPlace)
void CString::ConcatCopy(int nSrc1Len, LPCTSTR lpszSrc1Data, int nSrc2Len, LPCTSTR lpszSrc2Data)
  {
  int nNewLen = nSrc1Len + nSrc2Len;
  if (nNewLen != 0)
    {
    AllocBuffer(nNewLen);
    memcpy(m_pchData, lpszSrc1Data, nSrc1Len*sizeof(TCHAR));
    memcpy(m_pchData+nSrc1Len, lpszSrc2Data, nSrc2Len*sizeof(TCHAR));
    }
  }

CString AFXAPI operator+(const CString &string1, const CString &string2)
  {
  CString s;
  s.ConcatCopy(string1.GetData()->nDataLength, string1.m_pchData,
               string2.GetData()->nDataLength, string2.m_pchData);
  return s;
  }

CString AFXAPI operator+(const CString &string, LPCTSTR lpsz)
  {
  CString s;
  s.ConcatCopy(string.GetData()->nDataLength, string.m_pchData, CString::SafeStrlen(lpsz), lpsz);
  return s;
  }

CString AFXAPI operator+(LPCTSTR lpsz, const CString &string)
  {
  CString s;
  s.ConcatCopy(CString::SafeStrlen(lpsz), lpsz, string.GetData()->nDataLength, string.m_pchData);
  return s;
  }

CString AFXAPI operator+(const CString &string1, TCHAR ch)
  {
  CString s;
  s.ConcatCopy(string1.GetData()->nDataLength, string1.m_pchData, 1, &ch);
  return s;
  }

CString AFXAPI operator+(TCHAR ch, const CString &string)
  {
  CString s;
  s.ConcatCopy(1, &ch, string.GetData()->nDataLength, string.m_pchData);
  return s;
  }

void CString::ConcatInPlace(int nSrcLen, LPCTSTR lpszSrcData)
  {
  // concatenating an empty string is a no-op
  if (nSrcLen == 0)
    return;
  // if the buffer is too small, or we have a width mismatch, just
  // allocate a new buffer (slow but sure)
  if (GetData()->nRefs > 1 || GetData()->nDataLength + nSrcLen > GetData()->nAllocLength)
    {
    // we have to grow the buffer, use the ConcatCopy routine
    CStringData *pOldData = GetData();
    ConcatCopy(GetData()->nDataLength, m_pchData, nSrcLen, lpszSrcData);
    CString::Release(pOldData);
    }
  else
    {
    // fast concatenation when buffer big enough
    memcpy(m_pchData+GetData()->nDataLength, lpszSrcData, nSrcLen*sizeof(TCHAR));
    GetData()->nDataLength += nSrcLen;
    m_pchData[GetData()->nDataLength] = '\0';
    }
  }

const CString &CString::operator+=(LPCTSTR lpsz)
  {
  ConcatInPlace(SafeStrlen(lpsz), lpsz);
  return *this;
  }

const CString &CString::operator+=(TCHAR ch)
  {
  ConcatInPlace(1, &ch);
  return *this;
  }

const CString &CString::operator+=(const CString &string)
  {
  ConcatInPlace(string.GetData()->nDataLength, string.m_pchData);
  return *this;
  }

//==================================================================================
// Buffer access
//==================================================================================

LPTSTR CString::GetBuffer(int nMinBufLength)
  {
  if (GetData()->nRefs > 1 || nMinBufLength > GetData()->nAllocLength)
    {
    // we have to grow the buffer
    CStringData *pOldData = GetData();
    int nOldLen = GetData()->nDataLength; // AllocBuffer will tromp it
    if (nMinBufLength < nOldLen)
      nMinBufLength = nOldLen;
    AllocBuffer(nMinBufLength);
    memcpy(m_pchData, pOldData->data(), (nOldLen+1)*sizeof(TCHAR));
    GetData()->nDataLength = nOldLen;
    CString::Release(pOldData);
    }
  // return a pointer to the character storage for this string
  return m_pchData;
  }

void CString::ReleaseBuffer(int nNewLength)
  {
  CopyBeforeWrite(); // just in case GetBuffer was not called
  if (nNewLength == -1)
    nNewLength = lstrlen(m_pchData); // zero terminated
  GetData()->nDataLength = nNewLength;
  m_pchData[nNewLength] = '\0';
  }

LPTSTR CString::GetBufferSetLength(int nNewLength)
  {
  GetBuffer(nNewLength);
  GetData()->nDataLength = nNewLength;
  m_pchData[nNewLength] = '\0';
  return m_pchData;
  }

void CString::FreeExtra()
  {
  if (GetData()->nDataLength != GetData()->nAllocLength)
    {
    CStringData *pOldData = GetData();
    AllocBuffer(GetData()->nDataLength);
    memcpy(m_pchData, pOldData->data(), pOldData->nDataLength*sizeof(TCHAR));
    CString::Release(pOldData);
    }
  }

LPTSTR CString::LockBuffer()
  {
  LPTSTR lpsz = GetBuffer(0);
  GetData()->nRefs = -1;
  return lpsz;
  }

void CString::UnlockBuffer()
  {
  if (GetData() != _afxDataNil)
    GetData()->nRefs = 1;
  }

void CString::SetAt(int nIndex, TCHAR ch)
  {
  CopyBeforeWrite();
  m_pchData[nIndex] = ch;
  }

//==================================================================================
// Comparison, extraction
//==================================================================================

int CString::Collate(LPCTSTR lpsz) const
  {
  return strcoll(m_pchData, lpsz);
  }

CString CString::Mid(int nFirst) const
  {
  return Mid(nFirst, GetData()->nDataLength - nFirst);
  }

CString CString::Mid(int nFirst, int nCount) const
  {
  // out-of-bounds requests return sensible things
  if (nFirst < 0)
    nFirst = 0;
  if (nCount < 0)
    nCount = 0;
  if (nFirst + nCount > GetData()->nDataLength)
    nCount = GetData()->nDataLength - nFirst;
  if (nFirst > GetData()->nDataLength)
    nCount = 0;
  CString dest;
  AllocCopy(dest, nCount, nFirst, 0);
  return dest;
  }

CString CString::Right(int nCount) const
  {
  if (nCount < 0)
    nCount = 0;
  else if (nCount > GetData()->nDataLength)
    nCount = GetData()->nDataLength;
  CString dest;
  AllocCopy(dest, nCount, GetData()->nDataLength-nCount, 0);
  return dest;
  }

CString CString::Left(int nCount) const
  {
  if (nCount < 0)
    nCount = 0;
  else if (nCount > GetData()->nDataLength)
    nCount = GetData()->nDataLength;
  CString dest;
  AllocCopy(dest, nCount, 0, 0);
  return dest;
  }

// strspn equivalent
CString CString::SpanIncluding(LPCTSTR lpszCharSet) const
  {
  return Left((int)strspn(m_pchData, lpszCharSet));
  }

// strcspn equivalent
CString CString::SpanExcluding(LPCTSTR lpszCharSet) const
  {
  return Left((int)strcspn(m_pchData, lpszCharSet));
  }

//==================================================================================
// Upper/lower/reverse, trimming
//==================================================================================

// Port: _mbsupr/_mbslwr with the ANSI code page; CharUpper/CharLower know
// the Windows-1252 letters
void CString::MakeUpper()
  {
  CopyBeforeWrite();
  CharUpper(m_pchData);
  }

void CString::MakeLower()
  {
  CopyBeforeWrite();
  CharLower(m_pchData);
  }

void CString::MakeReverse()
  {
  CopyBeforeWrite();
  int nLen = GetData()->nDataLength;
  for (int i = 0; i < nLen/2; i++)
    {
    TCHAR ch = m_pchData[i];
    m_pchData[i] = m_pchData[nLen-1-i];
    m_pchData[nLen-1-i] = ch;
    }
  }

void CString::TrimRight()
  {
  CopyBeforeWrite();
  // find beginning of trailing spaces by starting at beginning (DBCS aware)
  LPTSTR lpsz = m_pchData;
  LPTSTR lpszLast = NULL;
  while (*lpsz != '\0')
    {
    if (AfxIsSpace(*lpsz))
      {
      if (lpszLast == NULL)
        lpszLast = lpsz;
      }
    else
      lpszLast = NULL;
    lpsz++;
    }
  if (lpszLast != NULL)
    {
    // truncate at trailing space start
    *lpszLast = '\0';
    GetData()->nDataLength = (int)(lpszLast - m_pchData);
    }
  }

void CString::TrimLeft()
  {
  CopyBeforeWrite();
  // find first non-space character
  LPCTSTR lpsz = m_pchData;
  while (AfxIsSpace(*lpsz))
    lpsz++;
  // fix up data and length
  int nDataLength = GetData()->nDataLength - (int)(lpsz - m_pchData);
  memmove(m_pchData, lpsz, (nDataLength+1)*sizeof(TCHAR));
  GetData()->nDataLength = nDataLength;
  }

//==================================================================================
// Searching
//==================================================================================

int CString::Find(TCHAR ch) const
  {
  // find first single character
  LPCTSTR lpsz = strchr(m_pchData, ch);
  // return -1 if not found and index otherwise
  return (lpsz == NULL) ? -1 : (int)(lpsz - m_pchData);
  }

int CString::ReverseFind(TCHAR ch) const
  {
  // find last single character
  LPCTSTR lpsz = strrchr(m_pchData, ch);
  // return -1 if not found, distance from beginning otherwise
  return (lpsz == NULL) ? -1 : (int)(lpsz - m_pchData);
  }

int CString::FindOneOf(LPCTSTR lpszCharSet) const
  {
  LPCTSTR lpsz = strpbrk(m_pchData, lpszCharSet);
  return (lpsz == NULL) ? -1 : (int)(lpsz - m_pchData);
  }

int CString::Find(LPCTSTR lpszSub) const
  {
  // find first matching substring
  LPCTSTR lpsz = (LPCTSTR)_mbsstr((const unsigned char*)m_pchData, (const unsigned char*)lpszSub);
  // return -1 for not found, distance from beginning otherwise
  return (lpsz == NULL) ? -1 : (int)(lpsz - m_pchData);
  }

//==================================================================================
// Formatting
//==================================================================================

// MFC 4.2 estimates the length from the format string and calls
// _vstprintf; the port asks vsnprintf for the exact length.
void CString::FormatV(LPCTSTR lpszFormat, va_list argList)
  {
  va_list argListSave;
  va_copy(argListSave, argList);
  int nMaxLen = vsnprintf(NULL, 0, lpszFormat, argListSave);
  va_end(argListSave);
  if (nMaxLen < 0) nMaxLen = 0;
  GetBuffer(nMaxLen);
  vsnprintf(m_pchData, nMaxLen+1, lpszFormat, argList);
  ReleaseBuffer();
  }

// formatting (using wsprintf style formatting)
void AFX_CDECL CString::Format(LPCTSTR lpszFormat, ...)
  {
  va_list argList;
  va_start(argList, lpszFormat);
  FormatV(lpszFormat, argList);
  va_end(argList);
  }

void AFX_CDECL CString::Format(UINT nFormatID, ...)
  {
  CString strFormat;
  strFormat.LoadString(nFormatID);
  va_list argList;
  va_start(argList, nFormatID);
  FormatV(strFormat, argList);
  va_end(argList);
  }

//==================================================================================
// Resource strings
//==================================================================================

// MFC 4.2 (static library): the string table of AfxGetResourceHandle()
int AFXAPI AfxLoadString(UINT nID, LPTSTR lpszBuf, UINT nMaxBuf)
  {
  int nLen = ::LoadString(AfxGetResourceHandle(), nID, lpszBuf, nMaxBuf);
  if (nLen == 0)
    lpszBuf[0] = '\0';
  return nLen;
  }

#define CHAR_FUDGE 1 // one TCHAR unused is good enough

BOOL CString::LoadString(UINT nID)
  {
  // try fixed buffer first (to avoid wasting space in the heap)
  TCHAR szTemp[256];
  int nLen = AfxLoadString(nID, szTemp, sizeof(szTemp)/sizeof(szTemp[0]));
  if ((int)(sizeof(szTemp)/sizeof(szTemp[0])) - nLen > CHAR_FUDGE)
    {
    *this = szTemp;
    return nLen > 0;
    }
  // try buffer size of 512, then larger size until entire string is retrieved
  int nSize = 256;
  do
    {
    nSize += 256;
    nLen = AfxLoadString(nID, GetBuffer(nSize-1), nSize);
    } while (nSize - nLen <= CHAR_FUDGE);
  ReleaseBuffer();
  return nLen > 0;
  }

BOOL AFXAPI AfxExtractSubString(CString &rString, LPCTSTR lpszFullString, int iSubString, TCHAR chSep)
  {
  if (lpszFullString == NULL)
    return FALSE;
  while (iSubString--)
    {
    lpszFullString = strchr(lpszFullString, chSep);
    if (lpszFullString == NULL)
      {
      rString.Empty(); // return empty string as well
      return FALSE;
      }
    lpszFullString++; // point past the separator
    }
  LPCTSTR lpchEnd = strchr(lpszFullString, chSep);
  int nLen = (lpchEnd == NULL) ? lstrlen(lpszFullString) : (int)(lpchEnd - lpszFullString);
  memcpy(rString.GetBufferSetLength(nLen), lpszFullString, nLen*sizeof(TCHAR));
  return TRUE;
  }

// MFC's AfxFormatStrings: %1..%9 in the template are replaced by the strings
static void AfxFormatStrings(CString &rString, LPCTSTR lpszFormat, LPCTSTR const *rglpsz, int nString)
  {
  // determine length of destination string
  int nTotalLen = 0;
  LPCTSTR pchSrc = lpszFormat;
  while (*pchSrc != '\0')
    {
    if (pchSrc[0] == '%' && ((pchSrc[1] >= '0' && pchSrc[1] <= '9') || (pchSrc[1] >= 'A' && pchSrc[1] <= 'Z')))
      {
      // %A comes after %9 -- we'll need it someday
      int i;
      if (pchSrc[1] > '9')
        i = 9 + (pchSrc[1] - 'A');
      else
        i = pchSrc[1] - '1';
      pchSrc += 2;
      if (i >= nString || i < 0)
        ++nTotalLen;
      else if (rglpsz[i] != NULL)
        nTotalLen += lstrlen(rglpsz[i]);
      }
    else
      {
      pchSrc++;
      nTotalLen++;
      }
    }
  pchSrc = lpszFormat;
  LPTSTR pchDest = rString.GetBuffer(nTotalLen);
  while (*pchSrc != '\0')
    {
    if (pchSrc[0] == '%' && ((pchSrc[1] >= '0' && pchSrc[1] <= '9') || (pchSrc[1] >= 'A' && pchSrc[1] <= 'Z')))
      {
      int i;
      if (pchSrc[1] > '9')
        i = 9 + (pchSrc[1] - 'A');
      else
        i = pchSrc[1] - '1';
      pchSrc += 2;
      if (i >= nString || i < 0)
        *pchDest++ = '?';
      else if (rglpsz[i] != NULL)
        {
        lstrcpy(pchDest, rglpsz[i]);
        pchDest += lstrlen(pchDest);
        }
      }
    else
      *pchDest++ = *pchSrc++;
    }
  rString.ReleaseBuffer((int)(pchDest - (LPCTSTR)rString));
  }

void AFXAPI AfxFormatString1(CString &rString, UINT nIDS, LPCTSTR lpsz1)
  {
  CString strFormat;
  strFormat.LoadString(nIDS);
  AfxFormatStrings(rString, strFormat, &lpsz1, 1);
  }

void AFXAPI AfxFormatString2(CString &rString, UINT nIDS, LPCTSTR lpsz1, LPCTSTR lpsz2)
  {
  LPCTSTR rglpsz[2] = { lpsz1, lpsz2 };
  CString strFormat;
  strFormat.LoadString(nIDS);
  AfxFormatStrings(rString, strFormat, rglpsz, 2);
  }

//==================================================================================
// CArchive insertion of CStrings
//==================================================================================

// MFC 4.2: the length as BYTE, or 0xff + WORD, or 0xff 0xffff + DWORD;
// 0xff 0xfffe marks a Unicode string (read only)
CArchive &AFXAPI operator<<(CArchive &ar, const CString &string)
  {
  int nLen = string.GetLength();
  if (nLen < 255)
    ar << (BYTE)nLen;
  else if (nLen < 0xfffe)
    {
    ar << (BYTE)0xff;
    ar << (WORD)nLen;
    }
  else
    {
    ar << (BYTE)0xff;
    ar << (WORD)0xffff;
    ar << (DWORD)nLen;
    }
  ar.Write((LPCTSTR)string, nLen*sizeof(TCHAR));
  return ar;
  }

static UINT AfxReadStringLength(CArchive &ar, BOOL &bUnicode)
  {
  DWORD nNewLen;
  bUnicode = FALSE;
  // attempt BYTE length first
  BYTE bLen;
  ar >> bLen;
  if (bLen < 0xff)
    return bLen;
  // attempt WORD length
  WORD wLen;
  ar >> wLen;
  if (wLen == 0xfffe)
    {
    // a Unicode string: the length follows again
    bUnicode = TRUE;
    ar >> bLen;
    if (bLen < 0xff) return bLen;
    ar >> wLen;
    }
  if (wLen < 0xffff)
    return wLen;
  // read DWORD of length
  ar >> nNewLen;
  return (UINT)nNewLen;
  }

CArchive &AFXAPI operator>>(CArchive &ar, CString &string)
  {
  string.Empty();
  BOOL bUnicode;
  UINT nNewLen = AfxReadStringLength(ar, bUnicode);
  if (nNewLen != 0)
    {
    LPTSTR lpBuf = string.GetBufferSetLength((int)nNewLen);
    for (UINT i = 0; i < nNewLen; i++)
      {
      if (bUnicode)
        {
        WORD wch = 0; ar >> wch;
        lpBuf[i] = (wch < 0x100) ? (TCHAR)wch : '?';
        }
      else
        {
        BYTE ch = 0; ar >> ch;
        lpBuf[i] = (TCHAR)ch;
        }
      }
    }
  return ar;
  }

//==================================================================================
// CTimeSpan, CTime
//==================================================================================

#define maxTimeBufferSize 128

CString CTimeSpan::Format(LPCTSTR pFormat) const
  {
  // formatting timespans: only %D (days), %H, %M, %S and %%
  TCHAR szBuffer[maxTimeBufferSize];
  TCHAR ch;
  LPTSTR pch = szBuffer;
  while ((ch = *pFormat++) != '\0')
    {
    if (pch >= szBuffer + maxTimeBufferSize - 12) break; // Port: no buffer overrun
    if (ch == '%')
      {
      switch (ch = *pFormat++)
        {
        default: // probably a bad format character
        case '%':
          *pch++ = ch;
          break;
        case 'D':
          pch += wsprintf(pch, "%ld", (long)GetDays());
          break;
        case 'H':
          pch += wsprintf(pch, "%02d", GetHours());
          break;
        case 'M':
          pch += wsprintf(pch, "%02d", GetMinutes());
          break;
        case 'S':
          pch += wsprintf(pch, "%02d", GetSeconds());
          break;
        }
      if (!ch) break; // Port: a '%' at the end
      }
    else
      *pch++ = ch;
    }
  *pch = '\0';
  return szBuffer;
  }

CTime PASCAL CTime::GetCurrentTime()
  {
  return CTime((afx_time_t)::time(NULL));
  }

CTime::CTime(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, int nDST)
  {
  struct tm atm;
  memset(&atm, 0, sizeof(atm));
  atm.tm_sec = nSec;
  atm.tm_min = nMin;
  atm.tm_hour = nHour;
  atm.tm_mday = nDay;
  atm.tm_mon = nMonth - 1;   // tm_mon is 0 based
  atm.tm_year = nYear - 1900; // tm_year is 1900 based
  atm.tm_isdst = nDST;
  m_time = (afx_time_t)mktime(&atm);
  }

CTime::CTime(const SYSTEMTIME &sysTime, int nDST)
  {
  if (sysTime.wYear < 1900)
    m_time = 0;
  else
    *this = CTime((int)sysTime.wYear, (int)sysTime.wMonth, (int)sysTime.wDay,
                  (int)sysTime.wHour, (int)sysTime.wMinute, (int)sysTime.wSecond, nDST);
  }

static struct tm AfxLocalTime(afx_time_t t)
  {
  time_t tt = (time_t)t;
  struct tm atm;
  memset(&atm, 0, sizeof(atm));
#ifdef _WIN32
  localtime_s(&atm, &tt);
#else
  localtime_r(&tt, &atm);
#endif
  return atm;
  }

int CTime::GetYear() const { return AfxLocalTime(m_time).tm_year + 1900; }
int CTime::GetMonth() const { return AfxLocalTime(m_time).tm_mon + 1; }
int CTime::GetDay() const { return AfxLocalTime(m_time).tm_mday; }
int CTime::GetHour() const { return AfxLocalTime(m_time).tm_hour; }
int CTime::GetMinute() const { return AfxLocalTime(m_time).tm_min; }
int CTime::GetSecond() const { return AfxLocalTime(m_time).tm_sec; }
int CTime::GetDayOfWeek() const { return AfxLocalTime(m_time).tm_wday + 1; }

CString CTime::Format(LPCTSTR pFormat) const
  {
  TCHAR szBuffer[maxTimeBufferSize];
  struct tm atm = AfxLocalTime(m_time);
  if (!strftime(szBuffer, maxTimeBufferSize, pFormat, &atm))
    szBuffer[0] = '\0';
  return szBuffer;
  }
