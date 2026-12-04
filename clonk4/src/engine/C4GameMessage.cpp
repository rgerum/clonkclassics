/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Text messages drawn inside the viewport */

/* 4.07: six fixed message slots (GameMessage[]); a slot is in use while
   its Delay is positive. */

#include <C4Include.h>

// 4.07: 0x41a590
void C4GameMessageList::Default()
  {
  for (int cnt=0; cnt<C4MaxGameMessage; cnt++)
    GameMessage[cnt].Delay=0;
  }

// 4.07: 0x41a5b0
void C4GameMessageList::ClearPointers(void *pTarget)
  {
  for (int cnt=0; cnt<C4MaxGameMessage; cnt++)
    if ((GameMessage[cnt].Delay>0) && (GameMessage[cnt].Target==pTarget))
      {
      GameMessage[cnt].Target=NULL;
      GameMessage[cnt].Delay=0;
      }
  }

// 4.07: 0x41a5e0 (C4GameMessage::Init inlined)
void C4GameMessageList::New(const char *szText, BYTE byType, int iX, int iY, void *pTarget, BYTE byCol)
  {
  int cnt;
  if (!szText) return;
  // Free slot
  for (cnt=0; cnt<C4MaxGameMessage; cnt++)
    if (!GameMessage[cnt].Delay) break;
  if (cnt>=C4MaxGameMessage) return;
  // Init
  C4GameMessage &rMsg=GameMessage[cnt];
  SCopyL(szText,rMsg.Text,256);
  rMsg.Type=byType;
  rMsg.X=iX;
  rMsg.Y=iY;
  TextExtent(szText,rMsg.Wdt,rMsg.Hgt);
  rMsg.Target=pTarget;
  rMsg.Color=byCol;
  rMsg.Delay=SLen(rMsg.Text)*2;
  }

// 4.07: 0x41a690
void GameMsgObject(const char *szText, C4Object *pTarget, BYTE byCol)
  {
  C4GameMessageList::ClearPointers(pTarget);
  C4GameMessageList::New(szText,C4GM_Target,0,0,pTarget,byCol);
  }

// 4.07: 0x41a6c0
void GameMsgPosition(const char *szText, int iX, int iY, BYTE byCol)
  {
  C4GameMessageList::New(szText,C4GM_Position,iX,iY,NULL,byCol);
  }

// 4.07: 0x41a6f0
void GameMsgPlayer(const char *szText, int iPlayer, BYTE byCol)
  {
  if (!ValidPlr(iPlayer)) return;
  if (!Inside(iPlayer,0,ViewportCount-1)) return;
  // 4.07: the player's viewport is the one with the same index
  C4Viewport *pViewport=&Viewports[iPlayer];
  C4GameMessageList::ClearPointers(pViewport);
  C4GameMessageList::New(szText,C4GM_Viewport,0,0,pViewport,byCol);
  }

// 4.07: 0x41a760
void GameMsgGlobal(const char *szText, BYTE byCol)
  {
  for (int cnt=0; cnt<C4MaxGameMessage; cnt++)
    if ((GameMessage[cnt].Delay>0) && (GameMessage[cnt].Type==C4GM_Global))
      GameMessage[cnt].Delay=0;
  C4GameMessageList::New(szText,C4GM_Global,0,0,NULL,byCol);
  }

// 4.07: 0x41a7b0
void C4GameMessageList::Execute()
  {
  int iVPHgt=VPHgt,iVPWdt=VPWdt,iRes=Game.Config.Resolution;
  for (int cnt=0; cnt<C4MaxGameMessage; cnt++)
    {
    C4GameMessage &rMsg=GameMessage[cnt];
    if (rMsg.Delay<=0) continue;
    switch (rMsg.Type)
      {
      case C4GM_Target:
        if (rMsg.Target)
          {
          C4Object *pObj=(C4Object*)rMsg.Target;
          rMsg.X=pObj->x;
          rMsg.Y=pObj->y-pObj->Def->Shape.Hgt/2-5;
          // Lines: at the first vertex
          if (pObj->Def->Line)
            {
            rMsg.X=pObj->Shape.VtxX[0];
            rMsg.Y=pObj->Shape.VtxY[0];
            }
          }
        break;
      case C4GM_Viewport:
        if (rMsg.Target)
          {
          rMsg.X=iVPWdt/2;
          rMsg.Y=((C4Viewport*)rMsg.Target)->ViewHgt-5;
          }
        break;
      case C4GM_Global:
        rMsg.X=iVPWdt/2;
        rMsg.Y=iVPHgt-iVPHgt/6-StatusHeight[iRes];
        break;
      }
    rMsg.DrawX=rMsg.X-rMsg.Wdt/2;
    rMsg.DrawY=rMsg.Y-rMsg.Hgt;
    rMsg.Delay--;
    }
  }

// 4.07: 0x41a8c0
void C4GameMessageList::DrawViewport(C4Viewport *cvp)
  {
  for (int cnt=0; cnt<C4MaxGameMessage; cnt++)
    {
    C4GameMessage &rMsg=GameMessage[cnt];
    if (rMsg.Delay<=0) continue;
    if (!( ((rMsg.Type==C4GM_Viewport) && (rMsg.Target==cvp)) || (rMsg.Type==C4GM_Global) )) continue;
    int iX=rMsg.DrawX,iY=rMsg.DrawY;
    if (!Inside(iX-1,0,cvp->ViewWdt-rMsg.Wdt-3) || !Inside(iY-1,0,cvp->ViewHgt-rMsg.Hgt-3)) continue;
    TextOut(rMsg.Text,cvp->OutX+iX+rMsg.Wdt/2+1,cvp->OutY+iY,rMsg.Color,0,ACenter,TRUE);
    // Update in the viewport that draws this screen area
    cvp->GetLinkedMaster()->Update[BufferIndex].AddRect(
      iX-cvp->GetLinkedMaster()->OutX+cvp->OutX,iY,rMsg.Wdt+2,rMsg.Hgt+2,NULL);
    }
  }

// 4.07: 0x41b970
void C4GameMessageList::Draw()
  {
  C4Viewport *cvp=CurrentViewport;
  for (int cnt=0; cnt<C4MaxGameMessage; cnt++)
    {
    C4GameMessage &rMsg=GameMessage[cnt];
    if (rMsg.Delay<=0) continue;
    if (!Inside(rMsg.Type,C4GM_Position,2)) continue;
    int iX=rMsg.DrawX-cvp->ViewX;
    int iY=rMsg.DrawY-cvp->ViewY;
    if (!Inside(iX,1-rMsg.Wdt,cvp->ViewWdt-1) || !Inside(iY,1-rMsg.Hgt,cvp->ViewHgt-1)) continue;
    TextOut(rMsg.Text,cvp->OutX+rMsg.Wdt/2+iX+1,cvp->OutY+iY,rMsg.Color,0,ACenter,TRUE);
    cvp->Update[BufferIndex].AddRect(iX,iY,rMsg.Wdt+5,rMsg.Hgt+2,NULL);
    }
  }
