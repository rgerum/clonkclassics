/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Handles group files */

/* 4.07 reconstruction. Compared with Planet, the 4.07 C4Group is a
   smaller class: no Move/Rename/Sort/View/Extract (ExtractEntry takes the
   wildcard itself), no directory packing, no creation/original stamps, no
   temp path or sort list, no HoldBuffer, and changes to a child group are
   never written back. Groups have version 1.1. */

#pragma once

#include <Platform.h>
#include <Standard.h>
#include <StdFile.h>
#include <CStdFile.h>
#include <StdWindows.h>
#include <C4Prototypes.h>

const int C4GroupFileVer1=1, C4GroupFileVer2=1;

const int C4GroupMaxMaker    = 30,
          C4GroupMaxPassword = 30,
					C4GroupMaxError		 = 100;

#define C4GroupFileID "RedWolf Design GrpFolder"

BOOL C4Group_IsGroup(const char *szFilename); // 4.07: 0x403350
BOOL C4Group_CopyItem(const char *szSource, const char *szTarget); // 4.07: 0x403160

void MemScramble(BYTE *bypBuffer, int iSize); // 4.07: 0x403110

// 4.07: 0x403340 DeleteObject (C4Def::Clear frees Picture and Image with it)
void DeleteBitmap(HBITMAP hbmp);

// On disk (scrambled with MemScramble)
class C4GroupHeader
  {
  public:
    char id[24+1];
    int32_t Ver1,Ver2;
    int32_t Entries;
    char Maker[C4GroupMaxMaker+1];
    char Password[C4GroupMaxPassword+1];
    // 4.07 never sets the rest. Planet keeps Creation and Original at 0x68
    // and 0x6c. The original files hold leftover memory here.
    BYTE fbuf[102];
  public:
    void Init(); // 4.07: 0x403400
  };

CHECK_OFFSET(C4GroupHeader, Ver1, 0x1c);
CHECK_OFFSET(C4GroupHeader, Ver2, 0x20);
CHECK_OFFSET(C4GroupHeader, Entries, 0x24);
CHECK_OFFSET(C4GroupHeader, Maker, 0x28);
CHECK_OFFSET(C4GroupHeader, Password, 0x47);
CHECK_OFFSET(C4GroupHeader, fbuf, 0x66);
CHECK_SIZE(C4GroupHeader, 0xcc);

// On disk
class C4GroupEntryCore
  {
  public:
    char FileName[_MAX_FNAME+1];
    BOOL Packed,ChildGroup;
    int32_t Size,EntrySize,Offset;
    time32_t Time;
    BYTE fbuf[32];
  };

CHECK_OFFSET(C4GroupEntryCore, Packed, 0x104);
CHECK_OFFSET(C4GroupEntryCore, ChildGroup, 0x108);
CHECK_OFFSET(C4GroupEntryCore, Size, 0x10c);
CHECK_OFFSET(C4GroupEntryCore, EntrySize, 0x110);
CHECK_OFFSET(C4GroupEntryCore, Offset, 0x114);
CHECK_OFFSET(C4GroupEntryCore, Time, 0x118);
CHECK_OFFSET(C4GroupEntryCore, fbuf, 0x11c);
CHECK_SIZE(C4GroupEntryCore, 0x13c);

const int C4GRES_InGroup  = 0,
					C4GRES_OnDisk		= 1,
					C4GRES_InMemory = 2,
					C4GRES_Deleted	= 3;

// In memory (0x350 bytes in 4.07)
class C4GroupEntry: public C4GroupEntryCore
  {
  public:
    C4GroupEntry(); // 4.07: 0x403440
  public:
    char DiskPath[StdMaxPath+1];
    int Status;
		BOOL DeleteOnDisk;
    BYTE *bpMemBuf;
    C4GroupEntry *Next;
  public:
    void Set(_finddata_t &Fdt, const char *szPath); // 4.07: 0x403460
  };

const int GRPF_Inactive=0,
          GRPF_File=1,
          GRPF_Folder=2;

// In memory (0x1d38 bytes in 4.07; offsets in docs/structs/00401000-structs.md)
class C4Group
  {
  public:
    C4Group(); // 4.07: 0x4034e0
    ~C4Group(); // 4.07: 0x4035c0

  protected:
    int Status;
    char FileName[StdMaxPath+1];
    // Parent status
    C4Group *Mother;
    BOOL ExclusiveChild;
    // File & Folder
    C4GroupEntry *SearchPtr;
    CStdFile StdFile;
    // File only
    int FilePtr;
    int EntryOffset;
    BOOL Modified;
    C4GroupHeader Head;
    C4GroupEntry *FirstEntry;
    // Folder only
    struct _finddata_t Fdt;
    intptr_t hFdt; // Port: long in 4.07
    C4GroupEntry FolderSearchEntry;
    C4GroupEntry LastFolderSearchEntry;

    BOOL StdOutput;
		BOOL (*fnProcessCallback)(const char *, int);
    char ErrorString[C4GroupMaxError+1];

  public:

    BOOL Open(const char *szGroupName, BOOL fCreate=FALSE); // 4.07: 0x403640
    BOOL Close(); // 4.07: 0x403df0
    BOOL OpenAsChild(C4Group *pMother, const char *szEntryName,
                     BOOL fExclusive=FALSE); // 4.07: 0x404f40
    BOOL Add(const char *szFiles); // 4.07: 0x404940
    BOOL Add(const char *szName, void *pBuffer, int iSize,
						 BOOL fChild=FALSE); // 4.07: 0x4054b0
    BOOL ExtractEntry(const char *szFiles, const char *szExtractTo=NULL); // 4.07: 0x404c20
    BOOL Delete(const char *szFiles); // 4.07: 0x404b00
    BOOL AccessEntry(const char *szWildCard,
                     int *iSize=NULL, char *sFileName=NULL); // 4.07: 0x405240
    BOOL AccessNextEntry(const char *szWildCard,
                     int *iSize=NULL, char *sFileName=NULL); // 4.07: 0x4052c0
    BOOL LoadEntry(const char *szEntryName, BYTE **lpbpBuf,
                   int *ipSize=NULL); // 4.07: 0x4058f0
    // 4.07 requires sFileName (Planet allows NULL).
    BOOL FindEntry(const char *szWildCard,
                   char *sFileName,
									 int *iSize=NULL,
									 BOOL *fChild=NULL); // 4.07: 0x405420
    BOOL FindNextEntry(const char *szWildCard,
                       char *sFileName,
											 int *iSize=NULL,
											 BOOL *fChild=NULL); // 4.07: 0x405450
    BOOL Read(void *pBuffer, int iSize); // 4.07: 0x4047a0
		BOOL Advance(int iOffset); // 4.07: 0x404760
		void SetMaker(const char *szMaker); // 4.07: 0x4059a0
		void SetPassword(const char *szPassword); // 4.07: 0x4059e0
    void SetStdOutput(BOOL fStatus); // 4.07: 0x403630
    void ResetSearch(); // 4.07: 0x4044f0
    const char *GetMaker(); // 4.07: 0x405a20
    const char *GetName(); // 4.07: 0x405850
    int EntryCount(const char *szWildCard=NULL); // 4.07: 0x405860
    int EntrySize(const char *szWildCard=NULL); // 4.07: 0x4058a0
    // 4.07: 0x4057d0 4.07 has no plain ReadDDB. GetDC(NULL) if hdc is NULL.
    BOOL ReadDDBSection(HBITMAP *lphBitmap, HDC hdc,
                        int iSecX, int iSecY, int iSecWdt, int iSecHgt,
                        int iImgWdt=-1, int iImgHgt=-1,
                        BOOL fTransCol = FALSE);

    // Port: Planet's accessors, not present in the 4.07 binary. The c4group
    // tool needs them.
    const char *GetError() { return ErrorString; }
    const char *GetPassword() { return Head.Password; }
    int GetVersion1() { return Head.Ver1; }
    int GetVersion2() { return Head.Ver2; }
    int GetStatus() { return Status; }

  protected:
    void Init(); // 4.07: 0x403560
    void Clear(); // 4.07: 0x404200
    BOOL Error(const char *szStatus); // 4.07: 0x403610
    BOOL OpenReal(const char *szGroupName); // 4.07: 0x403840
    BOOL OpenRealGrpFile(); // 4.07: 0x403900
    BOOL SetFilePtr(int iOffset); // 4.07: 0x404700
    BOOL RewindFilePtr(); // 4.07: 0x4048c0
    BOOL AdvanceFilePtr(int iOffset); // 4.07: 0x404860
    BOOL AddEntry(int status, BOOL childgroup,
                  const char *fname, int size, time32_t time,
                  const char *entryname=NULL,
                  BYTE *membuf=NULL, BOOL fDeleteOnDisk=FALSE); // 4.07: 0x403a90
    BOOL AddEntryOnDisk(const char *szFilename, const char *szAddAs=NULL, BOOL fMove=FALSE); // 4.07: 0x404aa0
    BOOL SetFilePtr2Entry(const char *szName); // 4.07: 0x405340
    BOOL AppendEntry2StdFile(C4GroupEntry *centry, CStdFile &stdfile); // 4.07: 0x404290
    C4GroupEntry *GetEntry(const char *szName); // 4.07: 0x403d90
    C4GroupEntry *SearchNextEntry(const char *szName); // 4.07: 0x4045f0
    C4GroupEntry *GetNextFolderEntry(); // 4.07: 0x4045a0
    // 4.07: 0x4054f0 transcol makes colour 0 (255,0,255); the section is scaled with BufferBlitAspect
    HBITMAP SubReadDDB(HDC hdc,
                       int sx=-1, int sy=-1, int swdt=-1, int shgt=-1,
                       int twdt=-1, int thgt=-1,
                       BOOL transcol=FALSE);

  };

// Planet's C4SurfaceFile.h. Reads an 8-bit BMP from the current entry of
// hGroup into a new surface; copies its palette (256 RGB triplets) to
// bpPalette if that is set.
// 4.07: 0x405a30
SURFACE GroupReadSurface(C4Group &hGroup, BYTE *bpPalette=NULL);
