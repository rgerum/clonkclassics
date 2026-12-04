/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Move liquids in the landscape using individual transport spots */

#include <C4Include.h>
#include <C4LandscapeInline.h>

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

// Note: creation optimized using advancing CreatePtr, so sequential
// creation does not keep rescanning the complete set for a free
// slot. (This had caused extreme delays.) This had the effect that
// MMs created by another MM being executed were oftenly executed
// within the same frame repetitiously leading to long distance mass
// movement in no-time. To avoid this, set execution is done in
// opposite direction. We now have have smoothly running masses in
// a mathematical triangular shape with no delays! Since masses are
// running slower and smoother, overall MM counts are much lower,
// hardly ever exceeding 1000.										      October 1997

// 4.07: 0x41dd20
void C4MassMoverSet::Default()
	{
	int cnt;
	for (cnt=0; cnt<C4MassMoverChunk; cnt++) Set[cnt].Mat=MNone;
	Count=0;
	CreatePtr=0;
	}

// 4.07: 0x41dd60
// 4.07? Nothing calls it. Default without resetting CreatePtr (Planet's
// Clear is empty).
void C4MassMoverSet::Clear()
	{
	int cnt;
	for (cnt=0; cnt<C4MassMoverChunk; cnt++) Set[cnt].Mat=MNone;
	Count=0;
	}

// 4.07: 0x41dd80
void C4MassMoverSet::Execute()
	{
	int cnt,speed=2;
	C4MassMover *cmm;
	// Init counts
	Count=0;
	// Execute & count
	for (; speed>0; speed--)
		for (cnt=0,cmm=&(Set[C4MassMoverChunk-1]); cnt<C4MassMoverChunk; cnt++,cmm--)
			if (cmm->Mat!=MNone)
				{ Count++; cmm->Execute(); }
	}

// 4.07: 0x41ddd0
BOOL C4MassMoverSet::Create(int x, int y, BOOL fExecute)
	{
	int cptr=CreatePtr;
	do
		{
		cptr++;
		if (cptr>=C4MassMoverChunk) cptr=0;
		if (Set[cptr].Mat==MNone)
			{
			if (!Set[cptr].Init(x,y)) return FALSE;
			CreatePtr=cptr;
			if (fExecute) Set[cptr].Execute();
			return TRUE;
			}
		}
	while (cptr!=CreatePtr);
	return FALSE;
	}

// 4.07: 0x41de40
BOOL C4MassMover::Init(int tx, int ty)
	{
	// Out of bounds check
	if (!Inside(tx,0,GBackWdt-1) || !Inside(ty,0,GBackHgt-1))
		return FALSE;
	// Check mat
	Mat=GBackMat(tx,ty);
	x=tx; y=ty;
	return (Mat!=MNone);
	}

// 4.07: 0x41ded0
BOOL C4MassMover::Execute()
	{
	int tx,ty;
	C4Material *pMat=&(Game.Material.Map[Mat]);

	// Lost target material
	if (GBackMat(x,y)!=Mat) { Cease(); return FALSE; }

	// Check for transfer target space
	tx=x; ty=y;
	if (!C4Landscape::FindMatPath(tx,ty,+1,pMat->Density,pMat->MaxSlide))
		{
		// Contact material reaction check: corrosion/evaporation
		if (Game.Material.Map[Mat].Corrosive || Game.Material.Map[Mat].Incindiary)
			{
			if (Corrosion(+0,+1)) return TRUE;
			if (Corrosion(-1,+0)) return TRUE;
			if (Corrosion(+1,+0)) return TRUE;
			}

		// Contact material reaction check: incineration
		// 4.07 bug: incinerates at the landscape coordinates (0,1), (-1,0) and
		// (1,0), not next to the mover (as Planet)
		if (Game.Material.Map[Mat].Incindiary)
			{
			if (C4Landscape::Incinerate(+0,+1)) return TRUE;
			if (C4Landscape::Incinerate(-1,+0)) return TRUE;
			if (C4Landscape::Incinerate(+1,+0)) return TRUE;
			}

		// No space, die
		Cease(); return FALSE;
		}

	// Check target space mat for InMatConvert
	if (pMat->InMatConvert!=MNone)
		if (pMat->InMatConvert==GBackMat(tx,ty))
			{
			// Conversion-transfer to PXS
			C4PXSSystem::Create(C4Landscape::ExtractMaterial(x,y),tx,ty);
			return TRUE;
			}

	// Transfer mass
	int iMat=C4Landscape::ExtractMaterial(x,y);
	BYTE byIFT=GBackIFT(tx,ty);
	SBackPix(tx,ty,Mat2PixColRnd(iMat)+byIFT);

	// Create new mover at target
	Game.MassMover.Create(tx,ty,!Rnd3());

	return TRUE;
	}

// 4.07: 0x41e180
BOOL C4MassMover::Corrosion(int dx, int dy)
	{
	int tmat=GBackMat(x+dx,y+dy);
	if (MatValid(tmat))
		if ( (Game.Material.Map[Mat].Incindiary && Game.Material.Map[tmat].Extinguisher)
			|| ((Random(100) < Game.Material.Map[Mat].Corrosive) && (Random(100) < Game.Material.Map[tmat].Corrode)) )
				{
				C4Landscape::ExtractMaterial(x,y);
				ClearBackPix(x+dx,y+dy);
				if (!Random(5)) Smoke(x,y,3+Random(3));
				return TRUE;
				}
	return FALSE;
	}
