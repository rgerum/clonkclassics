/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Core component of a scenario file */

#include <C4Include.h>

// 4.07 inlines Random as rand()%iRange.
static inline int Random(int iRange)
	{
	if (!iRange) return 0;
	return rand()%iRange;
	}

//================================= C4Scenario ==============================================

// 4.07: 0x41c670
C4Scenario::C4Scenario()
  {
  Default();
  }

// 4.07: 0x41c820
void C4Scenario::Default()
  {
  int cnt;
  Head.Default();
  Game.Default();
  for (cnt=0; cnt<C4S_MaxPlayer; cnt++) PlrStart[cnt].Default();
  Landscape.Default();
	// 4.07 bug: C4SLandscape::Default clears 0x180 bytes of its 0x170-byte
	// reserve, so it also clears the first 16 bytes of the next section
	// (Animals.FreeLife.id[0..3]). Port: done here instead of writing past
	// the end of C4SLandscape.
	ZeroMem(&Animals,0x180-sizeof(Landscape.fbuf));
  Animals.Default();
  Weather.Default();
  Disasters.Default();
  Realism.Default();
  }

// 4.07: 0x41ca10
BOOL C4Scenario::Load(C4Group &hGroup)
  {
  int iSize;
  if (!hGroup.AccessEntry("C4Scenario.c4b",&iSize)) return FALSE;
  if (iSize!=sizeof(C4Scenario)) return FALSE;
  if (!hGroup.Read(this,sizeof(C4Scenario))) return FALSE;
  return (10*Head.Ver1+Head.Ver2==16);
  }

// 4.07: 0x41ca80
BOOL C4Scenario::Save(C4Group &hGroup)
  {
  return hGroup.Add("C4Scenario.c4b",this,sizeof(C4Scenario),FALSE);
  }

// Port: the checks of Load on a memory buffer.
BOOL C4Scenario::LoadFromBuffer(const BYTE *bpBuf, size_t iSize)
  {
  if (!bpBuf || iSize!=sizeof(C4Scenario)) return FALSE;
  memcpy(this,bpBuf,sizeof(C4Scenario));
  return Valid();
  }

// Port: Load's version check (1.6).
BOOL C4Scenario::Valid()
  {
  return (10*Head.Ver1+Head.Ver2==16);
  }

// 4.07: 0x41c890
// Weighted average of the section ratings. Game and Landscape rate 0 with
// weight 0; one player's start (iPlayer 0..3) has weight 1, otherwise all
// four have 0.25 each.
int C4Scenario::GetDifficulty(int iPlayer, C4DefList &rDefs)
	{
	int iSum=0,iWeightSum=0;
	AddWeightedRating(Game.GetDifficulty(),0.0,&iSum,&iWeightSum);
	AddWeightedRating(Game.GetDifficulty(),0.0,&iSum,&iWeightSum); // 4.07: C4SLandscape::GetDifficulty, the same folded stub
	AddWeightedRating(Weather.GetDifficulty(),1.0,&iSum,&iWeightSum);
	AddWeightedRating(Realism.GetDifficulty(),1.0,&iSum,&iWeightSum);
	AddWeightedRating(Disasters.GetDifficulty(),1.0,&iSum,&iWeightSum);
	AddWeightedRating(Animals.GetDifficulty(rDefs),1.0,&iSum,&iWeightSum);
	if (Inside(iPlayer,0,C4S_MaxPlayer-1))
		AddWeightedRating(PlrStart[iPlayer].GetDifficulty(rDefs),1.0,&iSum,&iWeightSum);
	else
		for (int cnt=0; cnt<C4S_MaxPlayer; cnt++)
			AddWeightedRating(PlrStart[cnt].GetDifficulty(rDefs),0.25,&iSum,&iWeightSum);
	return RatingPercent(iSum,iWeightSum);
	}

// 4.07: 0x41bfb0
// The products are truncated (__ftol) separately for the sum and the weight.
void AddWeightedRating(int iRating, double dWeight, int *ipSum, int *ipWeightSum)
	{
	*ipSum += (int) (iRating*dWeight);
	*ipWeightSum += (int) (dWeight*100.0);
	}

// 4.07: 0x41bfe0
int RatingPercent(int iSum, int iWeightSum)
	{
	if (!iWeightSum) return 0;
	return BoundBy(iSum*100/iWeightSum,0,100);
	}

//================================= C4SVal ==============================================

// 4.07: 0x41c5c0
C4SVal::C4SVal()
  {
  Set();
  }

// 4.07: 0x41c5e0
void C4SVal::Set(int std, int rnd, int min, int max)
  {
  Std=std; Rnd=rnd; Min=min; Max=max;
  }

// 4.07: 0x41c600
int C4SVal::Evaluate()
  {
  return BoundBy(Std+Random(2*Rnd+1)-Rnd,Min,Max);
  }

// 4.07: 0x41c640
// 4.07 only: Std as percentage between Min and Max (for the difficulty rating).
int C4SVal::GetPercent()
	{
	if (Max==Min) return 0;
	return (Std-Min)*100/(Max-Min);
	}

//================================= C4SHead ==============================================

// 4.07: 0x41caa0
void C4SHead::Default()
  {
	ZeroMem(this,sizeof(C4SHead));
	Ver1=1; Ver2=6;
  EnableRoundOptions=1;
	Unknown0x24c=0;
	Replay=0;
  Icon=18;
	MaxPlayer=C4S_MaxPlayer;
  SCopy("Default Title",Title,C4MaxTitle);
  }

// 4.07: 0x41cb10
// 4.07 only: TRUE if the scenario has a MissionAccess entry and it is not in
// the ';'-separated list (the player's mission access from the config).
BOOL C4SHead::NoMissionAccess(const char *szMissionAccess)
	{
	char szSegment[100+1];
	if (!MissionAccess[0]) return FALSE;
	if (!szMissionAccess || !szMissionAccess[0]) return TRUE;
	for (int cseg=0; SCopySegment(szMissionAccess,cseg,szSegment,';',100); cseg++)
		{
		SClearFrontBack(szSegment);
		if (SEqual(szSegment,MissionAccess)) return FALSE;
		}
	return TRUE;
	}

// 4.07: 0x41cbc0
// 4.07 only: TRUE if the scenario is an add-on (AddOnKey) and the
// ';'-separated key list has no key computed from the registered name.
BOOL C4SHead::IsUnregisteredExtension(const char *szRegName, const char *szKeyList)
	{
	char szSegment[100+1];
	if (!AddOnKey[0]) return FALSE;
	if (!szRegName || !szRegName[0] || !szKeyList || !szKeyList[0]) return TRUE;
	for (int cseg=0; SCopySegment(szKeyList,cseg,szSegment,';',100); cseg++)
		{
		SClearFrontBack(szSegment);
		if (SEqual(szSegment,CalcRegistrationCode(szRegName,AddOnKey))) return FALSE;
		}
	return TRUE;
	}

//================================= C4SGame ==============================================

// 4.07: 0x41cc90
// 4.07 does not clear CreateObjects, ClearObjects or ClearMaterial here.
void C4SGame::Default()
  {
  Elimination=C4S_EliminateCrew;
  ValueGain=0;
	Mode=C4S_Cooperative;
	CooperativeGoal=C4S_NoGoal;
	ZeroMem(fbuf2,sizeof(fbuf2));
  EnableRemoveFlag=0;
	EnableSurrender=1;
	AverageScore=1;
	ZeroMem(fbuf,sizeof(fbuf));
  }

// 4.07: 0x41ccf0
// 4.07: a stub returning 0 (ret 4: it takes the def list like the others).
int C4SGame::GetDifficulty()
	{
	return 0;
	}

//================================= C4SPlrStart ==============================================

// 4.07: 0x41cd00
void C4SPlrStart::Default()
  {
  Crew.Set(1,0,1,10);
  Wealth.Set(0,0,0,250);
  PositionX=PositionY=-1;
	ZeroMem(fbuf,sizeof(fbuf));
  }

// 4.07: 0x41cd50
// The fewer start resources, the harder: 100 minus the start value per 50.
int C4SPlrStart::GetDifficulty(C4DefList &rDefs)
	{
	int iValue = Wealth.Std + Crew.Std*25
	           + ReadyBase.GetValue(rDefs)
	           + ReadyVehic.GetValue(rDefs)
	           + ReadyMaterial.GetValue(rDefs)
	           + BuildKnowledge.GetValue(rDefs)/10
	           + HomeBaseMaterial.GetValue(rDefs)/10
	           + HomeBaseProduction.GetValue(rDefs)/10;
	return BoundBy(100-iValue*100/5000,0,100);
	}

//================================= C4SLandscape ==============================================

// 4.07: 0x41ce30
void C4SLandscape::Default()
  {
  TopOpen=1;
  AutoScanSideOpen=1;
  BottomOpen=0;
  LeftOpen=0; RightOpen=0;
  SkyDef[0]=0;
  for (int cnt=0; cnt<6; cnt++) SkyDefFade[cnt]=0;
  VegLevel.Set(50,30,0,100);
  InEarthLevel.Set(50,0,0,100);
  MapWdt.Set(100,0,64,250);
  MapHgt.Set(50,0,40,250);
  MapZoom.Set(10,0,5,15);
  Amplitude.Set(0,0);
  Phase.Set(50);
  Period.Set(15);
  Random.Set(0);
  MapPlayerExtend=0;
	SCopy("Water",Liquid,C4M_MaxName);
	// 4.07 clears 0x180 bytes here; the last 16 are cleared by C4Scenario::Default.
	ZeroMem(fbuf,sizeof(fbuf));
	}

// 4.07: 0x41cf40
// 4.07 has no Max(iPlayerNum,1).
void C4SLandscape::GetMapSize(int &rWdt, int &rHgt, int iPlayerNum)
	{
	rWdt = MapWdt.Evaluate();
	rHgt = MapHgt.Evaluate();
	if (MapPlayerExtend)
		rWdt = Min( rWdt*iPlayerNum, MapWdt.Max );
	}

//================================= C4SWeather ==============================================

// 4.07: 0x41cf90
void C4SWeather::Default()
  {
  Climate.Set(50,10);
  StartSeason.Set(50,50);
  YearSpeed.Set(50);
  Wind.Set(0,70,-100,+100);
	SCopy("Water",Precipitation,C4M_MaxName);
	ZeroMem(fbuf,sizeof(fbuf));
  }

// 4.07: 0x41d000
int C4SWeather::GetDifficulty()
	{
	int iSum=0,iWeightSum=0;
	AddWeightedRating(Climate.GetPercent(),1.0,&iSum,&iWeightSum);
	AddWeightedRating(Rain.GetPercent(),2.0,&iSum,&iWeightSum);
	AddWeightedRating(Lightning.GetPercent(),1.0,&iSum,&iWeightSum);
	AddWeightedRating(StartSeason.GetPercent(),0.2,&iSum,&iWeightSum);
	AddWeightedRating(YearSpeed.GetPercent(),0.2,&iSum,&iWeightSum);
	return RatingPercent(iSum,iWeightSum);
	}

//================================= C4SAnimals ==============================================

// 4.07: 0x41d0e0
// 4.07 only clears the reserve (Planet clears FreeLife and EarthNest).
void C4SAnimals::Default()
  {
	ZeroMem(fbuf,sizeof(fbuf));
  }

// 4.07: 0x41d100
int C4SAnimals::GetDifficulty(C4DefList &rDefs)
	{
	return BoundBy(FreeLife.GetValue(rDefs)/3,0,100);
	}

//================================= C4SRealism ==============================================

// 4.07: 0x41d130
void C4SRealism::Default()
  {
	ConstructionNeedsMaterial=0;
	MassAffectsPushing=1;
	StructuresNeedEnergy=1;
	StructuresSnowIn=0;
	ZeroMem(fbuf,sizeof(fbuf));
  }

// 4.07: 0x41d160
int C4SRealism::GetDifficulty()
	{
	int iSum=0,iWeightSum=0;
	AddWeightedRating(ConstructionNeedsMaterial*100,5.0,&iSum,&iWeightSum);
	AddWeightedRating(MassAffectsPushing*100,1.0,&iSum,&iWeightSum);
	AddWeightedRating(StructuresSnowIn*100,1.0,&iSum,&iWeightSum);
	AddWeightedRating(StructuresNeedEnergy*100,3.0,&iSum,&iWeightSum);
	return RatingPercent(iSum,iWeightSum);
	}

//================================= C4SDisasters ==============================================

// 4.07: 0x41d230
// 4.07 only clears the reserve; the C4SVals keep their constructor values.
void C4SDisasters::Default()
  {
	ZeroMem(fbuf,sizeof(fbuf));
  }

// 4.07: 0x41d250
int C4SDisasters::GetDifficulty()
	{
	int iSum=0,iWeightSum=0;
	AddWeightedRating(Earthquake.GetPercent(),1.0,&iSum,&iWeightSum);
	AddWeightedRating(Meteorite.GetPercent(),1.0,&iSum,&iWeightSum);
	AddWeightedRating(Volcano.GetPercent(),1.0,&iSum,&iWeightSum);
	return RatingPercent(iSum,iWeightSum);
	}
