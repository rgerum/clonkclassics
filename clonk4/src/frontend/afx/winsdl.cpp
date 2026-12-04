/* Port: the SDL window, input and the program entry (package A) */

/* AFX.md "Coordinates and the SDL window": one SDL window shows the desktop
   window (without frame; the OS title bar has its caption) and every other
   visible top-level window on top. SDL events become posted input
   messages (mouse to the capture window or the window under the cursor,
   keys and text to the focus window), and main() replaces WinMain. */

#include "stdafx.h"
#include "afxwnd_impl.h"
#include "afxcore_impl.h"

#include <PlatformSDL.h>
#include <StdResStr.h>

#include <SDL.h>

#include <map>
#include <string>
#ifndef _WIN32
#include <unistd.h>
#endif

//==================================================================================
// The SDL window and presentation
//==================================================================================

namespace
  {
  SDL_Window *g_pWindow = NULL;
  SDL_Renderer *g_pRenderer = NULL;
  SDL_Texture *g_pTexture = NULL;
  int g_iTexWdt = 0, g_iTexHgt = 0;
  int g_iScale = 1;
  BOOL g_fWindowShown = FALSE;
  int g_iWndWdt = 0, g_iWndHgt = 0;
  AfxSurface *g_pScreen = NULL;
  DWORD g_dwFrames = 0;
  BOOL g_fVideo = FALSE;
  }

BOOL AfxInitVideo()
  {
  if (g_fVideo) return TRUE;
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER | SDL_INIT_EVENTS) != 0)
    {
    fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
    return FALSE;
    }
  // Sound and game pads are optional
  SDL_InitSubSystem(SDL_INIT_AUDIO);
  SDL_InitSubSystem(SDL_INIT_JOYSTICK);
  const char *szScale = getenv("CLONK4FE_SCALE");
  g_iScale = szScale ? atoi(szScale) : 1;
  if (g_iScale < 1) g_iScale = 1;
  if (g_iScale > 8) g_iScale = 8;
  g_pWindow = SDL_CreateWindow("Clonk 4", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               640 * g_iScale, 480 * g_iScale, SDL_WINDOW_HIDDEN | SDL_WINDOW_ALLOW_HIGHDPI);
  if (!g_pWindow)
    {
    fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
    return FALSE;
    }
  SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
  g_pRenderer = SDL_CreateRenderer(g_pWindow, -1, SDL_RENDERER_ACCELERATED);
  if (!g_pRenderer) g_pRenderer = SDL_CreateRenderer(g_pWindow, -1, SDL_RENDERER_SOFTWARE);
  // Without a renderer (some headless setups) nothing is shown; the
  // composed screen and screenshots still work
  SDL_StartTextInput();
  g_fVideo = TRUE;
  return TRUE;
  }

void AfxDeinitVideo()
  {
  if (!g_fVideo) return;
  if (g_pTexture) { SDL_DestroyTexture(g_pTexture); g_pTexture = NULL; }
  if (g_pRenderer) { SDL_DestroyRenderer(g_pRenderer); g_pRenderer = NULL; }
  if (g_pWindow) { SDL_DestroyWindow(g_pWindow); g_pWindow = NULL; }
  if (g_pScreen) { AfxSurfaceDestroy(g_pScreen); g_pScreen = NULL; }
  g_fVideo = FALSE;
  SDL_Quit();
  }

// Port: the icon the main window got with WM_SETICON (CMainDlg sets icon 155,
// the "C4" logo) becomes the SDL window icon, which on macOS is also the Dock
// icon. The 32x32 16-colour icon is enlarged 4x without smoothing, so the
// Dock shows crisp pixels instead of a blurred picture.
static void ApplyWindowIcon(HICON hIcon)
  {
  static HICON hApplied = NULL;
  if (!hIcon || hIcon == hApplied || !hIcon->pImage) return;
  hApplied = hIcon;
  const int iZoom = 4;
  const AfxSurface *pImg = hIcon->pImage;
  SDL_Surface *pSfc = SDL_CreateRGBSurfaceWithFormat(0, pImg->Wdt * iZoom, pImg->Hgt * iZoom, 32, SDL_PIXELFORMAT_ARGB8888);
  if (!pSfc) return;
  for (int y = 0; y < pSfc->h; y++)
    {
    Uint32 *pRow = (Uint32 *)((Uint8 *)pSfc->pixels + y * pSfc->pitch);
    for (int x = 0; x < pSfc->w; x++)
      {
      DWORD px = pImg->Pixels[(y / iZoom) * pImg->Pitch + x / iZoom];
      pRow[x] = (px & AFX_PIXEL_TRANSPARENT) ? 0 : (0xFF000000 | (px & 0xFFFFFF));
      }
    }
  SDL_SetWindowIcon(g_pWindow, pSfc);
  SDL_FreeSurface(pSfc);
  }

void AfxUpdateMainWindow()
  {
  if (!g_pWindow) return;
  HWND hDesktop = AfxGetDesktopWnd();
  if (!hDesktop)
    {
    if (g_fWindowShown) { SDL_HideWindow(g_pWindow); g_fWindowShown = FALSE; }
    return;
    }
  int iWdt = hDesktop->rcWindow.right - hDesktop->rcWindow.left;
  int iHgt = hDesktop->rcWindow.bottom - hDesktop->rcWindow.top;
  if (iWdt < 1) iWdt = 1;
  if (iHgt < 1) iHgt = 1;
  if (iWdt != g_iWndWdt || iHgt != g_iWndHgt)
    {
    g_iWndWdt = iWdt; g_iWndHgt = iHgt;
    SDL_SetWindowSize(g_pWindow, iWdt * g_iScale, iHgt * g_iScale);
    if (!g_fWindowShown) SDL_SetWindowPosition(g_pWindow, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    }
  ApplyWindowIcon(hDesktop->hIcon[1] ? hDesktop->hIcon[1] : hDesktop->hIcon[0]);
  std::string strTitle = AfxAnsiToUtf8(hDesktop->strText.c_str());
  if (strTitle != SDL_GetWindowTitle(g_pWindow)) SDL_SetWindowTitle(g_pWindow, strTitle.c_str());
  if (!g_fWindowShown)
    {
    SDL_ShowWindow(g_pWindow);
    // Port: Windows activated a newly shown top-level window; macOS does not
    // bring an app started from a terminal to the front by itself. This also
    // brings the frontend back after a round in the engine.
    SDL_RaiseWindow(g_pWindow);
    g_fWindowShown = TRUE;
    }
  AfxScreenChanged();
  }

// Composes the visible top-level windows (bottom first) onto the screen
static void Compose()
  {
  HWND hDesktop = AfxGetDesktopWnd();
  int iWdt = hDesktop ? hDesktop->rcWindow.right - hDesktop->rcWindow.left : 640;
  int iHgt = hDesktop ? hDesktop->rcWindow.bottom - hDesktop->rcWindow.top : 480;
  if (iWdt < 1) iWdt = 1;
  if (iHgt < 1) iHgt = 1;
  if (!g_pScreen) g_pScreen = AfxSurfaceCreate(iWdt, iHgt);
  else if (g_pScreen->Wdt != iWdt || g_pScreen->Hgt != iHgt) AfxSurfaceResize(g_pScreen, iWdt, iHgt);
  // The Win95 desktop teal where no window is
  DWORD dwDesktop = AfxColorToPixel(AfxSysColorRef(COLOR_BACKGROUND));
  for (int y = 0; y < g_pScreen->Hgt; y++)
    {
    DWORD *p = g_pScreen->Pixels + (size_t)y * g_pScreen->Pitch;
    for (int x = 0; x < g_pScreen->Wdt; x++) p[x] = dwDesktop;
    }
  for (HWND hWnd : AfxTopLevelWindows())
    {
    if (!(hWnd->dwStyle & WS_VISIBLE) || !hWnd->pSurface || hWnd->fDestroying) continue;
    AfxSurface *pSrc = hWnd->pSurface;
    int x0 = hWnd->rcWindow.left, y0 = hWnd->rcWindow.top;
    int w = std::min<int>(pSrc->Wdt, hWnd->rcWindow.right - hWnd->rcWindow.left);
    int h = std::min<int>(pSrc->Hgt, hWnd->rcWindow.bottom - hWnd->rcWindow.top);
    for (int y = 0; y < h; y++)
      {
      int ty = y0 + y;
      if (ty < 0 || ty >= g_pScreen->Hgt) continue;
      const DWORD *ps = pSrc->Pixels + (size_t)y * pSrc->Pitch;
      DWORD *pd = g_pScreen->Pixels + (size_t)ty * g_pScreen->Pitch;
      int xs = std::max(0, -x0), xe = std::min(w, g_pScreen->Wdt - x0);
      for (int x = xs; x < xe; x++) pd[x0 + x] = ps[x] & 0x00FFFFFF;
      }
    }
  }

void AfxPresent(BOOL fForce)
  {
  g_dwFrames++;
  if (!AfxTakeScreenDirty() && !fForce) return;
  Compose();
  if (!g_pRenderer || !g_fWindowShown) return;
  if (!g_pTexture || g_iTexWdt != g_pScreen->Wdt || g_iTexHgt != g_pScreen->Hgt)
    {
    if (g_pTexture) SDL_DestroyTexture(g_pTexture);
    g_pTexture = SDL_CreateTexture(g_pRenderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, g_pScreen->Wdt, g_pScreen->Hgt);
    g_iTexWdt = g_pScreen->Wdt; g_iTexHgt = g_pScreen->Hgt;
    }
  if (!g_pTexture) return;
  SDL_UpdateTexture(g_pTexture, NULL, g_pScreen->Pixels, g_pScreen->Pitch * 4);
  SDL_RenderSetLogicalSize(g_pRenderer, g_pScreen->Wdt, g_pScreen->Hgt);
  SDL_SetRenderDrawColor(g_pRenderer, 0, 0, 0, 255);
  SDL_RenderClear(g_pRenderer);
  SDL_RenderCopy(g_pRenderer, g_pTexture, NULL, NULL);
  SDL_RenderPresent(g_pRenderer);
  }

const AfxSurface *AfxGetScreen()
  {
  Compose();
  return g_pScreen;
  }

DWORD AfxGetFrameCount()
  {
  return g_dwFrames;
  }

BOOL AfxSaveScreenshot(const char *szFilename)
  {
  // Paint what is pending first, so the shot shows the current state
  AfxPaintPending();
  const AfxSurface *pSfc = AfxGetScreen();
  if (!pSfc || !szFilename) return FALSE;
  FILE *fh = fopen(szFilename, "wb");
  if (!fh) return FALSE;
  int iRow = (pSfc->Wdt * 3 + 3) & ~3;
  DWORD dwImage = (DWORD)iRow * pSfc->Hgt;
  BYTE hdr[54];
  memset(hdr, 0, sizeof(hdr));
  auto Put16 = [&hdr](int off, WORD v) { hdr[off] = (BYTE)v; hdr[off + 1] = (BYTE)(v >> 8); };
  auto Put32 = [&hdr](int off, DWORD v) { for (int i = 0; i < 4; i++) hdr[off + i] = (BYTE)(v >> (8 * i)); };
  hdr[0] = 'B'; hdr[1] = 'M';
  Put32(2, 54 + dwImage);
  Put32(10, 54);
  Put32(14, 40);
  Put32(18, (DWORD)pSfc->Wdt);
  Put32(22, (DWORD)pSfc->Hgt);
  Put16(26, 1);
  Put16(28, 24);
  Put32(34, dwImage);
  Put32(38, 2835); Put32(42, 2835);
  fwrite(hdr, 1, 54, fh);
  std::vector<BYTE> row(iRow, 0);
  for (int y = pSfc->Hgt - 1; y >= 0; y--)
    {
    const DWORD *p = pSfc->Pixels + (size_t)y * pSfc->Pitch;
    for (int x = 0; x < pSfc->Wdt; x++)
      {
      row[x * 3] = (BYTE)p[x];
      row[x * 3 + 1] = (BYTE)(p[x] >> 8);
      row[x * 3 + 2] = (BYTE)(p[x] >> 16);
      }
    fwrite(row.data(), 1, iRow, fh);
    }
  fclose(fh);
  return TRUE;
  }

//==================================================================================
// Cursor
//==================================================================================

namespace
  {
  HCURSOR g_hCursor = NULL;
  int g_iCursorCount = 0;
  std::map<HCURSOR, SDL_Cursor*> &CursorCache() { static std::map<HCURSOR, SDL_Cursor*> m; return m; }
  SDL_Cursor *SystemCursor(SDL_SystemCursor id)
    {
    static SDL_Cursor *Cursors[SDL_NUM_SYSTEM_CURSORS] = { NULL };
    if (!Cursors[id]) Cursors[id] = SDL_CreateSystemCursor(id);
    return Cursors[id];
    }
  }

void AfxUpdateCursor()
  {
  if (!g_fVideo) return;
  SDL_Cursor *pCursor = NULL;
  CWinApp *pApp = AfxGetApp();
  if (pApp && pApp->m_nWaitCursorCount > 0) pCursor = SystemCursor(SDL_SYSTEM_CURSOR_WAIT);
  else if (g_hCursor)
    {
    UINT nStock = g_hCursor->nStockId;
    if (nStock == (UINT)(UINT_PTR)IDC_WAIT) pCursor = SystemCursor(SDL_SYSTEM_CURSOR_WAIT);
    else if (nStock == (UINT)(UINT_PTR)IDC_IBEAM) pCursor = SystemCursor(SDL_SYSTEM_CURSOR_IBEAM);
    else if (nStock == (UINT)(UINT_PTR)IDC_CROSS) pCursor = SystemCursor(SDL_SYSTEM_CURSOR_CROSSHAIR);
    else if (nStock == (UINT)(UINT_PTR)IDC_SIZEALL) pCursor = SystemCursor(SDL_SYSTEM_CURSOR_SIZEALL);
    else if (nStock == (UINT)(UINT_PTR)IDC_NO) pCursor = SystemCursor(SDL_SYSTEM_CURSOR_NO);
    else if (!nStock && g_hCursor->pImage)
      {
      // A cursor from the resources
      auto it = CursorCache().find(g_hCursor);
      if (it != CursorCache().end()) pCursor = it->second;
      else
        {
        AfxSurface *pImg = g_hCursor->pImage;
        SDL_Surface *pSfc = SDL_CreateRGBSurfaceWithFormat(0, pImg->Wdt, pImg->Hgt, 32, SDL_PIXELFORMAT_ARGB8888);
        if (pSfc)
          {
          for (int y = 0; y < pImg->Hgt; y++)
            {
            const DWORD *ps = pImg->Pixels + (size_t)y * pImg->Pitch;
            Uint32 *pd = (Uint32*)((BYTE*)pSfc->pixels + y * pSfc->pitch);
            for (int x = 0; x < pImg->Wdt; x++)
              pd[x] = (ps[x] & AFX_PIXEL_TRANSPARENT) ? 0 : (0xFF000000 | (ps[x] & 0xFFFFFF));
            }
          pCursor = SDL_CreateColorCursor(pSfc, g_hCursor->ptHotspot.x, g_hCursor->ptHotspot.y);
          SDL_FreeSurface(pSfc);
          }
        CursorCache()[g_hCursor] = pCursor;
        }
      }
    }
  if (!pCursor) pCursor = SystemCursor(SDL_SYSTEM_CURSOR_ARROW);
  if (pCursor && SDL_GetCursor() != pCursor) SDL_SetCursor(pCursor);
  }

HCURSOR SetCursor(HCURSOR hCursor)
  {
  HCURSOR hOld = g_hCursor;
  g_hCursor = hCursor;
  AfxUpdateCursor();
  return hOld;
  }

int ShowCursor(BOOL bShow)
  {
  g_iCursorCount += bShow ? 1 : -1;
  if (g_fVideo) SDL_ShowCursor(g_iCursorCount >= 0 ? SDL_ENABLE : SDL_DISABLE);
  return g_iCursorCount;
  }

void MessageBeep(UINT)
  {
  // Port: no system sounds
  }

//==================================================================================
// Text conversion
//==================================================================================

static const WORD Cp1252High[32] =
  {
  0x20AC,0,0x201A,0x0192,0x201E,0x2026,0x2020,0x2021,0x02C6,0x2030,0x0160,0x2039,0x0152,0,0x017D,0,
  0,0x2018,0x2019,0x201C,0x201D,0x2022,0x2013,0x2014,0x02DC,0x2122,0x0161,0x203A,0x0153,0,0x017E,0x0178
  };

static char UnicodeToAnsi(unsigned c)
  {
  if (c < 0x80 || (c >= 0xA0 && c < 0x100)) return (char)c;
  for (int i = 0; i < 32; i++) if (Cp1252High[i] && Cp1252High[i] == c) return (char)(0x80 + i);
  return '?';
  }

std::string AfxWideToAnsi(const WORD *pwsz, size_t nLen)
  {
  std::string s;
  for (size_t i = 0; i < nLen && pwsz[i]; i++) s += UnicodeToAnsi(pwsz[i]);
  return s;
  }

std::string AfxUtf8ToAnsi(const char *szUtf8)
  {
  std::string s;
  const BYTE *p = (const BYTE*)szUtf8;
  while (p && *p)
    {
    unsigned c = *p++;
    int n = 0;
    if (c >= 0xF0) { c &= 0x07; n = 3; }
    else if (c >= 0xE0) { c &= 0x0F; n = 2; }
    else if (c >= 0xC0) { c &= 0x1F; n = 1; }
    for (; n > 0 && (*p & 0xC0) == 0x80; n--) c = (c << 6) | (*p++ & 0x3F);
    s += UnicodeToAnsi(c);
    }
  return s;
  }

std::string AfxAnsiToUtf8(const char *szAnsi)
  {
  std::string s;
  for (const BYTE *p = (const BYTE*)szAnsi; p && *p; p++)
    {
    unsigned c = *p;
    if (c >= 0x80 && c < 0xA0) c = Cp1252High[c - 0x80] ? Cp1252High[c - 0x80] : '?';
    if (c < 0x80) s += (char)c;
    else if (c < 0x800) { s += (char)(0xC0 | (c >> 6)); s += (char)(0x80 | (c & 0x3F)); }
    else { s += (char)(0xE0 | (c >> 12)); s += (char)(0x80 | ((c >> 6) & 0x3F)); s += (char)(0x80 | (c & 0x3F)); }
    }
  return s;
  }

//==================================================================================
// Keyboard state and key names
//==================================================================================

namespace
  {
  BYTE g_KeyState[256];       // as of the message being processed (GetKeyState)
  BYTE g_AsyncKeyState[256];  // as of the input (GetAsyncKeyState)
  POINT g_ptCursor = { 0, 0 };
  // Double clicks
  HWND g_hLastClickWnd = NULL;
  UINT g_nLastClickMsg = 0;
  DWORD g_dwLastClickTime = 0;
  POINT g_ptLastClick = { 0, 0 };
  }

void AfxSetKeyDown(int nVirtKey, BOOL fDown)
  {
  if (nVirtKey <= 0 || nVirtKey > 255) return;
  if (fDown) g_KeyState[nVirtKey] = (BYTE)(0x80 | ((g_KeyState[nVirtKey] & 0x80) ? (g_KeyState[nVirtKey] & 1) : !(g_KeyState[nVirtKey] & 1)));
  else g_KeyState[nVirtKey] &= 0x01;
  }

SHORT GetKeyState(int nVirtKey)
  {
  if (nVirtKey <= 0 || nVirtKey > 255) return 0;
  BYTE b = g_KeyState[nVirtKey];
  return (SHORT)(((b & 0x80) ? 0xFF80 : 0) | (b & 1));
  }

// Win32 updates the key state when the input message is retrieved
// (winmsg.cpp calls this); the asynchronous state when the input happens
static void SetAsyncKeyDown(int nVirtKey, BOOL fDown)
  {
  if (nVirtKey <= 0 || nVirtKey > 255) return;
  g_AsyncKeyState[nVirtKey] = fDown ? 0x80 : 0;
  }

void AfxKeyStateFromMsg(const MSG &msg)
  {
  switch (msg.message)
    {
    case WM_KEYDOWN: case WM_SYSKEYDOWN: AfxSetKeyDown((int)msg.wParam, TRUE); break;
    case WM_KEYUP: case WM_SYSKEYUP: AfxSetKeyDown((int)msg.wParam, FALSE); break;
    case WM_LBUTTONDOWN: case WM_LBUTTONDBLCLK: case WM_NCLBUTTONDOWN: case WM_NCLBUTTONDBLCLK: AfxSetKeyDown(VK_LBUTTON, TRUE); break;
    case WM_LBUTTONUP: case WM_NCLBUTTONUP: AfxSetKeyDown(VK_LBUTTON, FALSE); break;
    case WM_RBUTTONDOWN: case WM_RBUTTONDBLCLK: case WM_NCRBUTTONDOWN: AfxSetKeyDown(VK_RBUTTON, TRUE); break;
    case WM_RBUTTONUP: case WM_NCRBUTTONUP: AfxSetKeyDown(VK_RBUTTON, FALSE); break;
    }
  }

SHORT GetAsyncKeyState(int vKey)
  {
  if (vKey <= 0 || vKey > 255) return 0;
  return (SHORT)((g_AsyncKeyState[vKey] & 0x80) ? 0x8000 : 0);
  }

BOOL GetKeyboardState(BYTE *lpKeyState)
  {
  if (!lpKeyState) return FALSE;
  memcpy(lpKeyState, g_KeyState, 256);
  return TRUE;
  }

BOOL GetCursorPos(LPPOINT lpPoint)
  {
  if (!lpPoint) return FALSE;
  *lpPoint = g_ptCursor;
  return TRUE;
  }

void AfxSetCursorPosInternal(POINT pt)
  {
  g_ptCursor = pt;
  }

BOOL SetCursorPos(int X, int Y)
  {
  g_ptCursor.x = X; g_ptCursor.y = Y;
  if (g_pWindow && g_fWindowShown && !AfxTestActive()) SDL_WarpMouseInWindow(g_pWindow, X * g_iScale, Y * g_iScale);
  return TRUE;
  }

UINT AfxVKFromSDLKey(int iSDLKey)
  {
  if (iSDLKey >= 'a' && iSDLKey <= 'z') return (UINT)(iSDLKey - 'a' + 'A');
  if (iSDLKey >= '0' && iSDLKey <= '9') return (UINT)iSDLKey;
  if (iSDLKey >= SDLK_F1 && iSDLKey <= SDLK_F12) return VK_F1 + (iSDLKey - SDLK_F1);
  if (iSDLKey >= SDLK_KP_1 && iSDLKey <= SDLK_KP_9) return VK_NUMPAD1 + (iSDLKey - SDLK_KP_1);
  switch (iSDLKey)
    {
    case SDLK_RETURN: case SDLK_KP_ENTER: return VK_RETURN;
    case SDLK_ESCAPE: return VK_ESCAPE;
    case SDLK_BACKSPACE: return VK_BACK;
    case SDLK_TAB: return VK_TAB;
    case SDLK_SPACE: return VK_SPACE;
    case SDLK_LEFT: return VK_LEFT;
    case SDLK_RIGHT: return VK_RIGHT;
    case SDLK_UP: return VK_UP;
    case SDLK_DOWN: return VK_DOWN;
    case SDLK_HOME: return VK_HOME;
    case SDLK_END: return VK_END;
    case SDLK_PAGEUP: return VK_PRIOR;
    case SDLK_PAGEDOWN: return VK_NEXT;
    case SDLK_INSERT: return VK_INSERT;
    case SDLK_DELETE: return VK_DELETE;
    case SDLK_LSHIFT: case SDLK_RSHIFT: return VK_SHIFT;
    case SDLK_LCTRL: case SDLK_RCTRL: return VK_CONTROL;
    case SDLK_LALT: case SDLK_RALT: return VK_MENU;
    case SDLK_PAUSE: return VK_PAUSE;
    case SDLK_CAPSLOCK: return VK_CAPITAL;
    case SDLK_NUMLOCKCLEAR: return VK_NUMLOCK;
    case SDLK_SCROLLLOCK: return VK_SCROLL;
    case SDLK_PRINTSCREEN: return VK_SNAPSHOT;
    case SDLK_KP_0: return VK_NUMPAD0;
    case SDLK_KP_MULTIPLY: return VK_MULTIPLY;
    case SDLK_KP_PLUS: return VK_ADD;
    case SDLK_KP_MINUS: return VK_SUBTRACT;
    case SDLK_KP_PERIOD: return VK_DECIMAL;
    case SDLK_KP_DIVIDE: return VK_DIVIDE;
    case SDLK_SEMICOLON: return VK_OEM_1;
    case SDLK_EQUALS: return VK_OEM_PLUS;
    case SDLK_COMMA: return VK_OEM_COMMA;
    case SDLK_MINUS: return VK_OEM_MINUS;
    case SDLK_PERIOD: return VK_OEM_PERIOD;
    case SDLK_SLASH: return VK_OEM_2;
    case SDLK_BACKQUOTE: return VK_OEM_3;
    case SDLK_LEFTBRACKET: return VK_OEM_4;
    case SDLK_BACKSLASH: return VK_OEM_5;
    case SDLK_RIGHTBRACKET: return VK_OEM_6;
    case SDLK_QUOTE: return VK_OEM_7;
    case SDLK_APPLICATION: return VK_APPS;
    }
  return 0;
  }

// Scan codes (PC set 1) of the virtual keys, for the hot key control's names
namespace
  {
  struct KeyName { UINT nVK; UINT nScan; BOOL fExt; const char *szName; };
  const KeyName KeyNames[] =
    {
    { VK_ESCAPE, 0x01, FALSE, "Esc" }, { '1', 0x02, FALSE, "1" }, { '2', 0x03, FALSE, "2" }, { '3', 0x04, FALSE, "3" },
    { '4', 0x05, FALSE, "4" }, { '5', 0x06, FALSE, "5" }, { '6', 0x07, FALSE, "6" }, { '7', 0x08, FALSE, "7" },
    { '8', 0x09, FALSE, "8" }, { '9', 0x0A, FALSE, "9" }, { '0', 0x0B, FALSE, "0" }, { VK_OEM_MINUS, 0x0C, FALSE, "-" },
    { VK_OEM_PLUS, 0x0D, FALSE, "=" }, { VK_BACK, 0x0E, FALSE, "Backspace" }, { VK_TAB, 0x0F, FALSE, "Tab" },
    { 'Q', 0x10, FALSE, "Q" }, { 'W', 0x11, FALSE, "W" }, { 'E', 0x12, FALSE, "E" }, { 'R', 0x13, FALSE, "R" },
    { 'T', 0x14, FALSE, "T" }, { 'Y', 0x15, FALSE, "Y" }, { 'U', 0x16, FALSE, "U" }, { 'I', 0x17, FALSE, "I" },
    { 'O', 0x18, FALSE, "O" }, { 'P', 0x19, FALSE, "P" }, { VK_OEM_4, 0x1A, FALSE, "[" }, { VK_OEM_6, 0x1B, FALSE, "]" },
    { VK_RETURN, 0x1C, FALSE, "Enter" }, { VK_CONTROL, 0x1D, FALSE, "Ctrl" }, { 'A', 0x1E, FALSE, "A" },
    { 'S', 0x1F, FALSE, "S" }, { 'D', 0x20, FALSE, "D" }, { 'F', 0x21, FALSE, "F" }, { 'G', 0x22, FALSE, "G" },
    { 'H', 0x23, FALSE, "H" }, { 'J', 0x24, FALSE, "J" }, { 'K', 0x25, FALSE, "K" }, { 'L', 0x26, FALSE, "L" },
    { VK_OEM_1, 0x27, FALSE, ";" }, { VK_OEM_7, 0x28, FALSE, "'" }, { VK_OEM_3, 0x29, FALSE, "`" },
    { VK_SHIFT, 0x2A, FALSE, "Shift" }, { VK_OEM_5, 0x2B, FALSE, "\\" }, { 'Z', 0x2C, FALSE, "Z" },
    { 'X', 0x2D, FALSE, "X" }, { 'C', 0x2E, FALSE, "C" }, { 'V', 0x2F, FALSE, "V" }, { 'B', 0x30, FALSE, "B" },
    { 'N', 0x31, FALSE, "N" }, { 'M', 0x32, FALSE, "M" }, { VK_OEM_COMMA, 0x33, FALSE, "," },
    { VK_OEM_PERIOD, 0x34, FALSE, "." }, { VK_OEM_2, 0x35, FALSE, "/" }, { VK_MULTIPLY, 0x37, FALSE, "Num *" },
    { VK_MENU, 0x38, FALSE, "Alt" }, { VK_SPACE, 0x39, FALSE, "Space" }, { VK_CAPITAL, 0x3A, FALSE, "Caps Lock" },
    { VK_F1, 0x3B, FALSE, "F1" }, { VK_F2, 0x3C, FALSE, "F2" }, { VK_F3, 0x3D, FALSE, "F3" }, { VK_F4, 0x3E, FALSE, "F4" },
    { VK_F5, 0x3F, FALSE, "F5" }, { VK_F6, 0x40, FALSE, "F6" }, { VK_F7, 0x41, FALSE, "F7" }, { VK_F8, 0x42, FALSE, "F8" },
    { VK_F9, 0x43, FALSE, "F9" }, { VK_F10, 0x44, FALSE, "F10" }, { VK_NUMLOCK, 0x45, TRUE, "Num Lock" },
    { VK_SCROLL, 0x46, FALSE, "Scroll Lock" }, { VK_NUMPAD7, 0x47, FALSE, "Num 7" }, { VK_NUMPAD8, 0x48, FALSE, "Num 8" },
    { VK_NUMPAD9, 0x49, FALSE, "Num 9" }, { VK_SUBTRACT, 0x4A, FALSE, "Num -" }, { VK_NUMPAD4, 0x4B, FALSE, "Num 4" },
    { VK_NUMPAD5, 0x4C, FALSE, "Num 5" }, { VK_NUMPAD6, 0x4D, FALSE, "Num 6" }, { VK_ADD, 0x4E, FALSE, "Num +" },
    { VK_NUMPAD1, 0x4F, FALSE, "Num 1" }, { VK_NUMPAD2, 0x50, FALSE, "Num 2" }, { VK_NUMPAD3, 0x51, FALSE, "Num 3" },
    { VK_NUMPAD0, 0x52, FALSE, "Num 0" }, { VK_DECIMAL, 0x53, FALSE, "Num Del" }, { VK_F11, 0x57, FALSE, "F11" },
    { VK_F12, 0x58, FALSE, "F12" }, { VK_DIVIDE, 0x35, TRUE, "Num /" }, { VK_HOME, 0x47, TRUE, "Home" },
    { VK_UP, 0x48, TRUE, "Up" }, { VK_PRIOR, 0x49, TRUE, "Page Up" }, { VK_LEFT, 0x4B, TRUE, "Left" },
    { VK_RIGHT, 0x4D, TRUE, "Right" }, { VK_END, 0x4F, TRUE, "End" }, { VK_DOWN, 0x50, TRUE, "Down" },
    { VK_NEXT, 0x51, TRUE, "Page Down" }, { VK_INSERT, 0x52, TRUE, "Insert" }, { VK_DELETE, 0x53, TRUE, "Delete" },
    };
  }

UINT MapVirtualKey(UINT uCode, UINT uMapType)
  {
  switch (uMapType)
    {
    case 0: // VK to scan code
      for (const KeyName &k : KeyNames) if (k.nVK == uCode) return k.nScan;
      return 0;
    case 1: // scan code to VK
      for (const KeyName &k : KeyNames) if (k.nScan == uCode && !k.fExt) return k.nVK;
      return 0;
    case 2: // VK to character
      if ((uCode >= 'A' && uCode <= 'Z') || (uCode >= '0' && uCode <= '9') || uCode == VK_SPACE) return uCode;
      for (const KeyName &k : KeyNames) if (k.nVK == uCode && k.szName[1] == 0) return (UINT)(BYTE)k.szName[0];
      return 0;
    }
  return 0;
  }

int GetKeyNameText(LONG lParam, LPSTR lpString, int cchSize)
  {
  if (!lpString || cchSize < 1) return 0;
  UINT nScan = (lParam >> 16) & 0xFF;
  BOOL fExt = (lParam >> 24) & 1;
  const char *szName = NULL;
  for (const KeyName &k : KeyNames)
    if (k.nScan == nScan && k.fExt == fExt) { szName = k.szName; break; }
  if (!szName)
    for (const KeyName &k : KeyNames)
      if (k.nScan == nScan) { szName = k.szName; break; }
  if (!szName) { lpString[0] = 0; return 0; }
  strncpy(lpString, szName, cchSize - 1);
  lpString[cchSize - 1] = 0;
  return (int)strlen(lpString);
  }

//==================================================================================
// Input routing
//==================================================================================

static UINT MouseKeyFlags()
  {
  UINT n = 0;
  if (g_AsyncKeyState[VK_LBUTTON] & 0x80) n |= MK_LBUTTON;
  if (g_AsyncKeyState[VK_RBUTTON] & 0x80) n |= MK_RBUTTON;
  if (g_AsyncKeyState[VK_MBUTTON] & 0x80) n |= MK_MBUTTON;
  if (g_AsyncKeyState[VK_SHIFT] & 0x80) n |= MK_SHIFT;
  if (g_AsyncKeyState[VK_CONTROL] & 0x80) n |= MK_CONTROL;
  return n;
  }

static BOOL IsPopupClass(HWND hWnd)
  {
  return hWnd->pClass->strName == "#32768" || hWnd->pClass->strName == "ComboLBox";
  }

// Input is queued raw (as in Win32's system queue) and given its window
// when it is retrieved: a capture or focus change made while handling
// earlier input applies to the input behind it.
#define WM_AFX_RAWMOUSE (WM_AFX_PORT_FIRST + 1)
#define WM_AFX_RAWKEY   (WM_AFX_PORT_FIRST + 2)
#define WM_AFX_RAWCHAR  (WM_AFX_PORT_FIRST + 3)

void AfxRouteMouse(UINT nMsg, POINT pt, UINT)
  {
  AfxSetCursorPosInternal(pt);
  // Button state
  switch (nMsg)
    {
    case WM_LBUTTONDOWN: SetAsyncKeyDown(VK_LBUTTON, TRUE); break;
    case WM_LBUTTONUP: SetAsyncKeyDown(VK_LBUTTON, FALSE); break;
    case WM_RBUTTONDOWN: SetAsyncKeyDown(VK_RBUTTON, TRUE); break;
    case WM_RBUTTONUP: SetAsyncKeyDown(VK_RBUTTON, FALSE); break;
    case WM_MBUTTONDOWN: SetAsyncKeyDown(VK_MBUTTON, TRUE); break;
    case WM_MBUTTONUP: SetAsyncKeyDown(VK_MBUTTON, FALSE); break;
    }
  // Mouse moves are coalesced, as in Win32
  if (nMsg == WM_MOUSEMOVE) AfxRemovePendingMouseMove(NULL);
  AfxPostRawInput(WM_AFX_RAWMOUSE, nMsg, (LPARAM)MouseKeyFlags(), pt);
  }

// The window and message of raw mouse input (FALSE: dropped)
static BOOL ResolveMouse(MSG &msg)
  {
  UINT nMsg = (UINT)msg.wParam;
  UINT nFlags = (UINT)msg.lParam;
  POINT pt = msg.pt;
  BOOL fDown = nMsg == WM_LBUTTONDOWN || nMsg == WM_RBUTTONDOWN || nMsg == WM_MBUTTONDOWN;
  HWND hCapture = GetCapture();
  HWND hTarget;
  int iHit = HTCLIENT;
  if (hCapture) hTarget = hCapture;
  else hTarget = AfxWindowFromPoint(pt, &iHit);
  if (!hTarget) return FALSE;
  HWND hTop = AfxTopLevel(hTarget);

  if (!hCapture && (hTop->dwStyle & WS_DISABLED))
    {
    // A window disabled by a modal dialog: the dialog comes to the front
    if (fDown)
      {
      HWND hPopup = GetLastActivePopup(hTop);
      if (hPopup && hPopup != hTop) SetActiveWindow(hPopup);
      MessageBeep(0);
      }
    return FALSE;
    }

  if (fDown && !hCapture && hTop != GetActiveWindow() && !IsPopupClass(hTop))
    {
    LRESULT lMA = SendMessage(hTarget, WM_MOUSEACTIVATE, (WPARAM)hTop, MAKELPARAM(iHit, nMsg));
    if (lMA == MA_ACTIVATE || lMA == MA_ACTIVATEANDEAT || lMA == 0) SetActiveWindow(hTop);
    if (lMA == MA_ACTIVATEANDEAT || lMA == MA_NOACTIVATEANDEAT) return FALSE;
    if (!AfxIsLiveWindow(hTarget)) return FALSE;
    }

  if (nMsg == WM_MOUSEMOVE || fDown)
    SendMessage(hTarget, WM_SETCURSOR, (WPARAM)hTarget, MAKELPARAM(iHit, nMsg));
  if (!AfxIsLiveWindow(hTarget)) return FALSE;

  // Double clicks: a second down within 500 ms and 4 pixels on the same window
  if (fDown)
    {
    DWORD dwNow = msg.time;
    BOOL fDouble = hTarget == g_hLastClickWnd && nMsg == g_nLastClickMsg && dwNow - g_dwLastClickTime <= 500
                   && abs(pt.x - g_ptLastClick.x) <= 2 && abs(pt.y - g_ptLastClick.y) <= 2;
    if (fDouble)
      {
      g_hLastClickWnd = NULL;
      if (iHit != HTCLIENT || (hTarget->pClass->style & CS_DBLCLKS)) nMsg += 2; // xBUTTONDBLCLK
      }
    else
      {
      g_hLastClickWnd = hTarget; g_nLastClickMsg = nMsg; g_dwLastClickTime = dwNow; g_ptLastClick = pt;
      }
    }

  msg.hwnd = hTarget;
  if (hCapture || iHit == HTCLIENT)
    {
    msg.message = nMsg;
    msg.wParam = nFlags;
    msg.lParam = MAKELPARAM(pt.x - hTarget->rcClient.left, pt.y - hTarget->rcClient.top);
    }
  else
    {
    msg.message = nMsg - WM_MOUSEMOVE + WM_NCMOUSEMOVE;
    msg.wParam = (WPARAM)iHit;
    msg.lParam = MAKELPARAM(pt.x, pt.y);
    }
  return TRUE;
  }

void AfxRouteKey(UINT nVirtKey, BOOL fDown, BOOL fAlt, BOOL fRepeat)
  {
  if (!nVirtKey) return;
  SetAsyncKeyDown((int)nVirtKey, fDown);
  BOOL fSys = (fAlt && GetAsyncKeyState(VK_CONTROL) >= 0) || nVirtKey == VK_F10 || nVirtKey == VK_MENU;
  UINT nMsg = fDown ? (fSys ? WM_SYSKEYDOWN : WM_KEYDOWN) : (fSys ? WM_SYSKEYUP : WM_KEYUP);
  LPARAM lParam = 1 | (MapVirtualKey(nVirtKey, 0) << 16);
  if (fAlt) lParam |= 1 << 29;
  if (fRepeat || !fDown) lParam |= 1 << 30;
  if (!fDown) lParam |= (LPARAM)1 << 31;
  POINT pt = { (LONG)nMsg, 0 };
  AfxPostRawInput(WM_AFX_RAWKEY, nVirtKey, lParam, pt);
  }

void AfxRouteChar(BYTE ch)
  {
  POINT pt = { 0, 0 };
  AfxPostRawInput(WM_AFX_RAWCHAR, ch, 1, pt);
  }

BOOL AfxResolveRawInput(MSG &msg)
  {
  switch (msg.message)
    {
    case WM_AFX_RAWMOUSE:
      return ResolveMouse(msg);
    case WM_AFX_RAWKEY: case WM_AFX_RAWCHAR:
      {
      // Keys go to the focus window, else the active window
      HWND hTarget = GetFocus();
      if (!hTarget) hTarget = GetActiveWindow();
      if (!hTarget) return FALSE;
      msg.message = msg.message == WM_AFX_RAWKEY ? (UINT)msg.pt.x : WM_CHAR;
      msg.hwnd = hTarget;
      GetCursorPos(&msg.pt);
      return TRUE;
      }
    }
  return TRUE;
  }

BOOL AfxIsRawInput(const MSG &msg)
  {
  return msg.message >= WM_AFX_RAWMOUSE && msg.message <= WM_AFX_RAWCHAR && msg.hwnd == NULL;
  }

//==================================================================================
// SDL events
//==================================================================================

namespace
  {
  BOOL g_fCloseSeen = FALSE;
  BOOL g_fQuit = FALSE;
  }

static POINT EventPoint(int x, int y)
  {
  // Once the renderer has a logical size (SDL_RenderSetLogicalSize when the
  // screen is presented), SDL already converts mouse coordinates to logical
  // pixels; dividing by the scale again would put every click at half its
  // position with CLONK4FE_SCALE=2. Without one, the coordinates are window
  // pixels.
  int iLogWdt = 0, iLogHgt = 0;
  if (g_pRenderer) SDL_RenderGetLogicalSize(g_pRenderer, &iLogWdt, &iLogHgt);
  if (iLogWdt > 0) { POINT pt = { x, y }; return pt; }
  POINT pt = { x / g_iScale, y / g_iScale };
  return pt;
  }

static void CloseDesktop()
  {
  HWND hDesktop = AfxGetDesktopWnd();
  if (!hDesktop) { PostQuitMessage(0); g_fQuit = TRUE; return; }
  if (hDesktop->dwStyle & WS_DISABLED)
    {
    // A modal dialog is up: it comes to the front instead
    HWND hPopup = GetLastActivePopup(hDesktop);
    if (hPopup && hPopup != hDesktop) SetActiveWindow(hPopup);
    return;
    }
  PostMessage(hDesktop, WM_CLOSE, 0, 0);
  }

static void HandleEvent(const SDL_Event &ev)
  {
  switch (ev.type)
    {
    case SDL_QUIT:
      // Port: Cmd+Q or the last window closed: as the close box
      if (!g_fCloseSeen) CloseDesktop();
      g_fCloseSeen = FALSE;
      break;
    case SDL_WINDOWEVENT:
      switch (ev.window.event)
        {
        case SDL_WINDOWEVENT_CLOSE: g_fCloseSeen = TRUE; CloseDesktop(); break;
        case SDL_WINDOWEVENT_EXPOSED: case SDL_WINDOWEVENT_SIZE_CHANGED: case SDL_WINDOWEVENT_RESTORED:
          AfxScreenChanged();
          break;
        }
      break;
    case SDL_MOUSEMOTION:
      AfxRouteMouse(WM_MOUSEMOVE, EventPoint(ev.motion.x, ev.motion.y), 0);
      break;
    case SDL_MOUSEBUTTONDOWN: case SDL_MOUSEBUTTONUP:
      {
      BOOL fDown = ev.type == SDL_MOUSEBUTTONDOWN;
      UINT nMsg;
      if (ev.button.button == SDL_BUTTON_LEFT) nMsg = fDown ? WM_LBUTTONDOWN : WM_LBUTTONUP;
      else if (ev.button.button == SDL_BUTTON_RIGHT) nMsg = fDown ? WM_RBUTTONDOWN : WM_RBUTTONUP;
      else if (ev.button.button == SDL_BUTTON_MIDDLE) nMsg = fDown ? WM_MBUTTONDOWN : WM_MBUTTONUP;
      else break;
      AfxRouteMouse(nMsg, EventPoint(ev.button.x, ev.button.y), 0);
      break;
      }
    case SDL_MOUSEWHEEL:
      {
      HWND hFocus = GetFocus();
      if (hFocus && ev.wheel.y)
        AfxPostMessage(hFocus, WM_MOUSEWHEEL, MAKEWPARAM(MouseKeyFlags(), (WORD)(short)(ev.wheel.y * 120)), MAKELPARAM(g_ptCursor.x, g_ptCursor.y));
      break;
      }
    case SDL_KEYDOWN: case SDL_KEYUP:
      {
      UINT nVK = AfxVKFromSDLKey(ev.key.keysym.sym);
      BOOL fAlt = (ev.key.keysym.mod & KMOD_ALT) != 0 || (nVK == VK_MENU && ev.type == SDL_KEYDOWN);
      AfxRouteKey(nVK, ev.type == SDL_KEYDOWN, fAlt, ev.key.repeat != 0);
      break;
      }
    case SDL_TEXTINPUT:
      {
      // Alt+key gives WM_SYSCHAR through TranslateMessage, not text
      SDL_Keymod mod = SDL_GetModState();
      if ((mod & KMOD_ALT) && !(mod & KMOD_CTRL)) break;
      std::string s = AfxUtf8ToAnsi(ev.text.text);
      for (char c : s) AfxRouteChar((BYTE)c);
      break;
      }
    }
  }

BOOL AfxPumpEvents(BOOL fWait)
  {
  if (!g_fVideo) return !g_fQuit;
  SDL_Event ev;
  while (SDL_PollEvent(&ev)) HandleEvent(ev);
  if (AfxQueueEmpty() && AfxTestActive())
    {
    if (AfxTestStep()) return !g_fQuit;
    }
  if (fWait && AfxQueueEmpty())
    {
    int iTimeout = AfxNextTimerDelay();
    if (iTimeout < 0 || iTimeout > 100) iTimeout = 100;
    if (AfxTestActive()) iTimeout = std::min(iTimeout, 1);
    if (SDL_WaitEventTimeout(&ev, iTimeout))
      {
      HandleEvent(ev);
      while (SDL_PollEvent(&ev)) HandleEvent(ev);
      }
    }
  return !g_fQuit;
  }

//==================================================================================
// Input injection (the test harness)
//==================================================================================

void AfxInjectMouse(UINT nMsg, int x, int y)
  {
  // Port: the coordinates are logical pixels (as in the screenshots)
  POINT pt = { x, y };
  if (nMsg != WM_MOUSEMOVE && (pt.x != g_ptCursor.x || pt.y != g_ptCursor.y))
    AfxRouteMouse(WM_MOUSEMOVE, pt, 0);
  AfxRouteMouse(nMsg, pt, 0);
  }

void AfxInjectKey(int iSDLKeycode, BOOL fDown)
  {
  UINT nVK = AfxVKFromSDLKey(iSDLKeycode);
  BOOL fAlt = GetAsyncKeyState(VK_MENU) < 0 || (nVK == VK_MENU && fDown);
  BOOL fRepeat = fDown && nVK && GetAsyncKeyState((int)nVK) < 0;
  AfxRouteKey(nVK, fDown, fAlt, fRepeat);
  // SDL would deliver the character as text input too
  if (fDown && iSDLKeycode >= 32 && iSDLKeycode < 127 && GetAsyncKeyState(VK_CONTROL) >= 0 && GetAsyncKeyState(VK_MENU) >= 0)
    {
    char c = (char)iSDLKeycode;
    if (GetAsyncKeyState(VK_SHIFT) < 0 && c >= 'a' && c <= 'z') c -= 32;
    AfxRouteChar((BYTE)c);
    }
  }

void AfxInjectText(const char *szText)
  {
  std::string s = AfxUtf8ToAnsi(szText);
  for (char c : s) AfxRouteChar((BYTE)c);
  }

//==================================================================================
// The program entry
//==================================================================================

// Quotes an argument with spaces, so that the 1998 command line parsing sees one
static std::string QuoteArg(const char *szArg)
  {
  std::string s = szArg;
  if (s.find(' ') != std::string::npos && s.find('"') == std::string::npos) s = "\"" + s + "\"";
  return s;
  }

int AfxPortMain(int argc, char **argv)
  {
  // The command line after the program name
  std::string strCmdLine;
  for (int i = 1; i < argc; i++)
    {
    if (!strCmdLine.empty()) strCmdLine += ' ';
    strCmdLine += QuoteArg(argv[i]);
    }
  // The frontend runs in its data directory, as 1998 in the install directory
  if (chdir(PlatformDataPath()) != 0)
    fprintf(stderr, "Cannot change into the data directory %s\n", PlatformDataPath());
  if (!AfxInitVideo()) return 1;
  AfxTestInit();
  // The instance handle: Clonk4.exe with the German resources
  HINSTANCE hInstance = (HINSTANCE)LoadLibrary("Clonk4.exe");
  std::vector<char> szCmdLine(strCmdLine.begin(), strCmdLine.end());
  szCmdLine.push_back(0);
  // Port: 4.07's exit code was ExitInstance's m_msgCur.wParam, the wParam
  // of the last message the modal loops retrieved (a timer ID, a key ...),
  // because InitInstance returns FALSE. It means nothing: the port exits
  // with 0.
  AfxWinMain(hInstance, NULL, szCmdLine.data(), SW_SHOWNORMAL);
  AfxDeinitVideo();
  return 0;
  }

#ifndef AFX_PORT_NO_MAIN
int main(int argc, char **argv)
  {
  return AfxPortMain(argc, argv);
  }
#endif
