/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CMapPreview: the live preview of the dynamic map on the Landscape page.
   It runs the engine's C4MapCreator in the frontend and colours the map
   with its own texture and material maps (loaded from Material.c4g by the
   constructor). For a static map it shows the round's Landscape.bmp. With
   "Screen size" checked it frames the visible screen area (profile
   Graphics\Resolution).

   4.07: vtable 0x4579f0, base CStatic, sizeof 0x484. The MFC inline
   CGdiObject::~CGdiObject (0x40dac1, for stack CBrush objects) was emitted
   out of line after this class's code. */

#pragma once

#include "stdafx.h"
#include "Dib.h"
#include <C4Texture.h>
#include <C4Material.h>

class CMapPreview : public CStatic
  {
  public:
    // 4.07: 0x40d46e loads Material.c4g (TexMap.txt and the materials) and
    // builds the palette
    CMapPreview();
    virtual ~CMapPreview(); // 4.07: 0x40d667 (scalar deleting 0x40d64b)

  // Attributes
  public:
    BOOL m_fScreenSize;        // +0x3c show the screen-size frame (1)
    BOOL m_fLayers;            // +0x40 draw the layers ("Layers" check)
    int m_iPlayers;            // +0x44 preview player count (1)
    CDib m_dibMap;             // +0x48 the preview DIB
    bool m_fStaticMap;         // +0x58 Landscape.bmp loaded
    BYTE *m_pMapBuffer;        // +0x5c map buffer
    int m_iBufferPitch;        // +0x60
    int m_iBufferHeight;       // +0x64
    int m_iMapWdt;             // +0x68
    int m_iMapHgt;             // +0x6c
    int m_iMapZoom;            // +0x70
    C4TextureMap m_TextureMap; // +0x74
    C4MaterialMap m_MaterialMap; // +0x7c
    RGBQUAD m_Palette[256];    // +0x84 0..127 materials, 128..255 copies

  // Operations
  public:
    // 4.07: 0x40d6d4 buffer of Landscape.MapWdt.Max (rounded to 4) x MapHgt.Max, then Update
    void AllocBuffer();
    // 4.07: 0x40d72f C4SLandscape::GetMapSize, MapZoom.Evaluate, C4MapCreator::Create
    // into the buffer, DIB from buffer and palette (CDib 0x41abb2), invalidate
    void Update();
    // 4.07: 0x40d976 opens the edited round group, loads Landscape.bmp into
    // m_dibMap; sets m_fStaticMap and the map size; returns m_fStaticMap
    bool LoadStaticMap();
    // 4.07: 0x40da63 palette entry 0 = Landscape.SkyDefFade end colour, default (100,100,255)
    void SetSkyColor();

  // Implementation
  public:
    //{{AFX_MSG(CMapPreview)
    afx_msg void OnPaint(); // 4.07: 0x40d7fd stretched DIB (CDib 0x41ae26), screen frame (tables 0x4693f8/0x469408)
    // 4.07: 0x41c34c returns TRUE; the same code is CMainTabCtrl's
    // WM_ERASEBKGND handler (identical-code folded; CMainTabCtrl declares its own)
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4579a0, GetMessageMap 0x40d6ce
  };
