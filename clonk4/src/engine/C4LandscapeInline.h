/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Inline landscape and material helpers (Planet's C4Wrappers.h part) */

/* 4.07 has no out-of-line MatValid, MatDensity, GBackMat ...: the compiler
   inlined them everywhere. This header gives them their Planet names with
   the 4.07 semantics read from the decompile:

     GBackMat(x,y):   pix<GBM -> MNone; (pix&63) > Material.Num*3-1 -> MNone;
                      else (pix&63)/3 (the same test as PixCol2Mat 0x4137d0)
     MatDensity(m):   MatValid(m) ? Density : 0
     MatDigFree(m):   MatValid(m) ? DigFree : 1
     Mat2PixCol(m):   MatValid(m) ? m*3+GBM : 0
     Mat2PixColRnd(m):Mat2PixCol(m)+1+Rnd3()  (the middle shade, -1..+1)
     GBackIFT(x,y):   pix>=GBM+IFT ? IFT : 0  (sky colors 104..123 have bit
                      64 set too; 4.07 compares against 0xc0)
     Solid / SemiSolid / Liquid: density >=50 / >=25 / 25..49

   It needs the complete C4Game, so include it after C4Include.h. */

#pragma once

#include <C4Include.h>

#define GBackWdt C4Landscape::Width
#define GBackHgt C4Landscape::Height

inline bool MatValid(int mat)
  {
  return (mat>=0) && (mat<=Game.Material.Num-1);
  }

inline int MatDensity(int mat)
  {
  if (!MatValid(mat)) return 0;
  return Game.Material.Map[mat].Density;
  }

inline int MatDigFree(int mat)
  {
  if (!MatValid(mat)) return 1;
  return Game.Material.Map[mat].DigFree;
  }

inline BYTE Mat2PixCol(int mat)
  {
  if (!MatValid(mat)) return 0;
  return (BYTE)(mat*C4M_ColsPerMat+GBM);
  }

inline BYTE Mat2PixColRnd(int mat)
  {
  return (BYTE)(Mat2PixCol(mat)+1+Rnd3());
  }

// The inlined form of PixCol2Mat (0x4137d0).
inline int PixCol2MatInline(BYTE pixc)
  {
  if (pixc<GBM) return MNone;
  int iCol=pixc & (IFT-1);
  if (iCol>Game.Material.Num*C4M_ColsPerMat-1) return MNone;
  return iCol/C4M_ColsPerMat;
  }

inline BYTE GBackPix(int x, int y)
  {
  return C4Landscape::GetPix(x,y);
  }

inline int GBackMat(int x, int y)
  {
  return PixCol2MatInline(C4Landscape::GetPix(x,y));
  }

inline BYTE GBackIFT(int x, int y)
  {
  return (C4Landscape::GetPix(x,y)>=GBM+IFT) ? IFT : 0;
  }

inline int GBackDensity(int x, int y)
  {
  return MatDensity(GBackMat(x,y));
  }

inline bool GBackSolid(int x, int y)
  {
  return GBackDensity(x,y)>=C4M_Solid;
  }

inline bool GBackSemiSolid(int x, int y)
  {
  return GBackDensity(x,y)>=C4M_SemiSolid;
  }

inline bool GBackLiquid(int x, int y)
  {
  int iDensity=GBackDensity(x,y);
  return (iDensity>=C4M_Liquid) && (iDensity<C4M_Solid);
  }

// Shade 0..2 of a material pixel (0 for sky and invalid materials)
inline int GBackMatColIndex(int x, int y)
  {
  BYTE pix=C4Landscape::GetPix(x,y);
  if (PixCol2MatInline(pix)==MNone) return 0;
  return (pix & (IFT-1)) % C4M_ColsPerMat;
  }

inline BOOL SBackPix(int x, int y, BYTE npix)
  {
  return C4Landscape::SetPix(x,y,npix);
  }

inline void ClearBackPix(int x, int y)
  {
  C4Landscape::ClearPix(x,y);
  }
