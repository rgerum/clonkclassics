/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Player data at runtime */

/* 4.07: the players are Game.Players[4]. The control and cursor functions
   are cdecl on the player number (static members); the crew info chain
   functions are in C4ObjectInfoList.cpp. */

#include <C4Include.h>

#include <time.h>

// Planet's C4D_Power_* line connect flags (C4DefCore::LineConnect)
static const int C4D_Power_Generator = 16,
                 C4D_Power_Consumer  = 32;

// 4.07 inlines Random as rand()%iRange.
static inline int Random(int iRange)
	{
	if (!iRange) return 0;
	return rand()%iRange;
	}

// 4.07: 0x426d30
C4Player::C4Player()
  {
	// 4.07: the members are constructed, then everything is zeroed
	// (C4ObjectList's and C4IDList's constructors zero them too).
	ZeroMem(this,sizeof(C4Player));
  }

// 4.07: 0x426dc0
C4Player::~C4Player()
  {
	// Clear (inlined)
	C4ObjectInfo *pInfo,*pNext;
	for (pInfo=CrewInfoList; pInfo; pInfo=pNext)
		{ pNext=pInfo->Next; delete pInfo; }
	CrewInfoList=NULL;
	Crew.Clear();
  }

// 4.07: 0x427050
void C4Player::ClearPointers(C4Object *pObj)
	{
	// Captain
	if (Captain==pObj) Captain=NULL;
	// Crew
	while (Crew.Remove(pObj));
	// Cursor
	if (Cursor==pObj)
		{
		Cursor=NULL;
		AdjustCursorCommand(Number);
		if (Cursor) Cursor->Select=1;
		}
	// Base
	if (FirstBase==pObj) FirstBase=NULL;
	// View
	if (ViewTarget==pObj) ViewTarget=NULL;
	}

// 4.07: 0x4270e0
void C4Player::UpdateValue()
	{
	int lval=Value,lobj=ObjectsOwned;
	ObjectsOwned=0;
	Value=Wealth;
	C4ObjectLink *clnk; C4Object *cobj;
	for (clnk=Game.Objects.First; clnk && (cobj=clnk->Obj); clnk=clnk->Next)
		if (cobj->Status)
			if (cobj->Owner==Number)
				{
				ObjectsOwned++;
				Value+=cobj->GetValue();
				}
	ValueGain=Value-InitialValue;
	if ((Value!=lval) || (ObjectsOwned!=lobj)) UpdateDisplay=1;
	}

// 4.07: 0x427170
void C4Player::Execute()
  {
	int cnt;

  if (!Status) return;

	// Home base production (inlined ExecHomeBaseProduction)
	if (!iTick35)
		if (++ProductionDelay>=60)
			{
			ProductionDelay=0;
			ProductionUnit++;
			for (cnt=0; cnt<C4IDListSize; cnt++)
				if (HomeBaseProduction.GetID(cnt))
					if (HomeBaseProduction.GetCount(cnt)>0)
						if (ProductionUnit % BoundBy(11-HomeBaseProduction.GetCount(cnt),1,10) ==0)
							if (HomeBaseMaterial.GetIDCount(HomeBaseProduction.GetID(cnt))<25)
								HomeBaseMaterial.IncreaseIDCount(HomeBaseProduction.GetID(cnt),TRUE);
			}

	// Value
	if (!iTick35) UpdateValue();

	// Crew and selection count
	int iCrewCnt=0,iSelectCnt=0;
	C4ObjectLink *clnk; C4Object *cobj;
	for (clnk=Crew.First; clnk && (cobj=clnk->Obj); clnk=clnk->Next)
		if (cobj->Status)
			{
			iCrewCnt++;
			if (cobj->Select) iSelectCnt++;
			}
	if (CrewCnt!=iCrewCnt) { CrewCnt=iCrewCnt; UpdateDisplay=1; }
	if (SelectCount!=iSelectCnt) { SelectCount=iSelectCnt; UpdateDisplay=1; }

	// Elimination check
	if (!iTick35 && !Eliminated)
		{
		BOOL fEliminate=FALSE;
		switch (Game.C4S.Game.Elimination)
			{
			case C4S_KillTheCaptain:
				if (!Captain || !Captain->Alive) fEliminate=TRUE;
				break;
			case C4S_EliminateCrew:
				// (the crew count below)
				break;
			case C4S_CaptureTheFlag:
				if (!Game.Objects.Find(C4Id("FLAG"),Number)) fEliminate=TRUE;
				break;
			}
		// All modes: no crew left
		if (CrewCnt<=0) fEliminate=TRUE;
		if (fEliminate)
			{
			Eliminated=TRUE;
			UpdateDisplay=1;
			SoundEffect("Eliminated",0,100);
			}
		}

	// 4.07 only: winning by value gain
	BOOL fWinning=FALSE;
	if (Game.C4S.Game.ValueGain)
		if (ValueGain>=Game.C4S.Game.ValueGain)
			fWinning=TRUE;
	if (fWinning)
		{
		if (!Winning)
			{
			Winning=TRUE;
			UpdateDisplay=1;
			SoundEffect("Winning",0,100);
			}
		}
	else
		if (Winning)
			{
			Winning=FALSE;
			UpdateDisplay=1;
			}

	// Control
	ExecuteControl();

	// View
	C4Object *pViewObj=NULL;
	switch (ViewMode)
		{
		case C4PVM_Cursor: pViewObj=Cursor; break;
		case C4PVM_Target: pViewObj=ViewTarget; break;
		}
	if (pViewObj)
		{ ViewX=pViewObj->x; ViewY=pViewObj->y; }

	// Flash
	if (CursorFlash>0) CursorFlash--;
	if (SelectFlash>0) SelectFlash--;

	// Status redraw of the cursor or its container
	if (Cursor)
		if (Cursor->StatusRedraw || (Cursor->Contained && Cursor->Contained->StatusRedraw))
			UpdateDisplay=1;

	// Redraw the player panel
	if (UpdateDisplay) DrawPlayerMenu(Number);
	UpdateDisplay=0;

  }

// 4.07: 0x427470
BOOL C4Player::Init(int iNumber, const char *szFilename)
  {
	C4ObjectInfoCore cInfo;
	C4Group hGroup;

	// Number
	Number=iNumber;

	// Open player file, load core
	if (!szFilename
	 || !hGroup.Open(szFilename)
	 || !C4PlayerInfoCore::Load(hGroup))
		return FALSE;

	// Load crew infos
	hGroup.ResetSearch();
	while (cInfo.LoadNext(hGroup))
		if (!CrewInfoAdd(&cInfo))
			return FALSE;

	// Close
	hGroup.Close();

	// Runtime defaults
	CursorFlash=30;
	SelectFlash=30;
	Status=1;
	Color=-1;
	Control=-1;
	Position=-1;
	ViewMode=C4PVM_Cursor;
	ViewY=0;
	ViewX=0;
	ViewTarget=NULL;
	Cursor=NULL;
	CursorToggled=0;
	CursorSelection=0;
	ShowStartup=TRUE;
	FlashCom=-1;

  return TRUE;
  }

// 4.07: 0x427610
BOOL C4Player::Save(const char *szFilename)
  {
	C4Group hGroup;
	// 4.07?: NoSave is never set (Planet's guest players)
	if (NoSave) return TRUE;
	// Default filename: the player name
	if (!szFilename || !szFilename[0])
		{
		SCopy(Name,OSTR); SAppend(".c4p",OSTR);
		szFilename=OSTR;
		}
	// Open group
	if (!hGroup.Open(szFilename,TRUE))
		return FALSE;
	// 4.07 only: maker and a fixed password
	hGroup.SetMaker(Game.Config.UserName);
	hGroup.SetPassword("7548476146");
	// Save core
	if (!C4PlayerInfoCore::Save(hGroup))
		{ hGroup.Close(); return FALSE; }
	// Save crew infos
	C4ObjectInfo *pInfo;
	for (pInfo=CrewInfoList; pInfo; pInfo=pInfo->Next)
		if (!pInfo->Add(hGroup))
			{ hGroup.Close(); return FALSE; }
	// Close
	if (!hGroup.Close()) return FALSE;
	return TRUE;
  }

// 4.07: 0x4277a0
void C4Player::PlaceReadyCrew(int tx1, int tx2, int ty)
	{
	int cnt,ctx,cty;
	C4Object *nobj;
	C4ObjectInfo *pInfo;
	C4Def *pDef;

	// Place crew
	int iCount=Game.C4S.PlrStart[Number].Crew.Evaluate();
	for (cnt=0; cnt<iCount; cnt++)
		{
		// Set standard crew
		while (!(pInfo=CrewInfoGetIdle(C4ID_None)))
			CrewInfoNew(C4Id("CLNK"));
		// Crew placement location
		if (pDef=Game.Defs.ID2Def(pInfo->id))
			{
			ctx=tx1+Random(tx2-tx1);
			cty=ty;
			FindSolidGround(ctx,cty,pDef->Shape.Wdt*3);
			// Create object from info
			if (nobj=Game.CreateInfoObject(pInfo,Number,ctx,cty))
				{
				// Add object to crew
				Crew.Add(nobj);
				// Cursor
				if (!Cursor) { Cursor=nobj; nobj->Select=1; }
				// Captain
				if (Game.C4S.Game.Elimination==C4S_KillTheCaptain)
					if (!Captain) Captain=nobj;
				// Base
				if (FirstBase)
					{
					nobj->Enter(FirstBase);
					C4Object::SetCommand(nobj,C4CMD_Exit);
					}
				}
			}
		}

	}

// 4.07: 0x427930
void C4Player::PlaceReadyBase(int &tx, int &ty)
	{
	int cnt,cnt2,ctx,cty;
	C4Def *def;
	C4ID cid;
	C4Object *cbase,*fpower=NULL;
	C4SPlrStart &rStart=Game.C4S.PlrStart[Number];
	// Create ready base structures
	for (cnt=0; cnt<C4IDListSize; cnt++)
		{
		cid=rStart.ReadyBase.GetID(cnt);
		if (def=Game.Defs.ID2Def(cid))
			for (cnt2=0; cnt2<rStart.ReadyBase.GetCount(cnt); cnt2++)
				{
				ctx=tx; cty=ty;
				if (FindConSiteSpot(ctx,cty,def->Shape.Wdt,def->Shape.Hgt,def->Category,20))
					if (cbase=Game.CreateObjectConstruction(cid,Number,ctx,cty,FullCon,TRUE))
						{
						// FirstBase
						if (!FirstBase) if (cbase->Def->CanBeBase)
							{ FirstBase=cbase; tx=cbase->x; ty=FirstBase->y; }
						// First power plant
						if (cbase->Def->LineConnect & C4D_Power_Generator)
							if (!fpower) fpower=cbase;
						}
				}
		}
	// Power line connections
	if (Game.C4S.Realism.StructuresNeedEnergy)
		if (fpower)
			{
			C4ObjectLink *clnk; C4Object *cobj;
			for (clnk=Game.Objects.First; clnk && (cobj=clnk->Obj); clnk=clnk->Next)
				if (cobj->Status)
					if (cobj->Owner==Number)
						if (cobj->Def->LineConnect & C4D_Power_Consumer)
							CreatePowerConnection(fpower,cobj);
			}
	}

// 4.07: 0x427af0
void C4Player::PlaceReadyVehic(int tx1, int tx2, int ty)
	{
	int cnt,cnt2,ctx,cty;
	C4Def *def; C4ID cid; C4Object *cobj;
	C4SPlrStart &rStart=Game.C4S.PlrStart[Number];
	for (cnt=0; cnt<C4IDListSize; cnt++)
		{
		cid=rStart.ReadyVehic.GetID(cnt);
		if (def=Game.Defs.ID2Def(cid))
			for (cnt2=0; cnt2<rStart.ReadyVehic.GetCount(cnt); cnt2++)
				{
				ctx=tx1+Random(tx2-tx1); cty=ty;
				FindLevelGround(ctx,cty,def->Shape.Wdt,6);
				if (cobj=Game.CreateObject(cid,Number,ctx,cty,0,0,0,0))
					if (FirstBase) // First base overrides target location
						{
						cobj->Enter(FirstBase);
						C4Object::SetCommand(cobj,C4CMD_Exit);
						}
				}
		}
	}

// 4.07: 0x427c60
void C4Player::PlaceReadyMaterial(int tx1, int tx2, int ty)
	{
	int cnt,cnt2,ctx,cty;
	C4Def *def; C4ID cid;
	C4SPlrStart &rStart=Game.C4S.PlrStart[Number];

	// In base
	if (FirstBase)
		{
		FirstBase->CreateContentsByList(rStart.ReadyMaterial);
		return;
		}

	// Outside
	for (cnt=0; cnt<C4IDListSize; cnt++)
		{
		cid=rStart.ReadyMaterial.GetID(cnt);
		if (def=Game.Defs.ID2Def(cid))
			for (cnt2=0; cnt2<rStart.ReadyMaterial.GetCount(cnt); cnt2++)
				{
				ctx=tx1+Random(tx2-tx1); cty=ty;
				FindSolidGround(ctx,cty,def->Shape.Wdt);
				Game.CreateObject(cid,Number,ctx,cty,0,0,0,0);
				}
		}
	}

// 4.07: 0x427e70
BOOL C4Player::ScenarioInit()
	{
	int ptx,pty,cnt;

	if (!Status) return TRUE;

	// Set color
	Color=PrefColor;
	while (ColorTaken(Color,Number))
		{ Color++; if (Color>3) Color=0; }

	// Set control
	Control=PrefControl;
	while (ControlTaken(Control,Number))
		{ Control++; if (Control>3) Control=0; }
	// Gamepad
	if (Inside(Control,4,5))
		Game.GamePadCon[Control-4].Initialize(Number,Control-4);

	C4SPlrStart &rStart=Game.C4S.PlrStart[Number];

	// Wealth
	Wealth=rStart.Wealth.Evaluate();

	// Home base material and production, knowledge, magic
	HomeBaseMaterial=rStart.HomeBaseMaterial;
	HomeBaseMaterial.ConsolidateValids(Game.Defs);
	HomeBaseProduction=rStart.HomeBaseProduction;
	HomeBaseProduction.ConsolidateValids(Game.Defs);
	Knowledge=rStart.BuildKnowledge;
	Knowledge.ConsolidateValids(Game.Defs);
	Magic=rStart.Magic;
	Magic.ConsolidateValids(Game.Defs);
	Magic.Load(Game.Defs,C4D_Magic);
	Magic.SortByValue(Game.Defs);

	// Melee: hostile to everybody
	if (Game.C4S.Game.Mode>C4S_Cooperative)
		for (cnt=0; cnt<C4MaxPlayer; cnt++)
			if (cnt!=Number)
				Hostility[cnt]=TRUE;

	// Starting position
	ptx=rStart.PositionX;
	pty=rStart.PositionY;

	// Zoomed position (the map zoom is evaluated for each coordinate)
	if (ptx>=0) ptx=BoundBy(Game.C4S.Landscape.MapZoom.Evaluate()*ptx,0,C4Landscape::Width-1);
	if (pty>=0) pty=BoundBy(Game.C4S.Landscape.MapZoom.Evaluate()*pty,0,C4Landscape::Height-1);

	// Standard position by preference (horizontal)
	if (ptx<0)
		if (Game.StartupPlayerCount>1)
			{
			int iMaxPos=Game.StartupPlayerCount;
			// Preferred position
			Position=BoundBy(PrefPosition*iMaxPos/4,0,iMaxPos-1);
			// Next free position
			while (PositionTaken(Position,Number))
				{ Position++; if (Position>=iMaxPos) Position=0; }
			// Set x
			ptx=BoundBy(Position*C4Landscape::Width/(iMaxPos-1),0,C4Landscape::Width-1);
			}

	// Random position
	if (ptx<0) ptx=16+Random(C4Landscape::Width-32);
	if (pty<0) pty=16+Random(C4Landscape::Height-32);

	// Place to solid ground
	FindSolidGround(ptx,pty,30);

	// Place ready base, material, vehicles and crew
	PlaceReadyBase(ptx,pty);
	PlaceReadyMaterial(ptx-10,ptx+10,pty);
	PlaceReadyVehic(ptx-30,ptx+30,pty);
	PlaceReadyCrew(ptx-30,ptx+30,pty);

	return TRUE;
	}

// 4.07: 0x4282c0
BOOL C4Player::FinalInit()
	{
	if (Status)
		{
		// Init values
		UpdateValue();
		InitialValue=Value;
		UpdateValue();
		// Init display (panel)
		Execute();
		}
	return TRUE;
	}

// 4.07: 0x428300
BOOL C4Player::Sell2Home(C4Object *pObj)
	{
	C4Object *cObj;
	if (!pObj) return FALSE;
	if (Eliminated) return FALSE;
	// Sell contents first
	while (cObj=pObj->Contents.GetObject())
		{
		pObj->Contents.Remove(cObj);
		Sell2Home(cObj);
		}
	// Do transaction
	DoWealth(pObj->GetValue());
	UpdateDisplay=1;
	// Reset barrel contents
	if ( (pObj->Def->id==C4Id("WBRL"))
		|| (pObj->Def->id==C4Id("ABRL"))
		|| (pObj->Def->id==C4Id("OBRL")) )
			pObj->ChangeDef(C4Id("BARL"));
	// Add to homebase material
	HomeBaseMaterial.IncreaseIDCount(pObj->Def->id,pObj->Def->Rebuyable);
	// Remove object
	pObj->AssignRemoval();
	return TRUE;
	}

// 4.07: 0x428400
BOOL C4Player::DoWealth(int change)
	{
	Wealth=BoundBy(Wealth+change,0,10000);
	UpdateDisplay=1;
	if (change>0) SoundEffect("Cash",0,100);
	if (change<0) SoundEffect("UnCash",0,100);
	return TRUE;
	}

// 4.07: 0x428470
void C4Player::SetViewMode(int iMode, C4Object *pTarget)
	{
	// 4.07: target view only with Config.TrackProjectiles
	if ((iMode==C4PVM_Target) && !Game.Config.TrackProjectiles) return;
	ViewMode=iMode;
	ViewTarget=pTarget;
	}

// 4.07: 0x4284a0
void C4Player::Evaluate()
	{
	// Scenario title
	SCopy(Game.ScenarioTitle,LastRound.Title);
	// Date. Port: time32_t
	LastRound.Date=(time32_t)time(NULL);
	// Duration
	LastRound.Duration=GameTime;
	// Won
	LastRound.Won=!Eliminated;
	// Score
	if (!Game.C4S.Game.AverageScore)
		LastRound.Score=Max(ValueGain,0);
	else
		LastRound.Score=Game.AverageValueGain;
	// 4.07 only: the level (difficulty) of the player's start
	LastRound.Level=Game.C4S.GetDifficulty(Number,Game.Defs);
	// Bonus
	LastRound.Bonus=LastRound.Won*100;
	// Final score
	LastRound.FinalScore=(LastRound.Score+LastRound.Bonus)*LastRound.Level/100;
	// Total score
	LastRound.TotalScore=Score+LastRound.FinalScore;

	// Update player
	Rounds++;
	if (LastRound.Won) RoundsWon++; else RoundsLost++;
	Score=LastRound.TotalScore;
	TotalPlayingTime+=GameTime;

	// Crew infos (Planet: C4ObjectInfoList::Evaluate)
	C4ObjectInfo *cinf;
	for (cinf=CrewInfoList; cinf; cinf=cinf->Next)
		{
		if (cinf->WasInAction) cinf->Rounds++;
		if (cinf->HasDied) cinf->DeathCount++;
		}

	}

// 4.07: 0x4285e0
void C4Player::Surrender()
	{
	// 4.07: no log message, no check whether already surrendered
	Surrendered=TRUE;
	Eliminated=TRUE;
	UpdateDisplay=1;
	SoundEffect("Eliminated",0,100);
	}

// 4.07: 0x428610
BOOL C4Player::SetHostility(int iOpponent)
	{
	// Check opponent valid
	if (!ValidPlr(iOpponent) || (iOpponent==Number))
		return FALSE;
	// 4.07: toggles
	Hostility[iOpponent]=!Hostility[iOpponent];
	// Hostility change sound
	SoundEffect("Trumpet",0,100);
	// Update display
	UpdateDisplay=1;
	return TRUE;
	}

// 4.07: 0x428670
C4Object *C4Player::GetHiRankActiveCrew()
	{
	C4ObjectLink *clnk;
	C4Object *cobj,*hirank=NULL;
	// 4.07: no Status check; dereferences Info without a check
	for (clnk=Crew.First; clnk && (cobj=clnk->Obj); clnk=clnk->Next)
		if (cobj->Alive)
			if (!hirank || (hirank->Info->Rank<cobj->Info->Rank))
				hirank=cobj;
	return hirank;
	}

//------------------------------- Control (cdecl on the player number) -------------------------------

// 4.07: 0x40c300
void C4Player::AdjustCursorCommand(int iPlr)
	{
	C4Player &rPlr=Game.Players[iPlr];
	C4ObjectLink *clnk; C4Object *cobj,*hirank=NULL;
	// Selected crew of the highest rank
	for (clnk=rPlr.Crew.First; clnk && (cobj=clnk->Obj); clnk=clnk->Next)
		if (cobj->Status && cobj->Select)
			if (!hirank || (cobj->Info && (hirank->Info->Rank<cobj->Info->Rank)))
				hirank=cobj;
	// None selected: any crew of the highest rank
	if (!hirank)
		for (clnk=rPlr.Crew.First; clnk && (cobj=clnk->Obj); clnk=clnk->Next)
			if (cobj->Status)
				if (!hirank || (cobj->Info && (hirank->Info->Rank<cobj->Info->Rank)))
					hirank=cobj;
	// 4.07 bug: hirank->Info is not checked (crew without info)
	// Set cursor
	rPlr.Cursor=hirank;
	if (hirank) hirank->Select=1;
	rPlr.CursorFlash=30;
	PlayerUpdateDisplay(iPlr);
	}

// 4.07: 0x40c3d0
void C4Player::CursorRight(int iPlr)
	{
	C4Player &rPlr=Game.Players[iPlr];
	C4ObjectLink *cLnk=NULL,*pLnk;
	// Next active crew member after the cursor
	if (pLnk=rPlr.Crew.GetLink(rPlr.Cursor))
		for (cLnk=pLnk->Next; cLnk && !cLnk->Obj->Status; cLnk=cLnk->Next);
	// Else the first one
	if (!cLnk)
		for (cLnk=rPlr.Crew.First; cLnk && !cLnk->Obj->Status; cLnk=cLnk->Next);
	// Set cursor
	if (cLnk) rPlr.Cursor=cLnk->Obj;
	rPlr.CursorFlash=30;
	rPlr.CursorSelection=1;
	PlayerUpdateDisplay(iPlr);
	}

// 4.07: 0x40c460
void C4Player::CursorLeft(int iPlr)
	{
	C4Player &rPlr=Game.Players[iPlr];
	C4ObjectLink *cLnk=NULL,*pLnk;
	// Previous active crew member before the cursor
	if (pLnk=rPlr.Crew.GetLink(rPlr.Cursor))
		for (cLnk=pLnk->Prev; cLnk && !cLnk->Obj->Status; cLnk=cLnk->Prev);
	// Else the last one
	if (!cLnk)
		for (cLnk=rPlr.Crew.Last; cLnk && !cLnk->Obj->Status; cLnk=cLnk->Prev);
	// Set cursor
	if (cLnk) rPlr.Cursor=cLnk->Obj;
	rPlr.CursorFlash=30;
	rPlr.CursorSelection=1;
	PlayerUpdateDisplay(iPlr);
	}

// 4.07: 0x40c4f0
void C4Player::UnselectCrew(int iPlr)
	{
	C4ObjectLink *clnk; C4Object *cobj;
	for (clnk=Game.Players[iPlr].Crew.First; clnk && (cobj=clnk->Obj); clnk=clnk->Next)
		if (cobj->Status)
			if (cobj->Select)
				cobj->Select=0;
	}

// 4.07: 0x40c530
void C4Player::SelectSingleByCursor(int iPlr)
	{
	C4Player &rPlr=Game.Players[iPlr];
	// Unselect crew
	UnselectCrew(iPlr);
	// Select cursor
	if (rPlr.Cursor) rPlr.Cursor->Select=1;
	// Updates
	rPlr.SelectFlash=30;
	AdjustCursorCommand(iPlr);
	PlayerUpdateDisplay(iPlr);
	}

// 4.07: 0x40c590
void C4Player::CursorToggle(int iPlr)
	{
	C4Player &rPlr=Game.Players[iPlr];
	C4ObjectLink *clnk;
	// Selection mode: toggle the cursor's selection
	if (rPlr.CursorSelection)
		{
		if (rPlr.Cursor) Toggle(rPlr.Cursor->Select);
		rPlr.CursorToggled=1;
		}
	// Else toggle all (4.07: no Status check)
	else
		{
		for (clnk=rPlr.Crew.First; clnk; clnk=clnk->Next)
			Toggle(clnk->Obj->Select);
		AdjustCursorCommand(iPlr);
		}
	// Updates
	rPlr.SelectFlash=30;
	PlayerUpdateDisplay(iPlr);
	}

// 4.07: 0x40c620
void C4Player::SelectAllCrew(int iPlr)
	{
	C4Player &rPlr=Game.Players[iPlr];
	C4ObjectLink *clnk;
	// Select all crew (4.07: no Status check)
	for (clnk=rPlr.Crew.First; clnk; clnk=clnk->Next)
		clnk->Obj->Select=1;
	// Adjust cursor
	AdjustCursorCommand(iPlr);
	// Clear flags
	rPlr.CursorToggled=0;
	rPlr.CursorSelection=0;
	// Updates
	rPlr.SelectFlash=30;
	PlayerUpdateDisplay(iPlr);
	GameMsgPlayer(LoadResStr(0x138b),iPlr,6);
	SoundEffect("Ding",0,100);
	}

// 4.07: 0x40d760
void C4Player::UpdateSelectionToggleStatus(int iPlr)
	{
	C4Player &rPlr=Game.Players[iPlr];
	if (rPlr.CursorSelection)
		{
		// Select toggled: cursor command
		if (rPlr.CursorToggled)
			AdjustCursorCommand(iPlr);
		// Cursor moved without toggle: select the cursor only
		else
			SelectSingleByCursor(iPlr);
		}
	rPlr.CursorSelection=0;
	rPlr.CursorToggled=0;
	}

// 4.07: 0x40da20
void C4Player::DirectCom(int iPlr, BYTE byCom)
	{
	switch (byCom)
		{
		case COM_CursorLeft: CursorLeft(iPlr); break;
		case COM_CursorRight: CursorRight(iPlr); break;
		case COM_CursorToggle: CursorToggle(iPlr); break;
		case COM_CursorToggle_D: SelectAllCrew(iPlr); break;
		// 4.07: also passes a third argument -1 (C4ObjectCom.h declares two)
		default: PlayerObjectCom(iPlr,byCom); break;
		}
	}

// 4.07: 0x40db30
void C4Player::InCom(int iPlr, BYTE byCom, int iData)
	{
	if (!ValidPlr(iPlr)) return;
	C4Player &rPlr=Game.Players[iPlr];
	// Control flash
	rPlr.FlashCom=iData;
	rPlr.FlashComDelay=10;
	// Record
	if (Game.Record)
		{
		sprintf(OSTR,"PlayerInCom(%d,%d);",iPlr,(int)byCom);
		Game.RecordCommand(OSTR);
		}
	// Cursor view
	rPlr.SetViewMode(C4PVM_Cursor);
	// Menu control
	if (rPlr.Cursor && rPlr.Cursor->Menu)
		byCom=Com2MenuCom(byCom);
	// Release last com
	if (rPlr.LastCom && (rPlr.LastCom!=byCom))
		DirectCom(iPlr,rPlr.LastCom | COM_Single);
	// Double click
	if (rPlr.LastCom==byCom)
		byCom|=COM_Double;
	// Do it
	DirectCom(iPlr,byCom);
	// Set last com
	rPlr.LastCom=byCom;
	rPlr.LastComDelay=0;
	// Down double
	if (byCom==COM_Down_D)
		rPlr.LastComDownDouble=C4DoubleClick;
	}

// 4.07: 0x40dc40
void C4Player::ExecuteControl()
	{
	// LastCom: single release after the double click delay
	if (LastCom)
		if (++LastComDelay>C4DoubleClick)
			{
			DirectCom(Number,LastCom | COM_Single);
			LastCom=0;
			LastComDelay=0;
			}
	// LastComDownDouble
	if (LastComDownDouble>0) LastComDownDouble--;
	// Control flash
	if (FlashCom>=0)
		if (--FlashComDelay<1)
			FlashCom=-1;
	}
