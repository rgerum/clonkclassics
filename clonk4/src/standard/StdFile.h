/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Lots of file helpers */

/* 4.07 reconstruction. Paths keep their Windows form ('\\' separators) in
   all string handling. They are converted only where a path reaches the
   operating system (see StdOSPath). */

#pragma once

#include <Platform.h>
#include <Standard.h>

#define Backslash '\\'
#define Wildcard '*'

/* File attribute constants for _findfirst() */

#define _A_NORMAL	0x00	/* Normal file - No read/write restrictions */
#define _A_RDONLY	0x01	/* Read only file */
#define _A_HIDDEN	0x02	/* Hidden file */
#define _A_SYSTEM	0x04	/* System file */
#define _A_SUBDIR	0x10	/* Subdirectory */
#define _A_ARCH 	0x20	/* Archive file */

const DWORD _A_ALL = _A_ARCH | _A_HIDDEN | _A_NORMAL | _A_RDONLY | _A_SUBDIR | _A_SYSTEM;
const DWORD _A_ALL_FILES = _A_ALL & ~_A_SUBDIR;

// 4.07 sizes its path buffers (C4Group::FileName, CStdFile::Name, the
// locals in CopyDirectory and C4Group) with 0x200. The name is invented.
const int StdMaxPath = 0x200;

//---------------------------- Port: Win32 CRT replacements ----------------------------

// Port: the MSVC _findfirst/_findnext/_findclose API, implemented with
// opendir/readdir. Name matching follows Windows: case-insensitive, '*'
// and '?' wildcards, and a trailing ".*" also matches names without a
// dot. Directories get _A_SUBDIR, files _A_ARCH (plus _A_RDONLY when not
// writable). The search handle is a pointer cast to intptr_t, so it stays
// positive and -1 still means failure.
struct _finddata_t
  {
  unsigned attrib;
  time32_t time_create; // Port: Unix has no creation time; this is st_mtime
  time32_t time_access;
  time32_t time_write;
  int32_t size;
  char name[_MAX_FNAME+4];
  };

intptr_t _findfirst(const char *szPattern, _finddata_t *pFdt);
int _findnext(intptr_t hFind, _finddata_t *pFdt);
int _findclose(intptr_t hFind);

// Port: converts a 4.07 path to the operating system's form ('\\' to '/')
// into sBuffer (StdOSMaxPath bytes) and returns sBuffer.
const int StdOSMaxPath = 2*StdMaxPath+1;
const char *StdOSPath(const char *szPath, char *sBuffer);

//---------------------------------- 4.07 functions ------------------------------------

const char *GetWorkingDirectory(); // 4.07: 0x4067b0
bool SetWorkingDirectory(const char *szPath); // 4.07: 0x4067d0
char *GetFilename(const char *path); // 4.07: 0x4067f0
void TruncateFilename(char *szPath); // 4.07: 0x406820
char *GetExtension(const char *fname); // 4.07: 0x406850
void DefaultExtension(char *szFileName, const char *szExtension); // 4.07: 0x406900
void AppendBackslash(char *szFileName); // 4.07: 0x4068d0
void MakeTempFilename(char *szFileName); // 4.07: 0x406940
BOOL WildcardMatch(const char *szFName1, const char *szFName2); // 4.07: 0x406990
BOOL TruncatePath(char *szPath); // 4.07: 0x4068a0

int FileAttributes(const char *szFileName); // 4.07: 0x406ab0
BOOL FileExists(const char *szFileName, int *lpAttr=NULL); // 4.07: 0x406b00
int FileSize(const char *fname); // 4.07: 0x406b50
int FileTime(const char *fname); // 4.07: 0x406b90
BOOL EraseFile(const char *szFileName); // 4.07: 0x406bd0
bool RenameFile(const char *szFileName, const char *szNewFileName); // 4.07: 0x406be0

BOOL CopyDirectory(const char *szSource, const char *szTarget); // 4.07: 0x406c00
BOOL EraseDirectory(const char *szDirName); // 4.07: 0x406de0

BOOL ItemExists(const char *szItemName, int *lpAttr=NULL); // 4.07: 0x406ef0
BOOL EraseItem(const char *szItemName); // 4.07: 0x406f10
BOOL CopyItem(const char *szSource, const char *szTarget); // 4.07: 0x406f40

int ForEachFile(const char *szPath, int lAttrib, BOOL (*fnCallback)(const char *)); // 4.07: 0x406f90

BOOL ReadFileLine(FILE *fhnd, char *tobuf, int maxlen); // 4.07: 0x407060
void AdvanceFileLine(FILE *fhnd); // 4.07: 0x4070f0
