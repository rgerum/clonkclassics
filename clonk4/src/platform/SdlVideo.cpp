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
