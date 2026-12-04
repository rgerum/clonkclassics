/* Port: the SDL2 video back end of the DDrawX emulation (StdDDraw.cpp).

   4.07 ran full screen in an 8-bit display mode with a flipping primary
   surface. Here the display mode becomes the logical resolution of a
   resizable window: the primary surface (whose memory Flip swaps with the
   back buffer) is converted through the current palette into a streaming
   texture and scaled to the window, by whole multiples when the window is
   large enough, else to fit, always with the nearest pixel.

   The primary is shown when it is flipped. Drawing straight into the
   visible primary, or changing the palette, shows it at once if the last
   update is more than a frame ago; otherwise it waits for the next flip
   or PlatformVideoRefresh (called by the event pump). Main thread only. */

#include <Platform.h>
#include <PlatformSDL.h>
#include <StdDDrawPort.h>

#include <SDL.h>
#include <StdResStr.h>

static SDL_Window *VideoWindow=NULL;
static SDL_Renderer *VideoRenderer=NULL;
static SDL_Texture *VideoTexture=NULL;
static int VideoWdt=0,VideoHgt=0;
static SURFACE VideoPending=NULL;     // primary changed since it was last shown
static SURFACE VideoLastPrimary=NULL; // to redraw it after a resize
static Uint32 VideoLastPresent=0;

const Uint32 VideoMinPresentInterval=28; // ms; the 4.07 frame timer

static void VideoPresent(SURFACE sfcPrimary)
  {
  VideoPending=NULL;
  VideoLastPrimary=sfcPrimary;
  VideoLastPresent=SDL_GetTicks();
  if (!VideoRenderer || !VideoTexture || !sfcPrimary) return;
  // Palette to ARGB
  Uint32 dwColors[256];
  for (int cnt=0; cnt<256; cnt++)
    {
    const BYTE *pe = sfcPrimary->Palette ? sfcPrimary->Palette->Entries[cnt] : NULL;
    dwColors[cnt] = pe ? (0xff000000u | (pe[0]<<16) | (pe[1]<<8) | pe[2]) : 0xff000000u;
    }
  // Convert the primary into the texture
  void *pPixels; int iPitch;
  if (SDL_LockTexture(VideoTexture,NULL,&pPixels,&iPitch)==0)
    {
    int iWdt=SDL_min(VideoWdt,sfcPrimary->Wdt),iHgt=SDL_min(VideoHgt,sfcPrimary->Hgt);
    for (int y=0; y<iHgt; y++)
      {
      const BYTE *pSrc=sfcPrimary->Bits+sfcPrimary->Pitch*y;
      Uint32 *pDst=(Uint32*)((BYTE*)pPixels+iPitch*y);
      for (int x=0; x<iWdt; x++) pDst[x]=dwColors[pSrc[x]];
      }
    SDL_UnlockTexture(VideoTexture);
    }
  // Scale to the window: whole multiples if it fits, else to fit
  int iOutWdt,iOutHgt;
  if (SDL_GetRendererOutputSize(VideoRenderer,&iOutWdt,&iOutHgt)!=0)
    { iOutWdt=VideoWdt; iOutHgt=VideoHgt; }
  SDL_Rect rDest;
  int iScale=SDL_min(iOutWdt/VideoWdt,iOutHgt/VideoHgt);
  if (iScale>=1)
    { rDest.w=VideoWdt*iScale; rDest.h=VideoHgt*iScale; }
  else if (iOutWdt*VideoHgt<iOutHgt*VideoWdt)
    { rDest.w=iOutWdt; rDest.h=VideoHgt*iOutWdt/VideoWdt; }
  else
    { rDest.h=iOutHgt; rDest.w=VideoWdt*iOutHgt/VideoHgt; }
  rDest.x=(iOutWdt-rDest.w)/2; rDest.y=(iOutHgt-rDest.h)/2;
  SDL_SetRenderDrawColor(VideoRenderer,0,0,0,255);
  SDL_RenderClear(VideoRenderer);
  SDL_RenderCopy(VideoRenderer,VideoTexture,NULL,&rDest);
  SDL_RenderPresent(VideoRenderer);
  }

static void VideoClose()
  {
  if (VideoTexture) { SDL_DestroyTexture(VideoTexture); VideoTexture=NULL; }
  if (VideoRenderer) { SDL_DestroyRenderer(VideoRenderer); VideoRenderer=NULL; }
  VideoPending=VideoLastPrimary=NULL;
  VideoWdt=VideoHgt=0;
  if (VideoWindow) SDL_HideWindow(VideoWindow);
  }

static BOOL VideoSetDisplayMode(int iWdt, int iHgt)
  {
  if (!VideoWindow || (iWdt<1) || (iHgt<1)) return FALSE;
  if (VideoTexture) { SDL_DestroyTexture(VideoTexture); VideoTexture=NULL; }
  VideoWdt=iWdt; VideoHgt=iHgt;
  VideoPending=VideoLastPrimary=NULL;
  // Window size: the largest whole multiple that fits on the display
  int iScale=1;
  SDL_Rect rBounds;
  int iDisplay=SDL_GetWindowDisplayIndex(VideoWindow);
  if (SDL_GetDisplayUsableBounds(iDisplay<0 ? 0 : iDisplay,&rBounds)==0)
    iScale=SDL_max(1,SDL_min(rBounds.w*9/10/iWdt,rBounds.h*9/10/iHgt));
  SDL_SetWindowSize(VideoWindow,iWdt*iScale,iHgt*iScale);
  SDL_SetWindowPosition(VideoWindow,SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED);
  // Renderer and texture (nearest pixel scaling)
  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"0");
  if (!VideoRenderer)
    if (!(VideoRenderer=SDL_CreateRenderer(VideoWindow,-1,SDL_RENDERER_ACCELERATED)))
      VideoRenderer=SDL_CreateRenderer(VideoWindow,-1,SDL_RENDERER_SOFTWARE);
  if (VideoRenderer)
    VideoTexture=SDL_CreateTexture(VideoRenderer,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,iWdt,iHgt);
  if (!VideoRenderer || !VideoTexture)
    {
    // Keep running without a picture (headless)
    fprintf(stderr,"SdlVideo: no renderer: %s\n",SDL_GetError());
    }
  SDL_ShowWindow(VideoWindow);
  SDL_RaiseWindow(VideoWindow);
  if (VideoRenderer)
    {
    SDL_SetRenderDrawColor(VideoRenderer,0,0,0,255);
    SDL_RenderClear(VideoRenderer);
    SDL_RenderPresent(VideoRenderer);
    }
  return TRUE;
  }

static void VideoPrimaryChanged(SURFACE sfcPrimary, BOOL fFlip)
  {
  VideoPending=sfcPrimary;
  if (fFlip || (SDL_GetTicks()-VideoLastPresent>=VideoMinPresentInterval))
    VideoPresent(sfcPrimary);
  }

static StdDDrawVideo SdlVideo = { &VideoSetDisplayMode, &VideoPrimaryChanged, &VideoClose };

HWND PlatformCreateMainWindow(const char *szTitle)
  {
  if (VideoWindow) return (HWND) VideoWindow;
  if (!SDL_WasInit(SDL_INIT_VIDEO))
    if (SDL_InitSubSystem(SDL_INIT_VIDEO)!=0)
      { fprintf(stderr,"SdlVideo: %s\n",SDL_GetError()); return NULL; }
  // Hidden until InitDirectDraw sets the display mode
  VideoWindow=SDL_CreateWindow(szTitle ? szTitle : "Clonk 4",
                               SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,640,480,
                               SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
  if (!VideoWindow)
    { fprintf(stderr,"SdlVideo: %s\n",SDL_GetError()); return NULL; }
  DDrawVideo=&SdlVideo;
  return (HWND) VideoWindow;
  }

void PlatformDestroyMainWindow()
  {
  VideoClose();
  if (DDrawVideo==&SdlVideo) DDrawVideo=NULL;
  if (VideoWindow) { SDL_DestroyWindow(VideoWindow); VideoWindow=NULL; }
  }

void PlatformVideoRefresh(BOOL fRedraw)
  {
  if (VideoPending) VideoPresent(VideoPending);
  else if (fRedraw && VideoLastPrimary) VideoPresent(VideoLastPrimary);
  }

// Port: LoadIcon for the window class. A group icon (RT_GROUP_ICON 14) lists
// its images (RT_ICON 3); the largest is decoded (1/4/8-bit DIB with the
// AND mask) and enlarged 4x without smoothing, so the 1998 pixel art stays
// crisp as the macOS Dock icon.
void PlatformSetMainWindowIcon(HINSTANCE hInst, int iIconId)
  {
  if (!VideoWindow || !hInst) return;
  DWORD dwSize=0;
  const BYTE *pGroup=StdFindResource(hInst,(const char*)(uintptr_t)iIconId,(const char*)(uintptr_t)14,&dwSize);
  if (!pGroup || dwSize<6) return;
  int iCount=pGroup[4]|(pGroup[5]<<8), iBest=-1, iBestWdt=0;
  for (int i=0; i<iCount && 6+14*(i+1)<=(int)dwSize; i++)
    {
    const BYTE *pEntry=pGroup+6+14*i;
    int iWdt=pEntry[0] ? pEntry[0] : 256;
    if (iWdt>iBestWdt) { iBestWdt=iWdt; iBest=pEntry[12]|(pEntry[13]<<8); }
    }
  if (iBest<0) return;
  const BYTE *pDib=StdFindResource(hInst,(const char*)(uintptr_t)iBest,(const char*)(uintptr_t)3,&dwSize);
  if (!pDib || dwSize<40) return;
  int32_t iHdr,iWdt,iHgt2; uint16_t wBpp; uint32_t dwColors;
  memcpy(&iHdr,pDib,4); memcpy(&iWdt,pDib+4,4); memcpy(&iHgt2,pDib+8,4);
  memcpy(&wBpp,pDib+14,2); memcpy(&dwColors,pDib+32,4);
  int iHgt=iHgt2/2;
  if (iWdt<=0 || iHgt<=0 || iWdt>256 || iHgt>256 || (wBpp!=1 && wBpp!=4 && wBpp!=8)) return;
  if (!dwColors) dwColors=1u<<wBpp;
  const BYTE *pPal=pDib+iHdr;
  const BYTE *pXor=pPal+4*dwColors;
  int iXorStride=((iWdt*wBpp+31)/32)*4, iAndStride=((iWdt+31)/32)*4;
  const BYTE *pAnd=pXor+iXorStride*iHgt;
  if (pAnd+iAndStride*iHgt>pDib+dwSize) return;
  const int iZoom=4;
  SDL_Surface *pSfc=SDL_CreateRGBSurfaceWithFormat(0,iWdt*iZoom,iHgt*iZoom,32,SDL_PIXELFORMAT_ARGB8888);
  if (!pSfc) return;
  for (int y=0; y<pSfc->h; y++)
    {
    Uint32 *pRow=(Uint32*)((Uint8*)pSfc->pixels+y*pSfc->pitch);
    int sy=iHgt-1-y/iZoom; // DIBs are stored bottom-up
    for (int x=0; x<pSfc->w; x++)
      {
      int sx=x/iZoom, iBit=sx*wBpp;
      int iIndex=(pXor[sy*iXorStride+iBit/8]>>(8-wBpp-iBit%8))&((1<<wBpp)-1);
      BOOL fTransparent=(pAnd[sy*iAndStride+sx/8]>>(7-sx%8))&1;
      const BYTE *pCol=pPal+4*iIndex;
      pRow[x]=fTransparent ? 0 : (0xFF000000u|(pCol[2]<<16)|(pCol[1]<<8)|pCol[0]);
      }
    }
  SDL_SetWindowIcon(VideoWindow,pSfc);
  SDL_FreeSurface(pSfc);
  }
