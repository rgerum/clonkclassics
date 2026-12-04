/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A mouse handling wrapper to DirectInput */

/* 4.07: same functions as Planet's DInputX.cpp; DirectInputSyncAcquire logs
   nothing. Port: implemented with SDL mouse events. */

#pragma once

#include <Platform.h>
#include <StdWindows.h>

extern int DIRangeX2;                 // 4.07: 0x44acec
extern int DIRangeX1;                 // 4.07: 0x44acf0
extern int DIRangeY2;                 // 4.07: 0x44acf4
extern int DIRangeY1;                 // 4.07: 0x44acf8
extern int MouseY;                    // 4.07: 0x44acfc
extern int MouseX;                    // 4.07: 0x44ad00
extern int MouseB2;                   // 4.07: 0x44ad04
extern int MouseB1;                   // 4.07: 0x44ad08
extern int MouseB0;                   // 4.07: 0x44ad0c
extern LONG MouseStatus;              // 4.07: 0x44ad10 last GetDeviceData result
extern int g_dxFuzz;                  // 4.07: 0x44ad14
extern int g_dyFuzz;                  // 4.07: 0x44ad18
extern int g_iSensitivity;            // 4.07: 0x44ad1c
extern LPDIRECTINPUT g_pdi;           // 4.07: 0x44ad20
extern LPDIRECTINPUTDEVICE g_pMouse;  // 4.07: 0x44ad24
extern HANDLE g_hevtMouse;            // 4.07: 0x44ad28

// 4.07: 0x402510 4.07? Planet's parameters; the decompile lost them (SetMouseRange(0,0,resx-1,resy-1))
BOOL InitDirectInput(HINSTANCE g_hinst, HWND hwnd, int resx, int resy);
// 4.07: 0x4026a0
void DeInitDirectInput();
// 4.07: 0x4026f0
void ClipMouse2Range();
// 4.07: 0x402740
void DIMouseUpdatePosition(int dx, int dy);
// 4.07: 0x4027e0
void SetMouseRange(int x1, int y1, int x2, int y2);
// 4.07: 0x402810
void CenterMouse();
// 4.07: 0x402850
void DirectInputSyncAcquire(BOOL fActive);
// 4.07: 0x402870 called every idle loop pass (ExecuteApplication)
void DirectInputCritical();
