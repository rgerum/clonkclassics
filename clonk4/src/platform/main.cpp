/* Port: main() replaces the Windows entry point, which called WinMain
   (C4Engine.cpp, 4.07: 0x42e760) with the module handle and the command
   line. The frontend (Clonk4.exe) started the engine as

     Clonk.c4x "<scenario>" "<player>.c4p" ... ["/Record:<file>"] ["/Replay"]

   main() rebuilds that command line from argv, changes into the data
   directory (as 4.07 ran in its install directory) and loads Clonk.c4x's
   own string table as the module's resources. */

#include <Platform.h>
#include <PlatformSDL.h>
#include <PlatformSystem.h>
#include <StdResStr.h>
#include <C4Log.h>
#include <C4Engine.h>
#include <C4Include.h>

#include <SDL.h>
#include <string>
#include <vector>
#include <sys/stat.h>
#include <unistd.h>
#include <climits>

static bool PathExists(const std::string &path)
  {
  struct stat st;
  return stat(path.c_str(),&st)==0;
  }

// One command line argument in the form C4Game::Init parses: file names
// in quotes with '\\' separators, switches as they are.
static std::string CmdLineArg(const char *szArg, const std::string &strStartDir)
  {
  std::string arg=szArg;
  if (arg.empty()) return "\"\"";
  if (arg[0]=='/' && !PathExists(arg))
    {
    // A switch (/Record:..., /Replay): in quotes, as the frontend passed
    // them (' "/Replay"'). C4Game::Init splits a command line with quotes
    // at the quotes only, so an unquoted switch after a quoted file would
    // keep its leading space and not be recognized.
    return "\""+arg+"\"";
    }
  // A file: relative to the data directory as the frontend passed them; a
  // name that only exists relative to the start directory becomes absolute
  std::string path=arg;
  for (char &c : path) if (c=='\\') c='/';
  if (path[0]!='/' && !PathExists(std::string(PlatformDataPath())+path) && PathExists(strStartDir+path))
    path=strStartDir+path;
  for (char &c : path) if (c=='/') c='\\';
  return "\""+path+"\"";
  }

int main(int argc, char *argv[])
  {
  // Log to stdout (C4LogToStdOut: 4.07 had the flag, but never set it)
  const char *szLogStdOut=getenv("CLONK4_LOG_STDOUT");
  if (szLogStdOut && szLogStdOut[0] && szLogStdOut[0]!='0') C4LogToStdOut=TRUE;

  if (SDL_Init(SDL_INIT_TIMER | SDL_INIT_EVENTS)!=0)
    { fprintf(stderr,"SDL_Init: %s\n",SDL_GetError()); return 1; }
  // Game pads are optional
  SDL_InitSubSystem(SDL_INIT_JOYSTICK);

  // Command line (before the directory changes)
  char szStartDir[PATH_MAX];
  std::string strStartDir = getcwd(szStartDir,sizeof(szStartDir)) ? std::string(szStartDir)+"/" : std::string();
  std::string strCmdLine;
  for (int i=1; i<argc; i++)
    {
    if (!strCmdLine.empty()) strCmdLine+=' ';
    strCmdLine+=CmdLineArg(argv[i],strStartDir);
    }

  // Into the data directory
  if (chdir(PlatformDataPath())!=0)
    fprintf(stderr,"Cannot change into the data directory %s\n",PlatformDataPath());

  // The module handle: the engine's own (German) string table
  HINSTANCE hInst=LoadResourceModule("Clonk.c4x");

  std::vector<char> szCmdLine(strCmdLine.begin(),strCmdLine.end());
  szCmdLine.push_back(0);
  int iResult=WinMain(hInst,NULL,szCmdLine.data(),1); // SW_SHOWNORMAL

  // Port: the static C4Game's destructor runs after main returns, when SDL
  // and other statics may be gone. C4Engine::Clear has normally emptied
  // these lists already; empty them here in any case, so that the
  // destructor only finds empty lists (each Clear is safe to repeat).
  Game.Defs.Clear();
  Game.TextureMap.Clear();
  Game.Material.Clear();

  PlatformDestroyMainWindow();
  if (hInst) FreeResourceModule(hInst);
  SDL_Quit();
  return iResult;
  }
