/* Replacements for the Borland C++ / DOS runtime that Clonk 3 was written
   against (conio.h, dos.h, bios.h, io.h and the Borland stdlib extras).

   The game code only uses a handful of these functions, so they are
   provided by the SDL2 platform layer under their old names. */

#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Keyboard (conio.h). Keys come from the emulated BIOS keyboard buffer:
// getch() returns the ASCII code, or 0 followed by the scan code for
// extended keys such as the function and cursor keys.
int CompatKbhit(void);
int CompatGetch(void);
#define kbhit CompatKbhit
#define getch CompatGetch

// Timing (dos.h)
void CompatDelay(unsigned ms);
#define delay CompatDelay

// Borland random number generator (stdlib.h)
int  CompatRandom(int num);
void CompatRandomize(void);
#define random(n) CompatRandom((int)(n))
#define randomize CompatRandomize

// Text console output (conio.h), used for the farewell message.
enum COMPATCOLORS { BLACK, BLUE, GREEN, CYAN, RED, MAGENTA, BROWN, LIGHTGRAY,
                    DARKGRAY, LIGHTBLUE, LIGHTGREEN, LIGHTCYAN, LIGHTRED,
                    LIGHTMAGENTA, YELLOW, WHITE };
int  cprintf(const char *fmt, ...);
void textcolor(int color);

// File access. DOS file names are case insensitive and use backslashes;
// CompatFOpen resolves them on the host file system. Text mode reading
// drops carriage returns and stops at the DOS end-of-file mark (^Z) the
// way the Borland runtime did.
FILE *CompatFOpen(const char *fname, const char *mode);
#define fopen CompatFOpen

// Resolves a DOS file name to a host path. Returns 0 if nothing matches
// (the converted name is still written so it can be created).
int CompatResolvePath(const char *dosname, char *hostpath, int maxlen);
