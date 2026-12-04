/* Clonk A.P.E. (Advanced Players Edition), RedWolf Design 1995 */

/* INTRO.CPP: the RedWolf Design logo and the title picture.

   Reconstructed from the CLONK.EXE of the freeware release (overlay
   segment 2716). Function names are from the debug symbol table.
   Changes for the port are marked with "Port:". */

#include <math.h>

#include "clonk.h"

// Brightens the outline of the RedWolf logo and draws the circle around it.
BYTE FlashOutline(void)
  {
  int cnt,cnt2;
  for (cnt=0; cnt<150; cnt++)
    {
    for (cnt2=0; cnt2<25; cnt2++)
      if (DLGPixF(279-cnt,cnt2+71)==5) DLSPixF(279-cnt,cnt2+71,235);
    for (cnt2=0; cnt2<30; cnt2++)
      if (DLGPixF(cnt+130,cnt2+96)==5) DLSPixF(cnt+130,cnt2+96,235);
    DLSPixF((int) (cos((cnt-40)*M_PI/150.0f)*40.0f+80.0f),(int) (98.0f-sin((cnt-40)*M_PI/150.0f)*36.0f),235);
    DLSPixF((int) (cos((cnt-40)*M_PI/150.0f+M_PI)*40.0f+80.0f),(int) (98.0f-sin((cnt-40)*M_PI/150.0f+M_PI)*36.0f),235);
    if (kbhit()) return 1;
    delay(5);
    }
  return 0;
  }

// Flashes the screen white and fades to the given palette.
BYTE FlashLight(DACREG *tpal)
  {
  DACARRAY flash;
  FillMem((BYTE*) flash,768,63);
  ZeroMem((BYTE*) flash,3);
  if (FadeDAC(flash,10)) return 1;
  if (FadeDAC(tpal,10)) return 1;
  return 0;
  }

// Waits wtime hundredths of a second or until a key is pressed.
BYTE Wait(DWRD wtime)
  {
  while (wtime>0)
    {
    delay(10);
    wtime--;
    if (kbhit()) return 1;
    }
  return 0;
  }

BYTE RWDLogo(void)
  {
  DACARRAY zpal,lpal;
  ZeroMem((BYTE*) zpal,768);
  FillMem((BYTE*) &zpal[235],3,63);
  SetDAC(0,256,zpal);
  DLLPage(0); DLPPage(0); DLClPage();
  if (LoadAGC("REDWOLF.AGC",1,35,60,NULL,NULL,(BYTE*) lpal,"CLONK-APE-SCRAM")) return 1;
  DLCPage(1,0);
  DLLPage(0);
  if (!FlashOutline())
    if (!FlashLight(lpal))
      if (!Wait(100))
        {
        ZeroMem((BYTE*) zpal,768);
        if (!FadeDAC(zpal,10)) return 0;
        }
  if (getch()==27) return 1;
  return 0;
  }

// Builds up the title picture from page 1 on page 0 in diagonal stripes
// coming in from the top left and bottom right corners.
BYTE TitleCross(void)
  {
  int cnt,cnt2;
  BYTE pix1,pix2,pix3,pix4;
  for (cnt=0; cnt<520; cnt+=4)
    for (cnt2=0; cnt2<Min(cnt+1,200); cnt2++)
      {
      DLLPage(1);
      pix1=DLGPixF(cnt-cnt2,cnt2);
      pix2=DLGPixF(320-cnt+cnt2,199-cnt2);
      pix3=DLGPixF(cnt-cnt2+1,cnt2);
      pix4=DLGPixF(320-cnt+cnt2-1,199-cnt2);
      DLLPage(0);
      DLSPixF(cnt-cnt2,cnt2,pix1);
      DLSPixF(320-cnt+cnt2,199-cnt2,pix2);
      DLSPixF(cnt-cnt2+1,cnt2,pix3);
      DLSPixF(320-cnt+cnt2-1,199-cnt2,pix4);
      if (kbhit()) return 1;
      }
  return 0;
  }

BYTE APEIntro(void)
  {
  DACARRAY zpal;
  ZeroMem((BYTE*) zpal,768);
  DLClPage();
  if (LoadAGC("TITLE.AGC",1,0,0,NULL,NULL,NULL,"CLONK-APE-SCRAM")) return 1;
  if (!TitleCross())
    if (!Wait(500))
      if (!FadeDAC(zpal,10)) return 0;
  if (getch()==27) return 1;
  return 0;
  }

BYTE Intro(void)
  {
  int inc;
  if (kbhit() && ((inc=getch())==27)) return (BYTE) inc;
  if (BYTE rval=RWDLogo()) return rval;
  return APEIntro();
  }
