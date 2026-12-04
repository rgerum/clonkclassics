/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Small member of the landscape class to handle the sky background */

/* 4.07: no instance, no Clear or Save; the surface is destroyed by the
   landscape. Sky bitmaps larger than 50000 bytes are only loaded with
   Config.LargeSkyDefs. */

#include <C4Include.h>
#include <C4LandscapeInline.h>

// 4.07: Planet's Random, inlined
static inline int Random(int iRange)
	{
	if (!iRange) return 0;
	return rand()%iRange;
	}

// 4.07: 0x42c8f0
void C4Sky::SetFadePalette()
  {
  int cnt,iStart,iEnd;
	int *ipColors=Game.C4S.Landscape.SkyDefFade;
  iStart=0; iEnd=19;
  // If colors all zero, use game palette default blue
  if (ipColors[0]+ipColors[1]+ipColors[2]+ipColors[3]+ipColors[4]+ipColors[5]==0)
    {
    MemCopy(GamePalette+3*CSkyDef1,FadePalette,3*C4SkyPaletteColors);
    return;
    }
  // Set start/end colors
  FadePalette[3*iStart+0]=ipColors[0];
  FadePalette[3*iStart+1]=ipColors[1];
  FadePalette[3*iStart+2]=ipColors[2];
  FadePalette[3*iEnd+0]=ipColors[3];
  FadePalette[3*iEnd+1]=ipColors[4];
  FadePalette[3*iEnd+2]=ipColors[5];
  // Fade mean colors
  for (cnt=iStart+1; cnt<iEnd; cnt++)
    {
    FadePalette[3*cnt+0] = FadePalette[3*iStart+0] + ( FadePalette[3*iEnd+0] - FadePalette[3*iStart+0] ) * (cnt-iStart) / (iEnd-iStart+1);
    FadePalette[3*cnt+1] = FadePalette[3*iStart+1] + ( FadePalette[3*iEnd+1] - FadePalette[3*iStart+1] ) * (cnt-iStart) / (iEnd-iStart+1);
    FadePalette[3*cnt+2] = FadePalette[3*iStart+2] + ( FadePalette[3*iEnd+2] - FadePalette[3*iStart+2] ) * (cnt-iStart) / (iEnd-iStart+1);
    }
  }

// 4.07: 0x42ca20
SURFACE C4Sky::CreateColorFadeSky()
  {
  SURFACE nsfc;
  BYTE *sfcbuf,*cpx;
  int sfcpitch;
  int tx,ty,skoln,clayh,ladv,lbcol,stlwdt,skyhgt,horizon;

  skyhgt=GBackHgt;
  stlwdt=64;
  horizon=GBackHgt;

  // Create SkyDef Fade Tile (stdwdt x skyhgt)
  if (!(nsfc=CreateSurface(stlwdt,skyhgt))) return NULL;
  if (!(sfcbuf=LockSurface(nsfc,sfcpitch))) { DestroySurface(nsfc); return NULL; }

  // Fade to horizon
  skoln=CSkyDef2-CSkyDef1-1; clayh=horizon/skoln;
  for (ty=0; ty<horizon; ty++)
    {
    ladv=ty%clayh; lbcol=Min(CSkyDef1+ty/clayh,CSkyDef2-1);
    cpx=sfcbuf+sfcpitch*ty;
    for (tx=0; tx<stlwdt; tx++,cpx++)
      *cpx=lbcol+(SafeRandom(clayh)<ladv);
    }

  // Below horizon
  if (horizon<GBackHgt)
    FillMem(sfcbuf+sfcpitch*horizon,
            sfcpitch*(GBackHgt-horizon),
            CSkyDef2);

  UnLockSurface(nsfc);

	// Set fade colors by scenario core
  SetFadePalette();

  return nsfc;
  }

// 4.07: 0x42cb40
BOOL C4Sky::Init()
  {
  int skylistn,binlen=0;

  if (!Surface)
		{
		// Check for sky bitmap in scenario file
		if (Game.ScenarioFile.AccessEntry("Sky.bmp",&binlen))
			if (Game.Config.LargeSkyDefs || (binlen<50000))
				if ((Surface=GroupReadSurface(Game.ScenarioFile,FadePalette)))
					{
					// Surface loaded, adjust color index
					SurfaceAllowColor(Surface,0,19);
					SurfaceShiftColor(Surface,CSkyDef1);
					}

		// Else, evaluate scenario core landscape sky default list
		if (!Surface)
			{
			// Scan list sections
			SReplaceChar(Game.C4S.Landscape.SkyDef,',',';'); // modifying the C4S here...!
			skylistn=SCharCount(';',Game.C4S.Landscape.SkyDef)+1;
			SCopySegment(Game.C4S.Landscape.SkyDef,Random(skylistn),OSTR,';',0);
			SClearFrontBack(OSTR,' ');
			// Sky tile specified, try load
			if (OSTR[0] && !SEqual(OSTR,"Default"))
				{
				SAppend(".bmp",OSTR);
				// Check for sky tile in scenario file
				if (Game.ScenarioFile.AccessEntry(OSTR,&binlen))
					if (Game.Config.LargeSkyDefs || (binlen<50000))
						Surface=GroupReadSurface(Game.ScenarioFile,FadePalette);
				// Else, check for sky tile in graphics file
				if (!Surface)
					if (Game.GraphicsFile.AccessEntry(OSTR,&binlen))
						if (Game.Config.LargeSkyDefs || (binlen<50000))
							Surface=GroupReadSurface(Game.GraphicsFile,FadePalette);
				// Surface loaded, adjust color index
				if (Surface)
					{
					SurfaceAllowColor(Surface,0,19);
					SurfaceShiftColor(Surface,CSkyDef1);
					}
				}
			}

		// Else, try creating default Surface
		if (!Surface) Surface=CreateColorFadeSky();

		// Failure
		if (!Surface) return FALSE;
		}

	// Copy sky palette to game palette
  MemCopy(FadePalette,GamePalette+3*CSkyDef1,3*C4SkyPaletteColors);

	// Success
  return TRUE;
  }
