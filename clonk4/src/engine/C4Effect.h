/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Some useful visual effects */

/* 4.07: the blast, smoke and bubble effects are not objects (Planet's
   FXB1/FXS1/FXU1) but particles in a fixed list of 3000, Game.Effects
   (Game+0x21708 = 0x46e0a8; ctor 0x40e8f0, which the TSV calls
   C4PXSSystem::C4PXSSystem). Each particle type has a constant entry in
   EffectType (0x444070). Splash, BubbleOut, Smoke and Explosion are the
   Planet C4Effect.cpp functions on top of it. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

const int C4MaxEffectParticle = 3000;

const BYTE C4EP_Blast  = 0,
           C4EP_Smoke  = 1,
           C4EP_Bubble = 2,
           C4EP_MaxType = 3;

// Flags of C4EffectType::Die
const BYTE C4EP_DieInSolid      = 1,
           C4EP_DieInLiquid     = 2, // 4.07: density>=25, so solid too
           C4EP_DieOutsideLiquid= 4; // 4.07: density<25

// 4.07: sizeof 0x10 (constant table EffectType[3] at 0x444070)
struct C4EffectType
  {
  BYTE Phases;      // +0x0 phases until the particle dies
  BYTE Delay;       // +0x1 frames per phase
  int YDir;         // +0x4 vertical move per frame
  BYTE XJitter;     // +0x8 random horizontal move (SafeRandom(3)-1 when set, on !iTick2 frames)
  BYTE Die;         // +0x9 C4EP_Die* flags
  BYTE RandomMove;  // +0xa YDir is applied only if !SafeRandom(RandomMove) (0: always)
  int Wind;         // +0xc drifts one pixel with Weather.GetWind when Abs(wind/5)>iTick10+1
  };

extern const C4EffectType EffectType[C4EP_MaxType]; // 4.07: 0x444070

// 4.07: sizeof 0x10
class C4EffectParticle
  {
  public:
    BYTE Status;  // +0x0
    int x,y;      // +0x4, +0x8
    BYTE Type;    // +0xc C4EP_*
    BYTE Size;    // +0xd
    BYTE Phase;   // +0xe
    BYTE Delay;   // +0xf frame counter within the phase
  public:
    // 4.07: 0x40e9e0
    void Clear();
    // 4.07: 0x40e9f0
    void Set(BYTE byType, int iX, int iY, BYTE bySize, BYTE byPhase);
    // 4.07: 0x40ea20
    void Execute();
    // 4.07: 0x40edd0
    // DrawViewportEffect on the current viewport.
    void Draw();
  };

// 4.07: sizeof 0xbb84 (4 + 3000*0x10; Game+0x21708, next member at Game+0x2d28c)
class C4EffectList
  {
  public:
    C4EffectList(); // 4.07: 0x40e8f0 (TSV: C4PXSSystem::C4PXSSystem)
  public:
    int Count;                                       // +0x0 active particles, counted by Execute
    C4EffectParticle Particle[C4MaxEffectParticle];  // +0x4
  public:
    // 4.07: 0x40e920
    void Clear();
    // 4.07: 0x40e940
    void Execute();
    // 4.07: 0x40e970
    void Draw();
    // 4.07: 0x40e990
    // Returns FALSE when all 3000 slots are in use.
    BOOL Create(BYTE byType, int iX, int iY, BYTE bySize, BYTE byPhase);
  };

// 4.07: 0x40ee00
// 4.07 has no pByObj.
void Splash(int tx, int ty, int amt);
// 4.07: 0x40ef90
void BubbleOut(int tx, int ty);
// 4.07: 0x40efd0
// level is clamped to 0..32 (Planet: 3..32).
void Smoke(int tx, int ty, int level);
// 4.07: 0x40f050
// 4.07 has no iCausedBy and no pByObj.
void Explosion(int tx, int ty, int level, C4Object *inobj);
