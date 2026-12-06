/* Port: replaces <Windows.h> and the MSVC-specific headers for the rest of
   the code. Types keep their 1998 Win32 sizes (DWORD and BOOL are 32 bit
   even on 64-bit systems), so binary cores loaded with a plain read have
   the same layout as on disk. */

#pragma once

#include <cstdint>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <ctime>

#ifdef _WIN32
// Port: on Windows (MinGW) the C runtime has its own versions of the MSVC
// names the port implements (_findfirst, _getcwd, _chmod ...). Its headers
// come first, then the port's versions are renamed below, so both exist
// side by side and the code keeps calling the port's. The POSIX calls the
// port uses get small wrappers around the CRT ones.
#include <io.h>
#include <direct.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/utime.h>

inline int mkdir(const char *szPath, int) { return _mkdir(szPath); }
inline char *realpath(const char *szPath, char *szResolved)
  { return _fullpath(szResolved, szPath, 260); }
inline int setenv(const char *szName, const char *szValue, int iOverwrite)
  { return (!iOverwrite && getenv(szName)) ? 0 : _putenv_s(szName, szValue); }
inline struct tm *localtime_r(const time_t *pTime, struct tm *pResult)
  { return localtime_s(pResult, pTime) ? NULL : pResult; }
inline struct tm *gmtime_r(const time_t *pTime, struct tm *pResult)
  { return gmtime_s(pResult, pTime) ? NULL : pResult; }

#undef _finddata_t
#define _finddata_t PortFindData
#define _findfirst PortFindFirst
#define _findnext PortFindNext
#define _findclose PortFindClose
#define _mkdir PortMkdir
#define _rmdir PortRmdir
#define _chdir PortChdir
#define _getcwd PortGetCwd
#define _chmod PortChmod
#define _filelength PortFileLength
#define _utimbuf PortUtimbuf
#define _utime PortUtime
#endif

typedef uint8_t  BYTE;
typedef uint16_t WORD;
typedef uint32_t UINT;
typedef uint32_t DWORD;
typedef int32_t  BOOL;
typedef int32_t  LONG;

#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

// MSVC limits from <stdlib.h>; they size fields inside binary file formats.
#define _MAX_PATH  260
#define _MAX_FNAME 256
#define _MAX_EXT   256

// 1998 time_t was 32 bit; on-disk structures use this type.
typedef int32_t time32_t;

// Windows' directory separator. The data uses backslashes inside paths
// (for example "demos.c4f\melee.c4s"); file functions convert them.
#define DirectorySeparator '/'

// Checks a struct field's offset against the 1998 layout.
#define CHECK_OFFSET(type, field, off) \
	static_assert(offsetof(type, field) == (off), #type "::" #field " offset")
#define CHECK_SIZE(type, size) \
	static_assert(sizeof(type) == (size), "sizeof(" #type ")")
