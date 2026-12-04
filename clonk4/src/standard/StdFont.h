/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Font creation */

/* 4.07: there is no CStdFont class and no bitmap font. CreateFont is a
   free function that builds the GDI font InitFont (StdDDraw.h) selects
   into the back surface's DC. Port: src/platform maps it to its own font. */

#pragma once

#include <Platform.h>
#include <StdWindows.h>

// 4.07: 0x401380 (TSV: CStdFont::CreateFont) Planet's without iAttributes
HFONT CreateFont(HDC hdc, const char *szFacename, int iPtHeight);
