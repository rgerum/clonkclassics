/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Log file handling */

/* 4.07: the messages collect in a 0x1000 byte buffer ('|' separates them,
   each cut to 100 characters) that CloseLog writes to Clonk4.log when the
   engine shuts down. Log prints the message too when C4LogToStdOut is set;
   4.07 never sets it (Port: main sets it from CLONK4_LOG_STDOUT). The
   globals are defined in C4Globals.cpp. */

#include <C4Include.h>

// 4.07: 0x402f70
void ClearC4Log()
  {
  if (C4LogBuf) delete [] C4LogBuf;
  C4LogBuf=NULL;
  }

// 4.07: 0x402f90
BOOL Log(const char *szMessage)
  {
  char szMessageBuf[C4LogMsgLen+1+3]; // 4.07: 0x68 byte local
  // Set start time
  if (!C4LogStartTime) time(&C4LogStartTime);
  // Allocate buffer if necessary
  if (!C4LogBuf)
    {
    if (!(C4LogBuf=new char [C4LogSize])) return FALSE;
    C4LogBuf[0]=0;
    }
  // Add message
  SCopyL(szMessage,szMessageBuf,C4LogMsgLen);
  if (SLen(C4LogBuf)+2+SLen(szMessageBuf)<C4LogSize)
    { SAppend(szMessageBuf,C4LogBuf); SAppend("|",C4LogBuf); }
  // Print
  if (C4LogToStdOut)
    { printf("%s\n",szMessageBuf); fflush(stdout); } // Port: fflush
  return TRUE;
  }

// 4.07: 0x403060
void SaveC4Log(const char *szFileName)
  {
  char buf[C4LogMsgLen+1+3]; // 4.07: 0x68 byte local
  FILE *fhnd;
  const char *cpPos=C4LogBuf;
  char szOSPath[StdOSMaxPath]; // Port
  if (!(fhnd=fopen(StdOSPath(szFileName,szOSPath),"w"))) return;
  // 4.07: reads C4LogBuf without checking for NULL (nothing logged yet)
  if (cpPos) // Port: guarded
    while (*cpPos)
      {
      SCopyUntil(cpPos,buf,'|');
      cpPos+=SLen(buf);
      while (*cpPos=='|') cpPos++;
      if ((fputs(buf,fhnd)<0) || (fputs("\n",fhnd)<0)) break;
      }
  fclose(fhnd);
  }

// 4.07: 0x4030f0
void CloseLog(const char *szFileName)
  {
  SaveC4Log(szFileName);
  ClearC4Log();
  }
