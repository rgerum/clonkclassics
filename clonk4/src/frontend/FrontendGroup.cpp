/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The frontend's copy of C4Group: the functions that the engine lacks or
   that differ from the engine's (FrontendGroup.h). Everything else is the
   engine's C4Group (src/engine/C4Group.cpp). The 1998 member offsets in
   the comments are those of the frontend's 0x1d30-byte C4Group. */

#include "stdafx.h"
#include "FrontendGroup.h"

#include <Standard.h>
#include <StdFile.h>
#include <CStdFile.h>

#include <utime.h>

// 4.07: 0x420190
int SortRank(const char *szElement, const char *szSortList)
  {
  int cnt;
  char csegment[_MAX_FNAME+1];

  for (cnt=0; SCopySegment(szSortList,cnt,csegment,'|',_MAX_FNAME); cnt++)
    if (WildcardMatch(szElement,csegment)) // 4.07?: Planet passes (csegment,szElement)
      return (SCharCount('|',szSortList)+1)-cnt;

  return 0;
  }

// 4.07: 0x41f270
BOOL C4FrontendGroup::Add(const char *szFile, const char *szAddAs)
  {
  if (StdOutput) printf("Adding %s as %s...\n",GetFilename(szFile),szAddAs);
  return AddEntryOnDisk(szFile,szAddAs);
  }

// 4.07: 0x420230
BOOL C4FrontendGroup::Sort(const char *szSortList)
  {
  BOOL fBubble;
  C4GroupEntry *centry,*prev,*next,*nextnext;

  if (!szSortList || !szSortList[0]) return FALSE;

  if (StdOutput) printf("Sorting...\n");

  do
    {
    fBubble=FALSE;

    for (prev=NULL,centry=FirstEntry; centry; prev=centry,centry=next)
      if ((next=centry->Next))
        if ( SortRank(centry->FileName,szSortList)
             < SortRank(next->FileName,szSortList) )
          {
          nextnext=next->Next;
          if (prev) prev->Next=next;
          else FirstEntry=next;
          next->Next=centry;
          centry->Next=nextnext;
          next=nextnext;

          fBubble=TRUE;
          Modified=TRUE;
          }

    }
  while (fBubble);

  return TRUE;
  }

// 4.07: 0x41f3d0
BOOL C4FrontendGroup::ExtractEntry(const char *szFiles, const char *szExtractTo)
  {

  // StdOutput
  if (StdOutput)
    {
    printf("Extracting");
    if (szExtractTo) printf(" to %s",szExtractTo);
    printf("...\n");
    }

  int fcount=0;
  int cbytes,tbytes;
  C4GroupEntry *tentry;
  CStdFile tfile;
  char szTempFName[StdMaxPath+1],szTargetFName[StdMaxPath+1];

  cbytes=0; tbytes=EntrySize();

  // Search all entries
  ResetSearch();
  while ((tentry=SearchNextEntry(szFiles)))
    {
    // Process data & output
    cbytes+=tentry->Size;
    if (StdOutput) printf("%s\n",tentry->FileName);
    if (fnProcessCallback)
      fnProcessCallback(tentry->FileName,100*cbytes/Max(tbytes,1));

    // Target file name
    if (szExtractTo)
      {
      SCopy(szExtractTo,szTargetFName);
      if (FileAttributes(szTargetFName) & _A_SUBDIR)
        {
        AppendBackslash(szTargetFName);
        SAppend(tentry->FileName,szTargetFName);
        }
      }
    else
      SCopy(tentry->FileName,szTargetFName);

    // Extract
    switch (Status)
      {
      case GRPF_File: // Copy entry to target
        {
        // Make temp target file name
        SCopy(szTargetFName,szTempFName);
        MakeTempFilename(szTempFName);
        // Create temp target file (child groups are compressed again)
        if (!tfile.Create(szTempFName,tentry->ChildGroup))
          return Error("Extract: Cannot create target file");
        // Write entry file to temp target file
        if (!AppendEntry2StdFile(tentry,tfile))
          { tfile.Close(); return FALSE; } // 4.07 bug: leaves the temp file
        // Close target file
        tfile.Close();
        // Make temp file to original file
        if (FileExists(szTargetFName))
          if (!EraseFile(szTargetFName))
            return Error("Extract: Cannot erase temporary file");
        if (!RenameFile(szTempFName,szTargetFName))
          return Error("Extract: Cannot rename temporary file");
        // Set output file time
        struct utimbuf tftime; // Port: _utimbuf/_utime
        tftime.actime=tentry->Time;
        tftime.modtime=tentry->Time;
        char szOSPath[StdOSMaxPath];
        utime(StdOSPath(szTargetFName,szOSPath),&tftime);
        break;
        }
      case GRPF_Folder: // Copy item from folder to target
        if (!CopyItem(tentry->DiskPath,szTargetFName))
          return Error("Extract: Cannot copy item");
        break;
      }

    fcount++;
    }

  if (StdOutput) printf("%d file(s) extracted.\n",fcount);

  // 4.07: no closing ResetSearch (the engine's copy has one)
  return TRUE;
  }

// 4.07: 0x41f6f0
BOOL C4FrontendGroup::OpenAsChild(C4Group *pMother,
       const char *szEntryName, BOOL fExclusive)
  {

  if (!pMother) return Error("OpenAsChild: No mother specified");

  if (SCharCount('*',szEntryName)) return Error("OpenAsChild: No wildcards allowed");

  // Open nested child group check: If szEntryName is a reference to
  // a nested group, open the first mother, then open the child
  // in exclusive mode

  if (SCharCount('\\',szEntryName))
    {
    char mothername[StdMaxPath+1];
    SCopyUntil(szEntryName,mothername,'\\',StdMaxPath);

    C4FrontendGroup *pMother2;
    if (!(pMother2=new C4FrontendGroup)) return Error("OpenAsChild: mem");
    pMother2->SetStdOutput(StdOutput);
    if (!pMother2->OpenAsChild(pMother,mothername,TRUE)) return Error("OpenAsChild: Cannot open mother");
    return OpenAsChild(pMother2,szEntryName+SLen(mothername)+1,TRUE);
    }

  // Init
  SCopyL(szEntryName,FileName,StdMaxPath);
  Mother=pMother;
  ExclusiveChild=fExclusive;

  // Folder: Simply set status and return
  char path[StdMaxPath+1];
  // Port: Mother->FileName (protected in the engine's C4Group) through GetName
  SCopy(Mother->GetName(),path); AppendBackslash(path); SAppend(FileName,path);
  if (FileAttributes(path) & _A_SUBDIR)
    {
    SCopy(path,FileName);
    Status=GRPF_Folder;
    ResetSearch();
    return TRUE;
    }

  // File
  Status=GRPF_File;

  // Access entry in mother group
  if (!Mother->AccessEntry(FileName))
    return Error("OpenAsChild: Entry not in mother group");

  // Read header
  if (!Mother->Read(&Head,sizeof(C4GroupHeader)))
    return Error("OpenAsChild: Entry reading error");
  MemScramble((BYTE*)&Head,sizeof(C4GroupHeader));
  EntryOffset+=sizeof(C4GroupHeader);

  // Check Header
  if (!SEqual(Head.id,C4GroupFileID)
   || (Head.Ver1!=C4GroupFileVer1) || (Head.Ver2!=C4GroupFileVer2))
     return Error("OpenAsChild: Invalid Header");

  // Read Entries
  C4GroupEntryCore corebuf;
  int file_entries=Head.Entries;
  Head.Entries=0; // Reset, will be recounted by AddEntry
  for (int cnt=0; cnt<file_entries; cnt++)
    {
    if (!Mother->Read(&corebuf,sizeof(C4GroupEntryCore)))
      return Error("OpenAsChild: Entry reading error");
    EntryOffset+=sizeof(C4GroupEntryCore);
    if (!AddEntry(C4GRES_InGroup,corebuf.ChildGroup,
                  corebuf.FileName,corebuf.Size,corebuf.Time))
      return Error("OpenAsChild: Insufficient memory");
    }

  ResetSearch();

  return TRUE;
  }

// 4.07: 0x41fbe0
BOOL C4FrontendGroup::FindNextEntry(const char *szWildCard, char *sFileName, int *iSize)
  {
  C4GroupEntry *centry;
  if (!sFileName) return FALSE;
  if (!(centry=SearchNextEntry(szWildCard))) return FALSE;
  SCopy(centry->FileName,sFileName);
  if (iSize) *iSize=centry->Size;
  return TRUE;
  }
