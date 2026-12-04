/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Basic classes for rectangles and vertex outlines */

/* 4.07: C4Shape is stored raw inside C4DefCore (C4DefCore.c4b, +0xf8) and
   copied as 0xbd dwords into C4Object::Shape (+0xb0), so its layout is
   checked. 4.07 has no C4Shape constructor, Default, Clear or AddVertex;
   C4Rect has only Overlap. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

class C4Rect
  {
  public:
    int32_t x,y,Wdt,Hgt; // +0x00 +0x04 +0x08 +0x0c
  public:
    // 4.07: 0x42bd10
    bool Overlap(C4Rect &rTarget);
  };

class C4TargetRect: public C4Rect
  {
  public:
    int32_t tx,ty; // +0x10 +0x14
  };

// 4.07: sizeof 0x2f4
class C4Shape: public C4Rect
  {
  public:
    int32_t FireTop;                         // +0x010
    int32_t VtxNum;                          // +0x014
    int32_t VtxX[C4D_MaxVertex];             // +0x018
    int32_t VtxY[C4D_MaxVertex];             // +0x090
    int32_t VtxCNAT[C4D_MaxVertex];          // +0x108
    int32_t VtxFriction[C4D_MaxVertex];      // +0x180
    int32_t ContactCNAT;                     // +0x1f8
    int32_t ContactCount;                    // +0x1fc
    int32_t AttachMat;                       // +0x200
    int32_t VtxContactCNAT[C4D_MaxVertex];   // +0x204
    int32_t VtxContactMat[C4D_MaxVertex];    // +0x27c
  public:
    // 4.07: 0x42bd70
    void Rotate(int iAngle);
    // 4.07: 0x42be40
    void Stretch(int iPercent);
    // 4.07: 0x42bf20
    void Jolt(int iPercent);
    // 4.07: 0x42bfb0
    void GetVertexOutline(C4Rect &rRect);
    // 4.07: 0x42c050
    BOOL Attach(int &cx, int &cy, BYTE cnat_pos);
    // 4.07: 0x42c2d0
    BOOL LineConnect(int tx, int ty, int cvtx, int ld);
    // 4.07: 0x42c440 (max C4D_MaxVertex vertices)
    BOOL InsertVertex(int iPos, int tx, int ty);
    // 4.07: 0x42c4a0
    BOOL RemoveVertex(int iPos);
    // 4.07: 0x42c4f0 (any vertex in solid)
    BOOL CheckContact(int cx, int cy);
    // 4.07: 0x42c5c0 (sets ContactCNAT, VtxContactCNAT/Mat; returns ContactCount)
    int ContactCheck(int cx, int cy);
  };

// C4Shape has members in base and derived class, so it is not "standard
// layout"; offsetof still gives the plain layout.
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winvalid-offsetof"
#endif
CHECK_SIZE(C4Rect, 0x10);
CHECK_SIZE(C4TargetRect, 0x18);
CHECK_OFFSET(C4Shape, FireTop,        0x010);
CHECK_OFFSET(C4Shape, VtxNum,         0x014);
CHECK_OFFSET(C4Shape, VtxX,           0x018);
CHECK_OFFSET(C4Shape, VtxY,           0x090);
CHECK_OFFSET(C4Shape, VtxCNAT,        0x108);
CHECK_OFFSET(C4Shape, VtxFriction,    0x180);
CHECK_OFFSET(C4Shape, ContactCNAT,    0x1f8);
CHECK_OFFSET(C4Shape, ContactCount,   0x1fc);
CHECK_OFFSET(C4Shape, AttachMat,      0x200);
CHECK_OFFSET(C4Shape, VtxContactCNAT, 0x204);
CHECK_OFFSET(C4Shape, VtxContactMat,  0x27c);
CHECK_SIZE(C4Shape, 0x2f4);
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
