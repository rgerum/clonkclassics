/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A static list of strings and integer values, i.e. for material amounts */

#include <C4NameList.h>

// 4.07: 0x41c5a0
C4NameList::C4NameList()
  {
  Default();
  }

// 4.07: 0x41c5b0
// (Planet calls it Clear.)
void C4NameList::Default()
  {
  ZeroMem(this,sizeof(C4NameList));
  }
