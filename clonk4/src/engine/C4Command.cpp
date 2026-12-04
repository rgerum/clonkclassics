/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* The command stack controls an object's complex and independent behavior */

/* 4.07: eleven commands, numbered from 0. A command is a node of the
   object's list (C4Object::Command, head first); the handlers below work
   on the head command of cObj. A handler that cannot do its job right
   away pushes a helper command (MoveTo, Enter, Exit, Grab, UnGrab) in
   front of itself; most helpers get a timer of 50 frames. */

#include <C4Include.h>

// 4.07: 0x40a910
const char *CommandName(int iCommand)
  {
  switch (iCommand)
    {
    case C4CMD_Follow: return "Follow";
    case C4CMD_MoveTo: return "MoveTo";
    case C4CMD_Enter:  return "Enter";
    case C4CMD_Exit:   return "Exit";
    case C4CMD_Grab:   return "Grab";
    case C4CMD_Build:  return "Build";
    case C4CMD_Throw:  return "Throw";
    case C4CMD_Chop:   return "Chop";
    case C4CMD_UnGrab: return "UnGrab";
    case C4CMD_Jump:   return "Jump";
    case C4CMD_Wait:   return "Wait";
    }
  return "Undefined";
  }

// 4.07: 0x40a9a0
C4Command::C4Command()
  {
  Command=0;
  Evaluated=0;
  Ty=Tx=0;
  Target=NULL;
  Timer=0;
  Next=NULL;
  }

//------------------------------ C4Object command list ---------------------------------

// 4.07: 0x40a9c0
void C4Object::ClearCommands(C4Object *cObj)
  {
  C4Command *pNext;
  while (cObj->Command)
    {
    pNext=cObj->Command->Next;
    delete cObj->Command;
    cObj->Command=pNext;
    }
  }

// 4.07: 0x40aa00
void C4Object::ClearCommand(C4Object *cObj, C4Command *pUntil)
  {
  C4Command *pCom,*pNext;
  pCom=cObj->Command;
  while (pCom)
    {
    if (pCom==pUntil) pNext=NULL; else pNext=pCom->Next;
    cObj->Command=pCom->Next;
    delete pCom;
    pCom=pNext;
    }
  }

// 4.07: 0x40aa40
BOOL C4Object::AddCommand(C4Object *cObj, int iCommand, C4Object *pTarget, int iTx, int iTy, int iTimer)
  {
  C4Command *pCom = new C4Command;
  if (!pCom) return FALSE;
  pCom->Command=iCommand;
  pCom->Ty=iTy;
  pCom->Tx=iTx;
  pCom->Timer=iTimer;
  pCom->Target=pTarget;
  pCom->Next=cObj->Command;
  cObj->Command=pCom;
  return TRUE;
  }

// 4.07: 0x40aae0
void C4Object::SetCommand(C4Object *cObj, int iCommand, C4Object *pTarget, int iTx, int iTy)
  {
  ClearCommands(cObj);
  AddCommand(cObj,iCommand,pTarget,iTx,iTy,0);
  cObj->Call("Command");
  if (cObj->NoCollectDelay>0)
    {
    cObj->StatusRedraw=1;
    cObj->NoCollectDelay--;
    }
  }

//------------------------------ Command handlers --------------------------------------

// 4.07: 0x40ab40
void C4Command::MoveTo(C4Object *cObj)
  {
  int cx=cObj->x, cy=cObj->y;
  int Tx=cObj->Command->Tx, Ty=cObj->Command->Ty;
  // Pushing: the pushed object is moved to the target
  if (cObj->GetProcedure()==DFA_PUSH) if (cObj->Action.Target)
    { cx=cObj->Action.Target->x; cy=cObj->Action.Target->y; }
  // Contained: exit first
  if (cObj->Contained)
    { C4Object::AddCommand(cObj,C4CMD_Exit,NULL,0,0,50); return; }
  // Stop chopping or building
  if ((cObj->GetProcedure()==DFA_CHOP) || (cObj->GetProcedure()==DFA_BUILD))
    ObjectComStop(cObj);
  // Target reached
  if (Inside(cx-Tx,-5,+5) && Inside(cy-Ty,-5,+5))
    {
    cObj->Action.ComDir=COMD_Stop;
    C4Object::ClearCommand(cObj,cObj->Command);
    return;
    }
  // No action
  if (cObj->Action.Act<0)
    { C4Object::ClearCommand(cObj,cObj->Command); return; }
  // Steer by procedure
  switch (cObj->Def->ActMap[cObj->Action.Act].Procedure)
    {
    case DFA_WALK: case DFA_PUSH:
      if (cx<Tx-5) cObj->Action.ComDir=COMD_Right;
      if (cx>Tx+5) cObj->Action.ComDir=COMD_Left;
      break;
    case DFA_SCALE:
      if (cy>Ty+5) cObj->Action.ComDir=COMD_Up;
      if (cy<Ty-5) cObj->Action.ComDir=COMD_Down;
      if (cObj->Action.Dir==DIR_Left) if (Tx>cx+10) if (Inside(cy-Ty,-30,+30))
        ObjectComLetGo(cObj,+1);
      if (cObj->Action.Dir==DIR_Right) if (Tx<cx-10) if (Inside(cy-Ty,-30,+30))
        { ObjectComLetGo(cObj,-1); return; }
      break;
    case DFA_HANGLE:
      if (cx<Tx-5) cObj->Action.ComDir=COMD_Right;
      if (cx>Tx+5) cObj->Action.ComDir=COMD_Left;
      if (Ty>cy+10) if (Inside(cx-Tx,-30,+30))
        { ObjectComLetGo(cObj,0); return; }
      break;
    case DFA_SWIM:
      // Vertical every other frame, horizontal in between
      if (!iTick2)
        {
        if (cy<Ty-5) cObj->Action.ComDir=COMD_Down;
        if (cy>Ty+5) cObj->Action.ComDir=COMD_Up;
        return;
        }
      if (cx<Tx-5) cObj->Action.ComDir=COMD_Right;
      if (cx>Tx+5) cObj->Action.ComDir=COMD_Left;
      break;
    case DFA_FLOAT:
      if (cx<Tx-5) cObj->Action.ComDir=COMD_Right;
      if (cx>Tx+5) cObj->Action.ComDir=COMD_Left;
      if (cy<Ty-5) cObj->Action.ComDir=COMD_Down;
      if (cy>Ty+5) cObj->Action.ComDir=COMD_Up;
      if ((cx<Tx-5) && (cy<Ty-5)) cObj->Action.ComDir=COMD_DownRight;
      if ((cx>Tx-5) && (cy<Ty-5)) cObj->Action.ComDir=COMD_DownLeft; // 4.07 bug: Tx-5, not Tx+5
      if ((cx<Tx-5) && (cy>Ty+5)) cObj->Action.ComDir=COMD_UpRight;
      if ((cx>Tx+5) && (cy>Ty+5)) cObj->Action.ComDir=COMD_UpLeft;
      break;
    }
  }

// 4.07: 0x40ae50
void C4Command::Follow(C4Object *cObj)
  {
  C4Object *pTarget=cObj->Command->Target;
  // Unselected crew members stop following
  if (cObj->Def->CrewMember && !cObj->Select)
    { C4Object::ClearCommand(cObj,cObj->Command); return; }
  // No target
  if (!pTarget)
    { C4Object::ClearCommand(cObj,cObj->Command); return; }
  // Different container: enter or exit
  if (cObj->Contained!=pTarget->Contained)
    {
    if (!cObj->Contained)
      C4Object::AddCommand(cObj,C4CMD_Enter,pTarget->Contained,0,0,50);
    else
      C4Object::AddCommand(cObj,C4CMD_Exit,NULL,0,0,50);
    return;
    }
  // Target is pushing: push the same object
  if (pTarget->GetProcedure()==DFA_PUSH)
    {
    if (cObj->GetProcedure()==DFA_PUSH) if (cObj->Action.Target==pTarget->Action.Target)
      { cObj->Action.ComDir=pTarget->Action.ComDir; return; }
    C4Object::AddCommand(cObj,C4CMD_Grab,pTarget->Action.Target,0,0,0);
    return;
    }
  // Too far: move to target
  if (!Inside(cObj->x-pTarget->x,-6,+6) || !Inside(cObj->y-pTarget->y,-6,+6))
    { C4Object::AddCommand(cObj,C4CMD_MoveTo,NULL,pTarget->x,pTarget->y,10); return; }
  // Close: copy the target's movement
  cObj->Action.ComDir=pTarget->Action.ComDir;
  }

// 4.07: 0x40af60
void C4Command::Enter(C4Object *cObj)
  {
  C4Object *pTarget=cObj->Command->Target;
  int cx,cy;
  DWORD ocf;
  int ex,ey,ewdt,ehgt;
  // No target
  if (!pTarget)
    { C4Object::ClearCommand(cObj,cObj->Command); return; }
  // Already in target
  if (cObj->Contained==pTarget)
    { C4Object::ClearCommand(cObj,cObj->Command); return; }
  // Stop chopping or building
  if ((cObj->GetProcedure()==DFA_CHOP) || (cObj->GetProcedure()==DFA_BUILD))
    ObjectComStop(cObj);
  // Pushing: the pushed object enters
  cx=cObj->x; cy=cObj->y;
  if (cObj->GetProcedure()==DFA_PUSH) if (cObj->Action.Target)
    { cx=cObj->Action.Target->x; cy=cObj->Action.Target->y; }
  // At entrance
  ocf=OCF_Entrance;
  if (!cObj->Contained)
    if (pTarget->At(cx,cy,ocf)) if (ocf & OCF_Entrance)
      {
      cObj->Action.ComDir=COMD_Stop;
      // Pushing: pushed object gets the enter command
      if ((cObj->GetProcedure()==DFA_PUSH) && cObj->Action.Target)
        {
        C4Object::SetCommand(cObj->Action.Target,C4CMD_Enter,pTarget);
        C4Object::ClearCommand(cObj,cObj->Command);
        return;
        }
      // Entrance closed: open it
      if (!pTarget->EntranceStatus)
        { pTarget->ActivateEntrance(cObj->Controller); return; }
      // Entrance open: enter
      C4Object::ClearCommand(cObj,cObj->Command);
      cObj->Enter(pTarget);
      return;
      }
  // Move to entrance
  if (pTarget->GetEntranceArea(ex,ey,ewdt,ehgt))
    C4Object::AddCommand(cObj,C4CMD_MoveTo,NULL,ex+ewdt/2,ey+ehgt/2,50);
  }

// 4.07: 0x40b0f0
void C4Command::Exit(C4Object *cObj)
  {
  C4Object *pContainer;
  int ex,ey,ewdt,ehgt;
  // Only every fifth frame
  if (iTick5) return;
  // Not contained
  if (!(pContainer=cObj->Contained))
    { C4Object::ClearCommand(cObj,cObj->Command); return; }
  // Entrance open: exit
  if (pContainer->EntranceStatus)
    {
    C4Object::ClearCommand(cObj,cObj->Command);
    pContainer=cObj->Contained;
    // Container is contained itself: move to the outer container
    if (pContainer->Contained)
      { cObj->Enter(pContainer->Contained); return; }
    // Exit at the bottom of the entrance
    if (pContainer->OCF & OCF_Entrance)
      if (pContainer->GetEntranceArea(ex,ey,ewdt,ehgt))
        { cObj->Exit(ex+ewdt/2,ey+ehgt+cObj->Shape.y-1); return; }
    // Carryable objects: exit at the collection area and jump
    if (cObj->Def->Carryable)
      if (cObj->Contained->Def->Collection.Wdt)
        {
        cObj->Exit(cObj->Contained->x,cObj->Contained->y+cObj->Contained->Def->Collection.y-1);
        ObjectComJump(cObj);
        return;
        }
    // Exit at own position
    cObj->Exit(cObj->x,cObj->y);
    return;
    }
  // Entrance closed: open it
  if (!pContainer->ActivateEntrance(cObj->Controller))
    C4Object::ClearCommand(cObj,cObj->Command);
  }

// 4.07: 0x40b250
void C4Command::Grab(C4Object *cObj)
  {
  C4Object *pTarget=cObj->Command->Target;
  DWORD ocf;
  // Grabbing the target
  if (cObj->GetProcedure()==DFA_PUSH) if (cObj->Action.Target==pTarget)
    { C4Object::ClearCommand(cObj,cObj->Command); return; }
  // Stop chopping or building
  if ((cObj->GetProcedure()==DFA_CHOP) || (cObj->GetProcedure()==DFA_BUILD))
    ObjectComStop(cObj);
  // Grabbing something else: ungrab first
  if (cObj->GetProcedure()==DFA_PUSH)
    { C4Object::AddCommand(cObj,C4CMD_UnGrab,NULL,0,0,50); return; }
  // No target
  if (!pTarget)
    { C4Object::ClearCommand(cObj,cObj->Command); return; }
  // At target: grab
  ocf=OCF_All;
  if (!cObj->Contained)
    if (pTarget->At(cObj->x,cObj->y,ocf))
      {
      cObj->Action.ComDir=COMD_Stop;
      ObjectComGrab(cObj,pTarget);
      return;
      }
  // Move to target
  C4Object::AddCommand(cObj,C4CMD_MoveTo,NULL,pTarget->x,pTarget->y,50);
  }

// 4.07: 0x40b340
void C4Command::Chop(C4Object *cObj)
  {
  C4Object *pTarget=cObj->Command->Target;
  DWORD ocf;
  // Can't chop
  if (!cObj->GetPhysical()->CanChop)
    { C4Object::ClearCommand(cObj,cObj->Command); return; }
  // Already chopping the target
  if (cObj->GetProcedure()==DFA_CHOP) if (cObj->Action.Target==pTarget)
    { C4Object::ClearCommand(cObj,cObj->Command); return; }
  // Pushing: ungrab first
  if (cObj->GetProcedure()==DFA_PUSH)
    { C4Object::AddCommand(cObj,C4CMD_UnGrab,NULL,0,0,50); return; }
  // No target
  if (!pTarget)
    { C4Object::ClearCommand(cObj,cObj->Command); return; }
  // At target: chop
  ocf=OCF_All;
  if (!cObj->Contained)
    if (pTarget->At(cObj->x,cObj->y,ocf))
      {
      cObj->Action.ComDir=COMD_Stop;
      ObjectComChop(cObj,pTarget);
      return;
      }
  // Move to target
  C4Object::AddCommand(cObj,C4CMD_MoveTo,NULL,pTarget->x,pTarget->y,50);
  }

// 4.07: 0x40b430
void C4Command::Build(C4Object *cObj)
  {
  C4Object *pTarget=cObj->Command->Target;
  DWORD ocf;
  // No target
  if (!pTarget)
    { C4Object::ClearCommand(cObj,cObj->Command); return; }
  // Target complete
  if (pTarget->Con>=FullCon)
    { C4Object::ClearCommand(cObj,cObj->Command); return; }
  // Already building the target
  if (cObj->GetProcedure()==DFA_BUILD) if (cObj->Action.Target==pTarget)
    return;
  // Pushing: ungrab first
  if (cObj->GetProcedure()==DFA_PUSH)
    { C4Object::AddCommand(cObj,C4CMD_UnGrab,NULL,0,0,50); return; }
  // Structures build their contents
  if (cObj->Category & C4D_Structure)
    {
    if (pTarget->Contained==cObj)
      { ObjectComBuild(cObj,pTarget); return; }
    C4Object::ClearCommand(cObj,cObj->Command);
    return;
    }
  // At target: build
  ocf=OCF_All;
  if (!cObj->Contained)
    if (pTarget->At(cObj->x,cObj->y,ocf))
      {
      ObjectComStop(cObj);
      ObjectComBuild(cObj,pTarget);
      return;
      }
  // Move to target
  C4Object::AddCommand(cObj,C4CMD_MoveTo,NULL,pTarget->x,pTarget->y,50);
  }

// 4.07: 0x40b530
void C4Command::UnGrab(C4Object *cObj)
  {
  ObjectComUnGrab(cObj);
  C4Object::ClearCommand(cObj,cObj->Command);
  cObj->Action.ComDir=COMD_Stop;
  }

// 4.07: 0x40b560
void C4Command::Throw(C4Object *cObj)
  {
  // Contained: put into the container
  if (cObj->Contained)
    {
    ObjectComPutTake(cObj,cObj->Contained);
    C4Object::ClearCommand(cObj,cObj->Command);
    return;
    }
  // Not pushing: throw
  if (cObj->GetProcedure()!=DFA_PUSH)
    {
    ObjectComThrow(cObj);
    C4Object::ClearCommand(cObj,cObj->Command);
    return;
    }
  // Pushing: put into the pushed object
  if (cObj->Action.Target)
    ObjectComPutTake(cObj,cObj->Action.Target);
  C4Object::ClearCommand(cObj,cObj->Command);
  }

// 4.07: 0x40b5e0
void C4Command::Jump(C4Object *cObj)
  {
  ObjectComJump(cObj);
  C4Object::ClearCommand(cObj,cObj->Command);
  }

// 4.07: 0x40b600
void AdjustMoveToTarget(C4Object *cObj)
  {
  // Material at target (PixCol2Mat and MatDensity inlined)
  BYTE byPix=C4Landscape::GetPix(cObj->Command->Tx,cObj->Command->Ty);
  int iMat;
  if (byPix<GBM) iMat=MNone;
  else if ((int)(byPix & (GBM_ColNum-1)) > Game.Material.Num*C4M_ColsPerMat-1) iMat=MNone;
  else iMat=(byPix & (GBM_ColNum-1))/C4M_ColsPerMat;
  int iDensity;
  if ((iMat<0) || (iMat>Game.Material.Num-1)) iDensity=0;
  else iDensity=Game.Material.Map[iMat].Density;
  // Not in liquid and not floating: onto the surface below
  if ((iDensity<C4M_Liquid) || (iDensity>=C4M_Solid))
    if (cObj->GetProcedure()!=DFA_FLOAT)
      if (AboveSemiSolid(cObj->Command->Tx,cObj->Command->Ty))
        cObj->Command->Ty+=cObj->Shape.y;
  }

// 4.07: 0x40b6c0
BOOL C4Command::InitEvaluation(C4Object *cObj)
  {
  cObj->Command->Evaluated=1;
  if (cObj->Command->Command==C4CMD_MoveTo)
    { AdjustMoveToTarget(cObj); return TRUE; }
  if (cObj->Command->Command==C4CMD_Exit)
    { ObjectComCancelAttach(cObj); return TRUE; }
  return FALSE;
  }

// 4.07: 0x40b700
BOOL C4Command::Execute(C4Object *cObj)
  {
  // No command
  if (!cObj->Command) return FALSE;
  // Command timer
  if (cObj->Command->Timer>0)
    {
    cObj->Command->Timer--;
    if (cObj->Command->Timer==0)
      { C4Object::ClearCommand(cObj,cObj->Command); return TRUE; }
    }
  // First execution
  if (!cObj->Command->Evaluated)
    if (InitEvaluation(cObj)) return TRUE;
  // Execute
  switch (cObj->Command->Command)
    {
    case C4CMD_Follow: Follow(cObj); return TRUE;
    case C4CMD_MoveTo: MoveTo(cObj); return TRUE;
    case C4CMD_Enter: Enter(cObj); return TRUE;
    case C4CMD_Exit: Exit(cObj); return TRUE;
    case C4CMD_Grab: Grab(cObj); return TRUE;
    case C4CMD_Build: Build(cObj); return TRUE;
    case C4CMD_Throw: Throw(cObj); return TRUE;
    case C4CMD_Chop: Chop(cObj); return TRUE;
    case C4CMD_UnGrab: UnGrab(cObj); return TRUE;
    case C4CMD_Jump: Jump(cObj); return TRUE;
    case C4CMD_Wait: return TRUE; // 4.07: an empty handler
    }
  // Undefined command
  C4Object::ClearCommand(cObj,cObj->Command);
  return TRUE;
  }
