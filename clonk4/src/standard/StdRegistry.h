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
