/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Pixel Sprite system for tiny bits of moving material */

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

// 4.07: 0x4288d0
// 4.07 has no MatValid(Mat) safety check at the start (Planet has).
void C4PXS::Execute()
	{
	int ctx,cty,inmat;

	// Out of bounds
	if ((x<0) || (x>=GBackWdt) || (y<-10) || (y>=GBackHgt))
		{ Deactivate(); return; }

	// InMat
	if (MatValid(inmat=GBackMat((int)x,(int)y)))
		{
		// InMatConvert
		if (Game.Material.Map[Mat].InMatConvert==inmat)
			if (!MatValid(Mat=Game.Material.Map[Mat].InMatConvertTo))
				{ Deactivate(); return; }
		// Incindiary vs. Extinguisher
		if ((Game.Material.Map[Mat].Incindiary && Game.Material.Map[inmat].Extinguisher)
		 || (Game.Material.Map[Mat].Extinguisher && Game.Material.Map[inmat].Incindiary))
			{
			ClearBackPix((int)x,(int)y);
			Deactivate();
			if (!Rnd3()) Smoke((int)x,(int)y,3);
			if (!Rnd3()) SoundEffect("Pshshsh",0,100);
			return;
			}
		}

	// Gravity
	ydir-=(double)GravAccel*-1.52587890625e-05; // 4.07: fixtof as a multiplication

	// Speed bounds
	double maxspeed=(double)Game.Material.Map[Mat].MaxAirSpeed*0.1;
	if (xdir<-maxspeed) xdir=-maxspeed; if (xdir>+maxspeed) xdir=+maxspeed;
	if (ydir<-maxspeed) ydir=-maxspeed; if (ydir>+maxspeed) ydir=+maxspeed;

	// Movement target
	// 4.07: wind*drift*0.0005 (Planet: wind/20*drift/100)
	double wdrift= (double) Game.Weather.GetWind((int)x,(int)y)
	               * (double) Game.Material.Map[Mat].WindDrift * 0.0005;

	double ctcox = wdrift + xdir + x;
	double ctcoy = ydir + y;
	if (!Rnd3()) if (Game.Material.Map[Mat].WindDrift>=50)
		// Wind updrift
		ctcoy -= wdrift;

	// Movement & contact
	if (GBackDensity((int)ctcox,(int)ctcoy)<Game.Material.Map[Mat].Density)
		// Free movement
		{ x=ctcox; y=ctcoy; return; }

	// Contact: Stop
	xdir=ydir=0.0;

	// Incindiary mats smoke on contact
	if (Game.Material.Map[Mat].Incindiary)
		if (!Random(25)) Smoke( (int) x, (int) y, 4+Rnd3() );

	// Move by mat path/slide
	ctx = (int) x; cty = (int) y;
	if (C4Landscape::FindMatSlide(ctx,cty,+1,Game.Material.Map[Mat].Density,Game.Material.Map[Mat].MaxSlide))
		{ x=ctx; y=cty; return; }

	// Dead contact material reaction check: corrosion
	if (Game.Material.Map[Mat].Corrosive)
		{
		ctx = (int) x; cty = (int) y;
		int tmat=GBackMat(ctx,cty+1);
		if (MatValid(tmat))
			if (Random(100) < Game.Material.Map[Mat].Corrosive)
				if (Random(100) < Game.Material.Map[tmat].Corrode)
					{
					ClearBackPix(ctx,cty+1);
					if (!Random(5)) Smoke(ctx,cty,3+Random(3));
					if (!Random(20)) SoundEffect("Corrode",0,100);
					Deactivate(); return;
					}
		}

	// Dead contact material reaction check: incineration
	if (Game.Material.Map[Mat].Incindiary)
		if (C4Landscape::Incinerate((int)x,(int)y+1))
			{	Deactivate(); return; }

	// Else: dead
	C4Landscape::InsertMaterial(Mat,(int)x,(int)y);
	Deactivate(); return;

	}

// 4.07: 0x428e90
void C4PXS::Deactivate()
	{
	Mat=MNone;
	}

// 4.07: 0x428780
// 4.07: Chunk[0] is a static buffer, so New never fails for the first 500.
void C4PXSSystem::Default()
	{
	int cnt;
	for (cnt=1; cnt<PXSMaxChunk; cnt++) Chunk[cnt]=NULL;
	Chunk[0]=FirstChunk;
	for (cnt=0; cnt<PXSChunkSize; cnt++) Chunk[0][cnt].Mat=MNone;
	Initialized=TRUE;
	}

// 4.07: 0x4287c0
void C4PXSSystem::Clear()
	{
	if (!Initialized) return;
	for (int cnt=1; cnt<PXSMaxChunk; cnt++)
		if (Chunk[cnt])
			{ delete [] Chunk[cnt]; Chunk[cnt]=NULL; }
	}

// 4.07: 0x428800
C4PXS* C4PXSSystem::New()
	{
	int cnt,cnt2;
	C4PXS *pxp;
	// Check chunks for available space
	for (cnt=0; cnt<PXSMaxChunk; cnt++)
		{
		// Create new chunk if necessary
		if (!Chunk[cnt])
			{
			if (!(Chunk[cnt]=new C4PXS[PXSChunkSize])) return NULL;
			for (cnt2=0; cnt2<PXSChunkSize; cnt2++) Chunk[cnt][cnt2].Mat=MNone;
			}
		// Check this chunk for space
		for (cnt2=0,pxp=Chunk[cnt]; cnt2<PXSChunkSize; cnt2++,pxp++)
			if (pxp->Mat==MNone)
				return pxp;
		}
	return NULL;
	}

// 4.07: 0x428860
BOOL C4PXSSystem::Create(int mat, double ix, double iy, double ixdir, double iydir)
	{
	C4PXS *pxp;
	if (!MatValid(mat)) return FALSE;
	if (!(pxp=New())) return FALSE;
	pxp->Mat=mat;
	pxp->x=ix; pxp->y=iy;
	pxp->xdir=ixdir; pxp->ydir=iydir;
	return TRUE;
	}

// 4.07: 0x428ea0
// 4.07: counts into the global Count and never frees Chunk[0] (the static buffer).
void C4PXSSystem::Execute()
	{
	// Execute all valid pxs objects
	int cnt,cnt2;
	C4PXS *pxp;
	BOOL fChunkEmpty;
	Count=0;
	for (cnt=0; cnt<PXSMaxChunk; cnt++)
		if (Chunk[cnt])
			{
			// Execute chunk pxs, check for empty
			fChunkEmpty=TRUE;
			for (cnt2=0,pxp=Chunk[cnt]; cnt2<PXSChunkSize; cnt2++,pxp++)
				if (pxp->Mat!=MNone)
					{
					pxp->Execute();
					fChunkEmpty=FALSE;
					Count++;
					}
			// Delete empty chunks
			if (fChunkEmpty && (cnt>0))
				{ delete [] Chunk[cnt]; Chunk[cnt]=NULL; }
			}
	}

// 4.07: 0x428f10
// 4.07 calls Rnd3 for every PXS drawn, so drawing moves the game's Rnd3
// pointer (4.07 bug: the game state depends on how often it is drawn).
void C4PXSSystem::Draw()
	{
	int cnt,cnt2;
	C4PXS *pxp;
	for (cnt=0; cnt<PXSMaxChunk; cnt++)
		if (Chunk[cnt])
			for (cnt2=0,pxp=Chunk[cnt]; cnt2<PXSChunkSize; cnt2++,pxp++)
				if (pxp->Mat!=MNone)
					{
					BYTE byCol=Mat2PixCol(pxp->Mat)+Rnd3()+1;
					DrawViewportPix((int)pxp->x,(int)pxp->y,byCol);
					}
	}

// 4.07: 0x428f90
// The ydir random number is drawn before the xdir one (MSVC evaluates the
// arguments right to left).
void C4PXSSystem::Cast(int mat, int num, int tx, int ty, int level)
	{
	int cnt;
	for (cnt=0; cnt<num; cnt++)
		{
		int iRndY=Random(level+1);
		int iRndX=Random(level+1);
		Create(mat,
		       tx,ty,
		       (double)(iRndX-level/2)*0.1,
		       (double)(iRndY-level)*0.1);
		}
	}
