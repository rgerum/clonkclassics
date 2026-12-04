/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Pixel Sprite system for tiny bits of moving material */

/* 4.07: as Planet (4.07 already uses doubles), but the system has no
   instance: every C4PXSSystem function is __cdecl on globals (the chunk
   table at 0x49b6c8, the first chunk a static buffer at 0x4968a8). They
   are static members here. Game+0x21708, which earlier notes took for the
   PXS system, is the particle list C4EffectList (C4Effect.h). */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

// 4.07: sizeof 0x28 (500 per 20000-byte chunk); Mat -1 marks a free slot
class C4PXS
  {
  friend class C4PXSSystem;
  protected:
    int Mat;                // +0x00
    double x,y,xdir,ydir;   // +0x08, +0x10, +0x18, +0x20
  protected:
    // 4.07: 0x4288d0
    void Execute();
    // 4.07: 0x428e90
    // The linker folded C4MassMover::Cease into this (same code).
    void Deactivate();
  };

const int PXSChunkSize=500,PXSMaxChunk=20;

// 4.07: no instance; all members static
class C4PXSSystem
  {
  public:
    static int Count;                          // 4.07: 0x44c794 active PXS, counted by Execute
  protected:
    static C4PXS *Chunk[PXSMaxChunk];          // 4.07: 0x49b6c8
    static BOOL Initialized;                   // 4.07: 0x49b718 set by Default, checked by Clear
    static C4PXS FirstChunk[PXSChunkSize];     // 4.07: 0x4968a8 Chunk[0] is never freed
  public:
    // 4.07: 0x428780
    static void Default();
    // 4.07: 0x4287c0
    static void Clear();
    // 4.07: 0x428ea0
    // Frees empty chunks except Chunk[0].
    static void Execute();
    // 4.07: 0x428f10
    // Draws each PXS into the current viewport (DrawViewportPix).
    static void Draw();
    // 4.07: 0x428f90
    static void Cast(int mat, int num, int tx, int ty, int level);
    // 4.07: 0x428860
    static BOOL Create(int mat, double ix, double iy, double ixdir=0, double iydir=0);
  protected:
    // 4.07: 0x428800
    static C4PXS *New();
  };
