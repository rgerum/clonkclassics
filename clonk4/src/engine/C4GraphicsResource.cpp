/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Loads all standard graphics from Graphics.c4g */

#include <C4Include.h>

// 4.07: 0x419b90
SURFACE LoadGraphicsFacet(C4Group &hGroup, const char *szName, C4Facet *pFacet, int iWdt, int iHgt)
  {
  SURFACE sfcSurface;
  SCopy(szName,OSTR);
  DefaultExtension(OSTR,"bmp");
  if (!hGroup.AccessEntry(OSTR)) return NULL;
  if (!(sfcSurface=GroupReadSurface(hGroup,NULL))) return NULL;
  if (pFacet)
    {
    if ((iWdt<=-1) || (iHgt<=-1)) GetSurfaceSize(sfcSurface,iWdt,iHgt);
    C4Facet::Set(*pFacet,sfcSurface,0,0,iWdt,iHgt);
    }
  return sfcSurface;
  }

// 4.07: 0x419c40
BOOL C4GraphicsResource::Init()
  {
  int cnt;
  if (!Game.GraphicsFile.Open(C4Config::AtExePath("Graphics.c4g"))) return FALSE;

  // Resource.bmp
  if (!(sfcResource=LoadGraphicsFacet(Game.GraphicsFile,"Resource",NULL,-1,-1))) return FALSE;
  C4Facet::Set(fctBridge,sfcResource,40,0,40,40);
  C4Facet::Set(fctConstruction,sfcResource,0,0,40,40);
  C4Facet::Set(fctResource0x4942a8,sfcResource,0,120,40,40);
  C4Facet::Set(fctConSign,sfcResource,0,50,16,16);
  C4Facet::Set(fctCursor,sfcResource,32,40,9,13);
  C4Facet::Set(fctEnergy,sfcResource,68,41,11,17);
  C4Facet::Set(fctSelectMark,sfcResource,16,40,16,20);
  C4Facet::Set(fctInside,sfcResource,50,40,17,20);
  C4Facet::Set(fctMagic,sfcResource,230,0,25,34);
  C4Facet::Set(fctStatusGraphic,sfcResource,0,70,250,40);
  C4Facet::Set(fctResource0x493350,sfcResource,0,110,17,15);
  C4Facet::Set(fctFlag,sfcResource,84,40,24,20);
  C4Facet::Set(fctWealth,sfcResource,180,40,24,20);
  C4Facet::Set(fctScore,sfcResource,281,0,39,18);
  C4Facet::Set(fctOptions,sfcResource,152,110,20,20);
  C4Facet::Set(fctHome,sfcResource,0,125,30,20);
  C4Facet::Set(fctArrow,sfcResource,80,0,17,25);
  C4Facet::Set(fctMain,sfcResource,160,0,35,25);
  C4Facet::Set(fctSurrender,sfcResource,120,125,30,20);
  C4Facet::Set(fctCaptain,sfcResource,33,54,12,10);

  // Control.bmp
  if (!(sfcControl=LoadGraphicsFacet(Game.GraphicsFile,"Control",NULL,-1,-1))) return FALSE;
  C4Facet::Set(fctKeyboard,sfcControl,0,0,80,36);
  C4Facet::Set(fctGamepad,sfcControl,0,156,80,36);
  C4Facet::Set(fctCommand,sfcControl,0,60,32,32);
  C4Facet::Set(fctKey,sfcControl,0,92,64,64);

  // Whole bitmaps
  if (!(sfcWood=LoadGraphicsFacet(Game.GraphicsFile,"Wood",&fctWood,-1,-1))) return FALSE;
  if (!(sfcPlank=LoadGraphicsFacet(Game.GraphicsFile,"Plank",&fctPlank,-1,-1))) return FALSE;
  if (!(sfcRanks=LoadGraphicsFacet(Game.GraphicsFile,"Ranks",&fctRank,16,16))) return FALSE;
  if (!(sfcBlast=LoadGraphicsFacet(Game.GraphicsFile,"Blast",&fctEffect[0],40,40))) return FALSE;
  if (!(sfcSmoke=LoadGraphicsFacet(Game.GraphicsFile,"Smoke",&fctEffect[1],32,32))) return FALSE;
  if (!(sfcBubble=LoadGraphicsFacet(Game.GraphicsFile,"Bubble",&fctEffect[2],1,1))) return FALSE;
  if (!(sfcFire=LoadGraphicsFacet(Game.GraphicsFile,"Fire",&fctFire,48,48))) return FALSE;
  RankCount=24;

  // Palette (6 bit values)
  if (!Game.GraphicsFile.AccessEntry("C4.pal")) return FALSE;
  if (!Game.GraphicsFile.Read(GamePalette,3*256)) return FALSE;
  for (cnt=0; cnt<3*256; cnt++) GamePalette[cnt]<<=2;
  // Force field color
  GamePalette[3*191+0]=0;
  GamePalette[3*191+1]=0;
  GamePalette[3*191+2]=255;

  return TRUE;
  }

// 4.07: 0x41a0e0
void C4GraphicsResource::Clear()
  {
  Game.GraphicsFile.Close();
  if (sfcResource) DestroySurface(sfcResource);
  sfcResource=NULL;
  if (sfcControl) DestroySurface(sfcControl);
  sfcControl=NULL;
  if (sfcPanel) DestroySurface(sfcPanel);
  sfcPanel=NULL;
  if (sfcBlast) DestroySurface(sfcBlast);
  sfcBlast=NULL;
  if (sfcSmoke) DestroySurface(sfcSmoke);
  sfcSmoke=NULL;
  if (sfcBubble) DestroySurface(sfcBubble);
  sfcBubble=NULL;
  if (sfcFire) DestroySurface(sfcFire);
  sfcFire=NULL;
  if (C4Landscape::Surface) DestroySurface(C4Landscape::Surface);
  C4Landscape::Surface=NULL;
  if (C4Sky::Surface) DestroySurface(C4Sky::Surface);
  C4Sky::Surface=NULL;
  if (sfcWood) DestroySurface(sfcWood);
  sfcWood=NULL;
  if (sfcPlank) DestroySurface(sfcPlank);
  sfcPlank=NULL;
  if (sfcRanks) DestroySurface(sfcRanks);
  sfcRanks=NULL;
  }
