/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Text messages drawn inside the viewport */

/* 4.07: a fixed array of six messages (GameMessage[], no linked list) and
   no C4GameMessageList object: its functions are cdecl on the array and
   kept as static members (see C4GraphicsSystem.h). C4GameMessage::Init is
   inlined into New. A slot is free when its Delay is 0. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

const int C4MaxGameMessage = 6;

const BYTE C4GM_Position = 0, // fixed landscape position
           C4GM_Target   = 1, // above a C4Object
           C4GM_Viewport = 3, // in a player's viewport (Target is a C4Viewport)
           C4GM_Global   = 4; // in every viewport

// 4.07: sizeof 0x128
class C4GameMessage
  {
  public:
    char Text[256+1];   // +0x000
    BYTE Type;          // +0x101 C4GM_*
    int X,Y;            // +0x104 landscape (or, for viewport/global messages, view) position
    int Wdt,Hgt;        // +0x10c TextExtent
    int DrawX,DrawY;    // +0x114 top left, set by Execute
    void *Target;       // +0x11c C4Object* (C4GM_Target) or C4Viewport* (C4GM_Viewport)
    int Color;          // +0x120 BYTE in all callers
    int Delay;          // +0x124 SLen(Text)*2 frames; 0 = free slot
  };

extern C4GameMessage GameMessage[C4MaxGameMessage]; // 4.07: 0x493698

class C4GameMessageList
  {
  public:
    // 4.07: 0x41a590
    static void Default();
    // Removes the messages that target pTarget (an object or a viewport)
    // 4.07: 0x41a5b0
    static void ClearPointers(void *pTarget);
    // 4.07: 0x41a5e0
    static void New(const char *szText, BYTE byType, int iX, int iY, void *pTarget, BYTE byCol);
    // 4.07: 0x41a7b0
    static void Execute();
    // Position and object messages, in CurrentViewport
    // 4.07: 0x41b970
    static void Draw();
    // Viewport and global messages of cvp
    // 4.07: 0x41a8c0
    static void DrawViewport(C4Viewport *cvp);
  };

// 4.07: 0x41a690
void GameMsgObject(const char *szText, C4Object *pTarget, BYTE byCol);
// 4.07: 0x41a6c0
void GameMsgPosition(const char *szText, int iX, int iY, BYTE byCol);
// In the player's viewport (if it has one)
// 4.07: 0x41a6f0
void GameMsgPlayer(const char *szText, int iPlayer, BYTE byCol);
// Replaces the previous global message
// 4.07: 0x41a760
void GameMsgGlobal(const char *szText, BYTE byCol);
