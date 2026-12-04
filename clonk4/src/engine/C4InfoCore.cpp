/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Structures for object and player info components */

#include <C4InfoCore.h>
#include <StdFile.h>

#ifdef C4_HAVE_GROUP
#include <C4Group.h>
#endif
#ifdef C4_HAVE_DEFLIST
#include <C4Def.h>
#endif
#ifdef C4_HAVE_RANKSYSTEM
#include <C4RankSystem.h>
#endif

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

// 4.07: 0x494340 (static buffer)
char GetANameBuffer[C4MaxName+1];

// 4.07: 0x41c010
// 4.07 uses Random (rand), not SafeRandom.
const char *GetAName(const char *szNameFile)
  {
  FILE *hNamefile;
  int iCnt,iName,iLoops;
	if (!szNameFile) return "Clonk";
  char szOSPath[StdOSMaxPath]; // Port: the OS path
  if (!(hNamefile=fopen(StdOSPath(szNameFile,szOSPath),"r"))) return "Clonk";

	iName = Random(1000);

	for (iCnt=0; iCnt<iName; iCnt++)
    AdvanceFileLine(hNamefile);
  GetANameBuffer[0]=0; iLoops=0;
  do
    {
    if (!ReadFileLine(hNamefile,GetANameBuffer,C4MaxName))
      { rewind(hNamefile); iLoops++; }
    }
  while ((iLoops<2) && (!GetANameBuffer[0] || (GetANameBuffer[0]=='#') || (GetANameBuffer[0]==' ')));
  fclose(hNamefile);
  if (iLoops>=2) return "Clonk";
  return GetANameBuffer;
  }

//------------------------------- Player Info ----------------------------------------

// 4.07: 0x41d2f0
C4PlayerInfoCore::C4PlayerInfoCore()
  {
  ZeroMem(this,sizeof(C4PlayerInfoCore));
  Ver1=0; Ver2=9;
  }

// 4.07: 0x41d320
BOOL C4PlayerInfoCore::Load(C4Group &hGroup)
  {
#ifdef C4_HAVE_GROUP
  int iSize;
  if (!hGroup.AccessEntry("C4Player.c4b",&iSize)) return FALSE;
  if (iSize!=sizeof(C4PlayerInfoCore)) return FALSE;
  if (!hGroup.Read(this,sizeof(C4PlayerInfoCore))) return FALSE;
  return (10*Ver1+Ver2==9);
#else
  return FALSE; // TODO: C4Group
#endif
  }

// 4.07: 0x41d390
BOOL C4PlayerInfoCore::Save(C4Group &hGroup)
  {
#ifdef C4_HAVE_GROUP
  return hGroup.Add("C4Player.c4b",this,sizeof(C4PlayerInfoCore),FALSE);
#else
  return FALSE; // TODO: C4Group
#endif
  }

// Port: the checks of Load on a memory buffer.
BOOL C4PlayerInfoCore::LoadFromBuffer(const BYTE *bpBuf, size_t iSize)
  {
  if (!bpBuf || iSize!=sizeof(C4PlayerInfoCore)) return FALSE;
  memcpy(this,bpBuf,sizeof(C4PlayerInfoCore));
  return Valid();
  }

// Port: Load's version check (0.9).
BOOL C4PlayerInfoCore::Valid()
  {
  return (10*Ver1+Ver2==9);
  }

//------------------------------- Physical Info ----------------------------------------

// 4.07: 0x41d3b0
void C4PhysicalInfo::PromotionUpdate(int iRank)
  {
  if (iRank>=0) { CanDig=1; CanChop=1; CanConstruct=1; }
  if (iRank>=4) CanScale=1;
  if (iRank>=6) CanHangle=1;
  Energy=Max(Energy,(50+5*BoundBy(iRank,0,10))*C4MaxPhysical/100);
  }

//------------------------------- Object Info ----------------------------------------

// 4.07: 0x41d430
C4ObjectInfoCore::C4ObjectInfoCore()
  {
  ZeroMem(this,sizeof(C4ObjectInfoCore));
  Ver1=0; Ver2=7;
  }

// 4.07: 0x41d460
void C4ObjectInfoCore::Default(C4ID n_id,
															 C4DefList *pDefs,
															 const char *cpNames)
  {
  ZeroMem(this,sizeof(C4ObjectInfoCore));
  Ver1=0; Ver2=7;
  Participation=1;
  Rank=0;
  SCopy(GetAName(cpNames),Name,C4MaxName);
  SCopy("Clonk",RankName,C4MaxName);
  id=n_id;
  ZeroMem(fbuf,sizeof(fbuf));
  // Physical from definition
#ifdef C4_HAVE_DEFLIST
  C4Def *pDef;
  if (pDef=pDefs->ID2Def(id))
    Physical=pDef->Physical;
#else
  // TODO: C4DefList. 4.07 copies Def->Physical (0x2b dwords at Def+0x4c) here.
#endif
  Physical.PromotionUpdate(Rank);
  }

// 4.07: 0x41d580
void C4ObjectInfoCore::Promote(int iRank, C4RankSystem &rRanks)
	{
	Rank=iRank;
	Physical.PromotionUpdate(Rank);
#ifdef C4_HAVE_RANKSYSTEM
	SCopy(rRanks.Name(Rank),RankName,C4MaxName);
#else
	// TODO: C4RankSystem (Name 0x429130)
#endif
	}

// 4.07: 0x41d510
BOOL C4ObjectInfoCore::LoadNext(C4Group &hGroup)
  {
#ifdef C4_HAVE_GROUP
  int iSize;
  if (!hGroup.AccessNextEntry("*.c4o",&iSize)) return FALSE;
  if (iSize!=sizeof(C4ObjectInfoCore)) return FALSE;
  if (!hGroup.Read(this,sizeof(C4ObjectInfoCore))) return FALSE;
  return (10*Ver1+Ver2==7);
#else
  return FALSE; // TODO: C4Group
#endif
  }

// 4.07: 0x41d5c0
BOOL C4ObjectInfoCore::Add(C4Group &hGroup)
  {
  char szFilename[256];
  SCopy(Name,szFilename);
  SAppend(".c4o",szFilename);
#ifdef C4_HAVE_GROUP
  return hGroup.Add(szFilename,this,sizeof(C4ObjectInfoCore),FALSE);
#else
  return FALSE; // TODO: C4Group
#endif
  }

// Port: the checks of LoadNext on a memory buffer.
BOOL C4ObjectInfoCore::LoadFromBuffer(const BYTE *bpBuf, size_t iSize)
  {
  if (!bpBuf || iSize!=sizeof(C4ObjectInfoCore)) return FALSE;
  memcpy(this,bpBuf,sizeof(C4ObjectInfoCore));
  return Valid();
  }

// Port: LoadNext's version check (0.7).
BOOL C4ObjectInfoCore::Valid()
  {
  return (10*Ver1+Ver2==7);
  }

//------------------------------- Round Info ------------------------------------------

// 4.07: 0x41d610
C4RoundResult::C4RoundResult()
	{
	Default();
	}

// 4.07: 0x41d620
void C4RoundResult::Default()
	{
	ZeroMem(this,sizeof(C4RoundResult));
	}
