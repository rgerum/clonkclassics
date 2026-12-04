/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* A viewport to each player */

/* 4.07: the viewports draw incrementally. Every viewport keeps one update
   list per back buffer; C4Viewport::Draw either blits the whole visible
   landscape (the view moved since this buffer was last drawn) or restores
   only the listed areas (C4UpdateList::Execute). The drawing helpers mark
   what they touch in the current viewport's list for the current buffer. */

#include <C4Include.h>

//------------------------------- Output surface ---------------------------------------

// 4.07: 0x417bf0
bool LockOutputSurface()
  {
  OutputBuffer=LockSurface(lpTarget,OutputPitch,NULL,NULL);
  return OutputBuffer!=NULL;
  }

// 4.07: 0x417c20
void UnLockOutputSurface()
  {
  if (OutputBuffer) UnLockSurface(lpTarget);
  OutputBuffer=NULL;
  }

//------------------------------- Update lists ----------------------------------------

// 4.07: 0x417c50
void C4UpdateRect::Default()
  {
  x=y=Wdt=Hgt=0;
  pDrawn=NULL;
  Drawn=0;
  }

// 4.07: 0x417c70
C4UpdateList::C4UpdateList()
  {
  for (int cnt=0; cnt<C4UL_MaxRect; cnt++) Rect[cnt].Default();
  Clear();
  }

// 4.07: 0x417ca0
void C4UpdateList::Clear()
  {
  X=Y=-1;
  RectCount=0;
  PixCount=0;
  }

// 4.07: 0x417cc0
void C4UpdateList::AddRect(int iX, int iY, int iWdt, int iHgt, BYTE *pDrawn)
  {
  int cnt,iX1,iY1,iX2,iY2;
  // Merge with an overlapping rect (not for object rects)
  if (!pDrawn)
    for (cnt=0; cnt<RectCount; cnt++)
      {
      C4UpdateRect &rRect=Rect[cnt];
      if ( (iX<=rRect.x+rRect.Wdt-1) && (rRect.x<=iX+iWdt-1)
        && (iY<=rRect.y+rRect.Hgt-1) && (rRect.y<=iY+iHgt-1) )
        {
        iX1=Min(rRect.x,iX); iY1=Min(rRect.y,iY);
        iX2=Max(rRect.x+rRect.Wdt-1,iX+iWdt-1); iY2=Max(rRect.y+rRect.Hgt-1,iY+iHgt-1);
        rRect.x=iX1; rRect.y=iY1;
        rRect.Wdt=iX2-iX1+1; rRect.Hgt=iY2-iY1+1;
        rRect.pDrawn=NULL;
        return;
        }
      }
  // Append
  if (RectCount<C4UL_MaxRect)
    {
    C4UpdateRect &rRect=Rect[RectCount];
    rRect.x=iX; rRect.y=iY; rRect.Wdt=iWdt; rRect.Hgt=iHgt;
    rRect.pDrawn=pDrawn; rRect.Drawn=0;
    RectCount++;
    return;
    }
  // List full: grow the first rect
  iX1=Min(Rect[0].x,iX); iY1=Min(Rect[0].y,iY);
  iX2=Max(Rect[0].x+Rect[0].Wdt-1,iX+iWdt-1); iY2=Max(Rect[0].y+Rect[0].Hgt-1,iY+iHgt-1);
  Rect[0].x=iX1; Rect[0].y=iY1;
  Rect[0].Wdt=iX2-iX1+1; Rect[0].Hgt=iY2-iY1+1;
  Rect[0].pDrawn=NULL;
  }

// 4.07: 0x417e70
void C4UpdateList::AddPixel(int iX, int iY)
  {
  if (PixCount<C4UL_MaxPixel)
    {
    Pix[PixCount].x=iX; Pix[PixCount].y=iY;
    PixCount++;
    return;
    }
  AddRect(iX,iY,1,1,NULL);
  }

// 4.07: 0x417ed0
void C4UpdateList::Execute()
  {
  int cnt,iRestored=0;
  C4Viewport *cvp=CurrentViewport;
  // Rects
  for (cnt=0; cnt<RectCount; cnt++)
    {
    C4UpdateRect &rRect=Rect[cnt];
    // Objects that were drawn into both buffers need no restore
    if ( (!rRect.pDrawn || !rRect.pDrawn[BufferIndex] || !rRect.pDrawn[!BufferIndex])
      && (rRect.Wdt>0) && (rRect.Hgt>0) )
      {
      // Clip to the view
      if (rRect.x<0) { rRect.Wdt+=rRect.x; rRect.x=0; }
      if (rRect.x+rRect.Wdt>cvp->ViewWdt) rRect.Wdt=cvp->ViewWdt-rRect.x;
      if (rRect.y<0) { rRect.Hgt+=rRect.y; rRect.y=0; }
      if (rRect.y+rRect.Hgt>cvp->ViewHgt) rRect.Hgt=cvp->ViewHgt-rRect.y;
      if ((rRect.Wdt>0) && (rRect.Hgt>0))
        {
        BOOL fBlit=BlitFast(C4Landscape::Surface,X+rRect.x,Y+rRect.y,
                            lpTarget,cvp->OutX+rRect.x,cvp->OutY+rRect.y,rRect.Wdt,rRect.Hgt);
        ScreenUpdate.AddRect(rRect.x,rRect.y,rRect.Wdt,rRect.Hgt,NULL);
        rRect.Drawn=1;
        iRestored++;
        if (ShowUpdateRects)
          DrawFrame(lpTarget,cvp->OutX+rRect.x,cvp->OutY+rRect.y,
                    cvp->OutX+rRect.x+rRect.Wdt-1,cvp->OutY+rRect.y+rRect.Hgt-1,(fBlit!=0)+10);
        }
      }
    }
  // Debug count
  if (ShowUpdateRects)
    {
    sprintf(OSTR,"%d / %d   ",iRestored,RectCount);
    StringOut(OSTR,cvp->OutX,cvp->OutY,6,0,ALeft);
    }
  // Pixels
  if (PixCount)
    {
    LockOutputSurface();
    C4Landscape::LockQBA();
    if (OutputBuffer)
      for (cnt=0; cnt<PixCount; cnt++)
        OutputBuffer[(cvp->OutY+Pix[cnt].y)*OutputPitch+cvp->OutX+Pix[cnt].x]
          = C4Landscape::GetPix(X+Pix[cnt].x,Pix[cnt].y+Y);
    UnLockOutputSurface();
    C4Landscape::UnLockQBA();
    // The restored pixels are screen updates, too
    ScreenUpdate.PixCount=PixCount;
    MemCopy(Pix,ScreenUpdate.Pix,PixCount*sizeof(C4UpdatePix));
    }
  }

// 4.07: 0x418170
bool RectOverlap(int iX1, int iY1, int iWdt1, int iHgt1, int iX2, int iY2, int iWdt2, int iHgt2)
  {
  if (iX1>iX2+iWdt2-1) return false;
  if (iX2>iX1+iWdt1-1) return false;
  if (iY1>iY2+iHgt2-1) return false;
  return iY2<=iY1+iHgt1-1;
  }

// 4.07: 0x4181c0
BOOL C4UpdateList::Overlap(int iX, int iY, int iWdt, int iHgt)
  {
  int cnt;
  for (cnt=0; cnt<RectCount; cnt++)
    if (RectOverlap(Rect[cnt].x,Rect[cnt].y,Rect[cnt].Wdt,Rect[cnt].Hgt,iX,iY,iWdt,iHgt))
      return TRUE;
  for (cnt=0; cnt<PixCount; cnt++)
    if ( (Pix[cnt].x-iX>-1) && (Pix[cnt].x-iX<=iWdt-1)
      && (Pix[cnt].y-iY>-1) && (Pix[cnt].y-iY<=iHgt-1) )
      return TRUE;
  return FALSE;
  }

//------------------------------- Viewport ------------------------------------------

// 4.07: 0x418260
C4Viewport::C4Viewport()
  {
  // (Update[2] constructed)
  Status=0;
  Index=0;
  Player=0;
  Border=0;
  ViewHgt=0;
  ViewY=0; ViewX=0;
  Hgt=0; ViewWdt=0;
  OutY=0; OutX=0;
  PanelRedraw=0;
  Unchanged[1]=0; Unchanged[0]=0;
  Down=Up=Right=Left=-1;
  }

// 4.07: 0x4182c0
C4Viewport *C4Viewport::GetLinkedMaster()
  {
  C4Viewport *cvp=this;
  while (cvp->Status==C4VP_Merged) cvp=&Viewports[cvp->Left];
  return cvp;
  }

// 4.07: 0x4182f0
void C4Viewport::SetStatusRedraw(int iFrames)
  {
  PanelRedraw=Min(PanelRedraw+iFrames,2);
  }

// 4.07: 0x418310
void C4Viewport::SetViewPosition(int iX, int iY)
  {
  ViewX=BoundBy(iX,0,C4Landscape::Width-ViewWdt);
  if (iY<0) { ViewY=0; return; }
  ViewY=Min(iY,C4Landscape::Height-ViewHgt);
  }

// 4.07: 0x418360
void C4Viewport::GetScrollTarget(int &rX, int &rY)
  {
  int iX1=C4Landscape::Width+1,iY1=C4Landscape::Height+1,iX2=-1,iY2=-1;
  // Bounding box of the view targets of this viewport and the ones merged into it
  C4Viewport *cvp=this;
  while (cvp)
    {
    C4Player &rPlr=Game.Players[cvp->Player];
    iX1=Min(iX1,rPlr.ViewX); iY1=Min(iY1,rPlr.ViewY);
    iX2=Max(iX2,rPlr.ViewX); iY2=Max(iY2,rPlr.ViewY);
    C4Viewport *pNext=NULL;
    // 4.07 bug: InitViewports gives the last of one or two viewports a right
    // neighbour index that does not exist, and this reads its Status from
    // behind the array. Port: an index past the array is not merged.
    if (cvp->Right>-1) if (cvp->Right<ViewportCount)
      if (Viewports[cvp->Right].Status==C4VP_Merged)
        pNext=&Viewports[cvp->Right];
    cvp=pNext;
    }
  // Scroll range keeping all targets inside the border
  int iMinX=iX2-ViewWdt+Border;
  int iMinY=iY2-ViewHgt+Border;
  int iMaxX=Max(iMinX,iX1-Border);
  int iMaxY=Max(iMinY,iY1-Border);
  int iX=ViewX;
  if (iX<iMinX) iX=iMinX; else if (iX>iMaxX) iX=iMaxX;
  rX=iX;
  if (ViewY<iMinY) { rY=iMinY; return; }
  rY=Min(ViewY,iMaxY);
  }

// 4.07: 0x418510
void C4Viewport::AdjustPosition()
  {
  if (!Status) return;
  int iX,iY;
  GetScrollTarget(iX,iY);
  // Earthquake shake
  C4Earthquake *pQuake=Game.Weather.GetEarthquake();
  if (pQuake->Active)
    if (Distance(iX+ViewWdt/2,iY+ViewHgt/2,pQuake->x,pQuake->y)<=pQuake->Radius)
      {
      // 4.07?: the C runtime's rand(), shared with the game logic; the integrator must
      // keep the MSVC rand() sequence for replays.
      iX+=-2+rand()%5;
      iY+=-2+rand()%5;
      }
  SetViewPosition(iX,iY);
  }

// 4.07: 0x4185c0
void C4Viewport::CenterOnPlayer()
  {
  if (Status==C4VP_Normal)
    SetViewPosition(Game.Players[Player].ViewX-ViewWdt/2,
                    Game.Players[Player].ViewY-ViewHgt/2);
  }

// 4.07: 0x418610
void C4Viewport::Draw()
  {
  if ((Status>C4VP_Off) && (Status<C4VP_Merged))
    {
    CurrentViewport=this;
    ScreenUpdate.Clear();
    // Restore the landscape: everything if the view moved, else the update list
    C4UpdateList &rUpdate=Update[BufferIndex];
    Unchanged[BufferIndex] = (ViewX==rUpdate.X) && (ViewY==rUpdate.Y);
    if (!Unchanged[BufferIndex])
      BlitFast(C4Landscape::Surface,ViewX,ViewY,lpTarget,OutX,OutY,ViewWdt,ViewHgt);
    else
      rUpdate.Execute();
    // Clip to the view
    SetPrimaryClipper(OutX,OutY,OutX+ViewWdt-1,OutY+ViewHgt-1);
    SetDrawClipper(OutX,OutY,OutX+ViewWdt-1,OutY+ViewHgt-1);
    SetTextClipper(OutX,OutY,ViewWdt,ViewHgt);
    // New update list for this buffer
    rUpdate.Clear();
    rUpdate.X=ViewX;
    rUpdate.Y=ViewY;
    // PXS
    LockOutputSurface();
    C4PXSSystem::Draw();
    UnLockOutputSurface();
    // Objects, cursors, messages
    Game.Draw();
    C4Game::DrawCursors();
    C4GameMessageList::Draw();
    NoPrimaryClipper();
    NoTextClipper();
    NoDrawClipper();
    }
  if (Status)
    {
    // Panel
    if (PanelRedraw>0)
      {
      if (ShowUpdateRects)
        DrawFrame(lpTarget,OutX,OutY+ViewHgt-1,OutX+ViewWdt-1,OutY+Hgt,10);
      C4Facet::DrawFast(fctPanel,lpTarget,OutX,OutY+ViewHgt);
      PanelRedraw--;
      }
    C4GameMessageList::DrawViewport(this);
    DrawPlayerControls();
    }
  }

// 4.07: 0x418840
void C4Viewport::DrawPlayerControls()
  {
  if (!ValidPlr(Player)) return;
  if (!Game.Players[Player].ShowControl) return;
  int iSize=Min(VPWdt/3,ViewHgt/3);
  int iX=VPWdt/2-iSize/2;
  int iY=OutY+15;
  if (Game.Players[Player].ShowControlPos==1)
    {
    iX=VPWdt-iSize-15;
    iY=ViewHgt/2-iSize/2+OutY;
    }
  DrawPlayerControls(Player,OutX+iX,iY,iSize,iSize);
  }

// 4.07: 0x416450
void C4Viewport::DrawPlayerControls(int iPlr, int iX, int iY, int iWdt, int iHgt)
  {
  DWORD dwShowControl=Game.Players[iPlr].ShowControl;
  int iFlashCom=Game.Players[iPlr].FlashCom;
  int iRowHgt=iHgt/4;
  for (int iCtrl=0; iCtrl<10; iCtrl++)
    if (dwShowControl & (1<<iCtrl))
      {
      // Key name (bits 10..19), blinking (bits 20..29)
      DWORD dwName=dwShowControl & (1<<(iCtrl+10));
      if ((dwShowControl & (1<<(iCtrl+20))) && (iTick35>18)) dwName=0;
      const char *szKey=NULL;
      if (dwName) szKey=PlrControlKeyName(iPlr,iCtrl);
      DrawControlKey(iCtrl,szKey,iFlashCom==iCtrl,
                     (iCtrl%3)*(iWdt/3)+iX,(iCtrl/3)*iRowHgt+iY,
                     iWdt/3,iRowHgt);
      }
  }

// 4.07: 0x418930
void C4Viewport::DrawBolt(int iX1, int iY1, int iX2, int iY2)
  {
  // To view coordinates
  iX1-=ViewX; iY1-=ViewY; iX2-=ViewX; iY2-=ViewY;
  if (!( (Inside(iX1,0,ViewWdt-1) || Inside(iX2,0,ViewWdt-1))
      && (Inside(iY1,0,ViewHgt-1) || Inside(iY2,0,ViewHgt-1)) )) return;
  // Polygon (random calls in 4.07 order)
  int vtx[8];
  vtx[0]=iX1+OutX; vtx[1]=iY1+OutY;
  vtx[2]=iX2+OutX; vtx[3]=iY2+OutY;
  vtx[4]=Rnd3()+iX2+OutX;
  vtx[5]=Rnd3()+iY2+OutY;
  vtx[6]=Rnd3()+iX1+OutX;
  vtx[7]=Rnd3()+iY1+OutY;
  DrawPolygon(4,vtx,6);
  // Update
  if (iX2<iX1) Swap(iX1,iX2);
  if (iY2<iY1) Swap(iY1,iY2);
  Update[BufferIndex].AddRect(iX1-5,iY1-5,iX2-iX1+11,iY2-iY1+11,NULL);
  }

// 4.07: 0x418ac0
void C4Viewport::DrawLine(int iX1, int iY1, int iX2, int iY2, BYTE byCol1, BYTE byCol2, BYTE *pDrawn)
  {
  // To view coordinates
  iX1-=ViewX; iX2-=ViewX; iY1-=ViewY; iY2-=ViewY;
  if (!( (Inside(iX1,0,ViewWdt-1) || Inside(iX2,0,ViewWdt-1))
      && (Inside(iY1,0,ViewHgt-1) || Inside(iY2,0,ViewHgt-1)) )) return;
  ::DrawLine(lpTarget,iX1+OutX,iY1+OutY,iX2+OutX,iY2+OutY,byCol1);
  SetPixel(lpTarget,iX1+OutX,iY1+OutY,byCol2);
  // Update
  if (iX2<iX1) Swap(iX1,iX2);
  if (iY2<iY1) Swap(iY1,iY2);
  Update[BufferIndex].AddRect(iX1,iY1,iX2-iX1+1,iY2-iY1+1,pDrawn);
  ScreenUpdate.AddRect(iX1,iY1,iX2-iX1+1,iY2-iY1+1,NULL);
  }

//------------------------------- Current viewport drawing ----------------------------

// 4.07: 0x41a9c0
void DrawFire(int iX, int iY, int iWdt, int iHgt, int iPhase)
  {
  C4Facet::DrawX(fctFire,lpTarget,iPhase%6,iPhase/6,iX,iY,iWdt,iHgt);
  }

// 4.07: 0x41aa10
void DrawVertex(int iX, int iY, BYTE byCol, BOOL fContact)
  {
  C4Viewport *cvp=CurrentViewport;
  if (!Inside(iX,1,cvp->ViewWdt-2) || !Inside(iY,1,cvp->ViewHgt-2)) return;
  DrawHorizontalLine(lpTarget,cvp->OutX+iX-1,cvp->OutX+iX+1,cvp->OutY+iY,byCol);
  DrawVerticalLine(lpTarget,cvp->OutX+iX,cvp->OutY+iY-1,cvp->OutY+iY+1,byCol);
  if (fContact)
    DrawFrame(lpTarget,cvp->OutX+iX-2,cvp->OutY+iY-2,cvp->OutX+iX+2,cvp->OutY+iY+2,6);
  }

// 4.07: 0x41aae0
void DrawViewportText(const char *szText, int iX, int iY, BYTE byCol)
  {
  int iWdt,iHgt;
  TextExtent(szText,iWdt,iHgt);
  TextOut(szText,CurrentViewport->OutX+iX,CurrentViewport->OutY+iY-iHgt,byCol,0,ACenter,TRUE);
  CurrentViewport->Update[BufferIndex].AddRect(iX-iWdt/2-2,iY-iHgt-2,iWdt+4,iHgt+4,NULL);
  }

// 4.07: 0x41ba70
void DrawViewportPix(int iX, int iY, BYTE byCol)
  {
  C4Viewport *cvp=CurrentViewport;
  iX-=cvp->ViewX; iY-=cvp->ViewY;
  if (!Inside(iX,0,cvp->ViewWdt-1) || !Inside(iY,0,cvp->ViewHgt-1)) return;
  if (!OutputBuffer)
    SetPixel(lpTarget,cvp->OutX+iX,cvp->OutY+iY,byCol);
  else
    OutputBuffer[(cvp->OutY+iY)*OutputPitch+cvp->OutX+iX]=byCol;
  cvp->Update[BufferIndex].AddPixel(iX,iY);
  }

// 4.07: 0x41bb20
void DrawViewportEffect(int iX, int iY, int iType, int iPhase, int iSize)
  {
  C4Viewport *cvp=CurrentViewport;
  iX=iX-cvp->ViewX-iSize/2;
  iY=iY-cvp->ViewY-iSize/2;
  if (!Inside(iX,1-iSize,cvp->ViewWdt-1) || !Inside(iY,1-iSize,cvp->ViewHgt-1)) return;
  C4Facet::DrawX(fctEffect[iType],lpTarget,
                 iPhase%EffectPhasesPerRow[iType],iPhase/EffectPhasesPerRow[iType],
                 cvp->OutX+iX,cvp->OutY+iY,iSize,iSize);
  cvp->Update[BufferIndex].AddRect(iX,iY,iSize,iSize,NULL);
  }

// 4.07: 0x41bbf0
void DrawViewportBolt(int iX1, int iY1, int iX2, int iY2)
  {
  CurrentViewport->DrawBolt(iX1,iY1,iX2,iY2);
  }

//------------------------------- Control key names ----------------------------------

// String table ids (C4xLng). 4.07?: names invented.
const WORD IDS_CON_VKEYSET1   = 0x1b5a, // keys 0x01..0x2f
           IDS_CON_VKEYSET2   = 0x1b5b, // keys 0x60..0x91 (num pad, F keys, locks)
           IDS_CON_VKEYSET3   = 0x1b5c, // keys 0xba..0xc0
           IDS_CON_VKEYSET4   = 0x1b5d, // keys 0xdb..0xe2
           IDS_CON_GAMEPAD    = 0x1b59, // "-" for buttons, names for the directions
           IDS_CON_SIDEWINDER = 0x1b5e; // SideWinder button names

// 4.07: 0x416220
const char *VKeyName(WORD wVKey)
  {
  int iKey=wVKey;
  SCopy("Undefined",VKeyNameBuffer);
  if (Inside(iKey,0x01,0x2f))
    SCopySegment(LoadResStr(IDS_CON_VKEYSET1),iKey-0x01,VKeyNameBuffer,'|',20);
  if (Inside(iKey,'0','9') || Inside(iKey,'A','Z'))
    { VKeyNameBuffer[0]=(char)wVKey; VKeyNameBuffer[1]=0; }
  if (Inside(iKey,0x60,0x91))
    SCopySegment(LoadResStr(IDS_CON_VKEYSET2),iKey-0x60,VKeyNameBuffer,'|',20);
  if (Inside(iKey,0xba,0xc0))
    SCopySegment(LoadResStr(IDS_CON_VKEYSET3),iKey-0xba,VKeyNameBuffer,'|',20);
  if (Inside(iKey,0xdb,0xe2))
    SCopySegment(LoadResStr(IDS_CON_VKEYSET4),iKey-0xdb,VKeyNameBuffer,'|',20);
  return VKeyNameBuffer;
  }

// 4.07: 0x416340
const char *ControlKeyName(int iKbdSet, int iControl)
  {
  return VKeyName(Game.Config.Keyboard[iKbdSet][iControl]);
  }

// 4.07: 0x416360
const char *GamePadKeyName(int iGamePad, int iControl)
  {
  SCopySegment(LoadResStr(IDS_CON_GAMEPAD),iControl,GamePadKeyNameBuffer,'|',20);
  if (GamePadKeyNameBuffer[0]=='-')
    {
    if (SideWinderButtonNames)
      {
      SCopySegment(LoadResStr(IDS_CON_SIDEWINDER),Game.Config.Gamepad[iGamePad][iControl]-1,GamePadKeyNameBuffer,'|',20);
      return GamePadKeyNameBuffer;
      }
    sprintf(GamePadKeyNameBuffer,"[%d]",Game.Config.Gamepad[iGamePad][iControl]);
    }
  return GamePadKeyNameBuffer;
  }

// 4.07: 0x416400
const char *PlrControlKeyName(int iPlr, int iControl)
  {
  int iControlSet=Game.Players[iPlr].Control;
  if (Inside(iControlSet,C4P_Control_Keyboard1,C4P_Control_Keyboard4))
    return ControlKeyName(iControlSet,iControl);
  if (Inside(iControlSet,C4P_Control_GamePad1,C4P_Control_GamePad1+3))
    return GamePadKeyName(iControlSet-C4P_Control_GamePad1,iControl);
  return NULL;
  }
