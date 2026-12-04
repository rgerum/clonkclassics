/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* VGA, DAC, keyboard, mouse and timing on top of SDL2.

   Clonk 2 ran in "mode X": 320x200 with 256 colors and four video pages
   that live in the 256 KB of VGA memory. The game reads pixels back from
   the pages all the time (the battle landscape on page 3 is the collision
   map, and the strategy map is kept as pixels on page 3 too), so the pages
   are emulated as one linear block of memory. Each page starts on a 64 KB
   boundary, and coordinates outside 320x200 wrap around inside that block
   like they did on the real hardware instead of crashing. */

#include "platform.h"

#include <deque>

#include <SDL.h>

//---------------------------- Video Memory ----------------------------------

static BYTE VMem[0x40000];
static BYTE LPg=0, PPg=0;
static BYTE DAC[256][3];

static inline BYTE &VPix(int page, int x, int y)
  {
  return VMem[(unsigned) ((page & 3)*0x10000+y*320+x) & 0x3FFFF];
  }

int VPX1=MxVPX1, VPY1=MxVPY1, VPX2=MxVPX2, VPY2=MxVPY2;

void DLSPixA(int x, int y, BYTE color) { VPix(LPg,x,y)=color; }
BYTE DLGPixA(int x, int y) { return VPix(LPg,x,y); }
void DLLPage(BYTE page) { LPg=page & 3; }

void DLCPage(BYTE fpge, BYTE tpge)
  {
  if ((fpge & 3)!=(tpge & 3)) memcpy(&VPix(tpge,0,0),&VPix(fpge,0,0),64000);
  }

void DLCPageY(BYTE fpge, int fy, BYTE tpge, int ty, int hgt)
  {
  BMove(fpge,0,fy,tpge,0,ty,320,hgt,nullptr);
  }

// Block move between pages. Like the original latch copy, the target x
// position is always snapped to a multiple of four pixels (ASprite keeps
// four pre-shifted copies of each sprite for exactly that reason). With a
// mask, only pixels whose mask bit is set are copied.
void BMove(BYTE fpge, int fx, int fy, BYTE tpge, int tx, int ty, int wdt, int hgt, const BYTE *mask)
  {
  int xcnt,ycnt,bit;
  fx&=~3; tx&=~3;
  if ((fpge & 3)==(tpge & 3) && (ty>fy || (ty==fy && tx>fx))) // overlapping: copy backwards
    {
    for (ycnt=hgt-1; ycnt>=0; ycnt--)
      for (xcnt=wdt-1; xcnt>=0; xcnt--)
        {
        bit=ycnt*wdt+xcnt;
        if (!mask || (mask[bit>>3] & (1<<(bit & 7))))
          VPix(tpge,tx+xcnt,ty+ycnt)=VPix(fpge,fx+xcnt,fy+ycnt);
        }
    return;
    }
  for (ycnt=0; ycnt<hgt; ycnt++)
    for (xcnt=0; xcnt<wdt; xcnt++)
      {
      bit=ycnt*wdt+xcnt;
      if (!mask || (mask[bit>>3] & (1<<(bit & 7))))
        VPix(tpge,tx+xcnt,ty+ycnt)=VPix(fpge,fx+xcnt,fy+ycnt);
      }
  }

//-------------------------------- Display -----------------------------------

static SDL_Window   *Win=nullptr;
static SDL_Renderer *Ren=nullptr;
static SDL_Texture  *Screen=nullptr;  // 320x200, nearest neighbour
static SDL_Texture  *Scaled=nullptr;  // integer upscale, smoothed to the window
static const int UpScale=4;
static SDL_Rect Dest={0,0,320,200};
static double LastPresent=0;
static void (*QuitHook)(void)=nullptr;

static double NowMs(void)
  {
  return SDL_GetPerformanceCounter()*1000.0/SDL_GetPerformanceFrequency();
  }

static void Present(void)
  {
  if (!Ren) return;
  Uint32 pal[256];
  for (int cnt=0; cnt<256; cnt++)
    {
    Uint32 r=DAC[cnt][0] & 63, g=DAC[cnt][1] & 63, b=DAC[cnt][2] & 63;
    pal[cnt]=0xFF000000u | (((r<<2)|(r>>4))<<16) | (((g<<2)|(g>>4))<<8) | ((b<<2)|(b>>4));
    }
  void *pixels; int pitch;
  if (SDL_LockTexture(Screen,nullptr,&pixels,&pitch)==0)
    {
    for (int y=0; y<200; y++)
      {
      Uint32 *row=(Uint32*) ((BYTE*) pixels+y*pitch);
      const BYTE *src=&VPix(PPg,0,y);
      for (int x=0; x<320; x++) row[x]=pal[src[x]];
      }
    SDL_UnlockTexture(Screen);
    }
  // The VGA showed 320x200 on a 4:3 monitor, so pixels were slightly tall.
  int ow,oh;
  SDL_GetRendererOutputSize(Ren,&ow,&oh);
  if (ow*3>oh*4) { Dest.h=oh; Dest.w=oh*4/3; } else { Dest.w=ow; Dest.h=ow*3/4; }
  Dest.x=(ow-Dest.w)/2; Dest.y=(oh-Dest.h)/2;
  SDL_Texture *show=Screen;
  if (Scaled && SDL_SetRenderTarget(Ren,Scaled)==0)
    {
    SDL_RenderCopy(Ren,Screen,nullptr,nullptr);
    SDL_SetRenderTarget(Ren,nullptr);
    show=Scaled;
    }
  SDL_SetRenderDrawColor(Ren,0,0,0,255);
  SDL_RenderClear(Ren);
  SDL_RenderCopy(Ren,show,nullptr,&Dest);
  SDL_RenderPresent(Ren);
  LastPresent=NowMs();
  }

void DLPresentIfDue(void)
  {
  if (NowMs()-LastPresent>=1000.0/70) Present();
  }

void WaitRetrace(void)
  {
  const double period=1000.0/70; // VGA vertical refresh in mode X
  double next=(SDL_floor(NowMs()/period)+1)*period;
  for (;;)
    {
    DLPump();
    double rem=next-NowMs();
    if (rem<=0) break;
    if (rem>2) SDL_Delay((Uint32) rem-1);
    }
  Present();
  }

void DLPPage(BYTE page)
  {
  PPg=page & 3;
  WaitRetrace();
  }

void DLSetQuitHook(void (*hook)(void))
  {
  QuitHook=hook;
  }

int IsVGA(void)
  {
  return 1;
  }

void InitVGA(void)
  {
  if (Win) return;
  SDL_SetHint(SDL_HINT_WINDOWS_DPI_AWARENESS,"permonitorv2");
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER)!=0)
    { fprintf(stderr,"SDL_Init failed: %s\n",SDL_GetError()); exit(1); }
  Win=SDL_CreateWindow("Clonk A.P.E.",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,960,720,
                       SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
  if (!Win) { fprintf(stderr,"Cannot open window: %s\n",SDL_GetError()); exit(1); }
  Ren=SDL_CreateRenderer(Win,-1,SDL_RENDERER_ACCELERATED | SDL_RENDERER_TARGETTEXTURE);
  if (!Ren) Ren=SDL_CreateRenderer(Win,-1,0);
  if (!Ren) { fprintf(stderr,"Cannot create renderer: %s\n",SDL_GetError()); exit(1); }
  Screen=SDL_CreateTexture(Ren,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,320,200);
  SDL_SetTextureScaleMode(Screen,SDL_ScaleModeNearest);
  Scaled=SDL_CreateTexture(Ren,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,320*UpScale,200*UpScale);
  if (Scaled) SDL_SetTextureScaleMode(Scaled,SDL_ScaleModeLinear);
  SDL_ShowCursor(SDL_DISABLE);
  memset(VMem,0,sizeof(VMem));
  memset(DAC,0,sizeof(DAC));
  LPg=PPg=0;
  Present();
  }

void CloseVGA(void)
  {
  if (Scaled) SDL_DestroyTexture(Scaled);
  if (Screen) SDL_DestroyTexture(Screen);
  if (Ren) SDL_DestroyRenderer(Ren);
  if (Win) SDL_DestroyWindow(Win);
  Scaled=Screen=nullptr; Ren=nullptr; Win=nullptr;
  SDL_QuitSubSystem(SDL_INIT_VIDEO);
  }

// Port: DOS programs had no icon. The picture is enlarged 4 times without
// smoothing so the desktop gets a large, sharp icon to scale down.
void DLSetWindowIcon(const char *fname, const char *scram, int x, int y, int size)
  {
  std::vector<BYTE> pix;
  BYTE pal[768];
  WORD wdt,hgt;
  if (!Win || LoadAGCImage(fname,pix,&wdt,&hgt,pal,scram)) return;
  if ((x<0) || (y<0) || (size<=0) || (x+size>wdt) || (y+size>hgt)) return;
  const int zoom=4;
  SDL_Surface *sfc=SDL_CreateRGBSurfaceWithFormat(0,size*zoom,size*zoom,32,SDL_PIXELFORMAT_ARGB8888);
  if (!sfc) return;
  for (int ty=0; ty<sfc->h; ty++)
    {
    Uint32 *row=(Uint32*)((Uint8*)sfc->pixels+ty*sfc->pitch);
    for (int tx=0; tx<sfc->w; tx++)
      {
      const BYTE *col=pal+3*pix[(y+ty/zoom)*wdt+x+tx/zoom];
      row[tx]=0xFF000000u | ((col[0]*255/63)<<16) | ((col[1]*255/63)<<8) | (col[2]*255/63);
      }
    }
  SDL_SetWindowIcon(Win,sfc);
  SDL_FreeSurface(sfc);
  }

//--------------------------------- DAC --------------------------------------

void GetDAC(int first, int num, void *bufptr)
  {
  for (int cnt=0; cnt<num && first+cnt<256; cnt++)
    memcpy((BYTE*) bufptr+3*cnt,DAC[first+cnt],3);
  }

void SetDAC(int first, int num, const void *bufptr)
  {
  for (int cnt=0; cnt<num && first+cnt<256; cnt++)
    memcpy(DAC[first+cnt],(const BYTE*) bufptr+3*cnt,3);
  }

void SetColor(BYTE col, BYTE red, BYTE green, BYTE blue)
  {
  DAC[col][0]=red; DAC[col][1]=green; DAC[col][2]=blue;
  }

BYTE LoadDAC(const char *fname)
  {
  DACARRAY cpal;
  if (!LoadPalette(fname,&cpal,1)) return 0;
  SetDAC(0,256,cpal);
  return 1;
  }

BYTE LoadPalette(const char *fname, DACARRAY *tpal, int num)
  {
  int fhnd;
  if (!DOSOpen(fname,&fhnd)) return 0;
  for (int cnt=0; cnt<num; cnt++)
    if (!DOSRead(fhnd,tpal+cnt,768)) { DOSClose(fhnd); return 0; }
  DOSClose(fhnd);
  return 1;
  }

void FadeDAC(const DACREG *fpal, const DACREG *tpal, int wait)
  {
  DACARRAY crpal;
  int cnt,cnt2,cnt3;
  for (cnt=0; (cnt<100) && !kbhit(); cnt++)
    {
    for (cnt2=0; cnt2<256; cnt2++)
      for (cnt3=0; cnt3<3; cnt3++)
        crpal[cnt2].RGB[cnt3]=fpal[cnt2].RGB[cnt3]+cnt*(tpal[cnt2].RGB[cnt3]-fpal[cnt2].RGB[cnt3])/100;
    SetDAC(0,256,&crpal);
    delay(wait);
    }
  }

// The A.P.E. version (STDVGA.CPP): fades from the current DAC to tpal in 30
// steps and stops when a key is pressed. Returns 1 if a key was pressed.
BYTE FadeDAC(const DACREG *tpal, int wait)
  {
  DACARRAY fpal,crpal;
  int cnt,cnt2,cnt3;
  GetDAC(0,256,fpal);
  for (cnt=0; cnt<30; cnt++)
    {
    for (cnt2=0; cnt2<256; cnt2++)
      for (cnt3=0; cnt3<3; cnt3++)
        crpal[cnt2].RGB[cnt3]=fpal[cnt2].RGB[cnt3]+((tpal[cnt2].RGB[cnt3]-fpal[cnt2].RGB[cnt3])*cnt)/30;
    SetDAC(0,256,&crpal);
    if (kbhit()) return 1;
    delay(wait);
    }
  return 0;
  }

//------------------------------ Keyboard ------------------------------------

// getch() codes as delivered by the DOS BIOS: plain characters, or 0
// followed by a scan code for function and cursor keys.
static std::deque<BYTE> Keys;

static void PushExt(BYTE code) { Keys.push_back(0); Keys.push_back(code); }

static void HandleKey(const SDL_Keysym &ks)
  {
  SDL_Keycode key=ks.sym;
  Uint16 mod=ks.mod;
  if (((key==SDLK_RETURN) && (mod & KMOD_ALT)) || (key==SDLK_F11))
    {
    bool full=SDL_GetWindowFlags(Win) & SDL_WINDOW_FULLSCREEN_DESKTOP;
    SDL_SetWindowFullscreen(Win,full ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);
    return;
    }
  if (mod & (KMOD_CTRL | KMOD_GUI)) return;
  switch (key)
    {
    case SDLK_ESCAPE:    Keys.push_back(27); return;
    case SDLK_RETURN:
    case SDLK_KP_ENTER:  Keys.push_back(13); return;
    case SDLK_BACKSPACE: Keys.push_back(8);  return;
    case SDLK_TAB:       Keys.push_back(9);  return;
    case SDLK_UP:        PushExt(72); return;
    case SDLK_DOWN:      PushExt(80); return;
    case SDLK_LEFT:      PushExt(75); return;
    case SDLK_RIGHT:     PushExt(77); return;
    case SDLK_HOME:      PushExt(71); return;
    case SDLK_END:       PushExt(79); return;
    case SDLK_PAGEUP:    PushExt(73); return;
    case SDLK_PAGEDOWN:  PushExt(81); return;
    case SDLK_INSERT:    PushExt(82); return;
    case SDLK_DELETE:    PushExt(83); return;
    case SDLK_KP_0:      Keys.push_back('0'); return;
    }
  if (Inside(key,SDLK_F1,SDLK_F10)) { PushExt(59+(key-SDLK_F1)); return; }
  if (key==SDLK_KP_MINUS) { Keys.push_back('-'); return; }
  if (key==SDLK_KP_PLUS) { Keys.push_back('+'); return; }
  // German letters, as the code page 437 characters the 3x5 font knows
  bool shift=((mod & KMOD_SHIFT)!=0)!=((mod & KMOD_CAPS)!=0);
  switch (key)
    {
    case 0xE4: Keys.push_back(shift ? 142 : 132); return; // ä Ä
    case 0xF6: Keys.push_back(shift ? 153 : 148); return; // ö Ö
    case 0xFC: Keys.push_back(shift ? 154 : 129); return; // ü Ü
    case 0xDF: Keys.push_back(225); return;               // ß
    }
  if (Inside(key,SDLK_KP_1,SDLK_KP_9)) { Keys.push_back('1'+(key-SDLK_KP_1)); return; }
  if (Inside(key,'a','z'))
    {
    Keys.push_back(shift ? key-32 : key);
    return;
    }
  if (Inside(key,32,126))
    {
    // Shifted digits and punctuation as on a US keyboard; text input is
    // not needed beyond names and file names.
    static const char *plain="1234567890-=[];',./`", *shifted="!@#$%^&*()_+{}:\"<>?~";
    const char *pos=shift ? strchr(plain,(int) key) : nullptr;
    Keys.push_back(pos ? shifted[pos-plain] : (BYTE) key);
    }
  }

// The DOS code polls the keyboard and mouse in tight loops (while
// (Mousebut());). When polls come back to back, sleep a little so such
// loops do not keep a CPU core busy.
static void PollThrottle(void)
  {
  static double last=0;
  double now=NowMs();
  if (now-last<0.5) SDL_Delay(1);
  last=NowMs();
  }

int kbhit(void)
  {
  PollThrottle();
  DLPump();
  DLPresentIfDue();
  return !Keys.empty();
  }

int getch(void)
  {
  while (Keys.empty()) DLIdle();
  BYTE key=Keys.front();
  Keys.pop_front();
  return (char) key;
  }

void delay(unsigned ms)
  {
  double end=NowMs()+ms;
  for (;;)
    {
    DLPump();
    DLPresentIfDue();
    double rem=end-NowMs();
    if (rem<=0) break;
    if (rem>2) SDL_Delay((Uint32) SDL_min(rem-1,10.0));
    }
  }

void DLIdle(void)
  {
  DLPump();
  DLPresentIfDue();
  SDL_Delay(2);
  }

void DLLocalizeKeys(char *kcom)
  {
  static const struct { char def; SDL_Scancode pos; } qwertz[9]=
    { {'y',SDL_SCANCODE_Z}, {'x',SDL_SCANCODE_X}, {'c',SDL_SCANCODE_C},
      {'a',SDL_SCANCODE_A}, {'s',SDL_SCANCODE_S}, {'d',SDL_SCANCODE_D},
      {'q',SDL_SCANCODE_Q}, {'w',SDL_SCANCODE_W}, {'e',SDL_SCANCODE_E} };
  for (int cnt=0; cnt<9; cnt++)
    for (const auto &map : qwertz)
      if (kcom[cnt]==map.def)
        {
        SDL_Keycode key=SDL_GetKeyFromScancode(map.pos);
        if (Inside(key,'a','z')) kcom[cnt]=(char) key;
        break;
        }
  }

//-------------------------------- Mouse -------------------------------------

BYTE MSON=0;
static int MX=160, MY=100;
static BYTE MouseBtn=0, MouseLatch=0;

static void MapMouse(int wx, int wy)
  {
  int ww,wh,ow,oh;
  if (!Win || !Ren) return;
  SDL_GetWindowSize(Win,&ww,&wh);
  SDL_GetRendererOutputSize(Ren,&ow,&oh);
  if (ww<=0 || wh<=0 || Dest.w<=0 || Dest.h<=0) return;
  int px=wx*ow/ww, py=wy*oh/wh;
  MX=BoundBy((px-Dest.x)*320/Dest.w,0,319);
  MY=BoundBy((py-Dest.y)*200/Dest.h,0,199);
  }

int InitMouse(void)
  {
  MSON=1;
  return 2;
  }

int MouseX(void) { DLPump(); DLPresentIfDue(); return MX; }
int MouseY(void) { DLPump(); DLPresentIfDue(); return MY; }

BYTE Mousebut(void) // a click is reported at least once even if released already
  {
  PollThrottle();
  DLPump();
  DLPresentIfDue();
  BYTE but=MouseBtn | MouseLatch;
  MouseLatch=0;
  return but;
  }

//----------------------------- Test Script ----------------------------------

// CLONKAPE_TEST_SCRIPT holds space separated commands that are fed in as if
// typed or clicked, for automated smoke tests (works with
// SDL_VIDEODRIVER=dummy):
//   wait:MS  key:TEXT  enter  esc  f1 .. f10  click:X,Y  rclick:X,Y
//   move:X,Y  shot:FILE.bmp  quit

static void SaveShot(const char *fname)
  {
  SDL_Surface *surf=SDL_CreateRGBSurfaceWithFormat(0,320,200,8,SDL_PIXELFORMAT_INDEX8);
  if (!surf) return;
  SDL_Color cols[256];
  for (int cnt=0; cnt<256; cnt++)
    {
    cols[cnt].r=(DAC[cnt][0] & 63)*255/63; cols[cnt].g=(DAC[cnt][1] & 63)*255/63;
    cols[cnt].b=(DAC[cnt][2] & 63)*255/63; cols[cnt].a=255;
    }
  SDL_SetPaletteColors(surf->format->palette,cols,0,256);
  for (int y=0; y<200; y++) memcpy((BYTE*) surf->pixels+y*surf->pitch,&VPix(PPg,0,y),320);
  SDL_SaveBMP(surf,fname);
  SDL_FreeSurface(surf);
  }

static void RunTestScript(void)
  {
  static const char *script=getenv("CLONKAPE_TEST_SCRIPT");
  static double resume=0;
  static BYTE release=0;
  if (release && NowMs()>=resume) { MouseBtn&=~release; release=0; }
  if (!script || !*script || NowMs()<resume) return;
  while (*script==' ') script++;
  const char *end=strchr(script,' ');
  std::string cmd=end ? std::string(script,end-script) : std::string(script);
  script+=cmd.size();
  std::string arg=(cmd.find(':')!=std::string::npos) ? cmd.substr(cmd.find(':')+1) : "";
  if (!cmd.compare(0,5,"wait:")) resume=NowMs()+atoi(arg.c_str());
  else if (!cmd.compare(0,4,"key:")) for (char c : arg) Keys.push_back(c);
  else if (cmd=="enter") Keys.push_back(13);
  else if (cmd=="esc") Keys.push_back(27);
  else if ((cmd[0]=='f') && Inside(atoi(cmd.c_str()+1),1,10)) PushExt(58+atoi(cmd.c_str()+1));
  else if (!cmd.compare(0,5,"move:") || !cmd.compare(0,6,"click:") || !cmd.compare(0,7,"rclick:"))
    {
    int x=0,y=0;
    sscanf(arg.c_str(),"%d,%d",&x,&y);
    MX=BoundBy(x,0,319); MY=BoundBy(y,0,199);
    if (cmd[0]!='m')
      {
      release=(cmd[0]=='r') ? 2 : 1;
      MouseBtn|=release; MouseLatch|=release;
      resume=NowMs()+100; // hold the button for a moment
      }
    }
  else if (!cmd.compare(0,5,"shot:")) SaveShot(arg.c_str());
  else if (cmd=="quit") { SDL_Event ev; ev.type=SDL_QUIT; SDL_PushEvent(&ev); }
  else if (!cmd.empty()) fprintf(stderr,"CLONKAPE_TEST_SCRIPT: unknown command %s\n",cmd.c_str());
  }

//-------------------------------- Events ------------------------------------

void DLPump(void)
  {
  SDL_Event ev;
  BYTE bit;
  if (!Win) return;
  RunTestScript();
  while (SDL_PollEvent(&ev))
    switch (ev.type)
      {
      case SDL_QUIT:
        if (QuitHook) QuitHook();
        SDL_Quit();
        exit(0);
      case SDL_KEYDOWN:
        HandleKey(ev.key.keysym);
        break;
      case SDL_MOUSEMOTION:
        MapMouse(ev.motion.x,ev.motion.y);
        break;
      case SDL_MOUSEBUTTONDOWN:
      case SDL_MOUSEBUTTONUP:
        MapMouse(ev.button.x,ev.button.y);
        bit=(ev.button.button==SDL_BUTTON_LEFT) ? 1 : (ev.button.button==SDL_BUTTON_RIGHT) ? 2 : 4;
        if (ev.type==SDL_MOUSEBUTTONDOWN) { MouseBtn|=bit; MouseLatch|=bit; }
        else MouseBtn&=~bit;
        break;
      case SDL_WINDOWEVENT:
        LastPresent=0; // redraw at the next opportunity
        break;
      }
  }
