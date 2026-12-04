/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Play midis using mci */

/* 4.07: no window parameter (the notify target is the application window,
   0x49d864) and no Pause/Resume/Replay. Port: implemented with SDL. */

#pragma once

#include <Platform.h>

// 4.07: 0x405bc0 "close all", then open as alias C4MUSIC and play with notify
BOOL PlayMidi(const char *sFileName);
// 4.07: 0x405c40
BOOL StopMidi();
