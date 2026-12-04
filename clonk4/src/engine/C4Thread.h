/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Script thread */

/* 4.07: the label-based interpreter. A script (C4Script.c of a definition,
   or the scenario's Script.c) is plain text with labels ("Hurt:"); a call
   searches "Name:" with SSearch and runs the statements after it. Each
   statement is a string, an integer, a C4ID or a function call
   Name(par,...) from C4ScriptFnMap with up to 10 parameters; statements end
   with ';'. There are no operators, no braces and no local variables;
   control flow is done by functions (if, goto, return).
   Planet's C4Script differs too much to serve as a template.

   A thread lives on the stack of C4Object::Call (0x42bae0) or
   C4Game::ScriptCall (0x42bc00). */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

// Port: script values are 32-bit ints in 4.07 that also carry string
// pointers (into the script text) and object pointers. intptr_t keeps them
// whole on 64-bit systems.
typedef intptr_t C4Value;

const int C4MaxVariable  = 10, // ten dwords at +0x08 (Var/AssignVar)
          C4MaxParameter =  5, // C4Object::Call passes five
          C4MaxFnPar     = 10; // parameters of a script function call

// Error types (C4Thread::ErrorType)
const int C4SCR_NoError     = 0,
          C4SCR_UndefinedFn = 1, // "Undefined Function '%s'"
          C4SCR_Syntax      = 2; // "Identifier exspected", "'(' exspected", "',' exspected", "';' exspected", "Too many parameters"

// 4.07: sizeof 0x58 (ZeroMem in the constructor)
class C4Thread
  {
  public:
    C4Thread(const char *szScript, C4Object *pObj); // 4.07: 0x4292c0
    ~C4Thread(); // 4.07: 0x4292f0
  public:
    const char *cPos;                 // +0x00 current position in the script text
    C4Object *cObj;                   // +0x04 calling object (NULL for the scenario script)
    C4Value Variable[C4MaxVariable];  // +0x08 Var/AssignVar (0..9)
    C4Value Parameter[C4MaxParameter];// +0x30 set by the caller (Par)
    BOOL SkipNextStatement;           // +0x44 (if)
    BOOL Return;                      // +0x48 stops Execute (return)
    BOOL NextStatementAdjacent;       // +0x4c no ';' after this statement (if)
    int32_t ErrorType;                // +0x50 C4SCR_*
    char *ErrorMessage;               // +0x54 heap copy
    const char *PortScriptStart;      // Port: where the thread started (bounds the error excerpt)
  public:
    C4Value Execute(); // 4.07: 0x42ba00 (runs statements until Return or an error; shows the error if Config.DebugMode)
    C4Value ExecuteStatement(); // 4.07: 0x42b7a0
    void SetError(int iType, const char *szMessage); // 4.07: 0x429310
  };

// 4.07: 0x42b760
BOOL LooksLikeInteger(const char *szText);
