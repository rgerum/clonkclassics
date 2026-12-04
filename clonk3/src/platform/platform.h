/* Interface of the SDL2 platform layer that replaces the DOS hardware
   access of Clonk 3 (VGA mode X, DAC, VESA, mouse driver, Sound Blaster). */

#pragma once

#include <stdint.h>

//------------------------------- Lifetime -----------------------------------

// Changes into the directory holding the game data (C3RGRAFX.GRP etc.):
// the given directory, $CLONK3_DATA, the current directory or the one the
// executable is in. Returns 0 if none of them has the data.
int  PlatformEnterDataDir(const char *hint);
void PlatformInit(void);      // window, renderer, audio; exits on failure
void PlatformShutdown(void);
void PlatformSetQuitHandler(void (*handler)(void)); // called when the window is closed
// Sets the window (and dock/taskbar) icon from an 8 bit image with a 6 bit
// VGA palette; pixels of color index 'transparent' are left out.
void PlatformSetIcon(const uint8_t *pixels, int wdt, int hgt, const uint8_t *pal, int transparent);

//-------------------------------- Events ------------------------------------

void PlatformPump(void);      // process window, keyboard and mouse events
void PlatformIdle(void);      // pump and present; sleeps when nothing happens
void PlatformResetIdle(void); // the program is doing real work (frame shown)

//-------------------------------- Display -----------------------------------

void PlatformSetVisiblePage(int page);
void PlatformWaitRetrace(void); // waits for the next 70 Hz vertical retrace
void PlatformPresentIfDue(void);

// The 256 KB of VGA memory as linear pixels: page p, pixel (x,y) lives at
// p*0x10000 + y*320 + x.
extern uint8_t PlatformVRAM[0x40000];
extern uint8_t PlatformDAC[256][3]; // 6 bit per component like the VGA DAC

// 640x480 linear frame buffer for the VESA title picture.
uint8_t *PlatformHiResBegin(void);
void PlatformHiResEnd(void);

//--------------------------------- Mouse ------------------------------------

// Coordinates are those of the INT 33h mouse driver in mode 13h: x runs
// from 0 to 639 (twice the pixel position), y from 0 to 199.
int  PlatformMouseButtons(void);
int  PlatformMouseX(void);
int  PlatformMouseY(void);
void PlatformMouseSetPos(int x, int y);
void PlatformMouseSetRange(int x1, int y1, int x2, int y2);

//--------------------------------- Sound ------------------------------------

// Plays 8 bit unsigned mono samples. Only one sound plays at a time, like
// on the Sound Blaster; starting a new one stops the old one.
void PlatformPlaySample(const uint8_t *data, uint32_t len, uint32_t freq);
int  PlatformSamplePlaying(void);
void PlatformStopSample(void);

//-------------------------------- Keyboard ----------------------------------

void PlatformPushKey(int scan, int ascii);
