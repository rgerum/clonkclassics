/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A mouse handling wrapper to DirectInput */

/* Port: the DirectInput SysMouse device is replaced by the buffered SDL
   mouse events of src/platform (PlatformMouse*). The globals are defined in
   C4Globals.cpp. 4.07 reads the mouse state nowhere else, so it has no
   effect on the game. */

#include <Standard.h>
#include <DInputX.h>
#include <C4Log.h>
#include <PlatformSystem.h>

#define DINPUT_BUFFERSIZE 16

// Port: the DirectInput objects are not real; the handles point here while
// the device is open.
static char DIOpenMarker;

// 4.07: 0x402510
BOOL InitDirectInput(HINSTANCE g_hinst, HWND hwnd, int resx, int resy)
  {
  // Port: DirectInputCreate, CreateDevice(GUID_SysMouse), SetDataFormat,
  // SetCooperativeLevel(DISCL_EXCLUSIVE|DISCL_FOREGROUND), CreateEvent,
  // SetEventNotification and SetProperty(DIPROP_BUFFERSIZE) become one
  // platform call. The handles only mark the device as open.
  if (!PlatformMouseInit()) { Log("DirectInputCreate failure"); return FALSE; }
  g_pdi = (LPDIRECTINPUT) &DIOpenMarker;
  g_pMouse = (LPDIRECTINPUTDEVICE) &DIOpenMarker;
  g_hevtMouse = (HANDLE) &DIOpenMarker;

  SetMouseRange(0,0,resx-1,resy-1);
  CenterMouse();
  MouseB0=MouseB1=MouseB2=0;

  DirectInputSyncAcquire(TRUE);

  return TRUE;
  }

// 4.07: 0x4026a0
void DeInitDirectInput()
  {
  if (g_pdi)      g_pdi    = NULL; // Port: Release
  if (g_pMouse)   { PlatformMouseClose(); g_pMouse = NULL; } // Port: Release
  if (g_hevtMouse) g_hevtMouse = NULL; // Port: CloseHandle
  }

// 4.07: 0x4026f0
void ClipMouse2Range()
  {
  if (MouseX < DIRangeX1) MouseX = DIRangeX1;
  if (MouseX > DIRangeX2) MouseX = DIRangeX2;
  if (MouseY < DIRangeY1) MouseY = DIRangeY1;
  if (MouseY > DIRangeY2) MouseY = DIRangeY2;
  }

// 4.07: 0x402740
void DIMouseUpdatePosition(int dx, int dy)
  {
  dx += g_dxFuzz; g_dxFuzz = 0;
  dy += g_dyFuzz; g_dyFuzz = 0;
  switch (g_iSensitivity)
    {
    case 1: dx *= 2; dy *= 2; break;
    case -1: g_dxFuzz = dx % 2; g_dyFuzz = dy % 2; dx /= 2; dy /= 2; break;
    }
  MouseX += dx; MouseY += dy;
  ClipMouse2Range();
  }

// 4.07: 0x4027e0
void SetMouseRange(int x1, int y1, int x2, int y2)
  {
  DIRangeX1=x1; DIRangeY1=y1;
  DIRangeX2=x2; DIRangeY2=y2;
  ClipMouse2Range();
  }

// 4.07: 0x402810
void CenterMouse()
  {
  MouseX=(DIRangeX2-DIRangeX1)/2;
  MouseY=(DIRangeY2-DIRangeY1)/2;
  ClipMouse2Range();
  }

// 4.07: 0x402850
void DirectInputSyncAcquire(BOOL fActive)
  {
  // 4.07: Planet's log messages are gone
  if (g_pMouse)
    if (fActive)
      PlatformMouseAcquire(TRUE);
    else
      PlatformMouseAcquire(FALSE);
  }

// 4.07: 0x402870
void DirectInputCritical()
  {
  // Test for mouse input
  if (!g_pMouse) return; // Port: WaitForSingleObject(g_hevtMouse,0)!=WAIT_OBJECT_0
  // Retrieve mouse input
  while (TRUE)
    {
    DWORD dwOfs,dwData;
    // Port: GetDeviceData(sizeof(DIDEVICEOBJECTDATA),&od,&dwElements,0);
    // DIERR_INPUTLOST (re-acquire) cannot happen.
    BOOL fData = PlatformMouseGetData(&dwOfs,&dwData);
    MouseStatus=0;
    // Unable to read data or no data available
    if (!fData) return;
    switch (dwOfs)
      {
      // Mouse horizontal motion
      case DIMOFS_X: DIMouseUpdatePosition((int)dwData, 0); break;
      // Mouse vertical motion
      case DIMOFS_Y: DIMouseUpdatePosition(0, (int)dwData); break;
      // Button 0 pressed or released
      case DIMOFS_BUTTON0: MouseB0 = (dwData & 0x80); break;
      // Button 1 pressed or released
      case DIMOFS_BUTTON1: MouseB1 = (dwData & 0x80); break;
      // Button 2 pressed or released
      case DIMOFS_BUTTON2: MouseB2 = (dwData & 0x80); break;
      }
    }
  }
