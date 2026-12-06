#include <strings.h>
/* Port: mini MFC for the Clonk 4 frontend: the KERNEL32 part of Win32 */

/* Modules, resources, files and directories, time, strings, memory and the
   MSVC C runtime names the frontend uses (afxwin32.h "Functions: KERNEL",
   "MSVC C runtime names"), on the engine's PE reader (StdResStr) and
   POSIX/SDL.

   - Modules: LoadLibrary loads a resource module with LoadResourceModule
     (C4Lng*.dll, Clonk4.exe, Clonk.c4x; first the data directory, then the
     name as given). Loading the same file again returns the same handle
     (reference counted, as Win32 does). Other DLLs the app names
     (comctl32.dll, RichEd32.dll ...) give a dummy handle. GetProcAddress
     knows comctl32's DllGetVersion (4.71) and the two exports of the
     language DLLs, which the port runs by decoding their machine code:
     GetLangName (copies a string constant) and GetVersion (stores three
     constants).
   - Paths keep their 1998 form with '\\' (docs/frontend/AFX.md). Every
     function that reaches the file system converts with StdOSPath and, as
     Windows file names are case-insensitive, finds an existing file or
     directory whose name differs only in case (AfxOSPath).
   - Handles: files from CreateFile and find handles are AfxKernelObjects;
     CloseHandle passes anything else to AfxCloseProcessHandle (package C). */

#include "stdafx.h"
#include "afxwnd_impl.h"

#include <StdFile.h>
#include <StdResStr.h>
#include <PlatformSDL.h>
#include <PlatformSystem.h>

#include <SDL.h>

#include <cctype>
#include <cerrno>
#include <map>
#include <set>
#include <string>
#include <vector>
#include <sys/stat.h>
#include <sys/time.h>
#include <utime.h>
#include <unistd.h>
#include <dirent.h>
#include <fcntl.h>

//==================================================================================
// Errors
//==================================================================================

static DWORD g_dwLastError = 0;

DWORD GetLastError()
  {
  return g_dwLastError;
  }

void SetLastError(DWORD dwErrCode)
  {
  g_dwLastError = dwErrCode;
  }

// errno to the Win32 error codes the app could look at
static void AfxSetLastErrorFromErrno()
  {
  switch (errno)
    {
    case ENOENT: SetLastError(ERROR_FILE_NOT_FOUND); break;
    case ENOTDIR: SetLastError(ERROR_PATH_NOT_FOUND); break;
    case EACCES: case EPERM: case EROFS: SetLastError(ERROR_ACCESS_DENIED); break;
    case EEXIST: SetLastError(ERROR_ALREADY_EXISTS); break;
    default: SetLastError(ERROR_ACCESS_DENIED); break;
    }
  }

//==================================================================================
// Paths
//==================================================================================

// '/' to '\\' in place (results of the system in 1998 form)
static void AfxToWinPath(char *szPath)
  {
  for (; *szPath; szPath++)
    if (*szPath == '/') *szPath = '\\';
  }

// Copies a result string Win32-style: returns the length without the zero if
// it fits, else the size needed including the zero
static DWORD AfxCopyResult(const std::string &str, LPSTR lpBuffer, DWORD nBufferLength)
  {
  if (!lpBuffer || str.size()+1 > nBufferLength)
    return (DWORD)str.size()+1;
  memcpy(lpBuffer, str.c_str(), str.size()+1);
  return (DWORD)str.size();
  }

// Port: a 1998 path for the OS: '\\' to '/', and every component that does
// not exist is looked up without case in its directory (Windows file names
// are case-insensitive; "C4LngUS.dll" may be "c4lngus.dll" on disk)
std::string AfxOSPath(LPCSTR lpPath)
  {
  char szOSPath[StdOSMaxPath];
  StdOSPath(lpPath ? lpPath : "", szOSPath);
  std::string strPath = szOSPath;
  struct stat st;
  if (strPath.empty() || stat(strPath.c_str(), &st) == 0)
    return strPath;
  // Resolve component by component
  std::string strResult;
  size_t pos = 0;
  if (strPath[0] == '/') { strResult = "/"; pos = 1; }
  while (pos <= strPath.size())
    {
    size_t end = strPath.find('/', pos);
    if (end == std::string::npos) end = strPath.size();
    std::string strPart = strPath.substr(pos, end - pos);
    pos = end + 1;
    if (strPart.empty()) continue;
    std::string strTry = strResult + strPart;
    if (strPart != "." && strPart != ".." && stat(strTry.c_str(), &st) != 0)
      {
      // Look for the name without case
      DIR *pDir = opendir(strResult.empty() ? "." : strResult.c_str());
      if (pDir)
        {
        struct dirent *pEnt;
        while ((pEnt = readdir(pDir)))
          if (strcasecmp(pEnt->d_name, strPart.c_str()) == 0)
            { strTry = strResult + pEnt->d_name; break; }
        closedir(pDir);
        }
      }
    strResult = strTry;
    if (pos <= strPath.size()) strResult += '/';
    }
  if (strResult.size() > 1 && strResult.back() == '/' && strPath.back() != '/')
    strResult.pop_back();
  return strResult;
  }

// The data directory (the frontend's executable directory or CLONK4_DATA)
// in 1998 form, with a trailing '\\'
static std::string AfxDataDir()
  {
  std::string strDir = PlatformDataPath();
  char *szDir = &strDir[0];
  AfxToWinPath(szDir);
  if (strDir.empty() || strDir.back() != '\\') strDir += '\\';
  return strDir;
  }

//==================================================================================
// Kernel objects (CloseHandle)
//==================================================================================

namespace
  {
  enum { AfxObjFile = 1, AfxObjFind = 2 };
  struct AfxKernelObject
    {
    int iType;
    FILE *fh;            // files
    intptr_t hFind;      // find handles (_findfirst)
    std::string strDir;  // find handles: the directory of the pattern (OS form)
    };
  std::set<AfxKernelObject*> &KernelObjects()
    {
    static std::set<AfxKernelObject*> Objects;
    return Objects;
    }
  AfxKernelObject *GetKernelObject(HANDLE h, int iType)
    {
    AfxKernelObject *pObj = (AfxKernelObject*)h;
    if (!KernelObjects().count(pObj) || pObj->iType != iType) return NULL;
    return pObj;
    }
  }

BOOL CloseHandle(HANDLE hObject)
  {
  AfxKernelObject *pObj = (AfxKernelObject*)hObject;
  if (hObject && KernelObjects().count(pObj))
    {
    if (pObj->iType == AfxObjFile && pObj->fh) fclose(pObj->fh);
    if (pObj->iType == AfxObjFind && pObj->hFind != -1) _findclose(pObj->hFind);
    KernelObjects().erase(pObj);
    delete pObj;
    return TRUE;
    }
  // Processes and mutexes: package C
  if (hObject && AfxCloseProcessHandle(hObject))
    return TRUE;
  SetLastError(6); // ERROR_INVALID_HANDLE
  return FALSE;
  }

//==================================================================================
// Modules
//==================================================================================

namespace
  {
  // A loaded resource module
  struct AfxModule
    {
    std::string strPath;  // 1998 form
    int iRefs;
    };
  std::map<HMODULE, AfxModule> &Modules()
    {
    static std::map<HMODULE, AfxModule> Map;
    return Map;
    }

  // The DLLs that are not resource modules: a handle each
  struct AfxSystemDll { const char *szName; char cDummy; };
  AfxSystemDll SystemDlls[] =
    {
    { "comctl32.dll", 0 }, { "riched32.dll", 0 }, { "riched20.dll", 0 }, { "user32.dll", 0 },
    { "kernel32.dll", 0 }, { "gdi32.dll", 0 }, { "winmm.dll", 0 }, { "shell32.dll", 0 },
    { "advapi32.dll", 0 }, { "comdlg32.dll", 0 }, { "version.dll", 0 }, { NULL, 0 }
    };
  AfxSystemDll *FindSystemDll(LPCSTR lpName)
    {
    const char *szName = GetFilename(lpName);
    for (AfxSystemDll *pDll = SystemDlls; pDll->szName; pDll++)
      {
      // with or without the ".dll"
      if (SEqualNoCase(szName, pDll->szName)) return pDll;
      if (!strchr(szName, '.') && SLen(szName) == SCharPos('.', pDll->szName) && !strncasecmp(szName, pDll->szName, SLen(szName)))
        return pDll;
      }
    return NULL;
    }
  BOOL IsSystemDll(HMODULE h)
    {
    for (AfxSystemDll *pDll = SystemDlls; pDll->szName; pDll++)
      if ((HMODULE)&pDll->cDummy == h) return TRUE;
    return FALSE;
    }
  }

HMODULE LoadLibrary(LPCSTR lpLibFileName)
  {
  if (!lpLibFileName || !*lpLibFileName) { SetLastError(ERROR_FILE_NOT_FOUND); return NULL; }
  if (AfxSystemDll *pDll = FindSystemDll(lpLibFileName))
    return (HMODULE)&pDll->cDummy;
  // Search order: the application directory, then the name as given
  // (relative to the current directory or absolute)
  std::vector<std::string> Candidates;
  BOOL fHasPath = (strchr(lpLibFileName, '\\') || strchr(lpLibFileName, '/'));
  if (!fHasPath) Candidates.push_back(AfxDataDir() + lpLibFileName);
  Candidates.push_back(lpLibFileName);
  for (const std::string &strCand : Candidates)
    {
    std::string strOS = AfxOSPath(strCand.c_str());
    struct stat st;
    if (stat(strOS.c_str(), &st) != 0 || S_ISDIR(st.st_mode)) continue;
    // Already loaded?
    for (auto &mod : Modules())
      if (SEqualNoCase(AfxOSPath(mod.second.strPath.c_str()).c_str(), strOS.c_str()))
        { mod.second.iRefs++; return mod.first; }
    HMODULE hModule = LoadResourceModule(strOS.c_str());
    if (!hModule) continue;
    AfxModule mod;
    mod.strPath = strCand;
    // A relative name: Win32 keeps the full path
    if (!strCand.empty() && strCand[0] != '\\' && strCand[0] != '/' && !(strCand.size() > 1 && strCand[1] == ':'))
      {
      char szCwd[MAX_PATH];
      if (GetCurrentDirectory(MAX_PATH, szCwd)) { mod.strPath = szCwd; mod.strPath += '\\'; mod.strPath += strCand; }
      }
    mod.iRefs = 1;
    Modules()[hModule] = mod;
    return hModule;
    }
  SetLastError(126); // ERROR_MOD_NOT_FOUND
  return NULL;
  }

BOOL FreeLibrary(HMODULE hLibModule)
  {
  if (IsSystemDll(hLibModule)) return TRUE;
  auto it = Modules().find(hLibModule);
  if (it == Modules().end()) return FALSE;
  if (--it->second.iRefs <= 0)
    {
    FreeResourceModule(hLibModule);
    Modules().erase(it);
    }
  return TRUE;
  }

HMODULE GetModuleHandle(LPCSTR lpModuleName)
  {
  if (!lpModuleName)
    return AfxGetModuleState()->m_hCurrentInstanceHandle;
  if (AfxSystemDll *pDll = FindSystemDll(lpModuleName))
    return (HMODULE)&pDll->cDummy;
  const char *szName = GetFilename(lpModuleName);
  for (auto &mod : Modules())
    if (SEqualNoCase(GetFilename(mod.second.strPath.c_str()), szName))
      return mod.first;
  // The instance (Clonk4.exe) under its name
  if (SEqualNoCase(szName, "Clonk4.exe") || SEqualNoCase(szName, "Clonk4"))
    return AfxGetModuleState()->m_hCurrentInstanceHandle;
  return NULL;
  }

DWORD GetModuleFileName(HMODULE hModule, LPSTR lpFilename, DWORD nSize)
  {
  std::string strPath;
  auto it = Modules().find(hModule);
  if (hModule && it != Modules().end())
    strPath = it->second.strPath;
  else
    // Port: the frontend executable's directory with "Clonk4.exe"
    strPath = AfxDataDir() + "Clonk4.exe";
  if (!lpFilename || !nSize) return 0;
  // Win32: truncates and returns nSize
  SCopyL(strPath.c_str(), lpFilename, nSize-1);
  return (DWORD)SLen(lpFilename);
  }

// The exports of the language DLLs and comctl32, run by the port

static HMODULE g_hProcModule = NULL; // the module of the last GetProcAddress

// comctl32 4.71 (Internet Explorer 4), as GetComCtlVersion expects
static HRESULT CALLBACK AfxDllGetVersion(DLLVERSIONINFO *pdvi)
  {
  if (!pdvi || pdvi->cbSize < sizeof(DLLVERSIONINFO)) return E_FAIL;
  pdvi->dwMajorVersion = 4;
  pdvi->dwMinorVersion = 71;
  pdvi->dwBuildNumber = 1712;
  pdvi->dwPlatformID = 2; // DLLVER_PLATFORM_NT
  return S_OK;
  }

// C4Lng*.dll GetLangName(char *szName) (stdcall): "push <string>; push
// [esp+8]; call strcpy": copies the string constant
static void AfxLangDllGetLangName(char *szName)
  {
  BYTE code[16];
  DWORD dwVA = StdFindExport(g_hProcModule, "GetLangName");
  if (!szName) return;
  szName[0] = 0;
  if (!dwVA || StdReadModuleMemory(g_hProcModule, dwVA, code, 5) != 5 || code[0] != 0x68) return;
  DWORD dwString; memcpy(&dwString, code+1, 4);
  char szBuf[100]; ZeroMem(szBuf, sizeof(szBuf));
  StdReadModuleMemory(g_hProcModule, dwString, szBuf, sizeof(szBuf)-1);
  SCopy(szBuf, szName);
  }

// C4Lng*.dll GetVersion(int *pV1, int *pV2, int *pV3) (stdcall): for each
// argument "mov eax,[esp+n]" and "mov dword [eax],imm32" or "and dword
// [eax],0" (or "or dword [eax],-1"): stores the three constants
static void AfxLangDllGetVersion(int *piVer1, int *piVer2, int *piVer3)
  {
  int *apVer[3] = { piVer1, piVer2, piVer3 };
  BYTE code[64];
  DWORD dwVA = StdFindExport(g_hProcModule, "GetVersion");
  for (int i = 0; i < 3; i++) if (apVer[i]) *apVer[i] = 0;
  if (!dwVA) return;
  DWORD dwLen = StdReadModuleMemory(g_hProcModule, dwVA, code, sizeof(code));
  DWORD pos = 0;
  int iArg = -1;
  while (pos + 3 <= dwLen && code[pos] != 0xc2 && code[pos] != 0xc3)
    {
    if (code[pos] == 0x8b && code[pos+1] == 0x44 && code[pos+2] == 0x24 && pos + 4 <= dwLen)
      { iArg = (code[pos+3] - 4) / 4; pos += 4; }                     // mov eax,[esp+n]
    else if (code[pos] == 0xc7 && code[pos+1] == 0x00 && pos + 6 <= dwLen)
      {                                                               // mov dword [eax],imm32
      int iValue; memcpy(&iValue, code+pos+2, 4);
      if (iArg >= 0 && iArg < 3 && apVer[iArg]) *apVer[iArg] = iValue;
      pos += 6;
      }
    else if (code[pos] == 0x83 && (code[pos+1] == 0x20 || code[pos+1] == 0x08))
      {                                                               // and/or dword [eax],imm8
      int iValue = (code[pos+1] == 0x20) ? 0 : (signed char)code[pos+2];
      if (iArg >= 0 && iArg < 3 && apVer[iArg]) *apVer[iArg] = iValue;
      pos += 3;
      }
    else
      break;
    }
  }

FARPROC GetProcAddress(HMODULE hModule, LPCSTR lpProcName)
  {
  if (!hModule || !lpProcName || IS_INTRESOURCE(lpProcName)) return NULL;
  if (hModule == (HMODULE)&FindSystemDll("comctl32.dll")->cDummy && SEqual(lpProcName, "DllGetVersion"))
    return (FARPROC)&AfxDllGetVersion;
  if (Modules().count(hModule) && StdFindExport(hModule, lpProcName))
    {
    g_hProcModule = hModule;
    if (SEqual(lpProcName, "GetLangName")) return (FARPROC)&AfxLangDllGetLangName;
    if (SEqual(lpProcName, "GetVersion")) return (FARPROC)&AfxLangDllGetVersion;
    }
  SetLastError(127); // ERROR_PROC_NOT_FOUND
  return NULL;
  }

//==================================================================================
// Resources
//==================================================================================

namespace
  {
  struct AfxResInfo
    {
    const BYTE *pData;
    DWORD dwSize;
    };
  std::map<const BYTE*, AfxResInfo*> &ResInfos()
    {
    static std::map<const BYTE*, AfxResInfo*> Map;
    return Map;
    }
  // The module handle a resource call means: NULL is the instance
  HINSTANCE AfxResModule(HMODULE hModule)
    {
    if (!hModule) return AfxGetModuleState()->m_hCurrentInstanceHandle;
    if (IsSystemDll(hModule)) return NULL;
    return hModule;
    }
  }

// (F) for the window system: the data of a resource
const BYTE *AfxFindResourceData(HINSTANCE hInst, LPCSTR lpszName, LPCSTR lpszType, DWORD *pdwSize)
  {
  return StdFindResource(AfxResModule(hInst), lpszName, lpszType, pdwSize);
  }

// MFC 4.2 as a static library: AfxFindResourceHandle is AfxGetResourceHandle()
HINSTANCE AFXAPI AfxFindResourceHandle(LPCTSTR, LPCTSTR)
  {
  return AfxGetResourceHandle();
  }

HRSRC FindResource(HMODULE hModule, LPCSTR lpName, LPCSTR lpType)
  {
  DWORD dwSize = 0;
  const BYTE *pData = StdFindResource(AfxResModule(hModule), lpName, lpType, &dwSize);
  if (!pData) { SetLastError(1814); return NULL; } // ERROR_RESOURCE_NAME_NOT_FOUND
  AfxResInfo *&pInfo = ResInfos()[pData];
  if (!pInfo) { pInfo = new AfxResInfo; pInfo->pData = pData; pInfo->dwSize = dwSize; }
  return (HRSRC)pInfo;
  }

HGLOBAL LoadResource(HMODULE, HRSRC hResInfo)
  {
  if (!hResInfo) return NULL;
  return (HGLOBAL)((AfxResInfo*)hResInfo)->pData;
  }

LPVOID LockResource(HGLOBAL hResData)
  {
  return (LPVOID)hResData;
  }

DWORD SizeofResource(HMODULE, HRSRC hResInfo)
  {
  if (!hResInfo) return 0;
  return ((AfxResInfo*)hResInfo)->dwSize;
  }

BOOL FreeResource(HGLOBAL)
  {
  return FALSE; // Win32: obsolete, returns FALSE
  }

int LoadString(HINSTANCE hInstance, UINT uID, LPSTR lpBuffer, int cchBufferMax)
  {
  if (!lpBuffer || cchBufferMax <= 0) return 0;
  HINSTANCE hMod = AfxResModule(hInstance);
  if (!hMod) { lpBuffer[0] = 0; return 0; }
  return StdLoadString(hMod, uID, lpBuffer, cchBufferMax);
  }

//==================================================================================
// Files and directories
//==================================================================================

DWORD GetCurrentDirectory(DWORD nBufferLength, LPSTR lpBuffer)
  {
  char szCwd[4096];
  if (!getcwd(szCwd, sizeof(szCwd))) { AfxSetLastErrorFromErrno(); return 0; }
  AfxToWinPath(szCwd);
  return AfxCopyResult(szCwd, lpBuffer, nBufferLength);
  }

BOOL SetCurrentDirectory(LPCSTR lpPathName)
  {
  if (chdir(AfxOSPath(lpPathName).c_str()) != 0) { AfxSetLastErrorFromErrno(); return FALSE; }
  return TRUE;
  }

// Win32: TMP, TEMP, else the Windows directory; with a trailing '\\'
DWORD GetTempPath(DWORD nBufferLength, LPSTR lpBuffer)
  {
  const char *szTmp = getenv("TMPDIR");
  if (!szTmp || !*szTmp) szTmp = getenv("TMP");
  if (!szTmp || !*szTmp) szTmp = getenv("TEMP");
  if (!szTmp || !*szTmp) szTmp = "/tmp";
  std::string strPath = szTmp;
  AfxToWinPath(&strPath[0]);
  if (strPath.back() != '\\') strPath += '\\';
  return AfxCopyResult(strPath, lpBuffer, nBufferLength);
  }

// Port: there is no Windows directory; the config directory (Clonk4.ini)
// serves, without a trailing '\\' as in Win32
UINT GetWindowsDirectory(LPSTR lpBuffer, UINT uSize)
  {
  std::string strPath = PlatformConfigPath();
  AfxToWinPath(&strPath[0]);
  while (strPath.size() > 1 && strPath.back() == '\\') strPath.pop_back();
  return AfxCopyResult(strPath, lpBuffer, uSize);
  }

BOOL CreateDirectory(LPCSTR lpPathName, LPSECURITY_ATTRIBUTES)
  {
  if (mkdir(AfxOSPath(lpPathName).c_str(), 0777) != 0) { AfxSetLastErrorFromErrno(); return FALSE; }
  return TRUE;
  }

BOOL RemoveDirectory(LPCSTR lpPathName)
  {
  if (rmdir(AfxOSPath(lpPathName).c_str()) != 0) { AfxSetLastErrorFromErrno(); return FALSE; }
  return TRUE;
  }

BOOL DeleteFile(LPCSTR lpFileName)
  {
  std::string strOS = AfxOSPath(lpFileName);
  struct stat st;
  // Win32: read-only files and directories cannot be deleted
  if (stat(strOS.c_str(), &st) == 0 && (S_ISDIR(st.st_mode) || !(st.st_mode & S_IWUSR)))
    { SetLastError(ERROR_ACCESS_DENIED); return FALSE; }
  if (unlink(strOS.c_str()) != 0) { AfxSetLastErrorFromErrno(); return FALSE; }
  return TRUE;
  }

// Win32: fails if the target exists
BOOL MoveFile(LPCSTR lpExistingFileName, LPCSTR lpNewFileName)
  {
  std::string strNew = AfxOSPath(lpNewFileName);
  struct stat st;
  if (stat(strNew.c_str(), &st) == 0) { SetLastError(ERROR_ALREADY_EXISTS); return FALSE; }
  if (rename(AfxOSPath(lpExistingFileName).c_str(), strNew.c_str()) != 0) { AfxSetLastErrorFromErrno(); return FALSE; }
  return TRUE;
  }

BOOL CopyFile(LPCSTR lpExistingFileName, LPCSTR lpNewFileName, BOOL bFailIfExists)
  {
  std::string strSrc = AfxOSPath(lpExistingFileName), strDst = AfxOSPath(lpNewFileName);
  struct stat st;
  if (bFailIfExists && stat(strDst.c_str(), &st) == 0) { SetLastError(80); return FALSE; } // ERROR_FILE_EXISTS
  FILE *hSource = fopen(strSrc.c_str(), "rb");
  if (!hSource) { AfxSetLastErrorFromErrno(); return FALSE; }
  FILE *hTarget = fopen(strDst.c_str(), "wb");
  if (!hTarget) { AfxSetLastErrorFromErrno(); fclose(hSource); return FALSE; }
  BYTE buf[16384]; size_t iRead; BOOL fOkay = TRUE;
  while ((iRead = fread(buf, 1, sizeof(buf), hSource)) > 0)
    if (fwrite(buf, 1, iRead, hTarget) != iRead) { fOkay = FALSE; break; }
  fclose(hSource);
  if (fclose(hTarget) != 0) fOkay = FALSE;
  // Win32 keeps the file time and attributes
  if (fOkay && stat(strSrc.c_str(), &st) == 0)
    {
    struct utimbuf tftime; tftime.actime = st.st_atime; tftime.modtime = st.st_mtime;
    utime(strDst.c_str(), &tftime);
    chmod(strDst.c_str(), st.st_mode & 0777);
    }
  if (!fOkay) SetLastError(ERROR_ACCESS_DENIED);
  return fOkay;
  }

static DWORD AfxStatAttributes(const struct stat &st)
  {
  DWORD dwAttr = S_ISDIR(st.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_ARCHIVE;
  if (!(st.st_mode & S_IWUSR)) dwAttr |= FILE_ATTRIBUTE_READONLY;
  return dwAttr;
  }

DWORD GetFileAttributes(LPCSTR lpFileName)
  {
  struct stat st;
  if (stat(AfxOSPath(lpFileName).c_str(), &st) != 0) { AfxSetLastErrorFromErrno(); return INVALID_FILE_ATTRIBUTES; }
  return AfxStatAttributes(st);
  }

// Only FILE_ATTRIBUTE_READONLY has a meaning on POSIX
BOOL SetFileAttributes(LPCSTR lpFileName, DWORD dwFileAttributes)
  {
  std::string strOS = AfxOSPath(lpFileName);
  struct stat st;
  if (stat(strOS.c_str(), &st) != 0) { AfxSetLastErrorFromErrno(); return FALSE; }
  mode_t mode = st.st_mode & 07777;
  if (dwFileAttributes & FILE_ATTRIBUTE_READONLY) mode &= ~(S_IWUSR|S_IWGRP|S_IWOTH);
  else mode |= S_IWUSR;
  if (chmod(strOS.c_str(), mode) != 0) { AfxSetLastErrorFromErrno(); return FALSE; }
  return TRUE;
  }

HANDLE CreateFile(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD, LPSECURITY_ATTRIBUTES,
                  DWORD dwCreationDisposition, DWORD, HANDLE)
  {
  std::string strOS = AfxOSPath(lpFileName);
  struct stat st;
  BOOL fExists = (stat(strOS.c_str(), &st) == 0);
  if (fExists && S_ISDIR(st.st_mode)) { SetLastError(ERROR_ACCESS_DENIED); return INVALID_HANDLE_VALUE; }
  BOOL fWrite = (dwDesiredAccess & GENERIC_WRITE) != 0;
  BOOL fRead = (dwDesiredAccess & GENERIC_READ) != 0 || !fWrite;
  const char *szMode = NULL;
  switch (dwCreationDisposition)
    {
    case CREATE_NEW:
      if (fExists) { SetLastError(80); return INVALID_HANDLE_VALUE; } // ERROR_FILE_EXISTS
      szMode = fRead ? "w+b" : "wb"; break;
    case CREATE_ALWAYS:
      szMode = fRead && fWrite ? "w+b" : (fWrite ? "wb" : "w+b"); break;
    case OPEN_EXISTING:
      if (!fExists) { SetLastError(ERROR_FILE_NOT_FOUND); return INVALID_HANDLE_VALUE; }
      szMode = fWrite ? "r+b" : "rb"; break;
    case OPEN_ALWAYS:
      if (!fExists) { FILE *fh = fopen(strOS.c_str(), "wb"); if (fh) fclose(fh); }
      szMode = fWrite ? "r+b" : "rb"; break;
    case TRUNCATE_EXISTING:
      if (!fExists) { SetLastError(ERROR_FILE_NOT_FOUND); return INVALID_HANDLE_VALUE; }
      szMode = "w+b"; break;
    default:
      SetLastError(87); return INVALID_HANDLE_VALUE; // ERROR_INVALID_PARAMETER
    }
  FILE *fh = fopen(strOS.c_str(), szMode);
  if (!fh) { AfxSetLastErrorFromErrno(); return INVALID_HANDLE_VALUE; }
  AfxKernelObject *pObj = new AfxKernelObject;
  pObj->iType = AfxObjFile; pObj->fh = fh; pObj->hFind = -1;
  KernelObjects().insert(pObj);
  if (dwCreationDisposition == CREATE_ALWAYS || dwCreationDisposition == OPEN_ALWAYS)
    SetLastError(fExists ? ERROR_ALREADY_EXISTS : 0);
  else
    SetLastError(0);
  return (HANDLE)pObj;
  }

BOOL ReadFile(HANDLE hFile, LPVOID lpBuffer, DWORD nNumberOfBytesToRead, LPDWORD lpNumberOfBytesRead, void *)
  {
  AfxKernelObject *pObj = GetKernelObject(hFile, AfxObjFile);
  if (lpNumberOfBytesRead) *lpNumberOfBytesRead = 0;
  if (!pObj) { SetLastError(6); return FALSE; }
  fseek(pObj->fh, 0, SEEK_CUR); // switching between writing and reading
  size_t n = fread(lpBuffer, 1, nNumberOfBytesToRead, pObj->fh);
  if (lpNumberOfBytesRead) *lpNumberOfBytesRead = (DWORD)n;
  if (n < nNumberOfBytesToRead && ferror(pObj->fh)) { clearerr(pObj->fh); SetLastError(30); return FALSE; } // ERROR_READ_FAULT
  return TRUE; // end of file: TRUE with fewer bytes
  }

BOOL WriteFile(HANDLE hFile, LPCVOID lpBuffer, DWORD nNumberOfBytesToWrite, LPDWORD lpNumberOfBytesWritten, void *)
  {
  AfxKernelObject *pObj = GetKernelObject(hFile, AfxObjFile);
  if (lpNumberOfBytesWritten) *lpNumberOfBytesWritten = 0;
  if (!pObj) { SetLastError(6); return FALSE; }
  fseek(pObj->fh, 0, SEEK_CUR);
  size_t n = fwrite(lpBuffer, 1, nNumberOfBytesToWrite, pObj->fh);
  if (lpNumberOfBytesWritten) *lpNumberOfBytesWritten = (DWORD)n;
  if (n < nNumberOfBytesToWrite) { SetLastError(29); return FALSE; } // ERROR_WRITE_FAULT
  return TRUE;
  }

DWORD GetFileSize(HANDLE hFile, LPDWORD lpFileSizeHigh)
  {
  AfxKernelObject *pObj = GetKernelObject(hFile, AfxObjFile);
  if (!pObj) { SetLastError(6); return 0xFFFFFFFF; }
  fflush(pObj->fh);
  struct stat st;
  if (fstat(fileno(pObj->fh), &st) != 0) return 0xFFFFFFFF;
  if (lpFileSizeHigh) *lpFileSizeHigh = (DWORD)((uint64_t)st.st_size >> 32);
  return (DWORD)st.st_size;
  }

DWORD SetFilePointer(HANDLE hFile, LONG lDistanceToMove, LONG *lpDistanceToMoveHigh, DWORD dwMoveMethod)
  {
  AfxKernelObject *pObj = GetKernelObject(hFile, AfxObjFile);
  if (!pObj) { SetLastError(6); return 0xFFFFFFFF; }
  int64_t iDist = lDistanceToMove;
  if (lpDistanceToMoveHigh) iDist = ((int64_t)*lpDistanceToMoveHigh << 32) | (DWORD)lDistanceToMove;
  int iWhence = (dwMoveMethod == FILE_END) ? SEEK_END : ((dwMoveMethod == FILE_CURRENT) ? SEEK_CUR : SEEK_SET);
  if (fseeko(pObj->fh, (off_t)iDist, iWhence) != 0) { SetLastError(131); return 0xFFFFFFFF; } // ERROR_NEGATIVE_SEEK
  int64_t iPos = (int64_t)ftello(pObj->fh);
  if (lpDistanceToMoveHigh) *lpDistanceToMoveHigh = (LONG)(iPos >> 32);
  return (DWORD)iPos;
  }

// Unix time to FILETIME (100 ns since 1601) and back
static FILETIME AfxUnixToFileTime(int64_t t)
  {
  uint64_t q = ((uint64_t)(t + 11644473600LL)) * 10000000ULL;
  FILETIME ft; ft.dwLowDateTime = (DWORD)q; ft.dwHighDateTime = (DWORD)(q >> 32);
  return ft;
  }
static int64_t AfxFileTimeToUnix(const FILETIME &ft)
  {
  uint64_t q = ((uint64_t)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
  return (int64_t)(q / 10000000ULL) - 11644473600LL;
  }

BOOL GetFileTime(HANDLE hFile, LPFILETIME lpCreationTime, LPFILETIME lpLastAccessTime, LPFILETIME lpLastWriteTime)
  {
  AfxKernelObject *pObj = GetKernelObject(hFile, AfxObjFile);
  if (!pObj) { SetLastError(6); return FALSE; }
  fflush(pObj->fh);
  struct stat st;
  if (fstat(fileno(pObj->fh), &st) != 0) return FALSE;
  if (lpCreationTime) *lpCreationTime = AfxUnixToFileTime(st.st_mtime);
  if (lpLastAccessTime) *lpLastAccessTime = AfxUnixToFileTime(st.st_atime);
  if (lpLastWriteTime) *lpLastWriteTime = AfxUnixToFileTime(st.st_mtime);
  return TRUE;
  }

// The engine's _findfirst (StdFile.cpp) matches as Win32 does (no case,
// '*' '?', "*.*" also without a dot, "." and ".." included)
static void AfxFindDataFromFdt(const std::string &strDir, const _finddata_t &fdt, LPWIN32_FIND_DATA lpData)
  {
  memset(lpData, 0, sizeof(WIN32_FIND_DATA));
  lpData->dwFileAttributes = 0;
  if (fdt.attrib & _A_SUBDIR) lpData->dwFileAttributes |= FILE_ATTRIBUTE_DIRECTORY;
  if (fdt.attrib & _A_ARCH) lpData->dwFileAttributes |= FILE_ATTRIBUTE_ARCHIVE;
  if (fdt.attrib & _A_RDONLY) lpData->dwFileAttributes |= FILE_ATTRIBUTE_READONLY;
  if (fdt.attrib & _A_HIDDEN) lpData->dwFileAttributes |= FILE_ATTRIBUTE_HIDDEN;
  if (!lpData->dwFileAttributes) lpData->dwFileAttributes = FILE_ATTRIBUTE_NORMAL;
  // Port: the full size and times (the _finddata_t has 32-bit ones)
  struct stat st;
  std::string strPath = strDir + fdt.name;
  if (stat(strPath.c_str(), &st) == 0)
    {
    lpData->ftCreationTime = AfxUnixToFileTime(st.st_mtime);
    lpData->ftLastAccessTime = AfxUnixToFileTime(st.st_atime);
    lpData->ftLastWriteTime = AfxUnixToFileTime(st.st_mtime);
    if (!S_ISDIR(st.st_mode))
      {
      lpData->nFileSizeLow = (DWORD)st.st_size;
      lpData->nFileSizeHigh = (DWORD)((uint64_t)st.st_size >> 32);
      }
    }
  else
    {
    lpData->ftCreationTime = lpData->ftLastWriteTime = AfxUnixToFileTime(fdt.time_write);
    lpData->ftLastAccessTime = AfxUnixToFileTime(fdt.time_access);
    lpData->nFileSizeLow = (DWORD)fdt.size;
    }
  SCopyL(fdt.name, lpData->cFileName, MAX_PATH-1);
  }

HANDLE FindFirstFile(LPCSTR lpFileName, LPWIN32_FIND_DATA lpFindFileData)
  {
  if (!lpFileName || !*lpFileName) { SetLastError(ERROR_FILE_NOT_FOUND); return INVALID_HANDLE_VALUE; }
  // Resolve the directory part without case; the name part may hold wildcards
  std::string strPattern = lpFileName;
  size_t iSep = strPattern.find_last_of("\\/");
  std::string strDir, strName = strPattern;
  if (iSep != std::string::npos)
    {
    strDir = AfxOSPath(strPattern.substr(0, iSep+1).c_str());
    if (strDir.empty() || strDir.back() != '/') strDir += '/';
    strName = strPattern.substr(iSep+1);
    }
  // "dir\\" (an empty name) finds nothing in Win32
  if (strName.empty()) { SetLastError(ERROR_FILE_NOT_FOUND); return INVALID_HANDLE_VALUE; }
  _finddata_t fdt;
  intptr_t hFind = _findfirst((strDir + strName).c_str(), &fdt);
  if (hFind == -1) { SetLastError(ERROR_FILE_NOT_FOUND); return INVALID_HANDLE_VALUE; }
  AfxKernelObject *pObj = new AfxKernelObject;
  pObj->iType = AfxObjFind; pObj->fh = NULL; pObj->hFind = hFind;
  pObj->strDir = strDir.empty() ? "./" : strDir;
  KernelObjects().insert(pObj);
  AfxFindDataFromFdt(pObj->strDir, fdt, lpFindFileData);
  return (HANDLE)pObj;
  }

BOOL FindNextFile(HANDLE hFindFile, LPWIN32_FIND_DATA lpFindFileData)
  {
  AfxKernelObject *pObj = GetKernelObject(hFindFile, AfxObjFind);
  if (!pObj) { SetLastError(6); return FALSE; }
  _finddata_t fdt;
  if (_findnext(pObj->hFind, &fdt) != 0) { SetLastError(ERROR_NO_MORE_FILES); return FALSE; }
  AfxFindDataFromFdt(pObj->strDir, fdt, lpFindFileData);
  return TRUE;
  }

BOOL FindClose(HANDLE hFindFile)
  {
  if (!GetKernelObject(hFindFile, AfxObjFind)) { SetLastError(6); return FALSE; }
  return CloseHandle(hFindFile);
  }

// The full path in 1998 form: relative paths are taken from the current
// directory; "." and ".." components are resolved
DWORD GetFullPathName(LPCSTR lpFileName, DWORD nBufferLength, LPSTR lpBuffer, LPSTR *lpFilePart)
  {
  if (!lpFileName) return 0;
  std::string strPath = lpFileName;
  for (char &c : strPath) if (c == '/') c = '\\';
  BOOL fAbsolute = (!strPath.empty() && strPath[0] == '\\') || (strPath.size() > 1 && strPath[1] == ':');
  if (!fAbsolute)
    {
    char szCwd[4096];
    if (!GetCurrentDirectory(sizeof(szCwd), szCwd)) return 0;
    std::string strCwd = szCwd;
    if (strCwd.empty() || strCwd.back() != '\\') strCwd += '\\';
    strPath = strCwd + strPath;
    }
  // Resolve "." and ".."
  std::vector<std::string> Parts;
  std::string strPrefix;
  size_t pos = 0;
  if (strPath.size() > 1 && strPath[1] == ':') { strPrefix = strPath.substr(0, 2); pos = 2; }
  BOOL fTrailing = (!strPath.empty() && strPath.back() == '\\');
  while (pos < strPath.size())
    {
    size_t end = strPath.find('\\', pos);
    if (end == std::string::npos) end = strPath.size();
    std::string strPart = strPath.substr(pos, end - pos);
    pos = end + 1;
    if (strPart.empty() || strPart == ".") continue;
    if (strPart == "..") { if (!Parts.empty()) Parts.pop_back(); continue; }
    Parts.push_back(strPart);
    }
  std::string strResult = strPrefix;
  for (const std::string &strPart : Parts) { strResult += '\\'; strResult += strPart; }
  if (strResult.empty() || strResult == strPrefix || fTrailing) strResult += '\\';
  DWORD dwResult = AfxCopyResult(strResult, lpBuffer, nBufferLength);
  if (lpFilePart && lpBuffer && dwResult < nBufferLength)
    {
    char *szSep = strrchr(lpBuffer, '\\');
    *lpFilePart = (szSep && szSep[1]) ? szSep+1 : NULL;
    }
  return dwResult;
  }

// Port: FILETIME is UTC; local time through the C library
BOOL FileTimeToLocalFileTime(const FILETIME *lpFileTime, LPFILETIME lpLocalFileTime)
  {
  if (!lpFileTime || !lpLocalFileTime) return FALSE;
  time_t t = (time_t)AfxFileTimeToUnix(*lpFileTime);
  struct tm tmLocal;
  localtime_r(&t, &tmLocal);
#ifdef _WIN32
  // Port: no tm_gmtoff on Windows; the offset from the UTC fields
  struct tm tmUTC;
  gmtime_r(&t, &tmUTC);
  int iDays = tmLocal.tm_yday - tmUTC.tm_yday;
  if (iDays > 1) iDays = -1; else if (iDays < -1) iDays = 1; // across New Year
  long lOffset = ((iDays*24L + tmLocal.tm_hour - tmUTC.tm_hour)*60 + tmLocal.tm_min - tmUTC.tm_min)*60
                 + tmLocal.tm_sec - tmUTC.tm_sec;
  *lpLocalFileTime = AfxUnixToFileTime((int64_t)t + lOffset);
#else
  *lpLocalFileTime = AfxUnixToFileTime((int64_t)t + tmLocal.tm_gmtoff);
#endif
  return TRUE;
  }

BOOL FileTimeToSystemTime(const FILETIME *lpFileTime, LPSYSTEMTIME lpSystemTime)
  {
  if (!lpFileTime || !lpSystemTime) return FALSE;
  uint64_t q = ((uint64_t)lpFileTime->dwHighDateTime << 32) | lpFileTime->dwLowDateTime;
  time_t t = (time_t)AfxFileTimeToUnix(*lpFileTime);
  struct tm tmUTC;
  gmtime_r(&t, &tmUTC);
  lpSystemTime->wYear = (WORD)(tmUTC.tm_year + 1900);
  lpSystemTime->wMonth = (WORD)(tmUTC.tm_mon + 1);
  lpSystemTime->wDayOfWeek = (WORD)tmUTC.tm_wday;
  lpSystemTime->wDay = (WORD)tmUTC.tm_mday;
  lpSystemTime->wHour = (WORD)tmUTC.tm_hour;
  lpSystemTime->wMinute = (WORD)tmUTC.tm_min;
  lpSystemTime->wSecond = (WORD)tmUTC.tm_sec;
  lpSystemTime->wMilliseconds = (WORD)((q / 10000) % 1000);
  return TRUE;
  }

//==================================================================================
// Time
//==================================================================================

static void AfxTmToSystemTime(const struct tm &atm, int iMillis, LPSYSTEMTIME lpSystemTime)
  {
  lpSystemTime->wYear = (WORD)(atm.tm_year + 1900);
  lpSystemTime->wMonth = (WORD)(atm.tm_mon + 1);
  lpSystemTime->wDayOfWeek = (WORD)atm.tm_wday;
  lpSystemTime->wDay = (WORD)atm.tm_mday;
  lpSystemTime->wHour = (WORD)atm.tm_hour;
  lpSystemTime->wMinute = (WORD)atm.tm_min;
  lpSystemTime->wSecond = (WORD)atm.tm_sec;
  lpSystemTime->wMilliseconds = (WORD)iMillis;
  }

void GetLocalTime(LPSYSTEMTIME lpSystemTime)
  {
  struct timeval tv; gettimeofday(&tv, NULL);
  time_t t = tv.tv_sec;
  struct tm atm; localtime_r(&t, &atm);
  AfxTmToSystemTime(atm, (int)(tv.tv_usec / 1000), lpSystemTime);
  }

void GetSystemTime(LPSYSTEMTIME lpSystemTime)
  {
  struct timeval tv; gettimeofday(&tv, NULL);
  time_t t = tv.tv_sec;
  struct tm atm; gmtime_r(&t, &atm);
  AfxTmToSystemTime(atm, (int)(tv.tv_usec / 1000), lpSystemTime);
  }

void Sleep(DWORD dwMilliseconds)
  {
  SDL_Delay(dwMilliseconds);
  }

//==================================================================================
// Strings
//==================================================================================

// wsprintf: the C library's formatting; Win32 limits the output to 1024 characters
int wvsprintf(LPSTR lpOut, LPCSTR lpFmt, va_list arglist)
  {
  int iLen = vsnprintf(lpOut, 1025, lpFmt, arglist);
  if (iLen > 1024) iLen = 1024;
  return iLen < 0 ? 0 : iLen;
  }

int wsprintf(LPSTR lpOut, LPCSTR lpFmt, ...)
  {
  va_list arglist;
  va_start(arglist, lpFmt);
  int iLen = wvsprintf(lpOut, lpFmt, arglist);
  va_end(arglist);
  return iLen;
  }

// Windows-1252 letters: a-z, the accented letters 0xc0..0xfe (without
// 0xd7/0xf7), and the pairs Š/š, Œ/œ, Ž/ž, Ÿ/ÿ
static BOOL AfxIsUpper1252(BYTE c)
  {
  return (c >= 'A' && c <= 'Z') || (c >= 0xc0 && c <= 0xde && c != 0xd7) || c == 0x8a || c == 0x8c || c == 0x8e || c == 0x9f;
  }
static BOOL AfxIsLower1252(BYTE c)
  {
  return (c >= 'a' && c <= 'z') || (c >= 0xdf && c != 0xf7) || c == 0x9a || c == 0x9c || c == 0x9e || c == 0x83 || c == 0xaa || c == 0xb5 || c == 0xba;
  }
static BYTE AfxToUpper1252(BYTE c)
  {
  if (c >= 'a' && c <= 'z') return (BYTE)(c - 32);
  if (c >= 0xe0 && c <= 0xfe && c != 0xf7) return (BYTE)(c - 32);
  if (c == 0x9a || c == 0x9c || c == 0x9e) return (BYTE)(c - 16);
  if (c == 0xff) return 0x9f;
  return c;
  }
static BYTE AfxToLower1252(BYTE c)
  {
  if (c >= 'A' && c <= 'Z') return (BYTE)(c + 32);
  if (c >= 0xc0 && c <= 0xde && c != 0xd7) return (BYTE)(c + 32);
  if (c == 0x8a || c == 0x8c || c == 0x8e) return (BYTE)(c + 16);
  if (c == 0x9f) return 0xff;
  return c;
  }

// CharUpper/CharLower: a string, or a single character in the low word
LPSTR CharUpper(LPSTR lpsz)
  {
  if (IS_INTRESOURCE(lpsz))
    return (LPSTR)(UINT_PTR)AfxToUpper1252((BYTE)(UINT_PTR)lpsz);
  for (LPSTR p = lpsz; *p; p++) *p = (char)AfxToUpper1252((BYTE)*p);
  return lpsz;
  }

LPSTR CharLower(LPSTR lpsz)
  {
  if (IS_INTRESOURCE(lpsz))
    return (LPSTR)(UINT_PTR)AfxToLower1252((BYTE)(UINT_PTR)lpsz);
  for (LPSTR p = lpsz; *p; p++) *p = (char)AfxToLower1252((BYTE)*p);
  return lpsz;
  }

LPSTR CharNext(LPCSTR lpsz)
  {
  return (LPSTR)(*lpsz ? lpsz+1 : lpsz);
  }

LPSTR CharPrev(LPCSTR lpszStart, LPCSTR lpszCurrent)
  {
  return (LPSTR)(lpszCurrent > lpszStart ? lpszCurrent-1 : lpszStart);
  }

BOOL IsCharAlpha(CHAR ch)
  {
  return AfxIsUpper1252((BYTE)ch) || AfxIsLower1252((BYTE)ch);
  }

BOOL IsCharAlphaNumeric(CHAR ch)
  {
  return IsCharAlpha(ch) || (ch >= '0' && ch <= '9');
  }

void OutputDebugString(LPCSTR lpOutputString)
  {
  if (lpOutputString && getenv("CLONK4FE_DEBUG"))
    fputs(lpOutputString, stderr);
  }

//==================================================================================
// Memory
//==================================================================================

// A global memory block: the size in front of the data. Moveable blocks
// do not move; GlobalLock returns the data.
namespace
  {
  struct AfxGlobalBlock
    {
    size_t nSize;
    UINT uFlags;
    int iLocks;
    };
  }

HGLOBAL GlobalAlloc(UINT uFlags, size_t dwBytes)
  {
  AfxGlobalBlock *pBlock = (AfxGlobalBlock*)malloc(sizeof(AfxGlobalBlock) + (dwBytes ? dwBytes : 1));
  if (!pBlock) { SetLastError(8); return NULL; } // ERROR_NOT_ENOUGH_MEMORY
  pBlock->nSize = dwBytes;
  pBlock->uFlags = uFlags;
  pBlock->iLocks = 0;
  if (uFlags & GMEM_ZEROINIT) memset(pBlock+1, 0, dwBytes);
  // Win32: a fixed block's handle is its address
  return (HGLOBAL)(pBlock+1);
  }

LPVOID GlobalLock(HGLOBAL hMem)
  {
  if (!hMem) return NULL;
  ((AfxGlobalBlock*)hMem-1)->iLocks++;
  return (LPVOID)hMem;
  }

BOOL GlobalUnlock(HGLOBAL hMem)
  {
  if (!hMem) return FALSE;
  AfxGlobalBlock *pBlock = (AfxGlobalBlock*)hMem-1;
  if (pBlock->iLocks > 0) pBlock->iLocks--;
  return pBlock->iLocks > 0;
  }

HGLOBAL GlobalFree(HGLOBAL hMem)
  {
  if (hMem) free((AfxGlobalBlock*)hMem-1);
  return NULL;
  }

size_t GlobalSize(HGLOBAL hMem)
  {
  if (!hMem) return 0;
  return ((AfxGlobalBlock*)hMem-1)->nSize;
  }

//==================================================================================
// The MSVC C runtime names
//==================================================================================

int _mkdir(const char *szPath)
  {
  return mkdir(AfxOSPath(szPath).c_str(), 0777);
  }

int _rmdir(const char *szPath)
  {
  return rmdir(AfxOSPath(szPath).c_str());
  }

int _chdir(const char *szPath)
  {
  return chdir(AfxOSPath(szPath).c_str());
  }

// The current directory in 1998 form
char *_getcwd(char *szBuffer, int iMaxLen)
  {
  char szCwd[4096];
  if (!getcwd(szCwd, sizeof(szCwd))) return NULL;
  AfxToWinPath(szCwd);
  if (!szBuffer)
    {
    // MSVC: allocates max(iMaxLen, length+1) bytes
    int iSize = Max(iMaxLen, SLen(szCwd)+1);
    szBuffer = (char*)malloc(iSize);
    if (!szBuffer) return NULL;
    iMaxLen = iSize;
    }
  if (SLen(szCwd)+1 > iMaxLen) { errno = ERANGE; return NULL; }
  SCopy(szCwd, szBuffer);
  return szBuffer;
  }

// MSVC: only _S_IWRITE matters (the read-only attribute)
int _chmod(const char *szPath, int iMode)
  {
  return SetFileAttributes(szPath, (iMode & _S_IWRITE) ? FILE_ATTRIBUTE_NORMAL : FILE_ATTRIBUTE_READONLY) ? 0 : -1;
  }

long _filelength(int fd)
  {
  struct stat st;
  if (fstat(fd, &st) != 0) return -1;
  return (long)st.st_size;
  }

int _utime(const char *szPath, _utimbuf *pTimes)
  {
  std::string strOS = AfxOSPath(szPath);
  if (!pTimes) return utime(strOS.c_str(), NULL);
  struct utimbuf tftime;
  tftime.actime = (time_t)pTimes->actime;
  tftime.modtime = (time_t)pTimes->modtime;
  return utime(strOS.c_str(), &tftime);
  }

// stricmp under _MBCS (single-byte code page): compares the lower case
// characters
int _mbsicmp(const unsigned char *a, const unsigned char *b)
  {
  for (;; a++, b++)
    {
    int ca = AfxToLower1252(*a), cb = AfxToLower1252(*b);
    if (ca != cb) return (ca < cb) ? -1 : 1;
    if (!ca) return 0;
    }
  }

// Port: Win32 compares by the user locale ("word sort"); for the frontend's
// Windows-1252 names a byte comparison (case-insensitive for lstrcmpi) gives
// the same order in practice.
int lstrcmp(LPCSTR lpString1, LPCSTR lpString2)
  {
  return strcmp(lpString1 ? lpString1 : "", lpString2 ? lpString2 : "");
  }

int lstrcmpi(LPCSTR lpString1, LPCSTR lpString2)
  {
  return strcasecmp(lpString1 ? lpString1 : "", lpString2 ? lpString2 : "");
  }
