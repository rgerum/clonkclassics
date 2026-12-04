/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Dynamic object list */

/* 4.07: a doubly linked list sorted by Category & C4D_SortLimit (Add).
   There is no enumeration, saving or szEnumerated; ObjectCount takes only
   an id. DrawList, DrawIDList and CloseMenus are cdecl functions that get
   the list passed explicitly; they are static members here. */

#pragma once

#include <C4Prototypes.h>
#include <C4Constants.h>
#include <C4Id.h>

// 4.07: sizeof 0xc (operator new(0xc) in Add)
class C4ObjectLink
  {
  public:
    C4Object *Obj;       // +0x0
    C4ObjectLink *Prev;  // +0x4
    C4ObjectLink *Next;  // +0x8
  };

// 4.07: GetListID's static scratch list (C4ID[500] at 0x4960d8)
const int C4ObjectList_MaxListID = 500;

// 4.07: sizeof 0xc
class C4ObjectList
  {
  public:
    // 4.07: 0x424ce0 (Default inlined: First=Last=NULL, Mass=0)
    C4ObjectList();
    // 4.07?: the destructor is folded with Clear (the dtor thunk points to 0x424d00)
    ~C4ObjectList() { Clear(); }
  public:
    C4ObjectLink *First; // +0x0
    C4ObjectLink *Last;  // +0x4
    int Mass;            // +0x8
  public:
    // 4.07: 0x424d00
    void Clear();
    // 4.07: 0x424ea0 (sorted by Category & C4D_SortLimit; Mass+=pObj->Mass)
    BOOL Add(C4Object *nObj);
    // 4.07: 0x424f50
    BOOL Remove(C4Object *pObj);
    // 4.07: 0x424fd0
    C4Object* Find(C4ID id, int iOwner=ANY_OWNER);
    // 4.07: 0x425020 (first object with an id other than id)
    C4Object* FindOther(C4ID id, int iOwner=ANY_OWNER);
    // 4.07: 0x425070
    C4Object* GetObject(int Index=0);
    // 4.07: 0x4250a0
    C4ObjectLink* GetLink(C4Object *pObj);
    // 4.07: 0x4250c0 (id only; C4ID_None counts all)
    int ObjectCount(C4ID id=C4ID_None);
    // 4.07: 0x4250f0 (stores the sum in Mass; returns nothing)
    void MassCount();
    // 4.07: 0x424d30 (dwCategory 0xffffffff = all; sorted ids in the static list ListIDBuffer)
    C4ID GetListID(DWORD dwCategory, int Index);
    // 4.07: 0x424e00
    int ListIDCount(DWORD dwCategory);
  public:
    // 4.07: 0x421790 (cdecl; CloseMenu on each object)
    static void CloseMenus(C4ObjectList *pList);
    // 4.07: 0x414cf0 (cdecl; 4.07-only: a scrolled row of object pictures in the current output surface)
    static void DrawList(C4ObjectList *pList, int iSelection, int iX, int iY, int iWdt, int iHgt, BYTE byBackCol);
    // 4.07: 0x414e00 (cdecl; one picture per id with its count)
    static void DrawIDList(C4ObjectList *pList, DWORD dwCategory, int iSelection, int iX, int iY, int iWdt, int iHgt);
  };

extern C4ID ListIDBuffer[C4ObjectList_MaxListID]; // 4.07: 0x4960d8 (static in C4ObjectList.cpp)
