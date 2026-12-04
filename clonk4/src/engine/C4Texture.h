/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Textures used by the landscape */

/* 4.07: the texture map (TexMap.txt, "n=Material-Texture" lines) and the
   texture bitmaps (*.bmp in Material.c4g). Same structure as Planet. The
   TextureMap object is Game.TextureMap (Game+0x4114 = 0x450ab4). */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

// 4.07: sizeof 0x18 (operator new(0x18) in AddTexture)
class C4Texture
  {
  friend class C4TextureMap;
  public:
    C4Texture();  // 4.07: 0x41e5f0
    ~C4Texture(); // 4.07: 0x41e600 (DestroySurface)
  protected:
    char Name[C4M_MaxName+1]; // +0x00
    SURFACE Surface;          // +0x10
    C4Texture *Next;          // +0x14
  };

// 4.07: sizeof 0x28 (operator new(0x28) in AddEntry); no constructor
class C4TexMapEntry
  {
  friend class C4TextureMap;
  protected:
    BYTE Index;                             // +0x00 Range 0-127, Bit 8 means IFT ("in-front-of-tunnel")
    char MaterialTexture[C4M_MaxDefName+1]; // +0x01 "Material-Texture" (SCopyL max 0x1f)
    C4TexMapEntry *Next;                    // +0x24
  };

const int C4M_MaxTexIndex = 127; // 4.07: LoadMap clamps the index to 0..127

// 4.07: sizeof 0x8 (Game+0x4114)
class C4TextureMap
  {
  public:
    C4TexMapEntry *FirstEntry;  // +0x0
    C4Texture *FirstTexture;    // +0x4
  public:
    // Port: 4.07 has no own Default; the Game ctor calls
    // C4MaterialMap::Default (0x41e310), whose code is identical (folded).
    void Default() { FirstEntry=NULL; FirstTexture=NULL; }
    // 4.07: 0x41e730
    void Clear();
    // 4.07: 0x41e790
    // 4.07 clamps the index to 0..127 (Planet skips invalid lines).
    int LoadMap(C4Group &hGroup, const char *szEntryName);
    // 4.07: 0x41e890
    int LoadTextures(C4Group &hGroup);
    // 4.07: 0x41e930
    const char *GetMaterialTexture(BYTE byIndex);
    // 4.07: 0x41e960
    BYTE GetIndex(const char *szMaterialTexture, BOOL fAddIfNotExist=TRUE);
    // 4.07: 0x41e9f0
    SURFACE GetTexture(const char *szTexture);
  protected:
    // 4.07: 0x41e630
    BOOL AddEntry(BYTE byIndex, const char *szMaterialTexture);
    // 4.07: 0x41e680
    BOOL AddTexture(const char *szTexture, SURFACE sfcSurface);
  };
