/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Clonk 3.0 Radikal Source Code */

/* This is purely nostalgic. Use at your own risk. No support. */

// RedWolf Design STANDARD FILE ACCESS Library

// Version: 1.0 May 1996 (DOSFileAccess,BFIO,PathFunctions,FileSearch)


#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

#include "standard.h"
#include "stdfile.h"

//------------------------- Path & General Functions --------------------------------

void EnforceExtension(char *fname, char *xtn) // Period is to be part of xtn
  {
  while (*fname && (*fname!=46)) fname++;
  SCopy(xtn,fname,4);
  }

void AddExtension(char *fname, char *xtn)
  {
  char *sptr=fname; BYTE perds=0;
  while (*sptr) { if (*sptr=='.') perds++; sptr++; }
  if (!perds) EnforceExtension(fname,xtn);
  }

void GetRunningPath(char *pth) // Returned path never ends on a backslash
  {
  std::error_code ec;
  std::string cwd=std::filesystem::current_path(ec).string();
  if (ec) { pth[0]=0; return; }
  if ((cwd.size()>1) && ((cwd.back()=='/') || (cwd.back()=='\\'))) cwd.pop_back();
  SCopy((char*)cwd.c_str(),pth,255);
  }

BYTE DeleteFile(char *fname)
  {
  char path[1024];
  if (!CompatResolvePath(fname,path,sizeof(path))) return 1;
  if (remove(path)!=0) return 2;
  return 0;
  } // 0 NoError  1 NotFound  2 AccessDenied

BYTE FloppyProtected(int drive)
  {
  return 2;
  } // 0 Protected  1 NotProtected  2 Error  3 InsufMem

BYTE PathProtected(char *path)
  {
  return 0;
  }

//--------------------------- DOS File Access --------------------------------

// DOS file handles are emulated with a small table of C streams.

const int MaxDOSHandles=16;
static FILE *DOSHandles[MaxDOSHandles];

static BYTE DOSOpenMode(char *fname, int *fhnd, const char *mode)
  {
  int cnt;
  for (cnt=0; cnt<MaxDOSHandles; cnt++) if (!DOSHandles[cnt]) break;
  if (cnt==MaxDOSHandles) return 0;
  if (!(DOSHandles[cnt]=fopen(fname,mode))) return 0;
  *fhnd=cnt;
  return 1;
  }

BYTE DOSOpen(char *fname, int *fhnd)
  {
  return DOSOpenMode(fname,fhnd,"rb");
  }

BYTE DOSCreate(char *fname, int *fhnd)
  {
  return DOSOpenMode(fname,fhnd,"wb");
  }

void DOSClose(int fhnd)
  {
  if (!Inside(fhnd,0,MaxDOSHandles-1) || !DOSHandles[fhnd]) return;
  fclose(DOSHandles[fhnd]);
  DOSHandles[fhnd]=NULL;
  }

static long DOSReadSome(int fhnd, void *fbuf, DWRD fbtr)
  {
  if (!Inside(fhnd,0,MaxDOSHandles-1) || !DOSHandles[fhnd]) return -1;
  size_t got=fread(fbuf,1,fbtr,DOSHandles[fhnd]);
  if ((got<fbtr) && ferror(DOSHandles[fhnd])) return -1;
  return (long)got;
  }

BYTE DOSRead(int fhnd, void *fbuf, DWRD fbtr)
  {
  return (DOSReadSome(fhnd,fbuf,fbtr)==(long)fbtr);
  }

BYTE DOSWrite(int fhnd, void *fbuf, DWRD fbtw)
  {
  if (!Inside(fhnd,0,MaxDOSHandles-1) || !DOSHandles[fhnd]) return 0;
  return (fwrite(fbuf,1,fbtw,DOSHandles[fhnd])==fbtw);
  }

static long DOSFileLength(int fhnd)
  {
  if (!Inside(fhnd,0,MaxDOSHandles-1) || !DOSHandles[fhnd]) return -1;
  FILE *fh=DOSHandles[fhnd];
  long pos=ftell(fh);
  if (fseek(fh,0,SEEK_END)!=0) return -1;
  long len=ftell(fh);
  fseek(fh,pos,SEEK_SET);
  return len;
  }

//------------------------- GROUP file definitions ---------------------------

#pragma pack(push,1)
struct GROUPHEAD { char head[26]; int16_t entrynum; };
struct INDEXENTRY { char fname[13]; DWRD size,offset; };
#pragma pack(pop)

//-------------------- Buffered Binary File Input/Output ------------------------------

// Version 1.0  March 1996 (BFI)
//         1.1    May 1996 (BFO)
//         1.2   June 1996 (Multiple file access, GROUP file access)

//  1 Insufficient memory
//  2 File not found
//  3 File reading error
//  4 End of file
//  5 Cannot create file
//  6 File writing error
//  7 Buffer overload safety
//  8 BFI/O already active
//  9 BFI/O not active yet
// 10 Group file error
// 11 File not in group file

int BFIHandle=-1;
BYTE *BFIBuffer;
WORD BFIBufSize,BFIBufPtr,BFIBufLoad;
long BFICFLen;

BYTE DeInitBFI(void)
  {
  if (BFIHandle==-1) return 9;
  delete [] BFIBuffer;
  DOSClose(BFIHandle);
  BFIHandle=-1;
  return 0;
  }

BYTE InitBFI(char *fname, WORD bufsize)
  {
  int fnpipe,cnt;
  long offread;
  GROUPHEAD GHead;
  INDEXENTRY CEntry,FEntry;
  char gfname[256];
  // Check for BFI activity
  if (BFIHandle!=-1) return 8;
  // Allocate buffer memory
  for (BFIBufSize=bufsize; (BFIBufSize>=100) && !(BFIBuffer=new BYTE [BFIBufSize]); BFIBufSize/=2);
  if (BFIBufSize<100) return 1;

  if ((fnpipe=SCharPos('|',fname))==-1) // Regular file
    {
    // Open file
    if (!DOSOpen(fname,&BFIHandle))
      { delete [] BFIBuffer; BFIHandle=-1; return 2; }
    // Set CFLen
    BFICFLen=DOSFileLength(BFIHandle);
    if (BFICFLen==-1) { DeInitBFI(); return 3; }
    }
  else // GROUP file
    {
    // Open group file
    SCopy(fname,gfname,fnpipe);
    if (!DOSOpen(gfname,&BFIHandle))
      { delete [] BFIBuffer; BFIHandle=-1; return 2; }
    // Read group file header
    if (!DOSRead(BFIHandle,&GHead,sizeof(GROUPHEAD))) { DeInitBFI(); return 3; }
    if (!SEqual(GHead.head,"RedWolf Design GROUP")) { DeInitBFI(); return 10; }
    // Search for correct index entry
    FEntry.size=0;
    for (cnt=0; cnt<GHead.entrynum; cnt++)
      {
      if (!DOSRead(BFIHandle,&CEntry,sizeof(INDEXENTRY))) { DeInitBFI(); return 3; }
      if (SEqual(CEntry.fname,fname+fnpipe+1)) FEntry=CEntry;
      }
    if (FEntry.size==0) { DeInitBFI(); return 11; }
    // Read to offset (using BFIBuffer)
    for (offread=FEntry.offset; offread>0; offread-=BFIBufSize)
      if (!DOSRead(BFIHandle,BFIBuffer,Min(offread,BFIBufSize)))
	{ DeInitBFI(); return 3; }
    // Set CFLen
    BFICFLen=FEntry.size;
    }

  // Reset reading pointers
  BFIBufLoad=0; BFIBufPtr=0;
  return 0;
  }

BYTE GetBFI(void *vtbuf, DWRD size)
  {
  DWRD transfer;
  BYTE *tbuf=(BYTE*)vtbuf;
  if (BFIHandle==-1) return 9;
  while (size>0)
    if (BFIBufPtr<BFIBufLoad) // Transfer buffer
      {
      transfer=Min(BFIBufLoad-BFIBufPtr,size);
      MemCopy(BFIBuffer+BFIBufPtr,tbuf,transfer);
      BFIBufPtr+=transfer;
      tbuf+=transfer;
      size-=transfer;
      }
    else // Load to buffer
      {
      long got=DOSReadSome(BFIHandle,BFIBuffer,BFIBufSize);
      if (got<0)
	{ DeInitBFI(); return 3; }
      BFIBufLoad=(WORD)got;
      if (BFIBufLoad==0)
	{ DeInitBFI(); return 4; }
      BFIBufPtr=0;
      }
  return 0;
  }

DWRD BFIFileLength(void)
  {
  return BFICFLen;
  }

int BFOHandle=-1;
BYTE *BFOBuffer;
WORD BFOBufSize,BFOBufLoad;

BYTE InitBFO(char *fname, WORD bufsize)
  {
  if (BFOHandle!=-1) return 8;
  // Allocate buffer memory
  for (BFOBufSize=bufsize; (BFOBufSize>=100) && !(BFOBuffer=new BYTE [BFOBufSize]); BFOBufSize/=2);
  if (BFOBufSize<100) return 1;
  // Create file
  if (!DOSCreate(fname,&BFOHandle))
    { delete [] BFOBuffer; return 5; }
  // Reset reading pointers
  BFOBufLoad=0;
  return 0;
  }

BYTE DeInitBFO(void)
  {
  BYTE rval=0;
  if (BFOHandle==-1) return 9;
  if (!DOSWrite(BFOHandle,BFOBuffer,BFOBufLoad)) rval=6;
  DOSClose(BFOHandle);
  delete [] BFOBuffer;
  BFOHandle=-1;
  return rval;
  }

BYTE PutBFO(const void *vtbuf, DWRD size)
  {
  DWRD transfer;
  const BYTE *fbuf=(const BYTE*) vtbuf;
  if (BFOHandle==-1) return 9;
  while (size>0)
    if (BFOBufLoad<BFOBufSize) // Transfer to buffer
      {
      transfer=Min(BFOBufSize-BFOBufLoad,size);
      MemCopy(fbuf,BFOBuffer+BFOBufLoad,transfer);
      BFOBufLoad+=transfer;
      fbuf+=transfer;
      size-=transfer;
      }
    else // Save buffer to disk
      {
      if (BFOBufLoad>BFOBufSize)
	{ BFOBufLoad=BFOBufSize; DeInitBFO(); return 7; }
      if (!DOSWrite(BFOHandle,BFOBuffer,BFOBufLoad))
	{ DeInitBFO(); return 6; }
      BFOBufLoad=0;
      }
  return 0;
  }

//---------------------------- File Search ----------------------------------

// DOS wildcard search (INT 21h 4Eh/4Fh) over the host file system. Names
// are matched without regard to case and reported in upper case like DOS.

static std::vector<std::string> SearchResults;
static size_t SearchPos;

static BYTE WildMatch(const char *pat, const char *name)
  {
  // DOS semantics: '*' matches the rest of the name or extension part.
  const char *pdot=strrchr(pat,'.'), *ndot=strrchr(name,'.');
  std::string pbase=pdot ? std::string(pat,pdot-pat) : std::string(pat);
  std::string pext=pdot ? std::string(pdot+1) : std::string("");
  std::string nbase=ndot ? std::string(name,ndot-name) : std::string(name);
  std::string next=ndot ? std::string(ndot+1) : std::string("");
  if (!pdot && (pbase=="*")) pext="*";
  auto part=[](const std::string &p, const std::string &n)
    {
    size_t i;
    for (i=0; i<p.size(); i++)
      {
      if (p[i]=='*') return true;
      if (i>=n.size()) return false;
      if ((p[i]!='?') && (toupper((unsigned char)p[i])!=toupper((unsigned char)n[i]))) return false;
      }
    return i==n.size();
    };
  return part(pbase,nbase) && part(pext,next);
  }

BYTE InitFileSearch(char *path)
  {
  char hostdir[1024];
  std::string dpath(path),dir,pat;
  for (char &c : dpath) if (c=='\\') c='/';
  size_t slash=dpath.rfind('/');
  if (slash==std::string::npos) { dir="."; pat=dpath; }
  else { dir=dpath.substr(0,slash+1); pat=dpath.substr(slash+1); }
  SearchResults.clear(); SearchPos=0;
  if (!CompatResolvePath(dir.c_str(),hostdir,sizeof(hostdir))) return 0;
  std::error_code ec;
  for (auto it=std::filesystem::directory_iterator(hostdir,ec); !ec && it!=std::filesystem::directory_iterator(); it.increment(ec))
    {
    std::string name=it->path().filename().string();
    if (name.size()>12) continue; // DOS 8.3 names only
    if (WildMatch(pat.c_str(),name.c_str()))
      {
      for (char &c : name) c=toupper((unsigned char)c);
      SearchResults.push_back(name);
      }
    }
  std::sort(SearchResults.begin(),SearchResults.end());
  return !SearchResults.empty();
  }

BYTE SearchNextFile(char *nameto)
  {
  if (SearchPos>=SearchResults.size())
    { if (nameto) nameto[0]=0; return 0; }
  if (nameto) SCopy((char*)SearchResults[SearchPos].c_str(),nameto,12);
  SearchPos++;
  return 1;
  }

BYTE GetFileInfo(char *fname, WORD *time, WORD *date, DWRD *size)
  {
  char path[1024];
  if (!CompatResolvePath(fname,path,sizeof(path))) return 0;
  std::error_code ec;
  auto fsize=std::filesystem::file_size(path,ec);
  if (ec) return 0;
  *size=(DWRD)fsize;
  *time=0; *date=0;
  return 1;
  }

//---------------------------- Text File Handling ---------------------------

BYTE LocateInFile(FILE *file, BYTE *index, BYTE wrap)
  {
  int fchr,needok,idxcnt=0,loops=0;        // Locates file pointer to
  long lpos;                               // end of located string
  BYTE exok=0;
  needok=SLen(index);
  if (!file) return 0;
  do
    {
    fchr=fgetc(file);
    if (fchr==EOF)
      if (wrap) { rewind(file); fchr=fgetc(file); loops++; if (loops>=2) exok=2; }
      else return 0;
    if (fchr==index[idxcnt])
      { idxcnt++; if (idxcnt==needok) exok=1; }
    else
      idxcnt=0;
    }
  while (!exok);
  if (exok==1) return 1;
  return 0;
  }

BYTE ReadFileLine(FILE *fhnd, char *tobuf, int maxlen) // Reads mxlen string
  {			  			       // or till EOL to buf
  int cread;
  if (!fhnd) return 0;
  for (cread=0; cread<maxlen; cread++)
    {
    *tobuf=fgetc(fhnd);
    if (!(*tobuf) || (*tobuf==EOF) || (*tobuf==0x0A)) break;
    tobuf++;
    }
  *tobuf=0;
  if (cread==0) return 0;
  return 1;
  }

BYTE ReadFileInfoLine(FILE *fhnd, BYTE *info, BYTE *tbuf, int maxlen)
  {
  if (!LocateInFile(fhnd,info)) return 0;
  if (!ReadFileLine(fhnd,tbuf,maxlen)) return 0;
  return 1;
  }

void AdvanceFileLine(FILE *fhnd)
  {
  int cread,loops=0;
  if (!fhnd) return;
  do
    {
    cread=fgetc(fhnd);
    if (cread==EOF) { rewind(fhnd); loops++; }
    }
  while ((cread!=0x0A) && (loops<2));
  }

DWRD ReadFileUntil(FILE *fhnd, char *tbuf, char smark, int maxlen)
  {
  DWRD rcnt=0;
  int cread;
  while (maxlen>0)
    {
    cread=fgetc(fhnd);
    if ((cread==smark) || (cread==EOF)) break;
    *tbuf=cread; tbuf++;
    maxlen--;
    rcnt++;
    }
  *tbuf=0;
  return rcnt;
  }