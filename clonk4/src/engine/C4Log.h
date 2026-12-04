/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Log file handling */

/* 4.07: the log collects into a 0x1000 byte buffer ('|'-separated lines of
   at most 100 characters) and is written once, by CloseLog. */

#pragma once

#include <Platform.h>

const int C4LogSize   = 0x1000,
          C4LogMsgLen = 100;

extern char *C4LogBuf;          // 4.07: 0x44ad30
extern BOOL C4LogToStdOut;      // 4.07: 0x44ad34 printf each line when set; name invented
extern time_t C4LogStartTime;   // 4.07: 0x44ad38 (32 bit in 1998)

// 4.07: 0x402f70
void ClearC4Log();
// 4.07: 0x402f90
BOOL Log(const char *szMessage);
// 4.07: 0x403060
void SaveC4Log(const char *szFileName);
// 4.07: 0x4030f0 SaveC4Log, then ClearC4Log
void CloseLog(const char *szFileName);
