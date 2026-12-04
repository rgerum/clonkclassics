/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A handy wrapper class to gzio files */

#include <Standard.h>
#include <StdFile.h>
#include <CStdFile.h>

#include <zlib.h>

// 4.07: 0x407130
// (Planet also clears Name.)
CStdFile::CStdFile()
  {
  Status=FALSE;
  hFile=NULL;
  hgzFile=NULL;
  ClearBuffer();
  ModeWrite=FALSE;
  Name[0]=0; // Port: 4.07 leaves Name uninitialized
  }

// (Inlined in 4.07: ~C4Group calls CStdFile::Close directly.)
CStdFile::~CStdFile()
  {
  Close();
  }

// 4.07: 0x407170
BOOL CStdFile::Create(const char *szFilename, BOOL fCompressed)
  {
	SCopyL(szFilename,Name,StdMaxPath);
	// Set modes
  ModeWrite=TRUE;
	// Open standard file
	char szOSPath[StdOSMaxPath]; StdOSPath(Name,szOSPath); // Port
	if (fCompressed)
		{	if (!(hgzFile=gzopen(szOSPath,"wb1"))) return FALSE; }
	else
		{	if (!(hFile=fopen(szOSPath,"wb"))) return FALSE; }
	// Reset buffer
  ClearBuffer();
	// Set status
  Status=TRUE;
  return TRUE;
  }

// 4.07: 0x4071f0
BOOL CStdFile::Open(const char *szFilename, BOOL fCompressed)
  {
	SCopyL(szFilename,Name,StdMaxPath);
	// Set modes
  ModeWrite=FALSE;
	// Open standard file
	char szOSPath[StdOSMaxPath]; StdOSPath(Name,szOSPath); // Port
	if (fCompressed)
		{ if (!(hgzFile=gzopen(szOSPath,"rb"))) return FALSE; }
	else
		{ if (!(hFile=fopen(szOSPath,"rb"))) return FALSE; }
	// Reset buffer
  ClearBuffer();
	// Set status
  Status=TRUE;
  return TRUE;
  }

// 4.07: 0x407270
// (Planet also clears Name.)
BOOL CStdFile::Close()
  {
  BOOL rval=TRUE;
  Status=FALSE;
  // Save buffer if in write mode
  if (ModeWrite && BufferLoad) if (!SaveBuffer()) rval=FALSE;
  // Close file(s)
  if (hgzFile) if (gzclose(hgzFile)!=Z_OK) rval=FALSE;
	if (hFile) if (fclose(hFile)!=0) rval=FALSE;
	hgzFile=NULL; hFile=NULL;
	return rval;
  }

// 4.07: 0x4072e0
BOOL CStdFile::Read(void *pBuffer, int iSize)
  {
  int transfer;
  if (!pBuffer) return FALSE;
  if (ModeWrite) return FALSE;
  BYTE *bypBuffer= (BYTE*) pBuffer;
  while (iSize>0)
    {
    // Valid data in the buffer: Transfer as much as possible
    if (BufferLoad>BufferPtr)
      {
      transfer=Min(BufferLoad-BufferPtr,iSize);
			memcpy( bypBuffer, Buffer+BufferPtr, transfer );
      BufferPtr+=transfer;
      bypBuffer+=transfer;
      iSize-=transfer;
      }

    // Buffer empty: Load
    else if (!LoadBuffer()) return FALSE;
    }
  return TRUE;
  }

// 4.07: 0x4073a0
int CStdFile::LoadBuffer()
  {
	if (hFile) BufferLoad = fread(Buffer,1,CStdFileBufSize,hFile);
  if (hgzFile) BufferLoad = gzread(hgzFile, Buffer,CStdFileBufSize);
  BufferPtr=0;
  // Port: gzread returns -1 on errors, which would make Read loop forever.
  // Report it as an empty buffer.
  if (BufferLoad<0) BufferLoad=0;
  return BufferLoad;
  }

// 4.07: 0x407400
BOOL CStdFile::SaveBuffer()
  {
  int saved=0; // Port: 4.07 compares an unset value without a file
	if (hFile) saved=fwrite(Buffer,1,BufferLoad,hFile);
	if (hgzFile) saved=gzwrite(hgzFile,Buffer,BufferLoad);
	if (saved!=BufferLoad) return FALSE;
	BufferLoad=0;
	return TRUE;
  }

// 4.07: 0x407470
void CStdFile::ClearBuffer()
  {
  BufferLoad=BufferPtr=0;
  }

// 4.07: 0x407480
BOOL CStdFile::Write(const void *pBuffer, int iSize)
  {
  int transfer;
  if (!pBuffer) return FALSE;
  if (!ModeWrite) return FALSE;
  const BYTE *bypBuffer= (const BYTE*) pBuffer;
  while (iSize>0)
    {
    // Space in buffer: Transfer as much as possible
    if (BufferLoad<CStdFileBufSize)
      {
      transfer=Min(CStdFileBufSize-BufferLoad,iSize);
      memcpy(Buffer+BufferLoad,bypBuffer,transfer);
      BufferLoad+=transfer;
      bypBuffer+=transfer;
      iSize-=transfer;
      }
    // Buffer full: Save
    else if (!SaveBuffer()) return FALSE;
    }
  return TRUE;
  }

// 4.07: 0x407540
BOOL CStdFile::Rewind()
  {
  if (ModeWrite) return FALSE;
  ClearBuffer();
	if (hFile) rewind(hFile);
	if (hgzFile)
		{
		if (gzclose(hgzFile)!=Z_OK) return FALSE;
		char szOSPath[StdOSMaxPath]; // Port
		if (!(hgzFile=gzopen(StdOSPath(Name,szOSPath),"rb"))) return FALSE;
		}
	return TRUE;
  }

// 4.07: 0x4075b0
BOOL CStdFile::Advance(int iOffset, BOOL fPacked)
  {
  BYTE buf;
  while (iOffset>0)
    {
    if (!Read(&buf,1)) return FALSE;
    iOffset--;
    }
  return TRUE;
  }

// 4.07: 0x407600
int UncompressedFileSize(const char *szFilename)
	{
	int rval=0;
	BYTE buf;
	gzFile hFile;
	char szOSPath[StdOSMaxPath]; // Port
	if (!(hFile = gzopen(StdOSPath(szFilename,szOSPath),"rb"))) return 0;
	while (gzread(hFile,&buf,1)>0) rval++;
	gzclose(hFile);
	return rval;
	}
