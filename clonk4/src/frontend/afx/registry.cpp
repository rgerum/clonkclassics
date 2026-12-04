/* Port: mini MFC for the Clonk 4 frontend: the registry and CWinApp's profile */

/* The ADVAPI32 registry functions and CWinApp's profile functions
   (appui3.cpp in MFC 4.2) on the engine's StdRegistry, so that the
   frontend and the engine share one configuration file (Clonk4.ini in
   CLONK4_CONFIG_DIR or SDL's preference path) under the 1998 key names:
   the frontend's profile is HKCU\Software\RedWolf Design\Clonk 4\<section>,
   which is where the engine reads its values too.

   An HKEY is the full path of a key below HKEY_CURRENT_USER (an
   AfxRegKey). HKEY_LOCAL_MACHINE and HKEY_USERS are taken as
   HKEY_CURRENT_USER. HKEY_CLASSES_ROOT (the file classes of
   RegisterFileClasses) is accepted and ignored: keys open, values are
   written nowhere and are never found. The CWinApp functions follow MFC
   4.2 call for call (GetSectionKey creates the section key, GetProfileInt
   reads a REG_DWORD, GetProfileString a REG_SZ). */

#include "stdafx.h"
#include "afxwnd_impl.h"

#include <StdRegistry.h>

#include <set>
#include <string>

//==================================================================================
// Keys
//==================================================================================

namespace
  {
  struct AfxRegKey
    {
    std::string strPath;  // below HKEY_CURRENT_USER, '\\'-separated
    BOOL fClassesRoot;    // below HKEY_CLASSES_ROOT: ignored
    };
  std::set<AfxRegKey*> &RegKeys()
    {
    static std::set<AfxRegKey*> Keys;
    return Keys;
    }

  // The key a handle stands for; FALSE for an invalid handle
  BOOL GetKeyPath(HKEY hKey, std::string &strPath, BOOL &fClassesRoot)
    {
    fClassesRoot = FALSE;
    strPath.clear();
    if (hKey == HKEY_CURRENT_USER || hKey == HKEY_LOCAL_MACHINE || hKey == HKEY_USERS)
      return TRUE;
    if (hKey == HKEY_CLASSES_ROOT)
      { fClassesRoot = TRUE; return TRUE; }
    AfxRegKey *pKey = (AfxRegKey*)hKey;
    if (!RegKeys().count(pKey)) return FALSE;
    strPath = pKey->strPath;
    fClassesRoot = pKey->fClassesRoot;
    return TRUE;
    }

  // The path of a subkey (backslashes at the ends removed)
  std::string SubKeyPath(const std::string &strParent, LPCSTR lpSubKey)
    {
    std::string strSub = lpSubKey ? lpSubKey : "";
    while (!strSub.empty() && strSub[0] == '\\') strSub.erase(0, 1);
    while (!strSub.empty() && strSub.back() == '\\') strSub.pop_back();
    if (strParent.empty()) return strSub;
    if (strSub.empty()) return strParent;
    return strParent + "\\" + strSub;
    }

  HKEY NewKey(const std::string &strPath, BOOL fClassesRoot)
    {
    AfxRegKey *pKey = new AfxRegKey;
    pKey->strPath = strPath;
    pKey->fClassesRoot = fClassesRoot;
    RegKeys().insert(pKey);
    return (HKEY)pKey;
    }

  // The top-level keys of HKEY_CURRENT_USER that always exist in Windows
  BOOL IsStandardKey(const std::string &strPath)
    {
    static const char *szKeys[] = { "Software", "Control Panel", "Control Panel\\Desktop", NULL };
    for (const char **p = szKeys; *p; p++)
      if (!strcasecmp(strPath.c_str(), *p)) return TRUE;
    return FALSE;
    }
  }

LONG RegOpenKeyEx(HKEY hKey, LPCSTR lpSubKey, DWORD, REGSAM, PHKEY phkResult)
  {
  std::string strParent; BOOL fClassesRoot;
  if (phkResult) *phkResult = NULL;
  if (!GetKeyPath(hKey, strParent, fClassesRoot)) return 6; // ERROR_INVALID_HANDLE
  std::string strPath = SubKeyPath(strParent, lpSubKey);
  if (!fClassesRoot && !strPath.empty() && !IsStandardKey(strPath) && !StdRegKeyExists(strPath.c_str()))
    return ERROR_FILE_NOT_FOUND;
  if (phkResult) *phkResult = NewKey(strPath, fClassesRoot);
  return ERROR_SUCCESS;
  }

LONG RegCreateKeyEx(HKEY hKey, LPCSTR lpSubKey, DWORD, LPSTR, DWORD, REGSAM, LPSECURITY_ATTRIBUTES,
                    PHKEY phkResult, LPDWORD lpdwDisposition)
  {
  std::string strParent; BOOL fClassesRoot;
  if (phkResult) *phkResult = NULL;
  if (!GetKeyPath(hKey, strParent, fClassesRoot)) return 6;
  std::string strPath = SubKeyPath(strParent, lpSubKey);
  DWORD dwDisposition = REG_OPENED_EXISTING_KEY;
  if (!fClassesRoot && !strPath.empty() && !IsStandardKey(strPath))
    {
    if (!StdRegKeyExists(strPath.c_str()))
      {
      if (!StdRegCreateKey(strPath.c_str())) return ERROR_ACCESS_DENIED;
      dwDisposition = REG_CREATED_NEW_KEY;
      }
    }
  if (lpdwDisposition) *lpdwDisposition = dwDisposition;
  if (phkResult) *phkResult = NewKey(strPath, fClassesRoot);
  return ERROR_SUCCESS;
  }

LONG RegCloseKey(HKEY hKey)
  {
  AfxRegKey *pKey = (AfxRegKey*)hKey;
  if (hKey == HKEY_CURRENT_USER || hKey == HKEY_LOCAL_MACHINE || hKey == HKEY_USERS || hKey == HKEY_CLASSES_ROOT)
    return ERROR_SUCCESS;
  if (!RegKeys().count(pKey)) return 6;
  RegKeys().erase(pKey);
  delete pKey;
  return ERROR_SUCCESS;
  }

LONG RegQueryValueEx(HKEY hKey, LPCSTR lpValueName, LPDWORD, LPDWORD lpType, LPBYTE lpData, LPDWORD lpcbData)
  {
  std::string strPath; BOOL fClassesRoot;
  if (!GetKeyPath(hKey, strPath, fClassesRoot)) return 6;
  if (fClassesRoot) return ERROR_FILE_NOT_FOUND;
  if (lpData && !lpcbData) return 87; // ERROR_INVALID_PARAMETER
  BOOL fMoreData = FALSE;
  if (!StdRegQueryValue(strPath.c_str(), lpValueName, lpType, lpData, lpcbData, &fMoreData))
    return fMoreData ? 234 : ERROR_FILE_NOT_FOUND; // ERROR_MORE_DATA
  return ERROR_SUCCESS;
  }

LONG RegSetValueEx(HKEY hKey, LPCSTR lpValueName, DWORD, DWORD dwType, const BYTE *lpData, DWORD cbData)
  {
  std::string strPath; BOOL fClassesRoot;
  if (!GetKeyPath(hKey, strPath, fClassesRoot)) return 6;
  // Port: the file classes are a Windows Explorer feature
  if (fClassesRoot) return ERROR_SUCCESS;
  if (!StdRegSetValue(strPath.c_str(), lpValueName, dwType, lpData, cbData))
    return ERROR_ACCESS_DENIED;
  return ERROR_SUCCESS;
  }

LONG RegDeleteValue(HKEY hKey, LPCSTR lpValueName)
  {
  std::string strPath; BOOL fClassesRoot;
  if (!GetKeyPath(hKey, strPath, fClassesRoot)) return 6;
  if (fClassesRoot) return ERROR_SUCCESS;
  return StdRegDeleteValue(strPath.c_str(), lpValueName) ? ERROR_SUCCESS : ERROR_FILE_NOT_FOUND;
  }

LONG RegDeleteKey(HKEY hKey, LPCSTR lpSubKey)
  {
  std::string strParent; BOOL fClassesRoot;
  if (!GetKeyPath(hKey, strParent, fClassesRoot)) return 6;
  if (fClassesRoot) return ERROR_SUCCESS;
  std::string strPath = SubKeyPath(strParent, lpSubKey);
  if (strPath.empty()) return ERROR_ACCESS_DENIED;
  return StdRegDeleteKey(strPath.c_str()) ? ERROR_SUCCESS : ERROR_FILE_NOT_FOUND;
  }

LONG RegEnumKey(HKEY hKey, DWORD dwIndex, LPSTR lpName, DWORD cchName)
  {
  std::string strPath; BOOL fClassesRoot;
  if (!GetKeyPath(hKey, strPath, fClassesRoot)) return 6;
  if (fClassesRoot) return 259; // ERROR_NO_MORE_ITEMS
  if (!StdRegEnumKey(strPath.c_str(), dwIndex, lpName, cchName)) return 259;
  return ERROR_SUCCESS;
  }

//==================================================================================
// CWinApp profile (appui3.cpp)
//==================================================================================

void CWinApp::SetRegistryKey(LPCTSTR lpszRegistryKey)
  {
  free((void*)m_pszRegistryKey);
  m_pszRegistryKey = _strdup(lpszRegistryKey);
  free((void*)m_pszProfileName);
  m_pszProfileName = _strdup(m_pszAppName);
  }

void CWinApp::SetRegistryKey(UINT nIDRegistryKey)
  {
  CString strRegKey;
  strRegKey.LoadString(nIDRegistryKey);
  SetRegistryKey(strRegKey);
  }

// returns key for HKEY_CURRENT_USER\"Software"\RegistryKey\ProfileName
// creating it if it doesn't exist; responsibility of the caller to call
// RegCloseKey() on the returned HKEY
HKEY CWinApp::GetAppRegistryKey()
  {
  HKEY hAppKey = NULL;
  HKEY hSoftKey = NULL;
  HKEY hCompanyKey = NULL;
  if (RegOpenKeyEx(HKEY_CURRENT_USER, "Software", 0, KEY_WRITE|KEY_READ, &hSoftKey) == ERROR_SUCCESS)
    {
    DWORD dw;
    if (RegCreateKeyEx(hSoftKey, m_pszRegistryKey, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE,
                       KEY_WRITE|KEY_READ, NULL, &hCompanyKey, &dw) == ERROR_SUCCESS)
      {
      RegCreateKeyEx(hCompanyKey, m_pszProfileName, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE,
                     KEY_WRITE|KEY_READ, NULL, &hAppKey, &dw);
      }
    }
  if (hSoftKey != NULL)
    RegCloseKey(hSoftKey);
  if (hCompanyKey != NULL)
    RegCloseKey(hCompanyKey);
  return hAppKey;
  }

// returns key for:
//      HKEY_CURRENT_USER\"Software"\RegistryKey\AppName\lpszSection
// creating it if it doesn't exist.
// responsibility of the caller to call RegCloseKey() on the returned HKEY
HKEY CWinApp::GetSectionKey(LPCTSTR lpszSection)
  {
  HKEY hSectionKey = NULL;
  HKEY hAppKey = GetAppRegistryKey();
  if (hAppKey == NULL)
    return NULL;
  DWORD dw;
  RegCreateKeyEx(hAppKey, lpszSection, 0, (LPSTR)"", REG_OPTION_NON_VOLATILE,
                 KEY_WRITE|KEY_READ, NULL, &hSectionKey, &dw);
  RegCloseKey(hAppKey);
  return hSectionKey;
  }

// Port: without a registry key MFC uses the private profile file
// m_pszProfileName (an .ini, GetPrivateProfileInt ...). The app always
// calls SetRegistryKey; the port takes the section below
// HKCU\Software\<m_pszProfileName> then, so that nothing is lost.
static HKEY AfxGetIniSectionKey(CWinApp *pApp, LPCTSTR lpszSection)
  {
  HKEY hKey = NULL;
  std::string strPath = "Software\\";
  strPath += pApp->m_pszProfileName ? pApp->m_pszProfileName : (pApp->m_pszAppName ? pApp->m_pszAppName : "MFC");
  strPath += "\\";
  strPath += lpszSection ? lpszSection : "";
  DWORD dw;
  RegCreateKeyEx(HKEY_CURRENT_USER, strPath.c_str(), 0, (LPSTR)"", REG_OPTION_NON_VOLATILE, KEY_WRITE|KEY_READ, NULL, &hKey, &dw);
  return hKey;
  }

UINT CWinApp::GetProfileInt(LPCTSTR lpszSection, LPCTSTR lpszEntry, int nDefault)
  {
  HKEY hSecKey = (m_pszRegistryKey != NULL) ? GetSectionKey(lpszSection) : AfxGetIniSectionKey(this, lpszSection);
  if (hSecKey == NULL)
    return nDefault;
  DWORD dwValue;
  DWORD dwType;
  DWORD dwCount = sizeof(DWORD);
  LONG lResult = RegQueryValueEx(hSecKey, (LPTSTR)lpszEntry, NULL, &dwType, (LPBYTE)&dwValue, &dwCount);
  RegCloseKey(hSecKey);
  if (lResult == ERROR_SUCCESS)
    {
    // MFC 4.2 asserts REG_DWORD; a shorter string gives its bytes
    if (dwCount < sizeof(DWORD)) memset((BYTE*)&dwValue + dwCount, 0, sizeof(DWORD) - dwCount);
    return (UINT)dwValue;
    }
  return nDefault;
  }

CString CWinApp::GetProfileString(LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszDefault)
  {
  HKEY hSecKey = (m_pszRegistryKey != NULL) ? GetSectionKey(lpszSection) : AfxGetIniSectionKey(this, lpszSection);
  if (hSecKey == NULL)
    return lpszDefault;
  CString strValue;
  DWORD dwType, dwCount;
  LONG lResult = RegQueryValueEx(hSecKey, (LPTSTR)lpszEntry, NULL, &dwType, NULL, &dwCount);
  if (lResult == ERROR_SUCCESS)
    {
    lResult = RegQueryValueEx(hSecKey, (LPTSTR)lpszEntry, NULL, &dwType,
                              (LPBYTE)strValue.GetBuffer(dwCount/sizeof(TCHAR)), &dwCount);
    // Port: a REG_DWORD (MFC asserts REG_SZ) has no terminating zero
    strValue.ReleaseBuffer((lResult == ERROR_SUCCESS && dwType != REG_SZ) ? (int)dwCount : -1);
    }
  RegCloseKey(hSecKey);
  if (lResult == ERROR_SUCCESS)
    return strValue;
  return lpszDefault;
  }

BOOL CWinApp::GetProfileBinary(LPCTSTR lpszSection, LPCTSTR lpszEntry, BYTE **ppData, UINT *pBytes)
  {
  *ppData = NULL;
  *pBytes = 0;
  HKEY hSecKey = (m_pszRegistryKey != NULL) ? GetSectionKey(lpszSection) : AfxGetIniSectionKey(this, lpszSection);
  if (hSecKey == NULL)
    return FALSE;
  DWORD dwType, dwCount;
  LONG lResult = RegQueryValueEx(hSecKey, (LPTSTR)lpszEntry, NULL, &dwType, NULL, &dwCount);
  *pBytes = dwCount;
  if (lResult == ERROR_SUCCESS)
    {
    *ppData = new BYTE[*pBytes ? *pBytes : 1];
    lResult = RegQueryValueEx(hSecKey, (LPTSTR)lpszEntry, NULL, &dwType, *ppData, &dwCount);
    }
  RegCloseKey(hSecKey);
  if (lResult == ERROR_SUCCESS)
    return TRUE;
  delete[] *ppData;
  *ppData = NULL;
  return FALSE;
  }

BOOL CWinApp::WriteProfileInt(LPCTSTR lpszSection, LPCTSTR lpszEntry, int nValue)
  {
  HKEY hSecKey = (m_pszRegistryKey != NULL) ? GetSectionKey(lpszSection) : AfxGetIniSectionKey(this, lpszSection);
  if (hSecKey == NULL)
    return FALSE;
  LONG lResult = RegSetValueEx(hSecKey, lpszEntry, 0, REG_DWORD, (LPBYTE)&nValue, sizeof(nValue));
  RegCloseKey(hSecKey);
  return lResult == ERROR_SUCCESS;
  }

BOOL CWinApp::WriteProfileString(LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszValue)
  {
  LONG lResult;
  if (lpszEntry == NULL) // delete whole section
    {
    HKEY hAppKey = GetAppRegistryKey();
    if (hAppKey == NULL)
      return FALSE;
    lResult = ::RegDeleteKey(hAppKey, lpszSection);
    RegCloseKey(hAppKey);
    }
  else if (lpszValue == NULL)
    {
    HKEY hSecKey = (m_pszRegistryKey != NULL) ? GetSectionKey(lpszSection) : AfxGetIniSectionKey(this, lpszSection);
    if (hSecKey == NULL)
      return FALSE;
    lResult = ::RegDeleteValue(hSecKey, (LPTSTR)lpszEntry);
    RegCloseKey(hSecKey);
    }
  else
    {
    HKEY hSecKey = (m_pszRegistryKey != NULL) ? GetSectionKey(lpszSection) : AfxGetIniSectionKey(this, lpszSection);
    if (hSecKey == NULL)
      return FALSE;
    lResult = RegSetValueEx(hSecKey, lpszEntry, 0, REG_SZ, (LPBYTE)lpszValue, (lstrlen(lpszValue)+1)*sizeof(TCHAR));
    RegCloseKey(hSecKey);
    }
  return lResult == ERROR_SUCCESS;
  }

BOOL CWinApp::WriteProfileBinary(LPCTSTR lpszSection, LPCTSTR lpszEntry, LPBYTE pData, UINT nBytes)
  {
  HKEY hSecKey = (m_pszRegistryKey != NULL) ? GetSectionKey(lpszSection) : AfxGetIniSectionKey(this, lpszSection);
  if (hSecKey == NULL)
    return FALSE;
  LONG lResult = RegSetValueEx(hSecKey, lpszEntry, 0, REG_BINARY, pData, nBytes);
  RegCloseKey(hSecKey);
  return lResult == ERROR_SUCCESS;
  }
