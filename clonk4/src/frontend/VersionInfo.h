/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* Reads the version resource of a file (GetFileVersionInfo). The About box
   shows the FileVersion of Clonk4.exe and Clonk.c4x when it is double-
   clicked. Port: read from the PE files with the portable resource reader. */

#pragma once

#include "stdafx.h"

// 4.07: sizeof 8, stack objects only
class CVersionInfo
  {
  public:
    CVersionInfo(LPCSTR szFilename); // 4.07: 0x40cb01 (Load)
    // 4.07: 0x40cb25 (named CVersionInfo::Free in the TSV: delete m_pData, zero
    // both members; it runs at the end of scope, so it is the destructor)
    ~CVersionInfo();
  public:
    void *m_pData;           // +0x0 the version resource (new[])
    DWORD m_dwLangCodepage;  // +0x4 from "\VarFileInfo\Translation"
  public:
    BOOL Load(LPCSTR szFilename); // 4.07: 0x40cb39
    // VerQueryValue "\StringFileInfo\%08lx\<szName>"; dwLangCodepage 0 = m_dwLangCodepage;
    // "" if there is no data
    CString GetValue(LPCTSTR szName, DWORD dwLangCodepage=0); // 4.07: 0x40cbae
    CString GetFileVersion(); // 4.07: 0x40139c (GetValue("FileVersion"))
  };
