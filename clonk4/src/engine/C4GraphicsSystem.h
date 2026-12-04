/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Operates viewports, message board and draws the game */

/* 4.07: there is no C4GraphicsSystem object. All its functions are cdecl
   on the globals below (no this). They stay static members of an empty
   class so that names like Init/Clear/Execute keep their TSV names
   without clashing with the other subsystems' free functions.

   Frame (Execute): DrawFullscreenBackground if RedrawBackground,
   ExecuteSecond (status line, FPS), AdjustViewports (merge, scroll),
   C4GameMessageList::Execute, DistributeLandscapeUpdates, ColorAnimation,
   DrawViewports (each C4Viewport::Draw, then BlitStatus), PageFlip, and
   Toggle(BufferIndex). */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>
#include <C4Facet.h>

// Panel height (below each viewport) and status bar height per
// Config.Graphics.Resolution (0 320x200, 1 640x480, 2 800x600, 3 1024x768): {16,40,48,60}
extern const int PanelHeight[4];  // 4.07: 0x4440a8
extern const int StatusHeight[4]; // 4.07: 0x4440b8

// Set by OnSurfaceRestore (lost DirectDraw surfaces); initialized TRUE
extern BOOL RedrawBackground;     // 4.07: 0x446050

extern int OutputPitch;           // 4.07: 0x4932c8 pitch of the locked output surface
extern int ViewportBorder;        // 4.07: 0x4932cc Min(VPWdt/2,(VPHgt-PanelHeight)/2), at most 96
extern int LastSecond;            // 4.07: 0x4932d0 Game.Time at the last ExecuteSecond
extern BYTE BufferIndex;          // 4.07: 0x4932d4 back buffer 0/1, toggled each frame
extern int ViewportCount;         // 4.07: 0x4932d8 1..C4MaxViewport
extern int VPWdt;                 // 4.07: 0x4932dc viewport width
extern int VPHgt;                 // 4.07: 0x4932e0 viewport height including panel
extern C4Viewport *Viewports;     // 4.07: 0x4932e4 new C4Viewport[ViewportCount]
extern C4Viewport *CurrentViewport; // 4.07: 0x4932e8 the viewport being drawn (C4Viewport::Draw)
extern int FPS;                   // 4.07: 0x4932ec
extern int FPSCounter;            // 4.07: 0x4932f0 frames drawn this second
extern int ObjectCheckCount;      // 4.07: 0x4932f4 "AT-O": AtObject/CrossCheckObjects checks this second
extern int ScriptCallCount;       // 4.07: 0x4932f8 "PSE": script calls this second (C4Object::Call)
extern BYTE ShowUpdateRects;      // 4.07: 0x4932fc debug: frame the restored update rects
extern BYTE ShowVertices;         // 4.07: 0x493300 debug (C4Object::Draw)
extern BYTE ShowCommand;          // 4.07: 0x493308 debug (C4Object::Draw)
extern BYTE ShowStatistics;       // 4.07: 0x49330c debug (DrawStatus)
extern BYTE ShowFrameCounter;     // 4.07: 0x493310 debug (BlitStatus)
extern BYTE *OutputBuffer;        // 4.07: 0x493314 the locked output surface (LockOutputSurface)
extern C4Facet fctStatus;         // 4.07: 0x4941b8 status bar on the panel surface (Surface NULL with 4 viewports)
extern SURFACE sfcPanel;          // 4.07: 0x49430c ResX x 2*PanelHeight: viewport panels and status bar
extern int StatusRedraw;          // 4.07: 0x494338 frames left to blit fctStatus

class C4GraphicsSystem
  {
  public:
    // 4.07: 0x419a10
    static BOOL Init();
    // 4.07: 0x419a60
    static void Clear();
    // 4.07: 0x419a90
    static void Execute();
    // 4.07: 0x41a210
    static void InitLoaderScreen();
    // Shows a message on the primary surface; returns the character after
    // the first '(' in it (4.07?: a hotkey for the frontend dialog)
    // 4.07: 0x419ae0
    static char ShowFullscreenMessage(const char *szMessage);
  protected:
    // 4.07: 0x418c40
    static BOOL InitViewports();
    // Viewports merged into iViewport to its right
    // 4.07: 0x418f40
    static int GetMergedViewportCount(int iViewport);
    // 4.07: 0x418fa0
    static void MergeViewports();
    // 4.07: 0x419260
    static void AdjustViewports();
  public:
    // 4.07: 0x4192a0
    static void CenterViewports();
  protected:
    // Rotates the palette colors of materials with ColorAnimation
    // 4.07: 0x4192d0
    static void ColorAnimation();
    // 4.07: 0x4193d0
    static void ClearScreenMargin();
    // 4.07: 0x419470
    static void DrawFullscreenBackground();
    // 4.07: 0x419500
    static void DrawStatus();
    // 4.07: 0x419700
    static void ExecuteSecond();
    // LandscapeUpdate -> every viewport's Update[2]
    // 4.07: 0x4197c0
    static void DistributeLandscapeUpdates();
    // 4.07: 0x4199c0
    static void DrawViewports();
  public:
    // 4.07: 0x41a420
    static void InvalidateStatus();
  protected:
    // 4.07: 0x41a430
    static void InitStatus();
    // 4.07: 0x41a510
    static void BlitStatus();
  };

// Registered with DDrawX (CStdDDraw::SfcCall) for restored surfaces
// 4.07: 0x4194f0
void OnSurfaceRestore();
