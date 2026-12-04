/* Package 1 visual test: opens the window, starts DDrawX at 640x480, loads
   graphics from Graphics.c4g and Objects.c4g, draws facets, primitives
   and text into the back buffer, flips, and writes the primary surface to
   a BMP file.

     SDL_VIDEODRIVER=dummy gfx_test [data dir] [out.bmp] [--show]

   The data dir holds Graphics.c4g and Objects.c4g (default: original).
   With --show the window stays open for a few seconds. */

#include <C4Include.h>
#include <PlatformSDL.h>
#include <StdDDrawPort.h>

#include <SDL.h>
#include <string>

static BOOL SavePrimary(const char *szFile)
  {
  int pitch,wdt,hgt;
  BYTE pe[256][4];
  BYTE *bits=LockSurface(lpPrimary,pitch,&wdt,&hgt);
  if (!bits) return FALSE;
  DDPaletteGetEntries(lpPalette,0,256,pe[0]);
  FILE *f=fopen(szFile,"wb");
  if (!f) { UnLockSurface(lpPrimary); return FALSE; }
  int rowsz=DWordAligned(wdt);
  BITMAPFILEHEADER fh; BITMAPINFOHEADER ih;
  ZeroMem(&fh,sizeof(fh)); ZeroMem(&ih,sizeof(ih));
  fh.bfType=0x4d42; fh.bfOffBits=sizeof(fh)+sizeof(ih)+256*4; fh.bfSize=fh.bfOffBits+rowsz*hgt;
  ih.biSize=sizeof(ih); ih.biWidth=wdt; ih.biHeight=hgt; ih.biPlanes=1; ih.biBitCount=8;
  ih.biSizeImage=rowsz*hgt; ih.biClrUsed=256;
  fwrite(&fh,sizeof(fh),1,f); fwrite(&ih,sizeof(ih),1,f);
  for (int i=0; i<256; i++) { BYTE q[4]={pe[i][2],pe[i][1],pe[i][0],0}; fwrite(q,4,1,f); }
  BYTE pad[4]={0,0,0,0};
  for (int y=hgt-1; y>=0; y--) { fwrite(bits+pitch*y,wdt,1,f); fwrite(pad,rowsz-wdt,1,f); }
  fclose(f);
  UnLockSurface(lpPrimary);
  return TRUE;
  }

static SURFACE LoadBitmap(C4Group &hGroup, const char *szEntry, BYTE *pPalette=NULL)
  {
  if (!hGroup.AccessEntry(szEntry)) { printf("no entry %s\n",szEntry); return NULL; }
  SURFACE sfc=GroupReadSurface(hGroup,pPalette);
  if (!sfc) printf("cannot read %s\n",szEntry);
  return sfc;
  }

static int Check(BOOL fOK, const char *szWhat)
  {
  if (!fOK) printf("FAILED: %s\n",szWhat);
  return fOK ? 0 : 1;
  }

int main(int argc, char **argv)
  {
  std::string sData = (argc>1) ? argv[1] : "original";
  const char *szOut = (argc>2) ? argv[2] : "gfx_test.bmp";
  BOOL fShow = (argc>3) && SEqual(argv[3],"--show");
  int iErrors=0;

  // Window and DirectDraw
  HWND hWnd=PlatformCreateMainWindow("Clonk 4 gfx test");
  if (!hWnd) { printf("no window\n"); return 1; }
  if (!InitDirectDraw(hWnd,640,480)) { printf("InitDirectDraw failed\n"); return 1; }
  InitFont("MS Sans Serif",10);

  // Graphics
  C4Group GraphicsFile,ObjectsFile,ClonkDef,CastleDef;
  if (!GraphicsFile.Open((sData+"/Graphics.c4g").c_str())) { printf("no Graphics.c4g\n"); return 1; }
  if (!ObjectsFile.Open((sData+"/Objects.c4g").c_str())) { printf("no Objects.c4g\n"); return 1; }
  BYTE bPalette[256*3];
  SURFACE sfcResource=LoadBitmap(GraphicsFile,"Resource.bmp",bPalette);
  SURFACE sfcControl=LoadBitmap(GraphicsFile,"Control.bmp");
  SURFACE sfcWood=LoadBitmap(GraphicsFile,"Wood.bmp");
  SURFACE sfcFire=LoadBitmap(GraphicsFile,"Fire.bmp");
  SURFACE sfcClonk=NULL,sfcCastle=NULL;
  if (ClonkDef.OpenAsChild(&ObjectsFile,"Clonk.c4d")) sfcClonk=LoadBitmap(ClonkDef,"Graphics.bmp");
  if (CastleDef.OpenAsChild(&ObjectsFile,"Castle1.c4d")) sfcCastle=LoadBitmap(CastleDef,"Graphics.bmp");
  iErrors+=Check(sfcResource && sfcControl && sfcWood && sfcFire && sfcClonk && sfcCastle,"load bitmaps");
  if (iErrors) return 1;
  SetPrimaryPalette(bPalette);

  // Background: wood tiles
  lpTarget=lpBack;
  C4Facet fctWood; C4Facet::Set(fctWood,sfcWood,0,0,0,0);
  int iWdt,iHgt; GetSurfaceSize(sfcWood,iWdt,iHgt);
  C4Facet::Set(fctWood,sfcWood,0,0,iWdt,iHgt);
  iErrors+=Check(C4Facet::DrawTile(fctWood,lpBack,0,0,640,480),"DrawTile");

  // A clipped viewport with the castle and clonks
  SetPrimaryClipper(20,20,339,259);
  SetDrawClipper(20,20,339,259);
  SetTextClipper(20,20,320,240);
  DrawBox(lpBack,20,20,339,259,0);
  int iCastleWdt,iCastleHgt; GetSurfaceSize(sfcCastle,iCastleWdt,iCastleHgt);
  C4Facet fctCastle; C4Facet::Set(fctCastle,sfcCastle,0,0,iCastleWdt,iCastleHgt);
  iErrors+=Check(C4Facet::Draw(fctCastle,lpBack,0,0,200,120),"Draw castle (clipped)");
  int iClonkWdt,iClonkHgt; GetSurfaceSize(sfcClonk,iClonkWdt,iClonkHgt);
  C4Facet fctClonk; C4Facet::Set(fctClonk,sfcClonk,0,0,16,20);
  for (int iPhase=0; iPhase<8; iPhase++)
    C4Facet::Draw(fctClonk,lpBack,iPhase,0,30+iPhase*20,200);
  C4Facet::DrawX(fctClonk,lpBack,0,0,40,130,32,40);
  DrawLine(lpBack,10,10,400,300,255);
  StringOut("Clipped text in the viewport window",30,30,255,-1,ALeft);
  NoPrimaryClipper(); NoDrawClipper(); NoTextClipper();

  // Unclipped: frames, lines, polygon, rotation, pattern
  DrawFrame(lpBack,19,19,340,260,255);
  int iVtx[]={420,40, 600,60, 560,200, 450,160};
  DrawPolygon(4,iVtx,4);
  BlitRotate(sfcClonk,0,0,16,20,lpBack,500,240,32,40,4500);
  DefinePattern(sfcWood);
  DrawBox(lpBack,380,300,460,360,0);
  NoPattern();
  DrawBox(lpBack,470,300,550,360,2);
  for (int i=0; i<16; i++) SetPixel(lpBack,560+i,300+i,255);

  // Resource facets, aspect drawing, fire
  C4Facet fctResource; C4Facet::Set(fctResource,sfcResource,0,0,0,0);
  GetSurfaceSize(sfcResource,iWdt,iHgt);
  C4Facet::Set(fctResource,sfcResource,0,0,iHgt,iHgt);
  for (int i=0; i<iWdt/iHgt && i<10; i++)
    C4Facet::Draw(fctResource,lpBack,i,0,20+i*(iHgt+2),280);
  C4Facet::DrawAspect(fctResource,lpBack,1,0,20,330,120,60);
  C4Facet fctFire; GetSurfaceSize(sfcFire,iWdt,iHgt);
  C4Facet::Set(fctFire,sfcFire,0,0,iWdt,iHgt);
  C4Facet::DrawFast(fctFire,lpBack,640-iWdt-4,480-iHgt-4);
  C4Facet fctControl; GetSurfaceSize(sfcControl,iWdt,iHgt);
  C4Facet::Set(fctControl,sfcControl,0,0,iWdt/2,iHgt/2);
  C4Facet::Draw(fctControl,lpBack,0,0,160,400);

  // Text
  int iTWdt,iTHgt;
  TextExtent("Clonk 4|Multi line|text",iTWdt,iTHgt);
  printf("TextHeight %d, extent of 3 lines %dx%d\n",TextHeight(),iTWdt,iTHgt);
  TextOut("Clonk 4|ABCDEFGHIJKLMNOPQRSTUVWXYZ|abcdefghijklmnopqrstuvwxyz|0123456789 !\"#$%&'()*+,-./:;<=>?@[\\]^_`{}~",
          380,370,255,0,ALeft,TRUE);
  StringOut(lpBack,"Right aligned",630,10,255,0,ARight);
  StringOut(lpBack,"Centred \xC4\xD6\xDC \xE4\xF6\xFC \xDF",490,230,255,-1,ACenter);

  // Show it
  PageFlip();
  iErrors+=Check(SavePrimary(szOut),"save primary");
  // What the window shows (palette conversion and scaling)
  if (SDL_Renderer *pRenderer=SDL_GetRenderer((SDL_Window*)hWnd))
    {
    int iOutWdt,iOutHgt;
    SDL_GetRendererOutputSize(pRenderer,&iOutWdt,&iOutHgt);
    SDL_Surface *pShot=SDL_CreateRGBSurfaceWithFormat(0,iOutWdt,iOutHgt,32,SDL_PIXELFORMAT_ARGB8888);
    if (pShot && SDL_RenderReadPixels(pRenderer,NULL,SDL_PIXELFORMAT_ARGB8888,pShot->pixels,pShot->pitch)==0)
      {
      std::string sShot=std::string(szOut)+".window.bmp";
      SDL_SaveBMP(pShot,sShot.c_str());
      printf("window %dx%d saved to %s\n",iOutWdt,iOutHgt,sShot.c_str());
      }
    if (pShot) SDL_FreeSurface(pShot);
    }
  printf("Surfaces created %d, active %d, memory %d\n",SurfacesCreated,SurfacesActive,SurfaceMemory);

  if (fShow)
    {
    Uint32 dwStart=SDL_GetTicks();
    SDL_Event e;
    while (SDL_GetTicks()-dwStart<5000)
      {
      while (SDL_PollEvent(&e))
        if (e.type==SDL_WINDOWEVENT) PlatformVideoRefresh(TRUE);
      SDL_Delay(10);
      }
    }

  // Clean up
  SURFACE sfcs[]={sfcResource,sfcControl,sfcWood,sfcFire,sfcClonk,sfcCastle};
  for (SURFACE sfc : sfcs) DestroySurface(sfc);
  DeInitDirectDraw();
  PlatformDestroyMainWindow();
  iErrors+=Check(SurfacesActive==0,"all surfaces destroyed");
  printf(iErrors ? "gfx_test: %d errors\n" : "gfx_test: ok\n",iErrors);
  return iErrors ? 1 : 0;
  }
