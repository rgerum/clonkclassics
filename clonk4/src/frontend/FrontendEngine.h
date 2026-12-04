/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* Frontend-only functions from the shared engine code (0x41c5d0-0x424400)

   4.07: Clonk4.exe links RedWolf's Standard library and part of the C4*
   engine. Where its functions are the same as the engine's, the frontend
   uses c4engine's. This header declares the free functions that only the
   frontend has; frontend-only members of engine classes are declared in
   the engine headers with "4.07 Clonk4.exe:" comments and defined in
   src/frontend/FrontendEngine.cpp:

     C4IDList::SetIDCount 0x41c880, Add 0x41c9a0, SortByCategory 0x41ca90
     C4NameList::Set 0x41cb40, Read 0x41cbd0, Write 0x41cce0
     C4SGame::ClearCooperativeGoals 0x41d2f0
     C4SPlrStart::EquipmentEqual 0x41d370 (operator== inline)
     C4PlayerInfoCore::Default 0x41d720, Promote 0x41d820, CheckPromotion 0x41d850
     C4DefList::GetIndex 0x420d40, RemoveTemporary 0x420db0
     C4RankSystem::Check 0x420f80
   The frontend's older C4Group is in FrontendGroup.h.

   Older copies of Standard functions that the port does not reproduce
   (the engine's do the same for the frontend's calls): SSearch 0x423160
   (two parameters, no identifier mode; only called by the C4Def::Load copy),
   SCapitalize 0x423120, BufferBlit 0x4232a0, EraseFile 0x4221f0,
   GetWorkingDirectory 0x421e00. */

#pragma once

#include "stdafx.h"

#include <C4RankSystem.h>

//------------------------------- Standard / StdFile --------------------------------

// 4.07: 0x422dc0 Planet's Standard.cpp MemEqual: byte compare of dwSize
// bytes (used by C4SPlrStart::EquipmentEqual and the Clonk 3 import).
bool MemEqual(void *lpMem1, void *lpMem2, DWORD dwSize);

// 4.07: 0x422200 Planet's StdFile.cpp EraseFiles: ForEachFile(szFilePath,
// _A_ARCH|_A_SYSTEM|_A_HIDDEN|_A_RDONLY (0x27), &EraseFile). Used by
// ImportNewObjects for the loose *.c4d files.
BOOL EraseFiles(const char *szFilePath);

//----------------------------------- StdRegistry -----------------------------------

// 4.07: 0x4242c0 Planet's SetRegClassesRoot: SetRegistryString under
// HKEY_CLASSES_ROOT (the engine's 0x424240 copy writes HKEY_CURRENT_USER).
// Port: there is no shell registry; the implementation writes nothing and
// returns TRUE (the file classes are a Windows Explorer feature).
BOOL SetRegClassesRoot(const char *szSubKey, const char *szValueName, const char *szStringValue);

// 4.07: 0x424340 Planet's StdRegistry SetRegFileClass, without the content
// type: HKCR\szClassRoot = szClassName, HKCR\szClassRoot\DefaultIcon =
// "szIconPath,iIconNum" ("%s,%d"), HKCR\.szExtension = szClassRoot.
// (Parameters from the disassembly; Ghidra lost the last two.)
BOOL SetRegFileClass(const char *szClassRoot, const char *szExtension,
                     const char *szClassName, const char *szIconPath, int iIconNum);

// 4.07: 0x41c680 SetRegFileClass for Clonk4.Executable (c4x), .Folder (c4f),
// .Group (c4g), .Scenario (c4s), .Player (c4p), .Definition (c4d), .Object
// (c4o), .Material (c4m), .Binary (c4b) with icons from szExePath (the
// icon numbers are constants in the calls). Returns TRUE.
BOOL RegisterFileClasses(const char *szExePath);

//----------------------------------- StdJoystick -----------------------------------

// 4.07: 0x4241a0 the index (0..31) of the lowest set bit of a button mask,
// -1 if none. Only caller: CGamePadPage::OnTest. Not in Clonk.c4x.
int GetJoyButtonIndex(DWORD dwButtons);

//------------------------------- Importing old data --------------------------------

// 4.07: 0x420ff0 (no function in the decompile; a ForEachFile callback
// inside the import code): opens the definition group szDefinition
// (chmod writable first), ExtractEntry("*.wav", "~Import.tmp"), deletes
// the *.wav entries and closes the group. Returns TRUE. 4.07?: name invented.
BOOL ImportExtractSounds(const char *szDefinition);

// 4.07: 0x421100 (unnamed in the TSV) ImportNewObjects: if loose
// definitions szDefinitions ("<exe dir>*.c4d") exist and the user answers
// MessageBox(NULL, szQuestion, "Clonk 4 Import", MB_OKCANCEL) with OK:
// makes szObjectsGroup and szSoundGroup writable, extracts the defs' sounds
// to ~Import.tmp (ImportExtractSounds), adds "~Import.tmp\*.wav" to
// szSoundGroup and the definitions to szObjectsGroup, and erases
// ~Import.tmp and the loose *.c4d (EraseFiles). FALSE if a group step
// failed (InitInstance then shows AfxMessageBox(57395)), TRUE otherwise,
// also when nothing was done.
BOOL ImportNewObjects(const char *szDefinitions, const char *szObjectsGroup,
                      const char *szSoundGroup, const char *szQuestion);

// 4.07: 0x421320 (unnamed in the TSV) converts a Clonk 3 name from the DOS
// code page 437 to Windows-1252 in place (ä ö ü Ä Ö Ü ß). 4.07?: name invented.
void Clonk3OemToAnsi(char *szText);
// 4.07: 0x421370 (unnamed in the TSV) capitalizes the first letter of each
// word (after ' ' and '-'), including ä ö ü. 4.07?: name invented.
void Clonk3CapitalizeName(char *szText);

// 4.07: 0x4213d0 (unnamed in the TSV; Ghidra failed on it, parameters from
// the disassembly) imports the players of a Clonk 3 "CLONK 3.x DAT-File"
// (Clonk.dat, with Faces.dat portraits) into szPlayerPath as .c4p groups:
// C4PlayerInfoCore (Default with pRanks, C4RankSystem::Check of the rank
// names), the crew as C4ObjectInfoCore (*.c4o), Portrait.bmp; asks
// szOverwriteQuestion ("Overwrite player %s?", 57417) for existing players.
// Caller: CMainDlg::OnImportClonk3Players (pRanks = app+0x1d8, pDefs =
// app+0x1cc, the definitions for the crew's C4ObjectInfoCore::Default; the
// disassembly has five parameters). FALSE on errors (the caller shows
// 57416). Port: pDefs NULL means &theApp.m_Defs.
class C4DefList;
BOOL ImportClonk3Players(const char *szDatFile, const char *szPlayerPath,
                         const char *szOverwriteQuestion, C4RankSystem *pRanks,
                         C4DefList *pDefs=NULL);
