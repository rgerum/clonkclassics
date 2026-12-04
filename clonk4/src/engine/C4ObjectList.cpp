/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* Dynamic object list */

/* 4.07: a doubly linked list sorted by Category & C4D_SortLimit, higher
   categories first; a new object goes in front of the objects of its own
   category. The list keeps the sum of its objects' masses in Mass. */

#include <C4Include.h>

// 4.07: 0x424ce0 (Default inlined)
C4ObjectList::C4ObjectList()
  {
  Last=NULL;
  First=NULL;
  Mass=0;
  }

// 4.07: 0x424d00
void C4ObjectList::Clear()
  {
  C4ObjectLink *cLnk,*nextLnk;
  for (cLnk=First; cLnk; cLnk=nextLnk)
    { nextLnk=cLnk->Next; delete cLnk; }
  Last=NULL;
  First=NULL;
  }

// Fills ListIDBuffer with the ids of the list's objects of dwCategory
// (4.07: inlined in GetListID and ListIDCount)
static void FillListIDBuffer(C4ObjectList *pList, DWORD dwCategory)
  {
  C4ObjectLink *clnk;
  C4Def *cdef;
  int cnt;
  // Clear id list
  for (cnt=0; cnt<C4ObjectList_MaxListID; cnt++) ListIDBuffer[cnt]=C4ID_None;
  // Scan for ids
  for (clnk=pList->First; clnk && clnk->Obj; clnk=clnk->Next)
    {
    // Category check (0xffffffff: all, no def lookup)
    if (dwCategory!=C4D_All)
      {
      if (!(cdef=Game.Defs.ID2Def(clnk->Obj->Def->id))) continue;
      if (!(cdef->Category & dwCategory)) continue;
      }
    // Add to list if new id
    C4ID id=clnk->Obj->Def->id;
    for (cnt=0; cnt<C4ObjectList_MaxListID; cnt++)
      {
      if (ListIDBuffer[cnt]==id) break;
      if (ListIDBuffer[cnt]==C4ID_None) { ListIDBuffer[cnt]=id; break; }
      }
    }
  }

// 4.07: 0x424d30
C4ID C4ObjectList::GetListID(DWORD dwCategory, int Index)
  {
  int cnt;
  BOOL fSorted;
  C4ID idBuf;

  FillListIDBuffer(this,dwCategory);

  // Sort by id
  do
    {
    fSorted=TRUE;
    for (cnt=1; cnt<C4ObjectList_MaxListID; cnt++)
      {
      if (!ListIDBuffer[cnt-1] || !ListIDBuffer[cnt]) break;
      if (ListIDBuffer[cnt]<ListIDBuffer[cnt-1])
        {
        idBuf=ListIDBuffer[cnt-1];
        ListIDBuffer[cnt-1]=ListIDBuffer[cnt];
        ListIDBuffer[cnt]=idBuf;
        fSorted=FALSE;
        }
      }
    }
  while (!fSorted);

  // Return element
  if (Inside(Index,0,C4ObjectList_MaxListID-1)) return ListIDBuffer[Index];
  return C4ID_None;
  }

// 4.07: 0x424e00
int C4ObjectList::ListIDCount(DWORD dwCategory)
  {
  int cnt;

  FillListIDBuffer(this,dwCategory);

  // Count
  for (cnt=0; cnt<C4ObjectList_MaxListID; cnt++)
    if (ListIDBuffer[cnt]==C4ID_None) return cnt;
  return C4ObjectList_MaxListID;
  }

// 4.07: 0x424ea0
BOOL C4ObjectList::Add(C4Object *nObj)
  {
  C4ObjectLink *nLnk,*cLnk;

  if (!nObj || !nObj->Def) return FALSE;

  // Create new link
  if (!(nLnk=new C4ObjectLink)) return FALSE;
  nLnk->Obj=nObj;

  // Find the first link of the same or a lower category
  for (cLnk=First; cLnk; cLnk=cLnk->Next)
    if ((cLnk->Obj->Category & C4D_SortLimit) <= (nObj->Category & C4D_SortLimit))
      break;

  // Insert before that link
  if (cLnk)
    {
    nLnk->Next=cLnk;
    nLnk->Prev=cLnk->Prev;
    cLnk->Prev=nLnk;
    if (nLnk->Prev) nLnk->Prev->Next=nLnk;
    else First=nLnk;
    }
  // Or add at the end
  else
    {
    nLnk->Next=NULL;
    nLnk->Prev=Last;
    if (Last) Last->Next=nLnk;
    Last=nLnk;
    if (!First) First=nLnk;
    }

  // Add mass
  Mass+=nObj->Mass;

  return TRUE;
  }

// 4.07: 0x424f50
BOOL C4ObjectList::Remove(C4Object *pObj)
  {
  C4ObjectLink *cLnk;

  // Find link
  for (cLnk=First; cLnk; cLnk=cLnk->Next)
    if (cLnk->Obj==pObj) break;
  if (!cLnk) return FALSE;

  // Remove link from list
  if (cLnk->Prev) cLnk->Prev->Next=cLnk->Next;
  else First=cLnk->Next;
  if (cLnk->Next) cLnk->Next->Prev=cLnk->Prev;
  else Last=cLnk->Prev;

  // Delete link
  delete cLnk;

  // Subtract mass
  Mass-=pObj->Mass;
  if (Mass<0) Mass=0;

  return TRUE;
  }

// 4.07: 0x424fd0
C4Object* C4ObjectList::Find(C4ID id, int iOwner)
  {
  C4ObjectLink *cLnk;
  for (cLnk=First; cLnk; cLnk=cLnk->Next)
    if (cLnk->Obj->Status)
      if (cLnk->Obj->Def->id==id)
        if ((iOwner==ANY_OWNER) || (cLnk->Obj->Owner==iOwner))
          return cLnk->Obj;
  return NULL;
  }

// 4.07: 0x425020
C4Object* C4ObjectList::FindOther(C4ID id, int iOwner)
  {
  C4ObjectLink *cLnk;
  for (cLnk=First; cLnk; cLnk=cLnk->Next)
    if (cLnk->Obj->Status)
      if (cLnk->Obj->Def->id!=id)
        if ((iOwner==ANY_OWNER) || (cLnk->Obj->Owner==iOwner))
          return cLnk->Obj;
  return NULL;
  }

// 4.07: 0x425070
C4Object* C4ObjectList::GetObject(int Index)
  {
  int cIdx;
  C4ObjectLink *cLnk;
  for (cLnk=First,cIdx=0; cLnk; cLnk=cLnk->Next)
    if (cLnk->Obj->Status)
      {
      if (cIdx==Index) return cLnk->Obj;
      cIdx++;
      }
  return NULL;
  }

// 4.07: 0x4250a0
C4ObjectLink* C4ObjectList::GetLink(C4Object *pObj)
  {
  if (!pObj) return NULL;
  C4ObjectLink *cLnk;
  for (cLnk=First; cLnk; cLnk=cLnk->Next)
    if (cLnk->Obj==pObj)
      return cLnk;
  return NULL;
  }

// 4.07: 0x4250c0
int C4ObjectList::ObjectCount(C4ID id)
  {
  C4ObjectLink *cLnk;
  int iCount=0;
  for (cLnk=First; cLnk; cLnk=cLnk->Next)
    if (cLnk->Obj->Status)
      if ((id==C4ID_None) || (cLnk->Obj->Def->id==id))
        iCount++;
  return iCount;
  }

// 4.07: 0x4250f0
void C4ObjectList::MassCount()
  {
  C4ObjectLink *cLnk;
  int iMass=0;
  for (cLnk=First; cLnk; cLnk=cLnk->Next)
    if (cLnk->Obj->Status)
      iMass+=cLnk->Obj->Mass;
  Mass=iMass;
  }

// 4.07: 0x421790
void C4ObjectList::CloseMenus(C4ObjectList *pList)
  {
  C4ObjectLink *cLnk;
  for (cLnk=pList->First; cLnk && cLnk->Obj; cLnk=cLnk->Next)
    cLnk->Obj->CloseMenu();
  }

// 4.07: 0x414cf0
void C4ObjectList::DrawList(C4ObjectList *pList, int iSelection, int iX, int iY, int iWdt, int iHgt, BYTE byBackCol)
  {
  C4ObjectLink *cLnk;
  C4Object *cObj;
  int iPics,iPicWdt,iFirst,iStart,cnt;
  // Number of pictures
  if (iHgt<1) return;
  iPics=iWdt/iHgt;
  if (iPics<1) return;
  iPicWdt=iWdt/iPics;
  // Background
  DrawBox(lpTarget,iX,iY,iX+iWdt-1,iY+iHgt-1,byBackCol);
  // First visible picture: selection centered
  iFirst=Max(pList->ObjectCount()-iPics,0);
  iStart=iSelection-iPics/2;
  if (iStart<0) iFirst=0;
  else if (iStart<=iFirst) iFirst=iStart;
  // Draw pictures
  cnt=0;
  for (cLnk=pList->First; cLnk && (cObj=cLnk->Obj); cLnk=cLnk->Next)
    if (cObj->Status)
      {
      if (Inside(cnt,iFirst,iFirst+iPics-1))
        {
        DrawObjectPicture(cObj,iX,iY,iPicWdt,iHgt,cnt==iSelection);
        iX+=iPicWdt;
        }
      cnt++;
      }
  }

// 4.07: 0x414e00
void C4ObjectList::DrawIDList(C4ObjectList *pList, DWORD dwCategory, int iSelection, int iX, int iY, int iWdt, int iHgt)
  {
  int iPics,iPicWdt,iFirst,iStart,cnt,iCount;
  C4ID idDef;
  // Number of pictures
  if (iHgt<1) return;
  iPics=iWdt/iHgt;
  if (iPics<1) return;
  iPicWdt=iWdt/iPics;
  // Background
  DrawBox(lpTarget,iX,iY,iX+iWdt-1,iY+iHgt-1,0);
  // First visible picture: selection centered
  iFirst=Max(pList->ListIDCount(dwCategory)-iPics,0);
  iStart=iSelection-iPics/2;
  if (iStart<0) iFirst=0;
  else if (iStart<=iFirst) iFirst=iStart;
  // Draw pictures with counts
  for (cnt=0; (idDef=pList->GetListID(dwCategory,cnt)); cnt++)
    if (Inside(cnt,iFirst,iFirst+iPics-1))
      {
      iCount=pList->ObjectCount(idDef);
      DrawDefPicture(idDef,0,iX,iY,iPicWdt,iHgt,cnt==iSelection);
      if (iCount>1)
        {
        sprintf(OSTR,"%dx",iCount);
        StringOutShadow(OSTR,iX+iPicWdt-1,iY+iHgt-TextHeight()-1,5,1,ARight);
        }
      iX+=iPicWdt;
      }
  }
