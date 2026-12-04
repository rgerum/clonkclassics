/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Move liquids in the landscape using individual transport spots */

/* 4.07: as Planet, without Load/Save/Copy/Synchronize/Draw. The set is
   Game.MassMover (Game+0x4240 = 0x450be0). */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

const int C4MassMoverChunk = 10000;

// 4.07: sizeof 0xc
class C4MassMover
  {
  friend class C4MassMoverSet;
  protected:
    int Mat,x,y; // +0x0, +0x4, +0x8
  protected:
    // Port: inline. Cease (Mat=MNone) has no function of its own in the 1998 image: Execute
    // calls the identical, folded C4PXS::Deactivate (0x428e90).
    void Cease() { Mat=-1; }
    // 4.07: 0x41ded0
    BOOL Execute();
    // 4.07: 0x41de40
    BOOL Init(int tx, int ty);
    // 4.07: 0x41e180
    BOOL Corrosion(int dx, int dy);
  };

// 4.07: sizeof 0x1d4c8 (8 + 10000*0xc; Game+0x4240..0x21708)
class C4MassMoverSet
  {
  public:
    int Count;     // +0x0
    int CreatePtr; // +0x4
  protected:
    C4MassMover Set[C4MassMoverChunk]; // +0x8
  public:
    // 4.07: 0x41dd20
    // Called by the Game ctor; there is no C4MassMoverSet ctor.
    void Default();
    // 4.07: 0x41dd60
    // 4.07? No callers; Default without resetting CreatePtr.
    void Clear();
    // 4.07: 0x41dd80
    void Execute();
    // 4.07: 0x41ddd0
    BOOL Create(int x, int y, BOOL fExecute=FALSE);
  };
