/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Controls temperature, wind, and natural disasters */

/* 4.07: the clouds, lightnings, the earthquake and the volcanoes are parts
   of Game.Weather (Planet turned them into the objects FXP1, FXL1, FXQ1 and
   FXV1). 4.07 uses the C runtime's rand() for all of them. Function
   arguments that draw random numbers are evaluated right to left (MSVC);
   the code below draws them into locals in the 1998 order. */

#include <C4Include.h>
#include <C4LandscapeInline.h>
#include <math.h>

// 4.07: Planet's Random, inlined (no call for constant ranges)
static inline int Random(int iRange)
	{
	if (!iRange) return 0;
	return rand()%iRange;
	}

//---------------------------------- C4Earthquake ----------------------------------------

// 4.07: 0x42d420
void C4Earthquake::Default()
	{
	Active=0;
	y=0; x=0;
	Radius=0;
	Duration=0;
	}

// 4.07: 0x42d440
void C4Earthquake::Launch(int iX, int iY, int iRadius, int iDuration)
	{
	x=iX; y=iY;
	Radius=iRadius;
	Duration=iDuration;
	Active=1;
	SoundLevel("Earthquake",iRadius/4);
	}

// 4.07: 0x42d480
void C4Earthquake::Execute()
	{
	if (!Active) return;
	// Time out
	Duration--;
	if (Duration<1) { Stop(); return; }
	// Shake free a crack
	if (!(rand()%3))
		{
		int cx=x+Random(Radius*2+1)-Radius;
		int cy=y+Random(Radius*2+1)-Radius;
		// 4.07: the direction is drawn once, so the crack is a straight line
		int iXDir=rand()%7-3;
		int iYDir=rand()%5-2;
		for (int cnt=0; cnt<20; cnt++)
			{
			C4Landscape::ShakeFree(cx,cy,rand()%8);
			cx+=iXDir;
			cy+=iYDir;
			}
		}
	// Shake objects
	if (!(rand()%10))
		Game.ShakeObjects(x,y,Radius);
	}

// 4.07: 0x42d590
void C4Earthquake::Stop()
	{
	if (!Active) return;
	Active=0;
	SoundLevel("Earthquake",0);
	}

//--------------------------------- C4WeatherTimer ---------------------------------------

// 4.07: 0x42d5b0
void C4WeatherTimer::Default()
	{
	Active=0;
	Counter=0;
	Duration=0;
	Unknown0x8=0;
	Unknown0x4=0;
	}

// 4.07: 0x42d5d0
void C4WeatherTimer::Execute()
	{
	if (Active)
		if (++Counter>=Duration)
			Active=0;
	}

//------------------------------------ C4Cloud -------------------------------------------

// 4.07: 0x42d5f0
C4Cloud::C4Cloud()
	{
	ZeroMem(this,sizeof(C4Cloud));
	}

// 4.07: 0x42d610
void C4Cloud::Init(int iX, int iWidth, int iStrength, int iSpeed, const char *szPrecipitation)
	{
	x=iX;
	Width=iWidth;
	Strength=BoundBy(iStrength,0,100);
	Speed=iSpeed;
	SCopyL(szPrecipitation,Precipitation,C4M_MaxName);
	}

// 4.07: 0x42d660
void C4Cloud::Execute(int iWind, int iTemperature)
	{
	// Precipitation
	if (rand()%50<Strength)
		{
		int iMat=Game.Material.Get(Precipitation);
		if (iMat!=MNone)
			{
			// Water freezes to snow
			if ((iMat==MWater) && (iTemperature<0)) iMat=MSnow;
			int iX=(Random(Width)+x)%GBackWdt;
			C4PXSSystem::Create(iMat,(double)iX,-1.0,0.0,0.0);
			}
		}
	// Drift with the wind
	if (!iTick35)
		{
		x+=(iWind/3)*(Speed+50)/100;
		if (x<0) x=GBackWdt-1;
		if (x>=GBackWdt) x=0;
		}
	}

//---------------------------------- C4Lightning -----------------------------------------

// 4.07: 0x42d750
void C4Lightning::Default()
	{
	Status=0;
	Phase=0;
	YDir=0;
	XDir=0;
	}

// 4.07: 0x42d770
void C4Lightning::Clear()
	{
	Status=0;
	Phase=0;
	}

// 4.07: 0x42d780
BOOL C4Lightning::Launch(int iType, int iX, int iY, int iXDir, int iXRange, int iYDir, int iYRange)
	{
	Status=iType;
	X[0]=iX; Y[0]=iY;
	XDir=iXDir; YDir=iYDir;
	Connected[0]=1;
	XRange=iXRange; YRange=iYRange;
	Phase=1;
	if (!(rand()%5)) SoundEffect("Thunder*",0,100);
	return TRUE;
	}

// 4.07: 0x42d800
void C4Lightning::Execute()
	{
	int cnt;
	// Maximum length reached
	if (Phase>=C4LightningMaxPhase) { Clear(); return; }

	switch (Status)
		{
		case 1: // Growing
			{
			// Next point
			X[Phase]=X[Phase-1]+Random(XRange)+XDir;
			Y[Phase]=Y[Phase-1]+Random(YRange)+YDir;
			Connected[Phase]=0;
			// Blast every second point after the sixth
			if ((Phase>5) && (Phase%2))
				Game.BlastObjects(X[Phase],Y[Phase],5,NULL);
			// Stop at liquid or solid
			if (GBackSemiSolid(X[Phase],Y[Phase])) { Clear(); return; }
			// Strike an attracting object
			if (Phase>7)
				{
				C4Object *pObj;
				if ((pObj=Game.FindObject(C4ID_None,X[Phase]-50,Y[Phase]-50,100,100,OCF_AttractLightning,NULL,NULL,NULL)))
					{
					X[Phase]=pObj->x+pObj->Shape.VtxX[0];
					Y[Phase]=pObj->y+pObj->Shape.VtxY[0];
					Connected[Phase]=1;
					pObj->Call("LightningStrike");
					Status=2;
					}
				}
			// Branch
			if (!(rand()%35))
				{
				Game.Weather.LaunchLightning(1,X[Phase],Y[Phase],XDir,XRange,YDir,YRange);
				Connected[Phase]=1;
				}
			Phase++;
			// Flicker
			for (cnt=0; cnt<Phase; cnt++)
				if (!Connected[cnt])
					{ X[cnt]+=Rnd3(); Y[cnt]+=Rnd3(); }
			break;
			}
		case 2: // Struck
			// Flicker
			for (cnt=0; cnt<Phase; cnt++)
				if (!Connected[cnt])
					{ X[cnt]+=Rnd3(); Y[cnt]+=Rnd3(); }
			// Sparks at the end
			CastObjects(C4Id("SPRK"),1,30,X[Phase-1],Y[Phase-1]);
			if (!iTick35) { Clear(); return; }
			break;
		}
	}

// 4.07: 0x42dac0
void C4Lightning::Draw()
	{
	if (!Status) return;
	for (int cnt=0; cnt<Phase-1; cnt++)
		DrawViewportBolt(X[cnt],Y[cnt],X[cnt+1],Y[cnt+1]);
	}

//----------------------------------- C4Volcano ------------------------------------------

// 4.07: 0x42db00
C4Volcano::C4Volcano()
	{
	Clear();
	}

// 4.07: 0x42db10
void C4Volcano::Clear()
	{
	Status=0;
	}

// 4.07: 0x42db20
void C4Volcano::Launch(int iMat, int iX, int iY, int iSize)
	{
	if (GBackSemiSolid(iX,iY))
		if (MatValid(iMat))
			{
			Status=1;
			Mat=iMat;
			Phase=0;
			x=iX; y=iY;
			Size=iSize;
			SoundEffect("Lava*",0,100);
			}
	}

// 4.07: 0x42dbe0
void DrawVolcanoLine(int mat, int x1, int y1, int x2, int y2, int width)
	{
	if (y2>=y1) return;
	int dx=x2-x1, dy=y2-y1;
	int hwdt=width/2;
	for (int cy=y2; cy<y1; cy++)
		{
		int cx=(cy*dx-y1*dx)/dy+x1;
		for (int tx=cx-hwdt; tx<cx+hwdt; tx++)
			{
			// Keep IFT, random middle shade
			BYTE byCol=Mat2PixCol(mat);
			BYTE byIFT=GBackIFT(tx,cy);
			C4Landscape::SetPix(tx,cy,(BYTE)(Rnd3()+byIFT+byCol+1));
			}
		}
	}

// 4.07: 0x42dcd0
void C4Volcano::Execute()
	{
	switch (Status)
		{
		case 1: // Rising
			{
			if (iTick2) return;
			int ox=x,oy=y;
			x+=rand()%21-10;
			y+=-2-rand()%8;
			// Out of solid, but not in own material: erupt
			if (MatDensity(PixCol2Mat(GBackPix(x,y)))<C4M_Solid)
				if (GBackMat(x,y)!=Mat)
					{ Status=2; Phase=300; }
			// Lava channel
			DrawVolcanoLine(Mat,ox,oy,x,y,Size);
			// Out of landscape
			if (!Inside(x,0,GBackWdt-1) || !Inside(y,0,GBackHgt-1)) Clear();
			// Thinning out
			if (!iTick5) if (--Size<1) Clear();
			// 4.07: no Status check after Clear; the branch may still launch
			if (!(rand()%30))
				{
				int iBranch=Random(Size);
				Size-=iBranch;
				Game.Weather.LaunchVolcano(Mat,x,y,iBranch);
				}
			break;
			}
		case 2: // Erupting
			// Lost own material: stop (4.07: but this frame goes on)
			if (GBackMat(x,y)!=Mat) Clear();
			if (GBackDensity(x,y-3)<C4M_Solid)
				{
				if (!Rnd3())
					C4PXSSystem::Cast(Mat,Size/2,x,y-3,Size*4);
				if (GBackDensity(x,y-3)<C4M_Liquid) if (Size>10)
					if (!(rand()%10))
						{
						BlastCastObjects(C4Id("LAVA"),1,x,y-3);
						SoundEffect("Discharge",0,100);
						}
				}
			if (--Phase<1) Clear();
			break;
		}
	}

//----------------------------------- C4Weather ------------------------------------------

// 4.07: 0x42e050
C4Weather::C4Weather()
	{
	// Members Cloud[], Lightning[] (Default), Earthquake (Default), Volcano[],
	// Timer[] (Default)
	for (int cnt=0; cnt<C4MaxLightning; cnt++) Lightning[cnt].Default();
	Earthquake.Default();
	for (int cnt=0; cnt<C4MaxWeatherTimer; cnt++) Timer[cnt].Default();
	// Default
	TemperatureRange=30;
	Season=0; YearSpeed=0; SeasonDelay=0;
	TargetWind=0; Wind=0;
	Climate=0; Temperature=0;
	EarthquakeLevel=VolcanoLevel=MeteoriteLevel=0;
	CloudCount=0;
	LightningLevel=0;
	}

// 4.07: 0x42e100
void C4Weather::ScenarioInit()
	{
	// Season
	Season=Game.C4S.Weather.StartSeason.Evaluate();
	YearSpeed=Game.C4S.Weather.YearSpeed.Evaluate();
	// Temperature
	Climate=50-Game.C4S.Weather.Climate.Evaluate();
	Temperature=Climate;
	// Wind
	Wind=TargetWind=Game.C4S.Weather.Wind.Evaluate();
	// Clouds
	CloudCount=BoundBy(GBackWdt/500,1,4);
	for (int cnt=0; cnt<CloudCount; cnt++)
		{
		int iSpeed=rand()%100;
		int iRndWidth=rand()%320;
		int iX=Random(GBackWdt);
		Cloud[cnt].Init(iX,
										GBackWdt/CloudCount/4+iRndWidth,
										Game.C4S.Weather.Rain.Evaluate(),
										iSpeed,
										Game.C4S.Weather.Precipitation);
		}
	// Lightning
	LightningLevel=Game.C4S.Weather.Lightning.Evaluate();
	// Disasters
	MeteoriteLevel=Game.C4S.Disasters.Meteorite.Evaluate();
	VolcanoLevel=Game.C4S.Disasters.Volcano.Evaluate();
	EarthquakeLevel=Game.C4S.Disasters.Earthquake.Evaluate();
	}

// 4.07: 0x42e240
void C4Weather::Execute()
	{
	int cnt;
	// Season
	if (!iTick35)
		{
		SeasonDelay+=YearSpeed;
		if (SeasonDelay>=200)
			{
			SeasonDelay=0;
			Season++;
			if (Season>Game.C4S.Weather.StartSeason.Max)
				Season=Game.C4S.Weather.StartSeason.Min;
			}
		}
	// Temperature (4.07: set directly, not stepped)
	// Port: 4.07 computes in x87 extended precision; 0.0628 is the folded 6.28/100.
	if (!iTick35)
		Temperature=Climate-(int)(TemperatureRange*cos((double)Season*0.06280000000000001));
	// Wind
	if (!iTick1000)
		TargetWind=Game.C4S.Weather.Wind.Evaluate();
	if (!iTick3)
		Wind=BoundBy(Wind+Sign(TargetWind-Wind),
								 Game.C4S.Weather.Wind.Min,
								 Game.C4S.Weather.Wind.Max);
	if (!iTick10)
		SoundLevel("Wind",Max(Abs(Wind)-30,0)*2);
	// Weather parts
	for (cnt=0; cnt<CloudCount; cnt++) Cloud[cnt].Execute(Wind,Temperature);
	for (cnt=0; cnt<C4MaxLightning; cnt++) Lightning[cnt].Execute();
	Earthquake.Execute();
	for (cnt=0; cnt<C4MaxVolcano; cnt++) Volcano[cnt].Execute();
	for (cnt=0; cnt<C4MaxWeatherTimer; cnt++) Timer[cnt].Execute();
	// Disaster launch
	if (!iTick10)
		{
		// Meteorite
		if (!(rand()%60))
			if (rand()%100<MeteoriteLevel)
				{
				FIXED fxdir=ftofix((double)(rand()%101-50)*0.1);
				int iX=Random(GBackWdt);
				Game.CreateObject(C4ID_Meteor,NO_OWNER,iX,-10,0,fxdir,0,ftofix(0.2));
				}
		// Lightning
		if (!(rand()%35))
			if (rand()%100<LightningLevel)
				LaunchLightning(1,Random(GBackWdt),0,-20,41,+5,15);
		// Earthquake
		if (!(rand()%50))
			if (rand()%100<EarthquakeLevel)
				{
				int iDuration=rand()%50+30;
				int iRadius=rand()%300+200;
				int iY=Random(GBackHgt);
				int iX=Random(GBackWdt);
				Earthquake.Launch(iX,iY,iRadius,iDuration);
				}
		// Volcano
		if (!(rand()%60))
			if (rand()%100<VolcanoLevel)
				{
				int iSize=BoundBy(15*GBackHgt/500+rand()%10,10,60);
				int iX=Random(GBackWdt);
				LaunchVolcano(Game.Material.Get("Lava"),iX,GBackHgt-1,iSize);
				}
		}
	}

// 4.07: 0x42e610
void C4Weather::Clear()
	{
	Earthquake.Stop();
	}

// 4.07: 0x42e620
BOOL C4Weather::LaunchLightning(int iType, int x, int y, int xdir, int xrange, int ydir, int yrange)
	{
	for (int cnt=0; cnt<C4MaxLightning; cnt++)
		if (!Lightning[cnt].Status)
			return Lightning[cnt].Launch(iType,x,y,xdir,xrange,ydir,yrange);
	return FALSE;
	}

// 4.07: 0x42e680
void C4Weather::Draw()
	{
	for (int cnt=0; cnt<C4MaxLightning; cnt++)
		Lightning[cnt].Draw();
	}

// 4.07: 0x42e6a0
int C4Weather::GetWind(int x, int y)
	{
	if (GBackIFT(x,y)) return 0;
	return Wind;
	}

// 4.07: 0x42e6d0
int C4Weather::GetTemperature()
	{
	return Temperature;
	}

// 4.07: 0x42e6e0
C4Earthquake *C4Weather::GetEarthquake()
	{
	return &Earthquake;
	}

// 4.07: 0x42e6f0
BOOL C4Weather::LaunchVolcano(int mat, int x, int y, int size)
	{
	for (int cnt=0; cnt<C4MaxVolcano; cnt++)
		if (!Volcano[cnt].Status)
			{
			Volcano[cnt].Launch(mat,x,y,size);
			Earthquake.Launch(x,GBackHgt/2,size*10,size);
			return TRUE;
			}
	return FALSE;
	}
