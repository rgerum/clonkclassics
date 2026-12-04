/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Create map from dynamic landscape data in scenario */

/* 4.07: the same dynamic map generator as Planet (a local object in
   C4Landscape::CreateMap). 4.07 has no Load and no SetSpot or
   ValidateTextureIndices. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

class C4SLandscape;

// 4.07: sizeof 0x18 (a local in C4Landscape::CreateMap)
class C4MapCreator
  {
  public:
    C4MapCreator(); // 4.07: 0x41d630 (calls Reset)
  protected:
    int MapIFT;       // +0x00 =128
    BYTE *MapBuf;     // +0x04
    int MapWdt,MapHgt,MapBufWdt; // +0x08, +0x0c, +0x10
    int Exclusive;    // +0x14 =-1
  public:
    // 4.07: 0x41d7b0
    // iPlayerNum is clamped to 1..4.
    void Create(BYTE *bypBuffer, int iBufWdt,
                C4SLandscape &rLScape, C4TextureMap &rTexMap,
                BOOL fLayers=FALSE, int iPlayerNum=1);
  protected:
    // 4.07: 0x41d640
    void Reset();
    // 4.07: 0x41d660
    void SetPix(int x, int y, BYTE col);
    // 4.07: 0x41d6c0
    void DrawLayer(int x, int y, int size, BYTE col);
    // 4.07: 0x41d770
    BYTE GetPix(int x, int y);
  };
