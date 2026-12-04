/* Borland C++ runtime replacements: random numbers, console output and
   DOS style file name handling. See compat.h. */

#include <stdarg.h>
#include <time.h>

#include <filesystem>
#include <string>
#include <vector>

#include "compat.h"

#undef fopen

//---------------------------- Random Numbers --------------------------------

// The Borland C++ 3.1 generator, so random sequences behave like they did.
static unsigned long RandSeed=1;

static int BorlandRand(void)
  {
  RandSeed=(RandSeed*0x015A4E35UL+1) & 0xFFFFFFFFUL;
  return (int)((RandSeed>>16) & 0x7FFF);
  }

int CompatRandom(int num)
  {
  if (num<=0) return 0;
  return (int)(((long)BorlandRand()*num)/0x8000L);
  }

void CompatRandomize(void)
  {
  RandSeed=(unsigned long)time(NULL);
  BorlandRand();
  }

//---------------------------- Console Output --------------------------------

int cprintf(const char *fmt, ...)
  {
  char buf[1024];
  va_list args;
  va_start(args,fmt);
  int len=vsnprintf(buf,sizeof(buf),fmt,args);
  va_end(args);
  // Drop the carriage returns and translate the CP437 line characters.
  std::string out;
  for (const char *c=buf; *c; c++)
    {
    if (*c=='\r') continue;
    if ((unsigned char)*c==0xC4) out+="\xE2\x94\x80"; // ─
    else out+=*c;
    }
  fputs(out.c_str(),stdout);
  fflush(stdout);
  return len;
  }

void textcolor(int) { }

//------------------------------- File Names ---------------------------------

namespace fs=std::filesystem;

static bool SameNameNoCase(const std::string &a, const std::string &b)
  {
  if (a.size()!=b.size()) return false;
  for (size_t i=0; i<a.size(); i++)
    if (tolower((unsigned char)a[i])!=tolower((unsigned char)b[i])) return false;
  return true;
  }

int CompatResolvePath(const char *dosname, char *hostpath, int maxlen)
  {
  std::string name(dosname);
  for (char &c : name) if (c=='\\') c='/';
  // Drop a DOS drive letter.
  if ((name.size()>=2) && (name[1]==':') && isalpha((unsigned char)name[0]))
    {
    name=name.substr(2);
    if (name.empty()) name=".";
    }

  int found=1;
  std::string result;
  size_t pos=0;
  if (!name.empty() && (name[0]=='/')) { result="/"; pos=1; }
  while (pos<=name.size())
    {
    size_t next=name.find('/',pos);
    if (next==std::string::npos) next=name.size();
    std::string part=name.substr(pos,next-pos);
    pos=next+1;
    if (part.empty()) { if (next==name.size()) break; continue; }
    std::string dir=result.empty() ? "." : result;
    std::string cand=result.empty() ? part : (result.back()=='/' ? result+part : result+"/"+part);
    std::error_code ec;
    if (!found || fs::exists(cand,ec)) { result=cand; continue; }
    std::string match;
    for (auto it=fs::directory_iterator(dir,ec); !ec && it!=fs::directory_iterator(); it.increment(ec))
      {
      std::string entry=it->path().filename().string();
      if (SameNameNoCase(entry,part)) { match=entry; break; }
      }
    if (match.empty()) { found=0; result=cand; }
    else result=result.empty() ? match : (result.back()=='/' ? result+match : result+"/"+match);
    }
  if (result.empty()) result=".";
  snprintf(hostpath,maxlen,"%s",result.c_str());
  return found;
  }

FILE *CompatFOpen(const char *fname, const char *mode)
  {
  char path[1024];
  CompatResolvePath(fname,path,sizeof(path));

  bool textread=(mode[0]=='r') && !strchr(mode,'b') && !strchr(mode,'+');
  if (!textread)
    {
    std::string bmode;
    for (const char *c=mode; *c; c++) if (*c!='t') bmode+=*c;
    if (!strchr(mode,'b')) bmode+='b';
    return ::fopen(path,bmode.c_str());
    }

  // DOS text mode: strip CR and stop at ^Z.
  FILE *src=::fopen(path,"rb");
  if (!src) return NULL;
  std::vector<char> data;
  int c;
  while ((c=fgetc(src))!=EOF)
    {
    if (c==0x1A) break;
    if (c!='\r') data.push_back((char)c);
    }
  fclose(src);
  FILE *tmp=tmpfile();
  if (!tmp) return NULL;
  if (!data.empty()) fwrite(data.data(),1,data.size(),tmp);
  rewind(tmp);
  return tmp;
  }
