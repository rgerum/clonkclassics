/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Create map from dynamic landscape data in scenario */

#include <C4Include.h>

// 4.07 inlines Random as rand()%iRange.
#if __has_include(<StdRandom.h>)
#include <StdRandom.h>
#else
// TODO: StdRandom.h
static inline int Random(int iRange)
	{
	if (!iRange) return 0;
	return rand()%iRange;
	}
#endif

// 4.07: 0x41d630
C4MapCreator::C4MapCreator()
  {
  Reset();
  }

// 4.07: 0x41d640
void C4MapCreator::Reset()
  {
  MapIFT=128;
  MapBuf=NULL;
  MapWdt=MapHgt=MapBufWdt=0;
  Exclusive=-1;
  }

// 4.07: 0x41d660
void C4MapCreator::SetPix(int x, int y, BYTE col)
  {
  // Safety
  if (!Inside(x,0,MapWdt-1) || !Inside(y,0,MapHgt-1)) return;
  // Exclusive
  if (Exclusive>-1) if (GetPix(x,y)!=Exclusive) return;
  // Set pix
  MapBuf[MapBufWdt*y+x]=col;
  }

// 4.07: 0x41d6c0
void C4MapCreator::DrawLayer(int x, int y, int size, BYTE col)
  {
  int cnt,cnt2;
  for (cnt=0; cnt<size; cnt++)
    {
    x+=Random(9)-4; y+=Random(3)-1;
    for (cnt2=Random(3); cnt2<5; cnt2++)
      { SetPix(x+cnt2,y,col); SetPix(x+cnt2+1,y+1,col); }
    }
  }

// 4.07: 0x41d770
BYTE C4MapCreator::GetPix(int x, int y)
  {
  // Safety
  if (!Inside(x,0,MapWdt-1) || !Inside(y,0,MapHgt-1)) return 0;
  // Get pix
  return MapBuf[MapBufWdt*y+x];
  }

// 4.07: 0x41d7b0
// 4.07: the surface and the layer base are always "Earth-Smooth" (Planet
// reads C4SLandscape::Material, which 4.07 does not have). The float
// arithmetic follows the x87 code: float amplitude/phase/period/natural,
// double random curve, 2*pi/100 = 0.06283185307, 20*pi/100 = 0.6283185307.
void C4MapCreator::Create(BYTE *bypBuffer, int iBufWdt,
                          C4SLandscape &rLScape, C4TextureMap &rTexMap,
                          BOOL fLayers, int iPlayerNum)
  {
  BYTE ccol;
  int cx,cy;
  char szLiquid[C4M_MaxDefName+1];
  char szLayer[C4M_MaxDefName+1];

  // Safeties
  if (!bypBuffer) return;
  iPlayerNum=BoundBy(iPlayerNum,1,C4S_MaxPlayer);

  // Set creator variables
  MapBuf=bypBuffer;
  MapBufWdt=iBufWdt;
  rLScape.GetMapSize(MapWdt,MapHgt,iPlayerNum);

  // Reset map (0 is sky)
  ZeroMem(MapBuf,MapBufWdt*MapHgt);

  // Surface
  ccol=rTexMap.GetIndex("Earth-Smooth")+MapIFT;
  float amplitude= (float) rLScape.Amplitude.Evaluate();
  float phase=     (float) rLScape.Phase.Evaluate();
  float period=    (float) rLScape.Period.Evaluate();
  if (rLScape.MapPlayerExtend) period *= iPlayerNum;
  float natural=   (float) rLScape.Random.Evaluate();
  int level0=    Min(MapWdt,MapHgt)/2;
  int maxrange=  level0*3/4;
  double cy_curve,cy_natural; // -1.0 - +1.0 !

  double rnd_cy,rnd_tend; // -1.0 - +1.0 !
  rnd_cy= (double) (Random(2000+1)-1000)*0.001;
  rnd_tend= (double) (Random(200+1)-100)*0.00005;

  for (cx=0; cx<MapWdt; cx++)
    {

    rnd_cy+=rnd_tend;
    rnd_tend-= (double) (Random(100+1)-50)*-0.0001;
    if (rnd_tend>+0.05) rnd_tend=+0.05;
    if (rnd_tend<-0.05) rnd_tend=-0.05;
    if (rnd_cy<-0.5) rnd_tend-=-0.01;
    if (rnd_cy>+0.5) rnd_tend-=0.01;

    cy_natural=natural*rnd_cy*0.01;
    cy_curve=sin(phase*0.06283185307
                 -period*(double)cx*-0.6283185307/(double)MapWdt) * amplitude*0.01;

    cy=level0+BoundBy((int)((float)maxrange*(cy_curve+cy_natural)),
                      -maxrange,+maxrange);

    SetPix(cx,cy,ccol);
    }

  // Raise bottom to surface
  ccol=rTexMap.GetIndex("Earth-Smooth")+MapIFT;
  for (cx=0; cx<MapWdt; cx++)
    for (cy=MapHgt-1; (cy>=0) && !GetPix(cx,cy); cy--)
      SetPix(cx,cy,ccol);

  // Raise liquid level
  Exclusive=0;
  SCopy(rLScape.Liquid,szLiquid,C4M_MaxDefName);
  if (!SCharCount('-',szLiquid)) SAppend("-Smooth",szLiquid);
  ccol=rTexMap.GetIndex(szLiquid);
  int wtr_level=rLScape.LiquidLevel.Evaluate();
  for (cx=0; cx<MapWdt; cx++)
    for (cy=MapHgt*(100-wtr_level)/100; cy<MapHgt; cy++)
      SetPix(cx,cy,ccol);
  Exclusive=-1;

  // Layers
  if (fLayers)
    {

    // Base material
    Exclusive=rTexMap.GetIndex("Earth-Smooth")+MapIFT;

    int cnt,clayer,layer_num,sptx,spty;

    // Process layer name list
    for (clayer=0; clayer<C4MaxNameList; clayer++)
      if (rLScape.Layers.Name[clayer][0])
        {
        // Get layer mat def
        SCopy(rLScape.Layers.Name[clayer],szLayer,C4M_MaxDefName);
        if (!SCharCount('-',szLayer)) SAppend("-Rough",szLayer);
        // Draw layers
        ccol=rTexMap.GetIndex(szLayer)+MapIFT;
        layer_num=rLScape.Layers.Count[clayer];
        layer_num=layer_num*MapWdt*MapHgt/15000;
        for (cnt=0; cnt<layer_num; cnt++)
          {
          // Place layer
          sptx=Random(MapWdt);
          for (spty=0; (spty<MapHgt) && (GetPix(sptx,spty)!=Exclusive); spty++);
          spty+=5+Random((MapHgt-spty)-10);

          DrawLayer(sptx,spty,Random(15),ccol);

          }
        }

    Exclusive=-1;

    }

  }
