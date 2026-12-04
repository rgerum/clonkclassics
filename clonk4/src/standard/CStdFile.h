/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A handy wrapper class to gzio files */

/* 4.07 reconstruction. The original links zlib 1.0.4's gzio; the port
   uses the system zlib. Unlike Planet, 4.07 has no WriteString/Load/Save,
   and Name comes last and holds 0x200 characters. */

#pragma once

#include <Platform.h>
#include <StdFile.h>

const int CStdFileBufSize = 4096;

typedef struct gzFile_s *gzFile;

class CStdFile
  {
  public:
    CStdFile(); // 4.07: 0x407130
    ~CStdFile();
  public:
    BOOL Status;
  protected:
    FILE *hFile;
		gzFile hgzFile;
    BYTE Buffer[CStdFileBufSize];
    int BufferLoad,BufferPtr;
    BOOL ModeWrite;
  public:
		char Name[StdMaxPath+1];
  public:
    BOOL Create(const char *szFileName, BOOL fCompressed=FALSE); // 4.07: 0x407170
    BOOL Open(const char *szFileName, BOOL fCompressed=FALSE); // 4.07: 0x4071f0
    BOOL Close(); // 4.07: 0x407270
    BOOL Read(void *pBuffer, int iSize); // 4.07: 0x4072e0
    BOOL Write(const void *pBuffer, int iSize); // 4.07: 0x407480
    BOOL Rewind(); // 4.07: 0x407540
    BOOL Advance(int iOffset, BOOL fPacked=FALSE); // 4.07: 0x4075b0
  protected:
    void ClearBuffer(); // 4.07: 0x407470
    int LoadBuffer(); // 4.07: 0x4073a0
    BOOL SaveBuffer(); // 4.07: 0x407400
  };

int UncompressedFileSize(const char *szFileName); // 4.07: 0x407600
