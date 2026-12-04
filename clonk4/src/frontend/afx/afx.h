/* Port: mini MFC 4.2 for the Clonk 4 frontend: core classes (afx.h) */

/* CObject, CRuntimeClass, CString, CTimeSpan/CTime, CFile, CArchive and
   CFileFind with MFC 4.2's names, members and semantics, as far as the
   frontend uses them (docs/frontend/MFC_API.md). The inline members are
   the ones MFC 4.2 has inline (afx.inl); everything else is implemented by
   package F, the afx runtime (docs/frontend/PACKAGES.md). Object layouts follow MFC where the
   1998 code relied on them (CString is one pointer to the characters
   behind a CStringData header); on 64-bit systems the offsets differ, the
   app code never reads them directly. */

#pragma once

#include "afxwin32.h"

#include <new>

//==================================================================================
// Basic macros
//==================================================================================

#define AFXAPI
#define AFX_CDECL
#define AFX_DATA
#define AFX_DATADEF
#define AFX_CORE_DATA
#define AFX_INLINE inline
#define AFX_STATIC static
#define AFX_STATIC_DATA static
#define AFX_NOVTABLE
#define afx_msg
#define AFX_MSG_CALL

#ifndef ASSERT
#define ASSERT(f) ((void)0)
#endif
#define VERIFY(f) ((void)(f))
#define ASSERT_VALID(pOb) ((void)0)
#define ASSERT_KINDOF(class_name, object) ((void)0)
#define DEBUG_ONLY(f) ((void)0)
#define UNUSED(x)
#define UNUSED_ALWAYS(x) (void)(x)
inline void AFX_CDECL AfxTrace(LPCTSTR, ...) {}
#define TRACE (void)
#define TRACE0(sz)
#define TRACE1(sz, p1)
#define TRACE2(sz, p1, p2)
#define TRACE3(sz, p1, p2, p3)

// Exceptions: MFC 4.2 throws CMemoryException/CFileException/CArchiveException;
// the port has no exception classes. TRY/CATCH compile to plain blocks.
#define TRY {
#define CATCH(class, e) } if (0) { class *e = NULL; (void)e;
#define AND_CATCH(class, e) } else if (0) { class *e = NULL; (void)e;
#define END_CATCH }
#define CATCH_ALL(e) } if (0) { CException *e = NULL; (void)e;
#define END_CATCH_ALL }
#define THROW_LAST()
class CException;

class CObject;
class CString;
class CArchive;
class CDumpContext;
class CFile;

//==================================================================================
// CRuntimeClass, CObject
//==================================================================================

struct CRuntimeClass
  {
  LPCSTR m_lpszClassName;
  int m_nObjectSize;
  UINT m_wSchema;
  CObject *(PASCAL *m_pfnCreateObject)();
  CRuntimeClass *m_pBaseClass;

  CObject *CreateObject();
  BOOL IsDerivedFrom(const CRuntimeClass *pBaseClass) const;
  };

#define RUNTIME_CLASS(class_name) ((CRuntimeClass*)(&class_name::class##class_name))

#define DECLARE_DYNAMIC(class_name) \
  public: \
    static const CRuntimeClass class##class_name; \
    virtual CRuntimeClass *GetRuntimeClass() const;

#define DECLARE_DYNCREATE(class_name) \
  DECLARE_DYNAMIC(class_name) \
  static CObject *PASCAL CreateObject();

#define IMPLEMENT_RUNTIMECLASS(class_name, base_class_name, wSchema, pfnNew) \
  const CRuntimeClass class_name::class##class_name = { \
    #class_name, sizeof(class class_name), wSchema, pfnNew, RUNTIME_CLASS(base_class_name) }; \
  CRuntimeClass *class_name::GetRuntimeClass() const \
    { return RUNTIME_CLASS(class_name); }

#define IMPLEMENT_DYNAMIC(class_name, base_class_name) \
  IMPLEMENT_RUNTIMECLASS(class_name, base_class_name, 0xFFFF, NULL)

#define IMPLEMENT_DYNCREATE(class_name, base_class_name) \
  CObject *PASCAL class_name::CreateObject() { return new class_name; } \
  IMPLEMENT_RUNTIMECLASS(class_name, base_class_name, 0xFFFF, class_name::CreateObject)

// 4.07: vtable slots 0-4 (GetRuntimeClass, scalar deleting destructor,
// Serialize, AssertValid, Dump)
class CObject
  {
  public:
    virtual CRuntimeClass *GetRuntimeClass() const;
    virtual ~CObject();
    virtual void Serialize(CArchive &ar);
    virtual void AssertValid() const;
    virtual void Dump(CDumpContext &dc) const; // 4.07: 0x401670 (out-of-line empty copy in the app)
  protected:
    CObject() {}
  private:
    CObject(const CObject &objectSrc);            // no copies
    void operator=(const CObject &objectSrc);
  public:
    BOOL IsSerializable() const;
    BOOL IsKindOf(const CRuntimeClass *pClass) const;
  public:
    static const CRuntimeClass classCObject;
  };

class CDumpContext
  {
  public:
    CDumpContext &operator<<(LPCTSTR) { return *this; }
    CDumpContext &operator<<(int) { return *this; }
  };

//==================================================================================
// CString
//==================================================================================

// The header in front of a CString's characters (MFC 4.2: nRefs at -0xc)
struct CStringData
  {
  long nRefs;       // reference count; -1 = locked, the empty string has its own
  int nDataLength;
  int nAllocLength;
  TCHAR *data() { return (TCHAR*)(this+1); }
  };

class CString
  {
  public:
    // Constructors
    CString();                              // 4.07 lib: 0x442a00
    CString(const CString &stringSrc);      // 4.07 lib: 0x442a10 (reference counted copy)
    CString(TCHAR ch, int nRepeat = 1);
    CString(LPCSTR lpsz);                   // 4.07 lib: 0x442bb9 (HIWORD(lpsz)==0: LoadString)
    CString(LPCSTR lpch, int nLength);
    CString(const unsigned char *psz);
    ~CString();                             // 4.07 lib: 0x442b4b

    // Attributes & operations
    int GetLength() const { return GetData()->nDataLength; }
    BOOL IsEmpty() const { return GetData()->nDataLength == 0; }
    void Empty();                           // 4.07 lib: 0x442ad6
    TCHAR GetAt(int nIndex) const { return m_pchData[nIndex]; }
    TCHAR operator[](int nIndex) const { return m_pchData[nIndex]; }
    void SetAt(int nIndex, TCHAR ch);       // 4.07 lib: 0x442fd2
    operator LPCTSTR() const { return m_pchData; } // 4.07: 0x410182 (out-of-line copy in the app)

    // Assignment
    const CString &operator=(const CString &stringSrc); // 4.07 lib: 0x442c44
    const CString &operator=(TCHAR ch);
    const CString &operator=(LPCSTR lpsz);  // 4.07 lib: 0x442c93
    const CString &operator=(const unsigned char *psz);

    // Concatenation
    const CString &operator+=(const CString &string); // 4.07 lib: 0x442f23
    const CString &operator+=(TCHAR ch);
    const CString &operator+=(LPCTSTR lpsz); // 4.07 lib: 0x442ee7
    friend CString AFXAPI operator+(const CString &string1, const CString &string2); // 4.07 lib: 0x442d3a
    friend CString AFXAPI operator+(const CString &string, TCHAR ch);              // 4.07 lib: 0x43c710
    friend CString AFXAPI operator+(TCHAR ch, const CString &string);              // 4.07 lib: 0x43c772
    friend CString AFXAPI operator+(const CString &string, LPCTSTR lpsz);          // 4.07 lib: 0x442da0
    friend CString AFXAPI operator+(LPCTSTR lpsz, const CString &string);          // 4.07 lib: 0x442e14

    // Comparison (_mbscmp/_mbsicmp, as in MFC with _MBCS)
    int Compare(LPCTSTR lpsz) const { return _mbscmp((const unsigned char*)m_pchData, (const unsigned char*)lpsz); }
    int CompareNoCase(LPCTSTR lpsz) const { return _mbsicmp((const unsigned char*)m_pchData, (const unsigned char*)lpsz); }
    int Collate(LPCTSTR lpsz) const;

    // Extraction
    CString Mid(int nFirst, int nCount) const; // 4.07 lib: 0x43c7f7
    CString Mid(int nFirst) const;             // 4.07 lib: 0x43c7d4
    CString Left(int nCount) const;            // 4.07 lib: 0x43c8ff
    CString Right(int nCount) const;           // 4.07 lib: 0x43c882
    CString SpanIncluding(LPCTSTR lpszCharSet) const;
    CString SpanExcluding(LPCTSTR lpszCharSet) const; // 4.07 lib: 0x43c976

    // Upper/lower/reverse conversion, trimming
    void MakeUpper();
    void MakeLower();
    void MakeReverse();
    void TrimRight();                          // 4.07 lib: 0x43ccc3
    void TrimLeft();                           // 4.07 lib: 0x43cd0c

    // Searching
    int Find(TCHAR ch) const;
    int ReverseFind(TCHAR ch) const;           // 4.07 lib: 0x43c9a0
    int FindOneOf(LPCTSTR lpszCharSet) const;
    int Find(LPCTSTR lpszSub) const;

    // Formatting
    void AFX_CDECL Format(LPCTSTR lpszFormat, ...); // 4.07 lib: 0x43cc67
    void AFX_CDECL Format(UINT nFormatID, ...);     // 4.07 lib: 0x43cc7a
    void FormatV(LPCTSTR lpszFormat, va_list argList);

    // Windows support: the string table of AfxGetResourceHandle()
    BOOL LoadString(UINT nID);                 // 4.07 lib: 0x443a5c
    void AnsiToOem() {}
    void OemToAnsi() {}

    // Buffer access
    LPTSTR GetBuffer(int nMinBufLength);       // 4.07 lib: 0x442f3b
    void ReleaseBuffer(int nNewLength = -1);   // 4.07 lib: 0x442f8a
    LPTSTR GetBufferSetLength(int nNewLength);
    void FreeExtra();
    LPTSTR LockBuffer();
    void UnlockBuffer();

  protected:
    LPTSTR m_pchData; // +0 the characters; GetData() is the header in front of them

    CStringData *GetData() const { return ((CStringData*)m_pchData)-1; }
    void Init();
    void AllocCopy(CString &dest, int nCopyLen, int nCopyIndex, int nExtraLen) const;
    void AllocBuffer(int nLen);
    void AssignCopy(int nSrcLen, LPCTSTR lpszSrcData);
    void ConcatCopy(int nSrc1Len, LPCTSTR lpszSrc1Data, int nSrc2Len, LPCTSTR lpszSrc2Data);
    void ConcatInPlace(int nSrcLen, LPCTSTR lpszSrcData);
    void CopyBeforeWrite();
    void AllocBeforeWrite(int nLen);
    void Release();
    static void PASCAL Release(CStringData *pData);
    static int PASCAL SafeStrlen(LPCTSTR lpsz);
  };

// The shared empty string (MFC: _afxPchNil / afxEmptyString)
extern LPCTSTR _afxPchNil;
const CString &AFXAPI AfxGetEmptyString();
#define afxEmptyString AfxGetEmptyString()

inline bool AFXAPI operator==(const CString &s1, const CString &s2) { return s1.Compare(s2) == 0; }
inline bool AFXAPI operator==(const CString &s1, LPCTSTR s2) { return s1.Compare(s2) == 0; }
inline bool AFXAPI operator==(LPCTSTR s1, const CString &s2) { return s2.Compare(s1) == 0; }
inline bool AFXAPI operator!=(const CString &s1, const CString &s2) { return s1.Compare(s2) != 0; }
inline bool AFXAPI operator!=(const CString &s1, LPCTSTR s2) { return s1.Compare(s2) != 0; }
inline bool AFXAPI operator!=(LPCTSTR s1, const CString &s2) { return s2.Compare(s1) != 0; }
inline bool AFXAPI operator<(const CString &s1, const CString &s2) { return s1.Compare(s2) < 0; }
inline bool AFXAPI operator<(const CString &s1, LPCTSTR s2) { return s1.Compare(s2) < 0; }
inline bool AFXAPI operator<(LPCTSTR s1, const CString &s2) { return s2.Compare(s1) > 0; }
inline bool AFXAPI operator>(const CString &s1, const CString &s2) { return s1.Compare(s2) > 0; }
inline bool AFXAPI operator>(const CString &s1, LPCTSTR s2) { return s1.Compare(s2) > 0; }
inline bool AFXAPI operator>(LPCTSTR s1, const CString &s2) { return s2.Compare(s1) < 0; }
inline bool AFXAPI operator<=(const CString &s1, const CString &s2) { return s1.Compare(s2) <= 0; }
inline bool AFXAPI operator<=(const CString &s1, LPCTSTR s2) { return s1.Compare(s2) <= 0; }
inline bool AFXAPI operator<=(LPCTSTR s1, const CString &s2) { return s2.Compare(s1) >= 0; }
inline bool AFXAPI operator>=(const CString &s1, const CString &s2) { return s1.Compare(s2) >= 0; }
inline bool AFXAPI operator>=(const CString &s1, LPCTSTR s2) { return s1.Compare(s2) >= 0; }
inline bool AFXAPI operator>=(LPCTSTR s1, const CString &s2) { return s2.Compare(s1) <= 0; }

// Resource string helpers (the app's own LoadResString is in FrontendUtil.h)
BOOL AFXAPI AfxExtractSubString(CString &rString, LPCTSTR lpszFullString, int iSubString, TCHAR chSep = '\n');
void AFXAPI AfxFormatString1(CString &rString, UINT nIDS, LPCTSTR lpsz1);
void AFXAPI AfxFormatString2(CString &rString, UINT nIDS, LPCTSTR lpsz1, LPCTSTR lpsz2);
int AFXAPI AfxLoadString(UINT nIDS, LPTSTR lpszBuf, UINT nMaxBuf = 256);

//==================================================================================
// CTimeSpan, CTime
//==================================================================================

typedef int64_t afx_time_t; // Port: time_t of the 64-bit CRT; 1998 was 32 bit

class CTimeSpan
  {
  public:
    CTimeSpan() : m_timeSpan(0) {}
    CTimeSpan(afx_time_t time) : m_timeSpan(time) {}
    CTimeSpan(LONG lDays, int nHours, int nMins, int nSecs)
      : m_timeSpan(nSecs + 60*(nMins + 60*(nHours + 24*(afx_time_t)lDays))) {}
    LONG GetDays() const { return (LONG)(m_timeSpan/(24*3600)); }
    LONG GetTotalHours() const { return (LONG)(m_timeSpan/3600); }
    int GetHours() const { return (int)(GetTotalHours() - GetDays()*24); }
    LONG GetTotalMinutes() const { return (LONG)(m_timeSpan/60); }
    int GetMinutes() const { return (int)(GetTotalMinutes() - GetTotalHours()*60); }
    LONG GetTotalSeconds() const { return (LONG)m_timeSpan; }
    int GetSeconds() const { return (int)(GetTotalSeconds() - GetTotalMinutes()*60); }
    // %D days, %H hours, %M minutes, %S seconds, %% percent
    CString Format(LPCTSTR pFormat) const; // 4.07 lib: 0x43cf7b
  private:
    afx_time_t m_timeSpan;
  };

class CTime
  {
  public:
    static CTime PASCAL GetCurrentTime();
    CTime() : m_time(0) {}
    CTime(afx_time_t time) : m_time(time) {}
    CTime(int nYear, int nMonth, int nDay, int nHour, int nMin, int nSec, int nDST = -1);
    CTime(const SYSTEMTIME &sysTime, int nDST = -1);
    afx_time_t GetTime() const { return m_time; }
    int GetYear() const;
    int GetMonth() const;
    int GetDay() const;
    int GetHour() const;
    int GetMinute() const;
    int GetSecond() const;
    int GetDayOfWeek() const;
    CTimeSpan operator-(CTime time) const { return CTimeSpan(m_time - time.m_time); }
    CString Format(LPCTSTR pFormat) const; // strftime
  private:
    afx_time_t m_time;
  };

//==================================================================================
// CFile, CArchive
//==================================================================================

class CFile : public CObject
  {
  public:
    enum OpenFlags
      {
      modeRead = 0x0000, modeWrite = 0x0001, modeReadWrite = 0x0002,
      shareCompat = 0x0000, shareExclusive = 0x0010, shareDenyWrite = 0x0020,
      shareDenyRead = 0x0030, shareDenyNone = 0x0040, modeNoInherit = 0x0080,
      modeCreate = 0x1000, modeNoTruncate = 0x2000, typeText = 0x4000, typeBinary = (int)0x8000
      };
    enum SeekPosition { begin = 0x0, current = 0x1, end = 0x2 };
    CFile();
    CFile(LPCTSTR lpszFileName, UINT nOpenFlags);
    virtual ~CFile();
    virtual BOOL Open(LPCTSTR lpszFileName, UINT nOpenFlags, CException *pError = NULL);
    virtual UINT Read(void *lpBuf, UINT nCount);
    virtual void Write(const void *lpBuf, UINT nCount);
    virtual LONG Seek(LONG lOff, UINT nFrom);
    virtual DWORD GetLength() const;
    virtual DWORD GetPosition() const;
    virtual void Flush();
    virtual void Close();
    virtual void Abort();
    CString GetFilePath() const { return m_strFileName; }
  public:
    UINT m_hFile;       // MFC: the handle; Port: unused, see m_pStream
  protected:
    BOOL m_bCloseOnDelete;
    CString m_strFileName;
    FILE *m_pStream;    // Port: the open file
  };

class CArchive
  {
  public:
    enum Mode { store = 0, load = 1, bNoFlushOnDelete = 2, bNoByteSwap = 4 };
    CArchive(CFile *pFile, UINT nMode, int nBufSize = 4096, void *lpBuf = NULL);
    ~CArchive();
    BOOL IsLoading() const { return (m_nMode & load) != 0; }
    BOOL IsStoring() const { return (m_nMode & load) == 0; }
    CFile *GetFile() const { return m_pFile; }
    UINT Read(void *lpBuf, UINT nMax);         // 4.07 lib: 0x445077
    void Write(const void *lpBuf, UINT nMax);  // 4.07 lib: 0x445185
    DWORD ReadCount();                         // 4.07 lib: 0x44537f
    void WriteCount(DWORD dwCount);            // 4.07 lib: 0x445351
    void Flush();
    void Close();
    void Abort();
    void WriteString(LPCTSTR lpsz);
    BOOL ReadString(CString &rString);
    // Insertion and extraction of the basic types (little endian)
    CArchive &operator<<(BYTE by)   { Write(&by, sizeof(by)); return *this; }
    CArchive &operator<<(WORD w)    { Write(&w, sizeof(w)); return *this; }
    CArchive &operator<<(LONG l)    { Write(&l, sizeof(l)); return *this; }
    CArchive &operator<<(DWORD dw)  { Write(&dw, sizeof(dw)); return *this; }
    CArchive &operator<<(float f)   { Write(&f, sizeof(f)); return *this; }
    CArchive &operator<<(double d)  { Write(&d, sizeof(d)); return *this; }
    CArchive &operator<<(short w)   { return operator<<((WORD)w); }
    CArchive &operator<<(char ch)   { return operator<<((BYTE)ch); }
    CArchive &operator>>(BYTE &by)  { Read(&by, sizeof(by)); return *this; }
    CArchive &operator>>(WORD &w)   { Read(&w, sizeof(w)); return *this; }
    CArchive &operator>>(LONG &l)   { Read(&l, sizeof(l)); return *this; }
    CArchive &operator>>(DWORD &dw) { Read(&dw, sizeof(dw)); return *this; }
    CArchive &operator>>(float &f)  { Read(&f, sizeof(f)); return *this; }
    CArchive &operator>>(double &d) { Read(&d, sizeof(d)); return *this; }
    CArchive &operator>>(short &w)  { return operator>>((WORD&)w); }
    CArchive &operator>>(char &ch)  { return operator>>((BYTE&)ch); }
  protected:
    UINT m_nMode;
    CFile *m_pFile;
  };

CArchive &AFXAPI operator<<(CArchive &ar, const CString &string);
CArchive &AFXAPI operator>>(CArchive &ar, CString &string);

//==================================================================================
// CFileFind
//==================================================================================

// Port: built on FindFirstFile/FindNextFile (afxwin32.h), which take 1998
// paths with '\\' and wildcards
class CFileFind : public CObject
  {
  public:
    CFileFind();                 // 4.07 lib: 0x42b18d
    virtual ~CFileFind();        // 4.07 lib: 0x42b1f1 (Close, ~m_strRoot); scalar deleting 0x42b233
  // Attributes
  public:
    DWORD GetLength() const;
    virtual CString GetFileName() const;  // 4.07 lib: 0x42b698
    virtual CString GetFilePath() const;  // 4.07 lib: 0x42b571
    virtual CString GetFileTitle() const;
    virtual CString GetFileURL() const;
    virtual CString GetRoot() const;
    virtual BOOL GetLastWriteTime(FILETIME *pTimeStamp) const;
    virtual BOOL GetLastWriteTime(CTime &refTime) const;
    virtual BOOL IsDots() const;
    virtual BOOL MatchesMask(DWORD dwMask) const;
    BOOL IsReadOnly() const { return MatchesMask(FILE_ATTRIBUTE_READONLY); }
    BOOL IsDirectory() const { return MatchesMask(FILE_ATTRIBUTE_DIRECTORY); }
    BOOL IsHidden() const { return MatchesMask(FILE_ATTRIBUTE_HIDDEN); }
    BOOL IsArchived() const { return MatchesMask(FILE_ATTRIBUTE_ARCHIVE); }
    BOOL IsNormal() const { return MatchesMask(FILE_ATTRIBUTE_NORMAL); }
  // Operations
  public:
    void Close();
    virtual BOOL FindFile(LPCTSTR pstrName = NULL, DWORD dwUnused = 0); // 4.07 lib: 0x42b27d
    virtual BOOL FindNextFile();                                         // 4.07 lib: 0x42b4a2
  protected:
    virtual void CloseContext();
  protected:
    void *m_pFoundInfo;    // +0x04 WIN32_FIND_DATA*
    void *m_pNextInfo;     // +0x08 WIN32_FIND_DATA*
    HANDLE m_hContext;     // +0x0c
    BOOL m_bGotLast;       // +0x10
    CString m_strRoot;     // +0x14
    TCHAR m_chDirSeparator; // +0x18 '\\'
  };

//==================================================================================
// Global helpers
//==================================================================================

// Memory: plain operator new/delete (MFC's debug versions are not needed)
#define DEBUG_NEW new
