/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The round records of the frontend: one CRoundInfo per scenario
   (theApp.m_Rounds, app+0xf0) and one CFolderInfo per round folder
   (theApp.m_Folders, app+0xdc), filled by CClonkApp::LoadRounds. The round
   being edited in round-options mode is a CRoundInfo too (app+0x440).

   4.07: the arrays are CArray<> template instances (see PlayerInfo.h). */

#pragma once

#include "stdafx.h"
#include "Dib.h"

#include <C4Scenario.h>

class C4Group;

// 4.07: sizeof 0x3528, no vtable.
// ConstructElements<CRoundInfo> 0x402b3f, DestructElements<CRoundInfo>
// 0x402b18, SerializeElements<CRoundInfo> 0x40566d.
class CRoundInfo : public C4Scenario // +0x0000 (0x3500): Head.Title +0x8, EnableRoundOptions +0x248, Icon +0x250, Replay +0x254, EnableUnregisteredAccess +0x258, MaxPlayer +0x25c, Game.Mode +0x31c
  {
  public:
    CRoundInfo();  // 4.07: 0x401673
    ~CRoundInfo(); // 4.07: 0x4016e3
  public:
    CString m_strFilename;   // +0x3500 file name of the .c4s (in its folder)
    CString m_strMaker;      // +0x3504 the group's maker (compared with the registration name)
    CDib m_dibTitle;         // +0x3508 Title.bmp
    char *m_pDesc;           // +0x3518 Desc<lang>.rtf (operator new), streamed into the RichEdit
    int m_iDescSize;         // +0x351c
    int m_iFolder;           // +0x3520 index in the folder array, -1 for a top-level round
    BYTE m_bUnknown0x3524;   // +0x3524 4.07?: cleared by the ctor, not seen read
    BYTE m_bDeleted;         // +0x3525 set by Clear (deleted in the round selection)
  public:
    // 4.07: 0x401741 Loads C4Scenario.c4b, the maker, Title.txt, Title.bmp
    // and the description from an open group. FALSE on failure.
    BOOL Load(C4Group &hGroup);
    // 4.07: 0x4019ec (unnamed in the TSV) Marks the entry deleted: title =
    // a resource string, frees the description, empties the file name,
    // clears the title bitmap. Called by CRoundSelectPage::OnDelete.
    void Clear();
    // 4.07: 0x401a67 (unnamed in the TSV; the name is invented) For a
    // cooperative round (Game.Mode 0) with goal Goldmine (Game.CooperativeGoal
    // +0x738 == 1): 'GOLD' in Landscape.InEarth (count 1) if missing and the
    // layer "Gold" (count 5) in Landscape.Layers; with goal Monsterkill (2):
    // 'MONS' in Animals.FreeLife (count 3) if missing. Called by
    // CMainDlg::SaveEditRound on theApp.m_EditRound.
    void AddCooperativeGoalObjects();
  };

// 4.07: sizeof 0x50, no vtable.
// ConstructElements<CFolderInfo> 0x405600, DestructElements<CFolderInfo>
// 0x4055dc, SerializeElements<CFolderInfo> 0x40563a.
class CFolderInfo
  {
  public:
    CFolderInfo();  // 4.07: 0x401aff
    ~CFolderInfo(); // 4.07: 0x401b56
  public:
    CString m_strFilename;           // +0x00 path of the .c4f
    CDib m_dibTitle;                 // +0x04 Title.bmp
    char *m_pDesc;                   // +0x14 description RTF
    int m_iDescSize;                 // +0x18
    CUIntArray m_Rounds;             // +0x1c indices of the folder's rounds in the round array (pData +0x20, size +0x24)
    CMapStringToString m_mapTitles;  // +0x30 title per language code, from Title.txt ("US:...")
    BYTE m_bDeleted;                 // +0x4c
  public:
    // 4.07: 0x401bb3 Opens the folder group: Title.txt into m_mapTitles,
    // Title.bmp, the description, then each *.c4s entry as a new
    // CRoundInfo of theApp's round array; rounds that fail to load are
    // removed again and listed in rFailed. FALSE if the group cannot be
    // opened.
    BOOL Load(CStringArray &rFailed);
    // 4.07: 0x4020a0 m_bDeleted=1, frees the description, clears the bitmap.
    void Clear();
  };

// 4.07: CArray<CRoundInfo,CRoundInfo&>, vtable 0x456998, theApp+0xf0.
// Template instances: SetSize 0x4028d9, RemoveAt 0x402a0c, destructor
// 0x405466 (scalar deleting 0x405524), Serialize 0x4054ad.
class CRoundInfoArray : public CArray<CRoundInfo, CRoundInfo&>
  {
  };

// 4.07: CArray<CFolderInfo,CFolderInfo&>, vtable 0x4569b0, theApp+0xdc.
// Template instances: SetSize 0x405256, RemoveAt 0x405382, destructor
// 0x4053e0 (scalar deleting 0x405508), Serialize 0x405427, ElementAt 0x418f6d.
class CFolderInfoArray : public CArray<CFolderInfo, CFolderInfo&>
  {
  };
