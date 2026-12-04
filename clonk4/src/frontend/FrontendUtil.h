/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* Free helper functions of the frontend (0x41b362-0x41bf49 and a few more):
   resources, strings, paths, file dialogs, value scaling.

   4.07: the path helpers take and return CStrings and use '\\' as the
   separator. FileExists and GetExtension share their names with the
   Standard library's (StdFile.h: FileExists(const char*, int*=NULL),
   char *GetExtension(const char*)); the frontend's take a CString by value,
   so a CString argument selects these and a char* the Standard library's.
   BoundBy (0x41beb9) is the out-of-line copy of Standard.h's inline BoundBy.
   AfxGetApp (0x41be46), CBitmap::LoadBitmap (0x41bfb6), CString::operator
   LPCTSTR (0x410182) and CFileDialog::~CFileDialog (0x41bd72, CString
   m_strFilter at +0xac) are MFC inlines emitted in the app module; 0x41be4f
   is an exception-unwind ~CString helper. CObject::Dump (0x401670) is the
   empty release CObject::Dump ("ret 4", slot 4), COMDAT-folded with other
   empty one-argument virtuals. */

#pragma once

#include "stdafx.h"

//------------------------------------ Resources ----------------------------------

// 256-entry LOGPALETTE from the colour table of an RT_BITMAP in the language DLL
// (theApp.m_Palette from bitmap 0x71)
void LoadPaletteResource(UINT nBitmapID, CPalette *pPalette); // 4.07: 0x41b362
// CBitmap::LoadBitmap, Create(cx, cy, ILC_COLOR|ILC_MASK), ImageList_AddMasked magenta
void LoadImageListResource(UINT nBitmapID, CImageList *pImageList, int cx, int cy); // 4.07: 0x41b3f3
// GetDeviceCaps(GetDC(NULL), BITSPIXEL); InitInstance warns below 15
int GetScreenBitsPerPixel(); // 4.07: 0x41b473
// comctl32 DllGetVersion: major*100+minor (400 if missing). Port: 471
int GetComCtlVersion(); // 4.07: 0x41bf49

// ImageList_Draw(iImage) at the top-left of pCtrl, in its parent's client
// coordinates (icons of CGameRulesPage::OnPaint)
BOOL DrawImageListIcon(CImageList *pImageList, CDC *pDC, CWnd *pCtrl, int iImage); // 4.07: 0x41b498 (unnamed in the TSV)

//------------------------------------- Strings -----------------------------------

// CString s; s.LoadString(nID) (from the language DLL)
CString LoadResString(UINT nID); // 4.07: 0x41b511
// LoadString into a static 256-byte buffer (0x472b30)
char *LoadResStringStatic(UINT nID); // 4.07: 0x41b566
// LoadResString(nID) unscrambled with strKey (caption suffix, master-code text)
CString DescrambleResString(UINT nID, CString strKey); // 4.07: 0x41b589
// Vigenere cipher over 0x20..0x7e (ScrambleChar per character), default key "+$-)&*#+,!"
CString ScrambleString(CString strText, CString strKey); // 4.07: 0x41b5f2
CString UnscrambleString(CString strText, CString strKey); // 4.07: 0x41b6ae
int ScrambleChar(char cChar, char cKey); // 4.07: 0x41b76a (c + (k-0x20), wrapped to 0x20..0x7e)
int UnscrambleChar(char cChar, char cKey); // 4.07: 0x41b783
// Hours + CTimeSpan::Format(":%M:%S")
CString TimeString(int iSeconds); // 4.07: 0x41b79c

// 4.07: these three are __thiscall on a CString (the CString is ECX), as if
// members of a CString helper class; MFC 4.2's CString has no such members.
// Removes nCount characters at nIndex (MFC 6's CString::Delete); used by MakeValidFileName
CString &StrDelete(CString &rString, int nIndex, int nCount); // 4.07: 0x4197d7 (unnamed in the TSV)
// The iIndex-th part of rString between strSeparator (CFolderInfo::Load, per-language titles)
CString StrGetSegment(const CString &rString, CString strSeparator, int iIndex); // 4.07: 0x419839 (unnamed in the TSV)
// Number of parts of rString separated by szSeparator (1 if none)
int StrSegmentCount(const CString &rString, LPCTSTR szSeparator); // 4.07: 0x4198e0 (unnamed in the TSV)

//-------------------------------------- Paths ------------------------------------

// Removes \"/:*?<>| (string 0x469758), trims; an empty name becomes a default name string
void MakeValidFileName(CString &rstrName); // 4.07: 0x41b854
CString GetFileName(CString strPath); // 4.07: 0x41b946 (part after the last '\\')
CString GetPath(CString strPath); // 4.07: 0x41b9a7 (part before the last '\\', "" if none)
CString AddBackslash(CString strPath); // 4.07: 0x41ba09 (unless it ends with one)
// Port: Win32's commdlg GetFileTitle is not declared by the mini MFC, so the name is free.
CString GetFileTitle(CString strPath); // 4.07: 0x41ba91 (name without directory and extension)
CString GetExtension(CString strPath); // 4.07: 0x41bb36 (part after the last '.')
BOOL FileExists(CString strFilename); // 4.07: 0x41bb98 (CFileFind::FindFile)
// Creates and deletes strDir+"~WriteTest.tmp" (57496)
BOOL IsDirWritable(CString strDir); // 4.07: 0x41bbf2

//---------------------------------- File dialogs ---------------------------------

// CFileDialog(TRUE, NULL, NULL, OFN_HIDEREADONLY|OFN_PATHMUSTEXIST|OFN_FILEMUSTEXIST,
// strFilter); DoModal == IDOK ? GetPathName() : ""
CString OpenFileDialog(CString strFilter); // 4.07: 0x41bcd1
// CFileDialog(FALSE, NULL, szFilename, OFN_HIDEREADONLY|OFN_OVERWRITEPROMPT, strFilter)
CString SaveFileDialog(CString strFilter, LPCTSTR szFilename); // 4.07: 0x41bda6

//-------------------------------------- Values -----------------------------------

// RoundToInt((iTo1-iTo0)*(iValue-iFrom0)/(double)(iFrom1-iFrom0)+iTo0)
int ScaleValue(int iValue, int iFrom0, int iFrom1, int iTo0, int iTo1); // 4.07: 0x41be58
int RoundToInt(double dValue); // 4.07: 0x41be90 (_ftol, +1 if the fraction is >= 0.5)
// GetWindowText, atoi, BoundBy, writes the value back with "%i"; returns it
int BoundEditValue(CWnd *pEdit, int iMin, int iMax); // 4.07: 0x41bed3
