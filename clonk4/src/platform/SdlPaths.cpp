/* Port: where the game finds its data. In 4.07 the engine ran in its
   install directory; here that is the executable's directory or
   CLONK4_DATA. Kept apart from main.cpp so the tools can link it. */

#include <Platform.h>
#include <PlatformSDL.h>

#include <SDL.h>
#include <string>
#include <cstdlib>
#include <climits>

static char DataPath[PATH_MAX+2]="";

// The data directory: CLONK4_DATA, else the executable's directory. With a
// trailing '/'.
const char *PlatformDataPath()
  {
  if (!DataPath[0])
    {
    const char *szEnv=getenv("CLONK4_DATA");
    std::string path;
    if (szEnv && szEnv[0]) path=szEnv;
    else
      {
      char *szBase=SDL_GetBasePath();
      if (szBase) { path=szBase; SDL_free(szBase); }
      else path=".";
      }
    char szReal[PATH_MAX];
    if (realpath(path.c_str(),szReal)) path=szReal;
    if (path.empty() || path.back()!='/') path+='/';
    SDL_strlcpy(DataPath,path.c_str(),sizeof(DataPath));
    }
  return DataPath;
  }

