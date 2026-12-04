/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Standard helpers, string functions, clock, random numbers and file
   access (replaces STANDARD.CPP and the Borland/DOS runtime calls). */

#include "dl.h"
#include "platform.h"

#include <chrono>
#include <ctime>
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

BYTE LIValidCh(char chr) // Printable by the 3x5 font
  {
  BYTE c=(BYTE) chr;
  if (Inside(c,33,126)) return 1;
  return (c==132) || (c==142) || (c==148) || (c==153) || (c==129) || (c==154);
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

static std::string PrefDir;

const std::string &DLPrefDir(void)
  {
  if (PrefDir.empty())
    {
    char *pth=SDL_GetPrefPath("DynaLogic","Clonk1");
    if (pth) { PrefDir=pth; SDL_free(pth); }
    }
  return PrefDir;
  }

static std::vector<std::string> SearchDirs(void)
  {
  std::vector<std::string> dirs;
  dirs.push_back(DLPrefDir());
  if (const char *env=getenv("CLONK_DATA"))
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
    dirs.push_back(bdir+"../share/clonk1/");   // Unix install
    }
  dirs.push_back("");                          // current directory
  return dirs;
  }

static std::string Lower(std::string str)
  {
  for (char &c : str) if (Inside(c,'A','Z')) c+=32;
  return str;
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
  for (const std::string &dir : SearchDirs())
    for (const std::string &name : { std::string(fname), Lower(fname) })
      if (FILE *file=fopen((dir+name).c_str(),"rb"))
        {
        *fhnd=NewHandle(file);
        return *fhnd>=0;
        }
  return 0;
  }

BYTE DOSCreate(const char *fname, int *fhnd)
  {
  FILE *file=fopen((DLPrefDir()+fname).c_str(),"wb");
  if (!file) return 0;
  *fhnd=NewHandle(file);
  return *fhnd>=0;
  }

void DOSClose(int fhnd)
  {
  if (Inside(fhnd,0,MaxFiles-1) && Files[fhnd]) { fclose(Files[fhnd]); Files[fhnd]=nullptr; }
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
