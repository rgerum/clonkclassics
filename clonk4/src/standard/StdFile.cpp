/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Lots of file helpers */

#include <Standard.h>
#include <StdFile.h>

#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <utime.h>

//---------------------------- Port: Win32 CRT replacements ----------------------------

const char *StdOSPath(const char *szPath, char *sBuffer)
  {
  SCopyL(szPath,sBuffer,StdOSMaxPath-1);
  SReplaceChar(sBuffer,Backslash,'/');
  return sBuffer;
  }

struct StdFindHandle
  {
  DIR *pDir;
  char szDir[StdOSMaxPath];
  char szPattern[_MAX_FNAME+1];
  };

// Case-insensitive match with '*' and '?', like the Win32 file search.
static bool StdFindGlob(const char *szPattern, const char *szName)
  {
  while (*szPattern)
    {
    if (*szPattern=='*')
      {
      while (*szPattern=='*') szPattern++;
      if (!*szPattern) return true;
      for (; *szName; szName++)
        if (StdFindGlob(szPattern,szName)) return true;
      return false;
      }
    if (!*szName) return false;
    if ((*szPattern!='?') && (CharCapital(*szPattern)!=CharCapital(*szName))) return false;
    szPattern++; szName++;
    }
  return !*szName;
  }

static bool StdFindMatch(const char *szPattern, const char *szName)
  {
  if (StdFindGlob(szPattern,szName)) return true;
  // Win32 quirk: "*.*" (and any trailing ".*") also matches names without a dot
  int iLen=SLen(szPattern);
  if ((iLen>=2) && SEqual(szPattern+iLen-2,".*"))
    {
    char szShort[_MAX_FNAME+1]; SCopyL(szPattern,szShort,Min(iLen-2,_MAX_FNAME));
    if (SCharPos('.',szName)<0) return StdFindGlob(szShort,szName);
    }
  return false;
  }

static int StdFindNext(StdFindHandle *pFind, _finddata_t *pFdt)
  {
  struct dirent *pEnt;
  while ((pEnt=readdir(pFind->pDir)))
    {
    if (!StdFindMatch(pFind->szPattern,pEnt->d_name)) continue;
    char szPath[2*StdOSMaxPath+2];
    snprintf(szPath,sizeof(szPath),"%s/%s",pFind->szDir,pEnt->d_name);
    struct stat st;
    ZeroMem(pFdt,sizeof(_finddata_t));
    SCopyL(pEnt->d_name,pFdt->name,_MAX_FNAME);
    if (stat(szPath,&st)==0)
      {
      if (S_ISDIR(st.st_mode)) pFdt->attrib=_A_SUBDIR;
      else { pFdt->attrib=_A_ARCH; pFdt->size=(int32_t)st.st_size; }
      if (!(st.st_mode & S_IWUSR)) pFdt->attrib|=_A_RDONLY;
      pFdt->time_create=pFdt->time_write=(time32_t)st.st_mtime;
      pFdt->time_access=(time32_t)st.st_atime;
      }
    else
      pFdt->attrib=_A_ARCH;
    return 0;
    }
  return -1;
  }

intptr_t _findfirst(const char *szPattern, _finddata_t *pFdt)
  {
  if (!szPattern || !pFdt) return -1;
  char szOSPath[StdOSMaxPath]; StdOSPath(szPattern,szOSPath);
  StdFindHandle *pFind = new StdFindHandle;
  // Split into directory and name pattern
  const char *szSlash=strrchr(szOSPath,'/');
  if (!szSlash) { SCopy(".",pFind->szDir); SCopyL(szOSPath,pFind->szPattern,_MAX_FNAME); }
  else if (szSlash==szOSPath) { SCopy("/",pFind->szDir); SCopyL(szSlash+1,pFind->szPattern,_MAX_FNAME); }
  else { SCopyL(szOSPath,pFind->szDir,(int)(szSlash-szOSPath)); SCopyL(szSlash+1,pFind->szPattern,_MAX_FNAME); }
  if (!pFind->szPattern[0] || !(pFind->pDir=opendir(pFind->szDir)))
    { delete pFind; return -1; }
  if (StdFindNext(pFind,pFdt)!=0)
    { closedir(pFind->pDir); delete pFind; return -1; }
  return (intptr_t) pFind;
  }

int _findnext(intptr_t hFind, _finddata_t *pFdt)
  {
  if (hFind<0) return -1;
  return StdFindNext((StdFindHandle*)hFind,pFdt);
  }

int _findclose(intptr_t hFind)
  {
  if (hFind<0) return -1;
  StdFindHandle *pFind=(StdFindHandle*)hFind;
  closedir(pFind->pDir);
  delete pFind;
  return 0;
  }

// Port: replaces Win32 CopyFile(szSource,szTarget,FALSE), which overwrites
// the target and keeps the file time.
static BOOL StdCopyFile(const char *szSource, const char *szTarget)
  {
  char szOSSource[StdOSMaxPath],szOSTarget[StdOSMaxPath];
  StdOSPath(szSource,szOSSource); StdOSPath(szTarget,szOSTarget);
  FILE *hSource,*hTarget;
  if (!(hSource=fopen(szOSSource,"rb"))) return FALSE;
  if (!(hTarget=fopen(szOSTarget,"wb"))) { fclose(hSource); return FALSE; }
  BYTE buf[4096]; size_t iRead; BOOL fOkay=TRUE;
  while ((iRead=fread(buf,1,sizeof(buf),hSource))>0)
    if (fwrite(buf,1,iRead,hTarget)!=iRead) { fOkay=FALSE; break; }
  if (ferror(hSource)) fOkay=FALSE;
  fclose(hSource);
  if (fclose(hTarget)!=0) fOkay=FALSE;
  struct stat st;
  if (fOkay && (stat(szOSSource,&st)==0))
    { struct utimbuf tftime; tftime.actime=st.st_atime; tftime.modtime=st.st_mtime; utime(szOSTarget,&tftime); }
  return fOkay;
  }

//---------------------------- Some system-dependent stuff --------------------------------------------------------------------------------------------------------

// 4.07: 0x4067b0
const char *GetWorkingDirectory()
  {
  static char buf[StdMaxPath+1];
  // Port: getcwd; the result is converted to 4.07's '\\' form
  if (!getcwd(buf,StdMaxPath)) return NULL;
  SReplaceChar(buf,'/',Backslash);
  return buf;
  }

// 4.07: 0x4067d0
bool SetWorkingDirectory(const char *szPath)
  {
  char szOSPath[StdOSMaxPath];
  return (chdir(StdOSPath(szPath,szOSPath))==0); // Port: _chdir
  }

//--------------------------------- Path & Filename --------------------------------------------------------------------------------------------------------

// Return pointer to position after last backslash.

// 4.07: 0x4067f0
// (4.07 scans backwards from the end and has no NULL check.)
char *GetFilename(const char *szPath)
  {
  int pos;
  for (pos=0; szPath[pos]; pos++);
  while ((pos>0) && (szPath[pos-1]!=Backslash)) pos--;
  return (char*) szPath+pos;
  }

// Cut off the filename, keep the trailing backslash.

// 4.07: 0x406820
// (The name is invented; Planet has no such function.)
void TruncateFilename(char *szPath)
  {
  *GetFilename(szPath)=0;
  }

// Return pointer to last file extension.

// 4.07: 0x406850
char *GetExtension(const char *szFilename)
  {
  int pos, end;
  for (end=0; szFilename[end]; end++);
  pos = end;
  while ((pos>0) && (szFilename[pos-1] != '.') && (szFilename[pos-1] != Backslash)) pos--;
  // Port: 4.07 (like Planet) reads szFilename[-1] when pos is 0; guarded.
  if ((pos>0) && (szFilename[pos-1] == '.')) return (char*) szFilename+pos;
  return (char*) szFilename+end;
  }

// Truncate string before last backslash.

// 4.07: 0x4068a0
BOOL TruncatePath(char *szPath)
  {
  if (!szPath) return FALSE;
  int iBSPos;
  iBSPos=SCharLastPos(Backslash,szPath); if (iBSPos<0) return FALSE;
  szPath[iBSPos]=0;
  return TRUE;
  }

// Append terminating backslash if not present.

// 4.07: 0x4068d0
void AppendBackslash(char *szFilename)
  {
  int i=SLen(szFilename);
  if (i>0) if ((szFilename[i-1]==Backslash)) return;
  SAppend("\\",szFilename);
  }

// Append extension if no extension.

// 4.07: 0x406900
void DefaultExtension(char *szFilename, const char *szExtension)
  {
  if (!(*GetExtension(szFilename)))
    { SAppend(".",szFilename); SAppend(szExtension,szFilename); }
  }

// Enforce indexed extension until item does not exist.

// 4.07: 0x406940
void MakeTempFilename(char *szFilename)
  {
  DefaultExtension(szFilename,"tmp");
  char *fn_ext=GetExtension(szFilename);
  int cnum=-1;
  do
    {
    cnum++;
    sprintf(fn_ext,"%03d",cnum);
    }
  while (FileExists(szFilename) && (cnum<999));
  }

// 4.07: 0x406990
BOOL WildcardMatch(const char *szWildcard, const char *szFilename)
  {

  char tfname1[_MAX_FNAME+1],tfname2[_MAX_FNAME+1];
  char tfext1[10+1],tfext2[10+1];

  SCopyL(GetFilename(szWildcard),tfname1,_MAX_FNAME);
  SCapitalize(tfname1);
  SCopyL(GetExtension(tfname1),tfext1,10);
  *(GetExtension(tfname1))=0;

  SCopyL(GetFilename(szFilename),tfname2,_MAX_FNAME);
  SCapitalize(tfname2);
  SCopyL(GetExtension(tfname2),tfext2,10);
  *(GetExtension(tfname2))=0;

  if (SEqualUntil(tfname1,tfname2,'*') && SEqualUntil(tfext1,tfext2,'*')) return TRUE;

  return FALSE;
  }

//----------------------------------- Files --------------------------------------------------------------------------------------------------------

// 4.07: 0x406ab0
int FileAttributes(const char *szFilename)
  {
  struct _finddata_t fdt; intptr_t shnd;
  if (!szFilename) return 0;
  if ((shnd=_findfirst((char*)szFilename,&fdt))<0) return 0;
  _findclose(shnd);
  return fdt.attrib;
  }

// 4.07: 0x406b00
BOOL FileExists(const char *szFilename, int *lpAttr)
  {
  struct _finddata_t fdt; intptr_t shnd;
  if ((shnd=_findfirst((char*)szFilename,&fdt))<0) return FALSE;
  _findclose(shnd);
  if (lpAttr) *lpAttr=fdt.attrib;
  return TRUE;
  }

// 4.07: 0x406b50
int FileSize(const char *szFilename)
  {
  FILE *fhnd;
  int rval;
  char szOSPath[StdOSMaxPath];
  if (!(fhnd=fopen(StdOSPath(szFilename,szOSPath),"rb"))) return 0;
  // Port: filelength(fileno(fhnd))
  struct stat st;
  rval = (fstat(fileno(fhnd),&st)==0) ? (int)st.st_size : -1;
  fclose(fhnd);
  return rval;
  }

// 4.07: 0x406b90
// (Planet uses _stat.)
int FileTime(const char *szFilename)
  {
  struct _finddata_t fdt; intptr_t shnd;
  if ((shnd=_findfirst((char*)szFilename,&fdt))<0) return 0;
  _findclose(shnd);
  return fdt.time_write;
  }

// 4.07: 0x406bd0
// (Planet clears the read-only flag and calls remove.)
BOOL EraseFile(const char *szFilename)
  {
  char szOSPath[StdOSMaxPath];
  return (unlink(StdOSPath(szFilename,szOSPath))==0); // Port: DeleteFile
  }

// 4.07: 0x406be0
bool RenameFile(const char *szFilename, const char *szNewFileName)
  {
  char szOSPath[StdOSMaxPath],szOSNewPath[StdOSMaxPath];
  if (rename(StdOSPath(szFilename,szOSPath),StdOSPath(szNewFileName,szOSNewPath))<0) return false;
  return true;
  }

//-------------------------------- Directories --------------------------------------------------------------------------------------------------------

// 4.07: 0x406c00
BOOL CopyDirectory(const char *szSource, const char *szTarget)
  {
  // Source check
  if (!szSource || !szTarget) return FALSE;
  if (!(FileAttributes(szSource) & _A_SUBDIR)) return FALSE;

  // Do not process system navigation directories
  if (SEqual(GetFilename(szSource),".")
   || SEqual(GetFilename(szSource),".."))
    return TRUE;

  // Overwrite target
  if (FileExists(szTarget))
    if (!EraseItem(szTarget)) return FALSE;

  // Create target directory
  char szOSPath[StdOSMaxPath];
  if (mkdir(StdOSPath(szTarget,szOSPath),0777)!=0) return FALSE; // Port: _mkdir

  // Copy contents to target directory
  char contents[StdMaxPath+1];
  SCopy(szSource,contents); AppendBackslash(contents);
  SAppend("*.*",contents);
  _finddata_t fdt; intptr_t hfdt;
  BOOL status=TRUE;
  if ( (hfdt=_findfirst(contents,&fdt)) > -1 )
    {
    do
      {
      char itemsource[StdMaxPath+1],itemtarget[StdMaxPath+1];
      SCopy(szSource,itemsource); AppendBackslash(itemsource); SAppend(fdt.name,itemsource);
      SCopy(szTarget,itemtarget); AppendBackslash(itemtarget); SAppend(fdt.name,itemtarget);
      if (!CopyItem(itemsource,itemtarget)) status=FALSE;
      }
    while (_findnext(hfdt,&fdt)==0);
    _findclose(hfdt);
    }

  return status;
  }

// 4.07: 0x406de0
BOOL EraseDirectory(const char *szDirName)
  {
  // Do not process system navigation directories
  if (SEqual(GetFilename(szDirName),".")
   || SEqual(GetFilename(szDirName),".."))
    return TRUE;
  // Get path to directory contents
  char szPath[StdMaxPath+1];
  SCopy(szDirName,szPath); SAppend("\\*.*",szPath);
  // Erase subdirectories
  ForEachFile(szPath,_A_SUBDIR,&EraseDirectory);
  // Erase file contents
  ForEachFile(szPath,_A_ARCH|_A_SYSTEM|_A_HIDDEN|_A_RDONLY,&EraseFile); // 0x27
  // Check working directory
  if (SEqual(szDirName,GetWorkingDirectory()))
    {
    // Will work only if szDirName is full path and correct case!
    SCopy(GetWorkingDirectory(),szPath);
    int lbacks=SCharLastPos(Backslash,szPath);
    if (lbacks>-1)
      { szPath[lbacks]=0; SetWorkingDirectory(szPath); }
    }
  // Remove directory (4.07 does not clear the read-only flag first)
  char szOSPath[StdOSMaxPath];
  return (rmdir(StdOSPath(szDirName,szOSPath))==0); // Port: _rmdir
  }

//--------------------------------- Items --------------------------------------------------------------------------------------------------------

// 4.07: 0x406ef0
BOOL ItemExists(const char *szItemName, int *lpAttr)
	{
	return FileExists(szItemName,lpAttr);
	}

// 4.07: 0x406f10
BOOL EraseItem(const char *szItemName)
  {
  if (FileAttributes(szItemName) & _A_SUBDIR) return EraseDirectory(szItemName);
  return EraseFile(szItemName);
  }

// 4.07: 0x406f40
// (Planet first checks ItemIdentical.)
BOOL CopyItem(const char *szSource, const char *szTarget)
  {
  // Overwrite target
  if (FileExists(szTarget))
		if (!EraseItem(szTarget))
			return FALSE;
  // Copy directory
  if (FileAttributes(szSource) & _A_SUBDIR)
		return CopyDirectory(szSource,szTarget);
  // Copy file
  return StdCopyFile(szSource,szTarget); // Port: CopyFile(szSource,szTarget,FALSE)
  }

//------------------------- Multi File Processing --------------------------------------------------------------------------------------------------------

// 4.07: 0x406f90
int ForEachFile(const char *szPath, int lAttrib, BOOL (*fnCallback)(const char *))
  {
  char szFilename[StdMaxPath+1];
  int iFileCount = 0;
  struct _finddata_t fdt; intptr_t fdthnd;
  if (!szPath || !fnCallback) return 0;
  if ((fdthnd=_findfirst( (char*) szPath, &fdt))<0) return 0;
  do
    {
    if (fdt.attrib & lAttrib)
      {
      SCopy(szPath,szFilename);
      SCopy(fdt.name,GetFilename(szFilename));
      if ((*fnCallback)(szFilename)) iFileCount++;
      }
    }
  while (_findnext(fdthnd,&fdt)==0);
  _findclose(fdthnd);
  return iFileCount;
  }

//------------------------------- Text Files --------------------------------------------------------------------------------------------------------

// Reads the next line from the file. Returns zero if EOF has been encountered.

// 4.07: 0x407060
BOOL ReadFileLine(FILE *fhnd, char *tobuf, int maxlen)
  {
  int cread;
  char inc=0; // Port: 4.07 tests an uninitialized value if maxlen<1
  if (!fhnd || !tobuf) return 0;
  for (cread=0; cread<maxlen; cread++)
    {
    inc=fgetc(fhnd);
		if (inc==0x0D) // Binary text file line feed
			{ fgetc(fhnd); *tobuf=0; return 1; }
		if (inc==0x0A) break; // Text file line feed
    if (!inc || (inc==EOF)) break; // End of file
    *tobuf=inc; tobuf++;
    }
  *tobuf=0;
  if (inc==EOF) return 0;
  return 1;
  }

// 4.07: 0x4070f0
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
