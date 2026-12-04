/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A structure for handling 256-color bitmap files */

/* 4.07: read in one piece (0x436 bytes) from the start of a BMP by
   GroupReadSurface. 4.07 has no Set; Default is inlined in the
   constructor (ZeroMem). */

#pragma once

#include <Platform.h>
#include <StdWindows.h>

#pragma pack(push, 1)
class CBitmap256Info
  {
  public:
    // 4.07: 0x401000
    CBitmap256Info();
  public:
    BITMAPFILEHEADER Head;  // +0x000
    BITMAPINFOHEADER Info;  // +0x00e
    RGBQUAD Colors[256];    // +0x036
  public:
    // 4.07: 0x401020 bfType 'BM', 8 bit, uncompressed
    BOOL Valid();
    // 4.07: 0x401050 bfOffBits-0x436: bytes to skip after this header
    int FileBitsOffset();
  };
#pragma pack(pop)

CHECK_OFFSET(CBitmap256Info, Head,   0x000);
CHECK_OFFSET(CBitmap256Info, Info,   0x00e);
CHECK_OFFSET(CBitmap256Info, Colors, 0x036);
CHECK_SIZE(CBitmap256Info, 0x436);
