/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Small member of the landscape class to handle the sky background */

/* 4.07: no instance; every C4Sky function is __cdecl on globals, so they
   are static members here. Sky.bmp from the scenario, else a random entry
   of C4S.Landscape.SkyDef from the scenario or Graphics.c4g (smaller than
   50000 bytes unless Config LargeSkyDefs), else a color fade. The sky uses
   palette colors 104..123 (CSkyDef1..CSkyDef2, C4Landscape.h). */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

const int C4SkyPaletteColors = 20;

class C4Sky
  {
  public:
    static SURFACE Surface;   // 4.07: 0x494308
    static int Width,Height;  // 4.07: 0x483870, 0x483810 (GetSurfaceSize in C4Landscape::Init)
    // 4.07: the sky colors (20 RGB, 0x3c bytes). Init copies them into
    // the game palette at color 104 (0x4934d0, GraphicsResource.GamePalette);
    // SetFadePalette copies them back from there when C4S has no fade colors.
    static BYTE FadePalette[256*3]; // 4.07: 0x493eb8; a whole palette (GroupReadSurface loads a sky's 256 colours into it), the fade uses the first C4SkyPaletteColors
  public:
    // 4.07: 0x42cb40
    // 4.07? The caller leaves Landscape.Height in ECX; Init does not read it.
    static BOOL Init();
    // 4.07: 0x42c8f0
    // 20-step gradient from C4S.Landscape.SkyDefFade.
    static void SetFadePalette();
  protected:
    // 4.07: 0x42ca20
    // 64 x Landscape.Height surface with dithered fade colors 0x68..0x7a.
    static SURFACE CreateColorFadeSky();
  };
