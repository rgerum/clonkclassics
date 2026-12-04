/* SDL2 platform layer: window, display, keyboard, mouse, timing and sound.

   Clonk 3 ran in VGA "mode X" (320x200, 256 colors, four pages in the
   256 KB of video memory) and talked to the hardware directly. The video
   memory is emulated in PlatformVRAM (see vga.cpp); this file shows the
   visible page, feeds the BIOS-style keyboard buffer and the mouse driver
   state, and plays the samples the Sound Blaster code used to play. */

#include <SDL.h>

#include <deque>
#include <filesystem>
#include <string>
#include <vector>

#include "platform.h"
#include "compat.h"

uint8_t PlatformVRAM[0x40000];
uint8_t PlatformDAC[256][3];

//------------------------------- Display ------------------------------------

static SDL_Window   *Win=nullptr;
static SDL_Renderer *Ren=nullptr;
static SDL_Texture  *LoRes=nullptr;   // 320x200, the visible page
static SDL_Texture  *LoResUp=nullptr; // integer upscale of LoRes
static SDL_Texture  *HiRes=nullptr;   // 640x480 VESA title picture
static const int UpScale=4;

static int VisiblePage=0;
static bool HiResMode=false;
static uint8_t HiResBuf[640*480];

static const double RetraceHz=70.086; // VGA 320x200 refresh rate
static uint64_t PerfFreq;
static uint64_t LastPresent=0;

static void Present(void)
  {
  uint32_t pal[256];
  for (int c=0; c<256; c++)
    {
    uint32_t r=PlatformDAC[c][0]&63, g=PlatformDAC[c][1]&63, b=PlatformDAC[c][2]&63;
    r=(r<<2)|(r>>4); g=(g<<2)|(g>>4); b=(b<<2)|(b>>4);
    pal[c]=0xFF000000u|(r<<16)|(g<<8)|b;
    }

  int ww,wh; SDL_GetRendererOutputSize(Ren,&ww,&wh);
  // Keep the 4:3 shape of the CRT picture.
  int dw=ww, dh=ww*3/4;
  if (dh>wh) { dh=wh; dw=wh*4/3; }
  SDL_Rect dst={(ww-dw)/2,(wh-dh)/2,dw,dh};

  void *pixels; int pitch;
  if (HiResMode)
    {
    if (SDL_LockTexture(HiRes,nullptr,&pixels,&pitch)==0)
      {
      for (int y=0; y<480; y++)
        {
        uint32_t *row=(uint32_t*)((uint8_t*)pixels+y*pitch);
        const uint8_t *src=HiResBuf+y*640;
        for (int x=0; x<640; x++) row[x]=pal[src[x]];
        }
      SDL_UnlockTexture(HiRes);
      }
    SDL_SetRenderTarget(Ren,nullptr);
    SDL_SetRenderDrawColor(Ren,0,0,0,255);
    SDL_RenderClear(Ren);
    SDL_RenderCopy(Ren,HiRes,nullptr,&dst);
    }
  else
    {
    if (SDL_LockTexture(LoRes,nullptr,&pixels,&pitch)==0)
      {
      const uint8_t *src=PlatformVRAM+VisiblePage*0x10000;
      for (int y=0; y<200; y++)
        {
        uint32_t *row=(uint32_t*)((uint8_t*)pixels+y*pitch);
        for (int x=0; x<320; x++) row[x]=pal[src[y*320+x]];
        }
      SDL_UnlockTexture(LoRes);
      }
    // Sharp pixels: upscale by an integer factor without filtering, then
    // let the (smoothing) final scale only blend the seams between rows.
    SDL_SetRenderTarget(Ren,LoResUp);
    SDL_RenderCopy(Ren,LoRes,nullptr,nullptr);
    SDL_SetRenderTarget(Ren,nullptr);
    SDL_SetRenderDrawColor(Ren,0,0,0,255);
    SDL_RenderClear(Ren);
    SDL_RenderCopy(Ren,LoResUp,nullptr,&dst);
    }
  SDL_RenderPresent(Ren);
  LastPresent=SDL_GetPerformanceCounter();
  }

void PlatformPresentIfDue(void)
  {
  if (SDL_GetPerformanceCounter()-LastPresent>=(uint64_t)(PerfFreq/RetraceHz)) Present();
  }

void PlatformSetVisiblePage(int page)
  {
  VisiblePage=page & 3;
  }

// The program used to wait for the start of the next vertical retrace,
// which paced the game at no more than 70 frames per second.
void PlatformWaitRetrace(void)
  {
  uint64_t now=SDL_GetPerformanceCounter();
  double period=PerfFreq/RetraceHz;
  uint64_t next=(uint64_t)((uint64_t)(now/period+1)*period);
  for (;;)
    {
    PlatformPump();
    now=SDL_GetPerformanceCounter();
    if (now>=next) break;
    uint64_t ms=(next-now)*1000/PerfFreq;
    if (ms>1) SDL_Delay((Uint32)(ms-1));
    }
  Present();
  PlatformResetIdle();
  }

uint8_t *PlatformHiResBegin(void)
  {
  memset(HiResBuf,0,sizeof(HiResBuf));
  HiResMode=true;
  return HiResBuf;
  }

void PlatformHiResEnd(void)
  {
  HiResMode=false;
  }

//------------------------------- Keyboard -----------------------------------

static std::deque<int> KeyBuf; // BIOS key codes: scan code << 8 | ASCII
static int PendingExtended=-1;
static bool SuppressText=false;

void PlatformPushKey(int scan, int ascii)
  {
  if (KeyBuf.size()<32) KeyBuf.push_back((scan<<8)|(ascii & 0xFF));
  }

static int ExtendedScan(SDL_Keycode key)
  {
  switch (key)
    {
    case SDLK_F1: return 0x3B; case SDLK_F2: return 0x3C; case SDLK_F3: return 0x3D;
    case SDLK_F4: return 0x3E; case SDLK_F5: return 0x3F; case SDLK_F6: return 0x40;
    case SDLK_F7: return 0x41; case SDLK_F8: return 0x42; case SDLK_F9: return 0x43;
    case SDLK_F10: return 0x44; case SDLK_F11: return 0x85; case SDLK_F12: return 0x86;
    case SDLK_UP: return 0x48; case SDLK_DOWN: return 0x50;
    case SDLK_LEFT: return 0x4B; case SDLK_RIGHT: return 0x4D;
    case SDLK_HOME: return 0x47; case SDLK_END: return 0x4F;
    case SDLK_PAGEUP: return 0x49; case SDLK_PAGEDOWN: return 0x51;
    case SDLK_INSERT: return 0x52; case SDLK_DELETE: return 0x53;
    }
  return 0;
  }

// The game switches NumLock on, so the keypad always produces digits.
static int KeypadChar(SDL_Keycode key)
  {
  switch (key)
    {
    case SDLK_KP_0: return '0'; case SDLK_KP_1: return '1'; case SDLK_KP_2: return '2';
    case SDLK_KP_3: return '3'; case SDLK_KP_4: return '4'; case SDLK_KP_5: return '5';
    case SDLK_KP_6: return '6'; case SDLK_KP_7: return '7'; case SDLK_KP_8: return '8';
    case SDLK_KP_9: return '9'; case SDLK_KP_PERIOD: return '.'; case SDLK_KP_PLUS: return '+';
    case SDLK_KP_MINUS: return '-'; case SDLK_KP_MULTIPLY: return '*'; case SDLK_KP_DIVIDE: return '/';
    }
  return 0;
  }

// Characters beyond ASCII that the game knows, in code page 437.
static int UnicodeToCP437(uint32_t cp)
  {
  switch (cp)
    {
    case 0xE4: return 0x84; case 0xF6: return 0x94; case 0xFC: return 0x81;
    case 0xC4: return 0x8E; case 0xD6: return 0x99; case 0xDC: return 0x9A;
    case 0xDF: return 0xE1; case 0xE9: return 0x82; case 0xE8: return 0x8A;
    case 0xE1: return 0xA0; case 0xE0: return 0x85; case 0xF1: return 0xA4;
    }
  return 0;
  }

static void HandleKeyDown(const SDL_KeyboardEvent &ev)
  {
  SDL_Keycode key=ev.keysym.sym;
  int scan=ev.keysym.scancode & 0xFF;
  SuppressText=false;

  if ((key==SDLK_RETURN) && (ev.keysym.mod & KMOD_ALT))
    {
    bool fs=SDL_GetWindowFlags(Win) & SDL_WINDOW_FULLSCREEN_DESKTOP;
    SDL_SetWindowFullscreen(Win,fs ? 0 : SDL_WINDOW_FULLSCREEN_DESKTOP);
    SuppressText=true;
    return;
    }
  if (ev.keysym.mod & KMOD_GUI) return; // leave Cmd shortcuts to the system

  if (int ch=KeypadChar(key)) { PlatformPushKey(scan,ch); SuppressText=true; return; }
  switch (key)
    {
    case SDLK_ESCAPE:    PlatformPushKey(0x01,27); return;
    case SDLK_RETURN:
    case SDLK_KP_ENTER:  PlatformPushKey(0x1C,13); SuppressText=true; return;
    case SDLK_BACKSPACE: PlatformPushKey(0x0E,8);  return;
    case SDLK_TAB:       PlatformPushKey(0x0F,9);  SuppressText=true; return;
    }
  if (int ext=ExtendedScan(key)) { PlatformPushKey(ext,0); return; }
  if ((ev.keysym.mod & KMOD_CTRL) && (key>=SDLK_a) && (key<=SDLK_z))
    PlatformPushKey(scan,key-SDLK_a+1);
  }

static void HandleTextInput(const char *text)
  {
  if (SuppressText) { SuppressText=false; return; }
  const unsigned char *s=(const unsigned char*)text;
  while (*s)
    {
    uint32_t cp; int len;
    if (*s<0x80) { cp=*s; len=1; }
    else if ((*s & 0xE0)==0xC0) { cp=*s & 0x1F; len=2; }
    else if ((*s & 0xF0)==0xE0) { cp=*s & 0x0F; len=3; }
    else { cp=*s & 0x07; len=4; }
    for (int i=1; i<len; i++) { if ((s[i] & 0xC0)!=0x80) { len=i; break; } cp=(cp<<6)|(s[i] & 0x3F); }
    s+=len;
    if ((cp>=32) && (cp<127)) PlatformPushKey(0,(int)cp);
    else if (int c=UnicodeToCP437(cp)) PlatformPushKey(0,c);
    }
  }

int CompatKbhit(void)
  {
  if (PendingExtended>=0) return 1;
  PlatformIdle();
  return !KeyBuf.empty();
  }

int CompatGetch(void)
  {
  if (PendingExtended>=0) { int k=PendingExtended; PendingExtended=-1; return k; }
  while (KeyBuf.empty()) PlatformIdle();
  int key=KeyBuf.front(); KeyBuf.pop_front();
  if ((key & 0xFF)==0) { PendingExtended=key>>8; return 0; }
  return key & 0xFF;
  }

//--------------------------------- Mouse ------------------------------------

static int MouseRX1=0, MouseRY1=0, MouseRX2=639, MouseRY2=199;
static int MouseButtonState=0;
static int MousePX=0, MousePY=0;

static void WindowToDriver(int wx, int wy, int &dx, int &dy)
  {
  int ww,wh; SDL_GetWindowSize(Win,&ww,&wh);
  int dw=ww, dh=ww*3/4;
  if (dh>wh) { dh=wh; dw=wh*4/3; }
  int ox=(ww-dw)/2, oy=(wh-dh)/2;
  dx=(int)((int64_t)(wx-ox)*640/(dw>0 ? dw : 1));
  dy=(int)((int64_t)(wy-oy)*200/(dh>0 ? dh : 1));
  }

static int ClampI(int v, int lo, int hi) { return v<lo ? lo : (v>hi ? hi : v); }

int PlatformMouseButtons(void) { PlatformIdle(); return MouseButtonState; }
int PlatformMouseX(void) { PlatformIdle(); return ClampI(MousePX,MouseRX1,MouseRX2) & ~1; }
int PlatformMouseY(void) { PlatformIdle(); return ClampI(MousePY,MouseRY1,MouseRY2); }

void PlatformMouseSetPos(int x, int y)
  {
  x=ClampI(x,MouseRX1,MouseRX2); y=ClampI(y,MouseRY1,MouseRY2);
  MousePX=x; MousePY=y;
  if (!(SDL_GetWindowFlags(Win) & SDL_WINDOW_INPUT_FOCUS)) return;
  int ww,wh; SDL_GetWindowSize(Win,&ww,&wh);
  int dw=ww, dh=ww*3/4;
  if (dh>wh) { dh=wh; dw=wh*4/3; }
  SDL_WarpMouseInWindow(Win,(ww-dw)/2+(x*dw+dw/2)/640,(wh-dh)/2+(y*dh+dh/2)/200);
  }

void PlatformMouseSetRange(int x1, int y1, int x2, int y2)
  {
  if (x1>x2) { int t=x1; x1=x2; x2=t; }
  if (y1>y2) { int t=y1; y1=y2; y2=t; }
  MouseRX1=ClampI(x1,0,639); MouseRX2=ClampI(x2,0,639);
  MouseRY1=ClampI(y1,0,199); MouseRY2=ClampI(y2,0,199);
  }

//---------------------------- Scripted Input -------------------------------

// For testing: CLONK3_SCRIPT="1500 key 13; 3000 click 160 100; 4000 shot
// a.bmp; 9000 quit" feeds keys (ASCII, or "ext N" for scan codes), mouse
// clicks at screen pixel positions and screenshots at the given times in
// milliseconds after start.

struct ScriptStep { Uint32 at; std::string cmd; int a, b; std::string arg; };
static std::vector<ScriptStep> Script;
static size_t ScriptPos=0;
static int ScriptClick=0; static Uint32 ScriptClickDownAt=0, ScriptClickUpAt=0;

static void SaveShot(const std::string &fname)
  {
  SDL_Surface *surf=SDL_CreateRGBSurfaceWithFormat(0,HiResMode ? 640 : 320,HiResMode ? 480 : 200,32,SDL_PIXELFORMAT_ARGB8888);
  if (!surf) return;
  const uint8_t *src=HiResMode ? HiResBuf : PlatformVRAM+VisiblePage*0x10000;
  int pixels=surf->w*surf->h;
  for (int i=0; i<pixels; i++)
    {
    const uint8_t *c=PlatformDAC[src[i]];
    ((uint32_t*)surf->pixels)[(i/surf->w)*(surf->pitch/4)+i%surf->w]=0xFF000000u|((c[0]*255/63)<<16)|((c[1]*255/63)<<8)|(c[2]*255/63);
    }
  SDL_SaveBMP(surf,fname.c_str());
  SDL_FreeSurface(surf);
  }

static void LoadScript(void)
  {
  const char *env=getenv("CLONK3_SCRIPT");
  if (!env) return;
  std::string all(env);
  size_t pos=0;
  while (pos<all.size())
    {
    size_t end=all.find(';',pos); if (end==std::string::npos) end=all.size();
    char cmd[32]="", arg[256]=""; unsigned at=0; int a=0,b=0;
    std::string step=all.substr(pos,end-pos);
    pos=end+1;
    if (sscanf(step.c_str()," %u %31s",&at,cmd)<2) continue;
    ScriptStep st; st.at=at; st.cmd=cmd; st.a=0; st.b=0;
    if (st.cmd=="key" || st.cmd=="ext") sscanf(step.c_str()," %*u %*s %d",&a);
    if (st.cmd=="click" || st.cmd=="rclick" || st.cmd=="move") sscanf(step.c_str()," %*u %*s %d %d",&a,&b);
    if (st.cmd=="shot") sscanf(step.c_str()," %*u %*s %255s",arg);
    st.a=a; st.b=b; st.arg=arg;
    Script.push_back(st);
    }
  }

static void RunScript(void)
  {
  Uint32 now=SDL_GetTicks();
  // A click moves the mouse first and presses the button a moment later,
  // like a hand would; the menus only look where the mouse rests.
  if (ScriptClick && ScriptClickDownAt && (now>=ScriptClickDownAt)) { MouseButtonState|=ScriptClick; ScriptClickDownAt=0; }
  if (ScriptClick && !ScriptClickDownAt && (now>=ScriptClickUpAt)) { MouseButtonState&=~ScriptClick; ScriptClick=0; }
  while ((ScriptPos<Script.size()) && (Script[ScriptPos].at<=now))
    {
    const ScriptStep &st=Script[ScriptPos++];
    if (st.cmd=="key") PlatformPushKey(0,st.a);
    else if (st.cmd=="ext") PlatformPushKey(st.a,0);
    else if ((st.cmd=="click") || (st.cmd=="rclick") || (st.cmd=="move"))
      {
      MousePX=st.a*2; MousePY=st.b;
      if (st.cmd!="move")
        {
        ScriptClick=(st.cmd=="click") ? 1 : 2;
        ScriptClickDownAt=now+100; ScriptClickUpAt=now+250;
        }
      }
    else if (st.cmd=="shot") SaveShot(st.arg);
    else if (st.cmd=="quit") { PlatformShutdown(); exit(0); }
    }
  }

//--------------------------------- Events -----------------------------------

static void (*QuitHandler)(void)=nullptr;

void PlatformSetQuitHandler(void (*handler)(void)) { QuitHandler=handler; }

void PlatformSetIcon(const uint8_t *pixels, int wdt, int hgt, const uint8_t *pal, int transparent)
  {
  // Center the image in a square and enlarge it without smoothing, so the
  // system shows pixel art instead of a blurred 40x50 sprite.
  const int scale=4, side=(wdt>hgt ? wdt : hgt)*scale;
  SDL_Surface *icon=SDL_CreateRGBSurfaceWithFormat(0,side,side,32,SDL_PIXELFORMAT_RGBA32);
  if (!icon) return;
  SDL_FillRect(icon,NULL,0);
  int ox=(side-wdt*scale)/2, oy=(side-hgt*scale)/2;
  for (int y=0; y<hgt*scale; y++)
    {
    uint8_t *row=(uint8_t*)icon->pixels+(oy+y)*icon->pitch+ox*4;
    for (int x=0; x<wdt*scale; x++, row+=4)
      {
      int c=pixels[(y/scale)*wdt+x/scale];
      if (c==transparent) continue;
      for (int i=0; i<3; i++) row[i]=(uint8_t)((pal[c*3+i]&63)*255/63);
      row[3]=255;
      }
    }
  SDL_SetWindowIcon(Win,icon);
  SDL_FreeSurface(icon);
  }

void PlatformPump(void)
  {
  SDL_Event ev;
  if (!Script.empty()) RunScript();
  while (SDL_PollEvent(&ev))
    switch (ev.type)
      {
      case SDL_QUIT:
        if (QuitHandler) QuitHandler();
        PlatformShutdown();
        exit(0);
      case SDL_KEYDOWN:   HandleKeyDown(ev.key); break;
      case SDL_TEXTINPUT: HandleTextInput(ev.text.text); break;
      case SDL_MOUSEMOTION:
        WindowToDriver(ev.motion.x,ev.motion.y,MousePX,MousePY);
        break;
      case SDL_MOUSEBUTTONDOWN:
      case SDL_MOUSEBUTTONUP:
        {
        int bit=0;
        if (ev.button.button==SDL_BUTTON_LEFT) bit=1;
        if (ev.button.button==SDL_BUTTON_RIGHT) bit=2;
        if (ev.button.button==SDL_BUTTON_MIDDLE) bit=4;
        if (ev.type==SDL_MOUSEBUTTONDOWN) MouseButtonState|=bit; else MouseButtonState&=~bit;
        WindowToDriver(ev.button.x,ev.button.y,MousePX,MousePY);
        break;
        }
      case SDL_WINDOWEVENT:
        if (ev.window.event==SDL_WINDOWEVENT_FOCUS_LOST) MouseButtonState=0;
        if (ev.window.event==SDL_WINDOWEVENT_EXPOSED) Present();
        break;
      }
  }

// The original program polls the keyboard and mouse in tight loops. To
// keep those from burning a CPU core, repeated polls without a frame in
// between start to sleep a little.
static int IdlePolls=0;

void PlatformResetIdle(void) { IdlePolls=0; }

void PlatformIdle(void)
  {
  PlatformPump();
  PlatformPresentIfDue();
  if (++IdlePolls>200) SDL_Delay(1);
  }

void CompatDelay(unsigned ms)
  {
  uint64_t end=SDL_GetPerformanceCounter()+(uint64_t)ms*PerfFreq/1000;
  for (;;)
    {
    PlatformPump();
    PlatformPresentIfDue();
    uint64_t now=SDL_GetPerformanceCounter();
    if (now>=end) break;
    uint64_t left=(end-now)*1000/PerfFreq;
    SDL_Delay(left>2 ? 2 : (left>0 ? (Uint32)left : 0));
    }
  PlatformResetIdle();
  }

//--------------------------------- Sound ------------------------------------

static SDL_AudioDeviceID AudioDev=0;
static int AudioRate=44100;
static const uint8_t *SmpData=nullptr;
static uint32_t SmpLen=0;
static uint64_t SmpPos=0;  // 32.32 fixed point position in the sample
static uint64_t SmpStep=0;

static void AudioCallback(void *, Uint8 *stream, int len)
  {
  int16_t *out=(int16_t*)stream;
  int n=len/2;
  for (int i=0; i<n; i++)
    {
    int16_t v=0;
    if (SmpData)
      {
      uint32_t ip=(uint32_t)(SmpPos>>32);
      if (ip+1<SmpLen)
        {
        int a=SmpData[ip]-128, b=SmpData[ip+1]-128;
        int f=(int)((SmpPos>>16) & 0xFFFF);
        v=(int16_t)(((a<<16)+(b-a)*f)>>8);
        SmpPos+=SmpStep;
        }
      else
        SmpData=nullptr;
      }
    out[i]=v;
    }
  }

void PlatformPlaySample(const uint8_t *data, uint32_t len, uint32_t freq)
  {
  if (!AudioDev || !data || !len || !freq) return;
  SDL_LockAudioDevice(AudioDev);
  SmpData=data; SmpLen=len; SmpPos=0;
  SmpStep=((uint64_t)freq<<32)/AudioRate;
  SDL_UnlockAudioDevice(AudioDev);
  }

int PlatformSamplePlaying(void)
  {
  if (!AudioDev) return 0;
  SDL_LockAudioDevice(AudioDev);
  int playing=SmpData!=nullptr;
  SDL_UnlockAudioDevice(AudioDev);
  return playing;
  }

void PlatformStopSample(void)
  {
  if (!AudioDev) return;
  SDL_LockAudioDevice(AudioDev);
  SmpData=nullptr;
  SDL_UnlockAudioDevice(AudioDev);
  }

//------------------------------- Lifetime -----------------------------------

static bool HasGameData(const std::string &dir)
  {
  char probe[1024];
  std::string name=dir.empty() ? std::string("C3RGRAFX.GRP") : dir+"/C3RGRAFX.GRP";
  return CompatResolvePath(name.c_str(),probe,sizeof(probe));
  }

int PlatformEnterDataDir(const char *hint)
  {
  std::vector<std::string> cands;
  if (hint) cands.push_back(hint);
  if (const char *env=getenv("CLONK3_DATA")) cands.push_back(env);
  cands.push_back(".");
  if (char *base=SDL_GetBasePath())
    {
    std::string b(base); SDL_free(base);
    cands.push_back(b);
    cands.push_back(b+"../Resources"); // macOS application bundle
    }
  for (const std::string &dir : cands)
    if (HasGameData(dir))
      {
      char path[1024];
      CompatResolvePath(dir.c_str(),path,sizeof(path));
      std::error_code ec;
      std::filesystem::current_path(path,ec);
      if (!ec) return 1;
      }
  return 0;
  }

void PlatformInit(void)
  {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER)!=0)
    { fprintf(stderr,"SDL_Init failed: %s\n",SDL_GetError()); exit(1); }
  PerfFreq=SDL_GetPerformanceFrequency();

  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"1");
  Win=SDL_CreateWindow("Clonk 3 Radikal",SDL_WINDOWPOS_CENTERED,SDL_WINDOWPOS_CENTERED,
                       1280,960,SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
  if (!Win) { fprintf(stderr,"SDL_CreateWindow failed: %s\n",SDL_GetError()); exit(1); }
  SDL_SetWindowMinimumSize(Win,320,240);
  Ren=SDL_CreateRenderer(Win,-1,SDL_RENDERER_ACCELERATED | SDL_RENDERER_TARGETTEXTURE);
  if (!Ren) Ren=SDL_CreateRenderer(Win,-1,SDL_RENDERER_TARGETTEXTURE);
  if (!Ren) { fprintf(stderr,"SDL_CreateRenderer failed: %s\n",SDL_GetError()); exit(1); }

  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"0");
  LoRes=SDL_CreateTexture(Ren,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,320,200);
  HiRes=SDL_CreateTexture(Ren,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_STREAMING,640,480);
  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY,"1");
  LoResUp=SDL_CreateTexture(Ren,SDL_PIXELFORMAT_ARGB8888,SDL_TEXTUREACCESS_TARGET,320*UpScale,200*UpScale);
  if (!LoRes || !HiRes || !LoResUp)
    { fprintf(stderr,"SDL_CreateTexture failed: %s\n",SDL_GetError()); exit(1); }

  SDL_ShowCursor(SDL_DISABLE); // the game draws its own mouse cursor
  SDL_StartTextInput();

  if (SDL_InitSubSystem(SDL_INIT_AUDIO)==0)
    {
    SDL_AudioSpec want, have;
    SDL_zero(want);
    want.freq=44100; want.format=AUDIO_S16SYS; want.channels=1; want.samples=512;
    want.callback=AudioCallback;
    AudioDev=SDL_OpenAudioDevice(nullptr,0,&want,&have,SDL_AUDIO_ALLOW_FREQUENCY_CHANGE);
    if (AudioDev) { AudioRate=have.freq; SDL_PauseAudioDevice(AudioDev,0); }
    else fprintf(stderr,"No sound: %s\n",SDL_GetError());
    }

  LoadScript();
  Present();
  }

void PlatformShutdown(void)
  {
  if (AudioDev) { SDL_CloseAudioDevice(AudioDev); AudioDev=0; }
  if (Ren) { SDL_DestroyRenderer(Ren); Ren=nullptr; }
  if (Win) { SDL_DestroyWindow(Win); Win=nullptr; }
  SDL_Quit();
  }
