/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CDib: a packed device-independent bitmap (BITMAPINFO followed by the
   colour table and the bits), as found in RT_BITMAP resources and .bmp
   files without their 14-byte file header. The frontend's skins (tabs,
   buttons, dialog backgrounds), portraits, title pictures and the map
   preview are CDibs. They are drawn with StretchDIBits under theApp's
   palette (CClonkApp::m_Palette, bitmap 0x71).

   4.07: sizeof 0x10, no vtable. A CDib loaded from a resource points into
   the locked resource (m_bOwned 0); one loaded from a file or group owns
   its buffer. CLASSES.md calls it "bitmap (0x10)" or "painter". */

#pragma once

#include "stdafx.h"

class C4Group;

class CDib
  {
  public:
    CDib();  // 4.07: 0x41a95f
    ~CDib(); // 4.07: 0x41a96f (thunk to Clear)
  public:
    BITMAPINFO *m_pBMI;          // +0x0 the packed DIB (header, colour table, bits)
    BITMAPINFOHEADER *m_pBMIH;   // +0x4 same address as m_pBMI
    BYTE *m_pBits;               // +0x8 GetBits
    bool m_bOwned;               // +0xc m_pBMI was allocated with new (file, group, SetBits)
  public:
    void Clear(); // 4.07: 0x41a974 (deletes the buffer if owned, zeroes all fields)
    BYTE *GetBits(); // 4.07: 0x41a99c (after the colour table by biBitCount 4/8/24)
    // (UINT id, HMODULE NULL = theApp.m_hResBitmaps): FindResource RT_BITMAP, LockResource
    bool LoadResource(UINT nID, HMODULE hModule=NULL); // 4.07: 0x41a9c9
    // A .bmp file image in memory: copies it without the BITMAPFILEHEADER (iSize-14 bytes)
    bool LoadFromBuffer(BYTE *pFile, int iSize); // 4.07: 0x41aa30 (unnamed in the TSV)
    // fopen/_filelength/fread, LoadFromBuffer
    bool LoadFromFile(CString strFilename); // 4.07: 0x41aa86 (unnamed in the TSV)
    // AccessEntry/Read of the entry (the frontend's C4Group copy, C4FrontendGroup);
    // a failed Read calls the empty 0x41051f (a removed log call) and goes on.
    bool LoadFromGroup(C4Group &hGroup, CString strEntry); // 4.07: 0x41ab20 (unnamed in the TSV)
    // 8-bit top-down DIB over external bits (the map preview): the first call
    // allocates the header and copies the 256-entry palette, later calls only
    // set the size and the bits pointer.
    bool SetBits(BYTE *pBits, int iWdt, int iHgt, RGBQUAD *pPalette); // 4.07: 0x41abb2 (unnamed in the TSV)
    // (CDC*, CWnd*): Draw to the window's client rect, stretched
    bool StretchToWindow(CDC *pDC, CWnd *pWnd); // 4.07: 0x41ac58
    // Selects theApp's palette, StretchDIBits (SRCCOPY). Width/height 0 = the
    // bitmap's. bStretch: the whole bitmap into iWdt x iHgt; else the top-left
    // iWdt x iHgt part unscaled.
    bool Draw(HDC hDC, int iX, int iY, int iWdt=0, int iHgt=0, bool bStretch=false); // 4.07: 0x41ac8f
    // (CDC*, CWnd*): tiles the bitmap over the window's client rect (dialog backgrounds)
    bool Tile(CDC *pDC, CWnd *pWnd); // 4.07: 0x41ad43
    // Draws the bitmap into rcTarget keeping its aspect ratio: white fill,
    // through a memory DC and BitBlt; returns the drawn size in pSize (may be NULL).
    // Used by CMapPreview::OnPaint.
    bool DrawFitted(CDC *pDC, CRect rcTarget, SIZE *pSize); // 4.07: 0x41ae26 (unnamed in the TSV)
  };
