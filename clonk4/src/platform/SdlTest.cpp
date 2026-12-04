/* Port: a headless test harness, as in the Clonk 1-3 ports. Not part of
   4.07. The event pump (SdlEvents.cpp) runs it once per loop.

   CLONK4_TEST_SCRIPT  commands separated by ';' or line breaks, or
                       '@file' to read them from a file:
       wait:N        wait N game frames (while the game is paused, as
                     long as N frames would take)
       key:NAME      one key press (WM_KEYDOWN) by virtual key name
       down:NAME     hold a key: it repeats every frame, as held keys
                     repeat in Windows
       up:NAME       release a held key
       click:X,Y     left mouse click at screen position X,Y
       move:X,Y      move the mouse to X,Y
       shot:FILE     save the primary surface as an 8-bit BMP
       log:TEXT      write TEXT to the log
       quit          end the round (as the abort query does)
   CLONK4_MAX_FRAMES   quit after N frames, or at the game over message
   CLONK4_FINAL_SHOT   with CLONK4_MAX_FRAMES: save a screenshot there
                       before quitting
   CLONK4_FAST         1: run frames as fast as possible instead of every
                       28 ms. The default is 1 when a script or a frame
                       limit is set.

   Key names: A-Z, 0-9, F1-F12, NUM0-NUM9, NUM*, NUM+, NUM-, NUM., NUM/,
   LEFT, RIGHT, UP, DOWN, SPACE, RETURN, ESCAPE, TAB, BACK, SHIFT,
   CONTROL, INSERT, DELETE, HOME, END, PRIOR, NEXT, or a code as 0xNN. */

#include <C4Include.h>
#include <DInputX.h>
#include <PlatformSDL.h>
#include <PlatformSystem.h>
#include <StdDDrawPort.h>

#include <SDL.h>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>

static BOOL TestInit=FALSE;
static std::vector<std::string> TestCommands;
static size_t TestPos=0;
static int TestWaitUntil=-1;
static int TestMaxFrames=0;
static BOOL TestFast=FALSE;
static std::vector<WPARAM> TestHeldKeys;
static int TestLastRepeatFrame=-1;
static int TestReleaseFrame=-1; // click: the button goes up a frame later
// The script's clock: game frames, and passes of the pump while the game
// does not run frames (abort query, game over message)
static int TestClock=0, TestLastFrame=-1;

static void TestLog(const std::string &s)
  {
  fprintf(stdout,"[test] %s\n",s.c_str());
  fflush(stdout);
  }

static WPARAM TestKeyCode(std::string name)
  {
  for (char &c : name) c=(char)toupper((unsigned char)c);
  if (name.size()==1 && ((name[0]>='A' && name[0]<='Z') || (name[0]>='0' && name[0]<='9')))
    return name[0];
  if (name.size()>2 && name[0]=='0' && name[1]=='X')
    return (WPARAM)strtoul(name.c_str()+2,NULL,16);
  if (name.size()>=2 && name[0]=='F' && isdigit((unsigned char)name[1]))
    { int n=atoi(name.c_str()+1); if (n>=1 && n<=12) return 0x6F+n; }
  if (name.size()==4 && name.compare(0,3,"NUM")==0 && isdigit((unsigned char)name[3]))
    return 0x60+(name[3]-'0');
  static const struct { const char *Name; WPARAM VK; } Keys[] = {
    {"NUM*",0x6A},{"NUM+",0x6B},{"NUM-",0x6D},{"NUM.",0x6E},{"NUM/",0x6F},
    {"LEFT",0x25},{"UP",0x26},{"RIGHT",0x27},{"DOWN",0x28},
    {"SPACE",0x20},{"RETURN",0x0D},{"ENTER",0x0D},{"ESCAPE",0x1B},{"ESC",0x1B},
    {"TAB",0x09},{"BACK",0x08},{"SHIFT",0x10},{"CONTROL",0x11},{"CTRL",0x11},
    {"INSERT",0x2D},{"DELETE",0x2E},{"HOME",0x24},{"END",0x23},
    {"PRIOR",0x21},{"NEXT",0x22},{"PAUSE",0x13},
    {NULL,0} };
  for (int i=0; Keys[i].Name; i++)
    if (name==Keys[i].Name) return Keys[i].VK;
  return 0;
  }

static void TestKeyDown(WPARAM vk)
  {
  C4WindowProc(hMainWindow,WM_KEYDOWN,vk,0);
  }

static void TestMoveMouse(int iX, int iY)
  {
  // Relative motion, as the DirectInput mouse delivered it
  extern void PlatformTestMouseEvent(DWORD dwOfs, DWORD dwData);
  if (iX!=MouseX) PlatformTestMouseEvent(DIMOFS_X,(DWORD)(iX-MouseX));
  if (iY!=MouseY) PlatformTestMouseEvent(DIMOFS_Y,(DWORD)(iY-MouseY));
  }

static BOOL TestShot(const std::string &strFile)
  {
  SURFACE sfc=lpPrimary;
  if (!sfc || !sfc->Bits) { TestLog("shot: no primary surface"); return FALSE; }
  SDL_Surface *pOut=SDL_CreateRGBSurfaceWithFormat(0,sfc->Wdt,sfc->Hgt,8,SDL_PIXELFORMAT_INDEX8);
  if (!pOut) return FALSE;
  SDL_Color cols[256];
  for (int i=0; i<256; i++)
    {
    const BYTE *pe = sfc->Palette ? sfc->Palette->Entries[i] : NULL;
    cols[i].r = pe ? pe[0] : 0; cols[i].g = pe ? pe[1] : 0; cols[i].b = pe ? pe[2] : 0; cols[i].a=255;
    }
  SDL_SetPaletteColors(pOut->format->palette,cols,0,256);
  for (int y=0; y<sfc->Hgt; y++)
    memcpy((BYTE*)pOut->pixels+pOut->pitch*y,sfc->Bits+sfc->Pitch*y,sfc->Wdt);
  BOOL fOK = (SDL_SaveBMP(pOut,strFile.c_str())==0);
  SDL_FreeSurface(pOut);
  TestLog(std::string("shot ")+strFile+(fOK?"":" failed"));
  return fOK;
  }

static BOOL TestShot(const std::string &strFile);

static void TestQuit()
  {
  const char *szFinal=getenv("CLONK4_FINAL_SHOT");
  if (szFinal && szFinal[0]) TestShot(szFinal);
  TestLog("quit at frame "+std::to_string(Game.FrameCounter));
  // As the confirmed abort query: the engine clears and quits
  AppState=C4AS_Quit;
  }

static void TestParse(const char *szScript)
  {
  std::string strScript=szScript;
  if (!strScript.empty() && strScript[0]=='@')
    {
    std::ifstream f(strScript.substr(1));
    std::stringstream ss; ss << f.rdbuf();
    strScript=ss.str();
    }
  std::string cur;
  for (char c : strScript)
    {
    if (c==';' || c=='\n' || c=='\r')
      { if (!cur.empty()) TestCommands.push_back(cur); cur.clear(); }
    else if (!(cur.empty() && (c==' ' || c=='\t')))
      cur+=c;
    }
  if (!cur.empty()) TestCommands.push_back(cur);
  // Comments
  std::vector<std::string> cmds;
  for (auto &s : TestCommands) if (s[0]!='#') cmds.push_back(s);
  TestCommands=cmds;
  }

static void TestInitialize()
  {
  TestInit=TRUE;
  const char *szScript=getenv("CLONK4_TEST_SCRIPT");
  if (szScript && szScript[0]) TestParse(szScript);
  const char *szMax=getenv("CLONK4_MAX_FRAMES");
  if (szMax && szMax[0]) TestMaxFrames=atoi(szMax);
  TestFast = !TestCommands.empty() || TestMaxFrames>0;
  const char *szFast=getenv("CLONK4_FAST");
  if (szFast && szFast[0]) TestFast = (szFast[0]!='0');
  }

BOOL PlatformTestFast()
  {
  if (!TestInit) TestInitialize();
  return TestFast;
  }

// Runs the script up to the next wait. Only while the game runs.
void PlatformTestExecute()
  {
  if (!TestInit) TestInitialize();
  if (AppState==C4AS_None || AppState==C4AS_Quit) return;
  int iFrame=Game.FrameCounter;
  if (AppState!=C4AS_Running) { if (GameGo) { TestClock++; GameGo=FALSE; } }
  else if (iFrame!=TestLastFrame) TestClock++;
  TestLastFrame=iFrame;
  // Held keys repeat once per frame
  if (!TestHeldKeys.empty() && iFrame!=TestLastRepeatFrame)
    {
    TestLastRepeatFrame=iFrame;
    for (WPARAM vk : TestHeldKeys) TestKeyDown(vk);
    }
  // Mouse button release after a click
  if (TestReleaseFrame>=0 && iFrame>=TestReleaseFrame)
    {
    extern void PlatformTestMouseEvent(DWORD dwOfs, DWORD dwData);
    PlatformTestMouseEvent(DIMOFS_BUTTON0,0x00);
    TestReleaseFrame=-1;
    }
  // Game over message: frames stop. With a frame limit, end here.
  static BOOL fGameOverLogged=FALSE;
  if (AppState==C4AS_GameOver && !fGameOverLogged)
    {
    fGameOverLogged=TRUE;
    TestLog("game over at frame "+std::to_string(iFrame));
    if (TestMaxFrames>0) { TestMaxFrames=0; TestQuit(); return; }
    }
  // Frame limit
  if (TestMaxFrames>0 && iFrame>=TestMaxFrames)
    { TestMaxFrames=0; TestQuit(); return; }
  // Script
  if (TestWaitUntil>=0)
    {
    if (TestClock<TestWaitUntil) return;
    TestWaitUntil=-1;
    }
  while (TestPos<TestCommands.size() && TestWaitUntil<0 && AppState!=C4AS_Quit)
    {
    std::string cmd=TestCommands[TestPos++];
    std::string arg;
    size_t colon=cmd.find(':');
    if (colon!=std::string::npos) { arg=cmd.substr(colon+1); cmd=cmd.substr(0,colon); }
    if (cmd=="wait")
      TestWaitUntil=TestClock+atoi(arg.c_str());
    else if (cmd=="key" || cmd=="down" || cmd=="up")
      {
      WPARAM vk=TestKeyCode(arg);
      if (!vk) { TestLog("unknown key "+arg); continue; }
      if (cmd=="key") TestKeyDown(vk);
      else if (cmd=="down")
        { TestKeyDown(vk); TestHeldKeys.push_back(vk); TestLastRepeatFrame=iFrame; }
      else
        for (size_t i=0; i<TestHeldKeys.size(); i++)
          if (TestHeldKeys[i]==vk) { TestHeldKeys.erase(TestHeldKeys.begin()+i); break; }
      }
    else if (cmd=="click" || cmd=="move")
      {
      int x=0,y=0;
      sscanf(arg.c_str(),"%d,%d",&x,&y);
      TestMoveMouse(x,y);
      if (cmd=="click")
        {
        extern void PlatformTestMouseEvent(DWORD dwOfs, DWORD dwData);
        PlatformTestMouseEvent(DIMOFS_BUTTON0,0x80);
        TestReleaseFrame=iFrame+1;
        }
      }
    else if (cmd=="shot")
      TestShot(arg);
    else if (cmd=="log")
      TestLog(arg);
    else if (cmd=="quit")
      TestQuit();
    else
      TestLog("unknown command "+cmd);
    }
  }
