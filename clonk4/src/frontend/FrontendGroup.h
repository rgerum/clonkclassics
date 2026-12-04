/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The frontend's copy of C4Group

   4.07: Clonk4.exe links an older C4Group.cpp than Clonk.c4x: the object
   is 0x1d30 bytes (engine 0x1d38; ErrorString at +0x1cc8, StdOutput at
   +0x1cc0). Most of its functions are the same as the engine's (see the
   "Shared engine code check" in docs/frontend/CLASSES.md); those are used
   from c4engine unchanged. The frontend has three functions the engine
   lacks (Add(file, as), Sort and the file-static SortRank) and three that
   differ (ExtractEntry, OpenAsChild, FindNextEntry); they are declared here
   as members of a derived class that hides the engine's versions.

   Port: in 1998 this was simply "C4Group" in the frontend. The port keeps
   one C4Group (the engine's) and derives the frontend variant from it, so
   that the frontend can pass its groups to the engine's C4Scenario::Load,
   C4DefList::Load, C4ObjectInfoCore::LoadNext ... Frontend code that uses
   Add(file, as), Sort or the frontend variants declares its groups as
   C4FrontendGroup.

   Shared functions that are the same as the engine's (no declaration
   here): C4Group ctor 0x41dd00 (inline in the engine: 0x4034e0), dtor
   0x41dde0 (0x4035c0), Error 0x41de30, GetError 0x41de50 (the engine's Port
   accessor GetError()), SetStdOutput 0x41de60, GetMaker 0x420180,
   C4Group_IsGroup 0x41db70, C4GroupHeader::Init 0x41dc20, C4GroupEntry
   ctor 0x41dc60 and Set 0x41dc80, Init 0x41dd80, Open 0x41de70 (its "new
   C4Group" for the mother is 0x1d30 bytes), OpenReal 0x41e070,
   OpenRealGrpFile 0x41e130, AddEntry 0x41e2c0, GetEntry 0x41e580, Close
   0x41e5e0, Clear 0x41e9f0, AppendEntry2StdFile 0x41ea80, ResetSearch
   0x41ecc0, GetNextFolderEntry 0x41ed70, SearchNextEntry 0x41edc0,
   SetFilePtr 0x41eed0, Read 0x41ef30, AdvanceFilePtr 0x41eff0,
   RewindFilePtr 0x41f050, Add(files) 0x41f0d0, AddEntryOnDisk 0x41f220,
   Delete 0x41f2b0, AccessEntry 0x41f9f0, AccessNextEntry 0x41fa60,
   SetFilePtr2Entry 0x41fad0, FindEntry 0x41fbb0, Add(name, buffer, size)
   0x41fc30, SubReadDDB 0x41fc60, ReadDDBSection 0x41ff40, EntryCount
   0x41ffc0, EntrySize 0x420000, LoadEntry 0x420050, SetMaker 0x420100,
   SetPassword 0x420140, Advance 0x422bd0, MemScramble 0x41db10. */

#pragma once

#include "stdafx.h"

#include <C4Group.h>

// 4.07: 0x420190 (file-static in C4Group.cpp, as in Planet): the position
// of szElement in the '|'-separated wildcard list szSortList (SCopySegment
// + WildcardMatch); entries that match no segment rank last.
int SortRank(const char *szElement, const char *szSortList);

// 4.07: the frontend's C4Group, sizeof 0x1d30 (see above)
class C4FrontendGroup: public C4Group
  {
  public:
    using C4Group::Add; // Add(files) and Add(name, buffer, size) are the engine's
  public:
    // 4.07: 0x41f270 Planet's Add(szFile, szAddAs): "Adding %s as %s...\n"
    // if StdOutput, then AddEntryOnDisk(szFile, szAddAs). Used to put
    // Landscape.bmp, Portrait.bmp ... into a group under a fixed name.
    BOOL Add(const char *szFile, const char *szAddAs);
    // 4.07: 0x420230 Planet's Sort(szSortList): "Sorting...\n", then a bubble
    // sort of the entry list by SortRank. Returns TRUE.
    BOOL Sort(const char *szSortList);
    // 4.07: 0x41f3d0 the engine's ExtractEntry (0x404c20) without the
    // closing ResetSearch; the member offsets are 8 bytes lower.
    BOOL ExtractEntry(const char *szFiles, const char *szExtractTo=NULL);
    // 4.07: 0x41f6f0 the engine's OpenAsChild (0x404f40) without the
    // SetStdOutput call on the nested mother and without ResetSearch after
    // opening a folder.
    BOOL OpenAsChild(C4Group *pMother, const char *szEntryName, BOOL fExclusive=FALSE);
    // 4.07: 0x41fbe0 the engine's FindNextEntry (0x405450) without the
    // fChild parameter: the frontend's C4GroupEntry has no use for it.
    BOOL FindNextEntry(const char *szWildCard, char *sFileName, int *iSize=NULL);
  };
