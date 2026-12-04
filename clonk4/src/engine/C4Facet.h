/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A piece of a DirectDraw surface */

/* 4.07: a plain struct of 0x14 bytes with no constructor. Its functions
   are __cdecl and take the facet as their first argument (none uses ECX),
   so they are static members here; call them as C4Facet::Draw(fct,...).
   The parameter order is 4.07's (target, phase, position), not Planet's. */

#pragma once

#include <C4Prototypes.h>
#include <StdDDraw.h>

// 4.07: sizeof 0x14
class C4Facet
  {
  public:
    SURFACE Surface; // +0x00
    int X;           // +0x04
    int Y;           // +0x08
    int Wdt;         // +0x0c
    int Hgt;         // +0x10
  public:
    // 4.07: 0x401f60 Surface=NULL if nwdt<1 or nhgt<1
    static void Set(C4Facet &rFct, SURFACE nsfc, int nx, int ny, int nwdt, int nhgt);
    // 4.07: 0x401fa0 BlitFast, no colour key
    static void DrawFast(C4Facet &rFct, SURFACE sfcTarget, int iX, int iY);
    // 4.07: 0x401fd0 tiles the facet over the target rect
    static BOOL DrawTile(C4Facet &rFct, SURFACE sfcTarget, int iX, int iY, int iWdt, int iHgt);
    // 4.07: 0x4020a0 unscaled, with colour key
    static BOOL Draw(C4Facet &rFct, SURFACE sfcTarget, int iPhaseX, int iPhaseY, int iX, int iY);
    // 4.07: 0x402170 scaled to iWdt x iHgt, with colour key. 4.07? returns Blit's result
    static BOOL DrawX(C4Facet &rFct, SURFACE sfcTarget, int iPhaseX, int iPhaseY, int iX, int iY, int iWdt, int iHgt);
    // 4.07: 0x4021c0 DrawX keeping the aspect ratio, centred in the target rect
    static BOOL DrawAspect(C4Facet &rFct, SURFACE sfcTarget, int iPhaseX, int iPhaseY, int iX, int iY, int iWdt, int iHgt);
  };
