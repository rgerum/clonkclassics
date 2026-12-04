/* Internal interface between the modules of the DL compatibility layer. */

#pragma once

#include <string>
#include <vector>

#include "dl.h"

const std::string &DLPrefDir(void);
std::string DLBaseName(const char *path);              // file name part of a DOS path
std::vector<std::string> DLListFiles(const char *pattern); // files of the virtual game directory

void DLPump(void);          // process pending window, keyboard and mouse events
void DLPresentIfDue(void);  // show the visible page if a frame is due
void DLIdle(void);          // pump, present and sleep briefly (for wait loops)
FILE *DLFileOf(int fhnd);   // the stdio file behind a DOSOpen handle
