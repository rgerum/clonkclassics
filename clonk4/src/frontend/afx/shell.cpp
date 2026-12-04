/* Port: ShellExecute, GetUserName and the version info functions of the
   mini MFC (package C) */

/* - ShellExecute opens URLs and documents with SDL_OpenURL. Programs
     (*.exe, such as the volume control "sndvol32.exe" of CSoundPage) do
     not exist here: nothing happens, and it returns SE_ERR_FNF.
   - GetUserName gives the login name (USER, USERNAME or LOGNAME).
   - GetFileVersionInfo* and VerQueryValue read the VS_VERSIONINFO resource
     of a PE file (Clonk4.exe, Clonk.c4x, the language DLLs) with the
     engine's PE reader (LoadResourceModule/StdFindResource). The block is
     the 1998 Unicode one; VerQueryValue converts strings to Windows-1252
     into a second half of the block, as Win32's ANSI functions did. A
     name that is not found as given is looked up without case in its
     directory (the About box asks for "clonk4.exe" and "clonk.c4x"). */

#include "stdafx.h"
#include "afxwnd_impl.h"

#include <StdFile.h>
#include <StdResStr.h>
#include <SDL.h>

#include <string>
#include <vector>
#include <cstring>
#include <cstdlib>
#include <sys/stat.h>
#ifndef _WIN32
#include <dirent.h>
#endif

#define SE_ERR_FNF 2

//------------------------------------- Shell -------------------------------------

HINSTANCE ShellExecute(HWND hwnd, LPCSTR lpOperation, LPCSTR lpFile, LPCSTR lpParameters, LPCSTR lpDirectory, INT nShowCmd)
  {
  if (!lpFile || !lpFile[0]) return (HINSTANCE)(INT_PTR)SE_ERR_FNF;
  std::string strFile=lpFile;
  // URLs as they are
  if (strFile.find("://")!=std::string::npos || !SDL_strncasecmp(lpFile,"mailto:",7))
    return (HINSTANCE)(INT_PTR)(SDL_OpenURL(lpFile)==0 ? 33 : SE_ERR_FNF);
  // No Windows programs
  if (strFile.size()>4 && !SDL_strcasecmp(strFile.c_str()+strFile.size()-4,".exe"))
    return (HINSTANCE)(INT_PTR)SE_ERR_FNF;
  // A document: a file URL
  char szOSPath[StdOSMaxPath];
  StdOSPath(lpFile,szOSPath);
  std::string strURL=std::string("file://")+szOSPath;
  return (HINSTANCE)(INT_PTR)(SDL_OpenURL(strURL.c_str())==0 ? 33 : SE_ERR_FNF);
  }

BOOL GetUserName(LPSTR lpBuffer, LPDWORD pcbBuffer)
  {
  if (!lpBuffer || !pcbBuffer) return FALSE;
  const char *szName=getenv("USER");
  if (!szName || !szName[0]) szName=getenv("USERNAME");
  if (!szName || !szName[0]) szName=getenv("LOGNAME");
  if (!szName) szName="";
  DWORD dwLen=(DWORD)strlen(szName)+1;
  if (dwLen>*pcbBuffer) { *pcbBuffer=dwLen; SetLastError(122); return FALSE; } // ERROR_INSUFFICIENT_BUFFER
  memcpy(lpBuffer,szName,dwLen);
  *pcbBuffer=dwLen;
  return TRUE;
  }

//---------------------------------- Version info ---------------------------------

namespace
  {

  // The OS path of a 1998 path; a name that does not exist as given is
  // looked up without case in its directory
  std::string FindFileNoCase(const char *szFilename)
    {
    char szOSPath[StdOSMaxPath];
    std::string strPath=StdOSPath(szFilename,szOSPath);
    struct stat st;
    if (stat(strPath.c_str(),&st)==0) return strPath;
#ifndef _WIN32
    size_t iSlash=strPath.rfind('/');
    std::string strDir=(iSlash==std::string::npos) ? "." : strPath.substr(0,iSlash);
    std::string strName=(iSlash==std::string::npos) ? strPath : strPath.substr(iSlash+1);
    if (DIR *pDir=opendir(strDir.c_str()))
      {
      while (dirent *pEntry=readdir(pDir))
        if (!SDL_strcasecmp(pEntry->d_name,strName.c_str()))
          {
          strPath=strDir+"/"+pEntry->d_name;
          break;
          }
      closedir(pDir);
      }
#endif
    return strPath;
    }

  // The VS_VERSIONINFO resource of a file
  BOOL ReadVersionResource(const char *szFilename, std::vector<BYTE> &Data)
    {
    std::string strPath=FindFileNoCase(szFilename);
    HINSTANCE hModule=LoadResourceModule(strPath.c_str());
    if (!hModule) return FALSE;
    DWORD dwSize=0;
    const BYTE *pData=StdFindResource(hModule,MAKEINTRESOURCE(1),RT_VERSION,&dwSize);
    BOOL fOkay=(pData && dwSize>=6);
    if (fOkay) Data.assign(pData,pData+dwSize);
    FreeResourceModule(hModule);
    return fOkay;
    }

  WORD GetLE16(const BYTE *p) { return (WORD)(p[0] | (p[1]<<8)); }

  // A node of the version tree: wLength, wValueLength, wType, the key
  // (UTF-16), the value and the children, each 32-bit aligned
  struct VerNode
    {
    DWORD Pos, End;          // in the block
    std::string Key;         // Windows-1252
    DWORD ValuePos, ValueLen;// value in bytes
    BOOL Text;
    DWORD ChildPos;
    };

  BOOL ReadNode(const BYTE *pBlock, DWORD dwBlockLen, DWORD dwPos, VerNode &Node)
    {
    if (dwPos+6>dwBlockLen) return FALSE;
    WORD wLength=GetLE16(pBlock+dwPos);
    WORD wValueLength=GetLE16(pBlock+dwPos+2);
    WORD wType=GetLE16(pBlock+dwPos+4);
    if (wLength<6 || dwPos+wLength>dwBlockLen) return FALSE;
    Node.Pos=dwPos; Node.End=dwPos+wLength;
    Node.Key.clear();
    DWORD p=dwPos+6;
    while (p+2<=Node.End)
      {
      WORD wc=GetLE16(pBlock+p); p+=2;
      if (!wc) break;
      Node.Key+=(char)(wc<0x100 ? wc : '?');
      }
    p=(p+3)&~3;
    Node.Text=(wType==1);
    Node.ValuePos=p;
    Node.ValueLen=Node.Text ? wValueLength*2 : wValueLength;
    if (Node.ValuePos+Node.ValueLen>Node.End) Node.ValueLen=(Node.ValuePos<Node.End) ? Node.End-Node.ValuePos : 0;
    Node.ChildPos=(Node.ValuePos+Node.ValueLen+3)&~3;
    return TRUE;
    }

  }

DWORD GetFileVersionInfoSize(LPCSTR lptstrFilename, LPDWORD lpdwHandle)
  {
  if (lpdwHandle) *lpdwHandle=0;
  std::vector<BYTE> Data;
  if (!lptstrFilename || !ReadVersionResource(lptstrFilename,Data)) return 0;
  // The block and room for the ANSI strings
  return (DWORD)Data.size()*2;
  }

BOOL GetFileVersionInfo(LPCSTR lptstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData)
  {
  std::vector<BYTE> Data;
  if (!lptstrFilename || !lpData || !ReadVersionResource(lptstrFilename,Data)) return FALSE;
  memset(lpData,0,dwLen);
  memcpy(lpData,Data.data(),std::min<size_t>(dwLen,Data.size()));
  // The block's own length: the strings go behind it
  if (dwLen>=2 && (DWORD)GetLE16((const BYTE*)lpData)>dwLen) return FALSE;
  return TRUE;
  }

BOOL VerQueryValue(const void *pBlock, LPCSTR lpSubBlock, LPVOID *lplpBuffer, UINT *puLen)
  {
  if (!pBlock || !lpSubBlock || !lplpBuffer) return FALSE;
  const BYTE *pData=(const BYTE*)pBlock;
  DWORD dwBlockLen=GetLE16(pData);
  VerNode Node;
  if (!ReadNode(pData,dwBlockLen,0,Node)) return FALSE;
  // Walk down the path
  const char *szPath=lpSubBlock;
  while (*szPath)
    {
    while (*szPath=='\\') szPath++;
    if (!*szPath) break;
    const char *szEnd=strchr(szPath,'\\');
    std::string strKey=szEnd ? std::string(szPath,szEnd-szPath) : std::string(szPath);
    szPath+=strKey.size();
    BOOL fFound=FALSE;
    VerNode Child;
    for (DWORD dwPos=Node.ChildPos; dwPos<Node.End && ReadNode(pData,dwBlockLen,dwPos,Child); dwPos=(Child.End+3)&~3)
      if (!SDL_strcasecmp(Child.Key.c_str(),strKey.c_str()))
        { fFound=TRUE; break; }
    if (!fFound) return FALSE;
    Node=Child;
    }
  if (!Node.ValueLen && Node.Text) return FALSE;
  if (Node.Text)
    {
    // UTF-16 to Windows-1252 into the second half of the block
    BYTE *pAnsi=(BYTE*)pBlock+dwBlockLen+Node.ValuePos/2;
    UINT nChars=Node.ValueLen/2, i;
    for (i=0; i<nChars; i++)
      {
      WORD wc=GetLE16(pData+Node.ValuePos+2*i);
      if (!wc) break;
      pAnsi[i]=(BYTE)(wc<0x100 ? wc : '?');
      }
    pAnsi[i]=0;
    *lplpBuffer=pAnsi;
    if (puLen) *puLen=i+1;
    return TRUE;
    }
  *lplpBuffer=(LPVOID)(pData+Node.ValuePos);
  if (puLen) *puLen=Node.ValueLen;
  return TRUE;
  }
