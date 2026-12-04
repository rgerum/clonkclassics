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
    C4IDList();
  public: // Port: public (Planet: protected) so the layout can be checked
		C4ID id[C4IDListSize];
		int32_t Count[C4IDListSize];
  public:
		// General
		void Default();
    // Access by direct index
    C4ID GetID(int index, int *ipCount=NULL);
    int  GetCount(int index);
    BOOL SetCount(int index, int iCount);
    // Access by ID
    int  GetIDCount(C4ID c_id);
    BOOL IncreaseIDCount(C4ID c_id, BOOL fAddNewID=TRUE);
    BOOL DecreaseIDCount(C4ID c_id, BOOL fRemoveEmptyID=TRUE);
    int  GetNumberOfIDs();
    // Access by category-sorted index
    // (These need C4DefList; see C4_HAVE_DEFLIST in C4IDList.cpp.)
    C4ID GetID(C4DefList &rDefs, DWORD dwCategory, int index, int *ipCount=NULL);
    int  GetNumberOfIDs(C4DefList &rDefs, DWORD dwCategory);
    // Aux
    BOOL Consolidate();
    void ConsolidateValids(C4DefList &rDefs);
		void SortByValue(C4DefList &rDefs);
		int	 GetValue(C4DefList &rDefs);
    void Load(C4DefList &rDefs, DWORD dwCategory);
		// TODO: Draw (0x414f80) comes with the graphics code.
  };

CHECK_OFFSET(C4IDList, id, 0x00);
CHECK_OFFSET(C4IDList, Count, 0x78);
CHECK_SIZE(C4IDList, 0xf0);
