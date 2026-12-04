/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The player records of the frontend: one CPlayerInfo per *.c4p file in
   the player directory (theApp.m_Players, app+0xc8), each with its crew
   (CClonkInfo, one per *.c4o in the player group).

   4.07: the arrays are CArray<> template instances with their vtables in
   the app module. Their members (SetSize, Add, ElementAt, RemoveAt, Copy,
   Serialize, destructor) are the CArray template code of afxtempl.h; the
   compiler instantiated them out of line, which is why they have addresses
   below. The element helpers ConstructElements/DestructElements/
   SerializeElements were instantiated as well (addresses on the element
   classes). Nothing here is hand-written except the element classes. */

#pragma once

#include "stdafx.h"
#include "Dib.h"

#include <C4InfoCore.h>

// 4.07: sizeof 0x1d8, no vtable. A crew member: the clonk's core and a
// "retired" flag that CCrewPage::OnRetire sets before it removes the entry.
// ConstructElements<CClonkInfo> 0x402aa3 (memset + ctor),
// SerializeElements<CClonkInfo> 0x402ae2 (raw CArchive::Read/Write).
class CClonkInfo : public C4ObjectInfoCore // +0x000 (0x1d4)
  {
  public:
    CClonkInfo(); // 4.07: 0x4020be
  public:
    BYTE m_bRetired; // +0x1d4
  };

// 4.07: CArray<CClonkInfo,CClonkInfo&>, vtable 0x456858, sizeof 0x14.
// Template instances: SetSize 0x40271c, Add 0x40282d (copies 0x1d8 bytes),
// destructor 0x40285e (scalar deleting 0x402a87), Serialize 0x40289a,
// RemoveAt 0x41486b, Copy 0x415ee7 (CArray::Copy, used to back up and
// restore the crew around the player sheet).
class CClonkInfoArray : public CArray<CClonkInfo, CClonkInfo&>
  {
  };

// 4.07: sizeof 0x410, no vtable.
// ConstructElements<CPlayerInfo> 0x405567, DestructElements<CPlayerInfo>
// 0x405540, SerializeElements<CPlayerInfo> 0x4055a6.
class CPlayerInfo : public C4PlayerInfoCore // +0x000 (0x3e4): Name +0x8, Comment +0x27, Rank +0x8c, RankName +0x90 ... PrefPosition +0x3e0 (start slot 0..3, the order on the command line)
  {
  public:
    CPlayerInfo();  // 4.07: 0x4020d1 (crew SetSize(0, 32))
    ~CPlayerInfo(); // 4.07: 0x40213d
  public:
    CString m_strFilename;      // +0x3e4 path of the .c4p (set by CClonkApp::LoadPlayer before Load)
    CDib m_dibPortrait;         // +0x3e8 Portrait.bmp
    CClonkInfoArray m_Crew;     // +0x3f8
    BOOL m_fParticipating;      // +0x40c takes part in the next round (at most 4)
  public:
    // 4.07: 0x40218b Opens m_strFilename: C4Player.c4b, the crew (*.c4o),
    // Portrait.bmp. FALSE on failure.
    BOOL Load();
    // 4.07: 0x4022c5 Writes C4Player.c4b and the crew back into the group
    // (deletes *.c4o first, C4ObjectInfoCore::Add per clonk).
    // strPortrait: "" keeps the portrait, "remove" deletes Portrait.bmp,
    // else a BMP file to add as Portrait.bmp.
    BOOL Save(CString strPortrait);
  };

// 4.07: CArray<CPlayerInfo,CPlayerInfo&>, vtable 0x4569c8, theApp+0xc8.
// Template instances: SetSize 0x40502f, ElementAt 0x405162, RemoveAt
// 0x405172, destructor 0x4051d0 (scalar deleting 0x4054ec), Serialize 0x405217.
class CPlayerInfoArray : public CArray<CPlayerInfo, CPlayerInfo&>
  {
  };
