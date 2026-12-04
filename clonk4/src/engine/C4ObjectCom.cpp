/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Lots of handler functions for object action */

/* 4.07: the message texts come from the language DLL by number
   (LoadResStr); the German text of the 1998 build is given next to each
   number. Messages appear in color 6, construction check messages in 10. */

#include <C4Include.h>

// 4.07: the categories of the get, sell and activate menus (GetListID)
const DWORD C4D_ListCategory = C4D_StaticBack | C4D_Structure | C4D_Vehicle | C4D_Object | C4D_TradeLiving; // 0x10017

// Line types (C4Def::Line) and line connections (C4Def::LineConnect)
const int C4D_Line_Power  = 1,
          C4D_Line_Source = 2,
          C4D_Line_Drain  = 3;

const DWORD C4D_Power_Input    =  1,
            C4D_Power_Output   =  2,
            C4D_Liquid_Input   =  4,
            C4D_Liquid_Output  =  8,
            C4D_Power_Consumer = 32,
            C4D_Liquid_Pump    = 64;

const DWORD C4D_Grab_Put = 1,
            C4D_Grab_Get = 2;

const int CornerRange = 7;

//--------------------------------- Actions ---------------------------------------------

// 4.07: 0x4231e0
BOOL ObjectActionWalk(C4Object *cObj)
  {
  if (!cObj->SetActionByName("Walk")) return FALSE;
  cObj->xdir=cObj->ydir=0;
  return TRUE;
  }

// 4.07: 0x423210
BOOL ObjectActionStand(C4Object *cObj)
  {
  cObj->Action.ComDir=COMD_Stop;
  if (!ObjectActionWalk(cObj)) return FALSE;
  return TRUE;
  }

// 4.07: 0x423230
void ObjectActionJump(C4Object *cObj, FIXED xdir, FIXED ydir)
  {
  if (!cObj->SetActionByName("Jump")) return;
  cObj->xdir=xdir; cObj->ydir=ydir;
  cObj->Mobile=1;
  }

// 4.07: 0x423270
void ObjectActionDive(C4Object *cObj, FIXED xdir, FIXED ydir)
  {
  if (!cObj->SetActionByName("Dive")) return;
  cObj->xdir=xdir; cObj->ydir=ydir;
  cObj->Mobile=1;
  }

// 4.07: 0x4232b0
BOOL ObjectActionTumble(C4Object *cObj, int dir, FIXED xdir, FIXED ydir)
  {
  if (!cObj->SetActionByName("Tumble")) return FALSE;
  cObj->SetDir(dir);
  cObj->xdir=xdir; cObj->ydir=ydir;
  return TRUE;
  }

// 4.07: 0x4232f0
BOOL ObjectActionGetPunched(C4Object *cObj, FIXED xdir, FIXED ydir)
  {
  if (!cObj->SetActionByName("GetPunched")) return FALSE;
  cObj->xdir=xdir; cObj->ydir=ydir;
  return TRUE;
  }

// 4.07: 0x423320
BOOL ObjectActionKneel(C4Object *cObj)
  {
  if (!cObj->SetActionByName("KneelDown")) return FALSE;
  cObj->xdir=cObj->ydir=0;
  return TRUE;
  }

// 4.07: 0x423350
BOOL ObjectActionFlat(C4Object *cObj, int dir)
  {
  if (!cObj->SetActionByName("FlatUp")) return FALSE;
  cObj->xdir=cObj->ydir=0;
  cObj->SetDir(dir);
  return TRUE;
  }

// 4.07: 0x423390
BOOL ObjectActionScale(C4Object *cObj, int dir, int comdir)
  {
  if (!cObj->SetActionByName("Scale")) return FALSE;
  cObj->xdir=cObj->ydir=0;
  cObj->SetDir(dir);
  cObj->Action.ComDir=comdir;
  return TRUE;
  }

// 4.07: 0x4233e0
BOOL ObjectActionHangle(C4Object *cObj, int dir, int comdir)
  {
  if (!cObj->SetActionByName("Hangle")) return FALSE;
  cObj->xdir=cObj->ydir=0;
  cObj->SetDir(dir);
  cObj->Action.ComDir=comdir;
  return TRUE;
  }

// 4.07: 0x423430
BOOL ObjectActionThrow(C4Object *cObj)
  {
  // Force and direction
  FIXED pthrow=ftofix((double)cObj->GetPhysical()->Throw*4e-05);
  // First from contents
  C4Object *pThing=cObj->Contents.GetObject();
  // Nothing to throw
  if (!pThing) return FALSE;
  // Set action
  if (!cObj->SetActionByName("Throw")) return FALSE;
  int iDir=1; if (cObj->Action.Dir==DIR_Left) iDir=-1;
  // Exit object
  pThing->Exit(cObj->x,
               cObj->y+cObj->Shape.y-1,
               rand()%360,
               pthrow*iDir,-pthrow,pthrow*iDir);
  return TRUE;
  }

// 4.07: 0x423520
BOOL ObjectActionDig(C4Object *cObj, int iComDir)
  {
  if (!cObj->SetActionByName("Dig")) return FALSE;
  cObj->Action.Data=0; // Material Dig2Object request
  cObj->Action.ComDir=iComDir;
  return TRUE;
  }

// 4.07: 0x423550
BOOL ObjectActionBridge(C4Object *cObj, int iComDir)
  {
  // Bridge material from contents
  C4Object *pMaterial;
  if (!(pMaterial=cObj->Contents.Find(C4ID_Loam)))
    if (!(pMaterial=cObj->Contents.Find(C4ID_Metal)))
      return FALSE;
  // Set action
  if (!cObj->SetActionByName("Bridge")) return FALSE;
  cObj->Action.Data=MNone;
  cObj->Action.ComDir=iComDir;
  // Metal bridges are granite, loam bridges earth
  if (pMaterial->Def->id==C4ID_Metal) cObj->Action.Data=MGranite;
  else if (pMaterial->Def->id==C4ID_Loam) cObj->Action.Data=MEarth;
  // Use up the material
  // 4.07?: the object is only taken out of the contents list; its Contained
  // pointer stays and it is not removed from the game.
  cObj->Contents.Remove(pMaterial);
  return TRUE;
  }

// 4.07: 0x423600
BOOL ObjectActionBuild(C4Object *cObj, C4Object *pTarget)
  {
  return cObj->SetActionByName("Build",pTarget);
  }

// 4.07: 0x423620
BOOL ObjectActionPush(C4Object *cObj, C4Object *pTarget)
  {
  return cObj->SetActionByName("Push",pTarget);
  }

// 4.07: 0x423640
BOOL ObjectActionFight(C4Object *cObj, C4Object *pTarget)
  {
  return cObj->SetActionByName("Fight",pTarget);
  }

// 4.07: 0x423660
BOOL ObjectActionChop(C4Object *cObj, C4Object *pTarget)
  {
  return cObj->SetActionByName("Chop",pTarget);
  }

// 4.07: 0x423680
BOOL CornerScaleOkay(C4Object *cObj, int iRange)
  {
  int ctx,cty;
  cty=cObj->y-iRange;
  if (cObj->Action.Dir==DIR_Left) ctx=cObj->x-iRange;
  else ctx=cObj->x+iRange;
  cObj->ContactCheck(ctx,cty); // (resets VtxContact & t_contact)
  if (!(cObj->t_contact & CNAT_Top))
    if (!(cObj->t_contact & CNAT_Left))
      if (!(cObj->t_contact & CNAT_Right))
        return TRUE;
  return FALSE;
  }

// 4.07: 0x4236c0
BOOL ObjectActionCornerScale(C4Object *cObj)
  {
  int iRange;
  // Scaling: check range max to min
  if (cObj->GetProcedure()==DFA_SCALE)
    {
    iRange=CornerRange;
    while (!CornerScaleOkay(cObj,iRange))
      { iRange--; if (iRange<1) return FALSE; }
    }
  // Swimming: check range min to max
  else
    {
    iRange=2;
    while (!CornerScaleOkay(cObj,iRange))
      { iRange++; if (iRange>CornerRange) return FALSE; }
    }
  // Do corner scale
  cObj->SetActionByName("KneelUp");
  cObj->xdir=cObj->ydir=0;
  if (cObj->Action.Dir==DIR_Left) cObj->Action.ComDir=COMD_Left; else cObj->Action.ComDir=COMD_Right;
  if (cObj->Action.Dir==DIR_Left) cObj->fix_x-=itofix(iRange);
  else cObj->fix_x+=itofix(iRange);
  cObj->fix_y-=itofix(iRange);
  cObj->x=fixtoi(cObj->fix_x); cObj->y=fixtoi(cObj->fix_y);
  return TRUE;
  }

//--------------------------------- Commands --------------------------------------------

// 4.07: 0x4237b0
BOOL ObjectComMovement(C4Object *cObj, int iComDir)
  {
  cObj->Action.ComDir=iComDir;
  PlayerObjectCommand(cObj->Owner,C4CMD_Follow,cObj,0,0);
  return TRUE;
  }

// 4.07: 0x4237e0
void ObjectComStop(C4Object *cObj)
  {
  // Cease current action
  cObj->SetActionByName("Idle");
  // Action walk if possible
  ObjectActionStand(cObj);
  }

// 4.07: 0x423800
BOOL ObjectComGrab(C4Object *cObj, C4Object *pTarget)
  {
  if (!pTarget) return FALSE;
  if (cObj->GetProcedure()!=DFA_WALK) return FALSE;
  if (!ObjectActionPush(cObj,pTarget)) return FALSE;
  cObj->Call("Grab");
  return TRUE;
  }

// 4.07: 0x423860
BOOL ObjectComUnGrab(C4Object *cObj)
  {
  // Only if pushing, -> stand
  if (cObj->GetProcedure()==DFA_PUSH)
    if (ObjectActionStand(cObj))
      {
      cObj->CloseMenu();
      cObj->Call("Grab");
      // Special: UnGrab command clears LastComDownDouble,
      // so a quick throw after ungrab does not lead to a drop
      if (ValidPlr(cObj->Owner))
        Game.Players[cObj->Owner].LastComDownDouble=0;
      return TRUE;
      }
  return FALSE;
  }

// 4.07: 0x4238e0
void ObjectComJump(C4Object *cObj) // by ObjectComUp, C4Command::Exit, C4Command::Jump
  {
  // 4.07: no DFA_WALK check
  // Calculate direction & forces
  FIXED TXDir=0;
  C4PhysicalInfo *pPhysical=cObj->GetPhysical();
  FIXED iPhysicalWalk = ftofix((double)pPhysical->Walk*2.8e-05);
  FIXED iPhysicalJump = ftofix((double)pPhysical->Jump*0.0001);
  if (cObj->Action.ComDir==COMD_Left)  TXDir=-iPhysicalWalk;
  if (cObj->Action.ComDir==COMD_Right) TXDir=+iPhysicalWalk;
  if (cObj->Action.ComDir==COMD_Stop)
    {
    if (cObj->Action.Dir==DIR_Left)  TXDir=-iPhysicalWalk;
    if (cObj->Action.Dir==DIR_Right) TXDir=+iPhysicalWalk;
    }
  // Try dive
  if (SimFlightHitsLiquid(cObj->fix_x,cObj->fix_y,TXDir,-iPhysicalJump))
    { ObjectActionDive(cObj,TXDir,-iPhysicalJump); return; }
  // Regular jump
  ObjectActionJump(cObj,TXDir,-iPhysicalJump);
  }

// 4.07: 0x423a20
void ObjectComLetGo(C4Object *cObj, int xdirf)
  { // by ACTSCALE, ACTHANGLE or C4Command::MoveTo
  ObjectActionJump(cObj,itofix(xdirf),0);
  }

// 4.07: 0x423a40
BOOL ObjectComEnter(C4Object *cObj) // by pusher
  {
  if (!cObj) return FALSE;
  // Check object entrance, try command enter
  C4Object *pTarget;
  DWORD ocf=OCF_Entrance;
  if ((pTarget=Game.AtObject(cObj->x,cObj->y,ocf,cObj)))
    if (ocf & OCF_Entrance)
      { C4Object::SetCommand(cObj,C4CMD_Enter,pTarget); return TRUE; }
  return FALSE;
  }

// 4.07: 0x423aa0
BOOL ObjectComUp(C4Object *cObj) // by DFA_WALK
  {
  if (!cObj) return FALSE;
  // Check object entrance, try command enter
  C4Object *pTarget;
  DWORD ocf=OCF_Entrance;
  if ((pTarget=Game.AtObject(cObj->x,cObj->y,ocf,cObj)))
    if (ocf & OCF_Entrance)
      return PlayerObjectCommand(cObj->Owner,C4CMD_Enter,pTarget,0,0);
  // Try jump (4.07: no DFA_WALK check)
  return PlayerObjectCommand(cObj->Owner,C4CMD_Jump,NULL,0,0);
  }

// 4.07: 0x423b10
BOOL ObjectComDig(C4Object *cObj) // by DFA_WALK
  {
  int iComDir;
  C4PhysicalInfo *phys=cObj->GetPhysical();
  iComDir=COMD_DownLeft; if (cObj->Action.Dir==DIR_Right) iComDir=COMD_DownRight;
  if (!phys->CanDig || !ObjectActionDig(cObj,iComDir))
    {
    sprintf(OSTR,LoadResStr(1010),cObj->GetName()); // "%s kann|nicht graben."
    GameMsgObject(OSTR,cObj,6);
    return FALSE;
    }
  return TRUE;
  }

// 4.07: 0x423b90
BOOL ObjectComBuildInContainer(C4Object *pContainer, C4ID id)
  {
  C4ObjectLink *clnk; C4Object *pObj=NULL;
  // Unfinished object of that type in the container
  for (clnk=pContainer->Contents.First; clnk && (pObj=clnk->Obj); clnk=clnk->Next)
    {
    if ((pObj->Def->id==id) && (pObj->Con<FullCon)) break;
    pObj=NULL;
    }
  // None: create a new one inside
  if (!pObj)
    {
    if (!(pObj=Game.CreateObjectConstruction(id,pContainer->Owner,0,0,1,FALSE))) return FALSE;
    pObj->Enter(pContainer);
    }
  // The container builds it
  C4Object::SetCommand(pContainer,C4CMD_Build,pObj);
  return TRUE;
  }

// 4.07: 0x423c20
BOOL ObjectComConstruct(C4Object *cObj, int iIndex, DWORD dwCategory)
  {
  C4ID id; C4Object *pKit;
  if (!cObj) return FALSE;
  if (!ValidPlr(cObj->Owner)) return FALSE;
  // Construction plan from the player's knowledge
  if (!(id=Game.Players[cObj->Owner].Knowledge.GetID(Game.Defs,dwCategory,iIndex))) return FALSE;
  // Contained: the container builds it
  if (cObj->Contained) return ObjectComBuildInContainer(cObj->Contained,id);
  // Needs a construction kit
  if (!(pKit=cObj->Contents.Find(C4ID_Conkit))) return FALSE;
  // Create the construction site
  if (!CreateConstructionSite(cObj->x,cObj->y+10,id,cObj->Owner)) return FALSE;
  // Use up the kit
  cObj->Contents.Remove(pKit);
  pKit->AssignRemoval();
  return TRUE;
  }

// 4.07: 0x423d00
C4Object *CreateLine(C4ID idType, int iOwner, C4Object *pFrom, C4Object *pTo)
  {
  C4Object *pLine;
  if (!pFrom || !pTo) return NULL;
  if (!(pLine=Game.CreateObject(idType,iOwner,0,0,0,0,0,0))) return NULL;
  pLine->Shape.VtxNum=2;
  pLine->Shape.VtxX[0]=pFrom->x;
  pLine->Shape.VtxY[0]=pFrom->y+pFrom->Shape.Hgt/4;
  pLine->Shape.VtxX[1]=pTo->x;
  pLine->Shape.VtxY[1]=pTo->y+pTo->Shape.Hgt/4;
  pLine->Action.Target=pFrom;
  pLine->Action.Target2=pTo;
  return pLine;
  }

// 4.07: 0x423da0
BOOL ObjectComLineConstruction(C4Object *cObj)
  {
  C4Object *linekit,*tstruct,*cline;
  DWORD ocf;

  ObjectActionStand(cObj);

  // Check physical
  if (!cObj->GetPhysical()->CanConstruct)
    {
    sprintf(OSTR,LoadResStr(1030),cObj->GetName()); // "%s kann|keine Leitungen verlegen."
    GameMsgObject(OSTR,cObj,6); return FALSE;
    }

  // - - - - - - - - - - - - - - - - - - Line pickup - - - - - - - - - - - - - - - - -

  // Check for linekit
  if (!(linekit=cObj->Contents.Find(C4ID_Linekit)))
    {
    // Check for collection limit
    if (cObj->Def->CollectionLimit && cObj->Contents.GetObject()) return FALSE;
    // Check line pickup
    ocf=OCF_LineConstruct;
    tstruct=Game.AtObject(cObj->x,cObj->y,ocf,NULL);
    if (!tstruct || !(ocf & OCF_LineConstruct)) return FALSE;
    if (!(cline=Game.FindObject(C4ID_None,0,0,0,0,OCF_All,"Connect",tstruct,NULL))) return FALSE;
    // Check line connected to linekit at other end
    if ( (cline->Action.Target && (cline->Action.Target->Def->id==C4ID_Linekit))
      || (cline->Action.Target2 && (cline->Action.Target2->Def->id==C4ID_Linekit)) )
      {
      SoundEffect("Error",0,100);
      sprintf(OSTR,LoadResStr(1039),cline->GetName()); // "%s wird bereits|am anderen Ende verlegt."
      GameMsgObject(OSTR,cObj,6); return FALSE;
      }
    // Pick up line and new linekit
    if (!(linekit=Game.CreateObject(C4ID_Linekit,cline->Owner,50,50,0,0,0,0))) return FALSE;
    linekit->Enter(cObj); cObj->SetOCF();
    SoundEffect("Connect",0,100);
    if (cline->Action.Target==tstruct) cline->Action.Target=linekit;
    if (cline->Action.Target2==tstruct) cline->Action.Target2=linekit;

    sprintf(OSTR,LoadResStr(1037),cline->GetName(),tstruct->GetName()); // "%s von|%s getrennt."
    GameMsgObject(OSTR,tstruct,6);

    return TRUE;
    }

  // - - - - - - - - - -  - - - - - Active construction - - - - - - - - - - - - - - - - -

  // Active line construction
  if ((cline=Game.FindObject(C4ID_None,0,0,0,0,OCF_All,"Connect",linekit,NULL)))
    {

    // Check for structure connection
    ocf=OCF_LineConstruct;
    tstruct=Game.AtObject(cObj->x,cObj->y,ocf,NULL);
    // No structure
    if (!tstruct || !(ocf & OCF_LineConstruct))
      {
      // No connect
      SoundEffect("Error",0,100);
      sprintf(OSTR,LoadResStr(1033)); // "Verbindung hier|nicht möglich."
      GameMsgObject(OSTR,cObj,6); return FALSE;
      }

    // Check short circuit -> removal
    if ((cline->Action.Target==tstruct)
     || (cline->Action.Target2==tstruct))
      {
      SoundEffect("Connect",0,100);
      sprintf(OSTR,LoadResStr(1038),cline->GetName()); // "%s abgenommen."
      cline->AssignRemoval();
      GameMsgObject(OSTR,tstruct,6);
      return TRUE;
      }

    // Check for correct connection type
    BOOL connect_okay=FALSE;
    switch (cline->Def->Line)
      {
      case C4D_Line_Power:
        if (tstruct->Def->LineConnect & C4D_Power_Input) connect_okay=TRUE;
        if (tstruct->Def->LineConnect & C4D_Power_Output) connect_okay=TRUE;
        break;
      case C4D_Line_Source:
        if (tstruct->Def->LineConnect & C4D_Liquid_Output) connect_okay=TRUE; break;
      case C4D_Line_Drain:
        if (tstruct->Def->LineConnect & C4D_Liquid_Input) connect_okay=TRUE; break;
      default: return FALSE; // Undefined line type
      }
    if (!connect_okay)
      {
      SoundEffect("Error",0,100);
      sprintf(OSTR,LoadResStr(1034),cline->GetName(),tstruct->GetName()); // "%s kann nicht an|%s angeschlossen werden."
      GameMsgObject(OSTR,tstruct,6); return FALSE;
      }

    // Connect line to structure
    SoundEffect("Connect",0,100);
    if (cline->Action.Target==linekit) cline->Action.Target=tstruct;
    if (cline->Action.Target2==linekit) cline->Action.Target2=tstruct;
    linekit->Exit();
    linekit->AssignRemoval();

    sprintf(OSTR,LoadResStr(1035),cline->GetName(),tstruct->GetName()); // "%s an|%s angeschlossen"
    GameMsgObject(OSTR,tstruct,6);

    return TRUE;
    }

  // - - - - - - - - - - - - - - - - New line - - - - - - - - - - - - - - - - - - - - -

  // Check for new structure connection
  ocf=OCF_LineConstruct;
  tstruct=Game.AtObject(cObj->x,cObj->y,ocf,NULL);
  if (tstruct && (ocf & OCF_LineConstruct))
    {
    // Determine new line type
    C4ID linetype=C4ID_None;
    // Check source pipe
    if (linetype==C4ID_None)
      if (tstruct->Def->LineConnect & C4D_Liquid_Pump)
        if (!Game.FindObject(C4ID_SourcePipe,0,0,0,0,OCF_All,"Connect",tstruct,NULL))
          linetype = C4ID_SourcePipe;
    // Check drain pipe
    if (linetype==C4ID_None)
      if (tstruct->Def->LineConnect & C4D_Liquid_Output)
        if (!Game.FindObject(C4ID_DrainPipe,0,0,0,0,OCF_All,"Connect",tstruct,NULL))
          linetype = C4ID_DrainPipe;
    // Check power
    if (linetype==C4ID_None)
      if (tstruct->Def->LineConnect & C4D_Power_Output)
        linetype = C4ID_PowerLine;
    if (linetype!=C4ID_None)
      {
      // Create new line
      C4Object *newline=CreateLine(linetype,cObj->Owner,tstruct,linekit);
      if (!newline) return FALSE;
      SoundEffect("Connect",0,100);
      sprintf(OSTR,LoadResStr(1032),newline->GetName()); // "Konstruktion|%s."
      GameMsgObject(OSTR,tstruct,6);
      return TRUE;
      }
    }

  // No good
  SoundEffect("Error",0,100);
  sprintf(OSTR,LoadResStr(1031)); // "Neue Leitung hier|nicht möglich." (4.07: with a stray argument)
  GameMsgObject(OSTR,cObj,6); return FALSE;
  }

// 4.07: 0x424290
void ObjectComDigDouble(C4Object *cObj) // "Activation" by DFA_WALK, DFA_DIG, DFA_SWIM
  {
  C4Object *pTarget; C4ObjectLink *clnk; C4Object *pObj;
  DWORD ocf;
  C4PhysicalInfo *phys=cObj->GetPhysical();

  // Contents activation (4.07: any contents object)
  for (clnk=cObj->Contents.First; clnk && (pObj=clnk->Obj); clnk=clnk->Next)
    if (pObj->Status)
      if (pObj->Call("Activate",(C4Value)cObj))
        return;

  // Loam or metal: bridge menu
  if ((cObj->Contents.Find(C4ID_Loam) || cObj->Contents.Find(C4ID_Metal))
    && (cObj->GetProcedure()!=DFA_SWIM))
    {
    if (!phys->CanDig)
      {
      sprintf(OSTR,LoadResStr(1027),cObj->GetName()); // "%s kann|keine Brücken bauen."
      GameMsgObject(OSTR,cObj,6);
      return;
      }
    ObjectActionStand(cObj);
    cObj->ActivateMenu(C4MN_Bridge,2,0);
    return;
    }

  // Construction kit: construction menu
  if (cObj->Contents.Find(C4ID_Conkit) && (cObj->GetProcedure()!=DFA_SWIM))
    {
    if (!phys->CanConstruct)
      {
      sprintf(OSTR,LoadResStr(1028),cObj->GetName()); // "%s kann keine|Gebäude errichten."
      GameMsgObject(OSTR,cObj,6);
      return;
      }
    ObjectActionStand(cObj);
    if (ValidPlr(cObj->Owner))
      cObj->ActivateMenu(C4MN_Construction,0,C4D_Structure);
    return;
    }

  // Linekit: Line construction
  if (cObj->Contents.Find(C4ID_Linekit))
    {
    ObjectComLineConstruction(cObj);
    return;
    }

  // Chop
  ocf=OCF_Chop;
  if (phys->CanChop)
    if (cObj->GetProcedure()!=DFA_SWIM)
      if ((pTarget=Game.AtObject(cObj->x,cObj->y,ocf,cObj)))
        if (ocf & OCF_Chop)
          {
          PlayerObjectCommand(cObj->Owner,C4CMD_Chop,pTarget,0,0);
          return;
          }

  // Line construction pick up
  ocf=OCF_LineConstruct;
  if (phys->CanConstruct)
    if (!cObj->Contents.GetObject())
      if ((pTarget=Game.AtObject(cObj->x,cObj->y,ocf,cObj)))
        if (ocf & OCF_LineConstruct)
          if (ObjectComLineConstruction(cObj))
            return;

  // Own control call
  cObj->Call("ControlDigDouble",(C4Value)cObj);
  }

// 4.07: 0x4244b0
BOOL ObjectComDownDouble(C4Object *cObj) // by DFA_WALK
  {
  C4Object *pTarget;
  DWORD ocf= OCF_Construct | OCF_Grab;
  if ((pTarget=Game.AtObject(cObj->x,cObj->y,ocf,cObj)))
    {
    if (ocf & OCF_Construct)
      { PlayerObjectCommand(cObj->Owner,C4CMD_Build,pTarget,0,0); return TRUE; }
    if (ocf & OCF_Grab)
      { PlayerObjectCommand(cObj->Owner,C4CMD_Grab,pTarget,0,0); return TRUE; }
    }
  return FALSE;
  }

// 4.07: 0x424530
BOOL ObjectComPut(C4Object *cObj, C4Object *pTarget)
  {
  // First from contents
  C4Object *pThing=cObj->Contents.GetObject();
  // Nothing to put
  if (!pThing) return FALSE;
  // No target
  if (!pTarget) return FALSE;
  // Grabbing: check C4D_Grab_Put
  if (pTarget!=cObj->Contained)
    if (!(pTarget->Def->GrabPutGet & C4D_Grab_Put))
      {
      // Was meant to be a drop anyway
      if (ValidPlr(cObj->Owner))
        if (Game.Players[cObj->Owner].LastComDownDouble)
          return ObjectComDrop(cObj);
      // No grab put: fail
      return FALSE;
      }
  // Target no fullcon
  if (!(pTarget->OCF & OCF_FullCon)) return FALSE;
  // Rejected by the target
  if (pTarget->Call("RejectCollect",(C4Value)pThing->Def->id)) return FALSE;
  // Transfer thing
  pThing->Enter(pTarget);
  // Put call to object script
  cObj->Call("Put");
  // Target collection call
  pTarget->Call("Collection",(C4Value)pThing);
  // Success
  return TRUE;
  }

// 4.07: 0x424620
BOOL ObjectComThrow(C4Object *cObj)
  {
  // Nothing to throw
  if (!cObj->Contents.GetObject()) return FALSE;
  // Throw com after down double: drop
  if (ValidPlr(cObj->Owner))
    if (Game.Players[cObj->Owner].LastComDownDouble)
      return ObjectComDrop(cObj);
  // Throw by procedure
  switch (cObj->GetProcedure())
    {
    case DFA_WALK: return ObjectActionThrow(cObj);
    case DFA_SWIM: return ObjectComDrop(cObj);
    }
  return FALSE;
  }

// 4.07: 0x4246a0
BOOL ObjectComDrop(C4Object *cObj)
  {
  // Speed
  FIXED pthrow=ftofix((double)cObj->GetPhysical()->Throw*4e-05);
  // First from contents
  C4Object *pThing=cObj->Contents.GetObject();
  if (!pThing) return FALSE;
  // Direction
  int tdir=0;
  if (cObj->Action.ComDir==COMD_Left) tdir=-1;
  if (cObj->Action.ComDir==COMD_Right) tdir=+1;
  // Exit object (below the dropper's shape; not shifted when swimming)
  BOOL fNotSwim=(cObj->GetProcedure()!=DFA_SWIM);
  pThing->Exit(cObj->x,
               cObj->y+cObj->Shape.y+cObj->Shape.Hgt+fNotSwim*pThing->Shape.y,
               0,
               pthrow*tdir,0,0);
  // NoCollectDelay
  cObj->NoCollectDelay=2;
  cObj->SetOCF();
  // Ungrab
  ObjectComUnGrab(cObj);
  // Done
  return TRUE;
  }

// 4.07: 0x4247b0
BOOL ObjectComChop(C4Object *cObj, C4Object *pTarget)
  {
  if (!pTarget) return FALSE;
  if (!cObj->GetPhysical()->CanChop)
    {
    sprintf(OSTR,LoadResStr(1026),cObj->GetName()); // "%s kann|keine Bäume fällen."
    GameMsgObject(OSTR,cObj,6);
    return FALSE;
    }
  if (cObj->GetProcedure()!=DFA_WALK) return FALSE;
  return ObjectActionChop(cObj,pTarget);
  }

// 4.07: 0x424830
BOOL ObjectComBuild(C4Object *cObj, C4Object *pTarget)
  {
  if (!pTarget) return FALSE;
  // Needs to be idle or walking
  if (cObj->Action.Act!=ActIdle)
    if (cObj->GetProcedure()!=DFA_WALK)
      return FALSE;
  return ObjectActionBuild(cObj,pTarget);
  }

// 4.07: 0x424870
BOOL ObjectComPutTake(C4Object *cObj, C4Object *pTarget) // by C4CMD_Throw
  {
  if (!pTarget) return FALSE;
  // Carrying something: put
  if (cObj->Contents.GetObject())
    return ObjectComPut(cObj,pTarget);
  // Contained: activate menu
  if (pTarget==cObj->Contained)
    return cObj->ActivateMenu(C4MN_Activate);
  // Grabbed object with get: get menu
  if (pTarget->Def->GrabPutGet & C4D_Grab_Get)
    return cObj->ActivateMenu(C4MN_Take);
  return FALSE;
  }

// 4.07: 0x4248e0
BOOL ObjectComGet(C4Object *cObj, int iIndex)
  {
  C4Object *pTarget,*pThing; C4ID id;
  // Grabbed target with get
  if (!(pTarget=cObj->Action.Target)) return FALSE;
  if (!(pTarget->Def->GrabPutGet & C4D_Grab_Get)) return FALSE;
  // Thing from the menu index
  if (!(id=pTarget->Contents.GetListID(C4D_ListCategory,iIndex))) return FALSE;
  if (!(pThing=pTarget->Contents.Find(id))) return FALSE;
  // Carryable only
  if (pThing->OCF & OCF_Carryable)
    {
    // Collection limit (4.07: still returns TRUE)
    if (cObj->Def->CollectionLimit && cObj->Contents.GetObject()) return TRUE;
    // Collect
    pThing->Enter(cObj);
    cObj->Call("Get");
    }
  return TRUE;
  }

// 4.07: 0x424980
BOOL ObjectComActivate(C4Object *cObj, int iIndex) // by C4MN_Activate
  {
  C4Object *pContainer,*pThing; C4ID id;
  // Container
  pContainer=NULL;
  if (cObj->Contained) pContainer=cObj->Contained;
  if (!pContainer) return FALSE;
  // Thing from the menu index
  if (!(id=pContainer->Contents.GetListID(C4D_ListCategory,iIndex))) return FALSE;
  if (!(pThing=pContainer->Contents.Find(id))) return FALSE;
  // Unfinished vehicle or object: can't be activated
  if ((pThing->Category & (C4D_Vehicle | C4D_Object)) && (pThing->Category & C4D_SelectKnowledge) && (pThing->Con<75000))
    {
    sprintf(OSTR,LoadResStr(1021),pThing->GetName()); // "%s ist noch nicht fertig|und kann noch nicht|aktiviert werden."
    SoundEffect("Error",0,100);
    GameMsgObject(OSTR,cObj,6);
    return FALSE;
    }
  // Thing leaves the container
  C4Object::SetCommand(pThing,C4CMD_Exit);
  return TRUE;
  }

// 4.07: 0x424a50
BOOL ObjectComPunch(C4Object *cObj, C4Object *pTarget, int iPunch)
  {
  if (!cObj || !pTarget) return FALSE;
  if (!iPunch)
    {
    if (pTarget->GetPhysical()->Fight)
      iPunch=BoundBy(5*cObj->GetPhysical()->Fight/pTarget->GetPhysical()->Fight,0,10);
    if (!iPunch) return TRUE;
    }
  // Energy loss for the target and (4.07) the puncher
  pTarget->DoEnergy(-iPunch);
  cObj->DoEnergy(-iPunch/5);
  int tdir=+1; if (cObj->Action.Dir==DIR_Left) tdir=-1;
  pTarget->Call("CatchBlow");
  pTarget->Action.ComDir=COMD_Stop;
  if (iPunch>=10)
    if (ObjectActionTumble(pTarget,pTarget->Action.Dir,FIXED(tdir*0x18000),itofix(-2))) // 1.5
      { pTarget->Call("CatchBlow"); return TRUE; }
  if (ObjectActionGetPunched(pTarget,FIXED(tdir*0x28000),0)) // 2.5
    { pTarget->Call("CatchBlow"); return TRUE; }
  return FALSE;
  }

// 4.07: 0x424b70
BOOL ObjectComCancelAttach(C4Object *cObj)
  {
  if (cObj->GetProcedure()==DFA_ATTACH)
    return cObj->SetAction(ActIdle);
  return FALSE;
  }

// 4.07: 0x424ba0
BOOL ObjectComMagic(C4Object *cObj, int iIndex)
  {
  C4Def *pDef; C4Object *pSpell;
  if (!cObj) return FALSE;
  // Spell from the player's magic list
  // 4.07 bug: no ValidPlr check of cObj->Owner
  if (!(pDef=Game.Defs.ID2Def(Game.Players[cObj->Owner].Magic.GetID(iIndex)))) return FALSE;
  int iCost=pDef->Value;
  // Contained: the container casts
  if (cObj->Contained) cObj=cObj->Contained;
  // Can't do magic
  if (!cObj->GetPhysical()->Magic)
    sprintf(OSTR,LoadResStr(1041),cObj->GetName()); // "%s kann nicht zaubern."
  // Enough magic energy
  else if (cObj->MagicEnergy>=iCost*1000)
    {
    cObj->MagicEnergy-=iCost*1000;
    cObj->StatusRedraw=1;
    cObj->SetActionByName("Magic");
    if (!(pSpell=Game.CreateObject(pDef->id,NO_OWNER,cObj->x,cObj->y,0,0,0,0))) return FALSE;
    pSpell->Call("Activate",(C4Value)cObj);
    return TRUE;
    }
  // Not enough magic energy
  else
    sprintf(OSTR,LoadResStr(1042),cObj->GetName()); // "%s hat|nicht genug Zauberenergie."
  GameMsgObject(OSTR,cObj,6);
  SoundEffect("Error",0,100);
  return FALSE;
  }

//------------------------------- Construction ------------------------------------------

// 4.07: 0x40bee0
BOOL ConstructionCheck(C4ID id, int iX, int iY)
  {
  C4Def *ndef;
  // Check def
  if (!(ndef=Game.Defs.ID2Def(id)))
    {
    char idtext[8]; GetC4IdText(id,idtext);
    sprintf(OSTR,LoadResStr(1003),idtext); // "Gebäude %s|gibt's hier nicht!"
    GameMsgPosition(OSTR,iX,iY-25,10);
    return FALSE;
    }
  // Constructable?
  if (!ndef->Constructable)
    {
    sprintf(OSTR,LoadResStr(1004),ndef->Name); // "%s kann nicht|gebaut werden!"
    GameMsgPosition(OSTR,iX,iY-25,10);
    return FALSE;
    }
  // Check area
  int rtx,rty,wdt,hgt;
  wdt=ndef->Shape.Wdt; hgt=ndef->Shape.Hgt;
  rtx=iX-wdt/2; rty=iY-hgt;
  if (C4Landscape::AreaSolidCount(rtx,rty,wdt,hgt)>(wdt*hgt/20))
    { GameMsgPosition(LoadResStr(1005),iX,iY-25,10); return FALSE; } // "Nicht genug Platz!"
  if (C4Landscape::AreaSolidCount(rtx,rty+hgt,wdt,5)<(wdt*2))
    { GameMsgPosition(LoadResStr(1006),iX,iY-25,10); return FALSE; } // "Untergrund|zu uneben!"
  // Check other structures
  C4Object *other;
  if ((other=Game.OverlapObject(rtx,rty,wdt,hgt,ndef->Category)))
    {
    sprintf(OSTR,LoadResStr(1007),other->Def->Name); // "%s ist im Weg!"
    GameMsgPosition(OSTR,iX,iY-25,10);
    return FALSE;
    }
  return TRUE;
  }

// 4.07: 0x40c0c0
BOOL CreateConstructionSite(int ctx, int cty, C4ID csid, int iOwner)
  {
  C4Object *pConSite;
  if (!ConstructionCheck(csid,ctx,cty)) return FALSE;
  if (!(pConSite=Game.CreateObjectConstruction(csid,iOwner,ctx,cty,1,TRUE))) return FALSE;
  sprintf(OSTR,LoadResStr(1008),pConSite->Def->Name); // "Constructing|%s" (US text)
  GameMsgObject(OSTR,pConSite,6);
  return TRUE;
  }

//------------------------------ Control names ------------------------------------------

// 4.07: 0x40c140
const char *ComName(int iCom)
  {
  switch (iCom)
    {
    case COM_Left: return "Left";
    case COM_Right: return "Right";
    case COM_Up: return "Up";
    case COM_Down: return "Down";
    case COM_Throw: return "Throw";
    case COM_Dig: return "Dig";
    case COM_Down_S: return "DownSingle";
    case COM_Dig_S: return "DigSingle";
    case COM_Up_D: return "UpDouble";
    case COM_Down_D: return "DownDouble";
    case COM_Dig_D: return "DigDouble";
    }
  return "Undefined";
  }

// 4.07: 0x40d9d0
int Com2MenuCom(int iCom)
  {
  switch (iCom)
    {
    case COM_Left: case COM_Throw: return COM_MenuLeft;
    case COM_Right: case COM_Dig: return COM_MenuRight;
    case COM_Up: return COM_MenuEnter;
    case COM_Down: return COM_MenuClose;
    }
  return iCom;
  }

//------------------------------- Object control ----------------------------------------

// 4.07: 0x40c260
int C4Object::CallControl(C4Object *cObj, BYTE byCom, int iData)
  {
  if (!cObj) return 0;
  sprintf(OSTR,"Control%s",ComName(byCom));
  return (int) cObj->Call(OSTR,iData);
  }

// 4.07: 0x40c2b0
int C4Object::ContainedControl(C4Object *cObj, BYTE byCom, int iData)
  {
  if (!cObj) return 0;
  sprintf(OSTR,"Contained%s",ComName(byCom));
  return (int) cObj->Call(OSTR,iData);
  }

// Port: DirectCom passes the controlling object as the call's iData
// parameter (an int in C4Object.h); see the report about widening it.
static inline int ObjParam(C4Object *pObj)
  {
  return (int)(intptr_t)pObj; // Port: 4.07 passes the pointer as a 32-bit int
  }

// 4.07: 0x40ccf0
void C4Object::DirectCom(C4Object *cObj, BYTE byCom)
  {
  // Experience every fifth control
  if (cObj->Info)
    {
    cObj->Info->ControlCount++;
    if (cObj->Info->ControlCount%5==0) cObj->DoExperience(1);
    }

  // Single coms count down the collection delay
  if (!(byCom & COM_Single) && !(byCom & COM_Double))
    if (cObj->NoCollectDelay>0)
      { cObj->StatusRedraw=1; cObj->NoCollectDelay--; }

  // Player menu
  if (byCom==COM_PlayerMenu)
    { cObj->ActivateMenu(C4MN_Main); return; }

  // Menu control
  if (cObj->Menu)
    {
    switch (cObj->Menu)
      {
      case C4MN_Construction:
        if (byCom==COM_MenuEnter)
          {
          ObjectComConstruct(cObj,cObj->MenuSelect,cObj->MenuData);
          cObj->CloseMenu();
          return;
          }
        C4Menu::Control(cObj,byCom);
        return;
      case C4MN_Bridge:
        if (byCom!=COM_MenuEnter)
          { C4Menu::Control(cObj,byCom); return; }
        {
        // Selection 0..4 (left, diagonal left, vertical, diagonal right, right) to ComDir
        int iComDir;
        if (cObj->MenuSelect<2) iComDir=cObj->MenuSelect+7;
        else iComDir=cObj->MenuSelect-1;
        ObjectActionBridge(cObj,iComDir);
        }
        cObj->CloseMenu();
        return;
      case C4MN_Take:
        if (byCom==COM_MenuEnter)
          { ObjectComGet(cObj,cObj->MenuSelect); return; }
        C4Menu::Control(cObj,byCom);
        return;
      case C4MN_Buy:
        if (byCom==COM_MenuEnter)
          { Buy2Base(cObj->Owner,cObj->Contained,cObj->MenuSelect); return; }
        C4Menu::Control(cObj,byCom);
        return;
      case C4MN_Sell:
        if (byCom==COM_MenuEnter)
          { SellFromBase(cObj->Owner,cObj->Contained,cObj->MenuSelect); return; }
        C4Menu::Control(cObj,byCom);
        return;
      case C4MN_Activate:
        if (byCom==COM_MenuEnter)
          { ObjectComActivate(cObj,cObj->MenuSelect); return; }
        C4Menu::Control(cObj,byCom);
        return;
      case C4MN_Main:
        if (byCom!=COM_MenuEnter)
          { C4Menu::Control(cObj,byCom); return; }
        // Hostility
        if (cObj->MenuSelect==0)
          { cObj->ActivateMenu(C4MN_Hostility); return; }
        // Surrender
        if (cObj->MenuSelect!=1) return;
        if (!Game.C4S.Game.EnableSurrender)
          {
          SoundEffect("Error",0,100);
          GameMsgPlayer(LoadResStr(5009),cObj->Owner,6); // "Aufgeben ist nicht erlaubt."
          return;
          }
        cObj->ActivateMenu(C4MN_Surrender);
        return;
      case C4MN_Hostility:
        if (byCom!=COM_MenuEnter)
          { C4Menu::Control(cObj,byCom); return; }
        if (!ValidPlr(cObj->Owner)) return;
        Game.Players[cObj->Owner].SetHostility(cObj->MenuSelect);
        return;
      case C4MN_Surrender:
        if (byCom!=COM_MenuEnter)
          { C4Menu::Control(cObj,byCom); return; }
        if (!ValidPlr(cObj->Owner)) return;
        Game.Players[cObj->Owner].Surrender();
        return;
      case C4MN_Magic:
        if (byCom==COM_MenuEnter)
          {
          ObjectComMagic(cObj,cObj->MenuSelect);
          cObj->CloseMenu();
          return;
          }
        C4Menu::Control(cObj,byCom);
        return;
      }
    return;
    }

  // Contained control
  if (cObj->Contained)
    {
    switch (byCom)
      {
      case COM_Up: // Buy menu in a friendly base
        if (ValidPlr(cObj->Contained->Base))
          if (!Hostile(cObj->Owner,cObj->Contained->Base))
            cObj->ActivateMenu(C4MN_Buy);
        break;
      case COM_Down:
        PlayerObjectCommand(cObj->Owner,C4CMD_Exit,NULL,0,0);
        break;
      case COM_Throw:
        PlayerObjectCommand(cObj->Owner,C4CMD_Throw,NULL,0,0);
        break;
      case COM_Dig: // Sell menu in a friendly base
        if (ValidPlr(cObj->Contained->Base))
          if (!Hostile(cObj->Owner,cObj->Contained->Base))
            cObj->ActivateMenu(C4MN_Sell);
        break;
      }
    ContainedControl(cObj->Contained,byCom,ObjParam(cObj));
    return;
    }

  // Clear command queue on direct com
  if (!(byCom & COM_Single) && !(byCom & COM_Double))
    ClearCommands(cObj);

  // Procedure control
  if (cObj->Action.Act<0) return;
  switch (cObj->Def->ActMap[cObj->Action.Act].Procedure)
    {
    case DFA_WALK:
      switch (byCom)
        {
        case COM_Left:   ObjectComMovement(cObj,COMD_Left); break;
        case COM_Right:  ObjectComMovement(cObj,COMD_Right); break;
        case COM_Up:     ObjectComUp(cObj); break;
        case COM_Down:   ObjectComMovement(cObj,COMD_Stop); break;
        case COM_Throw:  PlayerObjectCommand(cObj->Owner,C4CMD_Throw,NULL,0,0); break;
        case COM_Dig_S:  ObjectComDig(cObj); break;
        case COM_Down_D: ObjectComDownDouble(cObj); break;
        case COM_Dig_D:  ObjectComDigDouble(cObj); break;
        }
      break;
    case DFA_FLIGHT: case DFA_KNEEL: case DFA_THROW:
      switch (byCom)
        {
        case COM_Left:  ObjectComMovement(cObj,COMD_Left); break;
        case COM_Right: ObjectComMovement(cObj,COMD_Right); break;
        case COM_Down:  ObjectComMovement(cObj,COMD_Stop); break;
        case COM_Throw: PlayerObjectCommand(cObj->Owner,C4CMD_Throw,NULL,0,0); break;
        }
      break;
    case DFA_SCALE:
      switch (byCom)
        {
        case COM_Left:
          if (cObj->Action.Dir==DIR_Left) ObjectComMovement(cObj,COMD_Stop);
          else ObjectComLetGo(cObj,-1);
          break;
        case COM_Right:
          if (cObj->Action.Dir==DIR_Left) ObjectComLetGo(cObj,+1);
          else ObjectComMovement(cObj,COMD_Stop);
          break;
        case COM_Up:   ObjectComMovement(cObj,COMD_Up); break;
        case COM_Down: ObjectComMovement(cObj,COMD_Down); break;
        }
      break;
    case DFA_HANGLE:
      switch (byCom)
        {
        case COM_Left:  ObjectComMovement(cObj,COMD_Left); break;
        case COM_Right: ObjectComMovement(cObj,COMD_Right); break;
        case COM_Up:    ObjectComMovement(cObj,COMD_Stop); break;
        case COM_Down:  ObjectComLetGo(cObj,0); break;
        }
      break;
    case DFA_DIG:
      switch (byCom)
        {
        case COM_Left:
          if (Inside(cObj->Action.ComDir,COMD_UpRight,COMD_Left)) cObj->Action.ComDir++;
          break;
        case COM_Right:
          if (Inside(cObj->Action.ComDir,COMD_Right,COMD_UpLeft)) cObj->Action.ComDir--;
          break;
        case COM_Down:  ObjectComStop(cObj); break;
        case COM_Dig_S: cObj->Action.Data=(!cObj->Action.Data); break; // Dig2Object request
        case COM_Dig_D: ObjectComDigDouble(cObj); break;
        }
      break;
    case DFA_SWIM:
      switch (byCom)
        {
        case COM_Left:  ObjectComMovement(cObj,COMD_Left); break;
        case COM_Right: ObjectComMovement(cObj,COMD_Right); break;
        case COM_Up:    ObjectComMovement(cObj,COMD_Up); break;
        case COM_Down:  ObjectComMovement(cObj,COMD_Down); break;
        case COM_Throw: PlayerObjectCommand(cObj->Owner,C4CMD_Throw,NULL,0,0); break;
        case COM_Dig_D: ObjectComDigDouble(cObj); break;
        }
      break;
    case DFA_BRIDGE: case DFA_BUILD:
      if (byCom==COM_Down) ObjectComStop(cObj);
      break;
    case DFA_PUSH:
      switch (byCom)
        {
        case COM_Left:  ObjectComMovement(cObj,COMD_Left); break;
        case COM_Right: ObjectComMovement(cObj,COMD_Right); break;
        case COM_Up:
          // Target -> enter
          if (ObjectComEnter(cObj->Action.Target))
            ObjectComMovement(cObj,COMD_Stop);
          // Else, comdir up for target straightening
          else
            ObjectComMovement(cObj,COMD_Up);
          break;
        case COM_Down:   ObjectComMovement(cObj,COMD_Stop); break;
        case COM_Throw:  PlayerObjectCommand(cObj->Owner,C4CMD_Throw,NULL,0,0); break;
        case COM_Down_D: PlayerObjectCommand(cObj->Owner,C4CMD_UnGrab,NULL,0,0); break;
        }
      // Control by pushed object
      CallControl(cObj->Action.Target,byCom,ObjParam(cObj));
      break;
    case DFA_CHOP:
      if (byCom==COM_Down) ObjectComStop(cObj);
      break;
    case DFA_FIGHT:
      switch (byCom)
        {
        case COM_Left:  ObjectComMovement(cObj,COMD_Left); break;
        case COM_Right: ObjectComMovement(cObj,COMD_Right); break;
        case COM_Down:  ObjectComStop(cObj); break;
        }
      break;
    }
  }

//------------------------------- Player control ----------------------------------------

// 4.07: 0x40d7c0 (TSV: C4Player::ObjectCom)
BOOL PlayerObjectCom(int iPlr, BYTE byCom)
  {
  if (!ValidPlr(iPlr)) return FALSE;
  C4Player *pPlr=&Game.Players[iPlr];
  // Eliminated
  if (pPlr->Eliminated) return FALSE;
  // Hide startup
  if (pPlr->ShowStartup)
    { pPlr->ShowStartup=FALSE; PlayerUpdateDisplay(iPlr); }
  // Update selection
  if (!(byCom & (COM_Single | COM_Double)))
    C4Player::UpdateSelectionToggleStatus(iPlr);
  // Cursor object com
  if (pPlr->Cursor) C4Object::DirectCom(pPlr->Cursor,byCom);
  return TRUE;
  }

// 4.07: 0x40d850 (TSV: C4Player::ObjectCommand)
BOOL PlayerObjectCommand(int iPlr, int iCommand, C4Object *pTarget, int iTx, int iTy)
  {
  if (!ValidPlr(iPlr)) return FALSE;
  C4Player *pPlr=&Game.Players[iPlr];
  // Eliminated
  if (pPlr->Eliminated) return FALSE;
  // Hide startup
  if (pPlr->ShowStartup)
    { pPlr->ShowStartup=FALSE; PlayerUpdateDisplay(iPlr); }
  // Update selection
  C4Player::UpdateSelectionToggleStatus(iPlr);
  C4ObjectLink *clnk; C4Object *cObj;
  // Throw and jump: added to the selected crew near the cursor (or in its container)
  if ((iCommand==C4CMD_Throw) || (iCommand==C4CMD_Jump))
    {
    if (pPlr->Cursor)
      for (clnk=pPlr->Crew.First; clnk && (cObj=clnk->Obj); clnk=clnk->Next)
        if (cObj->Status) if (cObj->Select)
          {
          C4Object *pCursor=pPlr->Cursor;
          if (!pCursor->Contained)
            {
            if (Inside(cObj->x-pCursor->x,-15,+15) && Inside(cObj->y-pCursor->y,-15,+15))
              C4Object::AddCommand(cObj,iCommand,pTarget,iTx,iTy,0);
            }
          else if (cObj->Contained==pCursor->Contained)
            C4Object::AddCommand(cObj,iCommand,pTarget,iTx,iTy,0);
          }
    }
  // Other commands: set for all selected crew but the target
  else
    {
    for (clnk=pPlr->Crew.First; clnk && (cObj=clnk->Obj); clnk=clnk->Next)
      if (cObj->Status) if (cObj->Select) if (cObj!=pTarget)
        C4Object::SetCommand(cObj,iCommand,pTarget,iTx,iTy);
    }
  return TRUE;
  }

//---------------------------------- Home base ------------------------------------------

// 4.07: 0x40c6b0
BOOL SellFromBase(int iPlr, C4Object *pBase, int iIndex)
  {
  C4ID id; C4Object *pThing;
  // Validity
  if (!ValidPlr(iPlr)) return FALSE;
  if (!pBase || !ValidPlr(pBase->Base)) return FALSE;
  // Base owner eliminated
  if (Game.Players[pBase->Base].Eliminated)
    {
    SoundEffect("Error",0,100);
    sprintf(OSTR,LoadResStr(5005),Game.Players[pBase->Base].Name); // "Spieler %s|eliminiert!"
    GameMsgPlayer(OSTR,iPlr,6); return FALSE;
    }
  // Base owner hostile
  if (Hostile(iPlr,pBase->Base))
    {
    SoundEffect("Error",0,100);
    sprintf(OSTR,LoadResStr(5006),Game.Players[pBase->Base].Name); // "Spieler %s|verfeindet!"
    GameMsgPlayer(OSTR,iPlr,6); return FALSE;
    }
  // Thing from the menu index
  if (!(id=pBase->Contents.GetListID(C4D_ListCategory,iIndex))) return FALSE;
  if (!(pThing=pBase->Contents.Find(id))) return FALSE;
  // Sell object (to base owner)
  pThing->Exit();
  return Game.Players[pBase->Base].Sell2Home(pThing);
  }

// 4.07: 0x40c810
BOOL Buy2Base(int iPlr, C4Object *pBase, int iIndex)
  {
  int iAvailable; C4ID id; C4Def *pDef; C4Object *pThing;
  // Validity
  if (!ValidPlr(iPlr)) return FALSE;
  if (!pBase || !ValidPlr(pBase->Base)) return FALSE;
  // Base owner eliminated
  if (Game.Players[pBase->Base].Eliminated)
    {
    SoundEffect("Error",0,100);
    sprintf(OSTR,LoadResStr(5005),Game.Players[pBase->Base].Name); // "Spieler %s|eliminiert!"
    GameMsgPlayer(OSTR,iPlr,6); return FALSE;
    }
  // Base owner hostile
  if (Hostile(iPlr,pBase->Base))
    {
    SoundEffect("Error",0,100);
    sprintf(OSTR,LoadResStr(5006),Game.Players[pBase->Base].Name); // "Spieler %s|verfeindet!"
    GameMsgPlayer(OSTR,iPlr,6); return FALSE;
    }
  // Get def (base owner's homebase material)
  id=Game.Players[pBase->Base].HomeBaseMaterial.GetID(iIndex,&iAvailable);
  if (!(pDef=Game.Defs.ID2Def(id))) return FALSE;
  // Object not available
  if (iAvailable<1)
    {
    sprintf(OSTR,LoadResStr(5001),pDef->Name); // "%s nicht verfügbar!"
    GameMsgPlayer(OSTR,iPlr,6);
    SoundEffect("Error",0,100); return FALSE;
    }
  // Not enough wealth (base owner's wealth)
  if (pDef->Value>Game.Players[pBase->Base].Wealth)
    {
    GameMsgPlayer(LoadResStr(5002),iPlr,6); // "Nicht genug Geld!"
    SoundEffect("Error",0,100); return FALSE;
    }
  // Decrease homebase material count
  if (!Game.Players[pBase->Base].HomeBaseMaterial.DecreaseIDCount(id,FALSE)) return FALSE;
  PlayerUpdateDisplay(iPlr);
  PlayerUpdateDisplay(pBase->Base);
  pBase->StatusRedraw=1;
  // Reduce wealth
  Game.Players[pBase->Base].DoWealth(-pDef->Value);
  // Create object (for player)
  if (!pDef->CrewMember)
    {
    if (!(pThing=Game.CreateObject(id,iPlr,50,50,0,0,0,0))) return FALSE;
    pThing->Enter(pBase);
    return TRUE;
    }
  // Crew member: from an idle crew info of the buyer (new ones as needed)
  C4Player *pPlr=&Game.Players[iPlr];
  C4ObjectInfo *pInfo;
  while (!(pInfo=pPlr->CrewInfoGetIdle(id)))
    pPlr->CrewInfoNew(id);
  if (!(pThing=Game.CreateInfoObject(pInfo,iPlr,50,50))) return FALSE;
  pPlr->Crew.Add(pThing);
  pThing->Enter(pBase);
  return TRUE;
  }

//--------------------------------- Energy, barrels -------------------------------------

// 4.07: 0x427900
BOOL CreatePowerConnection(C4Object *fbase, C4Object *tbase)
  {
  if (CreateLine(C4ID_PowerLine,fbase->Owner,fbase,tbase)) return TRUE;
  return FALSE;
  }

// 4.07: 0x4293b0
BOOL CheckEnergyNeedChain(C4Object *pObj, C4ObjectList &rEnergyChainChecked)
  {

  if (!pObj) return FALSE;

  // No recursion, flag check
  if (rEnergyChainChecked.GetLink(pObj)) return FALSE;
  rEnergyChainChecked.Add(pObj);

  // This object needs energy
  if (pObj->Def->LineConnect & C4D_Power_Consumer)
    if (pObj->NeedEnergy)
      return TRUE;

  // Check all power line connected structures
  C4Object *cline; C4ObjectLink *clnk;
  for (clnk=Game.Objects.First; clnk && (cline=clnk->Obj); clnk=clnk->Next)
    if (cline->Status) if (cline->Def->id==C4ID_PowerLine)
      if (cline->Action.Target==pObj)
        if (CheckEnergyNeedChain(cline->Action.Target2,rEnergyChainChecked))
          return TRUE;

  return FALSE;
  }

#define BarrelFill Action.ComDir
#define MaxBarrelFill 200

// 4.07: 0x429450
C4Object *ObjectFindFillBarrel(C4Object *cObj, C4ID idType)
  {
  C4ObjectLink *clnk; C4Object *pObj;
  // Look for same type barrel with space
  for (clnk=cObj->Contents.First; clnk && (pObj=clnk->Obj); clnk=clnk->Next)
    if (pObj->Status)
      if (pObj->Def->id==idType)
        if (pObj->BarrelFill<MaxBarrelFill)
          return pObj;
  // Look for empty barrel (4.07: no Status check)
  for (clnk=cObj->Contents.First; clnk && (pObj=clnk->Obj); clnk=clnk->Next)
    if (pObj->Def->id==C4Id("BARL"))
      return pObj;
  return NULL;
  }
