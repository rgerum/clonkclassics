/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A structure for handling 256-color bitmap files */

#include <Standard.h>
#include <Bitmap256.h>

// 4.07: 0x401000
CBitmap256Info::CBitmap256Info()
  {
  // 4.07: Default() inlined
  ZeroMem(this,sizeof(CBitmap256Info));
  }

// 4.07: 0x401020
BOOL CBitmap256Info::Valid()
  {
  if (Head.bfType != *((WORD*)"BM") ) return FALSE;
  if ((Info.biBitCount!=8) || (Info.biCompression!=0)) return FALSE;
  return TRUE;
  }

// 4.07: 0x401050
int CBitmap256Info::FileBitsOffset()
  {
  return Head.bfOffBits-sizeof(CBitmap256Info);
  }
