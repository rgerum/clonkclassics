/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard helpers, string functions, clock, random numbers, file access
   and starting programs (replaces STANDARD.CPP and the Borland/DOS
   runtime calls). */

#include "dl.h"
#include "platform.h"

#include <algorithm>
#include <chrono>
#include <cctype>
#include <ctime>
#include <filesystem>
#include <string>
#include <vector>

#include <SDL.h>

//------------------------- Standard Functions -------------------------------

BYTE Inside(long ival, long lbound, long rbound)
  {
  return (ival>=lbound) && (ival<=rbound);
  }

long BoundBy(long bval, long lbound, long rbound)
  {
  if (bval<lbound) return lbound;
  if (bval>rbound) return rbound;
  return bval;
  }

void Swap(int &int1, int &int2)
  {
  int temp=int2; int2=int1; int1=temp;
  }

long Max(long val1, long val2) { return (val1>val2) ? val1 : val2; }
long Min(long val1, long val2) { return (val1<val2) ? val1 : val2; }
long Abs(long val) { return (val<0) ? -val : val; }

int Sign(int val)
  {
  if (val<0) return -1;
  if (val>0) return +1;
  return 0;
  }

void Toggle(BYTE &tbyte)
  {
  tbyte=!tbyte;
  }

void FillMem(BYTE *bptr, DWRD cnt, BYTE val) { memset(bptr,val,cnt); }
void ZeroMem(BYTE *bptr, DWRD cnt) { memset(bptr,0,cnt); }
void MemCopy(const BYTE *fptr, BYTE *tptr, DWRD cnt) { memmove(tptr,fptr,cnt); }

//---------------------------- String Functions ------------------------------

const int MaxSLen=500;

int DLSLen(const char *sptr)
  {
  int slen=0;
  if (!sptr) return 0;
  while ((slen<MaxSLen) && sptr[slen]) slen++;
  return slen;
  }

void DLSCopy(const char *src, char *trg, int maxn)
  {
  int cnt;
  for (cnt=0; src[cnt] && (cnt<maxn); cnt++) trg[cnt]=src[cnt];
  trg[cnt]=0;
  }

void DLSCopyB(const char *src, char *trg, int maxn) // overlapping copy
  {
  char cbuf[MaxSLen+1];
  DLSCopy(src,cbuf,Min(maxn,MaxSLen));
  DLSCopy(cbuf,trg,maxn);
  }

BYTE DLSEqual(const char *str1, const char *str2) // str2 is a prefix of str1
  {
  int cnt;
  for (cnt=0; str2[cnt] && (cnt<MaxSLen); cnt++)
    if (str1[cnt]!=str2[cnt]) return 0;
  return 1;
  }

void Capitalize(char *str)
  {
  for (; str && *str; str++)
    if (Inside(*str,'a','z')) *str-=32;
  }

//--------------------------------- Clock ------------------------------------

BYTE RTCTime(BYTE address)
  {
  static const auto start=std::chrono::steady_clock::now();
  long secs=(long) std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now()-start).count();
  switch (address)
    {
    case 0x00: return secs%60;
    case 0x02: return (secs/60)%60;
    case 0x04: return (secs/3600)%24;
    }
  return 0;
  }

//---------------------------- Random Numbers --------------------------------

static DWRD RandSeed=1;

static int BorlandRand(void) // same linear congruential generator as Borland C++
  {
  RandSeed=RandSeed*22695477u+1u;
  return (RandSeed>>16) & 0x7FFF;
  }

int dl_random(int num)
  {
  return (int) (((long long) BorlandRand()*num)/32768);
  }

void randomize(void)
  {
  RandSeed=(DWRD) time(nullptr);
  }

//-------------------------------- Files -------------------------------------

// The DOS game lived in one directory that held the program, the data, the
// configuration, scenarios and savegames. Here that directory is virtual:
// files are looked up by name (ignoring case) in the per-user directory
// and then in the data directories, and new files go to the per-user
// directory.

namespace fs=std::filesystem;

static std::string PrefDir;

const std::string &DLPrefDir(void)
  {
  if (PrefDir.empty())
    {
    char *pth=SDL_GetPrefPath("RedWolf Design","ClonkAPE");
    if (pth) { PrefDir=pth; SDL_free(pth); }
    }
  return PrefDir;
  }

static std::vector<std::string> SearchDirs(void)
  {
  std::vector<std::string> dirs;
  dirs.push_back(DLPrefDir());
  if (const char *env=getenv("CLONKAPE_DATA"))
    {
    std::string dir=env;
    if (!dir.empty() && (dir.back()!='/') && (dir.back()!='\\')) dir+='/';
    dirs.push_back(dir);
    }
  if (char *base=SDL_GetBasePath())
    {
    std::string bdir=base; SDL_free(base);
    dirs.push_back(bdir);
    dirs.push_back(bdir+"data/");
    dirs.push_back(bdir+"../Resources/");      // macOS application bundle
    dirs.push_back(bdir+"../share/clonkape/");   // Unix install
    }
  dirs.push_back("./");                        // current directory
  return dirs;
  }

static std::string Upper(std::string str)
  {
  for (char &c : str) if (Inside(c,'a','z')) c-=32;
  return str;
  }

// The file name part of a DOS path ("C:\GAMES\EUROPA.SCN" -> "EUROPA.SCN").
std::string DLBaseName(const char *path)
  {
  const char *name=path;
  for (const char *cp=path; *cp; cp++)
    if ((*cp=='\\') || (*cp=='/') || (*cp==':')) name=cp+1;
  return name;
  }

// DOS wildcard match, case insensitive ("*.SCN", "DEBAKEL?.SCN").
static bool WildMatch(const char *pat, const char *str)
  {
  for (; *pat; pat++, str++)
    {
    if (*pat=='*')
      {
      for (; ; str++) { if (WildMatch(pat+1,str)) return true; if (!*str) return false; }
      }
    if (!*str) return false;
    if ((*pat!='?') && (toupper((BYTE) *pat)!=toupper((BYTE) *str))) return false;
    }
  return !*str;
  }

std::vector<std::string> DLListFiles(const char *pattern)
  {
  std::vector<std::string> names;
  std::string pat=DLBaseName(pattern);
  if (pat.empty()) pat="*.*";
  if (pat=="*.*") pat="*";
  std::error_code ec;
  for (const std::string &dir : SearchDirs())
    for (fs::directory_iterator it(dir,ec), end; !ec && (it!=end); it.increment(ec))
      {
      if (!it->is_regular_file(ec)) continue;
      std::string name=it->path().filename().string();
      if ((name.size()>12) || !WildMatch(pat.c_str(),name.c_str())) continue; // DOS 8.3 names only
      name=Upper(name);
      if (std::find(names.begin(),names.end(),name)==names.end()) names.push_back(name);
      }
  std::sort(names.begin(),names.end());
  return names;
  }

static std::string FindFile(const std::string &dir, const std::string &name)
  {
  std::error_code ec;
  if (fs::is_regular_file(dir+name,ec)) return dir+name;
  for (fs::directory_iterator it(dir,ec), end; !ec && (it!=end); it.increment(ec))
    if (Upper(it->path().filename().string())==Upper(name) && it->is_regular_file(ec))
      return it->path().string();
  return "";
  }

static const int MaxFiles=16;
static FILE *Files[MaxFiles];

static int NewHandle(FILE *file)
  {
  for (int cnt=0; cnt<MaxFiles; cnt++)
    if (!Files[cnt]) { Files[cnt]=file; return cnt; }
  fclose(file);
  return -1;
  }

BYTE DOSOpen(const char *fname, int *fhnd)
  {
  std::string name=DLBaseName(fname);
  if (name.empty()) return 0;
  for (const std::string &dir : SearchDirs())
    {
    std::string path=FindFile(dir,name);
    if (path.empty()) continue;
    if (FILE *file=fopen(path.c_str(),"rb"))
      {
      *fhnd=NewHandle(file);
      return *fhnd>=0;
      }
    }
  return 0;
  }

BYTE DOSCreate(const char *fname, int *fhnd)
  {
  std::string name=Upper(DLBaseName(fname));
  if (name.empty()) return 0;
  std::string path=FindFile(DLPrefDir(),name); // replace an existing file whatever its case
  FILE *file=fopen((path.empty() ? DLPrefDir()+name : path).c_str(),"wb");
  if (!file) return 0;
  *fhnd=NewHandle(file);
  return *fhnd>=0;
  }

void DOSClose(int fhnd)
  {
  if (Inside(fhnd,0,MaxFiles-1) && Files[fhnd]) { fclose(Files[fhnd]); Files[fhnd]=nullptr; }
  }

FILE *DLFileOf(int fhnd)
  {
  if (!Inside(fhnd,0,MaxFiles-1)) return nullptr;
  return Files[fhnd];
  }

unsigned DOSReadMax(int fhnd, void *fbuf, unsigned fbtr)
  {
  if (!Inside(fhnd,0,MaxFiles-1) || !Files[fhnd]) return 0;
  return (unsigned) fread(fbuf,1,fbtr,Files[fhnd]);
  }

BYTE DOSRead(int fhnd, void *fbuf, unsigned fbtr)
  {
  return DOSReadMax(fhnd,fbuf,fbtr)==fbtr;
  }

BYTE DOSWrite(int fhnd, const void *fbuf, unsigned fbtw)
  {
  if (!Inside(fhnd,0,MaxFiles-1) || !Files[fhnd]) return 0;
  return fwrite(fbuf,1,fbtw,Files[fhnd])==fbtw;
  }

//------------------------------- Programs -----------------------------------

#ifdef _WIN32
#include <process.h>
#else
#include <spawn.h>
extern char **environ;
#endif

BYTE DLRunProgram(const char *name)
  {
  std::string path=name;
  if (char *base=SDL_GetBasePath()) { path=std::string(base)+name; SDL_free(base); }
#ifdef _WIN32
  path+=".exe";
  return _spawnl(_P_NOWAIT,path.c_str(),path.c_str(),(const char*) nullptr)!=-1;
#else
  pid_t pid;
  char *argv[]={(char*) path.c_str(),nullptr};
  return posix_spawn(&pid,path.c_str(),nullptr,nullptr,argv,environ)==0;
#endif
  }
