/* c4group: a command line tool for Clonk 4 group files, built on the
   reconstructed 4.07 C4Group. (The 1998 release has no such tool; this one
   is new code for the port.)

   c4group <group> [options...]   Options run in the given order.

     -l [wildcard]   list entries (name, size, "(Group)" for child groups)
     -x <dir>        extract all entries into <dir> with 4.07's ExtractEntry;
                     child groups become (compressed) group files
     -e <dir>        explode: extract recursively, child groups become
                     directories (the layout tools/c4group.py writes)
     -a <files>      add files (wildcards, several separated by ';')
     -d <files>      delete entries (wildcards, ';')
     -k <maker>      set the maker
     -n              create the group if it does not exist (put it first)
     -v              print 4.07's progress output

   Paths may use '/' or '\'. */

#include <C4Group.h>

#include <string>
#include <vector>
#include <sys/stat.h>

// Converts a command line path to 4.07's '\\' form.
static std::string ToGroupPath(const char *szPath)
  {
  std::string sPath(szPath);
  for (char &c : sPath) if (c=='/') c='\\';
  return sPath;
  }

static bool MakeDir(const std::string &sPath)
  {
  char szOSPath[StdOSMaxPath];
  StdOSPath(sPath.c_str(),szOSPath);
  if (mkdir(szOSPath,0777)==0) return true;
  return (FileAttributes(sPath.c_str()) & _A_SUBDIR) != 0;
  }

static void List(C4Group &hGroup, const char *szWildcard)
  {
  char szName[_MAX_FNAME+1]; int iSize; BOOL fChild;
  int iCount=0,iBytes=0;
  printf("Maker: %s  Version: %d.%d  Password: %s\n",hGroup.GetMaker(),
         hGroup.GetVersion1(),hGroup.GetVersion2(),
         hGroup.GetPassword()[0] ? hGroup.GetPassword() : "None");
  if (hGroup.FindEntry(szWildcard,szName,&iSize,&fChild))
    do
      {
      printf("%-32s %9d%s\n",szName,iSize,fChild ? " (Group)" : "");
      iCount++; iBytes+=iSize;
      }
    while (hGroup.FindNextEntry(szWildcard,szName,&iSize,&fChild));
  printf("%d Entries, %d Bytes\n",iCount,iBytes);
  }

static bool Explode(C4Group &hGroup, const std::string &sDir)
  {
  if (!MakeDir(sDir)) { fprintf(stderr,"Cannot create %s\n",sDir.c_str()); return false; }
  // Collect the entries first: extracting restarts the group's search
  std::vector<std::pair<std::string,BOOL> > Entries;
  char szName[_MAX_FNAME+1]; int iSize; BOOL fChild;
  if (hGroup.FindEntry("*.*",szName,&iSize,&fChild))
    do Entries.push_back(std::make_pair(std::string(szName),fChild));
    while (hGroup.FindNextEntry("*.*",szName,&iSize,&fChild));
  for (auto &Entry : Entries)
    {
    if (Entry.second)
      {
      C4Group hChild;
      if (!hChild.OpenAsChild(&hGroup,Entry.first.c_str()))
        { fprintf(stderr,"%s: %s\n",Entry.first.c_str(),hChild.GetError()); return false; }
      bool fOkay = Explode(hChild,sDir+"\\"+Entry.first);
      hChild.Close();
      if (!fOkay) return false;
      }
    else if (!hGroup.ExtractEntry(Entry.first.c_str(),sDir.c_str()))
      { fprintf(stderr,"%s: %s\n",Entry.first.c_str(),hGroup.GetError()); return false; }
    }
  return true;
  }

static int Usage()
  {
  fprintf(stderr,"Usage: c4group <group> [-n] [-v] [-l [wildcard]] [-x dir] [-e dir]\n"
                 "                       [-a files] [-d files] [-k maker]\n");
  return 2;
  }

int main(int argc, char *argv[])
  {
  if (argc<2) return Usage();
  std::string sGroup = ToGroupPath(argv[1]);

  // Pre-scan for flags that affect opening
  BOOL fCreate=FALSE,fVerbose=FALSE;
  for (int i=2; i<argc; i++)
    {
    if (SEqual(argv[i],"-n")) fCreate=TRUE;
    if (SEqual(argv[i],"-v")) fVerbose=TRUE;
    }

  C4Group hGroup;
  hGroup.SetStdOutput(fVerbose);
  if (!hGroup.Open(sGroup.c_str(),fCreate))
    { fprintf(stderr,"%s: %s\n",argv[1],hGroup.GetError()); return 1; }

  int iResult=0;
  for (int i=2; i<argc && !iResult; i++)
    {
    const char *szOpt=argv[i];
    const char *szArg=(i+1<argc && argv[i+1][0]!='-') ? argv[i+1] : NULL;
    if (SEqual(szOpt,"-n") || SEqual(szOpt,"-v")) continue;
    if (SEqual(szOpt,"-l"))
      { List(hGroup,szArg ? szArg : "*.*"); if (szArg) i++; continue; }
    if (!szArg) return Usage();
    i++;
    std::string sArg = ToGroupPath(szArg);
    if (SEqual(szOpt,"-x"))
      {
      if (!MakeDir(sArg)) { fprintf(stderr,"Cannot create %s\n",szArg); iResult=1; }
      else if (!hGroup.ExtractEntry("*.*",sArg.c_str()))
        { fprintf(stderr,"Extract: %s\n",hGroup.GetError()); iResult=1; }
      }
    else if (SEqual(szOpt,"-e"))
      { if (!Explode(hGroup,sArg)) iResult=1; }
    else if (SEqual(szOpt,"-a"))
      { if (!hGroup.Add(sArg.c_str())) { fprintf(stderr,"Add: %s\n",hGroup.GetError()); iResult=1; } }
    else if (SEqual(szOpt,"-d"))
      { if (!hGroup.Delete(sArg.c_str())) { fprintf(stderr,"Delete: %s\n",hGroup.GetError()); iResult=1; } }
    else if (SEqual(szOpt,"-k"))
      hGroup.SetMaker(szArg);
    else
      return Usage();
    }

  if (!hGroup.Close() && !iResult)
    { fprintf(stderr,"Close: %s\n",hGroup.GetError()); iResult=1; }
  return iResult;
  }
