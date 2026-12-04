/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Some useful visual effects */

/* 4.07: blast, smoke and bubbles are particles in Game.Effects, not
   objects. The particle types are the constant table EffectType (0x444070,
   C4Globals.cpp). */

#include <C4Include.h>
#include <C4LandscapeInline.h>

//--------------------------------- C4EffectList -----------------------------------------

// 4.07: 0x40e8f0 (TSV: C4PXSSystem::C4PXSSystem)
C4EffectList::C4EffectList()
	{
	for (int cnt=0; cnt<C4MaxEffectParticle; cnt++)
		Particle[cnt].Status=0;
	Count=0;
	}

// 4.07: 0x40e920
void C4EffectList::Clear()
	{
	for (int cnt=0; cnt<C4MaxEffectParticle; cnt++)
		Particle[cnt].Status=0;
	Count=0;
	}

// 4.07: 0x40e940
void C4EffectList::Execute()
	{
	Count=0;
	for (int cnt=0; cnt<C4MaxEffectParticle; cnt++)
		if (Particle[cnt].Status)
			{
			Particle[cnt].Execute();
			Count++;
			}
	}

// 4.07: 0x40e970
void C4EffectList::Draw()
	{
	for (int cnt=0; cnt<C4MaxEffectParticle; cnt++)
		if (Particle[cnt].Status)
			Particle[cnt].Draw();
	}

// 4.07: 0x40e990
BOOL C4EffectList::Create(BYTE byType, int iX, int iY, BYTE bySize, BYTE byPhase)
	{
	for (int cnt=0; cnt<C4MaxEffectParticle; cnt++)
		if (!Particle[cnt].Status)
			{
			Particle[cnt].Set(byType,iX,iY,bySize,byPhase);
			return TRUE;
			}
	return FALSE;
	}

//------------------------------- C4EffectParticle ---------------------------------------

// 4.07: 0x40e9e0
void C4EffectParticle::Clear()
	{
	Status=0;
	}

// 4.07: 0x40e9f0
void C4EffectParticle::Set(BYTE byType, int iX, int iY, BYTE bySize, BYTE byPhase)
	{
	Type=byType;
	x=iX; y=iY;
	Status=1;
	Size=bySize;
	Phase=byPhase;
	Delay=0;
	}

// 4.07: 0x40ea20
void C4EffectParticle::Execute()
	{
	// Animation: next phase every Delay frames, gone after Phases
	Delay++;
	if (Delay>=EffectType[Type].Delay)
		{
		Delay=0;
		Phase++;
		if (Phase>=EffectType[Type].Phases) { Clear(); return; }
		}

	// Movement target
	int tx=x,ty=y;
	if (!iTick2 && EffectType[Type].XJitter)
		tx+=SafeRandom(3)-1;
	if (!EffectType[Type].RandomMove || !SafeRandom(EffectType[Type].RandomMove))
		ty=y+EffectType[Type].YDir;
	if (EffectType[Type].Wind)
		if (Abs(Game.Weather.GetWind(x,y)/5)>iTick10+1)
			tx+=Sign(Game.Weather.GetWind(x,y));

	// Move to target; on solid, slide up out of it
	while ((x!=tx) || (y!=ty))
		{
		int cx=x+Sign(tx-x), cy=y+Sign(ty-y);
		if (GBackSolid(cx,cy))
			{
			C4Landscape::FindMatPath(x,y,-1,26,1000);
			break;
			}
		y=cy; x=cx;
		}

	// Death checks
	// 4.07: DieInLiquid tests density>=25 (liquid or solid), DieOutsideLiquid density<25
	if (EffectType[Type].Die & C4EP_DieInSolid)
		if (GBackSolid(x,y)) { Clear(); return; }
	if (EffectType[Type].Die & C4EP_DieInLiquid)
		if (GBackSemiSolid(x,y)) { Clear(); return; }
	if (EffectType[Type].Die & C4EP_DieOutsideLiquid)
		if (!GBackSemiSolid(x,y)) { Clear(); return; }
	}

// 4.07: 0x40edd0
void C4EffectParticle::Draw()
	{
	DrawViewportEffect(x,y,Type,Phase,Size);
	}

//---------------------------------- Effect functions ------------------------------------

// 4.07: 0x40ee00
void Splash(int tx, int ty, int amt)
  {
  int cnt;
  // Splash bubbles and liquid
  for (cnt=0; cnt<amt; cnt++)
    {
		// 4.07: rand() directly (Planet: Random); the arguments are evaluated
		// right to left, so the y offset is drawn first
		int iRndY=rand()%16;
		int iRndX=rand()%16;
    BubbleOut(tx+iRndX-8,ty+iRndY-6);
    if (GBackLiquid(tx,ty))
			{
			double iydir=(double)-(rand()%250)*0.01;
			double ixdir=(double)(rand()%201-100)*0.01;
			C4PXSSystem::Create(C4Landscape::ExtractMaterial(tx,ty),
													tx,ty-10,
													ixdir,
													iydir);
			}
    }
  // Splash sound
  if (amt>=20) SoundEffect("Splash2",0,100);
  else if (amt>1) SoundEffect("Splash1",0,100);
  }

// 4.07: Config.Smoke 0 all effects, 1 none while the frame rate is low, 2 none
static inline BOOL EffectsWanted()
	{
	return ((Game.Config.Smoke!=1) || !LowFrameRate) && (Game.Config.Smoke!=2);
	}

// 4.07: 0x40ef90
void BubbleOut(int tx, int ty)
  {
	if (!EffectsWanted()) return;
	Game.Effects.Create(C4EP_Bubble,tx,ty,1,0);
  }

// 4.07: 0x40efd0
void Smoke(int tx, int ty, int level)
  {
	if (!EffectsWanted()) return;
	level=BoundBy(level,0,32);
	// 4.07? Max(1,16) is a real call in 4.07; probably Max(1,Phases/3) of the smoke type, folded
	Game.Effects.Create(C4EP_Smoke,tx,ty,(BYTE)level,(BYTE)SafeRandom(Max(1,16)));
  }

// 4.07: 0x40f050
void Explosion(int tx, int ty, int level, C4Object *inobj)
  {
  int grade=BoundBy((level/10)-1,1,3);
  // Sound
  SCopy("Blast*",OSTR); SReplaceChar(OSTR,'*','0'+grade);
  SoundEffect(OSTR,0,100);
	// Check blast containment
  C4Object *container=inobj;
  while (container && !container->Def->ContainBlast) container=container->Contained;
  // Uncontained blast effects
  if (!container)
    {
		// Incinerate landscape
    if (!C4Landscape::Incinerate(tx,ty))
			if (!C4Landscape::Incinerate(tx,ty-10))
				if (!C4Landscape::Incinerate(tx-5,ty-5))
					C4Landscape::Incinerate(tx+5,ty-5);
		// Blast free landscape
		C4Landscape::BlastFree(tx,ty,level,grade);
		// Blast particle
		Game.Effects.Create(C4EP_Blast,tx,ty,(BYTE)(level*2),0);
    }
  // Blast objects
  Game.BlastObjects(tx,ty,level,inobj);
  if (container!=inobj) Game.BlastObjects(tx,ty,level,container);
  }
