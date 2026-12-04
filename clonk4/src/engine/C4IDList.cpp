/* Copyright (C) 1998-2000  Matthes Bender  RedWolf Design */

/* At static list of C4IDs */

#include <C4Include.h>

// 4.07: 0x41c130
C4IDList::C4IDList()
  {
  Default();
  }

// 4.07: 0x41c140
void C4IDList::Default()
  {
  ZeroMem(this,sizeof(C4IDList));
  }

// 4.07: 0x41c150
C4ID C4IDList::GetID(int index, int *ipCount)
  {
  if (!Inside(index,0,C4IDListSize-1)) return C4ID_None;
  if (ipCount) *ipCount=Count[index];
  return id[index];
  }

// 4.07: 0x41c180
int C4IDList::GetCount(int index)
  {
  if (!Inside(index,0,C4IDListSize-1)) return 0;
  return Count[index];
  }

// 4.07: 0x41c1a0
BOOL C4IDList::SetCount(int index, int iCount)
  {
  if (!Inside(index,0,C4IDListSize-1)) return FALSE;
  Count[index]=iCount;
  return TRUE;
  }

// 4.07: 0x41c1d0
int C4IDList::GetIDCount(C4ID c_id)
  {
  int cnt;
  for (cnt=0; cnt<C4IDListSize; cnt++)
    if (id[cnt]==c_id)
			return Count[cnt];
  return 0;
  }

// 4.07: 0x41c200
int C4IDList::GetNumberOfIDs()
  {
  int cnt,iTotal;
  for (cnt=0,iTotal=0; cnt<C4IDListSize; cnt++)
    if (id[cnt]!=C4ID_None) iTotal++;
  return iTotal;
  }

// 4.07: 0x41c220
BOOL C4IDList::IncreaseIDCount(C4ID c_id, BOOL fAddNewID)
  {
  int cnt;
  // Check for existing count to increase
  for (cnt=0; cnt<C4IDListSize; cnt++)
    if (id[cnt]==c_id) { Count[cnt]++; return TRUE; }
  // ID not in list and no add desired
  if (!fAddNewID) return TRUE;
  // Add new id
  for (cnt=0; cnt<C4IDListSize; cnt++)
    if (id[cnt]==C4ID_None)
      { id[cnt]=c_id; Count[cnt]=1; return TRUE; }
  // ID not in list and no add possible
  return FALSE;
  }

// 4.07: 0x41c290
BOOL C4IDList::DecreaseIDCount(C4ID c_id, BOOL fRemoveEmptyID)
  {
  int cnt;
  BOOL fOkay;
  // Find id to decrease
  for (cnt=0; cnt<C4IDListSize; cnt++)
    if (id[cnt]==c_id)
      {
      fOkay=FALSE;
      if (Count[cnt]>0) { Count[cnt]--; fOkay=TRUE; }
      if (Count[cnt]==0) if (fRemoveEmptyID)
        { id[cnt]=C4ID_None; Consolidate(); }
      return fOkay;
      }
  // ID not in list
  return FALSE;
  }

// 4.07: 0x41c3f0
// Removes all empty id gaps from the list.
BOOL C4IDList::Consolidate()
  {
  int cnt,cnt2;
  BOOL fCons=FALSE;
  for (cnt=0; cnt<C4IDListSize-1; cnt++)
    if (id[cnt]==C4ID_None) // This one is empty
      for (cnt2=cnt+1; cnt2<C4IDListSize; cnt2++) // Search rest of list
        if (id[cnt2]!=C4ID_None) // id found: consolidate
          {
          id[cnt]=id[cnt2]; Count[cnt]=Count[cnt2];
          id[cnt2]=C4ID_None; Count[cnt2]=0;
          fCons=TRUE;
          break;
          }
  return fCons;
  }


// 4.07: 0x41c2f0
// Access by category-sorted index
C4ID C4IDList::GetID(C4DefList &rDefs, DWORD dwCategory, int index, int *ipCount)
  {
  int cnt,cindex=-1;
  C4Def *cDef;
  if (ipCount) *ipCount=0;
  for (cnt=0; cnt<C4IDListSize; cnt++)
    if ((dwCategory==C4D_All) || ( (cDef=rDefs.ID2Def(id[cnt])) && (cDef->Category & dwCategory) ) )
      {
      cindex++;
      if (cindex==index) { if (ipCount) *ipCount=Count[cnt]; return id[cnt]; }
      }
  return C4ID_None;
  }

// 4.07: 0x41c390
int C4IDList::GetNumberOfIDs(C4DefList &rDefs, DWORD dwCategory)
  {
  int cnt,idnum=0;
  C4Def *cDef;
  for (cnt=0; cnt<C4IDListSize; cnt++)
    if (id[cnt]!=C4ID_None)
      if ((dwCategory==C4D_All) || ( (cDef=rDefs.ID2Def(id[cnt])) && (cDef->Category & dwCategory) ) )
        idnum++;
  return idnum;
  }

// 4.07: 0x41c450
// 4.07 returns nothing (Planet returns Consolidate's result).
void C4IDList::ConsolidateValids(C4DefList &rDefs)
  {
  int cnt;
  for (cnt=0; cnt<C4IDListSize; cnt++)
    if (id[cnt]!=C4ID_None)
      if (!rDefs.ID2Def(id[cnt]))
        id[cnt]=C4ID_None;
  Consolidate();
  }

// 4.07: 0x41c490
void C4IDList::SortByValue(C4DefList &rDefs)
	{
	BOOL fBubble;
	int cnt;
	C4Def *cdef1,*cdef2;
	C4ID t_id; int t_count;
	do
		{
		fBubble=FALSE;
		for (cnt=0; cnt+1<C4IDListSize; cnt++)
			if ((id[cnt]!=C4ID_None) && (id[cnt+1]!=C4ID_None))
				if ((cdef1=rDefs.ID2Def(id[cnt])) && (cdef2=rDefs.ID2Def(id[cnt+1])))
					if (cdef1->Value > cdef2->Value)
						{
						t_id=id[cnt+1]; t_count=Count[cnt+1];
						id[cnt+1]=id[cnt]; Count[cnt+1]=Count[cnt];
						id[cnt]=t_id; Count[cnt]=t_count;
						fBubble=TRUE;
						}
		}
	while (fBubble);
	}

// 4.07: 0x41c520
int C4IDList::GetValue(C4DefList &rDefs)
	{
	int cnt,value=0;
	C4Def *cdef;
	for (cnt=0; cnt<C4IDListSize; cnt++)
		if (id[cnt]!=C4ID_None)
			if (cdef=rDefs.ID2Def(id[cnt]))
				value+= cdef->Value * Count[cnt];
	return value;
	}

// 4.07: 0x41c560
void C4IDList::Load(C4DefList &rDefs, DWORD dwCategory)
	{
	C4Def *cdef;
	Default();
	for (int cnt=0; (cnt<C4IDListSize) && (cdef=rDefs.GetDef(cnt,dwCategory)); cnt++)
		id[cnt] = cdef->id;
	}

// 4.07: 0x414f80
// The ids of dwCategory as a row of pictures (height iHgt, as many as fit
// in iWdt), scrolled so that iSelection is in the middle; the selected one
// is highlighted. Counts ("%dx") are drawn at the bottom right of each
// picture if fCounts, zero counts only if fShowZero.
void C4IDList::Draw(C4IDList *pList, int iSelection, DWORD dwCategory, int iX, int iY, int iWdt, int iHgt, BOOL fShowZero, BOOL fCounts)
	{
	int iCount,iItemWdt,iFirstItem,cnt;
	C4ID c_id; int c_count;
	if (iHgt<1) return;
	if ((iCount=iWdt/iHgt)<1) return;
	iItemWdt=iWdt/iCount;
	DrawBox(lpTarget,iX,iY,iX+iWdt-1,iY+iHgt-1,0);
	// First visible item
	iFirstItem=Max(pList->GetNumberOfIDs(Game.Defs,dwCategory)-iCount,0);
	if (iSelection-iCount/2<0) iFirstItem=0;
	else if (iSelection-iCount/2<=iFirstItem) iFirstItem=iSelection-iCount/2;
	// Draw
	for (cnt=0; (c_id=pList->GetID(Game.Defs,dwCategory,cnt,&c_count)); cnt++)
		if (Inside(cnt,iFirstItem,iFirstItem+iCount-1))
			{
			DrawDefPicture(c_id,0,iX,iY,iItemWdt,iHgt,cnt==iSelection);
			sprintf(OSTR,"%dx",c_count);
			if (fCounts && ((c_count>0) || fShowZero))
				StringOutShadow(OSTR,iX+iItemWdt-1,iY+iHgt-TextHeight(0)-1,5,1,2);
			iX+=iItemWdt;
			}
	}
