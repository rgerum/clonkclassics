/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The object definitions as the frontend keeps them: the engine's
   C4DefList plus an image list with one 32x32 picture per definition

   4.07: CClonkApp+0x1cc (m_Defs), sizeof 0xc. The definitions are loaded
   with the engine's code, which the frontend links as is: C4DefList ctor
   0x420a40 (inline), Load(C4Group&) 0x420a60, Load(const char*) 0x420b70,
   Add 0x420c30, Remove 0x420c60, Clear 0x420cd0, ID2Def 0x420d10, GetDef
   0x420d70, and C4Def ctor 0x4203d0 / Clear 0x420440 / Load 0x4204d0 (the
   same as Clonk.c4x 0x40def0; it was not named in the TSV). The frontend
   only adds C4DefList::GetIndex 0x420d40 and RemoveTemporary 0x420db0
   (declared in src/engine/C4Def.h). The pictures are the defs' Image
   bitmaps (C4D_Load_Image), which the frontend's CDC code blits into the
   image list; CUnitSelectDlg and CIDListBox draw item GetIndex(id) of it. */

#pragma once

#include "stdafx.h"

#include <C4Def.h>

// 4.07: sizeof 0xc (C4DefList +0, CImageList +4)
class CFrontendDefList: public C4DefList
  {
  public:
    CFrontendDefList(); // 4.07: 0x4024c2
    ~CFrontendDefList(); // 4.07: 0x402e87 (~CImageList, then C4DefList::Clear)
  public:
    CImageList m_imlPictures; // +0x04 32x32, ILC_COLOR|ILC_MASK (0x11), grow 0x100; mask colour magenta
  public:
    // 4.07: 0x4024f3 C4DefList::Load(szFilename, dwLoadWhat, szLanguage)
    // (0x420b70), then BuildImageList if anything was loaded. InitInstance
    // loads <exe dir>Objects.c4g; PrepareEditRound the round's own defs
    // (C4D_Load_Flag40 marks them as temporary). Returns the def count.
    int Load(CString strFilename, DWORD dwLoadWhat, CString strLanguage);
    // 4.07: 0x40254d (unnamed in the TSV) RemoveTemporary (0x420db0), then
    // BuildImageList. Called by CClonkApp::PrepareEditRound before it loads
    // the defs of the round being edited. Returns the number removed.
    int RemoveTemporary();
    // 4.07: 0x402564 (unnamed in the TSV) DeleteImageList, Create(32,32,
    // 0x11,0,0x100); for each def (GetDef(i, C4D_All)) BitBlt its Image
    // (HBITMAP, C4Def+0x778) into a 32x32 compatible bitmap and add it with
    // ImageList_AddMasked(..., RGB(255,0,255)). Image i is def index i.
    void BuildImageList();
  };
