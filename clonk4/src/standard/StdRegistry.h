/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Some wrappers for easier access to the Windows registry */

/* 4.07: only these three, all under HKEY_CURRENT_USER. Port: the values go
   to a config file; the key and value names stay the same. */

#pragma once

#include <Platform.h>

// 4.07: 0x408680
BOOL GetRegistryDWord(const char *szSubKey, const char *szValueName, DWORD *lpdwValue);
// 4.07: 0x408710
BOOL GetRegistryString(const char *szSubKey, const char *szValueName, char *sValue, DWORD dwValSize);
// 4.07: 0x408790
BOOL SetRegistryString(const char *szSubKey, const char *szValueName, const char *szValue);

// Port: the registry API of the frontend (src/frontend/afx/registry.cpp)
// on the same config file. szSubKey is a full key path below
// HKEY_CURRENT_USER; value types are REG_SZ (1), REG_BINARY (3) and
// REG_DWORD (4). StdRegQueryValue works like RegQueryValueEx: pData NULL
// gives the size; a buffer that is too small fails with *pfMoreData set.
BOOL StdRegKeyExists(const char *szSubKey); // the key or one of its subkeys
BOOL StdRegCreateKey(const char *szSubKey);
BOOL StdRegQueryValue(const char *szSubKey, const char *szValueName, DWORD *pdwType, BYTE *pData, DWORD *pdwSize, BOOL *pfMoreData);
BOOL StdRegSetValue(const char *szSubKey, const char *szValueName, DWORD dwType, const BYTE *pData, DWORD dwSize);
BOOL StdRegDeleteValue(const char *szSubKey, const char *szValueName);
BOOL StdRegDeleteKey(const char *szSubKey); // with its subkeys (Win95)
BOOL StdRegEnumKey(const char *szSubKey, DWORD dwIndex, char *szName, DWORD dwNameSize);
