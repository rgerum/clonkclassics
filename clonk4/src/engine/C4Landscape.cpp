/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Handles landscape and sky */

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

// 4.07: the Open flags live in the scenario core (Planet copies them into
// the landscape in ScenarioInit).
#define LeftOpen   Game.C4S.Landscape.LeftOpen
#define RightOpen  Game.C4S.Landscape.RightOpen
#define TopOpen    Game.C4S.Landscape.TopOpen
#define BottomOpen Game.C4S.Landscape.BottomOpen

//=============================== Material scan (Game.Landscape) ===============================

// 4.07: 0x41bc10
void C4Landscape::Default()
	{
	ClearScanMatCount();
	ScanX=0;
	ScanSpeed=2;
	MatCountValid=FALSE;
	for (int cnt=0; cnt<C4MaxMaterial; cnt++) MatCount[cnt]=0;
	}

// 4.07: 0x41bc40
void C4Landscape::ScenarioInit()
	{
	// Scan settings
	ScanSpeed=BoundBy(Width/500,2,15);
	// Side open scan
	if (Game.C4S.Landscape.AutoScanSideOpen) ScanSideOpen();
	}

// 4.07: 0x41bc80
void C4Landscape::Execute()
	{
	// Landscape scan
	for (int cnt=0; cnt<ScanSpeed; cnt++)
		ExecuteScan();
	}

// 4.07: 0x41bca0
void C4Landscape::ClearScanMatCount()
	{
	for (int cnt=0; cnt<C4MaxMaterial; cnt++) ScanMatCount[cnt]=0;
	}

// 4.07: 0x41bcb0
void C4Landscape::ExecuteScan()
	{
	int cy,mat;
	BYTE temp_conv_done[C4MaxMaterial];
	ZeroMem(temp_conv_done,C4MaxMaterial);

	// Scan landscape column
	for (cy=0; cy<Height; cy++)
		if (MatValid(mat=GBackMat(ScanX,cy)))
			{
			// ScanMatCount
			ScanMatCount[mat]++;
			// Temperature conversion
			if (temp_conv_done[mat]<Game.Material.Map[mat].TempConvStrength)
				{
				int conv_to=MNone;
				// Check below conv
				if (Game.Material.Map[mat].BelowTempConvertTo!=MNone)
					if (Game.Weather.GetTemperature()<Game.Material.Map[mat].BelowTempConvert)
						conv_to=Game.Material.Map[mat].BelowTempConvertTo;
				// Check above conv
				if (Game.Material.Map[mat].AboveTempConvertTo!=MNone)
					if (Game.Weather.GetTemperature()>Game.Material.Map[mat].AboveTempConvert)
						conv_to=Game.Material.Map[mat].AboveTempConvertTo;
				// Conversion
				if (conv_to!=MNone)
					{
					BYTE byIFT=GBackIFT(ScanX,cy);
					SBackPix(ScanX,cy,Mat2PixColRnd(conv_to)+byIFT);
					CheckInstabilityRange(ScanX,cy);
					temp_conv_done[mat]++;
					}
				}
			}

	// Scan advance & rewind
	ScanX++;
	if (ScanX==Width)
		{
		ScanX=0;
		// Set valid matcount
		for (int cnt=0; cnt<C4MaxMaterial; cnt++)
			MatCount[cnt]=ScanMatCount[cnt];
		MatCountValid=TRUE;
		// New count
		ClearScanMatCount();
		}

	}

// 4.07: 0x41be90
void C4Landscape::ScanSideOpen()
	{
	int cy;
	for (cy=0; (cy<Height) && !GBackSemiSolid(0,cy); cy++);
	LeftOpen=cy;
	for (cy=0; (cy<Height) && !GBackSemiSolid(Width-1,cy); cy++);
	RightOpen=cy;
	}

//=============================== Map to landscape ===============================

// 4.07: 0x411d80
// 4.07 draws with rand() (Planet: ChunkyRandom) on the DDrawX target.
void C4Landscape::DrawChunk(int tx, int ty, int wdt, int hgt, BYTE mcol, BYTE top_rough, BYTE side_rough)
	{
	int vtcs[16];
	int rx=Max(wdt/2,1);

	vtcs[0]=tx-Random(rx/2); vtcs[1]=ty-Random(rx/2*top_rough);
	vtcs[2]=tx-Random(rx*side_rough); vtcs[3]=ty+hgt/2;
	vtcs[4]=tx-Random(rx); vtcs[5]=ty+hgt+Random(rx);
	vtcs[6]=tx+wdt/2; vtcs[7]=ty+hgt+Random(2*rx);
	vtcs[8]=tx+wdt+Random(rx); vtcs[9]=ty+hgt+Random(rx);
	vtcs[10]=tx+wdt+Random(rx*side_rough); vtcs[11]=ty+hgt/2;
	vtcs[12]=tx+wdt+Random(rx/2); vtcs[13]=ty-Random(rx/2*top_rough);
	vtcs[14]=tx+wdt/2; vtcs[15]=ty-Random(rx*top_rough);

	DrawPolygon(8,vtcs,mcol);
	}

// 4.07: 0x411f70
void C4Landscape::DrawSmoothOChunk(int tx, int ty, int wdt, int hgt, BYTE mcol, BYTE flip)
	{
	int vtcs[8];
	int rx=Max(wdt/2,1);

	vtcs[0]=tx; vtcs[1]=ty-Random(rx/2);
	vtcs[2]=tx; vtcs[3]=ty+hgt;
	vtcs[4]=tx+wdt; vtcs[5]=ty+hgt;
	vtcs[6]=tx+wdt; vtcs[7]=ty-Random(rx/2);

	if (flip)
		{ vtcs[0]=tx+wdt/2; vtcs[1]=ty+hgt/3; }
	else
		{ vtcs[6]=tx+wdt/2; vtcs[7]=ty+hgt/3; }

	DrawPolygon(4,vtcs,mcol);
	}

// 4.07: 0x412050
// 4.07 zooms the whole map and sets the DDrawX target (lpTarget) to the
// landscape surface for DrawBox and DrawPolygon.
void C4Landscape::ChunkOZoom(SURFACE sfcMap, SURFACE sfcLandscape, int iTexture, int iMaterial)
	{
	int iX,iY,iChunkWidth,iChunkHeight,iToX,iToY;
	int iIFT;
	BYTE *bypMapPixel,*bypMapPixelBelow,*bypMap;
	int iMapPitch,iMapWidth,iMapHeight,iLandscapeWidth,iLandscapeHeight;
	int iChunkType=Game.Material.Map[iMaterial].MapChunkType;
	BYTE byColor=Mat2PixCol(iMaterial);
	// Get map & landscape size
	if (!GetSurfaceSize(sfcMap,iMapWidth,iMapHeight)
		|| !GetSurfaceSize(sfcLandscape,iLandscapeWidth,iLandscapeHeight))
			return;
	// Calculate chunk size
	iChunkWidth=Max(iLandscapeWidth/iMapWidth,1);
	iChunkHeight=Max(iLandscapeHeight/iMapHeight,1)+1;
	// Draw target
	lpTarget=sfcLandscape;
	// Lock map surface
	if (!(bypMap=LockSurface(sfcMap,iMapPitch))) return;
	// Scan map lines
	for (iY=0; iY<iMapHeight; iY++)
		{
		// Map scan line start
		bypMapPixel=bypMap+iMapPitch*iY;
		// Map scan line pixel below
		if (iY<iMapHeight-1) bypMapPixelBelow=bypMapPixel+iMapPitch;
		else bypMapPixelBelow=NULL;
		// Landscape target coordinate vertical
		iToY=iLandscapeHeight*iY/iMapHeight;
		// Scan map line
		for (iX=0; iX<iMapWidth; iX++)
			{
			// Landscape target coordinate horizontal
			iToX=iLandscapeWidth*iX/iMapWidth;
			// Here's a chunk of the texture-material to zoom
			if (((*bypMapPixel) & 127)==iTexture)
				{
				// Determine IFT
				iIFT=0; if (*bypMapPixel>=128) iIFT=IFT;
				// Draw chunk
				switch (iChunkType)
					{
					case C4M_Flat:    DrawBox(lpTarget,iToX,iToY,iToX+iChunkWidth,iToY+iChunkHeight,byColor+iIFT); break;
					case C4M_TopFlat: DrawChunk(iToX,iToY,iChunkWidth,iChunkHeight,byColor+iIFT,0,1); break;
					case C4M_Smooth:  DrawChunk(iToX,iToY,iChunkWidth,iChunkHeight,byColor+iIFT,1,1); break;
					case C4M_Rough:   DrawChunk(iToX,iToY,iChunkWidth,iChunkHeight,byColor+iIFT,1,2); break;
					}
				}
			// Other chunk, check for slope smoothers
			else
				// Smooth chunk & same texture-material below
				if ((iChunkType==C4M_Smooth) && bypMapPixelBelow && (((*bypMapPixelBelow) & 127)==iTexture))
					{
					// Same texture-material on left
					if ((iX>0) && (((*(bypMapPixel-1)) & 127)==iTexture))
						{
						// Determine IFT
						iIFT=0; if (*(bypMapPixel-1)>=128) iIFT=IFT;
						// Draw smoother
						DrawSmoothOChunk(iToX,iToY,iChunkWidth,iChunkHeight,byColor+iIFT,0);
						}
					// Same texture-material on right
					if ((iX<iMapWidth-1) && (((*(bypMapPixel+1)) & 127)==iTexture))
						{
						// Determine IFT
						iIFT=0; if (*(bypMapPixel+1)>=128) iIFT=IFT;
						// Draw smoother
						DrawSmoothOChunk(iToX,iToY,iChunkWidth,iChunkHeight,byColor+iIFT,1);
						}
					}
			// Advance to next scan line pixel
			bypMapPixel++; if (bypMapPixelBelow) bypMapPixelBelow++;
			}
		}

	// Unlock map surface
	UnLockSurface(sfcMap);

	}

// 4.07: 0x4123a0
// Counts all 128 indices, 0 (sky) included.
BOOL C4Landscape::GetTexUsage(SURFACE sfcMap, DWORD *dwpTextureUsage)
	{
	BYTE *bypMap,*bypPixel;
	int iPitch,iWidth,iHeight;
	int iX,iY;
	// No good parameters
	if (!sfcMap || !dwpTextureUsage) return FALSE;
	// Lock map surface
	if (!(bypMap=LockSurface(sfcMap,iPitch,&iWidth,&iHeight))) return FALSE;
	// Zero texture usage list
	for (int cnt=0; cnt<C4M_MaxTexIndex+1; cnt++) dwpTextureUsage[cnt]=0;
	// Scan map pixels
	for (iY=0; iY<iHeight; iY++)
		for (iX=0,bypPixel=bypMap+iPitch*iY; iX<iWidth; iX++,bypPixel++)
			// Count texture map index only (no IFT)
			dwpTextureUsage[(*bypPixel) & C4M_MaxTexIndex]++;
	// Unlock map surface
	UnLockSurface(sfcMap);
	// Done
	return TRUE;
	}

// 4.07: 0x412440
// Indices 1..127 (Planet 1..126).
BOOL C4Landscape::TexOZoom(SURFACE sfcMap, SURFACE sfcLandscape, DWORD *dwpTextureUsage, C4TextureMap &rTextureMap)
	{
	int iIndex,iMaterial;
	const char *szMaterialTexture;
	char szMaterial[C4M_MaxName+1];
	char szTexture[C4M_MaxName+1+4];
	SURFACE sfcTexture;

	// ChunkOZoom all used textures
	for (iIndex=1; iIndex<=C4M_MaxTexIndex; iIndex++)
		if (dwpTextureUsage[iIndex]>0)
			{
			// Find material-texture in texture map by index
			if (!(szMaterialTexture=rTextureMap.GetMaterialTexture(iIndex)))
				{
				// Map index used but not defined
				sprintf(OSTR,LoadResStr(3018),iIndex); // IDS_PRC_NOTEXMAP
				Log(OSTR); return FALSE;
				}
			// Find material in material map by material-texture
			SCopySegment(szMaterialTexture,0,szMaterial,'-',C4M_MaxName);
			if ((iMaterial=Game.Material.Get(szMaterial))==MNone)
				{
				// Material not available
				sprintf(OSTR,LoadResStr(3016),szMaterial); // IDS_PRC_NOMATMAP
				Log(OSTR); return FALSE;
				}
			// Get texture pattern
			sfcTexture=NULL;
			if (SCopySegment(szMaterialTexture,1,szTexture,'-',C4M_MaxName))
				if (!(sfcTexture=rTextureMap.GetTexture(szTexture)))
					{
					// Texture not available
					sprintf(OSTR,LoadResStr(3025),szTexture); // IDS_PRC_NOTEXPAT
					Log(OSTR); return FALSE;
					}
			// Set drawing pattern
			if (sfcTexture)
				if (!DefinePattern(sfcTexture))
					{ Log("Pattern error"); return FALSE; }

			// ChunkOZoom map to landscape
			ChunkOZoom(sfcMap,sfcLandscape,iIndex,iMaterial);

			// Clear drawing pattern
			NoPattern();
			}

	// Done
	return TRUE;
	}

// 4.07: 0x412590
void C4Landscape::SkyToLandscape()
	{
	BlitSurfaceTile(C4Sky::Surface,Surface,0,0,Width,Height);
	}

// 4.07: 0x4125c0
BOOL C4Landscape::MapToLandscape(SURFACE sfcMap, C4TextureMap &rTextureMap)
	{
	// Determine texture usage in map
	DWORD dwTexUsage[C4M_MaxTexIndex+1];
	if (!GetTexUsage(sfcMap,dwTexUsage)) return FALSE;
	// Texture zoom map to landscape
	if (!TexOZoom(sfcMap,Surface,dwTexUsage,rTextureMap)) return FALSE;
	// Done
	return TRUE;
	}

// 4.07: 0x412620
SURFACE C4Landscape::CreateMap(C4TextureMap &rTextureMap)
	{
	SURFACE sfcMap;
	int iWidth=0,iHeight=0;
	BYTE *bpBuffer;
	int iPitch;

	// Create map surface
	Game.C4S.Landscape.GetMapSize(iWidth,iHeight,Game.StartupPlayerCount);
	if (!(sfcMap=CreateSurface(iWidth,iHeight)))
		return NULL;

	// Fill sfcMap
	if ((bpBuffer=LockSurface(sfcMap,iPitch)))
		{
		C4MapCreator MapCreator;
		MapCreator.Create(bpBuffer,iPitch,
		                  Game.C4S.Landscape,rTextureMap,
		                  TRUE,Game.StartupPlayerCount);
		UnLockSurface(sfcMap);
		}

	return sfcMap;
	}

// 4.07: 0x412800
// 4.07: MapZoom is evaluated twice (two random values for width and height),
// the minimum size is 640x480 and must not be smaller than the screen.
// The map surface is not destroyed on failure.
BOOL C4Landscape::Init()
	{
	SURFACE sfcMap=NULL;
	int iMapWidth,iMapHeight;

	// Static map from scenario
	if (Game.ScenarioFile.AccessEntry("Landscape.bmp"))
		sfcMap=GroupReadSurface(Game.ScenarioFile);

	// Dynamic map by scenario
	if (!sfcMap)
		if (!(sfcMap=CreateMap(Game.TextureMap)))
			return FALSE;

	// Calculate landscape size
	GetSurfaceSize(sfcMap,iMapWidth,iMapHeight);
	Width = Game.C4S.Landscape.MapZoom.Evaluate() * iMapWidth;
	Height = Game.C4S.Landscape.MapZoom.Evaluate() * iMapHeight;
	Width = Max(Width,640);
	Height = Max(Height,480);
	Width = (Width/8)*8;

	// Landscape smaller than the screen
	if ((Width<Game.Config.ResX) || (Height<Game.Config.ResY))
		{ Log(LoadResStr(2009)); return FALSE; } // 4.07? IDS_PRC_ (landscape too small)

	// Sky
	if (!C4Sky::Init()) return FALSE;
	if (!GetSurfaceSize(C4Sky::Surface,C4Sky::Width,C4Sky::Height)) return FALSE;

	// Create landscape surface
	if (!(Surface=CreateSurface(Width,Height))) return FALSE;

	// Sky background
	SkyToLandscape();

	// Map to landscape
	if (!MapToLandscape(sfcMap,Game.TextureMap)) return FALSE;

	// Map no longer needed
	DestroySurface(sfcMap);

	// Clear material counts
	for (int cnt=0; cnt<C4MaxMaterial; cnt++) BlastMatCount[cnt]=0;
	for (int cnt=0; cnt<C4MaxMaterial; cnt++) DigMatCount[cnt]=0;

	// Success
	return TRUE;
	}

//=============================== Pixel access ===============================

// 4.07: 0x4129a0
BOOL C4Landscape::LockQBA()
	{
	if (QBAPointer) return TRUE;
	if (!(QBAPointer=LockSurface(Surface,QBAPitch))) return FALSE;
	return TRUE;
	}

// 4.07: 0x4129d0
void C4Landscape::UnLockQBA()
	{
	if (QBAPointer) UnLockSurface(Surface);
	QBAPointer=NULL;
	}

// 4.07: 0x412a00
BYTE C4Landscape::GetPix(int x, int y)
	{
	// Border checks
	if (x<0)
		if (y<LeftOpen) return 0;
		else return Mat2PixCol(MVehic)+1;
	if (x>=Width)
		if (y<RightOpen) return 0;
		else return Mat2PixCol(MVehic)+1;
	if (y<0)
		if (TopOpen) return 0;
		else return Mat2PixCol(MVehic)+1;
	if (y>=Height)
		if (BottomOpen) return 0;
		else return Mat2PixCol(MVehic)+1;
	// Evaluate gback
	if (QBAPointer) return QBAPointer[QBAPitch*y+x];
	return GetPixel(Surface,x,y);
	}

// 4.07: 0x412ae0
BOOL C4Landscape::SetPix(int x, int y, BYTE npix)
	{
	// QBA
	if (QBAPointer)
		{
		if ((x<0) || (y<0) || (x>=Width) || (y>=Height)) return TRUE;
		QBAPointer[QBAPitch*y+x]=npix;
		UpdateLandscapePix(x,y);
		return TRUE;
		}
	// Non-QBA
	UpdateLandscapePix(x,y);
	return SetPixel(Surface,x,y,npix);
	}

// 4.07: 0x412b70
BOOL C4Landscape::CheckInstability(int tx, int ty)
	{
	int mat=GBackMat(tx,ty);
	if (MatValid(mat))
		if (Game.Material.Map[mat].Instable)
			return Game.MassMover.Create(tx,ty);
	return FALSE;
	}

// 4.07: 0x412c00
void C4Landscape::CheckInstabilityRange(int tx, int ty)
	{
	if (!CheckInstability(tx,ty))
		{
		CheckInstability(tx,ty-1);
		CheckInstability(tx-1,ty);
		CheckInstability(tx+1,ty);
		}
	}

// 4.07: 0x412c40
void C4Landscape::ClearPix(int tx, int ty)
	{
	BYTE bcol;
	if (GBackIFT(tx,ty))
		bcol=Mat2PixColRnd(MTunnel)+IFT;
	else
		bcol=(BYTE)BoundBy(GetPixel(C4Sky::Surface,tx%C4Sky::Width,ty%C4Sky::Height),CSkyDef1,CSkyDef2);
	SetPix(tx,ty,bcol);
	}

//=============================== Digging and blasting ===============================

// 4.07: 0x412d10
int C4Landscape::DigFreePix(int tx, int ty)
	{
	int mat=GBackMat(tx,ty);
	if (mat!=MNone)
		if (Game.Material.Map[mat].DigFree)
			ClearPix(tx,ty);
	CheckInstabilityRange(tx,ty);
	return mat;
	}

// 4.07: 0x412da0
int C4Landscape::ShakeFreePix(int tx, int ty)
	{
	int mat=GBackMat(tx,ty);
	if (mat!=MNone)
		if (Game.Material.Map[mat].DigFree)
			{
			ClearPix(tx,ty);
			C4PXSSystem::Create(mat,tx,ty);
			}
	CheckInstabilityRange(tx,ty);
	return mat;
	}

// 4.07: 0x412e50
int C4Landscape::BlastFreePix(int tx, int ty, int grade)
	{
	int mat=GBackMat(tx,ty);
	if (MatValid(mat))
		{
		// Blast Shift
		if (Game.Material.Map[mat].BlastShiftTo!=MNone)
			{
			if (GBackMatColIndex(tx,ty)+grade>=C4M_ColsPerMat)
				{
				BYTE byCol=Mat2PixCol(Game.Material.Map[mat].BlastShiftTo);
				BYTE byIFT=GBackIFT(tx,ty);
				SetPix(tx,ty,byCol+1+Rnd3()+byIFT);
				}
			else
				SetPix(tx,ty,GBackPix(tx,ty)+grade);
			}
		// Blast Free
		if (Game.Material.Map[mat].BlastFree) ClearPix(tx,ty);
		}

	CheckInstabilityRange(tx,ty);

	return mat;
	}

// 4.07: 0x412fc0
// 4.07 only (Planet: C4Object::DigOutMaterialCast). The dig counts are global.
void C4Landscape::DigMaterial2Objects(int tx, int ty, BOOL fRequest)
	{
	for (int cnt=0; cnt<Game.Material.Num; cnt++)
		if (DigMatCount[cnt])
			if (Game.Material.Map[cnt].Dig2Object)
				if (Game.Material.Map[cnt].Dig2ObjectRatio)
					if (fRequest || !Game.Material.Map[cnt].Dig2ObjectOnRequestOnly)
						if (DigMatCount[cnt]>=Game.Material.Map[cnt].Dig2ObjectRatio)
							{
							Game.CreateObject(Game.Material.Map[cnt].Dig2Object,NO_OWNER,tx,ty,Random(360),0,0,0);
							DigMatCount[cnt]=0;
							}
	}

// 4.07: 0x413070
// 4.07: no digging object; counts into DigMatCount and casts objects every
// fifth frame at the bottom of the circle.
void C4Landscape::DigFree(int tx, int ty, int rad, BOOL fRequest)
	{
	int ycnt,xcnt,iLineWidth,iLineY,iMaterial;
	// Dig free
	for (ycnt=-rad; ycnt<rad; ycnt++)
		{
		iLineWidth= (int) sqrt((double)(rad*rad-ycnt*ycnt));
		iLineY=ty+ycnt;
		for (xcnt=-iLineWidth; xcnt<iLineWidth+(iLineWidth==0); xcnt++)
			if (MatValid(iMaterial=DigFreePix(tx+xcnt,iLineY)))
				DigMatCount[iMaterial]++;
		}
	// Dig out material cast
	if (!iTick5) DigMaterial2Objects(tx,ty+rad,fRequest);
	}

// 4.07: 0x413130
void C4Landscape::ShakeFree(int tx, int ty, int rad)
	{
	int ycnt,xcnt,lwdt,dpy;
	// Shake free pixels
	for (ycnt=-rad; ycnt<rad; ycnt++)
		{
		lwdt= (int) sqrt((double)(rad*rad-ycnt*ycnt));
		dpy=ty+ycnt;
		for (xcnt=-lwdt; xcnt<lwdt+(lwdt==0); xcnt++)
			ShakeFreePix(tx+xcnt,dpy);
		}
	}

// 4.07: 0x4131b0
// 4.07: no digging object and no material cast; counts into DigMatCount.
// The callers pass a fifth argument (Planet's fRequest), which is unused.
void C4Landscape::DigFreeRect(int tx, int ty, int wdt, int hgt, BOOL fRequest)
	{
	// Dig free pixels
	int cx,cy,iMaterial;
	for (cx=tx; cx<tx+wdt; cx++)
		for (cy=ty; cy<ty+hgt; cy++)
			if (MatValid(iMaterial=DigFreePix(cx,cy)))
				DigMatCount[iMaterial]++;
	}

// 4.07: 0x413210
void C4Landscape::DigFreeMat(int tx, int ty, int wdt, int hgt, int mat)
	{
	int cx,cy;
	if (MatValid(mat))
		for (cx=tx; cx<tx+wdt; cx++)
			for (cy=ty; cy<ty+hgt; cy++)
				if (GBackMat(cx,cy)==mat)
					DigFreePix(cx,cy);
	}

// 4.07: 0x413440
void C4Landscape::BlastFree(int tx, int ty, int rad, int grade)
	{
	int ycnt,xcnt,lwdt,dpy,mat,cnt;

	// Reset material count
	for (cnt=0; cnt<C4MaxMaterial; cnt++) BlastMatCount[cnt]=0;

	// Blast free pixels
	for (ycnt=-rad; ycnt<=rad; ycnt++)
		{
		lwdt= (int) sqrt((double)(rad*rad-ycnt*ycnt)); dpy=ty+ycnt;
		for (xcnt=-lwdt; xcnt<lwdt+(lwdt==0); xcnt++)
			if (MatValid(mat=BlastFreePix(tx+xcnt,dpy,grade)))
				BlastMatCount[mat]++;
		}

	// Evaluate material count
	for (cnt=0; cnt<Game.Material.Num; cnt++)
		if (BlastMatCount[cnt])
			{

			if (Game.Material.Map[cnt].Blast2Object != C4ID_None)
				if (Game.Material.Map[cnt].Blast2ObjectRatio != 0)
					BlastCastObjects(Game.Material.Map[cnt].Blast2Object,
					                 BlastMatCount[cnt]/Game.Material.Map[cnt].Blast2ObjectRatio,
					                 tx,ty);

			if (Game.Material.Map[cnt].Blast2PXSRatio != 0)
				C4PXSSystem::Cast(cnt,
				                  BlastMatCount[cnt]/Game.Material.Map[cnt].Blast2PXSRatio,
				                  tx,ty,60);
			}

	}

// 4.07: 0x413570
// 4.07: the first density comparison uses the out-of-line PixCol2Mat; the
// changed rect goes into the landscape update region.
void C4Landscape::DrawMaterialRect(int mat, int tx, int ty, int wdt, int hgt)
	{
	int cx,cy;
	for (cy=ty; cy<ty+hgt; cy++)
		for (cx=tx; cx<tx+wdt; cx++)
			if ( (MatDensity(mat)>MatDensity(PixCol2Mat(GBackPix(cx,cy))))
			 || ((MatDensity(mat)==GBackDensity(cx,cy)) && (MatDigFree(mat)<=MatDigFree(GBackMat(cx,cy)))) )
				{
				BYTE byCol=Mat2PixCol(mat);
				SetPix(cx,cy,byCol+GBackIFT(cx,cy));
				}
	UpdateLandscapeRect(tx,ty,wdt,hgt);
	}

// 4.07: 0x4137d0
int PixCol2Mat(BYTE pixc)
	{
	if (pixc<GBM) return MNone;
	int iCol=pixc & (IFT-1);
	if (iCol>Game.Material.Num*C4M_ColsPerMat-1) return MNone;
	return iCol/C4M_ColsPerMat;
	}

// 4.07: 0x413820
// 4.07 also raises vehicle pixels (Planet skips MVehic).
void C4Landscape::RaiseTerrain(int tx, int ty, int wdt)
	{
	int cx,cy;
	BYTE cpix;
	for (cx=tx; cx<tx+wdt; cx++)
		{
		for (cy=ty; (cy+1<GBackHgt) && !GBackSolid(cx,cy+1); cy++);
		if (cy+1<GBackHgt) if (cy-ty<20)
			{
			cpix=GBackPix(cx,cy+1);
			while (cy>=ty) { SetPix(cx,cy,cpix); cy--; }
			}
		}
	}

// 4.07: 0x413930
int C4Landscape::AreaSolidCount(int x, int y, int wdt, int hgt)
	{
	int cx,cy,ascnt=0;
	for (cy=y; cy<y+hgt; cy++)
		for (cx=x; cx<x+wdt; cx++)
			if (GBackSolid(cx,cy))
				ascnt++;
	return ascnt;
	}

// 4.07: 0x413a00
void C4Landscape::FindMatTop(int mat, int &x, int &y)
	{
	int mslide,cslide,tslide; // tslide 0 none 1 left 2 right
	BOOL fLeft,fRight;

	if (!MatValid(mat)) return;
	mslide=Game.Material.Map[mat].MaxSlide;

	do
		{

		// Find upwards slide
		fLeft=TRUE; fRight=TRUE; tslide=0;
		for (cslide=0; (cslide<=mslide) && (fLeft || fRight); cslide++)
			{
			// Left
			if (fLeft)
				if (GBackMat(x-cslide,y)!=mat) fLeft=FALSE;
				else if (GBackMat(x-cslide,y-1)==mat) { tslide=1; break; }
			// Right
			if (fRight)
				if (GBackMat(x+cslide,y)!=mat) fRight=FALSE;
				else if (GBackMat(x+cslide,y-1)==mat) { tslide=2; break; }
			}

		// Slide
		if (tslide==1) { x-=cslide; y--; }
		if (tslide==2) { x+=cslide; y--; }

		}
	while (tslide);

	}

// 4.07: 0x413c30
int C4Landscape::ExtractMaterial(int fx, int fy)
	{
	int mat=GBackMat(fx,fy);
	if (mat==MNone) return MNone;
	FindMatTop(mat,fx,fy);
	ClearPix(fx,fy);
	CheckInstabilityRange(fx,fy);
	return mat;
	}

// 4.07: 0x413cd0
// 4.07 has no bounds check (Planet: Inside(tx,0,Width-1) && Inside(ty,0,Height)).
BOOL C4Landscape::InsertMaterial(int mat, int tx, int ty)
	{
	int mdens;
	if (!MatValid(mat)) return FALSE;
	mdens=MatDensity(mat);

	// Move up above same density
	while (mdens==GBackDensity(tx,ty))
		{
		ty--; if (ty<0) return FALSE;
		// Primitive slide (1)
		if (GBackDensity(tx-1,ty)<mdens) tx--;
		if (GBackDensity(tx+1,ty)<mdens) tx++;
		}

	// Stuck in higher density
	if (GBackDensity(tx,ty)>mdens) return FALSE;

	// Try slide
	while (FindMatSlide(tx,ty,+1,mdens,Game.Material.Map[mat].MaxSlide))
		if (GBackDensity(tx,ty+1)<mdens)
			{ C4PXSSystem::Create(mat,tx,ty); return TRUE; }

	// Insert dead material
	BYTE byIFT=GBackIFT(tx,ty);
	SetPix(tx,ty,Mat2PixColRnd(mat)+byIFT);
	return TRUE;
	}

// Finds the next pixel position moving to desired slide.

// 4.07: 0x414060
BOOL C4Landscape::FindMatPath(int &fx, int &fy, int ydir, int mdens, int mslide)
	{
	int cslide;
	BOOL fLeft=TRUE,fRight=TRUE;

	// One downwards
	if (GBackDensity(fx,fy+ydir)<mdens) { fy+=ydir; return TRUE; }

	// Find downwards slide path
	for (cslide=1; (cslide<=mslide) && (fLeft || fRight); cslide++)
		{
		// Check left
		if (fLeft)
			if (GBackDensity(fx-cslide,fy)>=mdens) // Left clogged
				fLeft=FALSE;
			else if (GBackDensity(fx-cslide,fy+ydir)<mdens) // Left slide okay
				{ fx--; return TRUE; }
		// Check right
		if (fRight)
			if (GBackDensity(fx+cslide,fy)>=mdens) // Right clogged
				fRight=FALSE;
			else if (GBackDensity(fx+cslide,fy+ydir)<mdens) // Right slide okay
				{ fx++; return TRUE; }
		}

	return FALSE;
	}

// Finds the closest immediate slide position.

// 4.07: 0x414380
BOOL C4Landscape::FindMatSlide(int &fx, int &fy, int ydir, int mdens, int mslide)
	{
	int cslide;
	BOOL fLeft=TRUE,fRight=TRUE;

	// One downwards
	if (GBackDensity(fx,fy+ydir)<mdens) { fy+=ydir; return TRUE; }

	// Find downwards slide path
	for (cslide=1; (cslide<=mslide) && (fLeft || fRight); cslide++)
		{
		// Check left
		if (fLeft)
			if (GBackDensity(fx-cslide,fy)>=mdens) // Left clogged
				fLeft=FALSE;
			else if (GBackDensity(fx-cslide,fy+ydir)<mdens) // Left slide okay
				{ fx-=cslide; fy+=ydir; return TRUE; }
		// Check right
		if (fRight)
			if (GBackDensity(fx+cslide,fy)>=mdens) // Right clogged
				fRight=FALSE;
			else if (GBackDensity(fx+cslide,fy+ydir)<mdens) // Right slide okay
				{ fx+=cslide; fy+=ydir; return TRUE; }
		}

	return FALSE;
	}

// 4.07: 0x4146b0
BOOL C4Landscape::Incinerate(int x, int y)
	{
	int mat=GBackMat(x,y);
	if (MatValid(mat))
		if (Game.Material.Map[mat].Inflammable)
			if (Game.CreateObject(C4Id("FLAM"),NO_OWNER,x,y,0,0,0,0))
				return TRUE;
	return FALSE;
	}

//=============================== Landscape update region ===============================

// 4.07: 0x419750
// The region's X/Y (the view position of a viewport list) are reset to 0.
void UpdateLandscapeRect(int tx, int ty, int wdt, int hgt)
	{
	LandscapeUpdate.AddRect(tx,ty,wdt,hgt,NULL);
	LandscapeUpdate.Y=0;
	LandscapeUpdate.X=0;
	}

// 4.07: 0x419790
void UpdateLandscapePix(int tx, int ty)
	{
	LandscapeUpdate.AddPixel(tx,ty);
	LandscapeUpdate.Y=0;
	LandscapeUpdate.X=0;
	}

//=============================== Global landscape functions ===============================

// 4.07: 0x425120
BOOL AboveSemiSolid(int &rx, int &ry) // Nearest free above semi solid
	{
	int cy1=ry,cy2=ry;
	BOOL UseUpwardsNextFree=FALSE,UseDownwardsNextSolid=FALSE;

	while ((cy1>=0) || (cy2<GBackHgt))
		{
		// Check upwards
		if (cy1>=0)
			if (GBackSemiSolid(rx,cy1)) UseUpwardsNextFree=TRUE;
			else if (UseUpwardsNextFree) { ry=cy1; return TRUE; }
		// Check downwards
		if (cy2<GBackHgt)
			if (!GBackSemiSolid(rx,cy2)) UseDownwardsNextSolid=TRUE;
			else if (UseDownwardsNextSolid) { ry=cy2; return TRUE; }
		// Advance
		cy1--; cy2++;
		}

	return FALSE;
	}

// 4.07: 0x4252b0
BOOL AboveSolid(int &rx, int &ry) // Nearest free directly above solid
	{
	int cy1=ry,cy2=ry;

	while ((cy1>=0) || (cy2<GBackHgt))
		{
		// Check upwards
		if (cy1>=0)
			if (!GBackSemiSolid(rx,cy1))
				if (GBackSolid(rx,cy1+1))
					{ ry=cy1; return TRUE; }
		// Check downwards
		if (cy2+1<GBackHgt)
			if (!GBackSemiSolid(rx,cy2))
				if (GBackSolid(rx,cy2+1))
					{ ry=cy2; return TRUE; }
		// Advance
		cy1--; cy2++;
		}

	return FALSE;
	}

// 4.07: 0x425510
BOOL SemiAboveSolid(int &rx, int &ry) // Nearest free/semi above solid
	{
	int cy1=ry,cy2=ry;

	while ((cy1>=0) || (cy2<GBackHgt))
		{
		// Check upwards
		if (cy1>=0)
			if (!GBackSolid(rx,cy1))
				if (GBackSolid(rx,cy1+1))
					{ ry=cy1; return TRUE; }
		// Check downwards
		if (cy2+1<GBackHgt)
			if (!GBackSolid(rx,cy2))
				if (GBackSolid(rx,cy2+1))
					{ ry=cy2; return TRUE; }
		// Advance
		cy1--; cy2++;
		}

	return FALSE;
	}

// 4.07: 0x425770
BOOL FindLiquidHeight(int cx, int &ry, int hgt)
	{
	int cy1=ry,cy2=ry,rl1=0,rl2=0;

	while ((cy1>=0) || (cy2<GBackHgt))
		{
		// Check upwards
		if (cy1>=0)
			if (GBackLiquid(cx,cy1))
				{ rl1++; if (rl1>=hgt) { ry=cy1+hgt/2; return TRUE; } }
			else rl1=0;
		// Check downwards
		if (cy2+1<GBackHgt)
			if (GBackLiquid(cx,cy2))
				{ rl2++; if (rl2>=hgt) { ry=cy2-hgt/2; return TRUE; } }
			else rl2=0;
		// Advance
		cy1--; cy2++;
		}

	return FALSE;
	}

// Starting from rx/ry, searches for a width
// of solid ground. Returns bottom center
// of surface space found.

// 4.07: 0x425940
BOOL FindSolidGround(int &rx, int &ry, int width)
	{
	BOOL fFound=FALSE;

	int cx1,cx2,cy1,cy2,rl1=0,rl2=0;

	for (cx1=cx2=rx,cy1=cy2=ry; (cx1>0) || (cx2<GBackWdt); cx1--,cx2++)
		{
		// Left search
		if (cx1>=0) // Still going
			{
			if (AboveSolid(cx1,cy1)) rl1++; // Run okay
			else rl1=0; // No run
			}
		// Right search
		if (cx2<GBackWdt) // Still going
			{
			if (AboveSolid(cx2,cy2)) rl2++; // Run okay
			else rl2=0; // No run
			}
		// Check runs
		if (rl1>=width) { rx=cx1+rl1/2; ry=cy1; fFound=TRUE; break; }
		if (rl2>=width) { rx=cx2-rl2/2; ry=cy2; fFound=TRUE; break; }
		}

	if (fFound) AboveSemiSolid(rx,ry);

	return fFound;
	}

// 4.07: 0x425a50
BOOL FindSurfaceLiquid(int &rx, int &ry, int width, int height)
	{
	BOOL fFound=FALSE;

	int cx1,cx2,cy1,cy2,rl1=0,rl2=0,cnt;
	BOOL lokay;
	for (cx1=cx2=rx,cy1=cy2=ry; (cx1>0) || (cx2<GBackWdt); cx1--,cx2++)
		{
		// Left search
		if (cx1>0) // Still going
			if (!AboveSemiSolid(cx1,cy1)) cx1=-1; // Abort left
			else
				{
				for (lokay=TRUE,cnt=0; cnt<height; cnt++)	if (!GBackLiquid(cx1,cy1+1+cnt)) lokay=FALSE;
				if (lokay) rl1++; // Run okay
				else rl1=0; // No run
				}
		// Right search
		if (cx2<GBackWdt) // Still going
			if (!AboveSemiSolid(cx2,cy2)) cx2=GBackWdt; // Abort right
			else
				{
				for (lokay=TRUE,cnt=0; cnt<height; cnt++)	if (!GBackLiquid(cx2,cy2+1+cnt)) lokay=FALSE;
				if (lokay) rl2++; // Run okay
				else rl2=0; // No run
				}
		// Check runs
		if (rl1>=width) { rx=cx1+rl1/2; ry=cy1; fFound=TRUE; break; }
		if (rl2>=width) { rx=cx2-rl2/2; ry=cy2; fFound=TRUE; break; }
		}

	if (fFound) AboveSemiSolid(rx,ry);

	return fFound;
	}

// 4.07: 0x425ce0
BOOL FindLiquid(int &rx, int &ry, int width, int height)
	{
	int cx1,cx2,cy1,cy2,rl1=0,rl2=0;

	for (cx1=cx2=rx,cy1=cy2=ry; (cx1>0) || (cx2<GBackWdt); cx1--,cx2++)
		{
		// Left search
		if (cx1>0)
			if (FindLiquidHeight(cx1,cy1,height)) rl1++;
			else rl1=0;
		// Right search
		if (cx2<GBackWdt)
			if (FindLiquidHeight(cx2,cy2,height)) rl2++;
			else rl2=0;
		// Check runs
		if (rl1>=width) { rx=cx1+rl1/2; ry=cy1; return TRUE; }
		if (rl2>=width) { rx=cx2-rl2/2; ry=cy2; return TRUE; }
		}

	return FALSE;
	}

// FindLevelGround: Starting from rx/ry, searches for a width
//                  of solid ground. Extreme distances may not
//                  exceed hrange.
//                  Returns bottom center of surface found.

// 4.07: 0x425dc0
BOOL FindLevelGround(int &rx, int &ry, int width, int hrange)
	{
	BOOL fFound=FALSE;

	int cx1,cx2,cy1,cy2,rh1,rh2,rl1,rl2;

	cx1=cx2=rx; cy1=cy2=ry;
	rh1=cy1; rh2=cy2;
	rl1=rl2=0;

	for (cx1--,cx2++; (cx1>0) || (cx2<GBackWdt); cx1--,cx2++)
		{
		// Left search
		if (cx1>0) // Still going
			if (!AboveSemiSolid(cx1,cy1)) cx1=-1; // Abort left
			else
				if (GBackSolid(cx1,cy1+1) && (Abs(cy1-rh1)<hrange))
					rl1++; // Run okay
				else
					{ rl1=0; rh1=cy1; } // No run

		// Right search
		if (cx2<GBackWdt) // Still going
			if (!AboveSemiSolid(cx2,cy2)) cx2=GBackWdt; // Abort right
			else
				if (GBackSolid(cx2,cy2+1) && (Abs(cy2-rh2)<hrange))
					rl2++; // Run okay
				else
					{ rl2=0; rh2=cy2; } // No run

		// Check runs
		if (rl1>=width) { rx=cx1+rl1/2; ry=cy1; fFound=TRUE; break; }
		if (rl2>=width) { rx=cx2-rl2/2; ry=cy2; fFound=TRUE; break; }
		}

	if (fFound) AboveSemiSolid(rx,ry);

	return fFound;
	}

// Starting from rx/ry, searches for a width of solid level
// ground with structure clearance (category).
// Returns bottom center of surface found.

// 4.07: 0x426010
// 4.07 starts both searches at rx (Planet offsets them by wdt/2) and checks
// the overlap of exactly the structure's rect (Planet: hgt+40, 10 higher).
BOOL FindConSiteSpot(int &rx, int &ry, int wdt, int hgt,
                     DWORD category, int hrange)
	{
	BOOL fFound=FALSE;

	// No hrange limit, use standard smooth surface limit
	if (hrange==-1) hrange=Max(wdt/4,5);

	int cx1,cx2,cy1,cy2,rh1,rh2,rl1,rl2;

	cx1=cx2=rx; cy1=cy2=ry;
	rh1=cy1; rh2=cy2;
	rl1=rl2=0;

	for (cx1--,cx2++; (cx1>0) || (cx2<GBackWdt); cx1--,cx2++)
		{
		// Left search
		if (cx1>0) // Still going
			if (!AboveSemiSolid(cx1,cy1))
				cx1=-1; // Abort left
			else
				if (GBackSolid(cx1,cy1+1) && (Abs(cy1-rh1)<hrange))
					rl1++; // Run okay
				else
					{ rl1=0; rh1=cy1; } // No run

		// Right search
		if (cx2<GBackWdt) // Still going
			if (!AboveSemiSolid(cx2,cy2))
				cx2=GBackWdt; // Abort right
			else
				if (GBackSolid(cx2,cy2+1) && (Abs(cy2-rh2)<hrange))
					rl2++; // Run okay
				else
					{ rl2=0; rh2=cy2; } // No run

		// Check runs & object overlap
		if (rl1>=wdt) if (cx1>0)
			if (!Game.OverlapObject(cx1,cy1-hgt,wdt,hgt,category))
				{ rx=cx1+wdt/2; ry=cy1; fFound=TRUE; break; }
		if (rl2>=wdt) if (cx2<GBackWdt)
			if (!Game.OverlapObject(cx2-wdt,cy2-hgt,wdt,hgt,category))
				{ rx=cx2-wdt/2; ry=cy2; fFound=TRUE; break; }
		}

	if (fFound) AboveSemiSolid(rx,ry);

	return fFound;
	}

// Returns FALSE on any solid pix in path.

// 4.07: 0x4262f0 (not split out by Ghidra)
static BOOL PathFreePix(int x, int y, int par)
	{
	return !GBackSolid(x,y);
	}

// 4.07: 0x426380
BOOL PathFree(int x1, int y1, int x2, int y2, int *ix, int *iy)
	{
	return ForLine(x1,y1,x2,y2,&PathFreePix,0,ix,iy);
	}
