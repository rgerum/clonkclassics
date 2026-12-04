/* Port: the SDL2 event pump and the Win32 services around it (window
   messages, SetTimer, timeSetEvent, PostQuitMessage, the DirectInput
   mouse buffer, joyGetPosEx, the config directory). */

#include <Platform.h>
#include <PlatformSDL.h>
#include <PlatformSystem.h>
#include <C4Engine.h>

#include <SDL.h>

//------------------------------------ Quit ---------------------------------------

static BOOL fQuitPosted=FALSE;

void PlatformPostQuitMessage(int iExitCode)
  {
  fQuitPosted=TRUE;
  }

void PlatformShowCursor(BOOL fShow)
  {
  SDL_ShowCursor(fShow ? SDL_ENABLE : SDL_DISABLE);
  }

DWORD PlatformGetTicks()
  {
  return SDL_GetTicks();
  }

void PlatformIdle()
  {
  SDL_Delay(1);
  }

//------------------------------------ Timers -------------------------------------

// Both kinds of timer are polled by the pump. Missed periods collapse into
// one call, as WM_TIMER messages collapse and as GameGo is only a flag.

struct PlatformTimer
  {
  UINT ID;
  UINT Period;
  Uint32 Next;
  void (*Proc)(); // timeSetEvent; NULL for a WM_TIMER timer
  BOOL Active;
  };

const int PlatformMaxTimer = 8;
static PlatformTimer Timers[PlatformMaxTimer];
static UINT NextEventID = 1;

static PlatformTimer *AddTimer(UINT uID, UINT uPeriod, void (*fnProc)())
  {
  if (!uPeriod) return NULL;
  for (int i=0; i<PlatformMaxTimer; i++)
    if (!Timers[i].Active)
      {
      Timers[i].ID=uID; Timers[i].Period=uPeriod; Timers[i].Proc=fnProc;
      Timers[i].Next=SDL_GetTicks()+uPeriod;
      Timers[i].Active=TRUE;
      return &Timers[i];
      }
  return NULL;
  }

static void KillTimer(UINT uID, BOOL fEvent)
  {
  for (int i=0; i<PlatformMaxTimer; i++)
    if (Timers[i].Active && Timers[i].ID==uID && ((Timers[i].Proc!=NULL)==fEvent))
      Timers[i].Active=FALSE;
  }

UINT PlatformSetTimer(UINT uID, UINT uElapse)
  {
  // SetTimer with an existing id replaces that timer
  KillTimer(uID,FALSE);
  return AddTimer(uID,uElapse,NULL) ? uID : 0;
  }

void PlatformKillTimer(UINT uID)
  {
  KillTimer(uID,FALSE);
  }

UINT PlatformTimeSetEvent(UINT uDelay, void (*fnProc)())
  {
  if (!fnProc) return 0;
  UINT uID=NextEventID++;
  return AddTimer(uID,uDelay,fnProc) ? uID : 0;
  }

void PlatformTimeKillEvent(UINT uID)
  {
  KillTimer(uID,TRUE);
  }

BOOL PlatformTestFast(); // SdlTest.cpp
void PlatformTestExecute();

static void ExecuteTimers()
  {
  Uint32 now=SDL_GetTicks();
  // Port: the test harness runs frames as fast as it can: the critical
  // timer is due on every pass
  BOOL fFast=PlatformTestFast();
  for (int i=0; i<PlatformMaxTimer; i++)
    {
    PlatformTimer &t=Timers[i];
    if (fFast && t.Active && t.Proc) { t.Proc(); continue; }
    if (!t.Active || !SDL_TICKS_PASSED(now,t.Next)) continue;
    // Due: catch up on the fixed schedule
    while (SDL_TICKS_PASSED(now,t.Next)) t.Next+=t.Period;
    if (t.Proc) t.Proc();
    else C4WindowProc(hMainWindow,WM_TIMER,t.ID,0);
    }
  }

//------------------------------------ Mouse --------------------------------------

// The DirectInput buffer (DIPROP_BUFFERSIZE 16); events beyond it are lost.
const int MouseBufferSize = 16;
static struct { DWORD Ofs, Data; } MouseBuffer[MouseBufferSize];
static int MouseBufferStart=0, MouseBufferCount=0;
static BOOL MouseOpen=FALSE, MouseAcquired=FALSE;

static void MouseBufferAdd(DWORD dwOfs, DWORD dwData)
  {
  if (!MouseOpen || !MouseAcquired) return;
  if (MouseBufferCount>=MouseBufferSize) return;
  int i=(MouseBufferStart+MouseBufferCount)%MouseBufferSize;
  MouseBuffer[i].Ofs=dwOfs; MouseBuffer[i].Data=dwData;
  MouseBufferCount++;
  }

BOOL PlatformMouseInit()
  {
  MouseOpen=TRUE; MouseAcquired=FALSE;
  MouseBufferStart=MouseBufferCount=0;
  return TRUE;
  }

void PlatformMouseClose()
  {
  MouseOpen=FALSE; MouseAcquired=FALSE;
  MouseBufferStart=MouseBufferCount=0;
  }

void PlatformMouseAcquire(BOOL fAcquire)
  {
  MouseAcquired=fAcquire;
  if (!fAcquire) MouseBufferStart=MouseBufferCount=0;
  }

// Port: the test harness (SdlTest.cpp) feeds the mouse buffer
void PlatformTestMouseEvent(DWORD dwOfs, DWORD dwData)
  {
  MouseBufferAdd(dwOfs,dwData);
  }

BOOL PlatformMouseGetData(DWORD *pdwOfs, DWORD *pdwData)
  {
  if (!MouseBufferCount) return FALSE;
  *pdwOfs=MouseBuffer[MouseBufferStart].Ofs;
  *pdwData=MouseBuffer[MouseBufferStart].Data;
  MouseBufferStart=(MouseBufferStart+1)%MouseBufferSize;
  MouseBufferCount--;
  return TRUE;
  }

//----------------------------------- Keyboard ------------------------------------

// SDL key to Win32 virtual key code (WM_KEYDOWN's wParam). Letters and
// digits follow the keyboard layout as VK codes do; the OEM keys use their
// US/German positions. 0 for keys 4.07 cannot have seen.
static WPARAM SDLKeyToVK(const SDL_Keysym &key)
  {
  SDL_Keycode sym=key.sym;
  if (sym>='a' && sym<='z') return 'A'+(sym-'a');
  if (sym>='0' && sym<='9') return sym;
  switch (key.scancode)
    {
    case SDL_SCANCODE_KP_0: return 0x60;
    case SDL_SCANCODE_KP_1: return 0x61;
    case SDL_SCANCODE_KP_2: return 0x62;
    case SDL_SCANCODE_KP_3: return 0x63;
    case SDL_SCANCODE_KP_4: return 0x64;
    case SDL_SCANCODE_KP_5: return 0x65;
    case SDL_SCANCODE_KP_6: return 0x66;
    case SDL_SCANCODE_KP_7: return 0x67;
    case SDL_SCANCODE_KP_8: return 0x68;
    case SDL_SCANCODE_KP_9: return 0x69;
    case SDL_SCANCODE_KP_MULTIPLY: return 0x6A;
    case SDL_SCANCODE_KP_PLUS: return 0x6B;
    case SDL_SCANCODE_KP_MINUS: return 0x6D;
    case SDL_SCANCODE_KP_PERIOD: return 0x6E;
    case SDL_SCANCODE_KP_DIVIDE: return 0x6F;
    case SDL_SCANCODE_KP_ENTER: return 0x0D;
    case SDL_SCANCODE_BACKSPACE: return 0x08;
    case SDL_SCANCODE_TAB: return 0x09;
    case SDL_SCANCODE_RETURN: return 0x0D;
    case SDL_SCANCODE_LSHIFT: case SDL_SCANCODE_RSHIFT: return 0x10;
    case SDL_SCANCODE_LCTRL: case SDL_SCANCODE_RCTRL: return 0x11;
    case SDL_SCANCODE_PAUSE: return 0x13;
    case SDL_SCANCODE_CAPSLOCK: return 0x14;
    case SDL_SCANCODE_ESCAPE: return 0x1B;
    case SDL_SCANCODE_SPACE: return 0x20;
    case SDL_SCANCODE_PAGEUP: return 0x21;
    case SDL_SCANCODE_PAGEDOWN: return 0x22;
    case SDL_SCANCODE_END: return 0x23;
    case SDL_SCANCODE_HOME: return 0x24;
    case SDL_SCANCODE_LEFT: return 0x25;
    case SDL_SCANCODE_UP: return 0x26;
    case SDL_SCANCODE_RIGHT: return 0x27;
    case SDL_SCANCODE_DOWN: return 0x28;
    case SDL_SCANCODE_INSERT: return 0x2D;
    case SDL_SCANCODE_DELETE: return 0x2E;
    case SDL_SCANCODE_F1: return 0x70;
    case SDL_SCANCODE_F2: return 0x71;
    case SDL_SCANCODE_F3: return 0x72;
    case SDL_SCANCODE_F4: return 0x73;
    case SDL_SCANCODE_F5: return 0x74;
    case SDL_SCANCODE_F6: return 0x75;
    case SDL_SCANCODE_F7: return 0x76;
    case SDL_SCANCODE_F8: return 0x77;
    case SDL_SCANCODE_F9: return 0x78;
    case SDL_SCANCODE_F10: return 0x79;
    case SDL_SCANCODE_F11: return 0x7A;
    case SDL_SCANCODE_F12: return 0x7B;
    case SDL_SCANCODE_NUMLOCKCLEAR: return 0x90;
    case SDL_SCANCODE_SCROLLLOCK: return 0x91;
    case SDL_SCANCODE_NONUSBACKSLASH: return 0xE2; // VK_OEM_102 ('<' on German keyboards)
    default: break;
    }
  // OEM keys: German layout characters first, then the US positions
  switch (sym)
    {
    case 0xF6: return 0xC0; // 'ö' VK_OEM_3
    case 0xE4: return 0xDE; // 'ä' VK_OEM_7
    case 0xFC: return 0xBA; // 'ü' VK_OEM_1
    case 0xDF: return 0xDB; // 'ß' VK_OEM_4
    case '+': return 0xBB;  // VK_OEM_PLUS
    case '#': return 0xBF;  // VK_OEM_2 (German)
    case '^': return 0xDC;  // VK_OEM_5 (German)
    }
  switch (key.scancode)
    {
    case SDL_SCANCODE_SEMICOLON: return 0xBA;
    case SDL_SCANCODE_EQUALS: return 0xBB;
    case SDL_SCANCODE_COMMA: return 0xBC;
    case SDL_SCANCODE_MINUS: return 0xBD;
    case SDL_SCANCODE_PERIOD: return 0xBE;
    case SDL_SCANCODE_SLASH: return 0xBF;
    case SDL_SCANCODE_GRAVE: return 0xC0;
    case SDL_SCANCODE_LEFTBRACKET: return 0xDB;
    case SDL_SCANCODE_BACKSLASH: return 0xDC;
    case SDL_SCANCODE_RIGHTBRACKET: return 0xDD;
    case SDL_SCANCODE_APOSTROPHE: return 0xDE;
    default: break;
    }
  return 0;
  }

//----------------------------------- Joystick ------------------------------------

const int PlatformMaxJoystick = 16; // JOYSTICKID1..16
static SDL_Joystick *Joysticks[PlatformMaxJoystick];

static DWORD JoyAxis(Sint16 iValue)
  {
  // Port: three positions, as a digital pad gives them
  if (iValue < -16384) return 0x00;
  if (iValue > 16384) return 0xFF;
  return 0x80;
  }

BOOL PlatformJoyGetPos(int iID, DWORD &dwXPos, DWORD &dwYPos, DWORD &dwButtons)
  {
  if (iID<0 || iID>=PlatformMaxJoystick) return FALSE;
  if (!SDL_WasInit(SDL_INIT_JOYSTICK)) return FALSE;
  // Reopen a joystick that was unplugged
  if (Joysticks[iID] && !SDL_JoystickGetAttached(Joysticks[iID]))
    { SDL_JoystickClose(Joysticks[iID]); Joysticks[iID]=NULL; }
  if (!Joysticks[iID])
    {
    if (iID>=SDL_NumJoysticks()) return FALSE;
    if (!(Joysticks[iID]=SDL_JoystickOpen(iID))) return FALSE;
    }
  SDL_Joystick *pJoy=Joysticks[iID];
  dwXPos=dwYPos=0x80;
  if (SDL_JoystickNumAxes(pJoy)>=2)
    {
    dwXPos=JoyAxis(SDL_JoystickGetAxis(pJoy,0));
    dwYPos=JoyAxis(SDL_JoystickGetAxis(pJoy,1));
    }
  // The D-pad of many pads is a hat
  if (SDL_JoystickNumHats(pJoy)>=1)
    {
    Uint8 hat=SDL_JoystickGetHat(pJoy,0);
    if (hat & SDL_HAT_LEFT) dwXPos=0x00;
    if (hat & SDL_HAT_RIGHT) dwXPos=0xFF;
    if (hat & SDL_HAT_UP) dwYPos=0x00;
    if (hat & SDL_HAT_DOWN) dwYPos=0xFF;
    }
  dwButtons=0;
  int iButtons=SDL_JoystickNumButtons(pJoy);
  for (int i=0; i<iButtons && i<32; i++)
    if (SDL_JoystickGetButton(pJoy,i)) dwButtons|=(1u<<i);
  return TRUE;
  }

//------------------------------------- Paths -------------------------------------

const char *PlatformConfigPath()
  {
  static char szPath[1024]="";
  if (!szPath[0])
    {
    const char *szEnv=getenv("CLONK4_CONFIG_DIR");
    if (szEnv && szEnv[0])
      {
      SDL_snprintf(szPath,sizeof(szPath),"%s",szEnv);
      size_t len=strlen(szPath);
      if (szPath[len-1]!='/' && len+1<sizeof(szPath)) { szPath[len]='/'; szPath[len+1]=0; }
      }
    else
      {
      char *szPref=SDL_GetPrefPath("RedWolf Design","Clonk 4");
      if (szPref) { SDL_snprintf(szPath,sizeof(szPath),"%s",szPref); SDL_free(szPref); }
      else SDL_snprintf(szPath,sizeof(szPath),"./");
      }
    }
  return szPath;
  }

//----------------------------------- Event pump ----------------------------------

void PlatformMidiPoll(); // SdlAudio.cpp: MM_MCINOTIFY when the song ended

BOOL PlatformPumpEvents()
  {
  if (fQuitPosted) return FALSE;
  SDL_Event event;
  while (!fQuitPosted && SDL_PollEvent(&event))
    switch (event.type)
      {
      case SDL_QUIT:
        // The window is closed: WM_CLOSE, DestroyWindow, WM_DESTROY
        C4WindowProc(hMainWindow,WM_DESTROY,0,0);
        break;
      case SDL_KEYDOWN:
        {
        // Held keys repeat, as WM_KEYDOWN does
        WPARAM vk=SDLKeyToVK(event.key.keysym);
        if (vk) C4WindowProc(hMainWindow,WM_KEYDOWN,vk,0);
        break;
        }
      case SDL_WINDOWEVENT:
        if (event.window.event==SDL_WINDOWEVENT_FOCUS_GAINED)
          C4WindowProc(hMainWindow,WM_ACTIVATEAPP,1,0);
        else if (event.window.event==SDL_WINDOWEVENT_FOCUS_LOST)
          C4WindowProc(hMainWindow,WM_ACTIVATEAPP,0,0);
        break;
      case SDL_MOUSEMOTION:
        if (event.motion.xrel) MouseBufferAdd(DIMOFS_X,(DWORD)event.motion.xrel);
        if (event.motion.yrel) MouseBufferAdd(DIMOFS_Y,(DWORD)event.motion.yrel);
        break;
      case SDL_MOUSEBUTTONDOWN:
      case SDL_MOUSEBUTTONUP:
        {
        DWORD dwData=(event.type==SDL_MOUSEBUTTONDOWN) ? 0x80 : 0x00;
        if (event.button.button==SDL_BUTTON_LEFT) MouseBufferAdd(DIMOFS_BUTTON0,dwData);
        if (event.button.button==SDL_BUTTON_RIGHT) MouseBufferAdd(DIMOFS_BUTTON1,dwData);
        if (event.button.button==SDL_BUTTON_MIDDLE) MouseBufferAdd(DIMOFS_BUTTON2,dwData);
        break;
        }
      default:
        break;
      }
  if (fQuitPosted) return FALSE;
  // Messages from the timers and the MIDI player
  ExecuteTimers();
  if (fQuitPosted) return FALSE;
  PlatformMidiPoll();
  // Port: the test harness
  PlatformTestExecute();
  return !fQuitPosted;
  }
