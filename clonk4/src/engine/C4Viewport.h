/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A viewport to each player */

/* 4.07: the viewports are a new[]-allocated array (C4GraphicsSystem
   Viewports, ViewportCount; see C4GraphicsSystem.h), one per player, at
   most C4MaxViewport. 4.07 draws incrementally: every viewport keeps one
   C4UpdateList per back buffer that lists the screen areas that changed
   since that buffer was last drawn, and only those are restored from the
   landscape surface (C4UpdateList::Execute). Planet redraws everything.

   The drawing helpers below (DrawViewport*) draw into the current
   viewport (CurrentViewport, set by C4Viewport::Draw) and mark the area
   they touched in its update list. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>
#include <C4Facet.h>

//------------------------------- Update lists ----------------------------------------

const int C4UL_MaxRect  =  500,  // 4.07: C4UpdateList::Rect[500]
          C4UL_MaxPixel = 2500;  // 4.07: C4UpdateList::Pix[2500]

// 4.07: sizeof 0x18
class C4UpdateRect
  {
  public:
    int x,y,Wdt,Hgt; // +0x00..+0x0c (view coordinates)
    BYTE *pDrawn;    // +0x10 the object's Drawn[2] flags (C4Object+0x514), or NULL
    BYTE Drawn;      // +0x14 set once C4UpdateList::Execute restored this rect
  public:
    // 4.07: 0x417c50
    void Default();
  };

// 4.07: a point of a C4UpdateList (8 bytes; Win32 POINT)
struct C4UpdatePix
  {
  int x,y;
  };

// 4.07: sizeof 0x7d10. Called C4UpdateRegion in one of the docs/structs notes.
class C4UpdateList
  {
  public:
    // 4.07: 0x417c70
    C4UpdateList();
  public:
    int X,Y;                          // +0x0000 view position the buffer was drawn at (-1 none)
    int RectCount;                    // +0x0008
    C4UpdateRect Rect[C4UL_MaxRect];  // +0x000c
    int PixCount;                     // +0x2eec
    C4UpdatePix Pix[C4UL_MaxPixel];   // +0x2ef0
  public:
    // 4.07: 0x417ca0
    void Clear();
    // Merges with an overlapping rect if pDrawn is NULL; when full, grows Rect[0]
    // 4.07: 0x417cc0
    void AddRect(int iX, int iY, int iWdt, int iHgt, BYTE *pDrawn);
    // Falls back to a 1x1 rect when Pix is full
    // 4.07: 0x417e70
    void AddPixel(int iX, int iY);
    // Restores the listed areas of the current viewport from the landscape surface
    // 4.07: 0x417ed0
    void Execute();
    // 4.07: 0x4181c0
    BOOL Overlap(int iX, int iY, int iWdt, int iHgt);
  };

// The areas restored from the landscape surface in the viewport being drawn
// (cleared by C4Viewport::Draw, filled by C4UpdateList::Execute); objects
// over them must be redrawn.
extern C4UpdateList ScreenUpdate;    // 4.07: 0x4838a8
// The landscape areas changed this frame (UpdateLandscapeRect/Pix, C4Landscape.h);
// C4GraphicsSystem::DistributeLandscapeUpdates copies them into the viewports.
extern C4UpdateList LandscapeUpdate; // 4.07: 0x48b5b8

// 4.07: 0x418170
bool RectOverlap(int iX1, int iY1, int iWdt1, int iHgt1, int iX2, int iY2, int iWdt2, int iHgt2);

//------------------------------- Viewport ------------------------------------------

const int C4VP_Off        = 0, // C4Viewport::Status
          C4VP_Normal     = 1,
          C4VP_MergeOwner = 2, // draws for itself and the viewports merged into it
          C4VP_Merged     = 3; // merged into the Left neighbour

// 4.07: sizeof 0xfa78
class C4Viewport
  {
  public:
    // 4.07: 0x418260
    C4Viewport();
  public:
    int Status;           // +0x00 C4VP_*
    int Index;            // +0x04 index in Viewports (also into C4Object per-viewport flags)
    int Player;           // +0x08
    int Border;           // +0x0c scroll border (ViewportBorder)
    int OutX,OutY;        // +0x10 screen position
    int ViewWdt;          // +0x18
    int Hgt;              // +0x1c full height including the panel
    int ViewX,ViewY;      // +0x20 landscape position
    int ViewHgt;          // +0x28 Hgt-PanelHeight
    int Left,Right,Up,Down; // +0x2c neighbour viewport indices (-1 none)
    int PanelRedraw;      // +0x3c frames left to blit the panel (at most 2)
    BYTE Unchanged[2];    // +0x40 per back buffer: the view did not move since it was last drawn
    C4UpdateList Update[2]; // +0x44 per back buffer (second at +0x7d54)
    C4Facet fctPanel;     // +0xfa64 this viewport's part of the panel surface
  public:
    // 4.07: 0x4182c0
    C4Viewport *GetLinkedMaster();
    // 4.07: 0x4182f0
    void SetStatusRedraw(int iFrames);
    // 4.07: 0x418310
    void SetViewPosition(int iX, int iY);
    // 4.07: 0x418360
    void GetScrollTarget(int &rX, int &rY);
    // 4.07: 0x418510
    void AdjustPosition();
    // 4.07: 0x4185c0
    void CenterOnPlayer();
    // 4.07: 0x418610
    void Draw();
    // 4.07: 0x418840
    void DrawPlayerControls();
    // Draws the ShowControl keys of a player (cdecl, no viewport)
    // 4.07: 0x416450
    static void DrawPlayerControls(int iPlr, int iX, int iY, int iWdt, int iHgt);
    // 4.07: 0x418930
    void DrawBolt(int iX1, int iY1, int iX2, int iY2);
    // 4.07: 0x418ac0
    void DrawLine(int iX1, int iY1, int iX2, int iY2, BYTE byCol1, BYTE byCol2, BYTE *pDrawn);
  };

// Locks the output surface (lpTarget, StdDDraw.h) into OutputBuffer/OutputPitch
// 4.07: 0x417bf0
bool LockOutputSurface();
// 4.07: 0x417c20
void UnLockOutputSurface();

//------------------------------- Current viewport drawing ----------------------------

// Phases per row of the effect facets (Blast, Smoke, Bubble): {8,10,1}
extern const int EffectPhasesPerRow[3]; // 4.07: 0x4440c8

// fctFire stretched to the rect, iPhase 0..14 (6 per row)
// 4.07: 0x41a9c0
void DrawFire(int iX, int iY, int iWdt, int iHgt, int iPhase);
// ShowVertices debug cross at a view position, a box when fContact
// 4.07: 0x41aa10
void DrawVertex(int iX, int iY, BYTE byCol, BOOL fContact);
// Centered above (iX,iY) in view coordinates
// 4.07: 0x41aae0
void DrawViewportText(const char *szText, int iX, int iY, BYTE byCol);
// Landscape coordinates; writes into OutputBuffer when locked
// 4.07: 0x41ba70
void DrawViewportPix(int iX, int iY, BYTE byCol);
// An effect particle facet (EffectFacet[iType]) at landscape position
// 4.07: 0x41bb20
void DrawViewportEffect(int iX, int iY, int iType, int iPhase, int iSize);
// 4.07: 0x41bbf0
void DrawViewportBolt(int iX1, int iY1, int iX2, int iY2);

//------------------------------- Control key names ----------------------------------

extern char VKeyNameBuffer[24];       // 4.07: 0x483878 4.07?: static in VKeyName
extern char GamePadKeyNameBuffer[24]; // 4.07: 0x483890 4.07?: static in GamePadKeyName
// SideWinder button names (IDS) instead of "[%d]" (initialized TRUE)
extern BOOL SideWinderButtonNames;    // 4.07: 0x446010 4.07?

// 4.07: 0x416220
const char *VKeyName(WORD wVKey);
// Config.Keyboard[iKbdSet][iControl]
// 4.07: 0x416340
const char *ControlKeyName(int iKbdSet, int iControl);
// Config.Gamepad.Button[iGamePad*10+iControl]
// 4.07: 0x416360
const char *GamePadKeyName(int iGamePad, int iControl);
// Keyboard sets 0..3, gamepads 4..7; NULL otherwise
// 4.07: 0x416400
const char *PlrControlKeyName(int iPlr, int iControl);
