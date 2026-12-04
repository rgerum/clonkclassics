/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* At static list of C4IDs */

/* 4.07: a fixed list of 30 entries with no Size member (sizeof 0xf0). It
   is stored as is inside the binary cores (C4DefCore.Component, the
   C4Scenario lists). */

#pragma once

#include <C4Id.h>

class C4DefList;

const int C4IDListSize = 30;

class C4IDList
  {
  public:
    C4IDList(); // 4.07: 0x41c130
  public: // Port: public (Planet: protected) so the layout can be checked
		C4ID id[C4IDListSize];
		int32_t Count[C4IDListSize];
  public:
		// General
		void Default(); // 4.07: 0x41c140
    // Access by direct index
    C4ID GetID(int index, int *ipCount=NULL); // 4.07: 0x41c150
    int  GetCount(int index); // 4.07: 0x41c180
    BOOL SetCount(int index, int iCount); // 4.07: 0x41c1a0
    // Access by ID
    int  GetIDCount(C4ID c_id); // 4.07: 0x41c1d0
    BOOL IncreaseIDCount(C4ID c_id, BOOL fAddNewID=TRUE); // 4.07: 0x41c220
    BOOL DecreaseIDCount(C4ID c_id, BOOL fRemoveEmptyID=TRUE); // 4.07: 0x41c290
    int  GetNumberOfIDs(); // 4.07: 0x41c200
    // Access by category-sorted index
    // (These need C4DefList; see C4_HAVE_DEFLIST in C4IDList.cpp.)
    C4ID GetID(C4DefList &rDefs, DWORD dwCategory, int index, int *ipCount=NULL); // 4.07: 0x41c2f0
    int  GetNumberOfIDs(C4DefList &rDefs, DWORD dwCategory); // 4.07: 0x41c390
    // Aux
    BOOL Consolidate(); // 4.07: 0x41c3f0
    void ConsolidateValids(C4DefList &rDefs); // 4.07: 0x41c450
		void SortByValue(C4DefList &rDefs); // 4.07: 0x41c490
		// 4.07 Clonk4.exe: 0x41c880 (frontend only; defined in src/frontend/FrontendEngine.cpp)
		BOOL SetIDCount(C4ID c_id, int iCount, BOOL fAddNewID=FALSE);
		// 4.07 Clonk4.exe: 0x41c9a0 (frontend only; defined in src/frontend/FrontendEngine.cpp): IncreaseIDCount(id, TRUE) count times for each entry of rList
		BOOL Add(C4IDList &rList);
		// 4.07 Clonk4.exe: 0x41ca90 (frontend only; defined in src/frontend/FrontendEngine.cpp): SortByValue's bubble sort, by Def->Category & 0x1f (C4DefCore+0x560) instead of Value
		void SortByCategory(C4DefList &rDefs);
		int	 GetValue(C4DefList &rDefs); // 4.07: 0x41c520
    void Load(C4DefList &rDefs, DWORD dwCategory); // 4.07: 0x41c560
		// 4.07: a cdecl function with the list as first parameter (not a member
		// call): draws the list's ids of dwCategory as a scrolled row of
		// pictures at the current output surface, with counts if fCounts (zero
		// counts only if fShowZero). Parameter names invented. 4.07?
		static void Draw(C4IDList *pList, int iSelection, DWORD dwCategory, int iX, int iY, int iWdt, int iHgt, BOOL fShowZero, BOOL fCounts); // 4.07: 0x414f80
  };

CHECK_OFFSET(C4IDList, id, 0x00);
CHECK_OFFSET(C4IDList, Count, 0x78);
CHECK_SIZE(C4IDList, 0xf0);
