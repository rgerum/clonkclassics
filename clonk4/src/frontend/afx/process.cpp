/* Port: processes and mutexes of the mini MFC (package C) */

/* CreateProcess, WaitForSingleObject, GetExitCodeProcess and the named
   mutexes, as the frontend uses them:

   - The frontend starts the engine with the 1998 command line
       <ExePath>Clonk.c4x "<scenario>" "<player>.c4p" ... "/Replay" "/Record:<file>"
     or <ExePath>Clonk.c4x /replay "<file>" (the intro demos). The program
     part (anything up to and including "Clonk.c4x", any case, unquoted
     and possibly with spaces) becomes the engine executable clonk4-engine
     next to the frontend's own executable. The rest is split into argv
     as the engine's own parser (C4Game::Init) splits its command line: at
     every '"' if there is one (so the doubled quote of OnStart's
     ""<Temp>~EditRound.c4s" does no harm), else at spaces; empty and
     blank segments are dropped and the others trimmed. The arguments keep
     their 1998 form; the engine's main() quotes them again and converts
     the paths. Other programs are split with the Win32 rule (a quote
     toggles quoting).
   - The child is started with posix_spawn (_spawnv on Windows). The
     handle in PROCESS_INFORMATION is an AfxProcess; WaitForSingleObject
     reaps the child, GetExitCodeProcess gives its exit status (the engine
     returns 0 when the round could not run and 2 when it ended normally).
   - Named mutexes ("Clonk4FE_OneInstanceOnly_Mutex") are lock files in
     the config directory, held with flock while the process runs.
   CloseHandle (package F) passes these handles on to AfxCloseProcessHandle. */

#include "stdafx.h"
#include "afxwnd_impl.h"

#include <PlatformSystem.h>
#include <SDL.h>

#include <set>
#include <string>
#include <vector>
#include <cstring>
#include <cerrno>

#ifdef _WIN32
#include <process.h>
#include <io.h>
#include <share.h>
#include <fcntl.h>
#include <sys/stat.h>
#else
#include <spawn.h>
#include <sys/wait.h>
#include <sys/file.h>
#include <fcntl.h>
#include <unistd.h>
extern char **environ;
#endif

namespace
  {

  struct AfxProcess
    {
    long Pid;          // the child (the _spawnv handle on Windows)
    BOOL fExited;      // reaped
    DWORD dwExitCode;  // valid once fExited
    };

  struct AfxMutex
    {
    int fd;            // the lock file, -1 for a handle from OpenMutex
    std::string Path;
    };

  std::set<AfxProcess*> Processes;
  std::set<AfxMutex*> Mutexes;

  AfxProcess *GetProcess(HANDLE hHandle)
    {
    AfxProcess *pProcess=(AfxProcess*)hHandle;
    return Processes.count(pProcess) ? pProcess : NULL;
    }

  AfxMutex *GetMutex(HANDLE hHandle)
    {
    AfxMutex *pMutex=(AfxMutex*)hHandle;
    return Mutexes.count(pMutex) ? pMutex : NULL;
    }

  // The engine executable next to the frontend's
  std::string EnginePath()
    {
    std::string strPath;
    char *szBase=SDL_GetBasePath();
    if (szBase) { strPath=szBase; SDL_free(szBase); }
#ifdef _WIN32
    strPath+="clonk4-engine.exe";
#else
    strPath+="clonk4-engine";
#endif
    return strPath;
    }

  // Splits a command line at spaces outside quotes; quotes are dropped
  void SplitCommandLine(const char *szCmdLine, std::vector<std::string> &Args)
    {
    std::string strArg;
    BOOL fQuoted=FALSE, fHaveArg=FALSE;
    for (const char *p=szCmdLine; *p; p++)
      {
      if (*p=='"') { fQuoted=!fQuoted; fHaveArg=TRUE; continue; }
      if (!fQuoted && (*p==' ' || *p=='\t'))
        {
        if (fHaveArg) { Args.push_back(strArg); strArg.clear(); fHaveArg=FALSE; }
        continue;
        }
      strArg+=*p; fHaveArg=TRUE;
      }
    if (fHaveArg) Args.push_back(strArg);
    }

  // Splits the engine's command line as C4Game::Init does
  void SplitEngineCommandLine(const char *szCmdLine, std::vector<std::string> &Args)
    {
    char cSeparator=strchr(szCmdLine,'"') ? '"' : ' ';
    std::string strSegment;
    for (const char *p=szCmdLine; ; p++)
      {
      if (!*p || *p==cSeparator)
        {
        size_t iStart=strSegment.find_first_not_of(" \t");
        if (iStart!=std::string::npos)
          Args.push_back(strSegment.substr(iStart,strSegment.find_last_not_of(" \t")-iStart+1));
        strSegment.clear();
        if (!*p) break;
        continue;
        }
      strSegment+=*p;
      }
    }

  // The 1998 path of a program to the OS form
  std::string OSPath(const std::string &strPath)
    {
    std::string strOS=strPath;
#ifndef _WIN32
    for (char &c : strOS) if (c=='\\') c='/';
#endif
    return strOS;
    }

  // Finds "clonk.c4x" (any case) in the program part of the command line:
  // the end of the program name, or NULL
  const char *FindEngineName(const char *szCmdLine)
    {
    static const char *szName="clonk.c4x";
    size_t iLen=strlen(szName);
    for (const char *p=szCmdLine; *p && *p!='"'; p++)
      if (!SDL_strncasecmp(p,szName,iLen))
        if (!p[iLen] || p[iLen]==' ' || p[iLen]=='\t' || p[iLen]=='"')
          return p+iLen;
    return NULL;
    }

  // Reaps the child; fWait blocks until it has exited
  void ReapProcess(AfxProcess *pProcess, BOOL fWait)
    {
    if (pProcess->fExited) return;
#ifdef _WIN32
    int iStatus=0;
    if (!fWait) return; // 4.07?: no non-blocking check through the CRT
    if (_cwait(&iStatus,(intptr_t)pProcess->Pid,_WAIT_CHILD)==-1) iStatus=0;
    pProcess->fExited=TRUE;
    pProcess->dwExitCode=(DWORD)iStatus;
#else
    int iStatus=0;
    pid_t pid;
    do pid=waitpid((pid_t)pProcess->Pid,&iStatus,fWait ? 0 : WNOHANG);
    while (pid==-1 && errno==EINTR);
    if (pid==0) return; // still running
    pProcess->fExited=TRUE;
    if (pid==-1)
      pProcess->dwExitCode=0; // lost: as if the round failed
    else if (WIFEXITED(iStatus))
      pProcess->dwExitCode=(DWORD)WEXITSTATUS(iStatus);
    else
      // Killed by a signal. 1998: a crashed engine gave an exception code,
      // which is neither 0 nor 2, so the frontend showed nothing.
      pProcess->dwExitCode=0x80+(WIFSIGNALED(iStatus) ? WTERMSIG(iStatus) : 0);
#endif
    printf("CreateProcess: %ld exited with %u\n",pProcess->Pid,(unsigned)pProcess->dwExitCode);
    fflush(stdout);
    }

  std::string MutexPath(const char *szName)
    {
    std::string strPath=PlatformConfigPath();
    strPath+=szName ? szName : "mutex";
    strPath+=".lock";
    return strPath;
    }

  }

BOOL CreateProcess(LPCSTR lpApplicationName, LPSTR lpCommandLine,
                   LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes,
                   BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment,
                   LPCSTR lpCurrentDirectory, LPSTARTUPINFO lpStartupInfo,
                   LPPROCESS_INFORMATION lpProcessInformation)
  {
  if (lpProcessInformation) memset(lpProcessInformation,0,sizeof(PROCESS_INFORMATION));
  const char *szCmdLine=lpCommandLine ? lpCommandLine : "";
  // Program and arguments
  std::string strProgram;
  std::vector<std::string> Args;
  const char *szEngineEnd=lpApplicationName ? NULL : FindEngineName(szCmdLine);
  if (szEngineEnd)
    {
    strProgram=EnginePath();
    SplitEngineCommandLine(szEngineEnd,Args);
    }
  else
    {
    SplitCommandLine(szCmdLine,Args);
    if (lpApplicationName) strProgram=OSPath(lpApplicationName);
    else if (!Args.empty()) { strProgram=OSPath(Args[0]); }
    if (!Args.empty() && !lpApplicationName) Args.erase(Args.begin());
    }
  if (strProgram.empty()) { SetLastError(ERROR_FILE_NOT_FOUND); return FALSE; }
  std::vector<char*> argv;
  argv.push_back((char*)strProgram.c_str());
  for (std::string &strArg : Args) argv.push_back((char*)strArg.c_str());
  argv.push_back(NULL);
  // Start it
  long Pid;
#ifdef _WIN32
  intptr_t hChild=_spawnv(_P_NOWAIT,strProgram.c_str(),argv.data());
  if (hChild==-1)
    {
    fprintf(stderr,"CreateProcess: cannot start %s\n",strProgram.c_str());
    SetLastError(ERROR_FILE_NOT_FOUND);
    return FALSE;
    }
  Pid=(long)hChild;
#else
  pid_t pid;
  int iError=posix_spawn(&pid,strProgram.c_str(),NULL,NULL,argv.data(),environ);
  if (iError)
    {
    fprintf(stderr,"CreateProcess: cannot start %s: %s\n",strProgram.c_str(),strerror(iError));
    SetLastError(ERROR_FILE_NOT_FOUND);
    return FALSE;
    }
  Pid=(long)pid;
#endif
  // Port: the command line goes to the log (stdout)
  printf("CreateProcess: %s\n  ->",szCmdLine);
  for (char *szArg : argv) if (szArg) printf(" [%s]",szArg);
  printf("\n");
  fflush(stdout);
  AfxProcess *pProcess=new AfxProcess;
  pProcess->Pid=Pid;
  pProcess->fExited=FALSE;
  pProcess->dwExitCode=STILL_ACTIVE;
  Processes.insert(pProcess);
  if (lpProcessInformation)
    {
    lpProcessInformation->hProcess=(HANDLE)pProcess;
    lpProcessInformation->hThread=NULL;
    lpProcessInformation->dwProcessId=(DWORD)Pid;
    lpProcessInformation->dwThreadId=0;
    }
  return TRUE;
  }

DWORD WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds)
  {
  // A mutex is always free for its owner (one thread)
  if (GetMutex(hHandle)) return WAIT_OBJECT_0;
  AfxProcess *pProcess=GetProcess(hHandle);
  if (!pProcess) return WAIT_FAILED;
  if (pProcess->fExited) return WAIT_OBJECT_0;
  // The frontend hides its dialog before it waits: let the SDL window
  // follow, as no message loop runs while the engine does
  AfxUpdateMainWindow();
  Uint32 dwStart=SDL_GetTicks();
  for (;;)
    {
    ReapProcess(pProcess,FALSE);
    if (pProcess->fExited) return WAIT_OBJECT_0;
    if (dwMilliseconds!=INFINITE && SDL_GetTicks()-dwStart>=dwMilliseconds) return WAIT_TIMEOUT;
    // Keep the OS from thinking the hidden frontend hangs; the events stay
    // queued for the message loop
    SDL_PumpEvents();
    SDL_Delay(10);
    }
  }

BOOL GetExitCodeProcess(HANDLE hProcess, LPDWORD lpExitCode)
  {
  AfxProcess *pProcess=GetProcess(hProcess);
  if (!pProcess)
    {
    // Win32 leaves *lpExitCode alone; the 1998 code reads it anyway when
    // the engine could not be started, so it gets 0, "the round failed"
    if (lpExitCode) *lpExitCode=0;
    SetLastError(ERROR_INVALID_HANDLE);
    return FALSE;
    }
  ReapProcess(pProcess,FALSE);
  if (lpExitCode) *lpExitCode=pProcess->fExited ? pProcess->dwExitCode : STILL_ACTIVE;
  return TRUE;
  }

HANDLE CreateMutex(LPSECURITY_ATTRIBUTES lpMutexAttributes, BOOL bInitialOwner, LPCSTR lpName)
  {
  AfxMutex *pMutex=new AfxMutex;
  pMutex->Path=MutexPath(lpName);
  SetLastError(ERROR_SUCCESS);
#ifdef _WIN32
  pMutex->fd=-1;
  if (_sopen_s(&pMutex->fd,pMutex->Path.c_str(),_O_CREAT|_O_RDWR|_O_NOINHERIT,_SH_DENYRW,_S_IREAD|_S_IWRITE)!=0)
    { pMutex->fd=-1; SetLastError(ERROR_ALREADY_EXISTS); }
#else
  pMutex->fd=open(pMutex->Path.c_str(),O_CREAT|O_RDWR|O_CLOEXEC,0644);
  if (pMutex->fd!=-1 && flock(pMutex->fd,LOCK_EX|LOCK_NB)!=0)
    { close(pMutex->fd); pMutex->fd=-1; SetLastError(ERROR_ALREADY_EXISTS); }
#endif
  Mutexes.insert(pMutex);
  return (HANDLE)pMutex;
  }

HANDLE OpenMutex(DWORD dwDesiredAccess, BOOL bInheritHandle, LPCSTR lpName)
  {
  std::string strPath=MutexPath(lpName);
  // The mutex exists if another process holds the lock
  BOOL fHeld;
#ifdef _WIN32
  struct _stat st;
  if (_stat(strPath.c_str(),&st)!=0) fHeld=FALSE;
  else
    {
    int fd=-1;
    fHeld=(_sopen_s(&fd,strPath.c_str(),_O_RDWR,_SH_DENYRW,_S_IREAD|_S_IWRITE)!=0);
    if (fd!=-1) _close(fd);
    }
#else
  int fd=open(strPath.c_str(),O_RDWR|O_CLOEXEC);
  if (fd==-1) fHeld=FALSE;
  else
    {
    fHeld=(flock(fd,LOCK_EX|LOCK_NB)!=0);
    close(fd);
    }
#endif
  if (!fHeld) { SetLastError(ERROR_FILE_NOT_FOUND); return NULL; }
  AfxMutex *pMutex=new AfxMutex;
  pMutex->fd=-1;
  pMutex->Path=strPath;
  Mutexes.insert(pMutex);
  return (HANDLE)pMutex;
  }

BOOL ReleaseMutex(HANDLE hMutex)
  {
  return GetMutex(hMutex)!=NULL;
  }

BOOL AfxCloseProcessHandle(HANDLE hObject)
  {
  if (AfxProcess *pProcess=GetProcess(hObject))
    {
    // Closing the handle does not stop the child; reap it if it is done
    ReapProcess(pProcess,FALSE);
    Processes.erase(pProcess);
    delete pProcess;
    return TRUE;
    }
  if (AfxMutex *pMutex=GetMutex(hObject))
    {
    if (pMutex->fd!=-1)
      {
#ifdef _WIN32
      _close(pMutex->fd);
#else
      close(pMutex->fd); // releases the lock
#endif
      }
    Mutexes.erase(pMutex);
    delete pMutex;
    return TRUE;
    }
  return FALSE;
  }
