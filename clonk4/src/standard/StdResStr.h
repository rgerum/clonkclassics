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

// Port: LoadLibrary/FreeLibrary for resource modules (Clonk.c4x, the
// language DLLs). The handle holds the module's RT_STRING table; NULL if
// the file cannot be read or has no resources.
HINSTANCE LoadResourceModule(const char *szFilename);
void FreeResourceModule(HINSTANCE hModule);

// Port: FindResource/LoadResource/LockResource/SizeofResource for the
// frontend (src/frontend/afx): the data of resource szName of type szType
// in a module from LoadResourceModule. Each of szName and szType is an
// integer id in the MAKEINTRESOURCE form ((const char*)(uintptr_t)id) or a
// name compared without case ("WAVE"). The first language entry is taken.
// NULL if there is none; *pdwSize gets the size. The data stays valid
// until FreeResourceModule. LoadResourceModule keeps every resource.
const BYTE *StdFindResource(HINSTANCE hModule, const char *szName, const char *szType, DWORD *pdwSize);

// Port: LoadStringA for a module from LoadResourceModule: copies string
// uID (Windows-1252) into lpBuffer, at most nBufferMax-1 characters, and
// returns the number copied (0 and an empty string if there is none).
int StdLoadString(HINSTANCE hInstance, unsigned uID, char *lpBuffer, int nBufferMax);

// Port: for the frontend's GetProcAddress on the language DLLs (their
// GetLangName/GetVersion exports): the virtual address of an exported
// function (0 if none), and reading the module's image at a virtual
// address (returns the number of bytes read).
DWORD StdFindExport(HINSTANCE hModule, const char *szName);
DWORD StdReadModuleMemory(HINSTANCE hModule, DWORD dwVA, void *pBuffer, DWORD dwSize);
