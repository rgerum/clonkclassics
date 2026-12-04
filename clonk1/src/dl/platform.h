/* Internal interface between the modules of the DL compatibility layer. */

#pragma once

#include <string>

#include "dl.h"

const std::string &DLPrefDir(void);

void DLPump(void);          // process pending window, keyboard and mouse events
void DLPresentIfDue(void);  // show the visible page if a frame is due
void DLIdle(void);          // pump, present and sleep briefly (for wait loops)
