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

const char *GetWorkingDirectory();
bool SetWorkingDirectory(const char *szPath);
char *GetFilename(const char *path);
void TruncateFilename(char *szPath);
char *GetExtension(const char *fname);
void DefaultExtension(char *szFileName, const char *szExtension);
void AppendBackslash(char *szFileName);
void MakeTempFilename(char *szFileName);
BOOL WildcardMatch(const char *szFName1, const char *szFName2);
BOOL TruncatePath(char *szPath);

int FileAttributes(const char *szFileName);
BOOL FileExists(const char *szFileName, int *lpAttr=NULL);
int FileSize(const char *fname);
int FileTime(const char *fname);
BOOL EraseFile(const char *szFileName);
bool RenameFile(const char *szFileName, const char *szNewFileName);

BOOL CopyDirectory(const char *szSource, const char *szTarget);
BOOL EraseDirectory(const char *szDirName);

BOOL ItemExists(const char *szItemName, int *lpAttr=NULL);
BOOL EraseItem(const char *szItemName);
BOOL CopyItem(const char *szSource, const char *szTarget);

int ForEachFile(const char *szPath, int lAttrib, BOOL (*fnCallback)(const char *));

BOOL ReadFileLine(FILE *fhnd, char *tobuf, int maxlen);
void AdvanceFileLine(FILE *fhnd);
