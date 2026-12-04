/* c4dump: prints the fields of a Clonk 4.07 binary core file.

   c4dump <file> [<file>...]

   The core type comes from the file name (C4DefCore.c4b, ActMap.c4b,
   C4Scenario.c4b, C4Player.c4b, *.c4o, *.c4m) or else from the file size.
   Each field is printed as "name = value": ids as 4-character text,
   strings unquoted, ID lists as "ID=count;..." and C4SVals as
   "Std,Rnd,Min,Max". Text is converted from Windows-1252 to UTF-8.
   Reserve areas (fbuf) are printed only if they are
   not all zero. Returns 1 if a file can't be read or doesn't load. */

#include <C4Def.h>
#include <C4Scenario.h>
#include <C4InfoCore.h>
#include <C4Material.h>

#include <string>
#include <vector>

static std::string Prefix;

static void PrintName(const char *szName)
	{
	printf("%s%s = ",Prefix.c_str(),szName);
	}

static void PrintInt(const char *szName, int iValue)
	{
	PrintName(szName); printf("%d\n",iValue);
	}

static void PrintHex(const char *szName, DWORD dwValue)
	{
	PrintName(szName); printf("0x%x\n",dwValue);
	}

// Prints one character of 1998 Windows text (code page 1252) as UTF-8.
// Control characters and the 0x80-0x9f range are escaped as \xNN.
static void PrintChar(char cChar)
	{
	BYTE b=(BYTE)cChar;
	if (b>=0xa0) { putchar(0xc0 | (b>>6)); putchar(0x80 | (b&0x3f)); }
	else if (b<0x20 || b>=0x7f) printf("\\x%02x",b);
	else putchar(b);
	}

// Strings are printed up to the terminator, but never past the array.
static void PrintStr(const char *szName, const char *szValue, size_t iMax)
	{
	PrintName(szName);
	for (size_t i=0; i<iMax && szValue[i]; i++) PrintChar(szValue[i]);
	putchar('\n');
	}

static void PrintID(const char *szName, C4ID id)
	{
	PrintName(szName); printf("%s\n",C4IdText(id));
	}

static void PrintInts(const char *szName, const int32_t *ipValues, int iNum)
	{
	PrintName(szName);
	for (int i=0; i<iNum; i++) printf(i ? ",%d" : "%d",ipValues[i]);
	putchar('\n');
	}

static void PrintReserve(const char *szName, const void *pData, size_t iSize)
	{
	const BYTE *bpData=(const BYTE*)pData;
	size_t i;
	for (i=0; i<iSize; i++) if (bpData[i]) break;
	if (i==iSize) return;
	PrintName(szName);
	for (i=0; i<iSize; i++) printf("%02x",bpData[i]);
	putchar('\n');
	}

static void PrintIDList(const char *szName, C4IDList &rList)
	{
	PrintName(szName);
	for (int cnt=0; cnt<C4IDListSize; cnt++)
		if (rList.id[cnt]!=C4ID_None || rList.Count[cnt])
			printf("%s=%d;",C4IdText(rList.id[cnt]),rList.Count[cnt]);
	putchar('\n');
	}

static void PrintNameList(const char *szName, C4NameList &rList)
	{
	PrintName(szName);
	for (int cnt=0; cnt<C4MaxNameList; cnt++)
		if (rList.Name[cnt][0] || rList.Count[cnt])
			{
			for (int i=0; i<C4MaxName+1 && rList.Name[cnt][i]; i++) PrintChar(rList.Name[cnt][i]);
			printf("=%d;",rList.Count[cnt]);
			}
	putchar('\n');
	}

static void PrintSVal(const char *szName, C4SVal &rVal)
	{
	PrintName(szName); printf("%d,%d,%d,%d\n",rVal.Std,rVal.Rnd,rVal.Min,rVal.Max);
	}

static void PrintRect(const char *szName, C4Rect &rRect)
	{
	PrintName(szName); printf("%d,%d,%d,%d\n",rRect.x,rRect.y,rRect.Wdt,rRect.Hgt);
	}

static void PrintTargetRect(const char *szName, C4TargetRect &rRect)
	{
	PrintName(szName); printf("%d,%d,%d,%d,%d,%d\n",rRect.x,rRect.y,rRect.Wdt,rRect.Hgt,rRect.tx,rRect.ty);
	}

struct Section
	{
	size_t iOldLen;
	Section(const char *szName) { iOldLen=Prefix.size(); Prefix+=szName; Prefix+="."; }
	~Section() { Prefix.resize(iOldLen); }
	};

#define I(s,f)   PrintInt(#f,(s).f)
#define X(s,f)   PrintHex(#f,(s).f)
#define S(s,f)   PrintStr(#f,(s).f,sizeof((s).f))
#define ID(s,f)  PrintID(#f,(s).f)
#define IL(s,f)  PrintIDList(#f,(s).f)
#define NL(s,f)  PrintNameList(#f,(s).f)
#define SV(s,f)  PrintSVal(#f,(s).f)
#define A(s,f)   PrintInts(#f,(s).f,(int)(sizeof((s).f)/sizeof((s).f[0])))
#define R(s,f)   PrintReserve(#f,&(s).f,sizeof((s).f))

//------------------------------------ Dumpers --------------------------------------------

static void DumpPhysical(C4PhysicalInfo &p)
	{
	Section sec("Physical");
	I(p,Energy); I(p,Breath); I(p,Walk); I(p,Jump); I(p,Scale); I(p,Hangle);
	I(p,Dig); I(p,Swim); I(p,Throw); I(p,Push); I(p,Fight); I(p,Magic);
	I(p,CanScale); I(p,CanHangle); I(p,CanDig); I(p,CanConstruct); I(p,CanChop);
	I(p,CanSwimDig); I(p,CorrosionResist); I(p,BreatheWater); I(p,Float);
	R(p,fbuf);
	}

static void DumpShape(C4Shape &s)
	{
	Section sec("Shape");
	I(s,x); I(s,y); I(s,Wdt); I(s,Hgt); I(s,FireTop); I(s,VtxNum);
	int n=BoundBy(s.VtxNum,0,C4D_MaxVertex);
	PrintInts("VtxX",s.VtxX,n);
	PrintInts("VtxY",s.VtxY,n);
	PrintInts("VtxCNAT",s.VtxCNAT,n);
	PrintInts("VtxFriction",s.VtxFriction,n);
	I(s,ContactCNAT); I(s,ContactCount); I(s,AttachMat);
	R(s,VtxContactCNAT); R(s,VtxContactMat);
	}

static void DumpDefCore(C4DefCore &d)
	{
	I(d,Ver1); I(d,Ver2); ID(d,id); S(d,Name); R(d,Unknown0x2b);
	DumpPhysical(d.Physical);
	DumpShape(d.Shape);
	PrintRect("Entrance",d.Entrance);
	PrintRect("Collection",d.Collection);
	PrintRect("PictureRect",d.PictureRect);
	PrintTargetRect("SolidMask",d.SolidMask);
	PrintTargetRect("TopFace",d.TopFace);
	IL(d,Component);
	ID(d,BurnTurnTo); ID(d,BuildTurnTo);
	I(d,GrowthType); I(d,Basement); I(d,CanBeBase); I(d,CrewMember); I(d,Mass);
	I(d,Value); I(d,Exclusive); X(d,Category); I(d,Growth); I(d,Rebuyable);
	I(d,ContactIncinerate); I(d,BlastIncinerate); I(d,Constructable); I(d,Pushable);
	I(d,Carryable); I(d,Rotateable); I(d,Chopable); I(d,Float); I(d,ColorByOwner);
	I(d,NoHorizontalMove); I(d,BorderBound); I(d,LiftTop); I(d,CollectionLimit);
	I(d,GrabPutGet); I(d,ContainBlast); I(d,UprightAttach); I(d,ContactFunctionCalls);
	I(d,MaxUserSelect); S(d,TimerCall); S(d,ColorByMaterial);
	I(d,Line); X(d,LineConnect); I(d,NoBurnDecay); I(d,IncompleteActivity);
	I(d,Placement); I(d,Prey); I(d,Edible);
	I(d,rC4XVer1); I(d,rC4XVer2); I(d,rC4XVer3);
	I(d,Unknown0x60c); I(d,AttractLightning);
	R(d,fbuf);
	}

static void DumpActionDef(C4ActionDef &a)
	{
	S(a,Name); S(a,ProcedureName); I(a,Procedure); I(a,Directions); I(a,Length);
	I(a,Delay); S(a,NextActionName); I(a,NextAction); S(a,InLiquidAction);
	I(a,FacetBase); PrintTargetRect("Facet",a.Facet); I(a,FacetTopFace);
	S(a,StartCall); I(a,NoOtherAction); I(a,Disabled); I(a,DigFree);
	I(a,FacetTargetStretch); S(a,Sound); I(a,EnergyUsage);
	R(a,fbuf);
	}

static void DumpPlrStart(C4SPlrStart &p)
	{
	SV(p,Crew); SV(p,Wealth); I(p,PositionX); I(p,PositionY);
	IL(p,ReadyBase); IL(p,ReadyVehic); IL(p,ReadyMaterial); IL(p,BuildKnowledge);
	IL(p,HomeBaseMaterial); IL(p,HomeBaseProduction); IL(p,Magic);
	R(p,fbuf);
	}

static void DumpScenario(C4Scenario &c)
	{
		{
		Section sec("Head"); C4SHead &h=c.Head;
		I(h,Ver1); I(h,Ver2); S(h,Title); S(h,MissionAccess); S(h,AddOnKey);
		I(h,EnableRoundOptions); I(h,Unknown0x24c); I(h,Icon); I(h,Replay);
		I(h,EnableUnregisteredAccess); I(h,MaxPlayer); I(h,C4XVerMode);
		I(h,C4XVer1); I(h,C4XVer2); I(h,C4XVer3);
		R(h,fbuf);
		}
		{
		Section sec("Game"); C4SGame &g=c.Game;
		I(g,Mode); I(g,Elimination); I(g,EnableRemoveFlag); I(g,EnableSurrender);
		I(g,AverageScore); R(g,fbuf); I(g,ValueGain);
		IL(g,CreateObjects); IL(g,ClearObjects); NL(g,ClearMaterial);
		I(g,CooperativeGoal); R(g,fbuf2);
		}
	for (int cnt=0; cnt<C4S_MaxPlayer; cnt++)
		{
		char szSec[20]; sprintf(szSec,"PlrStart%d",cnt+1);
		Section sec(szSec);
		DumpPlrStart(c.PlrStart[cnt]);
		}
		{
		Section sec("Landscape"); C4SLandscape &l=c.Landscape;
		SV(l,VegLevel); IL(l,Vegetation); SV(l,InEarthLevel); IL(l,InEarth);
		I(l,BottomOpen); I(l,TopOpen); I(l,LeftOpen); I(l,RightOpen); I(l,AutoScanSideOpen);
		S(l,SkyDef); A(l,SkyDefFade);
		SV(l,MapWdt); SV(l,MapHgt); SV(l,MapZoom);
		SV(l,Amplitude); SV(l,Phase); SV(l,Period); SV(l,Random); SV(l,LiquidLevel);
		I(l,MapPlayerExtend); NL(l,Layers); S(l,Liquid);
		R(l,fbuf);
		}
		{
		Section sec("Animals"); C4SAnimals &a=c.Animals;
		IL(a,FreeLife); IL(a,EarthNest); R(a,fbuf);
		}
		{
		Section sec("Weather"); C4SWeather &w=c.Weather;
		SV(w,Climate); SV(w,StartSeason); SV(w,YearSpeed);
		SV(w,Rain); SV(w,Lightning); SV(w,Wind); S(w,Precipitation);
		R(w,fbuf);
		}
		{
		Section sec("Disasters"); C4SDisasters &d=c.Disasters;
		SV(d,Volcano); SV(d,Earthquake); SV(d,Meteorite); R(d,fbuf);
		}
		{
		Section sec("Realism"); C4SRealism &r=c.Realism;
		I(r,ConstructionNeedsMaterial); I(r,MassAffectsPushing);
		I(r,StructuresNeedEnergy); I(r,StructuresSnowIn); R(r,fbuf);
		}
	}

static void DumpPlayer(C4PlayerInfoCore &p)
	{
	I(p,Ver1); I(p,Ver2); S(p,Name); S(p,Comment); I(p,Rank); S(p,RankName);
	I(p,Score); I(p,Rounds); I(p,RoundsWon); I(p,RoundsLost); I(p,TotalPlayingTime);
	R(p,fbuf);
		{
		Section sec("LastRound"); C4RoundResult &r=p.LastRound;
		S(r,Title); I(r,Date); I(r,Duration); I(r,Won); I(r,Score); I(r,FinalScore);
		I(r,TotalScore); I(r,Bonus); I(r,Level); R(r,fbuf);
		}
	I(p,PrefColor); I(p,PrefControl); I(p,PrefPosition);
	}

static void DumpObjectInfo(C4ObjectInfoCore &o)
	{
	I(o,Ver1); I(o,Ver2); ID(o,id); S(o,Name); I(o,Participation); I(o,Rank);
	S(o,RankName); I(o,Experience); I(o,Rounds); I(o,DeathCount); R(o,fbuf);
	DumpPhysical(o.Physical);
	}

static void DumpMaterial(C4MaterialCore &m)
	{
	I(m,Ver1); I(m,Ver2); S(m,Name); A(m,Color); I(m,MapChunkType); I(m,Density);
	I(m,Friction); I(m,DigFree); I(m,BlastFree); ID(m,Dig2Object); I(m,Dig2ObjectRatio);
	I(m,Dig2ObjectOnRequestOnly); ID(m,Blast2Object); I(m,Blast2ObjectRatio);
	I(m,Blast2PXSRatio); I(m,Instable); I(m,MaxAirSpeed); I(m,MaxSlide); I(m,WindDrift);
	I(m,Inflammable); I(m,Incindiary); I(m,Extinguisher); I(m,Corrosive); I(m,Corrode);
	I(m,Soil); S(m,szBlastShiftTo); S(m,szInMatConvert); S(m,szInMatConvertTo);
	I(m,BelowTempConvert); S(m,szBelowTempConvertTo); I(m,AboveTempConvert);
	S(m,szAboveTempConvertTo); I(m,ColorAnimation); I(m,TempConvStrength);
	R(m,fbuf);
	}

//------------------------------------ Main --------------------------------------------

enum CoreType { CT_None, CT_DefCore, CT_ActMap, CT_Scenario, CT_Player, CT_ObjectInfo, CT_Material };

static const char *CoreTypeName[] = { "unknown", "C4DefCore", "ActMap", "C4Scenario", "C4PlayerInfoCore", "C4ObjectInfoCore", "C4MaterialCore" };

static bool EndsWithNoCase(const std::string &s, const char *szEnd)
	{
	size_t n=strlen(szEnd);
	if (s.size()<n) return false;
	for (size_t i=0; i<n; i++)
		if (tolower((unsigned char)s[s.size()-n+i])!=tolower((unsigned char)szEnd[i])) return false;
	return true;
	}

static CoreType DetectType(const std::string &sPath, size_t iSize)
	{
	std::string sName=sPath.substr(sPath.find_last_of("/\\")==std::string::npos ? 0 : sPath.find_last_of("/\\")+1);
	if (EndsWithNoCase(sName,"C4DefCore.c4b")) return CT_DefCore;
	if (EndsWithNoCase(sName,"ActMap.c4b")) return CT_ActMap;
	if (EndsWithNoCase(sName,"C4Scenario.c4b")) return CT_Scenario;
	if (EndsWithNoCase(sName,"C4Player.c4b")) return CT_Player;
	if (EndsWithNoCase(sName,".c4o")) return CT_ObjectInfo;
	if (EndsWithNoCase(sName,".c4m")) return CT_Material;
	switch (iSize)
		{
		case sizeof(C4DefCore): return CT_DefCore;
		case sizeof(C4Scenario): return CT_Scenario;
		case sizeof(C4PlayerInfoCore): return CT_Player;
		case sizeof(C4ObjectInfoCore): return CT_ObjectInfo;
		case sizeof(C4MaterialCore): return CT_Material;
		}
	if (iSize && (iSize % sizeof(C4ActionDef)==0)) return CT_ActMap;
	return CT_None;
	}

static bool ReadFile(const char *szPath, std::vector<BYTE> &rBuf)
	{
	FILE *fh=fopen(szPath,"rb");
	if (!fh) return false;
	BYTE bBuf[4096]; size_t n;
	while ((n=fread(bBuf,1,sizeof(bBuf),fh))>0) rBuf.insert(rBuf.end(),bBuf,bBuf+n);
	fclose(fh);
	return true;
	}

static bool DumpFile(const char *szPath)
	{
	std::vector<BYTE> Buf;
	if (!ReadFile(szPath,Buf)) { fprintf(stderr,"c4dump: can't read %s\n",szPath); return false; }
	CoreType eType=DetectType(szPath,Buf.size());
	printf("# %s: %s, %u bytes\n",szPath,CoreTypeName[eType],(unsigned)Buf.size());
	bool fOkay=false;
	switch (eType)
		{
		case CT_DefCore:
			{
			C4DefCore *pCore=new C4DefCore;
			if ((fOkay=pCore->LoadFromBuffer(Buf.data(),Buf.size()))) DumpDefCore(*pCore);
			delete pCore;
			break;
			}
		case CT_ActMap:
			{
			int iActNum;
			C4ActionDef *pActMap=LoadActMapFromBuffer(Buf.data(),Buf.size(),iActNum);
			if ((fOkay=(pActMap!=NULL)))
				{
				PrintInt("ActNum",iActNum);
				for (int cnt=0; cnt<iActNum; cnt++)
					{
					char szSec[20]; sprintf(szSec,"Action%d",cnt);
					Section sec(szSec);
					DumpActionDef(pActMap[cnt]);
					}
				}
			delete [] pActMap;
			break;
			}
		case CT_Scenario:
			{
			C4Scenario *pCore=new C4Scenario;
			if ((fOkay=pCore->LoadFromBuffer(Buf.data(),Buf.size()))) DumpScenario(*pCore);
			delete pCore;
			break;
			}
		case CT_Player:
			{
			C4PlayerInfoCore *pCore=new C4PlayerInfoCore;
			if ((fOkay=pCore->LoadFromBuffer(Buf.data(),Buf.size()))) DumpPlayer(*pCore);
			delete pCore;
			break;
			}
		case CT_ObjectInfo:
			{
			C4ObjectInfoCore *pCore=new C4ObjectInfoCore;
			if ((fOkay=pCore->LoadFromBuffer(Buf.data(),Buf.size()))) DumpObjectInfo(*pCore);
			delete pCore;
			break;
			}
		case CT_Material:
			{
			C4MaterialCore *pCore=new C4MaterialCore;
			if ((fOkay=pCore->LoadFromBuffer(Buf.data(),Buf.size()))) DumpMaterial(*pCore);
			delete pCore;
			break;
			}
		case CT_None:
			break;
		}
	if (!fOkay) fprintf(stderr,"c4dump: %s does not load as %s (size or version)\n",szPath,CoreTypeName[eType]);
	return fOkay;
	}

int main(int argc, char *argv[])
	{
	if (argc<2)
		{
		fprintf(stderr,"Usage: c4dump <file.c4b|.c4o|.c4m> [...]\n");
		return 2;
		}
	int iResult=0;
	for (int cnt=1; cnt<argc; cnt++)
		{
		if (cnt>1) putchar('\n');
		if (!DumpFile(argv[cnt])) iResult=1;
		}
	return iResult;
	}
