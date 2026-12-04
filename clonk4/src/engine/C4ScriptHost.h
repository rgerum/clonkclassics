/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Scenario script (Planet: Game.Script, a C4ScriptHost) */

/* 4.07 has no C4ScriptHost object. The scenario script text is a plain
   buffer in C4Game (char *Script at Game+0x2d28c), and calling one of its
   labels is C4Game::ScriptCall (0x42bc00, __thiscall with this=&Game; the
   TSV calls it C4ScriptHost::Call), declared in C4Game.h. This header only
   keeps Planet's file name. */

#pragma once

#include <C4Thread.h>
