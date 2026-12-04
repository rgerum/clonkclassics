/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* That which fills the world with life */

/* 4.07: the object core. The command members (ClearCommands .. SetCommand)
   are in C4Command.cpp, the control members (CallControl,
   ContainedControl, DirectCom) in C4ObjectCom.cpp, the movement members
   (Contact .. ExecMovement) in C4Movement.cpp and Call in C4Script.cpp.

   Planet's C4Object.cpp is the template, but most functions were rewritten
   from the decompile: the 4.07 action system is simpler (no Target2 in
   SetAction, no EndCall/PhaseCall, no GrabLost), the drawing is
   incremental (C4Viewport update lists and the Redraw flags) and the menus
   are integers (C4Menu.h). */

#include <C4Include.h>

//------------------------------- Inlined landscape helpers -------------------------------

// The decompile inlines Planet's GBackMat, MatValid and MatDensity at every
// use, with the material count check of the inlined PixCol2Mat (see
// C4Material.h). These local versions keep the original arithmetic.

static inline BOOL ObjMatValid(int mat)
  {
  return (mat>=0) && (mat<=Game.Material.Num-1);
  }

static inline int ObjGBackMat(int x, int y)
  {
  BYTE pix=C4Landscape::GetPix(x,y);
  if (pix<GBM) return MNone;
  if ((int)(pix & 0x3f) > Game.Material.Num*3-1) return MNone;
  return (pix & 0x3f)/3;
  }

static inline int ObjMatDensity(int mat)
  {
  if (!ObjMatValid(mat)) return 0;
  return Game.Material.Map[mat].Density;
  }

static inline int ObjGBackDensity(int x, int y)
  {
  return ObjMatDensity(ObjGBackMat(x,y));
  }

static inline BOOL ObjGBackLiquid(int x, int y)
  {
  int dens=ObjGBackDensity(x,y);
  return (dens>=C4M_Liquid) && (dens<C4M_Solid);
  }

// Port: ObjectActionJump (C4ObjectCom.h, package 6) is declared void, but
// 4.07 returns SetActionByName's result in eax and NoAttachAction tests it.
// Until that header returns BOOL, this is the same code with the result.
static BOOL ObjectActionJumpResult(C4Object *cObj, FIXED xdir, FIXED ydir)
  {
  if (!cObj->SetActionByName("Jump")) return FALSE;
  cObj->xdir=xdir; cObj->ydir=ydir;
  cObj->Mobile=1;
  return TRUE;
  }

// 4.07: file-static globals at 0x44b5a4 (iPushDistance) and 0x44b5a0
// (iPushRange), set by the PUSH procedure. Planet has them as locals of
// ExecAction.
// 4.07 bug: the FIGHT procedure reads iPushRange, which still holds the
// value of the last pushing object (0 until anything has pushed).
static int iPushDistance=0; // 4.07: 0x44b5a4
static int iPushRange=0;    // 4.07: 0x44b5a0

//------------------------------- Actions --------------------------------------------------

// 4.07: 0x408810 (Default inlined)
C4Action::C4Action()
  {
  Act=ActIdle;
  Dir=DIR_None;
  ComDir=COMD_None;
  Time=0;
  Data=0;
  Target2=NULL;
  Target=NULL;
  PhaseDelay=0;
  Phase=0;
  C4Facet::Set(Facet,NULL,0,0,0,0);
  FacetY=0;
  FacetX=0;
  t_attach=CNAT_None;
  }

// 4.07: 0x408860
BOOL C4Object::SetAction(int iAct, C4Object *pTarget)
  {
  int iLastAction=Action.Act;
  C4ActionDef *pAction;

  // No other action
  if (iLastAction>ActIdle)
    if (Def->ActMap[iLastAction].NoOtherAction)
      if (iAct!=iLastAction)
        return FALSE;

  // Invalid action
  if (iAct<ActIdle) return FALSE;
  if (iAct>Def->ActNum-1) return FALSE;

  // Stop previous act sound
  if (iLastAction>ActIdle)
    if (iAct!=iLastAction)
      if (Def->ActMap[iLastAction].Sound[0])
        SoundEffect(Def->ActMap[iLastAction].Sound,-1,100);

  // Unfullcon objects no action
  if (Con<FullCon)
    if (!Def->IncompleteActivity) return FALSE;

  // Reset action time on change
  if (iAct!=iLastAction) Action.Time=0;

  // Set new action
  Action.Act=iAct;
  Action.PhaseDelay=0;
  Action.Phase=0;

  // Set target if specified
  if (pTarget) Action.Target=pTarget;

  // Set action facet (Planet's UpdateActionFace, inlined)
  C4Facet::Set(Action.Facet,NULL,0,0,0,0);
  if (Action.Act>ActIdle)
    {
    pAction=&(Def->ActMap[Action.Act]);
    if (pAction->Facet.Wdt>0)
      {
      C4Facet::Set(Action.Facet,Def->Bitmap[Color],pAction->Facet.x,pAction->Facet.y,pAction->Facet.Wdt,pAction->Facet.Hgt);
      Action.FacetX=pAction->Facet.tx;
      Action.FacetY=pAction->Facet.ty;
      }
    }

  // Start act sound
  if (Action.Act>ActIdle)
    if (Action.Act!=iLastAction)
      if (Def->ActMap[Action.Act].Sound[0])
        SoundEffect(Def->ActMap[Action.Act].Sound,+1,100);

  // Reset OCF
  SetOCF();

  // Reset fixed position...
  fix_x=itofix(x); fix_y=itofix(y);

  SetRedraw();

  // Execute StartCall (4.07: always)
  if (Action.Act>ActIdle)
    {
    pAction=&(Def->ActMap[Action.Act]);
    if (pAction->StartCall[0])
      Call(pAction->StartCall);
    }

  return TRUE;
  }

// 4.07: 0x408a60
BOOL C4Object::SetActionByName(const char *szActName, C4Object *pTarget)
  {
  int cnt;
  // Check for ActIdle passed by name
  if (SEqual(szActName,"ActIdle") || SEqual(szActName,"Idle"))
    return SetAction(ActIdle);
  // Find act in ActMap of object
  for (cnt=0; cnt<Def->ActNum; cnt++)
    if (SEqual(szActName,Def->ActMap[cnt].Name))
      return SetAction(cnt,pTarget);
  return FALSE;
  }

// 4.07: 0x408b00
void C4Object::SetDir(int iDir)
  {
  // Not active
  if (Action.Act<=ActIdle) return;
  // Invalid direction
  if (!Inside(iDir,0,Def->ActMap[Action.Act].Directions-1)) return;
  // 4.07: redraw on change
  if (Action.Dir!=iDir) SetRedraw();
  // Set dir
  Action.Dir=iDir;
  }

// 4.07: 0x408b50
int C4Object::GetProcedure()
  {
  if (Action.Act<=ActIdle) return DFA_NONE;
  return Def->ActMap[Action.Act].Procedure;
  }

// 4.07: 0x408b80
void NoAttachAction(C4Object *cObj)
  {
  // Active objects
  if (cObj->Action.Act>ActIdle)
    {
    int iProcedure=cObj->Def->ActMap[cObj->Action.Act].Procedure;
    if (iProcedure==DFA_SCALE)
      {
      // Scaling upwards: corner scale
      if (cObj->Action.ComDir==COMD_Up)
        if (ObjectActionCornerScale(cObj)) return;
      // Scaling and stopped: fall off to side (avoid zuppel)
      if (cObj->Action.ComDir==COMD_Stop)
        {
        if (cObj->Action.Dir==DIR_Left)
          { if (ObjectActionJumpResult(cObj,itofix(1),0)) return; }
        else
          { if (ObjectActionJumpResult(cObj,itofix(-1),0)) return; }
        }
      }
    // Else jump (4.07: no GrabLost for DFA_PUSH)
    ObjectActionJump(cObj,cObj->xdir,0);
    }
  // Inactive objects, simple mobile natural gravity
  else
    {
    DoGravity(cObj,TRUE);
    cObj->Mobile=1;
    }
  }

// 4.07: 0x408c30
void C4Object::ContactAction()
  {
  // Take certain action on contact. Evaluate t_contact-CNAT and Procedure.

  C4PhysicalInfo *pPhysical=GetPhysical();

  // Determine Procedure
  if (Action.Act<=ActIdle) return;
  int iProcedure=Def->ActMap[Action.Act].Procedure;
  int fDisabled=Def->ActMap[Action.Act].Disabled;

  //------------------------------- Hit Bottom ---------------------------------------------
  if (t_contact & CNAT_Bottom)
    switch (iProcedure)
      {

      case DFA_FLIGHT:
        // Jump: FlatHit / HardHit / Walk
        if ((OCF & OCF_HitSpeed4) || fDisabled)
          if (ObjectActionFlat(this,Action.Dir)) return;
        if (OCF & OCF_HitSpeed3)
          if (ObjectActionKneel(this)) return;
        // 4.07: the horizontal momentum is not kept
        ObjectActionWalk(this);
        return;

      case DFA_SCALE:
        // Scale up: try corner scale
        if (Action.ComDir==COMD_Up)
          {
          ObjectActionCornerScale(this);
          return;
          }
        // Any other: Stand
        ObjectActionStand(this);
        return;

      case DFA_DIG:
        // Redirect downleft/downright
        if (Action.ComDir==COMD_DownLeft)
          { Action.ComDir=COMD_Left; break; }
        if (Action.ComDir==COMD_DownRight)
          { Action.ComDir=COMD_Right; break; }
        // Else stop (4.07: ObjectActionStand; Planet's ObjectComStopDig came later)
        ObjectActionStand(this);
        return;

      case DFA_SWIM:
        // Try corner scale out
        if (ObjGBackLiquid(x,y-1)) return;
        ObjectActionCornerScale(this);
        return;
      }

  //------------------------------- Hit Ceiling -----------------------------------------
  if (t_contact & CNAT_Top)
    switch (iProcedure)
      {

      case DFA_WALK:
        // Walk: Stop
        ObjectActionStand(this); return;

      case DFA_SCALE:
        // Scale: Try hangle, else stop
        if (pPhysical->CanHangle)
          {
          if (Action.ComDir==COMD_Up)
            {
            int iDir=DIR_Left,iComDir=COMD_Left;
            if (Action.Dir==DIR_Left) { iDir=DIR_Right; iComDir=COMD_Right; }
            ObjectActionHangle(this,iDir,iComDir); return;
            }
          }
        // Else stop if going upward
        else if (Action.ComDir==COMD_Up) Action.ComDir=COMD_Stop;
        break;

      case DFA_FLIGHT:
        // Jump: Try hangle, else bounce off
        // High Speed Flight: Tumble
        if ((OCF & OCF_HitSpeed3) || fDisabled)
          { ObjectActionTumble(this,Action.Dir,0,0); }
        if (pPhysical->CanHangle)
          { ObjectActionHangle(this,Action.Dir,COMD_Stop); return; }
        break;

      case DFA_DIG:
        // Dig: Stop
        ObjectActionStand(this); return;

      case DFA_HANGLE:
        Action.ComDir=COMD_Stop;
        break;
      }

  //---------------------------- Hit Left Wall ----------------------------------------
  if (t_contact & CNAT_Left)
    {
    switch (iProcedure)
      {
      case DFA_FLIGHT:
        // High Speed Flight: Tumble
        if ((OCF & OCF_HitSpeed3) || fDisabled)
          { ObjectActionTumble(this,DIR_Left,ftofix(+1.5),0); }
        // Else
        else if (pPhysical->CanScale)
          { ObjectActionScale(this,DIR_Left,COMD_Stop); return; }
        break;

      case DFA_WALK:
        // Walk: Try scale, else stop
        if (Action.ComDir==COMD_Left)
          {
          if (pPhysical->CanScale)
            { ObjectActionScale(this,DIR_Left,COMD_Up); return; }
          // Else stop
          Action.ComDir=COMD_Stop;
          }
        // Heading away from solid
        if (Action.ComDir==COMD_Right)
          {
          // Slide off
          ObjectActionJump(this,xdir/2,ydir);
          }
        return;

      case DFA_SWIM:
        // Try scale
        if (Action.ComDir==COMD_Left)
          if (pPhysical->CanScale)
            { ObjectActionScale(this,DIR_Left,COMD_Up); return; }
        // Try corner scale out
        ObjectActionCornerScale(this);
        return;

      case DFA_HANGLE:
        // Hangle: Try scale, else stop
        if (pPhysical->CanScale)
          if (ObjectActionScale(this,DIR_Left,COMD_Down))
            return;
        Action.ComDir=COMD_Stop;
        return;

      case DFA_DIG:
        // Dig: Stop
        ObjectActionStand(this);
        return;
      }
    }

  //------------------------------ Hit Right Wall --------------------------------------
  if (t_contact & CNAT_Right)
    {
    switch (iProcedure)
      {

      case DFA_FLIGHT:
        // High Speed Flight: Tumble
        if ((OCF & OCF_HitSpeed3) || fDisabled)
          { ObjectActionTumble(this,DIR_Right,ftofix(-1.5),0); }
        // Else
        else if (pPhysical->CanScale)
          { ObjectActionScale(this,DIR_Right,COMD_Stop); return; }
        break;

      case DFA_WALK:
        // Walk: Try scale, else stop
        if (Action.ComDir==COMD_Right)
          {
          if (pPhysical->CanScale)
            { ObjectActionScale(this,DIR_Right,COMD_Up); return; }
          // Else stop
          Action.ComDir=COMD_Stop;
          }
        // Heading away from solid
        if (Action.ComDir==COMD_Left)
          {
          // Slide off
          ObjectActionJump(this,xdir/2,ydir);
          return;
          }
        return;

      case DFA_SWIM:
        // Try scale
        if (Action.ComDir==COMD_Right)
          if (pPhysical->CanScale)
            { ObjectActionScale(this,DIR_Right,COMD_Up); return; }
        // Try corner scale out
        ObjectActionCornerScale(this);
        return;

      case DFA_HANGLE:
        // Hangle: Try scale, else stop
        if (pPhysical->CanScale)
          if (ObjectActionScale(this,DIR_Right,COMD_Down))
            return;
        Action.ComDir=COMD_Stop;
        return;

      case DFA_DIG:
        // Dig: Stop
        ObjectActionStand(this);
        return;
      }
    }

  //---------------------------- Unresolved Cases ---------------------------------------

  // Flight stuck
  if (iProcedure==DFA_FLIGHT)
    {
    // Enforce slide free (might slide through tiny holes this way)
    if (t_contact & CNAT_Right)
      {
      ForcePosition(x-1,y+1);
      xdir=ydir=0;
      }
    if (t_contact & CNAT_Left)
      {
      ForcePosition(x+1,y+1);
      xdir=ydir=0;
      }
    if (t_contact & CNAT_Top)
      {
      ForcePosition(x,y+1);
      xdir=ydir=0;
      }
    }

  }

// 4.07: 0x409120
void Towards(int &val, int target, int step)
  {
  if (val==target) return;
  if (Abs(val-target)<=step) { val=target; return; }
  if (val<target) val+=step; else val-=step;
  }

// 4.07: 0x409160
void DoBridge(C4Object *clk)
  {
  int tx,ty;
  switch (clk->Action.ComDir)
    {
    case COMD_Left: tx=clk->x-clk->Action.Time/5-3; ty=clk->y+10; break;
    case COMD_Right: tx=clk->x+2+clk->Action.Time/5; ty=clk->y+10; break;
    case COMD_Up: tx=clk->x-8+15*(clk->Action.Dir==DIR_Right); ty=clk->y-clk->Action.Time/4+10; break;
    case COMD_UpLeft: tx=clk->x-clk->Action.Time/6-5; ty=clk->y-clk->Action.Time/6+12; break;
    case COMD_UpRight: tx=clk->x+5+clk->Action.Time/6; ty=clk->y-clk->Action.Time/6+12; break;
    default: return;
    }
  C4Landscape::DrawMaterialRect(clk->Action.Data,tx-2,ty,4,3);
  }

// 4.07: 0x409270
void DoGravity(C4Object *cobj, BOOL fFloatFriction)
  {
  // Floatation in liquids
  if (cobj->InLiquid && cobj->Def->Float)
    {
    cobj->ydir-=FloatAccel;
    if (cobj->ydir<-10*FloatAccel) cobj->ydir=-10*FloatAccel;
    if (fFloatFriction)
      {
      if (cobj->xdir<-FloatFriction) cobj->xdir+=FloatFriction;
      if (cobj->xdir>+FloatFriction) cobj->xdir-=FloatFriction;
      if (cobj->rdir<-FloatFriction) cobj->rdir+=FloatFriction;
      if (cobj->rdir>+FloatFriction) cobj->rdir-=FloatFriction;
      }
    if (!ObjGBackLiquid(cobj->x,cobj->Con*cobj->Def->Float/FullCon-2+cobj->y))
      if (cobj->ydir<0) cobj->ydir=0;
    }
  // Free fall gravity
  else
    cobj->ydir+=GravAccel;
  }

// 4.07: 0x4093d0
void StopActionDelayCommand(C4Object *cobj)
  {
  ObjectComStop(cobj);
  C4Object::AddCommand(cobj,C4CMD_Wait,NULL,0,0,100);
  }

// 4.07: 0x409400 (Planet: on the shape, too)
BOOL ReduceLineSegments(C4Shape &rShape)
  {
  if (rShape.VtxNum<3) return FALSE;
  for (int cnt=0; cnt+2<rShape.VtxNum; cnt++)
    if (PathFree(rShape.VtxX[cnt],rShape.VtxY[cnt],
                 rShape.VtxX[cnt+2],rShape.VtxY[cnt+2]))
      {
      rShape.RemoveVertex(cnt+1);
      return TRUE;
      }
  return FALSE;
  }

// 4.07: 0x409470
void C4Object::ExecAction()
  {
  Action.t_attach=CNAT_None;
  DWORD ocf;
  int iTargetX;
  int iPhaseAdvance=1;
  FIXED lLimit;
  FIXED fWalk,fMove;

  // Upright attachment check (4.07: only for objects that are not moving)
  if (!Mobile)
    if (Def->UprightAttach)
      if (Inside(r,-10,+10))
        {
        Mobile=1;
        Action.t_attach=(BYTE)Def->UprightAttach;
        }

  // Idle objects do natural gravity only
  if (Action.Act<=ActIdle)
    {
    if (Mobile) DoGravity(this,TRUE);
    return;
    }

  // Examine ActionDef data
  C4ActionDef *pAction=&(Def->ActMap[Action.Act]);
  C4PhysicalInfo *pPhysical=GetPhysical();

  // Energy usage
  if (Game.C4S.Realism.StructuresNeedEnergy)
    if (pAction->EnergyUsage)
      {
      if (Energy<pAction->EnergyUsage)
        {
        NeedEnergy=1;
        if (Mobile) DoGravity(this,TRUE);
        return;
        }
      NeedEnergy=0;
      Energy-=pAction->EnergyUsage;
      }

  // Action time advance
  int iLastTime=Action.Time;
  Action.Time++;

  // InLiquidAction check
  if (InLiquid)
    if (pAction->InLiquidAction[0])
      { SetActionByName(pAction->InLiquidAction); return; }

  // Procedure Action
  switch (pAction->Procedure)
    {
    //------------------------------------------------------------------------------------
    case DFA_WALK:
      lLimit=ftofix(pPhysical->Walk*2.8e-05);
      iPhaseAdvance=0;
      switch (Action.ComDir)
        {
        case COMD_Stop:
          if (xdir<0) xdir+=WalkAccel;
          if (xdir>0) xdir-=WalkAccel;
          if ((xdir>-WalkAccel) && (xdir<+WalkAccel)) xdir=0;
          break;
        case COMD_Right:
          xdir+=WalkAccel;
          if (xdir>+lLimit) xdir=+lLimit;
          break;
        case COMD_Left:
          xdir-=WalkAccel;
          if (xdir<-lLimit) xdir=-lLimit;
          break;
        }
      // Phase by speed, direction
      if (xdir<0) { iPhaseAdvance=-fixtoi(xdir*10); SetDir(DIR_Left); }
      if (xdir>0) { iPhaseAdvance=+fixtoi(xdir*10); SetDir(DIR_Right); }
      // Attach
      ydir=0;
      Mobile=1;
      Action.t_attach|=CNAT_Bottom;
      break;
    //------------------------------------------------------------------------------------
    case DFA_FLIGHT:
      // Contained: exit
      if (!iTick10)
        if (Contained)
          C4Object::SetCommand(this,C4CMD_Exit);
      // Gravity/mobile
      DoGravity(this,TRUE);
      Mobile=1;
      break;
    //------------------------------------------------------------------------------------
    case DFA_KNEEL:
      ydir=0;
      Mobile=1;
      Action.t_attach|=CNAT_Bottom;
      break;
    //------------------------------------------------------------------------------------
    case DFA_SCALE:
      lLimit=ftofix(pPhysical->Scale*2e-05);
      // Physical training
      if (!iTick5) if (Info)
        if (Abs(ydir)==lLimit)
          Info->Physical.Scale=Min(Info->Physical.Scale+1,100000);
      // ComDir changes ydir
      switch (Action.ComDir)
        {
        case COMD_Stop:
          if (ydir<0) ydir+=WalkAccel;
          if (ydir>0) ydir-=WalkAccel;
          if ((ydir>-WalkAccel) && (ydir<+WalkAccel)) ydir=0;
          break;
        case COMD_Up:
          ydir-=WalkAccel;
          if (ydir<-lLimit) ydir=-lLimit;
          break;
        case COMD_Down:
          ydir+=WalkAccel;
          if (ydir>+lLimit) ydir=+lLimit;
          break;
        }
      // Phase by speed
      iPhaseAdvance=0;
      if (ydir<0) iPhaseAdvance=-fixtoi(ydir*14);
      if (ydir>0) iPhaseAdvance=+fixtoi(ydir*14);
      xdir=0;
      // Attach
      if (Action.Dir==DIR_Left) Action.t_attach|=CNAT_Left;
      if (Action.Dir==DIR_Right) Action.t_attach|=CNAT_Right;
      Mobile=1;
      break;
    //------------------------------------------------------------------------------------
    case DFA_HANGLE:
      lLimit=ftofix(pPhysical->Hangle*1.6000000000000003e-05);
      // Physical training
      if (!iTick5) if (Info)
        if (Abs(xdir)==lLimit)
          Info->Physical.Hangle=Min(Info->Physical.Hangle+1,100000);
      // ComDir changes xdir
      switch (Action.ComDir)
        {
        case COMD_Stop:
          if (xdir<0) xdir+=WalkAccel;
          if (xdir>0) xdir-=WalkAccel;
          if ((xdir>-WalkAccel) && (xdir<+WalkAccel)) xdir=0;
          break;
        case COMD_Right:
          xdir+=WalkAccel;
          if (xdir>+lLimit) xdir=+lLimit;
          break;
        case COMD_Left:
          xdir-=WalkAccel;
          if (xdir<-lLimit) xdir=-lLimit;
          break;
        }
      // Phase by speed, direction
      iPhaseAdvance=0;
      if (xdir<0) { iPhaseAdvance=-fixtoi(xdir*10); SetDir(DIR_Left); }
      if (xdir>0) { iPhaseAdvance=+fixtoi(xdir*10); SetDir(DIR_Right); }
      // Attach
      ydir=0;
      Mobile=1;
      Action.t_attach|=CNAT_Top;
      break;
    //------------------------------------------------------------------------------------
    case DFA_DIG:
      {
      int smpx=x,smpy=y;
      if (!Shape.Attach(smpx,smpy,CNAT_Bottom))
        { ObjectActionStand(this); return; }
      lLimit=ftofix(pPhysical->Dig*1.25e-05);
      switch (Action.ComDir)
        {
        case COMD_Stop: ObjectActionStand(this); return;
        case COMD_UpRight: xdir=+lLimit; ydir=-lLimit/2; break;
        case COMD_Right: xdir=+lLimit; ydir=0; break;
        case COMD_DownRight: xdir=+lLimit; ydir=+lLimit; break;
        case COMD_Down: xdir=0; ydir=+lLimit; break;
        case COMD_DownLeft: ydir=+lLimit; xdir=-lLimit; break;
        case COMD_Left: ydir=0; xdir=-lLimit; break;
        case COMD_UpLeft: xdir=-lLimit; ydir=-lLimit/2; break;
        }
      // 4.07: the direction is set directly, not by SetDir
      Action.Dir=DIR_Right;
      if (xdir<0) Action.Dir=DIR_Left;
      Action.t_attach=CNAT_None;
      Mobile=1;
      iPhaseAdvance=fixtoi(lLimit*40);
      break;
      }
    //------------------------------------------------------------------------------------
    case DFA_SWIM:
      lLimit=ftofix(pPhysical->Swim*1.6000000000000003e-05);
      // Physical training
      if (!iTick10) if (Info)
        if (Abs(xdir)==lLimit)
          Info->Physical.Swim=Min(Info->Physical.Swim+1,100000);
      // ComDir changes xdir/ydir
      switch (Action.ComDir)
        {
        case COMD_Up: ydir-=SwimAccel; break;
        case COMD_Right: xdir+=SwimAccel; break;
        case COMD_Down: ydir+=SwimAccel; break;
        case COMD_Left: xdir-=SwimAccel; break;
        }
      // Out of liquid check
      if (!InLiquid)
        {
        // Just above liquid: move down
        if (!ObjGBackLiquid(x,Con*Def->Float/FullCon+y))
          { ObjectActionWalk(this); return; }
        ydir=SwimAccel;
        }
      // Limit speed
      if (ydir<-lLimit) ydir=-lLimit;
      if (ydir>+lLimit) ydir=+lLimit;
      if (xdir>+lLimit) xdir=+lLimit;
      if (xdir<-lLimit) xdir=-lLimit;
      // Surface
      if (!ObjGBackLiquid(x,Con*Def->Float/FullCon-2+y))
        if (ydir<0) ydir=0;
      // Dir, Phase, Attach (4.07: the direction is set directly)
      if (xdir<0) Action.Dir=DIR_Left;
      if (xdir>0) Action.Dir=DIR_Right;
      Action.t_attach=CNAT_None;
      Mobile=1;
      iPhaseAdvance=fixtoi(lLimit*10);
      break;
    //------------------------------------------------------------------------------------
    case DFA_THROW:
      ydir=0; xdir=0;
      Mobile=1;
      Action.t_attach|=CNAT_Bottom;
      break;
    //------------------------------------------------------------------------------------
    case DFA_BRIDGE:
      if (iLastTime+1>=100)
        { ObjectActionStand(this); return; }
      if (!iTick3) DoBridge(this);
      switch (Action.ComDir)
        {
        case COMD_UpRight: case COMD_Right: SetDir(DIR_Right); break;
        case COMD_Left: case COMD_UpLeft: SetDir(DIR_Left); break;
        }
      Mobile=1;
      Action.t_attach|=CNAT_Bottom;
      break;
    //------------------------------------------------------------------------------------
    case DFA_BUILD:
      {
      // Woops, no target
      if (!Action.Target) { ObjectComStop(this); return; }
      // Building structures build slowly (4.07: tests the builder's category)
      int iLevel=10;
      if (Category & C4D_Structure) iLevel=1;
      // Build
      if (!Action.Target->Build(iLevel,&Contents))
        {
        // Done
        if (Action.Target->Con>=FullCon)
          {
          ObjectComStop(this);
          // Built inside: let it out
          if (Action.Target->Contained==this)
            C4Object::SetCommand(Action.Target,C4CMD_Exit);
          return;
          }
        // Missing material
        StopActionDelayCommand(this);
        return;
        }
      ydir=0; xdir=0;
      Mobile=1;
      Action.t_attach|=CNAT_Bottom;
      break;
      }
    //------------------------------------------------------------------------------------
    case DFA_PUSH:
      {
      // No target
      if (!Action.Target) { StopActionDelayCommand(this); return; }
      // Inside target
      FIXED fPushDir=0;
      BOOL fStraighten=FALSE;
      fWalk=ftofix(pPhysical->Walk*2.8e-05);
      switch (Action.ComDir)
        {
        case COMD_Stop: fPushDir=0; break;
        case COMD_Up: fStraighten=TRUE; break;
        case COMD_Right: fPushDir=+fWalk; break;
        case COMD_Left: fPushDir=-fWalk; break;
        }
      fMove=ftofix(pPhysical->Push*2.5e-05);
      // Push object
      if (!Action.Target->Push(fPushDir,fMove,fStraighten))
        { StopActionDelayCommand(this); return; }
      // Set target controller
      Action.Target->Controller=Controller;
      // Range
      iPushDistance=Max(Shape.Wdt/2-8,0);
      iPushRange=iPushDistance+10;
      int sax,say,sawdt,sahgt;
      Action.Target->GetArea(sax,say,sawdt,sahgt);
      // Object lost
      if (!Inside(x-sax,-iPushRange,sawdt-1+iPushRange)
       || !Inside(y-say,-iPushRange,sahgt-1+iPushRange))
        {
        // Wait command (why, anyway?)
        Action.Target->Call("GrabLost");
        StopActionDelayCommand(this);
        return;
        }
      // Follow object (4.07: sets xdir directly; Planet uses Towards)
      iTargetX=BoundBy(x,sax-iPushDistance,sax+sawdt-1+iPushDistance);
      if (x==iTargetX) xdir=0;
      else
        {
        if (x<iTargetX) xdir=+fWalk;
        if (x>iTargetX) xdir=-fWalk;
        }
      // Phase by XDir
      if (xdir<0) { Action.Dir=DIR_Left; iPhaseAdvance=-fixtoi(xdir*10); }
      if (xdir>0) { Action.Dir=DIR_Right; iPhaseAdvance=+fixtoi(xdir*10); }
      // Attachment
      ydir=0;
      Mobile=1;
      Action.t_attach|=CNAT_Bottom;
      break;
      }
    //------------------------------------------------------------------------------------
    case DFA_CHOP:
      // Valid check
      if (!Action.Target) { ObjectActionStand(this); return; }
      // Chop
      if (!iTick3)
        if (!Action.Target->Chop())
          { ObjectActionStand(this); return; }
      // Valid check (cleared by chop)
      if (!Action.Target) { ObjectActionStand(this); return; }
      // Check position
      ocf=OCF_Chop;
      if (!Action.Target->At(x,y,ocf))
        { ObjectActionStand(this); return; }
      // Direction (4.07: set directly)
      Action.Dir=DIR_Right;
      if (Action.Target->x<x) Action.Dir=DIR_Left;
      // Attachment
      ydir=0; xdir=0;
      Mobile=1;
      Action.t_attach|=CNAT_Bottom;
      break;
    //------------------------------------------------------------------------------------
    case DFA_LIFT:
      {
      // Valid check
      if (!Action.Target) { SetAction(ActIdle); return; }
      // Target lifting force
      FIXED lftspeed=0;
      switch (Action.ComDir)
        {
        case COMD_Stop: lftspeed=-GravAccel; break;
        case COMD_Up: lftspeed=itofix(-2); break;
        case COMD_Down: lftspeed=itofix(+2); break;
        }
      // Lift object
      if (!Action.Target->Lift(lftspeed,ftofix(0.5)))
        { SetAction(ActIdle); return; }
      // Check LiftTop
      if (Def->LiftTop)
        if (Action.Target->y<=(y+Def->LiftTop))
          if (Action.ComDir==COMD_Up)
            Call("LiftTop");
      // General
      DoGravity(this,TRUE);
      break;
      }
    //------------------------------------------------------------------------------------
    case DFA_FLOAT:
      // Float speed
      lLimit=ftofix(pPhysical->Float*0.01);
      // ComDir changes xdir/ydir
      switch (Action.ComDir)
        {
        case COMD_Up:    ydir-=FloatAccel; break;
        case COMD_UpRight: ydir-=FloatAccel; xdir+=FloatAccel; break;
        case COMD_Right: xdir+=FloatAccel; break;
        case COMD_DownRight: ydir+=FloatAccel; xdir+=FloatAccel; break;
        case COMD_Down:  ydir+=FloatAccel; break;
        case COMD_DownLeft: ydir+=FloatAccel; xdir-=FloatAccel; break;
        case COMD_Left:  xdir-=FloatAccel; break;
        case COMD_UpLeft: ydir-=FloatAccel; xdir-=FloatAccel; break;
        }
      // Limit speed
      if (ydir<-lLimit) ydir=-lLimit;
      if (ydir>+lLimit) ydir=+lLimit;
      if (xdir>+lLimit) xdir=+lLimit;
      if (xdir<-lLimit) xdir=-lLimit;
      Mobile=1;
      break;
    //------------------------------------------------------------------------------------
    case DFA_ATTACH:
      // No target
      if (!Action.Target || !(Action.Target->OCF & OCF_FullCon))
        { SetAction(ActIdle); return; }
      // Target incomplete and no incomplete activity
      // Follow target's container
      if (Action.Target->Contained!=Contained)
        {
        if (Action.Target->Contained) Enter(Action.Target->Contained);
        else Exit(x,y,r);
        }
      // Move to target position (4.07: vertex 0 of both objects)
      ForcePosition(Action.Target->x-Shape.VtxX[0]+Action.Target->Shape.VtxX[0],
                    Action.Target->Shape.VtxY[0]-Shape.VtxY[0]+Action.Target->y);
      xdir=ydir=0;
      break;
    //------------------------------------------------------------------------------------
    case DFA_FIGHT:
      {
      // Valid check
      if (Action.Target && (Action.Target->GetProcedure()==DFA_FIGHT))
        {
        // Physical training
        if (!iTick5) if (Info)
          Info->Physical.Fight=Min(Info->Physical.Fight+1,100000);
        // Direction
        if (Action.Target->x>x) SetDir(DIR_Right);
        if (Action.Target->x<x) SetDir(DIR_Left);
        // Position
        iTargetX=x;
        if (Action.Dir==DIR_Left) iTargetX=Action.Target->x+Action.Target->Shape.Wdt/2+2;
        if (Action.Dir==DIR_Right) iTargetX=Action.Target->x-Action.Target->Shape.Wdt/2-2;
        lLimit=ftofix(pPhysical->Walk*9.5e-06);
        if (x==iTargetX) Towards(xdir,0,lLimit);
        if (x<iTargetX) Towards(xdir,+lLimit,lLimit);
        if (x>iTargetX) Towards(xdir,-lLimit,lLimit);
        // Distance check
        int sax,say,sawdt,sahgt;
        Action.Target->GetArea(sax,say,sawdt,sahgt);
        // 4.07 bug: iPushRange is the last pushing object's range (see above)
        if (Inside(x-sax,-iPushRange,sawdt-1+iPushRange)
         && Inside(y-say,0,sahgt))
          {
          // Experience
          ydir=0;
          Mobile=1;
          Action.t_attach|=CNAT_Bottom;
          if (!iTick35) DoExperience(+2);
          break;
          }
        }
      // Lost target
      ObjectActionStand(this);
      return;
      }
    //------------------------------------------------------------------------------------
    case DFA_CONNECT:
      {
      BOOL fBroke=FALSE;
      // Line targets valid and complete
      if (!Action.Target || (Action.Target->Con<FullCon)) fBroke=TRUE;
      if (!Action.Target2 || (Action.Target2->Con<FullCon)) fBroke=TRUE;
      if (!fBroke)
        {
        // Line ends follow their targets (a quarter of the target's height down)
        if (Action.Target)
          {
          int iTX=Action.Target->x,iTY=Action.Target->y+Action.Target->Shape.Hgt/4;
          if ((iTX!=Shape.VtxX[0]) || (iTY!=Shape.VtxY[0]))
            {
            fBroke=!Shape.LineConnect(iTX,iTY,0,+1);
            SetRedraw();
            }
          }
        if (Action.Target2)
          {
          int iLast=Shape.VtxNum-1;
          int iTX=Action.Target2->x,iTY=Action.Target2->y+Action.Target2->Shape.Hgt/4;
          if ((iTX!=Shape.VtxX[iLast]) || (iTY!=Shape.VtxY[iLast]))
            {
            if (!Shape.LineConnect(iTX,iTY,iLast,-1)) fBroke=TRUE;
            SetRedraw();
            }
          }
        // Line fine
        if (!fBroke)
          {
          // Reduce line segments
          if (!iTick35)
            if (ReduceLineSegments(Shape))
              SetRedraw();
          break;
          }
        // Line broke: message at the line kit end
        C4Object *pMsgObj=Action.Target;
        if (pMsgObj->Def->id!=C4ID_Linekit) pMsgObj=Action.Target2;
        GameMsgObject(LoadResStr(0x410),pMsgObj,6);
        }
      // Remove line
      SoundEffect("LineBreak",0,100);
      AssignRemoval();
      return;
      }
    //------------------------------------------------------------------------------------
    default:
      // Attach
      DoGravity(this,TRUE);
      break;
    //------------------------------------------------------------------------------------
    }

  // Phase Advance (zero delay means no phase advance)
  if (pAction->Delay)
    {
    Action.PhaseDelay+=iPhaseAdvance;
    if (Action.PhaseDelay>=pAction->Delay)
      {
      // Advance Phase
      Action.PhaseDelay=0;
      Action.Phase++;
      if (Action.Facet.Surface) SetRedraw();
      // End of Action
      if (Action.Phase>=pAction->Length)
        {
        // Set new action if it makes sense
        if (pAction->NextAction!=ActHold)
          { SetAction(pAction->NextAction); return; }
        // Else stay in last phase
        Action.Phase--;
        }
      }
    }

  }

//------------------------------- Drawing ---------------------------------------------------

// 4.07: 0x41ab80
void C4Object::DrawLine(C4Object *cObj)
  {
  // Draw line segments (4.07: power lines green, other lines dark)
  for (int vtx=1; vtx<cObj->Shape.VtxNum; vtx++)
    CurrentViewport->DrawLine(cObj->Shape.VtxX[vtx-1],cObj->Shape.VtxY[vtx-1],
                              cObj->Shape.VtxX[vtx],cObj->Shape.VtxY[vtx],
                              (BYTE)((cObj->Def->Line==1) ? 0x44 : 0x17),0x1a,cObj->Redraw);
  }

// 4.07: 0x41abf0
void C4Object::Draw()
  {
  BOOL fRedraw=TRUE;
  C4Viewport *cvp=CurrentViewport;

  if (!Status || !Def) return;

  // Line
  if (Def->Line) { DrawLine(this); return; }

  // View position of the shape
  int cox=x,coy=y;
  int iX=x-cvp->ViewX+Shape.x;
  int iY=y-cvp->ViewY+Shape.y;

  // Visible? (elevators are always drawn: the shaft is taller than the object)
  if (!Inside(iX,1-Shape.Wdt,cvp->ViewWdt)) return;
  if (!Inside(iY,1-Shape.Hgt,cvp->ViewHgt) && (Def->id!=C4ID_Elevator)) return;

  // Debug: commands
  if (ShowCommand)
    {
    OSTR[0]=0;
    for (C4Command *pCom=Command; pCom; pCom=pCom->Next)
      {
      SAppend(CommandName(pCom->Command),OSTR);
      SAppend(" ",OSTR);
      if (pCom->Target) SAppend(pCom->Target->GetName(),OSTR);
      SAppend("|",OSTR);
      // MoveTo: line to the target
      if (pCom->Command==C4CMD_MoveTo)
        {
        int iX1=cox-cvp->ViewX,iY1=coy-cvp->ViewY;
        int iX2=pCom->Tx-cvp->ViewX,iY2=pCom->Ty-cvp->ViewY;
        ::DrawLine(lpTarget,cvp->OutX+iX1,cvp->OutY+iY1,cvp->OutX+iX2,cvp->OutY+iY2,10);
        if (iX2<iX1) Swap(iX1,iX2);
        if (iY2<iY1) Swap(iY1,iY2);
        cvp->Update[BufferIndex].AddRect(iX1,iY1,iX2-iX1+1,iY2-iY1+1,NULL);
        cox=pCom->Tx; coy=pCom->Ty;
        }
      }
    DrawViewportText(OSTR,iX-Shape.x,iY-10,0x0d);
    }

  // Contained objects are not drawn
  if (Contained) return;

  // Restore this area in the next frame of this buffer
  cvp->Update[BufferIndex].AddRect(iX,iY,BaseFace.Wdt,BaseFace.Hgt,Redraw);

  // Unchanged since both buffers were drawn: skip (elevators are always drawn)
  if (cvp->Unchanged[BufferIndex])
    if (Redraw[BufferIndex] && Redraw[!BufferIndex])
      if (ViewportDrawn[BufferIndex][cvp->Index])
        if (!ScreenUpdate.Overlap(iX,iY,Shape.Wdt,Shape.Hgt))
          if (Def->id!=C4ID_Elevator)
            fRedraw=FALSE;

  if (fRedraw)
    {
    // Objects drawn over must be redrawn too
    ScreenUpdate.AddRect(iX,iY,BaseFace.Wdt,BaseFace.Hgt,NULL);

    // Fire facet
    if (OnFire)
      {
      if (!r)
        DrawFire(cvp->OutX+iX,cvp->OutY+iY,Shape.Wdt,Shape.Hgt-Shape.FireTop,FirePhase);
      else
        {
        C4Rect fr;
        Shape.GetVertexOutline(fr);
        DrawFire(cvp->OutX+fr.x+iX-Shape.x,cvp->OutY+fr.y+iY-Shape.y,fr.Wdt,fr.Hgt,FirePhase);
        }
      }

    // Active
    if (Action.Act>ActIdle)
      {
      C4ActionDef *pActionDef=&(Def->ActMap[Action.Act]);
      // Facet base
      if (pActionDef->FacetBase)
        C4Facet::Draw(BaseFace,lpTarget,0,Action.Dir,cvp->OutX+iX,cvp->OutY+iY);
      // Action facet (4.07: not for rotated objects)
      if (!r && Action.Facet.Surface)
        {
        if (!pActionDef->FacetTargetStretch)
          {
          // Incomplete: stretched to the shape
          if (Con<FullCon)
            C4Facet::DrawX(Action.Facet,lpTarget,Action.Phase,Action.Dir,cvp->OutX+iX,cvp->OutY+iY,Shape.Wdt,Shape.Hgt);
          else
            C4Facet::Draw(Action.Facet,lpTarget,Action.Phase,Action.Dir,cvp->OutX+Action.FacetX+iX,cvp->OutY+Action.FacetY+iY);
          }
        else
          {
          // Stretched down to the target (elevator case)
          if (Action.Target)
            {
            int iStretchHgt=Action.Target->Shape.y+Action.Target->y-Action.FacetY-Shape.y-y;
            C4Facet::DrawX(Action.Facet,lpTarget,Action.Phase,Action.Dir,
                           cvp->OutX+iX+Action.FacetX,cvp->OutY+iY+Action.FacetY,
                           Action.Facet.Wdt,iStretchHgt);
            cvp->Update[BufferIndex].AddRect(iX+Action.FacetX,Action.FacetY+iY,Action.Facet.Wdt,
                                             Action.Target->Shape.y+Action.Target->y-Action.FacetY-Shape.y-y,NULL);
            }
          }
        }
      }
    // Idle
    else
      C4Facet::Draw(BaseFace,lpTarget,0,0,cvp->OutX+iX,cvp->OutY+iY);

    // Select mark
    if (Select)
      if (Owner>=0)
        if (Game.Players[Owner].SelectFlash)
          C4Facet::DrawX(fctSelectMark,lpTarget,0,0,cvp->OutX+iX,cvp->OutY+iY,BaseFace.Wdt,BaseFace.Hgt);

    ViewportDrawn[BufferIndex][cvp->Index]=1;
    }

  // Energy shortage
  if (Game.Config.ShowEnergyShortage)
    if (NeedEnergy)
      if (iTick35>12)
        {
        int iEX=BaseFace.Wdt/2-fctEnergy.Wdt/2+iX;
        int iEY=iY-fctEnergy.Hgt-5;
        C4Facet::Draw(fctEnergy,lpTarget,0,0,cvp->OutX+iEX,cvp->OutY+iEY);
        cvp->Update[BufferIndex].AddRect(iEX,iEY,fctEnergy.Wdt,fctEnergy.Hgt,NULL);
        }

  // Debug: vertices, action, energy
  if (ShowVertices)
    {
    if (Shape.VtxNum>1)
      for (int cnt=0; cnt<Shape.VtxNum; cnt++)
        DrawVertex(Shape.VtxX[cnt]+iX-Shape.x,iY+Shape.VtxY[cnt]-Shape.y,
                   (BYTE)(Mobile ? 0x0a : 0x0d),Shape.VtxContactCNAT[cnt]);
    if (Action.Act>ActIdle)
      {
      sprintf(OSTR,"%s (%d)",Def->ActMap[Action.Act].Name,Action.Phase);
      DrawViewportText(OSTR,iX-Shape.x,iY-10,(BYTE)(InLiquid ? 0x0e : 0x03));
      }
    if (Energy)
      {
      DrawBox(lpTarget,cvp->OutX+iX,cvp->OutY+iY,cvp->OutX+iX+3,iY+cvp->OutY-1+Shape.Hgt,0x0e);
      DrawBox(lpTarget,cvp->OutX+iX,cvp->OutY+iY,cvp->OutX+iX+3,
              Min(Energy,GetPhysical()->Energy)*(Shape.Hgt-1)/GetPhysical()->Energy+iY+cvp->OutY,0x0a);
      }
    if (MagicEnergy)
      {
      DrawBox(lpTarget,cvp->OutX+iX+3,cvp->OutY+iY,cvp->OutX+iX+6,iY+cvp->OutY-1+Shape.Hgt,0x06);
      DrawBox(lpTarget,cvp->OutX+iX+3,cvp->OutY+iY,cvp->OutX+iX+6,
              Min(MagicEnergy,GetPhysical()->Magic)*(Shape.Hgt-1)/GetPhysical()->Magic+iY+cvp->OutY,0x0e);
      }
    }

  }

// 4.07: 0x41b560
void C4Object::DrawTopFace()
  {
  C4Viewport *cvp=CurrentViewport;
  if (!Status || !Def) return;
  // View position of the shape
  int iX=Shape.x+x-cvp->ViewX;
  int iY=Shape.y+y-cvp->ViewY;
  // Visible?
  if (!Inside(iX,1-Shape.Wdt,cvp->ViewWdt)) return;
  if (!Inside(iY,1-Shape.Hgt,cvp->ViewHgt)) return;
  if (Contained) return;
  // Construction sign
  if ((OCF & OCF_Construct) && !r)
    {
    C4Facet::Draw(fctConSign,lpTarget,0,0,cvp->OutX+iX,cvp->OutY+iY-fctConSign.Hgt+Shape.Hgt);
    cvp->Update[BufferIndex].AddRect(iX,iY-fctConSign.Hgt+Shape.Hgt,fctConSign.Wdt,fctConSign.Hgt,Redraw);
    }
  // Unchanged: skip
  if (cvp->Unchanged[BufferIndex])
    if (Redraw[BufferIndex] && Redraw[!BufferIndex])
      if (ViewportDrawn[BufferIndex][cvp->Index])
        if (!ScreenUpdate.Overlap(iX,iY,Shape.Wdt,Shape.Hgt))
          return;
  // Top face by action phase
  if (Action.Act>ActIdle)
    {
    C4ActionDef *pActionDef=&(Def->ActMap[Action.Act]);
    if (pActionDef->FacetTopFace)
      {
      TopFace.X=pActionDef->Facet.Wdt*Action.Phase+pActionDef->Facet.x+Def->TopFace.x;
      TopFace.Y=pActionDef->Facet.Hgt*Action.Dir+pActionDef->Facet.y+Def->TopFace.y;
      }
    }
  // Draw top face
  C4Facet::Draw(TopFace,lpTarget,0,0,cvp->OutX+Def->TopFace.tx+iX,cvp->OutY+Def->TopFace.ty+iY);
  }

//------------------------------- Object ----------------------------------------------------

// 4.07: 0x41fd20 (Planet's Default() and Init() in one)
C4Object::C4Object(C4Def *ndef, int owner, C4ObjectInfo *info,
                   int nx, int ny, int nr,
                   FIXED nxdir, FIXED nydir, FIXED nrdir)
  {
  Status=1;
  Owner=owner;
  Controller=owner;
  Info=info;
  Def=ndef;
  Unsorted=FALSE;
  Category=Def->Category;
  Mobile=0;
  // Non-rotateable objects keep r=0
  if (!Def->Rotateable) { nr=0; nrdir=0; }
  x=nx; y=ny; r=nr;
  motion_y=0; motion_x=0;
  fix_x=itofix(x); fix_y=itofix(y); fix_r=itofix(r);
  xdir=nxdir; ydir=nydir; rdir=nrdir;
  // Moving objects are mobile
  if (Category!=C4D_StaticBack)
    if (xdir || ydir || nrdir)
      Mobile=1;
  OCF=0;
  Con=0;
  Base=NO_OWNER;
  Mass=Max(0,1); // 4.07?: Max(0,1) literally (Planet: Mass is set by UpdateMass later)
  Damage=0;
  Alive=0;
  if (Category & C4D_Living) Alive=1;
  Energy=0;
  if (Alive) Energy=GetPhysical()->Energy;
  MagicEnergy=0;
  InMat=MNone;
  Breath=GetPhysical()->Breath;
  OnFire=0;
  FirePhase=0;
  InLiquid=0;
  EntranceStatus=0;
  NeedEnergy=0;
  Command=NULL;
  Select=0;
  NoCollectDelay=0;
  Menu=0;
  MenuSelect=0;
  MenuData=0;
  Contained=NULL;
  t_contact=0; // Port: not set in 4.07 (operator new memory); read before the first ExecMovement 4.07?
  // Components
  Component=Def->Component;
  ComponentConCutoff();
  // Color by owner
  Color=0;
  if (Def->ColorByOwner)
    if (ValidPlr(Owner))
      Color=BoundBy(Game.Players[Owner].Color,0,C4MaxColor-1);
  cBitmap=NULL;
  cSolidMask=NULL;
  MaskPut=FALSE;
  MaskPutMotion=0;
  // Shape and face
  Shape=Def->Shape;
  UpdateFace();
  // Redraw flags
  Redraw[1]=0; Redraw[0]=0;
  RemovalDelay=0;
  for (int cnt=0; cnt<C4MaxViewport; cnt++)
    { ViewportDrawn[1][cnt]=0; ViewportDrawn[0][cnt]=0; }
  StatusRedraw=0;
  }

// 4.07: 0x41ffc0
C4Object::~C4Object()
  {
  if (cBitmap) DestroySurface(cBitmap);
  if (cSolidMask) DestroySurface(cSolidMask);
  Contents.Clear();
  }

// 4.07: 0x420040
void C4Object::AssignRemoval()
  {
  // Fire, action
  Extinguish();
  SetAction(ActIdle);
  // Remove contents
  C4ObjectLink *cLnk=Contents.First;
  Status=0;
  C4Object *cObj;
  while (cLnk && (cObj=cLnk->Obj))
    {
    cLnk=cLnk->Next;
    Contents.Remove(cObj);
    cObj->AssignRemoval();
    }
  // Info
  if (Info) Info->InAction=FALSE;
  // Pointers
  Game.ClearPointers(this);
  ClearCommands(this);
  // Solid mask
  RemoveSolidMask();
  DestroySolidMask();
  // Redraw, removal
  Redraw[1]=0; Redraw[0]=0;
  RemovalDelay=2;
  PlayerUpdateDisplay(Owner);
  }

// 4.07: 0x4200e0
void C4Object::SetRedraw()
  {
  Redraw[BufferIndex]=0;
  }

// 4.07: 0x4200f0
void C4Object::ClearRedraw()
  {
  Redraw[BufferIndex]=1;
  StatusRedraw=0;
  }

// 4.07: 0x420110
void C4Object::UpdateShape()
  {
  // Line shape independent
  if (Def->Line) return;
  // Copy shape from def
  Shape=Def->Shape;
  // Construction zoom
  if (Con<FullCon)
    {
    if (!Def->GrowthType) Shape.Jolt(Con*100/FullCon);
    else Shape.Stretch(Con*100/FullCon);
    }
  // Rotation
  if (Def->Rotateable)
    if (r!=0)
      Shape.Rotate(r);
  }

// 4.07: 0x4201c0
BOOL RecheckSurface(SURFACE &sfcSurface, int iWdt, int iHgt)
  {
  int iSfcWdt,iSfcHgt;
  // Existing surface of wrong size: destroy
  if (sfcSurface)
    {
    if (!GetSurfaceSize(sfcSurface,iSfcWdt,iSfcHgt)) return FALSE;
    if ((iWdt!=iSfcWdt) || (iHgt!=iSfcHgt))
      { DestroySurface(sfcSurface); sfcSurface=NULL; }
    }
  // Create new surface
  if (!sfcSurface)
    if ((iWdt>0) && (iHgt>0))
      if (!(sfcSurface=CreateSurface(iWdt,iHgt)))
        return FALSE;
  return TRUE;
  }

// 4.07: 0x420240
void C4Object::RecheckSolidMask()
  {
  if (!cSolidMask)
    if ((cSolidMask=CreateSurface(Def->SolidMask.Wdt,Def->SolidMask.Hgt)))
      {
      WipeSurface(cSolidMask);
      Blit(Def->Bitmap[Color],Def->SolidMask.x,Def->SolidMask.y,Def->SolidMask.Wdt,Def->SolidMask.Hgt,
           cSolidMask,0,0,Def->SolidMask.Wdt,Def->SolidMask.Hgt,FALSE);
      }
  }

// 4.07: 0x4202d0
void C4Object::DestroySolidMask()
  {
  if (cSolidMask) DestroySurface(cSolidMask);
  cSolidMask=NULL;
  }

// 4.07: 0x420300
void C4Object::PutSolidMask()
  {
  int iMotion=BoundBy(motion_x,-1,+1);
  // No mask
  if (!cSolidMask) return;
  // Contained
  if (Contained) return;
  // Mask already put with this motion
  if (MaskPut && (MaskPutMotion==iMotion)) return;
  SolidMaskPutCount++;
  // Lock mask surface
  int iPitch;
  BYTE *bpMask=LockSurface(cSolidMask,iPitch);
  if (!bpMask) return;
  // Vehicle color (with the motion in the color offset)
  BYTE byVehic=0;
  if (ObjMatValid(MVehic)) byVehic=(BYTE)(MVehic*C4M_ColsPerMat+GBM);
  // Put mask pixels
  for (int iY=0; iY<Def->SolidMask.Hgt; iY++)
    for (int iX=0; iX<Def->SolidMask.Wdt; iX++)
      if (bpMask[iY*iPitch+iX])
        {
        int iTX=x+Def->SolidMask.tx+Def->Shape.x+iX;
        int iTY=y+Def->SolidMask.ty+Def->Shape.y+iY;
        BYTE byPix=C4Landscape::GetPix(iTX,iTY);
        // First put: keep the landscape pixel in the mask
        if (!MaskPut) bpMask[iY*iPitch+iX]=byPix;
        // Repeated put: only over vehicle
        if (MaskPut)
          if (ObjGBackMat(iTX,iTY)!=MVehic)
            continue;
        C4Landscape::SetPix(iTX,iTY,(BYTE)(byVehic+iMotion+1));
        }
  UnLockSurface(cSolidMask);
  MaskPut=TRUE;
  MaskPutMotion=iMotion;
  }

// 4.07: 0x420510
void C4Object::RemoveSolidMask()
  {
  if (!MaskPut) return;
  if (!cSolidMask) return;
  int iPitch;
  BYTE *bpMask=LockSurface(cSolidMask,iPitch);
  if (!bpMask) return;
  // Restore the landscape pixels kept in the mask where there is still vehicle
  for (int iY=0; iY<Def->SolidMask.Hgt; iY++)
    for (int iX=0; iX<Def->SolidMask.Wdt; iX++)
      {
      BYTE byPix=bpMask[iY*iPitch+iX];
      if (byPix)
        {
        int iTX=x+Def->SolidMask.tx+Def->Shape.x+iX;
        int iTY=y+Def->SolidMask.ty+Def->Shape.y+iY;
        if (ObjGBackMat(iTX,iTY)==MVehic)
          {
          C4Landscape::SetPix(iTX,iTY,byPix);
          C4Landscape::CheckInstabilityRange(iTX,iTY);
          }
        }
      }
  UnLockSurface(cSolidMask);
  MaskPut=FALSE;
  }

// 4.07: 0x420670
void C4Object::UpdateSolidMask()
  {
  BOOL fPut=FALSE;
  if (Def->SolidMask.Wdt>0)
    if (Con>=FullCon)
      if (!r)
        if (!Contained)
          fPut=TRUE;
  if (fPut)
    {
    RecheckSolidMask();
    PutSolidMask();
    return;
    }
  RemoveSolidMask();
  DestroySolidMask();
  }

// 4.07: 0x4206d0
void C4Object::UpdateFace()
  {
  SetRedraw();

  // Update shape
  UpdateShape();

  // SolidMask
  UpdateSolidMask();

  // Null faces
  TopFace.Surface=NULL;
  BaseFace.Surface=NULL;

  // Incomplete
  if (Con<FullCon)
    {
    // Stretch growth
    if (Def->GrowthType)
      {
      if (!Def->Rotateable || !r)
        {
        RecheckSurface(cBitmap,Def->Shape.Wdt,Def->Shape.Hgt);
        DrawBox(cBitmap,0,0,Def->Shape.Wdt-1,Def->Shape.Hgt-1,0);
        Blit(Def->Bitmap[Color],0,0,Def->Shape.Wdt,Def->Shape.Hgt,
             cBitmap,0,0,Shape.Wdt,Shape.Hgt,FALSE);
        }
      else
        {
        RecheckSurface(cBitmap,Shape.Wdt,Shape.Hgt);
        DrawBox(cBitmap,0,0,Shape.Wdt-1,Shape.Hgt-1,0);
        int iHgt=Def->Shape.Hgt*Con/FullCon;
        int iWdt=Def->Shape.Wdt*Con/FullCon;
        BlitRotate(Def->Bitmap[Color],0,0,Def->Shape.Wdt,Def->Shape.Hgt,
                   cBitmap,(Shape.Wdt-iWdt)/2,(Shape.Hgt-iHgt)/2,iWdt,iHgt,r*100);
        }
      C4Facet::Set(BaseFace,cBitmap,0,0,Shape.Wdt,Shape.Hgt);
      return;
      }
    // Bottom part growth, rotated
    if (Def->Rotateable && r)
      {
      RecheckSurface(cBitmap,Shape.Wdt,Shape.Hgt);
      DrawBox(cBitmap,0,0,Shape.Wdt-1,Shape.Hgt-1,0);
      int iDefHgt=Def->Shape.Hgt;
      int iHgt=Con*iDefHgt/FullCon;
      int iWdt=Def->Shape.Wdt;
      BlitRotate(Def->Bitmap[Color],0,iDefHgt-iHgt,iWdt,iHgt,
                 cBitmap,(Shape.Wdt-iWdt)/2,(Shape.Hgt-iHgt)/2,iWdt,iHgt,r*100);
      C4Facet::Set(BaseFace,cBitmap,0,0,Shape.Wdt,Shape.Hgt);
      return;
      }
    // Bottom part growth
    RecheckSurface(cBitmap,-1,-1);
    C4Facet::Set(BaseFace,Def->Bitmap[Color],0,Def->Shape.Hgt-Shape.Hgt,Def->Shape.Wdt,Shape.Hgt);
    }

  // Complete
  else
    {
    // Rotated
    if (Def->Rotateable && r)
      {
      RecheckSurface(cBitmap,Shape.Wdt,Shape.Hgt);
      DrawBox(cBitmap,0,0,Shape.Wdt-1,Shape.Hgt-1,0);
      int iDefHgt=Def->Shape.Hgt;
      BlitRotate(Def->Bitmap[Color],0,0,Def->Shape.Wdt,iDefHgt,
                 cBitmap,(Shape.Wdt-Def->Shape.Wdt)/2,(Shape.Hgt-iDefHgt)/2,Def->Shape.Wdt,iDefHgt,r*100);
      C4Facet::Set(BaseFace,cBitmap,0,0,Shape.Wdt,Shape.Hgt);
      return;
      }
    // Def face
    RecheckSurface(cBitmap,-1,-1);
    BaseFace=Def->MainFace[Color];
    // Top face
    if (Def->TopFace.Wdt>0)
      C4Facet::Set(TopFace,Def->Bitmap[Color],Def->TopFace.x,Def->TopFace.y,Def->TopFace.Wdt,Def->TopFace.Hgt);
    }

  }

// 4.07: 0x420b90
void C4Object::UpdateMass()
  {
  Mass=Max(Con*Def->Mass/FullCon,1)+Contents.Mass;
  // Update containers
  C4Object *pContainer;
  for (pContainer=Contained; pContainer; pContainer=pContainer->Contained)
    {
    pContainer->Contents.MassCount();
    pContainer->Mass=Max(pContainer->Con*pContainer->Def->Mass/FullCon,1)+pContainer->Contents.Mass;
    }
  }

// 4.07: 0x420c30
void C4Object::ComponentConCutoff()
  {
  // Discard all components exceeding the current con
  for (int cnt=0; cnt<C4IDListSize; cnt++)
    Component.SetCount(cnt,Min(Component.GetCount(cnt),Def->Component.GetCount(cnt)*Con/FullCon));
  }

// 4.07: 0x420c90
void C4Object::ComponentConGain()
  {
  // Raise all components to the current con
  for (int cnt=0; cnt<C4IDListSize; cnt++)
    Component.SetCount(cnt,Max(Component.GetCount(cnt),Def->Component.GetCount(cnt)*Con/FullCon));
  }

// 4.07: 0x420cf0
void C4Object::SetOCF()
  {
  FIXED cspeed=GetSpeed();

  // Update the object's material
  InMat=ObjGBackMat(x,y);

  // OCF_Normal: The OCF is never zero
  OCF=OCF_Normal;
  // OCF_Construct: Can be built outside
  if (Def->Constructable && (Con<FullCon)
   && (r==0) && !OnFire)
    OCF|=OCF_Construct;
  // OCF_Grab: Can be pushed
  if (Def->Pushable && !(Category & C4D_StaticBack))
    OCF|=OCF_Grab;
  // OCF_Carryable: Can be picked up
  if (Def->Carryable)
    OCF|=OCF_Carryable;
  // OCF_OnFire: Is burning
  if (OnFire)
    OCF|=OCF_OnFire;
  // OCF_Inflammable: Is not burning and is inflammable
  else if (Def->ContactIncinerate>0)
    // Is not a dead living
    if (!(Category & C4D_Living) || Alive)
      OCF|=OCF_Inflammable;
  // OCF_FullCon: Is fully completed/grown
  if (Con>=FullCon)
    OCF|=OCF_FullCon;
  // OCF_Chop: Can be chopped
  if (Def->Chopable && (Category & C4D_StaticBack))
    OCF|=OCF_Chop;
  // OCF_Rotate: Can be rotated
  if (Def->Rotateable && (Con>100))
    OCF|=OCF_Rotate;
  // OCF_Exclusive: No action through this, no construction in front of this
  if (Def->Exclusive)
    OCF|=OCF_Exclusive;
  // OCF_Entrance: Can currently be entered/activated
  if ((Def->Entrance.Wdt>0) && (Def->Entrance.Hgt>0))
    if ((OCF & OCF_FullCon) && (r==0))
      OCF|=OCF_Entrance;
  // HitSpeeds
  if (cspeed>=HitSpeed1) OCF|=OCF_HitSpeed1;
  if (cspeed>=HitSpeed2) OCF|=OCF_HitSpeed2;
  if (cspeed>=HitSpeed3) OCF|=OCF_HitSpeed3;
  if (cspeed>=HitSpeed4) OCF|=OCF_HitSpeed4;
  // OCF_Collection
  if ((OCF & OCF_FullCon) && (Def->Collection.Wdt>0) && (Def->Collection.Hgt>0))
    if (!Def->CollectionLimit || !Contents.GetObject())
      if ((Action.Act<=ActIdle) || (!Def->ActMap[Action.Act].Disabled))
        if (NoCollectDelay==0)
          OCF|=OCF_Collection;
  // OCF_Living
  if (Category & C4D_Living)
    OCF|=OCF_Living;
  // OCF_FightReady
  if (OCF & OCF_Living)
    if ((Action.Act<=ActIdle) || (!Def->ActMap[Action.Act].Disabled))
      OCF|=OCF_FightReady;
  // OCF_LineConstruct
  if (OCF & OCF_FullCon)
    if (Def->LineConnect)
      OCF|=OCF_LineConstruct;
  // OCF_Prey
  if (Def->Prey)
    if (Alive)
      OCF|=OCF_Prey;
  // OCF_AttractLightning
  if (Def->AttractLightning)
    OCF|=OCF_AttractLightning;
  }

// 4.07: 0x421020
BOOL C4Object::ExecFire()
  {
  int iMat;
  // Not burning
  if (!OnFire) return FALSE;
  // Fire phase
  FirePhase++; if (FirePhase>=15) FirePhase=0;
  // Living things in a base are extinguished
  if (!iTick5)
    if (Category & C4D_Living)
      if (Contained && ValidPlr(Contained->Base))
        Extinguish();
  // Decay
  if (!Def->NoBurnDecay)
    DoCon(-100);
  // Damage
  if (!iTick10) DoDamage(+2);
  // Energy
  if (!iTick5) DoEnergy(-1);
  // Smoke
  int iSmoke=Shape.Wdt*2/3;
  if (!(iTick255 % Max(iSmoke/2,3)) || (OCF & OCF_HitSpeed2))
    Smoke(x,y,iSmoke);
  // Material interaction
  if (!iTick5)
    {
    iMat=ObjGBackMat(x,y);
    if (ObjMatValid(iMat))
      {
      // Extinguishing material
      if (Game.Material.Map[iMat].Extinguisher)
        {
        Extinguish();
        if (ObjGBackLiquid(x,y))
          SoundEffect("Pshshsh",0,100);
        }
      // Inflame the landscape
      if (!(rand()%3))
        C4Landscape::Incinerate(x,y);
      }
    }
  // Redraw
  SetRedraw();
  return TRUE;
  }

// 4.07: 0x421260 (cObj is the base building)
void C4Object::BuyEnergy(C4Object *cObj)
  {
  if (!cObj) return;
  if (!ValidPlr(cObj->Base)) return;
  C4Player *pPlr=&Game.Players[cObj->Base];
  if (pPlr->Eliminated) return;
  if (pPlr->Wealth<5) return;
  pPlr->DoWealth(-5);
  cObj->DoEnergy(+100);
  }

// 4.07: 0x4212c0
BOOL C4Object::ExecLife()
  {

  // Growth
  if (!iTick35)
    // Growth specified by definition
    if (Def->Growth)
      // Alive livings && trees only
      if ( ((Category & C4D_Living) && Alive)
        || (Category & C4D_StaticBack) )
        // Not burning
        if (!OnFire)
          // Not complete yet
          if (Con<FullCon)
            DoCon(Def->Growth*100);

  // Energy reload in base
  if (!iTick3)
    {
    int transfer;
    if (Alive)
      if (Contained && ValidPlr(Contained->Base))
        if (!Hostile(Owner,Contained->Base))
          if (Energy<GetPhysical()->Energy)
            {
            if (Contained->Energy<=0) BuyEnergy(Contained);
            transfer=Min(Min(2000,Contained->Energy),GetPhysical()->Energy-Energy);
            if (transfer)
              {
              Contained->Energy-=transfer;
              StatusRedraw=1;
              Energy+=transfer;
              }
            }

    // Magic reload
    if (!iTick3)
      if (Alive)
        if (Contained)
          if (!Hostile(Owner,Contained->Owner))
            if (MagicEnergy<GetPhysical()->Magic)
              {
              transfer=Min(Min(2000,Contained->MagicEnergy),GetPhysical()->Magic-MagicEnergy);
              if (transfer)
                {
                Contained->MagicEnergy-=transfer;
                StatusRedraw=1;
                MagicEnergy+=transfer;
                }
              }
    }

  // Breathing
  if (!iTick5)
    if (Alive)
      {
      BOOL fBreathe=FALSE;
      // Supply check
      if (!GetPhysical()->BreatheWater)
        { if (ObjGBackDensity(x,y+Shape.y/2)<C4M_Liquid) fBreathe=TRUE; }
      else
        { if (ObjGBackMat(x,y)==MWater) fBreathe=TRUE; }
      // No breath in containers
      if (Contained) fBreathe=TRUE;
      // Breathe
      if (fBreathe)
        {
        int iBreath=GetPhysical()->Breath-Breath;
        if (iBreath>GetPhysical()->Breath/2)
          Call("DeepBreath");
        Breath+=iBreath;
        }
      // Lack of breath
      else
        {
        if (Breath<=0) DoEnergy(-1);
        else Breath=Max(Breath-2000,0);
        // Bubbles
        BubbleOut(rand()%5-2+x,y+Shape.y/2);
        // Physical training
        if (Info)
          Info->Physical.Breath=Min(Info->Physical.Breath+2,100000);
        }
      }

  // Corrosion energy loss
  if (!iTick10)
    {
    if (Alive)
      if (InMat!=MNone)
        if (Game.Material.Map[InMat].Corrosive)
          if (!GetPhysical()->CorrosionResist)
            DoEnergy(-Game.Material.Map[InMat].Corrosive/15);

    // InMat incineration
    if (!iTick10)
      {
      if (InMat!=MNone)
        if (Game.Material.Map[InMat].Incindiary)
          if (Def->ContactIncinerate)
            Incinerate();

      // 4.07: non-living objects outside a base lose energy
      if (!iTick10)
        if (!(Category & C4D_Living))
          if (!ValidPlr(Base))
            DoEnergy(-1);
      }
    }

  return TRUE;
  }

// 4.07: 0x4217b0 (cObj is the base building)
void C4Object::AutoSellContents(C4Object *cObj)
  {
  C4ObjectLink *cLnk;
  C4Object *pObj,*pThing;
  // Lorries in the base are emptied into it
  for (cLnk=cObj->Contents.First; cLnk && (pObj=cLnk->Obj); cLnk=cLnk->Next)
    if (pObj->Def->id==C4ID_Lorry)
      while ((pThing=pObj->Contents.GetObject()))
        pThing->Enter(cObj);
  // Gold in the contents of contents is sold
  for (cLnk=cObj->Contents.First; cLnk && cLnk->Obj; cLnk=cLnk->Next)
    {
    C4ObjectList *pList=&cLnk->Obj->Contents;
    while ((pThing=pList->Find(C4ID_Gold)))
      {
      pThing->Exit();
      Game.Players[cObj->Base].Sell2Home(pThing);
      }
    }
  // Gold in the base is sold
  while ((pThing=cObj->Contents.Find(C4ID_Gold)))
    {
    pThing->Exit();
    Game.Players[cObj->Base].Sell2Home(pThing);
    }
  }

// 4.07: 0x4218f0
void C4Object::ExecBase()
  {
  C4Object *flag;

  // Capture by a flag
  if (!iTick10)
    if (Def->CanBeBase)
      if (!ValidPlr(Base))
        if ((flag=Contents.Find(C4ID_Flag)))
          if (ValidPlr(flag->Owner) && (flag->Owner!=Base))
            {
            // Attach new flag
            flag->Exit();
            flag->SetActionByName("FlyBase",this);
            // Assign new base
            Base=flag->Owner;
            Owner=flag->Owner;
            C4ObjectList::CloseMenus(&Contents);
            SoundEffect("Trumpet",0,100);
            }

  if (!iTick35)
    {
    // Active base
    if (ValidPlr(Base))
      {
      // Auto sale of contents
      AutoSellContents(this);
      // Lost flag?
      if (!Game.FindObject(C4ID_Flag,0,0,0,0,OCF_All,"FlyBase",this,NULL))
        {
        Base=NO_OWNER;
        C4ObjectList::CloseMenus(&Contents);
        }
      }

    // Structures dig free snow and flying ashes
    if (!iTick35)
      if (Category & C4D_Structure)
        if (!Game.C4S.Realism.StructuresSnowIn)
          if (r==0)
            {
            C4Landscape::DigFreeMat(x+Shape.x,y+Shape.y,Shape.Wdt,Shape.Hgt,MSnow);
            C4Landscape::DigFreeMat(x+Shape.x,y+Shape.y,Shape.Wdt,Shape.Hgt,Game.Material.Get("FlyAshes"));
            }
    }

  }

// 4.07: 0x421ab0 (4.07 only)
void C4Object::ExecMenu()
  {
  if (iTick10) return;
  if (!Menu) return;
  switch (Menu)
    {
    case C4MN_Construction:
      // Contained: keep open
      if (Contained) return;
      break;
    case C4MN_Bridge:
      if (Contained) { CloseMenu(); return; }
      break;
    case C4MN_Take: case C4MN_Buy: case C4MN_Sell:
      // Not in a base and not pushing: close
      if (!Contained)
        if (GetProcedure()!=DFA_PUSH)
          CloseMenu();
      // Update with the container or the pushed object
      if (Contained)
        if (Contained->StatusRedraw)
          StatusRedraw=1;
      if (GetProcedure()==DFA_PUSH)
        if (Action.Target && Action.Target->StatusRedraw)
          StatusRedraw=1;
      return;
    default:
      return;
    }
  // Construction and bridge menus only while walking
  if (GetProcedure()!=DFA_WALK)
    CloseMenu();
  }

// 4.07: 0x421b80
void C4Object::Execute()
  {
  // OCF
  SetOCF();
  // Command
  C4Command::Execute(this);
  // Action
  ExecAction();
  // Movement
  ExecMovement();
  // Fire
  ExecFire();
  // Life
  ExecLife();
  // Base
  ExecBase();
  // Menu
  ExecMenu();
  }

// 4.07: 0x421bc0
BOOL C4Object::At(int ctx, int cty, DWORD &ocf)
  {
  // 4.07: the area reaches up to a height of at least 18 pixels
  int iExtraHgt=Max(18-Shape.Hgt,0);
  if (Status) if (!Contained) if (Def)
    if (OCF & ocf)
      if (Inside(cty-(y+Shape.y-iExtraHgt),0,Shape.Hgt-1+iExtraHgt))
        if (Inside(ctx-(x+Shape.x),0,Shape.Wdt-1))
          {
          // Set ocf return value
          DWORD rocf=OCF;
          // Verify entrance area OCF return
          if (rocf & OCF_Entrance)
            if (!Inside(cty-(y+Def->Entrance.y),0,Def->Entrance.Hgt-1)
             || !Inside(ctx-(x+Def->Entrance.x),0,Def->Entrance.Wdt-1))
              rocf &= (~OCF_Entrance);
          // Verify collection area OCF return
          if (rocf & OCF_Collection)
            if (!Inside(cty-(y+Def->Collection.y),0,Def->Collection.Hgt-1)
             || !Inside(ctx-(x+Def->Collection.x),0,Def->Collection.Wdt-1))
              rocf &= (~OCF_Collection);
          ocf=rocf;
          return TRUE;
          }
  return FALSE;
  }

// 4.07: 0x421d10
void C4Object::AssignDeath()
  {
  C4Object *thing;
  // Alive objects only
  if (!Alive) return;
  // Action
  SetActionByName("Dead");
  // Death script call
  Call("Death");
  // Extinguish, deselect, stop
  Extinguish();
  Select=0;
  ClearCommands(this);
  Alive=0;
  // Info
  if (Info) Info->HasDied=TRUE;
  PlayerUpdateDisplay(Owner);
  // Lose contents
  while ((thing=Contents.GetObject()))
    thing->Exit(thing->x,thing->y);
  // Remove from the owner's crew
  if (ValidPlr(Owner))
    Game.Players[Owner].ClearPointers(this);
  }

// 4.07: 0x421df0
BOOL C4Object::ChangeDef(C4ID idNew)
  {
  // Get new definition
  C4Def *pDef=Game.Defs.ID2Def(idNew);
  if (!pDef) return FALSE;
  // Containment storage
  C4Object *pContainer=Contained;
  // Exit container (no Ejection/Departure)
  // 4.07 bug: Exit() puts the object at 0,0, and removes non-living objects below 75% con
  if (Contained) Exit();
  // Action
  SetAction(ActIdle);
  SetDir(0);
  // Solid mask
  RemoveSolidMask();
  DestroySolidMask();
  // Change def
  Def=pDef;
  // Color by owner
  if (!Def->ColorByOwner) Color=0;
  // Rotation
  if (!Def->Rotateable) { rdir=0; fix_r=0; r=0; }
  // Update
  UpdateMass();
  UpdateFace();
  SetRedraw();
  StatusRedraw=1;
  Unsorted=TRUE;
  // Containment
  if (pContainer) Enter(pContainer);
  return TRUE;
  }

// 4.07: 0x421eb0
BOOL C4Object::Incinerate()
  {
  // Already on fire
  if (OnFire) return FALSE;
  // Dead living don't burn
  if ((Category & C4D_Living) && !Alive) return FALSE;
  // In extinguishing material
  int iMat=ObjGBackMat(x,y);
  if (ObjMatValid(iMat))
    if (Game.Material.Map[iMat].Extinguisher)
      return FALSE;
  // BurnTurnTo
  if (Def->BurnTurnTo!=C4ID_None) ChangeDef(Def->BurnTurnTo);
  // Set fire
  OnFire=1;
  FirePhase=rand()%15;
  // Sounds
  if (Shape.Wdt*Shape.Hgt>500) SoundEffect("Inflame",0,100);
  if (Def->Mass>=100) SoundEffect("Fire",+1,100);
  return TRUE;
  }

// 4.07: 0x421fd0
BOOL C4Object::Extinguish()
  {
  if (!OnFire) return FALSE;
  OnFire=0;
  if (Def->Mass>=100) SoundEffect("Fire",-1,100);
  return TRUE;
  }

// 4.07: 0x422010
void C4Object::DoDamage(int iChange)
  {
  Damage+=iChange;
  Call("Damage");
  }

// 4.07: 0x422040
void C4Object::DoEnergy(int iChange)
  {
  int iLastEnergy=Energy;
  Energy=BoundBy(Energy+iChange*100000/100,0,GetPhysical()->Energy);
  StatusRedraw=1;
  if (Alive)
    if (Energy==0)
      if (iLastEnergy!=0)
        AssignDeath();
  }

// 4.07: 0x4220c0
void C4Object::Blast(int iLevel)
  {
  // Damage
  DoDamage(iLevel);
  // Energy (alive objects)
  if (Alive) DoEnergy(iLevel/-3);
  // Incinerate
  if (Def->BlastIncinerate)
    if (Damage>=Def->BlastIncinerate)
      Incinerate();
  }

// 4.07: 0x422120
void C4Object::DoCon(int iChange)
  {
  int iLastCon=Con;
  int iLastShapeY=Shape.y;
  int iLastShapeHgt=Shape.Hgt;
  int iLastY=y;
  BOOL fWasFull=(Con>=FullCon);

  // Change con
  Con=BoundBy(Con+iChange,0,FullCon);

  // Update OCF
  SetOCF();

  // Mass, face, components (only every 1% or at the limits)
  if ((Con/1000!=iLastCon/1000) || (Con>=FullCon) || (Con==0) || fWasFull)
    {
    UpdateMass();
    // Decay from full con: remove the solid mask
    if (fWasFull && (Con<FullCon)) RemoveSolidMask();
    UpdateFace();
    // Component update
    if (iChange<0) ComponentConCutoff();
    else ComponentConGain();
    // Incomplete objects lose their contents
    if (Con<FullCon)
      {
      C4Object *pObj;
      while ((pObj=Contents.GetObject()))
        {
        if (!Contained) pObj->Exit(pObj->x,pObj->y);
        else pObj->Enter(Contained);
        }
      NeedEnergy=0;
      }
    // Decay from full con: stop action
    if (fWasFull && (Con<FullCon))
      if (!Def->IncompleteActivity)
        SetAction(ActIdle);
    }

  // Shape changed: keep the bottom in place
  if (!r)
    if ((Shape.Hgt!=iLastShapeHgt) || (Shape.y!=iLastShapeY))
      {
      RemoveSolidMask();
      // 4.07?: fix_y is not updated
      y=iLastShapeY+iLastShapeHgt+iLastY-Shape.y-Shape.Hgt;
      PutSolidMask();
      SetRedraw();
      }

  // Completion
  if (!fWasFull && (Con>=FullCon))
    Call("Completion");

  // Removal
  if (Con<=0) AssignRemoval();
  }

// 4.07: 0x422320
void C4Object::DoExperience(int change)
  {
  if (!Info) return;
  Info->Experience=BoundBy(Info->Experience+change,0,100000);
  StatusRedraw=1;
  // Promotion check
  if (Info->Experience<100000)
    if (Info->Experience>=Game.Rank.Experience(Info->Rank+1))
      Promote(Info->Rank+1,FALSE);
  }

// 4.07: 0x422390
BOOL C4Object::Exit(int iX, int iY, int iR, FIXED iXDir, FIXED iYDir, FIXED iRDir)
  {
  // 1. Exit the current container
  if (!Contained) return FALSE;
  Contained->Contents.Remove(this);
  Contained->StatusRedraw=1;
  Contained->UpdateMass();
  Contained->SetOCF();
  // 2. Set new position
  y=iY; x=iX; r=iR;
  fix_y=itofix(y); fix_x=itofix(x); fix_r=itofix(r);
  xdir=iXDir;
  Contained=NULL;
  ydir=iYDir; rdir=iRDir;
  Mobile=1;
  InLiquid=0;
  // Misc updates
  SetRedraw();
  CloseMenu();
  StatusRedraw=1;
  UpdateFace();
  SetOCF();
  // 4.07: non-living objects below 75% con do not survive leaving a container
  if (!(Category & C4D_Living))
    if (Con<75000)
      AssignRemoval();
  return TRUE;
  }

// 4.07: 0x422470
BOOL C4Object::Enter(C4Object *pTarget)
  {
  // 0. Query entrance and collection
  if (!pTarget) return FALSE;
  if (pTarget==this) return FALSE;
  // 1. Exit if contained
  if (Contained) Exit(x,y);
  // 2. Set new container
  StatusRedraw=1;
  SetRedraw();
  CloseMenu();
  SetOCF();
  if (!pTarget->Contents.Add(this)) return FALSE;
  Contained=pTarget;
  // 3. Update face, mass, container
  UpdateFace();
  Contained->UpdateMass();
  Contained->StatusRedraw=1;
  Contained->SetOCF();
  return TRUE;
  }

// 4.07: 0x422520
void C4Object::Fling(FIXED txdir, FIXED tydir)
  {
  if (!ObjectActionTumble(this,(txdir<0),txdir,tydir))
    ObjectActionJump(this,txdir,tydir);
  }

// 4.07: 0x422560
BOOL C4Object::ActivateEntrance(int by_plr)
  {
  // Hostile: no entrance to base
  if (Hostile(by_plr,Base))
    {
    if (Game.Config.AnnounceNoEntrance)
      if (ValidPlr(Owner))
        {
        sprintf(OSTR,LoadResStr(0x401),Game.Players[Owner].Name);
        GameMsgObject(OSTR,this,6);
        return FALSE;
        }
    return FALSE;
    }
  // Try entrance activation
  if (OCF & OCF_Entrance)
    if (Call("ActivateEntrance"))
      return TRUE;
  // Failure
  if (Game.Config.AnnounceNoEntrance)
    if (ValidPlr(by_plr))
      GameMsgObject(LoadResStr(0x3f1),this,6);
  return FALSE;
  }

// 4.07: 0x422650
void C4Object::Explode(int iLevel)
  {
  C4Object *pContainer=Contained;
  AssignRemoval();
  Explosion(x,y,iLevel,pContainer);
  }

// 4.07: 0x422680
BOOL C4Object::Build(int iLevel, C4ObjectList *pBuilderContents)
  {
  int cnt;
  BOOL fNeedMaterial=FALSE;
  C4Object *pMaterial;
  char szCount[12];

  // Invalid or complete: no build
  if (!Status || !Def || (Con>=FullCon)) return FALSE;

  // Material check (structures need material only in a realistic scenario)
  if (Game.C4S.Realism.ConstructionNeedsMaterial || !(Category & C4D_Structure))
    {
    // Grab needed material from the builder
    for (cnt=0; cnt<C4IDListSize; cnt++)
      if (Component.GetCount(cnt)<Def->Component.GetCount(cnt))
        if ((pMaterial=pBuilderContents->Find(Def->Component.GetID(cnt))))
          if (!pMaterial->OnFire && (pMaterial->OCF & OCF_FullCon))
            {
            Component.SetCount(cnt,Component.GetCount(cnt)+1);
            pMaterial->Contained->StatusRedraw=1;
            pBuilderContents->Remove(pMaterial);
            pMaterial->AssignRemoval();
            }
    // Enough material for the next step?
    for (cnt=0; cnt<C4IDListSize; cnt++)
      if (Def->Component.GetID(cnt) && Def->Component.GetCount(cnt))
        if (Component.GetCount(cnt)*100/Def->Component.GetCount(cnt)<Con*100/FullCon)
          fNeedMaterial=TRUE;
    }

  // Material missing: message
  if (fNeedMaterial)
    {
    sprintf(OSTR,LoadResStr(1000),Def->Name);
    for (cnt=0; cnt<C4IDListSize; cnt++)
      if (Def->Component.GetID(cnt) && Def->Component.GetCount(cnt))
        if (Component.GetCount(cnt)<Def->Component.GetCount(cnt))
          {
          SAppend("|",OSTR);
          sprintf(szCount,"%dx ",Def->Component.GetCount(cnt)-Component.GetCount(cnt));
          SAppend(szCount,OSTR);
          C4Def *pCompDef=Game.Defs.ID2Def(Def->Component.GetID(cnt));
          if (!pCompDef)
            {
            // Undefined component: error message only
            GetC4IdText(Def->Component.GetID(cnt),szCount);
            sprintf(OSTR,LoadResStr(0x3e9),szCount);
            break;
            }
          SAppend(pCompDef->Name,OSTR);
          }
    GameMsgObject(OSTR,this,6);
    return FALSE;
    }

  // Do con
  DoCon(iLevel*15000/Def->Mass);
  // TurnTo
  if (Def->BuildTurnTo!=C4ID_None) ChangeDef(Def->BuildTurnTo);
  // Repair
  Damage=0;
  return TRUE;
  }

// 4.07: 0x4229b0
BOOL C4Object::Chop()
  {
  // Valid check
  if (!Status || !Def || Contained || !(OCF & OCF_Chop))
    return FALSE;
  // Chop
  if (!iTick10) DoDamage(+10);
  return TRUE;
  }

// 4.07: 0x4229f0
BOOL C4Object::Push(FIXED txdir, FIXED dforce, BOOL fStraighten)
  {
  // Valid check
  if (!Status || !Def || Contained || !(OCF & OCF_Grab)) return FALSE;
  // Grabbing okay, no pushing
  if (Def->Pushable==2) return TRUE;
  // Mobilization check (pre-mobilization zeroes)
  if (!Mobile) { xdir=ydir=0; fix_x=itofix(x); fix_y=itofix(y); }
  // General pushing force vs. object mass
  if (Game.C4S.Realism.MassAffectsPushing)
    dforce=ftofix((double)dforce*0.00152587890625/(double)Mass);
  // Set dir
  if (xdir<0) SetDir(DIR_Left);
  if (xdir>0) SetDir(DIR_Right);
  // Work towards txdir
  if (Abs(xdir-txdir)<=dforce) // Close-enough-set
    { xdir=txdir; }
  else // Work towards
    {
    if (xdir<txdir) xdir+=dforce;
    if (xdir>txdir) xdir-=dforce;
    }
  // Straighten
  if (fStraighten)
    {
    if (Inside(r,-10,+10))
      rdir=0;
    else if (r<=0)
      { if (rdir<+GravAccel) rdir+=dforce; }
    else
      { if (rdir>-GravAccel) rdir-=dforce; }
    }

  // Mobilization check
  if (xdir || ydir || rdir) Mobile=1;

  // Stuck check
  if (!iTick35) if (txdir) if (!Def->NoHorizontalMove)
    if (ContactCheck(x,y)) // Resets t_contact
      {
      if (Game.Config.AnnounceStuck)
        {
        sprintf(OSTR,LoadResStr(0x3ea),GetName());
        GameMsgObject(OSTR,this,6);
        }
      Call("Stuck");
      }

  return TRUE;
  }

// 4.07: 0x422c20
BOOL C4Object::Lift(FIXED tydir, FIXED dforce)
  {
  // Valid check
  if (!Status || !Def || Contained) return FALSE;
  // Mobilization check
  if (!Mobile)
    { xdir=ydir=0; fix_x=itofix(x); fix_y=itofix(y); Mobile=1; }
  // General pushing force vs. object mass
  dforce=ftofix((double)dforce*0.00152587890625/(double)Mass);
  // If close enough, set tydir
  if (Abs(tydir-ydir)<=Abs(dforce))
    ydir=tydir;
  else // Work towards tydir
    {
    if (ydir<tydir) ydir+=dforce;
    if (ydir>tydir) ydir-=dforce;
    }
  // Stuck check
  if (tydir!=-GravAccel)
    if (ContactCheck(x,y)) // Resets t_contact
      {
      if (Game.Config.AnnounceStuck)
        {
        sprintf(OSTR,LoadResStr(0x3ea),GetName());
        GameMsgObject(OSTR,this,6);
        }
      Call("Stuck");
      }
  return TRUE;
  }

// 4.07: 0x422da0
C4Object* C4Object::CreateContents(C4ID n_id)
  {
  C4Object *nobj;
  // 4.07: created at 50,50
  if (!(nobj=Game.CreateObject(n_id,Owner,50,50,0,0,0,0))) return NULL;
  if (!nobj->Enter(this)) { nobj->AssignRemoval(); return NULL; }
  return nobj;
  }

// 4.07: 0x422df0
BOOL C4Object::CreateContentsByList(C4IDList &idlist)
  {
  int cnt,cnt2;
  for (cnt=0; cnt<C4IDListSize; cnt++)
    if (idlist.GetID(cnt))
      for (cnt2=0; cnt2<idlist.GetCount(cnt); cnt2++)
        if (!CreateContents(idlist.GetID(cnt)))
          return FALSE;
  return TRUE;
  }

// 4.07: 0x422e60
BOOL C4Object::ActivateMenu(int iMenu, int iMenuSelect, int iMenuData)
  {
  if (!Inside(iMenu,C4MN_None,C4MN_Max)) return FALSE;
  Menu=iMenu;
  MenuData=iMenuData;
  MenuSelect=iMenuSelect;
  PlayerUpdateDisplay(Owner);
  return TRUE;
  }

// 4.07: 0x422ea0
void C4Object::CloseMenu()
  {
  ActivateMenu(C4MN_None);
  }

// 4.07: 0x422eb0
BYTE C4Object::GetArea(int &aX, int &aY, int &aWdt, int &aHgt)
  {
  if (!Status || !Def) return 0;
  aX=Shape.x+x; aY=Shape.y+y;
  aWdt=Shape.Wdt; aHgt=Shape.Hgt;
  return 1;
  }

// 4.07: 0x422f00
BYTE C4Object::GetEntranceArea(int &aX, int &aY, int &aWdt, int &aHgt)
  {
  if (!Status || !Def) return 0;
  // Return actual entrance
  if (OCF & OCF_Entrance)
    {
    aX=x+Def->Entrance.x;
    aY=y+Def->Entrance.y;
    aWdt=Def->Entrance.Wdt;
    aHgt=Def->Entrance.Hgt;
    }
  // Return object center
  else
    {
    aX=x; aY=y;
    aWdt=0; aHgt=0;
    }
  return 1;
  }

// 4.07: 0x422fa0
FIXED C4Object::GetSpeed()
  {
  FIXED cobjspd=0;
  if (xdir<0) cobjspd-=xdir; else cobjspd+=xdir;
  if (ydir<0) cobjspd-=ydir; else cobjspd+=ydir;
  return cobjspd;
  }

// 4.07: 0x422fc0
const char *C4Object::GetName()
  {
  if (Info) return Info->Name;
  return Def->Name;
  }

// 4.07: 0x422fd0
int C4Object::GetValue()
  {
  int iValue=Def->Value;
  // Filled barrels: value by the fill level
  if ((Def->id==C4Id("WBRL")) || (Def->id==C4Id("ABRL")) || (Def->id==C4Id("OBRL")))
    {
    C4Def *pEmptyDef=Game.Defs.ID2Def(C4Id("BARL"));
    // 4.07?: the fill level is read from Action.ComDir (C4Object+0x5c), as in ObjectFindFillBarrel
    if (pEmptyDef)
      iValue=(Def->Value-pEmptyDef->Value)*Action.ComDir/200+pEmptyDef->Value;
    }
  // Con
  iValue=Con*iValue/FullCon;
  // Dead livings are worthless
  if ((Category & C4D_Living) && !Alive) iValue=0;
  return iValue;
  }

// 4.07: 0x4230a0
C4PhysicalInfo* C4Object::GetPhysical()
  {
  if (Info) return &(Info->Physical);
  return &(Def->Physical);
  }

// 4.07: 0x4230c0
BOOL C4Object::Promote(int torank, BOOL exception)
  {
  if (!Info) return FALSE;
  // Rank name
  if (!Game.Rank.Name(torank)) return FALSE;
  // Promote
  Info->Promote(torank,Game.Rank);
  // Message
  sprintf(OSTR,LoadResStr(exception ? 0x405 : 0x400),Info->Name);
  GameMsgObject(OSTR,this,0x0d);
  SoundEffect("Trumpet",0,100);
  return TRUE;
  }

// 4.07: 0x423160
void C4Object::ClearPointers(C4Object *pObj)
  {
  // Container
  if (Contained==pObj) Contained=NULL;
  // Contents
  while (Contents.Remove(pObj)) StatusRedraw=1;
  // Action targets
  if (Action.Target==pObj) Action.Target=NULL;
  if (Action.Target2==pObj) Action.Target2=NULL;
  // Commands
  for (C4Command *cCom=Command; cCom; cCom=cCom->Next)
    if (cCom->Target==pObj) cCom->Target=NULL;
  }
