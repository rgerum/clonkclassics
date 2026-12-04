/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Operates viewports, message board and draws the game */

/* 4.07: no C4GraphicsSystem object; the functions work on the globals in
   C4GraphicsSystem.h. Up to four split-screen viewports share the screen.
   With Config.MergeSplitscreens, neighbouring viewports whose players are
   close enough are merged into the left one (MergeViewports). */

#include <C4Include.h>

// 4.07: 0x418c40
BOOL C4GraphicsSystem::InitViewports()
  {
  int iPanelHgt;
  // Viewport count
  if (Game.StartupPlayerCount<1) ViewportCount=1;
  else ViewportCount=Min(Game.StartupPlayerCount,C4MaxViewport);
  if (ViewportCount<1) return FALSE;
  iPanelHgt=PanelHeight[Game.Config.Resolution];
  // Viewport size
  if (ViewportCount<4)
    {
    VPWdt=(Game.Config.ResX/ViewportCount)/4*4;
    VPHgt=Game.Config.ResY-iPanelHgt;
    }
  else
    {
    VPWdt=Game.Config.ResX/2;
    VPHgt=Game.Config.ResY/2;
    }
  ViewportBorder=Min(VPWdt/2,(VPHgt-iPanelHgt)/2);
  if (ViewportBorder>95) ViewportBorder=96;
  // Create viewports
  Viewports=new C4Viewport[ViewportCount];
  if (!Viewports) { ViewportCount=0; return FALSE; }
  // Init viewports
  for (int cnt=0; cnt<ViewportCount; cnt++)
    {
    C4Viewport &rVP=Viewports[cnt];
    iPanelHgt=PanelHeight[Game.Config.Resolution];
    rVP.Status=C4VP_Normal;
    rVP.Index=cnt;
    rVP.Player=cnt;
    rVP.ViewWdt=VPWdt;
    rVP.Hgt=VPHgt;
    rVP.ViewHgt=VPHgt-iPanelHgt;
    rVP.Border=ViewportBorder;
    // Side by side
    if (ViewportCount<4)
      {
      rVP.OutX=cnt*VPWdt;
      rVP.OutY=iPanelHgt;
      if (cnt>0) rVP.Left=cnt-1;
      // 4.07 bug: not cnt<ViewportCount-1; the second of two viewports gets a right
      // neighbour index (2) that does not exist.
      if (cnt<2) rVP.Right=cnt+1;
      C4Facet::Set(rVP.fctPanel,sfcPanel,cnt*VPWdt,iPanelHgt,VPWdt,iPanelHgt);
      }
    // Four quarters
    if (ViewportCount==4)
      {
      int iCol=cnt%2,iRow=cnt/2;
      rVP.OutX=Game.Config.ResX*iCol/2;
      rVP.OutY=Game.Config.ResY*iRow/2;
      if (iCol==0) rVP.Right=cnt+1; else rVP.Left=cnt-1;
      if (iRow==0) rVP.Down=cnt+2; else rVP.Up=cnt-2;
      C4Facet::Set(rVP.fctPanel,sfcPanel,VPWdt*iCol,iRow*iPanelHgt,VPWdt,iPanelHgt);
      }
    DrawPlayerMenu(rVP.Player);
    }
  return TRUE;
  }

// 4.07: 0x418f40
int C4GraphicsSystem::GetMergedViewportCount(int iViewport)
  {
  int iCount=0;
  while (Inside(iViewport,0,ViewportCount-1))
    {
    iViewport=Viewports[iViewport].Right;
    if (!Inside(iViewport,0,ViewportCount-1)) break;
    if (Viewports[iViewport].Status!=C4VP_Merged) break;
    iCount++;
    }
  return iCount;
  }

// 4.07: 0x418fa0
void C4GraphicsSystem::MergeViewports()
  {
  int iStatus[C4MaxViewport];
  int cnt,iVP,iVP2,iCount,iMerged=0,iPanel;
  int iX1,iX2,iY1,iY2;
  BOOL fChanged;
  // Current status: 1 for each active viewport
  for (cnt=0; cnt<ViewportCount; cnt++)
    iStatus[cnt]=(Viewports[cnt].Status>0);
  // Find viewports to merge
  for (iVP=0; iVP<ViewportCount; iVP+=1+iMerged)
    if (iStatus[iVP]>0)
      {
      // 4.07 bug: iY1 starts at Width+1, not Height+1
      iX1=iY1=C4Landscape::Width+1; iX2=iY2=-1;
      iMerged=0; iCount=0;
      for (iVP2=iVP; Inside(iVP2,0,ViewportCount-1); iVP2=Viewports[iVP2].Right)
        {
        C4Player &rPlr=Game.Players[Viewports[iVP2].Player];
        iX1=Min(iX1,rPlr.ViewX); iX2=Max(iX2,rPlr.ViewX);
        iY1=Min(iY1,rPlr.ViewY); iY2=Max(iY2,rPlr.ViewY);
        iPanel=0;
        if (Viewports[iVP2].Status!=C4VP_Merged) iPanel=PanelHeight[Game.Config.Resolution];
        if (iCount>0)
          if (iX2-iX1 < (iCount+1)*VPWdt-2*ViewportBorder-iPanel)
            if (iY2-iY1 < Viewports[iVP2].ViewHgt-ViewportBorder*3/2-iPanel)
              {
              iMerged++;
              iStatus[iVP2]=C4VP_Merged;
              iStatus[iVP]=C4VP_MergeOwner;
              }
        if ((iCount>0) && (iStatus[iVP2]!=C4VP_Merged)) break;
        iCount++;
        }
      }
  // Apply changed status
  fChanged=FALSE;
  for (cnt=0; cnt<ViewportCount; cnt++)
    if (Viewports[cnt].Status>0)
      if (Viewports[cnt].Status!=iStatus[cnt])
        {
        Viewports[cnt].Status=iStatus[cnt];
        Viewports[cnt].ViewWdt=VPWdt;
        Viewports[cnt].Update[0].Clear();
        Viewports[cnt].Update[1].Clear();
        fChanged=TRUE;
        }
  // Widen merge owners
  if (fChanged)
    for (cnt=0; cnt<ViewportCount; cnt++)
      if (Viewports[cnt].Status==C4VP_MergeOwner)
        {
        Viewports[cnt].ViewWdt=(GetMergedViewportCount(cnt)+1)*VPWdt;
        Viewports[cnt].Update[0].Clear();
        Viewports[cnt].Update[1].Clear();
        }
  }

// 4.07: 0x419260
void C4GraphicsSystem::AdjustViewports()
  {
  if (Game.Config.MergeSplitscreens) MergeViewports();
  for (int cnt=0; cnt<ViewportCount; cnt++)
    Viewports[cnt].AdjustPosition();
  }

// 4.07: 0x4192a0
void C4GraphicsSystem::CenterViewports()
  {
  for (int cnt=0; cnt<ViewportCount; cnt++)
    Viewports[cnt].CenterOnPlayer();
  }

// 4.07: 0x4192d0
void C4GraphicsSystem::ColorAnimation()
  {
  BYTE bypBuf[3];
  if (iTick10) return;
  // Rotate the three colors of animated materials, and their IFT colors
  BYTE *bpCol=GamePalette+3*128;
  for (int iMat=0; iMat<Game.Material.Num; iMat++,bpCol+=3*C4M_ColsPerMat)
    if (Game.Material.Map[iMat].ColorAnimation)
      {
      MemCopy(bpCol,bypBuf,3);
      MemCopy(bpCol+3,bpCol,6);
      MemCopy(bypBuf,bpCol+6,3);
      MemCopy(bpCol+3*64,bypBuf,3);
      MemCopy(bpCol+3*64+3,bpCol+3*64,6);
      MemCopy(bypBuf,bpCol+3*64+6,3);
      }
  // Force field color
  GamePalette[3*191+0]=0;
  GamePalette[3*191+1]=0;
  GamePalette[3*191+2]=(BYTE)(SafeRandom(128)+128);
  SetPrimaryPalette(GamePalette);
  }

// 4.07: 0x4193d0
void C4GraphicsSystem::ClearScreenMargin()
  {
  int iMargin[4] = { 8,4,8,4 };
  if (ViewportCount!=3) return;
  lpTarget=lpPrimary;
  DrawBox(lpPrimary,Game.Config.ResX-iMargin[Game.Config.Resolution],0,Game.Config.ResX-1,Game.Config.ResY-1,0);
  lpTarget=lpBack;
  DrawBox(lpBack,Game.Config.ResX-iMargin[Game.Config.Resolution],0,Game.Config.ResX-1,Game.Config.ResY-1,0);
  }

// 4.07: 0x419470
void C4GraphicsSystem::DrawFullscreenBackground()
  {
  SetPrimaryPalette(GamePalette);
  InvalidateStatus();
  for (int cnt=0; cnt<ViewportCount; cnt++)
    {
    DrawPlayerMenu(cnt);
    Viewports[cnt].SetStatusRedraw(2);
    Viewports[cnt].Update[0].Clear();
    Viewports[cnt].Update[1].Clear();
    }
  ClearScreenMargin();
  RedrawBackground=FALSE;
  }

// 4.07: 0x4194f0
void OnSurfaceRestore()
  {
  RedrawBackground=TRUE;
  }

// 4.07: 0x419500
void C4GraphicsSystem::DrawStatus()
  {
  if (!fctStatus.Surface) return;
  lpTarget=fctStatus.Surface;
  InvalidateStatus();
  // Game time
  int iHgt=fctStatus.Hgt/3;
  int iX=fctStatus.Wdt-iHgt*20/3;
  int iY=fctStatus.Hgt/2-iHgt/2;
  DrawBox(lpTarget,iX,iY,iX+5*iHgt-1,iY+iHgt-1,0);
  sprintf(OSTR,"  %02ld:%02ld:%02ld",(long)(GameTime/3600),(long)((GameTime%3600)/60),(long)(GameTime%60));
  SetTextClipper(iX,iY,5*iHgt,iHgt);
  StringOut(OSTR,iX+5*iHgt/2-1,iY+iHgt/2-TextHeight(NULL)/2,6,-1,ACenter);
  NoTextClipper();
  // Statistics
  if (ShowStatistics)
    {
    sprintf(OSTR,"SMP %lu PSE %lu AT-O %lu FPS %02d    ",
            (unsigned long)SolidMaskPutCount,(unsigned long)ScriptCallCount,(unsigned long)ObjectCheckCount,FPS);
    StringOut(OSTR,0,0,LowFrameRate ? 10 : 6,0,ALeft);
    sprintf(OSTR,"MMs: %lu PXS: %lu FX: %lu Objects: %lu Sfx %d (%dK)    ",
            (unsigned long)Game.MassMover.Count,(unsigned long)C4PXSSystem::Count,(unsigned long)Game.Effects.Count,
            (unsigned long)ObjectCount,SoundEffectCount,SoundEffectBytes/1000);
    StringOut(OSTR,0,TextHeight(NULL),6,0,ALeft);
    }
  }

// 4.07: 0x419700
void C4GraphicsSystem::ExecuteSecond()
  {
  if (GameTime==LastSecond) return;
  LastSecond=GameTime;
  DrawStatus();
  FPS=FPSCounter;
  FPSCounter=0;
  ObjectCheckCount=0;
  ScriptCallCount=0;
  SolidMaskPutCount=0;
  LowFrameRate = (FPS<=Game.Config.LowFPS);
  }

// 4.07: 0x4197c0
void C4GraphicsSystem::DistributeLandscapeUpdates()
  {
  int iVP,iBuf,cnt,iX,iY;
  // Pixels
  if (LandscapeUpdate.PixCount)
    for (iVP=0; iVP<ViewportCount; iVP++)
      if (Viewports[iVP].Status)
        for (iBuf=0; iBuf<2; iBuf++)
          {
          C4UpdateList &rUpdate=Viewports[iVP].Update[iBuf];
          for (cnt=0; cnt<LandscapeUpdate.PixCount; cnt++)
            {
            iX=LandscapeUpdate.Pix[cnt].x-rUpdate.X;
            iY=LandscapeUpdate.Pix[cnt].y-rUpdate.Y;
            if (Inside(iX,0,Viewports[iVP].ViewWdt-1) && Inside(iY,0,Viewports[iVP].ViewHgt-1))
              rUpdate.AddPixel(iX,iY);
            }
          }
  // Rects
  if (LandscapeUpdate.RectCount)
    for (iVP=0; iVP<ViewportCount; iVP++)
      if (Viewports[iVP].Status)
        for (iBuf=0; iBuf<2; iBuf++)
          {
          C4UpdateList &rUpdate=Viewports[iVP].Update[iBuf];
          for (cnt=0; cnt<LandscapeUpdate.RectCount; cnt++)
            {
            C4UpdateRect &rRect=LandscapeUpdate.Rect[cnt];
            iX=rRect.x-rUpdate.X;
            iY=rRect.y-rUpdate.Y;
            // 4.07 bug: the bottom test is iY+Hgt>-1 (off by one against the others)
            if ( (iX<Viewports[iVP].ViewWdt) && (iX+rRect.Wdt-1>-1)
              && (iY<Viewports[iVP].ViewHgt) && (iY+rRect.Hgt>-1) )
              rUpdate.AddRect(iX,iY,rRect.Wdt,rRect.Hgt,NULL);
            }
          }
  LandscapeUpdate.Clear();
  }

// 4.07: 0x4199c0
void C4GraphicsSystem::DrawViewports()
  {
  lpTarget=lpBack;
  for (int cnt=0; cnt<ViewportCount; cnt++)
    Viewports[cnt].Draw();
  BlitStatus();
  FPSCounter++;
  }

// 4.07: 0x419a10
BOOL C4GraphicsSystem::Init()
  {
  // Panel surface: viewport panels and status bar
  if (!(sfcPanel=CreateSurface(Game.Config.ResX,PanelHeight[Game.Config.Resolution]*2))) return FALSE;
  if (!InitViewports()) return FALSE;
  InitStatus();
  C4GameMessageList::Default();
  return TRUE;
  }

// 4.07: 0x419a60
void C4GraphicsSystem::Clear()
  {
  if (Viewports) delete [] Viewports;
  Viewports=NULL;
  ViewportCount=0;
  }

// 4.07: 0x419a90
void C4GraphicsSystem::Execute()
  {
  if (RedrawBackground) DrawFullscreenBackground();
  ExecuteSecond();
  AdjustViewports();
  C4GameMessageList::Execute();
  DistributeLandscapeUpdates();
  if (Game.Config.ColorAnimation) ColorAnimation();
  DrawViewports();
  PageFlip();
  Toggle(BufferIndex);
  }

// 4.07: 0x419ae0
char C4GraphicsSystem::ShowFullscreenMessage(const char *szMessage)
  {
  char szBuf[500+1];
  if (!szMessage) return 0;
  SCopyL(szMessage,szBuf,500);
  // Redraw the game
  RedrawBackground=TRUE;
  Execute();
  // Message on the primary surface
  lpTarget=lpPrimary;
  TextOut(szBuf,Game.Config.ResX/2,Game.Config.ResY/2,6,0,ACenter,TRUE);
  RedrawBackground=TRUE;
  SoundEffect("Ding",0,100);
  // The character after the first '(' (4.07 returns it as a short)
  return szBuf[SCharPos('(',szBuf)+1];
  }

// 4.07: 0x41a210
void C4GraphicsSystem::InitLoaderScreen()
  {
  int iResX=Game.Config.ResX,iResY=Game.Config.ResY;
  C4Group hGroup;
  SURFACE sfcLoader=NULL;
  BYTE bpPalette[3*256];
  int iWdt,iHgt;
  if (hGroup.Open(C4Config::AtExePath("Graphics.c4g")))
    {
    // Random loader
    int iCount=hGroup.EntryCount("Loader*.bmp");
    sprintf(OSTR,"Loader%d.bmp",(iCount ? rand()%iCount : 0)+1);
    if (hGroup.AccessEntry(OSTR))
      if ((sfcLoader=GroupReadSurface(hGroup,bpPalette)))
        if (GetSurfaceSize(sfcLoader,iWdt,iHgt))
          {
          SetPrimaryPalette(bpPalette);
          if ((iWdt==320) && (iHgt==264))
            {
            // 320x200 picture with a 320x64 logo below
            Blit(sfcLoader,0,0,320,200,lpTarget,0,0,iResX,iResY,FALSE);
            C4Facet fctLogo;
            C4Facet::Set(fctLogo,sfcLoader,0,200,320,64);
            C4Facet::DrawAspect(fctLogo,lpTarget,0,0,iResX/6,0,iResX*4/6,iResY);
            }
          else
            Blit(sfcLoader,0,0,iWdt,iHgt,lpTarget,0,0,iResX,iResY,FALSE);
          }
    hGroup.Close();
    }
  if (sfcLoader) DestroySurface(sfcLoader);
  }

// 4.07: 0x41a420
void C4GraphicsSystem::InvalidateStatus()
  {
  StatusRedraw=2;
  }

// 4.07: 0x41a430
void C4GraphicsSystem::InitStatus()
  {
  int iMargin[4] = { 8,4,8,4 };
  // No status bar with four viewports
  if (ViewportCount==4) { fctStatus.Surface=NULL; return; }
  int iWdt=Game.Config.ResX;
  if (ViewportCount==3) iWdt=Game.Config.ResX-iMargin[Game.Config.Resolution];
  C4Facet::Set(fctStatus,sfcPanel,0,0,iWdt,StatusHeight[Game.Config.Resolution]);
  C4Facet::DrawTile(fctWood,fctStatus.Surface,fctStatus.X,fctStatus.Y,fctStatus.Wdt,fctStatus.Hgt);
  C4Facet::DrawAspect(fctStatusGraphic,fctStatus.Surface,0,0,fctStatus.X,fctStatus.Y,fctStatus.Wdt,fctStatus.Hgt);
  InvalidateStatus();
  }

// 4.07: 0x41a510
void C4GraphicsSystem::BlitStatus()
  {
  if (fctStatus.Surface && (StatusRedraw>0))
    {
    C4Facet::DrawFast(fctStatus,lpTarget,0,0);
    StatusRedraw--;
    }
  if (ShowFrameCounter)
    {
    sprintf(OSTR,"Frame %u Script %u   ",(unsigned)Game.FrameCounter,(unsigned)Game.ScriptCounter);
    StringOut(OSTR,0,0,6,0,ALeft);
    }
  }
