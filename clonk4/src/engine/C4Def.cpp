/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Object definition */

/* C4DefCore::Load and LoadActMapFromBuffer are port helpers for the core
   parts of C4Def::Load (the c4dump tool and the tests use them). */

#include <C4Include.h>

// 4.07: 0x445cd8
const char *ProcedureName[C4D_MaxDFA]={ "WALK",
																				"FLIGHT",
																				"KNEEL",
																				"SCALE",
																				"HANGLE",
																				"DIG",
																				"SWIM",
																				"THROW",
																				"BRIDGE",
																				"BUILD",
																				"PUSH",
																				"CHOP",
																				"LIFT",
																				"FLOAT",
																				"ATTACH",
																				"FIGHT",
																				"CONNECT" };

//-------------------------------- C4ActionDef ----------------------------------------------

// 4.07: 0x40dd40
// 4.07: a cdecl function taking the action; called by C4Def::Load for each
// action after reading ActMap.c4b. If several names matched, the last wins.
void C4ActionDef::ResolveProcedure()
	{
	Procedure=DFA_NONE;
	for (int cnt=0; cnt<C4D_MaxDFA; cnt++)
		if (SEqual(ProcedureName,::ProcedureName[cnt]))
			Procedure=cnt;
	}

// Port: the ActMap.c4b part of C4Def::Load (0x40def0) on a memory buffer.
// 4.07 there: AccessEntry("ActMap.c4b",&iSize); the size must be a multiple
// of sizeof(C4ActionDef); ActMap=new[iSize]; Read; ActNum=iSize/0x16c;
// ResolveProcedure for each action. NextAction is not mapped (it is stored
// as an index in the file).
C4ActionDef *LoadActMapFromBuffer(const BYTE *bpBuf, size_t iSize, int &rActNum)
	{
	C4ActionDef *pActMap;
	rActNum=0;
	if (!bpBuf) return NULL;
	if (iSize % sizeof(C4ActionDef)) return NULL;
	int iActNum = (int) (iSize / sizeof(C4ActionDef));
	if (!(pActMap = new C4ActionDef[iActNum ? iActNum : 1])) return NULL;
	memcpy(pActMap,bpBuf,iSize);
	rActNum=iActNum;
	for (int cnt=0; cnt<rActNum; cnt++)
		pActMap[cnt].ResolveProcedure();
	return pActMap;
	}

//-------------------------------- C4DefCore ----------------------------------------------

// 4.07: 0x40dd80
C4DefCore::C4DefCore()
	{
	Default();
	}

// 4.07: 0x40dda0
// 4.07 clears the whole core; Planet sets each field (and names it "Undefined").
void C4DefCore::Default()
	{
	ZeroMem(this,sizeof(C4DefCore));
	Ver1=1; Ver2=6;
	id=C4ID_None;
	SCopy("New Definition",Name);
	Shape.AttachMat=-1;
	}

// 4.07: part of C4Def::Load (0x40def0)
// 4.07 reads the core inline there; the function is reconstructed for the
// port. C4Def::Load copies the group's maker name before this.
BOOL C4DefCore::Load(C4Group &hGroup)
	{
	int iSize;
	if (!hGroup.AccessEntry("C4DefCore.c4b",&iSize)) return FALSE;
	if (iSize!=sizeof(C4DefCore)) return FALSE;
	if (!hGroup.Read(this,sizeof(C4DefCore))) return FALSE;
	if ((Ver1!=1) || (Ver2!=6)) return FALSE;
	return TRUE;
	}

// Port: the checks of Load on a memory buffer.
BOOL C4DefCore::LoadFromBuffer(const BYTE *bpBuf, size_t iSize)
	{
	if (!bpBuf || iSize!=sizeof(C4DefCore)) return FALSE;
	memcpy(this,bpBuf,sizeof(C4DefCore));
	return Valid();
	}

// Port: the version check of C4Def::Load (1.6).
BOOL C4DefCore::Valid()
	{
	return (Ver1==1) && (Ver2==6);
	}

//-------------------------------- C4Def ----------------------------------------------

// 4.07: 0x40ddf0
// Planet's Default() inlined.
C4Def::C4Def()
	{
	Picture=NULL;
	Image=NULL;
	for (int cnt=0; cnt<C4MaxColor; cnt++)
		{
		Bitmap[cnt]=NULL;
		MainFace[cnt].Surface=NULL;
		MainFace[cnt].X=MainFace[cnt].Y=MainFace[cnt].Wdt=MainFace[cnt].Hgt=0;
		}
	Script=NULL;
	Desc=NULL;
	ActNum=0;
	ActMap=NULL;
	Next=NULL;
	LoadFlag40=FALSE;
	Maker[0]=0;
	}

// 4.07: 0x40de60
// 4.07 leaves the pointers set (Clear is followed by delete everywhere).
// Port: Script, Desc and ActMap are new[] arrays here (4.07 used plain
// operator new/delete).
void C4Def::Clear()
	{
	int cnt;
	if (Picture) DeleteBitmap(Picture);
	if (Image) DeleteBitmap(Image);
	for (cnt=0; cnt<C4MaxColor; cnt++)
		if (Bitmap[cnt]) DestroySurface(Bitmap[cnt]);
	if (Script) delete [] Script;
	if (ActMap) delete [] ActMap;
	if (Desc) delete [] Desc;
	}

// 4.07: 0x40def0
// The core, Graphics.bmp (bitmap, picture and image), ActMap.c4b,
// C4Script.c, the language name from Names.txt and Desc%s.txt. Bitmap[1..3]
// are copies of Bitmap[0] with the player color range 0x20..0x27 shifted by
// 8, 16 and 24 (only for ColorByOwner); Bitmap[0] is shifted by 0.
BOOL C4Def::Load(C4Group &hGroup, const char *szName, DWORD dwLoadWhat, const char *szLanguage)
	{
	C4Group hDef;
	int iSize;
	int cnt;
	char szBuf[_MAX_PATH+1];
	char *pBuf;

	if (!hDef.OpenAsChild(&hGroup,szName,FALSE)) return FALSE;

	// Maker of the containing group
	SCopyL(hGroup.GetMaker(),Maker,C4MaxName);

	// Core
	if (!hDef.AccessEntry("C4DefCore.c4b",&iSize,NULL)
	 || (iSize!=sizeof(C4DefCore))
	 || !hDef.Read((C4DefCore*)this,sizeof(C4DefCore))
	 || (Ver1!=1) || (Ver2!=6))
		{ hDef.Close(); return FALSE; }

	// Bitmap
	if (dwLoadWhat & C4D_Load_Bitmap)
		{
		if (!hDef.AccessEntry("Graphics.bmp",NULL,NULL)
		 || !(Bitmap[0]=GroupReadSurface(hDef,NULL)))
			{ hDef.Close(); return FALSE; }
		}

	// Picture
	if (dwLoadWhat & C4D_Load_Picture)
		{
		int iX=0,iY=0,iWdt,iHgt;
		if ((PictureRect.Wdt>0) && (PictureRect.Hgt>0))
			{ iX=PictureRect.x; iY=PictureRect.y; iWdt=PictureRect.Wdt; iHgt=PictureRect.Hgt; }
		else
			{ iX=0; iWdt=Shape.Wdt; iHgt=Shape.Hgt; } // 4.07: iY stays 0
		if (!hDef.AccessEntry("Graphics.bmp",NULL,NULL)
		 || !hDef.ReadDDBSection(&Picture,NULL,iX,iY,iWdt,iHgt,-1,-1,FALSE))
			{ hDef.Close(); return FALSE; }
		}

	// Image (32x32, transparent color)
	if (dwLoadWhat & C4D_Load_Image)
		{
		int iX,iY,iWdt,iHgt;
		if ((PictureRect.Wdt>0) && (PictureRect.Hgt>0))
			{ iX=PictureRect.x; iY=PictureRect.y; iWdt=PictureRect.Wdt; iHgt=PictureRect.Hgt; }
		else
			{ iX=0; iY=0; iWdt=Shape.Wdt; iHgt=Shape.Hgt; }
		if (!hDef.AccessEntry("Graphics.bmp",NULL,NULL)
		 || !hDef.ReadDDBSection(&Image,NULL,iX,iY,iWdt,iHgt,32,32,TRUE))
			{ hDef.Close(); return FALSE; }
		}

	// ActMap
	if (dwLoadWhat & C4D_Load_ActMap)
		if (hDef.AccessEntry("ActMap.c4b",&iSize,NULL))
			{
			if ((DWORD)iSize % sizeof(C4ActionDef)) { hDef.Close(); return FALSE; }
			int iActNum = (DWORD)iSize / sizeof(C4ActionDef);
			// Port: new[] (4.07: operator new of iActNum*0x16c bytes)
			if (!(ActMap=new C4ActionDef[iActNum ? iActNum : 1])) { hDef.Close(); return FALSE; }
			if (!hDef.Read(ActMap,iActNum*sizeof(C4ActionDef))) { hDef.Close(); return FALSE; }
			ActNum=iActNum;
			for (cnt=0; cnt<ActNum; cnt++)
				ActMap[cnt].ResolveProcedure();
			}

	// Script
	if (dwLoadWhat & C4D_Load_Script)
		if (hDef.AccessEntry("C4Script.c",&iSize,NULL))
			{
			if (!(Script=new char[iSize+1])) { hDef.Close(); return FALSE; }
			if (!hDef.Read(Script,iSize)) { hDef.Close(); return FALSE; }
			Script[iSize]=0;
			}

	// Name in the language ("DE:Name" lines)
	// Port: 4.07 LoadEntry's buffer has no terminating zero (SSearch reads
	// on into the heap); loaded with one here.
	if (hDef.AccessEntry("Names.txt",&iSize,NULL) && (pBuf=new char[iSize+1]) && (hDef.Read(pBuf,iSize) || (delete [] pBuf,FALSE)) && ((pBuf[iSize]=0),TRUE))
		{
		SCopyL(szLanguage,szBuf,2);
		SAppend(":",szBuf);
		const char *cpName;
		if ((cpName=SSearch(pBuf,szBuf)))
			SCopyUntil(cpName,Name,'\r',C4D_MaxName);
		delete [] pBuf;
		}

	// Description
	if (dwLoadWhat & C4D_Load_Desc)
		{
		sprintf(szBuf,"Desc%s.txt",szLanguage);
		if (hDef.AccessEntry(szBuf,&iSize,NULL))
			{
			if (!(Desc=new char[iSize+1])) { hDef.Close(); return FALSE; }
			if (!hDef.Read(Desc,iSize)) { hDef.Close(); return FALSE; }
			Desc[iSize]=0;
			SReplaceChar(Desc,'\t',' ');
			SReplaceChar(Desc,'\r',' ');
			SReplaceChar(Desc,'\n',' ');
			}
		}

	hDef.Close();

	// Color by owner: color-shifted copies of the bitmap
	if (Bitmap[0])
		{
		if (ColorByOwner)
			{
			for (cnt=1; cnt<C4MaxColor; cnt++)
				if (!(Bitmap[cnt]=DuplicateSurface(Bitmap[0])))
					return FALSE; // 4.07: the group is already closed here
			for (cnt=0; cnt<C4MaxColor; cnt++)
				SurfaceShiftColorRange(Bitmap[cnt],0x20,0x27,cnt*8);
			}
		// Main faces (Bitmap[1..3] are NULL without ColorByOwner)
		for (cnt=0; cnt<C4MaxColor; cnt++)
			{
			MainFace[cnt].Surface=Bitmap[cnt];
			MainFace[cnt].X=0; MainFace[cnt].Y=0;
			MainFace[cnt].Wdt=Shape.Wdt; MainFace[cnt].Hgt=Shape.Hgt;
			}
		}

	if (dwLoadWhat & C4D_Load_Flag40) LoadFlag40=TRUE;

	return TRUE;
	}

// 4.07: 0x40e460
// Restricts the bitmap to the colors of the ColorByMaterial material
// (bGBM: 0 or the 0x80 offset of the material colors).
BOOL C4Def::ColorizeByMaterial(C4MaterialMap &rMats, BYTE bGBM)
	{
	int iMat;
	if (!Bitmap[0]) return FALSE;
	if (!ColorByMaterial[0]) return FALSE;
	if ((iMat=rMats.Get(ColorByMaterial))==MNone) return FALSE;
	BYTE byCol = (BYTE)(iMat*3) + bGBM;
	SurfaceAllowColor(Bitmap[0],byCol,byCol+2,TRUE);
	return TRUE;
	}

//-------------------------------- C4DefList ----------------------------------------------

// 4.07: 0x40e4d0
C4DefList::C4DefList()
	{
	FirstDef=NULL;
	}

// 4.07: 0x40e4f0
int C4DefList::Load(C4Group &hGroup, DWORD dwLoadWhat, const char *szLanguage)
	{
	int iResult=0;
	C4Def *nDef;
	char szEntryname[_MAX_FNAME+1];
	hGroup.ResetSearch();
	while (hGroup.FindNextEntry("*.c4d",szEntryname,NULL,NULL))
		if ((nDef=new C4Def))
			{
			if (nDef->Load(hGroup,szEntryname,dwLoadWhat,szLanguage))
				{ Add(nDef); iResult++; }
			else
				{ nDef->Clear(); delete nDef; }
			}
	return iResult;
	}

// 4.07: 0x40e600
int C4DefList::Load(const char *szFilename, DWORD dwLoadWhat, const char *szLanguage)
	{
	C4Group hGroup;
	int iResult;
	if (!hGroup.Open(szFilename,FALSE)) return 0;
	iResult=Load(hGroup,dwLoadWhat,szLanguage);
	hGroup.Close();
	return iResult;
	}

// 4.07: 0x40e6c0
// Overloads: a def of the same id is removed first. New defs go to the front.
void C4DefList::Add(C4Def *pDef)
	{
	if (!pDef) return;
	Remove(pDef->id);
	pDef->Next=FirstDef;
	FirstDef=pDef;
	}

// 4.07: 0x40e6f0
BOOL C4DefList::Remove(C4ID id)
	{
	C4Def *cdef,*prev;
	for (cdef=FirstDef,prev=NULL; cdef; prev=cdef,cdef=cdef->Next)
		if (cdef->id==id)
			{
			if (prev) prev->Next=cdef->Next;
			else FirstDef=cdef->Next;
			cdef->Clear(); delete cdef;
			return TRUE;
			}
	return FALSE;
	}

// 4.07: 0x40e760
void C4DefList::Clear()
	{
	C4Def *cdef,*next;
	for (cdef=FirstDef; cdef; cdef=next)
		{
		next=cdef->Next;
		cdef->Clear(); delete cdef;
		}
	FirstDef=NULL;
	}

// 4.07: 0x40e7a0
C4Def* C4DefList::ID2Def(C4ID id)
	{
	C4Def *cdef;
	if (id==C4ID_None) return NULL;
	for (cdef=FirstDef; cdef; cdef=cdef->Next)
		if (cdef->id==id) return cdef;
	return NULL;
	}

// 4.07: 0x40e7d0
C4Def* C4DefList::GetDef(int iIndex, DWORD dwCategory)
	{
	C4Def *pDef;
	int iCurrentIndex;
	if (iIndex<0) return NULL;
	for (pDef=FirstDef,iCurrentIndex=-1; pDef; pDef=pDef->Next)
		if (pDef->Category & dwCategory)
			{
			iCurrentIndex++;
			if (iCurrentIndex==iIndex) return pDef;
			}
	return NULL;
	}

// 4.07: 0x40e810
// Removes the defs that need a newer engine than ver1.ver2ver3 (compared as
// 100*v1+10*v2+v3).
int C4DefList::CheckEngineVersion(int ver1, int ver2, int ver3)
	{
	int rcount=0;
	C4Def *cdef,*prev,*next;
	for (cdef=FirstDef,prev=NULL; cdef; cdef=next)
		{
		next=cdef->Next;
		if ((cdef->rC4XVer1*10+cdef->rC4XVer2)*10+cdef->rC4XVer3 > (ver1*10+ver2)*10+ver3)
			{
			if (prev) prev->Next=next;
			else FirstDef=next;
			cdef->Clear(); delete cdef;
			rcount++;
			}
		else
			prev=cdef;
		}
	return rcount;
	}

// 4.07: 0x40e8b0
int C4DefList::ColorizeByMaterial(C4MaterialMap &rMats, BYTE bGBM)
	{
	C4Def *cdef;
	int rval=0;
	for (cdef=FirstDef; cdef; cdef=cdef->Next)
		if (cdef->ColorizeByMaterial(rMats,bGBM))
			rval++;
	return rval;
	}
