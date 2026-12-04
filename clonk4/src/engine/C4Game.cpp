/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Main class to run the game */

/* 4.07: the frame counters, statistics and random buffers are globals
   (C4Globals.cpp). Record and replay are 4.07 only: a recorded game is a
   copy of the scenario whose C4Script.c holds one "Frame%u:" label per
   frame with the players' commands. */

#include <C4Include.h>

// 4.07 inlines Random as rand()%iRange.
static inline int Random(int iRange)
	{
	if (!iRange) return 0;
	return rand()%iRange;
	}

// 4.07 inlines these (Planet's GBackMat/GBackDensity) with the material
// count check, see C4Material.h.
static inline int GBackMat(int x, int y)
	{
	BYTE byPix=C4Landscape::GetPix(x,y);
	if (byPix<0x80) return MNone;
	if ((byPix & 0x3f) > Game.Material.Num*3-1) return MNone;
	return (byPix & 0x3f)/3;
	}

static inline int MatDensity(int mat)
	{
	if ((mat<0) || (mat>Game.Material.Num-1)) return 0;
	return Game.Material.Map[mat].Density;
	}

// Port: C4Group::LoadEntry gives a buffer without terminating zero (as in
// 4.07, where the text functions read on into the heap). Text entries are
// loaded with a zero here. The buffer is new[] like LoadEntry's.
static BOOL LoadEntryString(C4Group &hGroup, const char *szEntryName, char **lpbpBuf)
	{
	int iSize;
	*lpbpBuf=NULL;
	if (!hGroup.AccessEntry(szEntryName,&iSize)) return FALSE;
	if (!(*lpbpBuf=new char[iSize+1])) return FALSE;
	if (!hGroup.Read(*lpbpBuf,iSize)) { delete [] *lpbpBuf; *lpbpBuf=NULL; return FALSE; }
	(*lpbpBuf)[iSize]=0;
	return TRUE;
	}

//------------------------------------ Keyboard --------------------------------------------

// 4.07: 0x40dcf0
// Every key set and control mapped to the key goes to the local player of
// that key set (also if there is none; InCom checks the player).
void C4Game::KeyDown(WORD wKey)
	{
	int iSet,iCon;
	for (iSet=0; iSet<C4MaxKeyboardSet; iSet++)
		for (iCon=0; iCon<C4MaxKey; iCon++)
			if (Game.Config.Keyboard[iSet][iCon]==wKey)
				C4Player::InCom(GetLocalByKbdSet(iSet),Con2Com[iCon],iCon);
	}

//------------------------------------ Ticks --------------------------------------------

// 4.07: 0x40f260
void C4Game::Sec1Timer()
	{
	fSec1Timer=TRUE;
	}

// 4.07: 0x40f270
void C4Game::SetGameGo()
	{
	GameGo=TRUE;
	}

// 4.07: 0x40f280
// The tick part of Planet's C4Game::Default.
BOOL C4Game::DefaultTicks()
	{
	Randomize3();
	GameTime=0;
	SolidMaskObjectCount=0;
	BitmapObjectCount=0;
	ContainedObjectCount=0;
	ObjectCount=0;
	C4PXSSystem::Count=0;
	SolidMaskPutCount=0;
	iTick1000=iTick500=iTick255=iTick35=iTick10=iTick5=iTick3=iTick2=0;
	fSec1=FALSE;
	fSec1Timer=FALSE;
	GameGo=FALSE;
	LowFrameRate=FALSE;
	return TRUE;
	}

// 4.07: 0x40f2f0
void C4Game::Ticks()
	{
	iTick2++; if (iTick2==2) iTick2=0;
	iTick3++; if (iTick3==3) iTick3=0;
	iTick5++; if (iTick5==5) iTick5=0;
	iTick10++; if (iTick10==10) iTick10=0;
	iTick35++; if (iTick35==35) iTick35=0;
	iTick255++; if (iTick255==255) iTick255=0;
	iTick500++; if (iTick500==500) iTick500=0;
	iTick1000++; if (iTick1000==1000) iTick1000=0;
	fSec1 = (fSec1Timer!=0);
	if (fSec1) { GameTime++; fSec1Timer=FALSE; }
	}

//------------------------------------ Construction --------------------------------------------

// 4.07: 0x40f3e0
// Port: the compiler constructs Game (C4Globals.cpp); nothing to do.
void Game_static_init()
	{
	}

// 4.07: 0x40f3f0
// Port: the compiler registers Game's destructor; nothing to do.
void Game_static_atexit()
	{
	}

// 4.07: 0x40f410
// The members' constructors, then Default() of the members that have no
// constructor in 4.07 (Material, Landscape, TextureMap, Rank, MassMover).
C4Game::C4Game()
	{
	int cnt;
	Material.Default();
	Landscape.Default();
	TextureMap.Default();
	Rank.Default();
	MassMover.Default();
	AverageValueGain=0;
	GameOver=FALSE;
	Script=NULL;
	ScriptCounter=0;
	ScriptTimer=FALSE;
	StartupPlayerCount=0;
	ScenarioFilename[0]=0;
	Record=FALSE;
	Replay=FALSE;
	RecordFilename[0]=0;
	RecordFrame=-1;
	RecordScriptSize=100000;
	SCopy("Unknown",ScenarioTitle);
	for (cnt=0; cnt<C4MaxPlayer; cnt++) PlayerFilenames[cnt][0]=0;
	FrameCounter=0; // Port: zero in the 1998 image (.bss)
	}

// 4.07: 0x40f5c0
// Then the groups' destructors; Objects and Players clean up in theirs.
// Port: Script is a new[] buffer.
C4Game::~C4Game()
	{
	if (Script) delete [] Script;
	Effects.Clear();
	MassMover.Clear();
	TextureMap.Clear();
	Material.Clear();
	Defs.Clear();
	}

//------------------------------------ Init and exit --------------------------------------------

// 4.07: 0x40f6c0
// Objects.c4g from the program directory, then the scenario's own
// definitions; removes the ones that need an engine newer than 4.0.7.
BOOL C4Game::InitDefs()
	{
	int iDefs;
	// Global definitions
	if ((iDefs=Defs.Load(C4Config::AtExePath("Objects.c4g"),
	                     C4D_Load_Bitmap|C4D_Load_Script|C4D_Load_Desc|C4D_Load_ActMap,
	                     Config.Language))<1)
		{ Log(LoadResStr(0xbd4)); return FALSE; } // Fehler bei Objektdatei: keine gueltigen Definitionen gefunden.
	sprintf(OSTR,LoadResStr(0xbb9),iDefs,"Objects.c4g"); Log(OSTR); // %d Objekte geladen aus %s
	// Scenario local definitions
	if ((iDefs=Defs.Load(ScenarioFile,
	                     C4D_Load_Bitmap|C4D_Load_Script|C4D_Load_Desc|C4D_Load_ActMap,
	                     Config.Language))>0)
		{ sprintf(OSTR,LoadResStr(0xbb9),iDefs,ScenarioFile.GetName()); Log(OSTR); }
	// Engine version
	if ((iDefs=Defs.CheckEngineVersion(4,0,7))>0)
		{ sprintf(OSTR,LoadResStr(0xbe5),iDefs); Log(OSTR); } // %d der Objekte benoetigen eine hoehere Engine-Version.
	return TRUE;
	}

// 4.07: 0x40f7d0
// Opens the scenario group, loads the core and checks the access
// (registration or unregistered access to a RedWolf Design scenario, add-on
// key, mission password, replay-only demos, engine version), the title in
// the language, and the scenario script. While recording (Script is the
// record buffer) the scenario script is appended to the record script.
BOOL C4Game::OpenScenario(const char *szFilename)
	{
	char *pBuf;

	// Scenario file
	if (!ScenarioFile.Open(szFilename,FALSE))
		{ Log(LoadResStr(0xbdf)); return FALSE; } // Datei nicht gefunden oder ungueltig.
	// Scenario core
	if (!C4S.Load(ScenarioFile))
		{ Log(LoadResStr(0xbe0)); return FALSE; }

	// Registration
	if (!Config.Registered())
		if (!C4S.Head.EnableUnregisteredAccess || !SEqual(ScenarioFile.GetMaker(),"RedWolf Design"))
			{ Log(LoadResStr(0xbd2)); return FALSE; } // Registrierung fehlt. Zugang nicht freigegeben.
	// Add-on
	if (C4S.Head.IsUnregisteredExtension(Config.UserName,Config.AddOnRegCodes))
		{ Log(LoadResStr(0xbe4)); return FALSE; } // Dieses Szenario ist ein registrierungspflichtiges AddOn.
	// Mission access
	if (C4S.Head.NoMissionAccess(Config.MissionPasswords))
		{ Log(LoadResStr(0xbe6)); return FALSE; } // Noch keine Zugangsberechtigung fuer diese Mission.
	// Recorded demo
	if (C4S.Head.Replay && !Replay)
		{ Log(LoadResStr(0xbe1)); return FALSE; } // Dies ist ein Demo-Szenario mit einem aufgezeichneten Script...

	// Engine version
	if (C4S.Head.C4XVerMode==C4S_C4XVer_Exact)
		{
		if ((C4S.Head.C4XVer1!=4) || (C4S.Head.C4XVer2!=0) || (C4S.Head.C4XVer3!=7))
			{ sprintf(OSTR,LoadResStr(0xbe2),C4S.Head.C4XVer1,C4S.Head.C4XVer2,C4S.Head.C4XVer3); Log(OSTR); return FALSE; }
		}
	else if (C4S.Head.C4XVerMode==C4S_C4XVer_Minimum)
		{
		if ((C4S.Head.C4XVer1*10+C4S.Head.C4XVer2)*10+C4S.Head.C4XVer3 > 407)
			{ sprintf(OSTR,LoadResStr(0xbe3),C4S.Head.C4XVer1,C4S.Head.C4XVer2,C4S.Head.C4XVer3); Log(OSTR); return FALSE; }
		}

	// Title: the core's, or the language line ("DE:Title") of Title.txt
	SCopy(C4S.Head.Title,ScenarioTitle);
	if (LoadEntryString(ScenarioFile,"Title.txt",&pBuf))
		{
		char szLang[3+1];
		const char *cpTitle;
		SCopyL(Config.Language,szLang,2);
		SAppend(":",szLang);
		if ((cpTitle=SSearch(pBuf,szLang)))
			SCopyUntil(cpTitle,ScenarioTitle,'\r',_MAX_PATH);
		delete [] pBuf;
		}

	// Scenario script
	if (!Script)
		{
		sprintf(OSTR,"C4Script%s.c",Config.Language);
		if (!LoadEntryString(ScenarioFile,OSTR,&Script))
			LoadEntryString(ScenarioFile,"C4Script*.c",&Script);
		}
	// Recording: append to the record script
	else
		{
		sprintf(OSTR,"C4Script%s.c",Config.Language);
		if (!LoadEntryString(ScenarioFile,OSTR,&pBuf))
			LoadEntryString(ScenarioFile,"C4Script*.c",&pBuf);
		// 4.07 bug: no check against RecordScriptSize
		SAppend(pBuf,Script);
		if (pBuf) delete [] pBuf;
		}

	return TRUE;
	}

// 4.07: 0x40fb30
void C4Game::CloseScenario()
	{
	ScenarioFile.Close();
	}

// 4.07: 0x40fb40
// Planet's Init, ParseCommandLine and InitGame in one. The command line
// holds the scenario (*.c4s), up to four players (*.c4p), /RECORD:file and
// /REPLAY; segments are separated by '"' if there is one, else by spaces.
BOOL C4Game::Init(const char *szCmdLine)
	{
	int cnt,iPlayer;
	char cSeparator;
	char szExt[3+1];
	char szPar[_MAX_PATH+1]; // 4.07: 0x100 characters
	int idsError;

	// Random
	srand((unsigned int)time(NULL));
	InitSafeRandom();

	// Loader screen
	C4GraphicsSystem::InitLoaderScreen();

	// Command line
	cSeparator=' ';
	if (SCharCount('"',szCmdLine)) cSeparator='"';
	iPlayer=0;
	for (cnt=0; SCopySegment(szCmdLine,cnt,szPar,cSeparator,0x100); cnt++)
		{
		SCopy(szPar,OSTR);
		SCapitalize(OSTR);
		// Record
		if (SEqual2(OSTR,"/RECORD:"))
			{
			if (Replay) { idsError=0xbdd; goto Error; } // Gleichzeitiges Record und Replay nicht moeglich.
			Record=TRUE;
			srand(0);
			SCopyL(szPar+8,RecordFilename,_MAX_PATH);
			sprintf(OSTR,LoadResStr(0xbdb),RecordFilename); Log(OSTR); // Recording: %s
			}
		// Replay
		else if (SEqual2(OSTR,"/REPLAY"))
			{
			if (Record) { idsError=0xbdd; goto Error; }
			Replay=TRUE;
			srand(0);
			Log(LoadResStr(0xbdc)); // Replaying...
			}
		// Files
		else
			{
			SCopyL(GetExtension(OSTR),szExt,3);
			if (SEqual(szExt,"C4S"))
				SCopyL(szPar,ScenarioFilename,_MAX_PATH);
			else if (SEqual(szExt,"C4P"))
				if (iPlayer<C4MaxPlayer)
					{ SCopyL(szPar,PlayerFilenames[iPlayer],_MAX_PATH); iPlayer++; }
			}
		}

	// Graphics
	Log(LoadResStr(0xbbc)); // Grafik wird geladen...
	if (!C4GraphicsResource::Init()) { idsError=0xbc0; goto Error; }

	// Replay: the players from the recording
	if (Replay)
		if (!InitReplay()) { idsError=0xbde; goto Error; } // Fehler bei Replay.

	// Players
	for (cnt=0; cnt<C4MaxPlayer; cnt++)
		if (PlayerFilenames[cnt][0])
			{
			if (!Players[cnt].Init(cnt,PlayerFilenames[cnt]))
				{ sprintf(OSTR,LoadResStr(0xbc1),PlayerFilenames[cnt]); Log(OSTR); return FALSE; } // Fehlerhafte Spieler-Datei: %s
			StartupPlayerCount++;
			}
	if (!StartupPlayerCount) { idsError=0xbc2; goto Error; } // Fehler: Keine Teilnehmer in der Runde! Programm abgebrochen.

	// Record
	if (Record)
		if (!InitRecord()) { idsError=0xbda; goto Error; } // Fehler bei Record.

	// Scenario
	sprintf(OSTR,LoadResStr(0xbbd),ScenarioFilename); Log(OSTR); // Szenario: %s
	if (!OpenScenario(ScenarioFilename)) { idsError=0xbc0; goto Error; }

	// Sound and music
	if (Config.RXSound)
		if (!C4SoundSystem::Init()) { idsError=0xbcc; goto Error; } // Fehler bei Sound-Datei.
	if (Config.RXMusic)
		if (!C4MusicSystem::Init())
			{ Log(LoadResStr(0xbd7)); Config.RXMusic=0; } // Musik nicht verfuegbar.

	DefaultTicks();

	// Definitions
	Log(LoadResStr(0xbbe)); // Initialisierung der Runde...
	if (!InitDefs()) return FALSE;

	// Graphics system
	if (!C4GraphicsSystem::Init()) { idsError=0x7d8; goto Error; } // Fehler beim Grafiksystem.

	// Materials and textures
	if (!InitMaterialTexture()) return FALSE;
	Defs.ColorizeByMaterial(Material,0x80);

	// Landscape
	if (!C4Landscape::Init()) { idsError=0x7d4; goto Error; } // Fehler beim Landschaftsgenerator.

	// Scenario init
	C4Landscape::LockQBA();
	Landscape.ScenarioInit();
	for (cnt=0; cnt<C4MaxPlayer; cnt++)
		if (!Players[cnt].ScenarioInit())
			{ idsError=0x7d7; goto Error; } // Fehler bei der Spielerinitialisierung. 4.07 bug: the landscape stays locked
	InitVegetation();
	InitInEarth();
	InitAnimals();
	C4Landscape::UnLockQBA();
	Weather.ScenarioInit();
	Rank.Init("Software\\RedWolf Design\\Clonk 4\\ClonkRanks",LoadResStr(7000),1000);
	C4PXSSystem::Default();
	C4GraphicsSystem::CenterViewports();

	// Scenario script
	ScriptCall("Initialize");

	// Final player init
	for (cnt=0; cnt<C4MaxPlayer; cnt++)
		Players[cnt].FinalInit();

	WipeSurface(lpPrimary);

	return TRUE;

	Error:
	Log(LoadResStr(idsError));
	return FALSE;
	}

// 4.07: 0x410070
// If the round is over (and not a replay), the players are evaluated
// against the average value gain and saved.
void C4Game::Clear()
	{
	int cnt;
	CloseScenario();
	if (!CloseRecord()) Log("Recording error.");
	// Evaluation
	if (GameOver && !Replay)
		{
		AverageValueGain=0;
		for (cnt=0; cnt<StartupPlayerCount; cnt++)
			AverageValueGain+=Max(Players[cnt].ValueGain,0);
		AverageValueGain/=StartupPlayerCount; // 4.07: StartupPlayerCount is at least 1 here
		for (cnt=0; cnt<StartupPlayerCount; cnt++)
			{
			Players[cnt].Evaluate();
			Players[cnt].Save(PlayerFilenames[cnt]);
			}
		}
	Weather.Clear();
	C4GraphicsSystem::Clear();
	C4PXSSystem::Clear();
	DeleteObjects();
	Defs.Clear();
	TextureMap.Clear();
	C4GraphicsResource::Clear();
	C4SoundSystem::Clear();
	C4MusicSystem::Clear();
	}

//------------------------------------ Execution --------------------------------------------

// 4.07: 0x410190
// Every 255 frames. Over if no player is left, if every player is winning,
// in melee if one player is left, or in cooperative mode if there are goals
// and all are met: CreateObjects all exist (fully constructed), there are
// no more of ClearObjects than listed (living ones only alive), and no more
// of ClearMaterial than listed (by the landscape's material count).
BOOL C4Game::GameOverCheck()
	{
	int cnt,iActive,iCount,iFound;
	BOOL fAllWinning,fGoals,fFulfilled,fListed,fMet,fLiving;
	C4ID c_id;
	C4Object *cObj; C4ObjectLink *clnk;
	C4Def *pDef;
	int iMat;

	// Players
	iActive=0; fAllWinning=TRUE;
	for (cnt=0; cnt<C4MaxPlayer; cnt++)
		if (Players[cnt].Status && !Players[cnt].Eliminated)
			{
			iActive++;
			if (!Players[cnt].Winning) fAllWinning=FALSE;
			}
	if (iActive<1) GameOver=TRUE;
	if (fAllWinning) GameOver=TRUE;
	if (iActive<C4S.Game.Mode+1) GameOver=TRUE;

	// Cooperative goals
	if (C4S.Game.Mode==C4S_Cooperative)
		{
		fFulfilled=TRUE; fGoals=FALSE;

		// CreateObjects
		fListed=FALSE; fMet=TRUE;
		for (cnt=0; cnt<C4IDListSize; cnt++)
			if ((c_id=C4S.Game.CreateObjects.GetID(cnt,&iCount)) && (iCount>0))
				{
				fListed=TRUE;
				iFound=0;
				for (clnk=Objects.First; clnk && (cObj=clnk->Obj); clnk=clnk->Next)
					if (cObj->Status && (cObj->Def->id==c_id) && (cObj->Con>=FullCon))
						iFound++;
				if (iFound<iCount) fMet=FALSE;
				}
		if (fListed) { fGoals=TRUE; if (!fMet) fFulfilled=FALSE; }

		// ClearObjects
		fListed=FALSE; fMet=TRUE;
		for (cnt=0; cnt<C4IDListSize; cnt++)
			if ((c_id=C4S.Game.ClearObjects.GetID(cnt,&iCount)))
				{
				fListed=TRUE;
				fLiving=FALSE;
				if ((pDef=Defs.ID2Def(c_id)) && (pDef->Category & C4D_Living)) fLiving=TRUE;
				iFound=0;
				for (clnk=Objects.First; clnk && (cObj=clnk->Obj); clnk=clnk->Next)
					if (cObj->Status && (cObj->Def->id==c_id) && (!fLiving || cObj->Alive))
						iFound++;
				if (iFound>iCount) fMet=FALSE;
				}
		if (fListed) { fGoals=TRUE; if (!fMet) fFulfilled=FALSE; }

		// ClearMaterial
		fListed=FALSE; fMet=TRUE;
		for (cnt=0; cnt<C4MaxNameList; cnt++)
			if (C4S.Game.ClearMaterial.Name[cnt][0])
				if ((iMat=Material.Get(C4S.Game.ClearMaterial.Name[cnt]))>-1)
					if (iMat<=Material.Num-1)
						{
						fListed=TRUE;
						if (!Landscape.MatCountValid || ((DWORD)C4S.Game.ClearMaterial.Count[cnt]<Landscape.MatCount[iMat]))
							fMet=FALSE;
						}
		if (fListed) { fGoals=TRUE; if (!fMet) fFulfilled=FALSE; }

		if (fGoals && fFulfilled) GameOver=TRUE;
		}

	return GameOver;
	}

// 4.07: 0x410400
// Returns TRUE if the game is over. Runs one frame only if the critical
// timer has set GameGo.
BOOL C4Game::Execute()
	{
	int cnt;
	if (!GameGo) return GameOver;
	GameGo=FALSE;

	Ticks();
	RecordCommand(NULL);
	FrameCounter++;

	C4Landscape::LockQBA();
	ExecObjects();
	C4PXSSystem::Execute();
	MassMover.Execute();
	Effects.Execute();
	Weather.Execute();
	Landscape.Execute();
	for (cnt=0; cnt<C4MaxPlayer; cnt++) Players[cnt].Execute();
	C4Landscape::UnLockQBA();

	C4GraphicsSystem::Execute();
	ResetObjectRedraw();

	for (cnt=0; cnt<C4MaxGamePad; cnt++) GamePadCon[cnt].Execute();
	C4SoundSystem::Execute();
	C4MusicSystem::Execute();

	if (!iTick255) GameOverCheck();

	ExecRecordScript();

	return GameOver;
	}

// 4.07: 0x4104e0
BOOL C4Game::InitMaterialTexture()
	{
	C4Group hGroup;
	int iCount;
	if (!hGroup.Open(C4Config::AtExePath("Material.c4g"),FALSE)) return FALSE;
	// Texture map
	iCount=TextureMap.LoadMap(hGroup,"TexMap.txt");
	sprintf(OSTR,LoadResStr(0xbcd),iCount); Log(OSTR); // Texturtabelle mit %d Eintraegen geladen.
	// Textures
	iCount=TextureMap.LoadTextures(hGroup);
	sprintf(OSTR,LoadResStr(0xbd6),iCount); Log(OSTR); // %d Texturen geladen.
	// Materials
	iCount=Material.Load(hGroup);
	sprintf(OSTR,LoadResStr(0xbce),iCount); Log(OSTR); // %d Materialien geladen.
	hGroup.Close();
	// Enumerate materials
	if (!EnumerateMaterials()) return FALSE;
	return TRUE;
	}

// 4.07: 0x4126c0
// The system material indices, and the material colors into the game
// palette: material m's three colors at 128+3m and again at 192+3m.
BOOL C4Game::EnumerateMaterials()
	{
	int cnt,cnt2,cnt3;
	if (Material.Num>C4MaxMaterial)
		{ Log(LoadResStr(0xbcf)); return FALSE; } // Zu viele Materialien.
	MVehic   = Material.Get("Vehicle");
	MTunnel  = Material.Get("Tunnel");
	MWater   = Material.Get("Water");
	MSnow    = Material.Get("Snow");
	MGranite = Material.Get("Granite");
	MEarth   = Material.Get("Earth");
	MSand    = Material.Get("Sand");
	if ((MVehic==MNone) || (MTunnel==MNone))
		{ Log(LoadResStr(0xbd0)); return FALSE; } // System-Materialien nicht vorhaden.
	for (cnt=0; cnt<Material.Num; cnt++)
		for (cnt2=0; cnt2<C4M_ColsPerMat; cnt2++)
			for (cnt3=0; cnt3<3; cnt3++)
				{
				GamePalette[(128+cnt*C4M_ColsPerMat+cnt2)*3+cnt3]=(BYTE)Material.Map[cnt].Color[cnt2*3+cnt3];
				GamePalette[(192+cnt*C4M_ColsPerMat+cnt2)*3+cnt3]=(BYTE)Material.Map[cnt].Color[cnt2*3+cnt3];
				}
	return TRUE;
	}

//------------------------------------ Pointers --------------------------------------------

// 4.07: 0x410680
void C4Game::ClearObjectPtrs(C4Object *pObj)
	{
	C4Object *cObj; C4ObjectLink *clnk;
	for (clnk=Objects.First; clnk && (cObj=clnk->Obj); clnk=clnk->Next)
		cObj->ClearPointers(pObj);
	}

// 4.07: 0x4106b0
// Planet's Players.ClearPointers.
void C4Game::ClearPlayerPtrs(C4Object *pObj)
	{
	for (int cnt=0; cnt<C4MaxPlayer; cnt++)
		if (Players[cnt].Status)
			Players[cnt].ClearPointers(pObj);
	}

// 4.07: 0x4106f0
void C4Game::ClearPointers(C4Object *pObj)
	{
	C4GameMessageList::ClearPointers(pObj);
	ClearObjectPtrs(pObj);
	ClearPlayerPtrs(pObj);
	}

//------------------------------------ Objects --------------------------------------------

// 4.07: 0x410720
C4Object* C4Game::NewObject( C4Def *pDef,
                             int iOwner, C4ObjectInfo *pInfo,
                             int iX, int iY, int iR,
                             FIXED xdir, FIXED ydir, FIXED rdir,
                             int iCon)
	{
	C4Object *pObj;
	// Safety
	if (!pDef) return NULL;
	// Create and initialize object
	if (!(pObj=new C4Object(pDef,iOwner,pInfo,iX,iY,iR,xdir,ydir,rdir))) return NULL;
	// Add to object list
	if (!Objects.Add(pObj)) { delete pObj; return NULL; }
	// Do initial con
	pObj->DoCon(iCon);
	return pObj;
	}

// 4.07: 0x410830
void C4Game::DeleteObjects()
	{
	C4Object *cObj; C4ObjectLink *clnk,*next;
	for (clnk=Objects.First; clnk && (cObj=clnk->Obj); clnk=next)
		{
		next=clnk->Next;
		Objects.Remove(cObj);
		delete cObj;
		}
	}

// 4.07: 0x410870
C4Object* C4Game::CreateObject(C4ID id, int iOwner,
                               int x, int y, int r,
                               FIXED xdir, FIXED ydir, FIXED rdir)
	{
	C4Def *pDef;
	if (!(pDef=Defs.ID2Def(id))) return NULL;
	return NewObject(pDef,iOwner,NULL,x,y,r,xdir,ydir,rdir,FullCon);
	}

// 4.07: 0x4108c0
C4Object* C4Game::CreateInfoObject(C4ObjectInfo *cinf, int iOwner, int tx, int ty)
	{
	C4Def *def;
	if (!cinf) return NULL;
	if (!(def=Defs.ID2Def(cinf->id))) return NULL;
	return NewObject(def,iOwner,cinf,tx,ty,0,0,0,0,FullCon);
	}

// 4.07: 0x410920
// 4.07 always digs the site free (Planet skips ultra-large structures).
C4Object* C4Game::CreateObjectConstruction(C4ID id, int iOwner, int iX, int iBY,
                                           int iCon, BOOL fTerrain)
	{
	C4Def *pDef;
	if (!(pDef=Defs.ID2Def(id))) return NULL;

	int dx,dy,dwdt,dhgt;
	dwdt=pDef->Shape.Wdt; dhgt=pDef->Shape.Hgt;
	dx=iX-dwdt/2; dy=iBY-dhgt;

	// Terrain & Basement
	if (fTerrain)
		{
		// Clear site background
		C4Landscape::DigFreeRect(dx,dy,dwdt,dhgt);
		// Raise Terrain
		C4Landscape::RaiseTerrain(dx,dy+dhgt,dwdt);
		// Basement
		if (pDef->Basement)
			{
			const int BasementStrength=8;
			// Border basement
			if (pDef->Basement>1)
				{
				C4Landscape::DrawMaterialRect(MGranite,dx,dy+dhgt,Min(pDef->Basement,dwdt),BasementStrength);
				C4Landscape::DrawMaterialRect(MGranite,dx+dwdt-Min(pDef->Basement,dwdt),dy+dhgt,Min(pDef->Basement,dwdt),BasementStrength);
				}
			// Normal basement
			else
				C4Landscape::DrawMaterialRect(MGranite,dx,dy+dhgt,dwdt,BasementStrength);
			}
		}

	// Create object
	return NewObject(pDef,iOwner,NULL,iX,iBY,0,0,0,0,iCon);
	}

// 4.07: 0x410a30
// 4.07: the direct hit range is 3 pixels above the shape only (Planet: 5
// to all sides), and the shock wave does no damage.
void C4Game::BlastObjects(int tx, int ty, int level, C4Object *inobj)
	{
	C4Object *cObj; C4ObjectLink *clnk;

	// Contained blast
	if (inobj)
		{
		inobj->Blast(level);
		for (clnk=Objects.First; clnk && (cObj=clnk->Obj); clnk=clnk->Next)
			if (cObj->Status) if (cObj->Contained==inobj)
				cObj->Blast(level);
		}

	// Uncontained blast local outside objects
	else
		{
		for (clnk=Objects.First; clnk && (cObj=clnk->Obj); clnk=clnk->Next)
			if (cObj->Status) if (!cObj->Contained)
				{
				// Direct hit
				if (Inside( ty-(cObj->y+cObj->Shape.y), -3, cObj->Shape.Hgt-1 ))
					if (Inside( tx-(cObj->x+cObj->Shape.x), 0, cObj->Shape.Wdt-1 ))
						cObj->Blast(level);
				// Shock wave hit (if in level range, living only)
				if (cObj->Category & C4D_Living)
					if (Abs(ty-cObj->y)<=level)
						if (Abs(tx-cObj->x)<=level)
							{
							cObj->DoEnergy(-level/2);
							cObj->Fling( itofix( Sign(cObj->x-tx)*(level-Abs(tx-cObj->x)) ) / 5 ,
							             itofix( -level+Abs(ty-cObj->y) ) / 5 );
							}
				}
		}
	}

// 4.07: 0x410bd0
// 4.07: Category must be exactly C4D_Living, and the chance is 1 in 10.
void C4Game::ShakeObjects(int tx, int ty, int range)
	{
	C4Object *cObj; C4ObjectLink *clnk;
	for (clnk=Objects.First; clnk && (cObj=clnk->Obj); clnk=clnk->Next)
		if (cObj->Status) if (!cObj->Contained)
			if (cObj->Category==C4D_Living)
				if (Abs(ty-cObj->y)<=range)
					if (Abs(tx-cObj->x)<=range)
						if (!Random(10))
							if (cObj->Action.t_attach)
								if (cObj->Shape.AttachMat!=MVehic)
									cObj->Fling(itofix(Rnd3()),0);
	}

// 4.07: 0x410c70
// Called every frame by ExecObjects.
void C4Game::CrossCheckObjects()
	{
	C4ObjectLink *clnk,*clnk2;
	C4Object *obj1,*obj2;
	DWORD ocf1,ocf2,focf,tocf;

	// AtObject-Check: Checks for first match of obj1 at obj2

	focf=tocf=OCF_None;
	// Medium level: Fight
	if (!iTick5)
		{ focf|=OCF_FightReady; tocf|=OCF_FightReady; }
	// Very low level: Incineration
	if (!iTick35)
		{ focf|=OCF_OnFire; tocf|=OCF_Inflammable; }

	if (focf && tocf)
		for (clnk=Objects.First; clnk && (obj1=clnk->Obj); clnk=clnk->Next)
			if (obj1->Status && !obj1->Contained)
				if (obj1->OCF & focf)
					{
					ocf1=obj1->OCF; ocf2=tocf;
					if ((obj2=AtObject(obj1->x,obj1->y,ocf2,obj1)))
						{
						// Incineration
						if ((ocf1 & OCF_OnFire) && (ocf2 & OCF_Inflammable))
							if (!Random(obj2->Def->ContactIncinerate))
								{ obj2->Incinerate(); continue; }
						// Fight
						if ((ocf1 & OCF_FightReady) && (ocf2 & OCF_FightReady))
							if (Hostile(obj1->Owner,obj2->Owner))
								{
								ObjectActionFight(obj1,obj2);
								ObjectActionFight(obj2,obj1);
								continue;
								}
						}
					}

	// Reverse area check: Checks for all obj2 at obj1

	focf=tocf=OCF_None;
	// High level: Collection, Hit
	if (!iTick3)
		{ focf|=OCF_Collection; tocf|=OCF_Carryable;
		  focf|=OCF_Living;     tocf|=OCF_HitSpeed2; }

	if (focf && tocf)
		for (clnk=Objects.First; clnk && (obj1=clnk->Obj); clnk=clnk->Next)
			if (obj1->Status && !obj1->Contained)
				if (obj1->OCF & focf)
					{
					ObjectCheckCount++;
					for (clnk2=Objects.First; clnk2 && (obj2=clnk2->Obj); clnk2=clnk2->Next)
						if (obj2->Status && !obj2->Contained && (obj2!=obj1))
							if (obj2->OCF & tocf)
								if (Inside(obj2->x-(obj1->x+obj1->Shape.x),0,obj1->Shape.Wdt-1))
									if (Inside(obj2->y-(obj1->y+obj1->Shape.y),0,obj1->Shape.Hgt-1))
										{
										// Hit
										if ((obj2->OCF & OCF_HitSpeed2) && (obj1->OCF & OCF_Living))
											if (obj2->Category & C4D_Object)
												{
												obj1->DoEnergy(-obj2->Mass/5);
												int tmass=Max(obj1->Mass,50);
												obj1->Fling(obj2->xdir*50/tmass,
												            -Abs(obj2->ydir/2)*50/tmass);
												obj1->Call("CatchBlow");
												continue;
												}
										// Collection
										if ((obj1->OCF & OCF_Collection) && (obj2->OCF & OCF_Carryable))
											if (Inside(obj2->x-(obj1->x+obj1->Def->Collection.x),0,obj1->Def->Collection.Wdt-1))
												if (Inside(obj2->y-(obj1->y+obj1->Def->Collection.y),0,obj1->Def->Collection.Hgt-1))
													{
													// Special: attached Flag may not be collectable
													if (obj2->Def->id==C4Id("FLAG"))
														if (!C4S.Game.EnableRemoveFlag)
															if (obj2->Action.Act>ActIdle)
																if (SEqual(obj2->Def->ActMap[obj2->Action.Act].Name,"FlyBase"))
																	continue;
													// Check for collect rejection
													if (obj1->Call("RejectCollect",(C4Value)obj2->Def->id))
														continue;
													// Object enter container
													obj2->Enter(obj1);
													// Cancel attach (hacky)
													ObjectComCancelAttach(obj2);
													// Container Collection call
													obj1->Call("Collection",(C4Value)obj2);
													// Object Hit call
													if (obj2->OCF & OCF_HitSpeed1) obj2->Call("Hit");
													continue;
													}
										}
					}

	// Contained-Check: Checks for matching Contained

	focf=tocf=OCF_None;
	// Low level: Fight
	if (!iTick10)
		{ focf|=OCF_FightReady; tocf|=OCF_FightReady; }

	if (focf && tocf)
		for (clnk=Objects.First; clnk && (obj1=clnk->Obj); clnk=clnk->Next)
			if (obj1->Status && obj1->Contained)
				if (obj1->OCF & focf)
					{
					ObjectCheckCount++;
					for (clnk2=Objects.First; clnk2 && (obj2=clnk2->Obj); clnk2=clnk2->Next)
						if (obj2->Status && obj2->Contained && (obj2!=obj1))
							if (obj2->OCF & tocf)
								if (obj1->Contained==obj2->Contained)
									{
									ocf1=obj1->OCF; ocf2=obj2->OCF;
									// Fight
									if ((ocf1 & OCF_FightReady) && (ocf2 & OCF_FightReady))
										if (Hostile(obj1->Owner,obj2->Owner))
											{
											ObjectActionFight(obj1,obj2);
											ObjectActionFight(obj2,obj1);
											continue;
											}
									}
					}
	}

// 4.07: 0x4111e0
// The first object at ctx,cty matching ocf. An OCF_Exclusive object that
// does not match blocks the search.
C4Object* C4Game::AtObject(int ctx, int cty, DWORD &ocf, C4Object *exclude)
	{
	DWORD cocf;
	C4Object *cObj; C4ObjectLink *clnk;
	ObjectCheckCount++;
	for (clnk=Objects.First; clnk && (cObj=clnk->Obj); clnk=clnk->Next)
		if (cObj!=exclude)
			{
			cocf=ocf | OCF_Exclusive;
			if (cObj->At(ctx,cty,cocf))
				{
				// Search match
				if (cocf & ocf) { ocf=cocf; return cObj; }
				// EXCLUSIVE block
				else return NULL;
				}
			}
	return NULL;
	}

// 4.07: 0x411260
C4Object* C4Game::OverlapObject(int tx, int ty, int wdt, int hgt, int category)
	{
	C4Object *cObj; C4ObjectLink *clnk;
	C4Rect rect1,rect2;
	rect1.x=tx; rect1.y=ty; rect1.Wdt=wdt; rect1.Hgt=hgt;
	for (clnk=Objects.First; clnk && (cObj=clnk->Obj); clnk=clnk->Next)
		if (cObj->Status) if (!cObj->Contained)
			if (cObj->Category & category & C4D_SortLimit)
				{
				rect2.x=cObj->x+cObj->Shape.x; rect2.y=cObj->y+cObj->Shape.y;
				rect2.Wdt=cObj->Shape.Wdt; rect2.Hgt=cObj->Shape.Hgt;
				if (rect1.Overlap(rect2)) return cObj;
				}
	return NULL;
	}

// 4.07: 0x411330
// Area: all (0,0,0,0), a point (iWdt=iHgt=0), the closest to iX,iY
// (iWdt=iHgt=-1; the first of equally close ones), or a rect.
C4Object* C4Game::FindObject(C4ID id,
                             int iX, int iY, int iWdt, int iHgt,
                             DWORD ocf,
                             const char *szAction, C4Object *pActionTarget,
                             C4Object *pExclude)
	{
	C4Object *pClosest=NULL; int iClosest=0,iDistance;
	C4Object *cObj; C4ObjectLink *cLnk;

	for (cLnk=Objects.First; cLnk && (cObj=cLnk->Obj); cLnk=cLnk->Next)
		// Status
		if (cObj->Status)
		// ID
		if ((id==C4ID_None) || (cObj->Def->id==id))
		// OCF (match any specified)
		if (cObj->OCF & ocf)
		// Exclude
		if (cObj!=pExclude)
		// Action
		if (!szAction || !szAction[0] || ( (cObj->Action.Act>ActIdle) && SEqual(szAction,cObj->Def->ActMap[cObj->Action.Act].Name) && ( !pActionTarget || ( (cObj->Action.Target==pActionTarget) || (cObj->Action.Target2==pActionTarget) ) ) ))
			{
			// Full range
			if ((iX==0) && (iY==0) && (iWdt==0) && (iHgt==0))
				return cObj;
			// Point
			if ((iWdt==0) && (iHgt==0))
				{
				if (Inside(iX-(cObj->x+cObj->Shape.x),0,cObj->Shape.Wdt-1))
					if (Inside(iY-(cObj->y+cObj->Shape.y),0,cObj->Shape.Hgt-1))
						return cObj;
				continue;
				}
			// Closest
			if ((iWdt==-1) && (iHgt==-1))
				{
				iDistance = (int)sqrt((double)((cObj->x-iX)*(cObj->x-iX)+(cObj->y-iY)*(cObj->y-iY)));
				if (!pClosest || (iDistance < iClosest))
					{ pClosest=cObj; iClosest=iDistance; }
				continue;
				}
			// Range
			if (Inside(cObj->x-iX,0,iWdt-1) && Inside(cObj->y-iY,0,iHgt-1))
				return cObj;
			}

	return pClosest;
	}

// 4.07: 0x4114e0
// Every 255 frames by ExecObjects.
void C4Game::ObjectRemovalCheck()
	{
	C4Object *cObj; C4ObjectLink *clnk,*next;
	for (clnk=Objects.First; clnk && (cObj=clnk->Obj); clnk=next)
		{
		next=clnk->Next;
		if (!cObj->Status && (cObj->RemovalDelay==0))
			{
			Objects.Remove(cObj);
			delete cObj;
			}
		}
	}

// 4.07: 0x411530
// Also counts the active, bitmap, solid mask and contained objects and
// calls the definitions' TimerCall every 35 frames.
void C4Game::ExecObjects()
	{
	BOOL fResort=FALSE;
	C4Object *cObj; C4ObjectLink *clnk;

	SolidMaskObjectCount=0;
	BitmapObjectCount=0;
	ContainedObjectCount=0;
	ObjectCount=0;

	// Execute objects
	for (clnk=Objects.First; clnk && (cObj=clnk->Obj); clnk=clnk->Next)
		if (cObj->Status)
			{
			// Execute object
			cObj->Execute();
			// Flag if needs to be resorted
			if (cObj->Unsorted) fResort=TRUE;
			// Timer call
			if (!iTick35) if (cObj->Def->TimerCall[0])
				cObj->Call(cObj->Def->TimerCall);
			// Statistics
			ObjectCount++;
			if (cObj->cBitmap) BitmapObjectCount++;
			if (cObj->cSolidMask) SolidMaskObjectCount++;
			if (cObj->Contained) ContainedObjectCount++;
			}
		else
			// Status reset: process removal delay
			if (cObj->RemovalDelay>0) cObj->RemovalDelay--;

	// Cross check objects
	CrossCheckObjects();

	// Resort
	if (fResort)
		{
		clnk=Objects.First;
		while (clnk && (cObj=clnk->Obj))
			{
			clnk=clnk->Next;
			if (cObj->Unsorted)
				{
				Objects.Remove(cObj); Objects.Add(cObj);
				cObj->Unsorted=FALSE;
				}
			}
		}

	// Removal
	if (!iTick255) ObjectRemovalCheck();
	}

// 4.07: 0x411660
void C4Game::ResetObjectRedraw()
	{
	C4Object *cObj; C4ObjectLink *clnk;
	for (clnk=Objects.First; clnk && (cObj=clnk->Obj); clnk=clnk->Next)
		if (cObj->Status)
			cObj->ClearRedraw();
	}

//------------------------------------ Drawing --------------------------------------------

// 4.07: 0x411690
// Into the current viewport (C4Viewport::Draw).
void C4Game::Draw()
	{
	Weather.Draw();
	Effects.Draw();
	DrawObjects();
	}

// 4.07: 0x41b790
// Back to front (the list is sorted front to back), then the top faces of
// objects that have one or are under construction.
void C4Game::DrawObjects()
	{
	C4ObjectLink *clnk;
	for (clnk=Objects.Last; clnk; clnk=clnk->Prev)
		clnk->Obj->Draw();
	for (clnk=Objects.Last; clnk; clnk=clnk->Prev)
		if (clnk->Obj->TopFace.Surface || (clnk->Obj->OCF & OCF_Construct))
			clnk->Obj->DrawTopFace();
	}

// 4.07: 0x41b7e0
// The cursor above each player's flashing cursor object in the current
// viewport, with its name (and rank).
void C4Game::DrawCursors()
	{
	int cnt,cx,cy;
	C4Object *cursor;
	C4ObjectInfo *pInfo;
	C4Viewport *cvp=CurrentViewport;
	for (cnt=0; cnt<C4MaxPlayer; cnt++)
		if (Game.Players[cnt].Status)
			if (Game.Players[cnt].CursorFlash || Game.Players[cnt].SelectFlash)
				if ((cursor=Game.Players[cnt].Cursor))
					{
					cx=cursor->x-fctCursor.Wdt/2-cvp->ViewX;
					cy=cursor->y-cursor->Def->Shape.Hgt/2-cvp->ViewY-fctCursor.Hgt;
					if (Inside(cx,1-fctCursor.Wdt,cvp->ViewWdt) && Inside(cy,1-fctCursor.Hgt,cvp->ViewHgt))
						{
						C4Facet::Draw(fctCursor,lpTarget,cursor->Contained!=NULL,0,cvp->OutX+cx,cvp->OutY+cy);
						CurrentViewport->Update[BufferIndex].AddRect(cx,cy,fctCursor.Wdt,fctCursor.Hgt,NULL);
						if ((pInfo=cursor->Info))
							{
							if (pInfo->Rank<1) SCopy(pInfo->Name,OSTR);
							else sprintf(OSTR,"%s|%s",pInfo->RankName,pInfo->Name);
							DrawViewportText(OSTR,cx+fctCursor.Wdt/2,cy-2,10);
							}
						cvp=CurrentViewport;
						}
					}
	}

//------------------------------------ Record and replay --------------------------------------------

// 4.07: 0x4116c0
// The record is a copy of the scenario with the players' files instead of
// the scenario's; the record script is collected in Script.
BOOL C4Game::InitRecord()
	{
	int cnt;
	// Script buffer (Port: new[])
	if (Script) delete [] Script;
	if (!(Script=new char[RecordScriptSize])) return FALSE;
	Script[0]=0;
	// Copy scenario
	EraseItem(RecordFilename);
	if (!C4Group_CopyItem(ScenarioFilename,RecordFilename)) return FALSE;
	if (!RecordFile.Open(RecordFilename,FALSE)) return FALSE;
	// Players
	RecordFile.Delete("*.c4p");
	for (cnt=0; cnt<C4MaxPlayer; cnt++)
		if (PlayerFilenames[cnt][0])
			if (!RecordFile.Add(PlayerFilenames[cnt]))
				return FALSE;
	return TRUE;
	}

// 4.07: 0x411780
// Makes the record a replay-only demo: no descriptions or title, the
// user's name as maker, the record password, a core titled after the file
// (Replay, unregistered access, engine 4.0.7 or newer), and the record
// script as C4Script.c.
BOOL C4Game::CloseRecord()
	{
	BOOL fSuccess=TRUE;
	if (!Record) return TRUE;
	RecordFile.Delete("Desc*.rtf");
	RecordFile.Delete("Title.bmp");
	RecordFile.Delete("Title.txt");
	RecordFile.SetMaker(Config.UserName);
	RecordFile.SetPassword("6547666716");
	// Scenario core. Port: on the heap (4.07: 0x3500 bytes of stack)
	C4Scenario *pC4S = new C4Scenario;
	if (pC4S->Load(RecordFile))
		{
		SCopyL(GetFilename(RecordFilename),pC4S->Head.Title,_MAX_PATH);
		SReplaceChar(pC4S->Head.Title,'.',0);
		pC4S->Head.EnableRoundOptions=0;
		pC4S->Head.EnableUnregisteredAccess=fSuccess;
		pC4S->Head.AddOnKey[0]=0;
		pC4S->Head.Icon=29;
		pC4S->Head.Replay=fSuccess;
		pC4S->Head.C4XVerMode=C4S_C4XVer_Minimum;
		pC4S->Head.C4XVer1=4;
		pC4S->Head.C4XVer2=0;
		pC4S->Head.C4XVer3=7;
		if (!pC4S->Save(RecordFile)) fSuccess=FALSE;
		}
	else
		fSuccess=FALSE;
	delete pC4S;
	// Record script
	if (Script && (SLen(Script)>0))
		if (!RecordFile.Add("C4Script.c",Script,SLen(Script),FALSE))
			fSuccess=FALSE;
	// Close
	if (!RecordFile.Close()) fSuccess=FALSE;
	return fSuccess;
	}

// 4.07: 0x411900
// Appends szCommand to the label of the current frame ("Frame%u: ", opened
// with the first command of a frame). NULL closes an open label with
// "return(1); " and a line break (Execute does this every frame).
BOOL C4Game::RecordCommand(const char *szCommand)
	{
	char szLabel[52];
	if (!Record) return FALSE;
	if (!Script) return FALSE;
	// Close frame
	if (!szCommand)
		{
		if (RecordFrame!=-1)
			{
			if (SLen(Script)+14>RecordScriptSize) return FALSE;
			SAppend("return(1); ",Script);
			SAppend("\r\n",Script);
			RecordFrame=-1;
			}
		return TRUE;
		}
	// Open frame
	if (RecordFrame==-1)
		{
		RecordFrame=FrameCounter;
		sprintf(szLabel,"Frame%u: ",(unsigned int)FrameCounter);
		if (SLen(szLabel)+3+SLen(Script)>RecordScriptSize) return FALSE;
		SAppend(szLabel,Script);
		}
	// Command
	if (SLen(szCommand)+2+SLen(Script)>RecordScriptSize) return FALSE;
	SAppend(szCommand,Script);
	SAppend(" ",Script);
	return TRUE;
	}

// 4.07: 0x411a80
// The players are the *.c4p files inside the recorded scenario
// ("scenario\player").
BOOL C4Game::InitReplay()
	{
	C4Group hGroup;
	int cnt;
	if (!hGroup.Open(ScenarioFilename,FALSE)) return FALSE;
	for (cnt=0; cnt<C4MaxPlayer; cnt++) PlayerFilenames[cnt][0]=0;
	hGroup.ResetSearch();
	for (cnt=0; (cnt<C4MaxPlayer) && hGroup.FindNextEntry("*.c4p",OSTR,NULL,NULL); cnt++)
		// Port: 4.07 has '\\' here; C4Group splits paths at either separator 4.07?
		sprintf(PlayerFilenames[cnt],"%s\\%s",ScenarioFilename,OSTR);
	hGroup.Close();
	return TRUE;
	}

// 4.07: 0x411ba0
// Replay: runs the label of this frame. Otherwise every 10 frames
// "Script%i" with a counter if ScriptTimer is set. Nothing while recording.
int C4Game::ExecRecordScript()
	{
	if (Record || !Script) return 0;
	if (Replay)
		sprintf(OSTR,"Frame%u",(unsigned int)FrameCounter);
	else
		{
		if (iTick10) return 0;
		if (!ScriptTimer) return 0;
		sprintf(OSTR,"Script%i",ScriptCounter++);
		}
	return (int)ScriptCall(OSTR);
	}

//------------------------------------ Casting --------------------------------------------

// 4.07: 0x4132c0
// Planet's C4Game::CastObjects. The random numbers are drawn in this order:
// rdir, ydir, xdir, r.
void CastObjects(C4ID id, int num, int level, int tx, int ty)
	{
	int cnt;
	for (cnt=0; cnt<num; cnt++)
		{
		int iRDir=Random(3)+1;
		int iYDir=Random(2*level+1);
		int iXDir=Random(2*level+1);
		int iR=Random(360);
		Game.CreateObject(id,NO_OWNER,tx,ty,iR,
		                  itofix(iXDir-level)/10,itofix(iYDir-level)/10,itofix(iRDir));
		}
	}

// 4.07: 0x413380
// The random numbers are drawn in this order: rdir, ydir, xdir, r.
void BlastCastObjects(C4ID id, int num, int tx, int ty)
	{
	int cnt;
	for (cnt=0; cnt<num; cnt++)
		{
		int iRDir=Random(3)+1;
		int iYDir=Random(61);
		int iXDir=Random(61);
		int iR=Random(360);
		Game.CreateObject(id,NO_OWNER,tx,ty,iR,
		                  itofix(iXDir-30)/10,itofix(iYDir-40)/10,itofix(iRDir));
		}
	}

//------------------------------------ Placement --------------------------------------------

// 4.07: 0x4263b0
// The list's valid ids, each repeated by its count, into idlist.
int C4Game::ListExpandValids(C4IDList &rlist, C4ID *idlist, int maxidlist)
	{
	int cnt,cnt2,ccount,cpos;
	for (cpos=0,cnt=0; cnt<C4IDListSize; cnt++)
		if (Defs.ID2Def(rlist.GetID(cnt,&ccount)))
			for (cnt2=0; cnt2<ccount; cnt2++)
				if (cpos<maxidlist)
					{ idlist[cpos]=rlist.GetID(cnt); cpos++; }
	return cpos;
	}

// 4.07: 0x426430
BOOL PlaceInEarth(C4ID id)
	{
	int cnt,tx,ty;
	for (cnt=0; cnt<35; cnt++) // cheap trys
		{
		tx=Random(C4Landscape::Width); ty=Random(C4Landscape::Height);
		if (GBackMat(tx,ty)==MEarth)
			if (Game.CreateObject(id,NO_OWNER,tx,ty,Random(360),0,0,0))
				return TRUE;
		}
	return FALSE;
	}

// 4.07: 0x426500
// Placement 0: on soil at the surface (20 tries), 1: at a liquid bottom.
// 4.07: the vegetation is placed without terrain.
BOOL PlaceVegetation(C4ID id, int iX, int iY, int iWdt, int iHgt, int iGrowth)
	{
	int cnt,iTx,iTy,iMaterial;

	// Get definition
	C4Def *pDef;
	if (!(pDef=Game.Defs.ID2Def(id))) return FALSE;

	// No growth specified: full or random growth
	if (iGrowth<0)
		{
		iGrowth=FullCon;
		if (pDef->Growth) if (!Random(3)) iGrowth=Random(FullCon)+1;
		}

	// Place by placement type
	switch (pDef->Placement)
		{

		// Surface soil
		case 0:
			for (cnt=0; cnt<20; cnt++)
				{
				// Random hit within target area
				iTx=iX+Random(iWdt); iTy=iY+Random(iHgt);
				// Above IFT
				while ((iTy>0) && (C4Landscape::GetPix(iTx,iTy)>=0xc0)) iTy--;
				// Above semi solid
				if (!AboveSemiSolid(iTx,iTy) || !Inside(iTy,50,C4Landscape::Height-50))
					continue;
				// Free above
				if (MatDensity(PixCol2Mat(C4Landscape::GetPix(iTx,iTy-pDef->Shape.Hgt)))>=C4M_SemiSolid)
					continue;
				if (MatDensity(PixCol2Mat(C4Landscape::GetPix(iTx,iTy-pDef->Shape.Hgt/2)))>=C4M_SemiSolid)
					continue;
				// Soil check
				iTy+=3; // two pix into ground
				iMaterial = GBackMat(iTx,iTy);
				if (iMaterial!=MNone) if (Game.Material.Map[iMaterial].Soil)
					{
					if (!pDef->Growth) iGrowth=FullCon;
					iTy+=5;
					Game.CreateObjectConstruction(id,NO_OWNER,iTx,iTy,iGrowth,FALSE);
					return TRUE;
					}
				}
			break;

		// Underwater
		case 1:
			// Random range
			iTx=iX+Random(iWdt); iTy=iY+Random(iHgt);
			// Find liquid
			if (!FindSurfaceLiquid(iTx,iTy,pDef->Shape.Wdt,pDef->Shape.Hgt))
				if (!FindLiquid(iTx,iTy,pDef->Shape.Wdt,pDef->Shape.Hgt))
					return FALSE;
			// Liquid bottom
			if (!SemiAboveSolid(iTx,iTy)) return FALSE;
			iTy+=3;
			// Create object
			Game.CreateObjectConstruction(id,NO_OWNER,iTx,iTy,iGrowth,FALSE);
			return TRUE;

		}

	// Undefined placement type
	return FALSE;
	}

// 4.07: 0x426870
// Placement 0: on solid ground, 1: in liquid, 2: in the air above the
// first semi solid pixel of a random column.
BOOL PlaceAnimal(C4ID idAnimal)
	{
	C4Def *pDef=Game.Defs.ID2Def(idAnimal);
	if (!pDef) return FALSE;
	int iX=0,iY=0; // 4.07?: undefined for other placements
	// Placement
	switch (pDef->Placement)
		{
		// Running free
		case 0:
			iX=Random(C4Landscape::Width); iY=Random(C4Landscape::Height);
			if (!FindSolidGround(iX,iY,pDef->Shape.Wdt)) return FALSE;
			break;
		// In liquid
		case 1:
			iX=Random(C4Landscape::Width); iY=Random(C4Landscape::Height);
			if (!FindSurfaceLiquid(iX,iY,pDef->Shape.Wdt,pDef->Shape.Hgt))
				if (!FindLiquid(iX,iY,pDef->Shape.Wdt,pDef->Shape.Hgt))
					return FALSE;
			iY+=pDef->Shape.Hgt/2;
			break;
		// Floating in air
		case 2:
			iX=Random(C4Landscape::Width);
			for (iY=0; (iY<C4Landscape::Height) && !(MatDensity(GBackMat(iX,iY))>=C4M_SemiSolid); iY++);
			if (iY<=0) return FALSE;
			iY=Random(iY);
			break;
		}
	// Create object
	return Game.CreateObject(idAnimal,NO_OWNER,iX,iY,0,0,0,0)!=NULL;
	}

// 4.07: 0x426ab0
void C4Game::InitInEarth()
	{
	const int maxvid=100;
	int cnt,vidnum;
	C4ID vidlist[maxvid];
	// Amount
	int amt=C4S.Landscape.InEarthLevel.Evaluate()*(C4Landscape::Width*C4Landscape::Height/5000)/100;
	// List all valid IDs from C4S
	vidnum=ListExpandValids(C4S.Landscape.InEarth,vidlist,maxvid);
	// Place
	if (vidnum>0)
		for (cnt=0; cnt<amt; cnt++)
			PlaceInEarth(vidlist[Random(vidnum)]);
	}

// 4.07: 0x426b40
void C4Game::InitVegetation()
	{
	const int maxvid=100;
	int cnt,vidnum;
	C4ID vidlist[maxvid];
	// Amount
	int amt=C4S.Landscape.VegLevel.Evaluate()*(C4Landscape::Width/50)/100;
	// Get percentage vidlist from C4S
	vidnum=ListExpandValids(C4S.Landscape.Vegetation,vidlist,maxvid);
	// Place vegetation
	if (vidnum>0)
		for (cnt=0; cnt<amt; cnt++)
			PlaceVegetation(vidlist[Random(vidnum)],0,0,C4Landscape::Width,C4Landscape::Height,-1);
	}

// 4.07: 0x426be0
// 4.07 scans all 30 entries (Planet stops at the first empty one).
void C4Game::InitAnimals()
	{
	int cnt,cnt2;
	C4ID idAnimal; int iCount;
	// Place animals
	for (cnt=0; cnt<C4IDListSize; cnt++)
		if ((idAnimal=C4S.Animals.FreeLife.GetID(cnt,&iCount)))
			for (cnt2=0; cnt2<iCount; cnt2++)
				PlaceAnimal(idAnimal);
	// Place nests
	for (cnt=0; cnt<C4IDListSize; cnt++)
		if ((idAnimal=C4S.Animals.EarthNest.GetID(cnt,&iCount)))
			for (cnt2=0; cnt2<iCount; cnt2++)
				PlaceInEarth(idAnimal);
	}
