/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* The command stack controls an object's complex and independent behavior */

/* 4.07: a much smaller command system than Planet's. A command is a plain
   linked list node (C4Object::Command at +0x98, head first); it has no
   cObj, Target2, Data, Retries or Text. The handlers are not members of
   C4Command: they are cdecl functions on the object whose first command
   they run (C4Command::Execute dispatches on Command->Command).
   C4Object::AddCommand, SetCommand, ClearCommand and ClearCommands are
   declared in C4Object.h. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>

// 4.07: the ids are 0-based (CommandName 0x40a910, C4Command::Execute
// 0x40b700); Planet's start at C4CMD_Follow=1 after C4CMD_None=0.
const int C4CMD_Follow = 0,
          C4CMD_MoveTo = 1,
          C4CMD_Enter  = 2,
          C4CMD_Exit   = 3,
          C4CMD_Grab   = 4,
          C4CMD_Build  = 5,
          C4CMD_Throw  = 6,
          C4CMD_Chop   = 7,
          C4CMD_UnGrab = 8,
          C4CMD_Jump   = 9,
          C4CMD_Wait   = 10; // handler is an empty stub

const int C4CMD_First = C4CMD_Follow,
          C4CMD_Last  = C4CMD_Wait;

// 4.07: 0x40a910
const char *CommandName(int iCommand);

// Moves a MoveTo target out of solid material onto the surface below it
// (not in liquid or for FLOAT objects).
// 4.07: 0x40b600
void AdjustMoveToTarget(C4Object *cObj);

// 4.07: sizeof 0x1c (operator new(0x1c) in C4Object::AddCommand 0x40aa40)
class C4Command
  {
  public:
    // 4.07: 0x40a9a0 (Default inlined)
    C4Command();
  public:
    int Command;       // +0x00 C4CMD_*
    BYTE Evaluated;    // +0x04 set by InitEvaluation
    int Tx,Ty;         // +0x08, +0x0c
    C4Object *Target;  // +0x10
    int Timer;         // +0x14 4.07?: counted down each frame; the command is cleared when it reaches 0 (0 = no limit)
    C4Command *Next;   // +0x18
  public:
    // Runs the first command of cObj (ECX = cObj; called from C4Object::Execute).
    // 4.07?: register-passed object, so in the original most likely the member
    // C4Object::ExecuteCommand() (Planet's name), filed under C4Command in the TSV.
    // 4.07: 0x40b700
    static BOOL Execute(C4Object *cObj);
    // The handlers (cdecl, on cObj->Command)
    // 4.07: 0x40ab40
    static void MoveTo(C4Object *cObj);
    // 4.07: 0x40ae50
    static void Follow(C4Object *cObj);
    // 4.07: 0x40af60
    static void Enter(C4Object *cObj);
    // 4.07: 0x40b0f0
    static void Exit(C4Object *cObj);
    // 4.07: 0x40b250
    static void Grab(C4Object *cObj);
    // 4.07: 0x40b340
    static void Chop(C4Object *cObj);
    // 4.07: 0x40b430
    static void Build(C4Object *cObj);
    // 4.07: 0x40b530
    static void UnGrab(C4Object *cObj);
    // 4.07: 0x40b560
    static void Throw(C4Object *cObj);
    // 4.07: 0x40b5e0
    static void Jump(C4Object *cObj);
    // Sets Evaluated; MoveTo adjusts its target, Exit cancels an attachment.
    // Returns TRUE if the command used up this frame.
    // 4.07: 0x40b6c0
    static BOOL InitEvaluation(C4Object *cObj);
  };
