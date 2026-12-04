/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Handles group files */

#include <C4Group.h>

#include <utime.h>

//---------------------------- Global C4Group_Functions -------------------------------------------

// 4.07: 0x403350
BOOL C4Group_IsGroup(const char *szFilename)
	{
	C4Group hGroup; if (hGroup.Open(szFilename))	{ hGroup.Close(); return TRUE; }
	return FALSE;
	}

// 4.07: 0x403160
// (Planet can also copy into groups; 4.07 only copies plain items or
// extracts an entry from its parent group.)
BOOL C4Group_CopyItem(const char *szSource, const char *szTarget)
	{
	// Parameter check
	if (!szSource || !szTarget) return FALSE;

	// Source is a simple item
	if (ItemExists(szSource)) return CopyItem(szSource,szTarget);

	// Find the parent group of the source
	char szParentPath[StdMaxPath+1];
	SCopyL(szSource,szParentPath,StdMaxPath);
	while (TruncatePath(szParentPath))
		if (FileExists(szParentPath))
			{
			// Extract the entry
			C4Group hGroup;
			if (!hGroup.Open(szParentPath)) return FALSE;
			if (!hGroup.EntryCount(szSource+SLen(szParentPath)+1)) return FALSE;
			if (!hGroup.ExtractEntry(szSource+SLen(szParentPath)+1,szTarget))
				{ hGroup.Close(); return FALSE; }
			hGroup.Close();
			return TRUE;
			}

	return FALSE;
	}

// 4.07: 0x403110
void MemScramble(BYTE *bypBuffer, int iSize)
	{
	int cnt; BYTE temp;
	// XOR deface
	for (cnt=0; cnt<iSize; cnt++)
		bypBuffer[cnt] ^= 237;
	// BYTE swap
	for (cnt=0; cnt+2<iSize; cnt+=3)
		{
		temp = bypBuffer[cnt];
		bypBuffer[cnt] = bypBuffer[cnt+2];
		bypBuffer[cnt+2] = temp;
		}
	}

//---------------------------------- C4Group ---------------------------------------------

// 4.07: 0x403400
void C4GroupHeader::Init()
  {
  SCopy(C4GroupFileID,id);
  Ver1=C4GroupFileVer1; Ver2=C4GroupFileVer2;
  Entries=0;
  SCopyL("Unknown",Maker,C4GroupMaxMaker);
  Password[0]=0;
  }

// 4.07: 0x403440
C4GroupEntry::C4GroupEntry()
  {
  ZeroMem(this,sizeof(C4GroupEntry));
  }

// 4.07: 0x403460
void C4GroupEntry::Set(_finddata_t &Fdt, const char *szPath)
  {
  ZeroMem(this,sizeof(C4GroupEntry));
  SCopyL(Fdt.name,FileName,_MAX_FNAME);
  Size=Fdt.size;
  Time=Fdt.time_create;
  SCopy(szPath,DiskPath); AppendBackslash(DiskPath); SAppend(FileName,DiskPath);
  Status=C4GRES_OnDisk;
	Packed=FALSE;
	ChildGroup=FALSE;
  }

// 4.07: 0x4034e0
C4Group::C4Group()
  {
  // Port: 4.07 leaves the unused header bytes uninitialized, so new group
  // files carry leftover memory there. Zero them for reproducible files.
  ZeroMem(&Head,sizeof(Head));
  Init();
  StdOutput=FALSE;
	fnProcessCallback=NULL;
  }

// 4.07: 0x403560
void C4Group::Init()
  {
  // General
  Status=GRPF_Inactive;
  FileName[0]=0;
  // Child status
  Mother=NULL;
  ExclusiveChild=FALSE;
  // File only
  FilePtr=0;
  EntryOffset=0;
  Modified=FALSE;
  Head.Init();
  FirstEntry=NULL;
  SearchPtr=NULL;
  // Folder only
  hFdt=-1;
  // Error status
  Error("No Error");
  }

// 4.07: 0x4035c0
C4Group::~C4Group()
  {
  Clear();
  }

// 4.07: 0x403610
BOOL C4Group::Error(const char *szStatus)
  {
  SCopyL(szStatus,ErrorString,C4GroupMaxError);
  return FALSE;
  }

// 4.07: 0x403630
void C4Group::SetStdOutput(BOOL fStatus)
  {
  StdOutput=fStatus;
  }

// 4.07: 0x403640
// (Planet also rejects an empty name and clears itself when the mother fails.)
BOOL C4Group::Open(const char *szGroupName, BOOL fCreate)
  {
  if (!szGroupName) return Error("Open: Null Parameter");

  // Real reference
  if (FileExists(szGroupName))
    {
    // Init
    Init();
    // Open group or folder
    return OpenReal(szGroupName);
    }

  // If requested, try creating a new group file
  if (fCreate)
    {
    CStdFile temp;
    if (temp.Create(szGroupName,FALSE))
      {
      // Temporary file has been created
      temp.Close();
      // Init
      Init();
      Status=GRPF_File;
      SCopyL(szGroupName,FileName,StdMaxPath);
      return TRUE;
      }
    }

  // While not a real reference (child group), trace back to mother group or folder.
  // Open mother and child in exclusive mode.
  char szRealGroup[StdMaxPath+1];
  SCopyL(szGroupName,szRealGroup,StdMaxPath);
  do
    { if (!TruncatePath(szRealGroup)) return Error("Open: File not found"); }
  while (!FileExists(szRealGroup));

  // Open mother and child in exclusive mode
  C4Group *pMother;
	if (!(pMother=new C4Group))
		return Error("Open: mem");
	pMother->SetStdOutput(StdOutput);
	if (!pMother->Open(szRealGroup))
		return Error("Open: Cannot open mother"); // 4.07 bug: leaks pMother
	return OpenAsChild(pMother,szGroupName+SLen(szRealGroup)+1,TRUE);
  }

// 4.07: 0x403840
// (Planet fixes the name case through _findfirst and checks C4Group_Ignore.)
BOOL C4Group::OpenReal(const char *szFilename)
  {
  SCopyL(szFilename,FileName,StdMaxPath);

  // Folder
  if (FileAttributes(FileName) & _A_SUBDIR)
    {
		// Ignore
		if (SEqual(GetFilename(szFilename),".")
		 || SEqual(GetFilename(szFilename),".."))
			return FALSE;
		// OpenReal: Simply set status and return
    Status=GRPF_Folder;
		SCopyL("Open directory",Head.Maker,C4GroupMaxMaker);
    ResetSearch();
		// Success
    return TRUE;
    }

  // File: Try reading header and entries
  if (OpenRealGrpFile())
    {
    Status=GRPF_File;
    ResetSearch();
    return TRUE;
    }

  return FALSE;
  }

// 4.07: 0x403900
BOOL C4Group::OpenRealGrpFile()
  {
  int cnt,file_entries;
  C4GroupEntryCore corebuf;

  // Open StdFile
  if (!StdFile.Open(FileName,TRUE)) return Error("OpenRealGrpFile: Cannot open standard file");

  // Read header
  if (!StdFile.Read((BYTE*)&Head,sizeof(C4GroupHeader))) return Error("OpenRealGrpFile: Error reading header");
	MemScramble((BYTE*)&Head,sizeof(C4GroupHeader));
  EntryOffset+=sizeof(C4GroupHeader);

  // Check Header (4.07 accepts version 1.1 only)
  if (!SEqual(Head.id,C4GroupFileID)
   || (Head.Ver1!=C4GroupFileVer1) || (Head.Ver2!=C4GroupFileVer2))
     return Error("OpenRealGrpFile: Invalid header");

  // Read Entries
	file_entries=Head.Entries;
	Head.Entries=0; // Reset, will be recounted by AddEntry
  for (cnt=0; cnt<file_entries; cnt++)
    {
    if (!StdFile.Read((BYTE*)&corebuf,sizeof(C4GroupEntryCore))) return Error("OpenRealGrpFile: Error reading entries");
    EntryOffset+=sizeof(C4GroupEntryCore);
    if (!AddEntry(C4GRES_InGroup,corebuf.ChildGroup,
                  corebuf.FileName,corebuf.Size,corebuf.Time))
      return Error("OpenRealGrpFile: Cannot add entry");
    }

  return TRUE;
  }

// 4.07: 0x403a90
BOOL C4Group::AddEntry(int status, BOOL childgroup,
                       const char *fname, int size, time32_t time,
                       const char *entryname,
                       BYTE *membuf, BOOL fDeleteOnDisk)
  {

  // Folder: add file to folder immediately
  if (Status==GRPF_Folder)
    {

    // Get path to target folder file
    char tfname[StdMaxPath+1];
    SCopy(FileName,tfname);
    AppendBackslash(tfname);
    if (entryname) SAppend(entryname,tfname);
    else SAppend(GetFilename(fname),tfname);

    switch (status)
      {

      case C4GRES_OnDisk: // Copy/move file to folder
        return ( CopyItem(fname,tfname) && (!fDeleteOnDisk || EraseItem(fname)) );

			case C4GRES_InMemory: // Save buffer to file in folder
				{
        CStdFile hFile;
        BOOL fOkay=FALSE; // Port: 4.07 returns an unset value if Create fails
        if (hFile.Create(tfname,childgroup))
          fOkay = hFile.Write(membuf,size);
        hFile.Close();
        return fOkay;
				}

      // InGrp & Deleted ignored
      }

    return Error("Add to folder: Invalid request");
    }


  // Group file: add to virtual entry list

  C4GroupEntry *nentry,*lentry,*centry;

  // Delete existing entries of same name
  centry=GetEntry(GetFilename(entryname ? entryname : fname));
  if (centry) { centry->Status=C4GRES_Deleted; Head.Entries--; }

  // Allocate memory for new entry
  if (!(nentry=new C4GroupEntry)) return FALSE;

  // Find end of list
  for (lentry=FirstEntry; lentry && lentry->Next; lentry=lentry->Next);

  // Init entry core data
  if (entryname) SCopyL(entryname,nentry->FileName,_MAX_FNAME);
  else SCopyL(GetFilename(fname),nentry->FileName,_MAX_FNAME);
  nentry->Size=size;
  nentry->Time=time;
  nentry->ChildGroup=childgroup;
  nentry->Offset=0;
	nentry->DeleteOnDisk=fDeleteOnDisk;
  if (lentry) nentry->Offset=lentry->Offset+lentry->Size;

  // Init list entry data
  SCopyL(fname,nentry->DiskPath,StdMaxPath);
  nentry->Status=status;
  nentry->bpMemBuf=membuf;
  nentry->Next=NULL;

  // Append entry to list
  if (lentry) lentry->Next=nentry;
  else FirstEntry=nentry;

  // Increase virtual file count of group
  Head.Entries++;

  return TRUE;
  }

// 4.07: 0x403d90
C4GroupEntry* C4Group::GetEntry(const char *szName)
  {
  if (Status==GRPF_Folder) return NULL;
  C4GroupEntry *centry;
  for (centry=FirstEntry; centry; centry=centry->Next)
    if (centry->Status!=C4GRES_Deleted)
      if (WildcardMatch(szName,centry->FileName))
        return centry;
  return NULL;
  }

// 4.07: 0x403df0
// (4.07 does not stamp version, creation, original or maker, does not sort,
// and never writes a child group back to its mother. The temp file is
// created next to the group file.)
BOOL C4Group::Close()
  {
  C4GroupEntry *centry;
  C4GroupEntryCore *save_core;
  BOOL fRewrite=FALSE;
  int cscore;
  char szTempFileName[StdMaxPath+1],szGrpFileName[StdMaxPath+1];

  if (Status==GRPF_Inactive) return FALSE;

  // Child: close (exclusive) mother, no rewrite
  if (Mother)
    {
    if (ExclusiveChild)
      {
      Mother->Close();
      delete Mother;
      Mother=NULL;
      }
    Clear();
    return TRUE;
    }

  // Folder: just close
  if (Status==GRPF_Folder)
    { Clear(); return TRUE; }

  // Rewrite check
  for (centry=FirstEntry; centry; centry=centry->Next)
    if (centry->Status!=C4GRES_InGroup)
      fRewrite=TRUE;
  if (Modified) fRewrite=TRUE;
  if (Head.Entries==0) fRewrite=TRUE;

  // No rewrite: just close
  if (!fRewrite)
    { Clear(); return TRUE; }

  if (StdOutput) printf("Writing group file...\n");

	// Port: _chmod(FileName,200) made the file writable; not needed here

  // Create temporary core list with new actual offsets to be saved
  if (!(save_core = new C4GroupEntryCore [Head.Entries]))
    { Clear(); return Error("Close: Insufficient memory"); }
  cscore=0;
  for (centry=FirstEntry; centry; centry=centry->Next)
    if (centry->Status!=C4GRES_Deleted)
      {
      save_core[cscore]=(C4GroupEntryCore)*centry;
      // Make actual offset
      save_core[cscore].Offset=0;
      if (cscore>0) save_core[cscore].Offset=save_core[cscore-1].Offset+save_core[cscore-1].Size;
      cscore++;
      }

  // Create target temp file
  SCopy(FileName,szGrpFileName);
  SCopy(FileName,szTempFileName);
  MakeTempFilename(szTempFileName);
  // (Temp file must not have the same name as the group.)
  if (SEqual(szTempFileName,szGrpFileName))
    {
    SAppend(".tmp",szTempFileName); // Add a second temp extension
    MakeTempFilename(szTempFileName);
    }

	// Create the new (temp) group file
  CStdFile tfile;
  if (!tfile.Create(szTempFileName,TRUE))
    { Clear(); delete [] save_core; return Error("Close: ..."); }

  // Save header and core list
	C4GroupHeader headbuf = Head;
	MemScramble((BYTE*)&headbuf,sizeof(C4GroupHeader));
  if (!tfile.Write((BYTE*)&headbuf,sizeof(C4GroupHeader))
   || !tfile.Write((BYTE*)save_core,Head.Entries*sizeof(C4GroupEntryCore)))
    { Clear(); tfile.Close(); delete [] save_core; return Error("Close: ..."); }
  delete [] save_core;

  // Save Entries to temp file
  for (centry=FirstEntry; centry; centry=centry->Next)
    if (!AppendEntry2StdFile(centry,tfile))
      { tfile.Close(); return FALSE; } // (Planet also clears the group here)
  tfile.Close();

	// Clear (close file)
  Clear();

  // Delete old group file, rename new file
  if (FileExists(szGrpFileName))
    if (!EraseFile(szGrpFileName))
      return Error("Close: Cannot erase temp file");
  if (!RenameFile(szTempFileName,szGrpFileName)) return Error("Close: Cannot rename group file");

  return TRUE;
  }

// 4.07: 0x404200
void C4Group::Clear()
  {
  // Delete entries
  C4GroupEntry *next;
  while (FirstEntry)
    {
    next=FirstEntry->Next;
    delete FirstEntry;
    FirstEntry=next;
    }
  // Close std file
  StdFile.Close();
  // Delete mother
  if (Mother && ExclusiveChild)
    {
    delete Mother;
    Mother=NULL;
    }
  // Release fdt search
  if (hFdt>-1) _findclose(hFdt);
  // Reset
  Init();
  }

// 4.07: 0x404290
BOOL C4Group::AppendEntry2StdFile(C4GroupEntry *centry, CStdFile &hTarget)
  {
  CStdFile hSource;
  int csize;
  BYTE fbuf;

  switch (centry->Status)
    {

    case C4GRES_InGroup: // Copy from group to std file
      if (!SetFilePtr(centry->Offset))
        return Error("AE2S: Cannot set file pointer");
      for (csize=centry->Size; csize>0; csize--)
				{
        if (!Read(&fbuf,1))
					return Error("AE2S: Cannot read entry from group file");
				if (!hTarget.Write(&fbuf,1))
          return Error("AE2S: Cannot write to target file");
				}
      break;

    case C4GRES_OnDisk: // Copy/move from disk item to std file
			{
      char szFileSource[StdMaxPath+1];
      SCopy(centry->DiskPath,szFileSource);

      // Disk item is a directory
      if (FileAttributes(centry->DiskPath) & _A_SUBDIR)
        return Error("AE2S: Cannot add directory to group file");

      // Append disk source to target file
      if (!hSource.Open(szFileSource,centry->ChildGroup))
        return Error("AE2S: Cannot open on-disk file");
      for (csize=centry->Size; csize>0; csize--)
				{
        if (!hSource.Read(&fbuf,1))
          { hSource.Close(); return Error("AE2S: Cannot read on-disk file"); }
				if (!hTarget.Write(&fbuf,1))
          { hSource.Close(); return Error("AE2S: Cannot write to target file"); }
				}
      hSource.Close();

			// Erase disk source if requested
			if (centry->DeleteOnDisk)
				EraseItem(szFileSource);

      break;
			}

    case C4GRES_InMemory: // Copy from mem to std file
      if (!centry->bpMemBuf) return Error("AE2S: no buffer");
      if (!hTarget.Write(centry->bpMemBuf,centry->Size)) return Error("AE2S: writing error");
      break;

    case C4GRES_Deleted: // Don't save
      break;

    default: // Unknown file status
      return Error("AE2S: Unknown file status");

    }

  return TRUE;
  }

// 4.07: 0x4044f0
void C4Group::ResetSearch()
  {
  switch (Status)
    {
    case GRPF_Folder:
			{
      if (hFdt>-1) _findclose(hFdt);
      static char szSearchPath[StdMaxPath+1];
      SCopy(FileName,szSearchPath); AppendBackslash(szSearchPath);
      SAppend("*.*",szSearchPath);
      SearchPtr=NULL;
      if ((hFdt=_findfirst(szSearchPath,&Fdt))>-1)
        {
        FolderSearchEntry.Set(Fdt,FileName);
        SearchPtr=&FolderSearchEntry;
        }
      break;
			}
    case GRPF_File:
      SearchPtr=FirstEntry;
      break;
    }
  }

// 4.07: 0x4045a0
C4GroupEntry* C4Group::GetNextFolderEntry()
  {
  if (hFdt<0) return NULL;
  if (_findnext(hFdt,&Fdt)!=0) return NULL;
  FolderSearchEntry.Set(Fdt,FileName);
  return &FolderSearchEntry;
  }

// 4.07: 0x4045f0
// (Planet checks C4Group_Ignore; 4.07 only skips "." and "..".)
C4GroupEntry* C4Group::SearchNextEntry(const char *szName)
  {
	// Search by group type
  C4GroupEntry *pEntry;
  switch (Status)
    {
		// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    case GRPF_File:
      for (pEntry=SearchPtr; pEntry; pEntry=pEntry->Next)
        if (pEntry->Status!=C4GRES_Deleted)
          if (WildcardMatch(szName,pEntry->FileName))
            {
            SearchPtr=pEntry->Next;
            return pEntry;
            }
      break;
		// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    case GRPF_Folder:
      for (pEntry=SearchPtr; pEntry; pEntry=GetNextFolderEntry())
        if (WildcardMatch(szName,pEntry->FileName))
					if (!SEqual(pEntry->FileName,".") && !SEqual(pEntry->FileName,".."))
            {
            LastFolderSearchEntry=(*pEntry);
            pEntry=&LastFolderSearchEntry;
            SearchPtr=GetNextFolderEntry();
            return pEntry;
            }
      break;
		// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
    }
	// No entry found: reset search pointer
  SearchPtr=NULL;
  return NULL;
  }

// 4.07: 0x404700
BOOL C4Group::SetFilePtr(int iOffset)
  {
  if (Status==GRPF_Folder)
		return Error("Function not implemented for Folders");

  // Rewind if necessary
  if (FilePtr>iOffset)
    if (!RewindFilePtr()) return FALSE;

  // Advance to target pointer
  if (FilePtr<iOffset)
    if (!AdvanceFilePtr(iOffset-FilePtr)) return FALSE;

  return TRUE;
  }

// 4.07: 0x404760
BOOL C4Group::Advance(int iOffset)
	{
	BYTE buf;
	for (; iOffset>0; iOffset--)
		if (!Read(&buf,1)) return FALSE;
	return TRUE;
	}

// 4.07: 0x4047a0
BOOL C4Group::Read(void *pBuffer, int iSize)
  {

  switch (Status)
    {
    case GRPF_File:
      // Child group: read from mother group
      if (Mother)
        {
        if (!Mother->Read(pBuffer,iSize))
          { RewindFilePtr(); return Error("Read:"); }
        }
      // Regular group: read from standard file
      else
        {
        if (!StdFile.Read(pBuffer,iSize))
          { RewindFilePtr(); return Error("Read:"); }
        }
      FilePtr+=iSize;
      break;
    case GRPF_Folder:
      if (!StdFile.Read(pBuffer,iSize)) return Error("Read: Error reading from folder contents");
      break;
    }

  return TRUE;
  }

// 4.07: 0x404860
// (Planet makes sure the mother is still at the child's position first.)
BOOL C4Group::AdvanceFilePtr(int iOffset)
  {
  // Child group file: pass command to mother
  if (Mother)
    {
    if (!Mother->AdvanceFilePtr(iOffset))
			return FALSE;
    }
  // Regular group or open folder
  else
    {
    if (!StdFile.Advance(iOffset))
			return FALSE;
    }

	// Advanced
  FilePtr+=iOffset;

  return TRUE;
  }

// 4.07: 0x4048c0
BOOL C4Group::RewindFilePtr()
  {

  // Regular group or open folder: rewind standard file
  if (!Mother)
    {
    if (!StdFile.Rewind()) // Set to group file start
			return FALSE;
    if (!StdFile.Advance(EntryOffset)) // Advance data offset
			return FALSE;
    }
  // Child group file: pass command to mother
  else
    {
    if (!Mother->SetFilePtr2Entry(FileName)) // Set to group file start
			return FALSE;
    if (!Mother->AdvanceFilePtr(EntryOffset)) // Advance data offset
			return FALSE;
    }

  FilePtr=0;

  return TRUE;
  }

// 4.07: 0x404940
BOOL C4Group::Add(const char *szFiles)
  {
  if (StdOutput) printf("%s...\n","Adding");

  // Add files
  char szFileName[StdMaxPath+1];
  int iFileCount = 0;
  long lAttrib = _A_ARCH | _A_SYSTEM | _A_HIDDEN | _A_RDONLY; // 0x27 (Planet adds directories)
  struct _finddata_t fdt; intptr_t fdthnd;

	// Process segmented path & search wildcards
  for (int cseg=0; SCopySegment(szFiles,cseg,szFileName,';',0); cseg++)
    if ((fdthnd=_findfirst( (char*) szFileName, &fdt))>=0)
      {
      do
        {
        if (fdt.attrib & lAttrib)
          {
					// Compose item path
					// 4.07 bug: copies the whole szFiles, not the segment (as in Planet)
          SCopy(szFiles,szFileName); SCopy(fdt.name,GetFilename(szFileName));
					// File count
          iFileCount++;
					// Process output
          if (StdOutput) printf("%s\n",GetFilename(szFileName));
					// AddEntryOnDisk
          AddEntryOnDisk(szFileName);
          }
        }
      while (_findnext(fdthnd,&fdt)==0);
      _findclose(fdthnd);
      }

	if (StdOutput) printf("%d file(s) %s.\n",iFileCount,"added");

  return TRUE;
  }

// 4.07: 0x404aa0
// (Planet also packs directories and skips the group itself.)
BOOL C4Group::AddEntryOnDisk(const char *szFilename,
														 const char *szAddAs,
														 BOOL fMove)
  {

	// Determine size
	BOOL fIsGroup = C4Group_IsGroup(szFilename);
	int iSize = fIsGroup ? UncompressedFileSize(szFilename) : FileSize(szFilename);

	// AddEntry
  return AddEntry(C4GRES_OnDisk,
                  fIsGroup,
                  szFilename,
                  iSize,
                  FileTime(szFilename),
                  szAddAs,
									NULL,
									fMove);

  }

// 4.07: 0x404b00
// (Planet calls DeleteEntry, which 4.07 does not have.)
BOOL C4Group::Delete(const char *szFiles)
  {
  int fcount;
  C4GroupEntry *tentry;

	// Segmented file specs
	if (SCharCount(';',szFiles))
		{
		BOOL success=TRUE;
		char filespec[_MAX_FNAME+1];
		for (int cseg=0; SCopySegment(szFiles,cseg,filespec,';',_MAX_FNAME); cseg++)
			if (!Delete(filespec))
				success=FALSE;
		return success;
		}

  // Delete all matching Entries
  ResetSearch(); fcount=0;
  while ((tentry=SearchNextEntry(szFiles)))
    {
    // StdOutput
    if (StdOutput) printf("%s\n",tentry->FileName);
		switch (Status)
			{
			case GRPF_File:
				// Delete status and update virtual file count
				tentry->Status=C4GRES_Deleted;
				Head.Entries--;
				break;
			case GRPF_Folder:
				EraseItem(tentry->DiskPath);
				break;
			}
		fcount++;
    }

  // StdOutput
  if (StdOutput) printf("%d file(s) deleted.\n",fcount);

  return TRUE;
  }

// 4.07: 0x404c20
// (This is Planet's Extract and ExtractEntry in one: szFiles may hold
// wildcards. Planet reserves the target name with a dummy file first.)
BOOL C4Group::ExtractEntry(const char *szFiles, const char *szExtractTo)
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
	      if (!RenameFile(szTempFName,szTargetFName)) return Error("Extract: Cannot rename temporary file");
	      // Set output file time
	      struct utimbuf tftime; // Port: _utimbuf/_utime
	      tftime.actime=tentry->Time;
	      tftime.modtime=tentry->Time;
	      char szOSPath[StdOSMaxPath];
	      utime(StdOSPath(szTargetFName,szOSPath),&tftime);
	      break;
				}
	    case GRPF_Folder: // Copy item from folder to target
	      if (!CopyItem(tentry->DiskPath,szTargetFName)) return Error("Extract: Cannot copy item");
	      break;
	    }

    fcount++;
    }

  if (StdOutput) printf("%d file(s) extracted.\n",fcount);

  return TRUE;
  }

// 4.07: 0x404f40
// (Planet looks up the entry's original name case and builds the folder
// path with GetFullName.)
BOOL C4Group::OpenAsChild(C4Group *pMother,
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

    C4Group *pMother2;
    if (!(pMother2=new C4Group)) return Error("OpenAsChild: mem");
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
	SCopy(Mother->FileName,path); AppendBackslash(path); SAppend(FileName,path);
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

// 4.07: 0x405240
BOOL C4Group::AccessEntry(const char *szWildCard,
                             int *iSize, char *sFileName)
  {
  char fname[_MAX_FNAME+1];
  if (!FindEntry(szWildCard,fname,iSize))
		return FALSE;
  if (!SetFilePtr2Entry(fname))
		return FALSE;
  if (sFileName) SCopy(fname,sFileName);
  return TRUE;
  }

// 4.07: 0x4052c0
BOOL C4Group::AccessNextEntry(const char *szWildCard,
                                 int *iSize, char *sFileName)
  {
  char fname[_MAX_FNAME+1];
  if (!FindNextEntry(szWildCard,fname,iSize)) return FALSE;
  if (!SetFilePtr2Entry(fname)) return FALSE;
  if (sFileName) SCopy(fname,sFileName);
  return TRUE;
  }

// 4.07: 0x405340
BOOL C4Group::SetFilePtr2Entry(const char *szName)
  {
  switch (Status)
    {

		case GRPF_File:
			{
      C4GroupEntry *centry;
      if (!(centry=GetEntry(szName))) return FALSE;
      if (centry->Status!=C4GRES_InGroup) return FALSE;
      return SetFilePtr(centry->Offset);
			}

		case GRPF_Folder:
			{
      StdFile.Close();
      char path[StdMaxPath+1]; SCopy(FileName,path);
      AppendBackslash(path); SAppend(szName,path);
			BOOL childgroup = C4Group_IsGroup(path);
      return StdFile.Open(path,childgroup);
			}

		}
  return FALSE;
  }

// 4.07: 0x405420
BOOL C4Group::FindEntry(const char *szWildCard, char *sFileName, int *iSize, BOOL *fChild)
  {
  ResetSearch();
  return FindNextEntry(szWildCard,sFileName,iSize,fChild);
  }

// 4.07: 0x405450
// (Planet checks szWildCard instead of sFileName and has fStartAtFilename.)
BOOL C4Group::FindNextEntry(const char *szWildCard,
														char *sFileName,
														int *iSize,
														BOOL *fChild)
  {
  C4GroupEntry *centry;
  if (!sFileName) return FALSE;
  if (!(centry=SearchNextEntry(szWildCard))) return FALSE;
  SCopy(centry->FileName,sFileName);
  if (iSize) *iSize=centry->Size;
	if (fChild) *fChild=centry->ChildGroup;
  return TRUE;
  }

// 4.07: 0x4054b0
BOOL C4Group::Add(const char *szName, void *pBuffer, int iSize,
									BOOL fChild)
  {
	return AddEntry(C4GRES_InMemory, fChild,
                  szName,iSize,(time32_t)time(NULL),
                  szName,
                  (BYTE*) pBuffer,
									FALSE);
  }

// 4.07: 0x405850
const char* C4Group::GetName()
  {
  return FileName;
  }

// 4.07: 0x405860
int C4Group::EntryCount(const char *szWildCard)
  {
  int fcount;
  C4GroupEntry *tentry;
  // All files if no wildcard
  if (!szWildCard) szWildCard="*.*";
  // Match wildcard
  ResetSearch(); fcount=0;
  while ((tentry=SearchNextEntry(szWildCard))) fcount++;
  return fcount;
  }

// 4.07: 0x4058a0
int C4Group::EntrySize(const char *szWildCard)
  {
  int fsize;
  C4GroupEntry *tentry;
  // All files if no wildcard
  if (!szWildCard) szWildCard="*.*";
  // Match wildcard
  ResetSearch(); fsize=0;
  while ((tentry=SearchNextEntry(szWildCard)))
    fsize+=tentry->Size;
  return fsize;
  }

// 4.07: 0x4058f0
// (Planet can append zeros.)
BOOL C4Group::LoadEntry(const char *szEntryName, BYTE **lpbpBuf, int *ipSize)
  {
  int size;

  // Access entry, allocate buffer, read data
  (*lpbpBuf)=NULL; if (ipSize) *ipSize=0;
  if (!AccessEntry(szEntryName,&size)) return Error("LoadEntry: Not found");
  // Port: one zero byte more. 4.07 gave the buffer without a terminating
  // zero, and several callers parse it as a string (heap luck in 1998).
  // The size and the data are unchanged.
  if (!(*lpbpBuf = new BYTE [size+1])) return Error("LoadEntry: Insufficient memory");
  (*lpbpBuf)[size]=0;
  if (!Read(*lpbpBuf,size)) return Error("LoadEntry: Reading error"); // 4.07 bug: keeps the buffer

  if (ipSize) *ipSize=size;
  return TRUE;
  }

// 4.07: 0x4059a0
void C4Group::SetMaker(const char *szMaker)
  {
  if (!SEqual(szMaker,Head.Maker)) Modified=TRUE;
  SCopyL(szMaker,Head.Maker,C4GroupMaxMaker);
  }

// 4.07: 0x4059e0
void C4Group::SetPassword(const char *szPassword)
  {
  if (!SEqual(szPassword,Head.Password)) Modified=TRUE;
  SCopyL(szPassword,Head.Password,C4GroupMaxPassword);
  }

// 4.07: 0x405a20
const char *C4Group::GetMaker()
  {
  return Head.Maker;
  }
