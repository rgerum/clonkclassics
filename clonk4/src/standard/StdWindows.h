/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Port: the few Win32 types the 4.07 Standard library interface uses */

/* The 1998 headers used <Windows.h>, <DDraw.h>, <DInput.h>, <DSound.h> and
   <MMSystem.h>. The port has no Windows API: handles become opaque
   pointers that src/platform gives a meaning (or none), and the plain
   structures keep their Win32 layout where 4.07 stores or reads them (the
   bitmap headers are read from disk). */

#pragma once

#include <Platform.h>

// Port: opaque handles
typedef struct HWND__      *HWND;
typedef struct HINSTANCE__ *HINSTANCE;
typedef HINSTANCE           HMODULE;
typedef struct HDC__       *HDC;
typedef void               *HGDIOBJ; // Port: void* as in Win32, so every GDI handle converts to it
typedef struct HFONT__     *HFONT;
typedef struct HBITMAP__   *HBITMAP;
typedef void               *HANDLE;
typedef LONG                HRESULT;

// Port: the DirectX interfaces 4.07 keeps in globals; the SDL back end
// never dereferences them.
typedef struct IDirectDraw         *LPDIRECTDRAW;
typedef struct IDirectDrawPalette  *LPDIRECTDRAWPALETTE;
typedef struct IDirectDrawClipper  *LPDIRECTDRAWCLIPPER;
typedef struct IDirectInput        *LPDIRECTINPUT;
typedef struct IDirectInputDevice  *LPDIRECTINPUTDEVICE;
typedef struct IDirectSound         IDirectSound;
typedef struct IDirectSoundBuffer   IDirectSoundBuffer;
typedef IDirectSound               *LPDIRECTSOUND;
typedef struct tWAVEFORMATEX        WAVEFORMATEX; // only handled by pointer

struct RECT
  {
  LONG left, top, right, bottom;
  };

struct POINT
  {
  LONG x, y;
  };

// The bitmap file structures, as in <WinGDI.h> (BITMAPFILEHEADER is
// 2-byte packed, 14 bytes).
#pragma pack(push, 2)
struct BITMAPFILEHEADER
  {
  WORD  bfType;
  DWORD bfSize;
  WORD  bfReserved1;
  WORD  bfReserved2;
  DWORD bfOffBits;
  };
#pragma pack(pop)

struct BITMAPINFOHEADER
  {
  DWORD biSize;
  LONG  biWidth;
  LONG  biHeight;
  WORD  biPlanes;
  WORD  biBitCount;
  DWORD biCompression;
  DWORD biSizeImage;
  LONG  biXPelsPerMeter;
  LONG  biYPelsPerMeter;
  DWORD biClrUsed;
  DWORD biClrImportant;
  };

struct RGBQUAD
  {
  BYTE rgbBlue, rgbGreen, rgbRed, rgbReserved;
  };

CHECK_SIZE(BITMAPFILEHEADER, 14);
CHECK_SIZE(BITMAPINFOHEADER, 40);
CHECK_SIZE(RGBQUAD, 4);
