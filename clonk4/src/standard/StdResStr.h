/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Load strings from the resource string table */

/* 4.07: no extension or unscramble. Port: the strings come from a table
   extracted from C4xLngUS.dll. */

#pragma once

#include <Platform.h>
#include <StdWindows.h>

const int ResStrMaxLen = 500; // 4.07: LoadString buffer size

extern char ResourceString[ResStrMaxLen+1]; // 4.07: 0x44af48
extern HINSTANCE ResourceInstance;          // 4.07: 0x44b140

// 4.07: 0x405c60
void SetStringResource(HINSTANCE hResInst);
// 4.07: 0x405c70
char *LoadResStr(WORD id);
