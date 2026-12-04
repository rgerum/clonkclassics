/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Some file helpers */

/* This is purely nostalgic. Use at your own risk. No support. */

//------------------------- Type Definitions --------------------------------

typedef struct { BYTE reserved[21];
		 BYTE attr;
		 WORD time;
		 WORD date;
		 DWRD size;
		 char name[13];
	       } DENTRYTYPE;

//----------------------------- Constants -----------------------------------

const int MaxDEntry=255;

//------------------------- Directory Access ---------------------------------

// use of icons/windows/colors is to be worked over

void MakePathAllF(char *path)
  {
  char *strcnt,*ptlb, *sptr;
  char tstr[256];
  BYTE bis=0;
  int cnt;
  for (sptr=path; *sptr; sptr++)
    if (*sptr==92) bis=1;
  if (!bis) { sprintf(path,"*.*"); return; }
  else
    {
    for (strcnt=path; *strcnt; strcnt++)
      if (*strcnt==92) ptlb=strcnt;
    for (cnt=0; (path+cnt<=ptlb); cnt++)
      tstr[cnt]=*(path+cnt);
    tstr[cnt]='*'; tstr[cnt+1]='.'; tstr[cnt+2]='*'; tstr[cnt+3]=0;
    sprintf(path,"%s",tstr);
    }
  }

void ClearUpPath(char *path)
  {
  char tstr[256];
  char *strptr;
  int tstrptr=0;
  BYTE cwb=0;
  for (strptr=path; *strptr; strptr++);
  for (strptr--; strptr>=path; strptr--)
    {
    if (*strptr==92)
      {
      if (cwb>0) cwb--;
      if (strptr-1>=path) if (*(strptr-1)=='.')
	{
	cwb++;
	if (strptr-2>=path) if (*(strptr-2)=='.')
	  cwb++;
	}
      }
    if (cwb==0) { tstr[tstrptr]=*strptr; tstrptr++; }
    }
  for (tstrptr--, strptr=path; tstrptr>=0; tstrptr--, strptr++)
    *strptr=tstr[tstrptr];
  *strptr=0;
  }

void ChangePath(char *path, char *npath)
  {
  char tstr[256],tstr2[256];
  int cnt,ptlb=-1;
  for (cnt=0; *(path+cnt); cnt++)
    if (*(path+cnt)==92) ptlb=cnt;
  for (cnt=0; cnt<=ptlb; cnt++)
    tstr[cnt]=*(path+cnt);
  tstr[cnt]=0;
  sprintf(tstr2,"%s%s\\",tstr,npath);
  for (cnt=0; *(path+(cnt+ptlb+1)); cnt++)
    tstr[cnt]=*(path+(cnt+ptlb+1));
  tstr[cnt]=0;
  sprintf(path,"%s%s",tstr2,tstr);
  ClearUpPath(path);
  }

void AddPathToFile(char *filen, char *pathn)
  {
  char tstr[256],tstr2[256];
  int cnt,ptlb=-1;
  for (cnt=0; *(pathn+cnt); cnt++)
    if (*(pathn+cnt)==92) ptlb=cnt;
  for (cnt=0; cnt<=ptlb; cnt++)
    tstr[cnt]=*(pathn+cnt);
  tstr[cnt]=0;
  sprintf(tstr2,"%s%s",tstr,filen);
  sprintf(filen,"%s",tstr2);
  }

BYTE FindEntry(char *path, BYTE atr) // Finds first directory entry
  {
  union REGS Regs;
  struct SREGS SRegs;
  Regs.h.ah=0x4E;
  Regs.x.cx=atr;
  SRegs.ds=FP_SEG(path);
  Regs.x.dx=FP_OFF(path);
  intdosx(&Regs,&Regs,&SRegs);
  return !Regs.x.cflag;
  }

BYTE NextEntry(void) // Finds next directory entry
  {
  union REGS Regs;
  Regs.h.ah=0x4F;
  intdos(&Regs,&Regs);
  return !Regs.x.cflag;
  }

void SetDTA(DENTRYTYPE *dptr) // Sets DTA to new address
  {
  union REGS Regs;
  struct SREGS SRegs;
  Regs.h.ah=0x1A;
  SRegs.ds=FP_SEG(dptr);
  Regs.x.dx=FP_OFF(dptr);
  intdosx(&Regs,&Regs,&SRegs);
  }

int FSSubGetDir(DENTRYTYPE *dbuf, char *path, BYTE atr)
  {
  int total=0;
  DENTRYTYPE entry;
  char fdpath[256];
  SetDTA(&entry);
  sprintf(fdpath,"%s",path); MakePathAllF(fdpath);
  if (FindEntry(fdpath,16))
    do
      if (entry.attr & 16) { *(dbuf+total)=entry; total++; }
    while (NextEntry() && (total<MaxDEntry));
  if (total>=MaxDEntry) return MaxDEntry;
  if (FindEntry(path,atr))
    do
      { *(dbuf+total)=entry; total++; }
    while (NextEntry() && (total<MaxDEntry));
  return total;
  }

void FSSubDisData(char* path, char* filen, int ennum)
  {
  char ostr[20];
  DLBoxF(15,29,309,37,WG1); DLSOut(path,15,29,WT1,0);
  DLBoxF(226,49,304,55,WG1); DLSOut(filen,227,50,WT1,0);
  sprintf(ostr,"Entries: %04d",ennum);
  DLBoxF(225,58,277,63,WG1); DLSOut(ostr,225,58,WT1,0);
  }

void FSSubDisEntry(DENTRYTYPE* eptr, int dex, int dey, BYTE clr)
  {
  char estr[100];
  if (eptr->attr & 16) sprintf(estr,"C%s@",eptr->name);
  else sprintf(estr,"%s",eptr->name);
  DLSOut(estr,dex,dey,clr,0);
  sprintf(estr,"%10lu %02d.%02d.%04d %02d:%02d %c%c%c%c%c",eptr->size,eptr->date & 31,(eptr->date >> 5 & 15),(eptr->date >> 9)+1980,eptr->time >> 11,eptr->time >> 5 & 63,
	  (eptr->attr&1)?'R':' ',(eptr->attr&2)?'H':' ',(eptr->attr&4)?'S':' ',(eptr->attr&8)?'V':' ',(eptr->attr&16)?'D':' ');
  DLSOut(estr,dex+60,dey,clr,0);
  }

void FSSubDisplay(DENTRYTYPE* dbuf, int cpos, int cchc, int dnum)
  {
  int cnt;
  DLBoxF(218,57,222,161,WG1);
  if (dnum!=0) DLBoxF(218,57+cpos*105/dnum,222,57+cpos*104/dnum+BoundBy(2100/dnum,0,105),WB1);
  for (cnt=0; cnt<20; cnt++)
    {
    DLBoxF(16,50+6*cnt,214,54+6*cnt,((cpos+cnt)==cchc) ? WB1 : WG1);
    if (cpos+cnt<dnum)
      FSSubDisEntry((dbuf+(cnt+cpos)),17,50+6*cnt,((cpos+cnt)==cchc) ? WT2 : WT1);
    }
  if (dnum==0) DLSOut("No files found.",17,50,WT1,0);
  }

void DLFileSelect(char *message, char *fname, char *pname)
  {
  COMMAND finc;
  DENTRYTYPE entr[MaxDEntry];
  int noe,dpos=0,dchc,odchc;
  BYTE lflag,atr=0;
  char tempstr[256];
  do
  {
  DefCBA(1);
  DrawWindowT(10,15,310,175,message);
  DLFrameF(15,48,215,170,WB1); DLFrameF(217,56,223,162,WB1);
  DLFrameF(225,48,305,56,WB1); DLFrameF(15,40,215,48,WB1);
  DLFrameF(225,40,305,48,WB1);
  DLSOut("DL Fileselect 1.2",225,158,WT1,0);
  DLSOut("          Name       Size       Date  Time Status",17,42,WT1,0);
  DLSOut("Filename",227,42,WT1,0);
  DLSOut("R:Read only",225,64,WT1,0); DLSOut("H:Hidden",225,70,WT1,0);
  DLSOut("S:System file",225,76,WT1,0); DLSOut("V:Volume label",225,82,WT1,0);
  DLSOut("D:Directory",225,88,WT1,0);
  ClearIcons();
  CreateIcon(0,225,164,39,"OK",0);
  CreateIcon(1,266,164,39,"Cancel",0);
  CreateIcon(2,217,48,6,"#",0);
  CreateIcon(3,217,164,6,"$",0);
  CreateIcon(4,225,94,80,"Show hidden files",(atr & 2));
  CreateIcon(5,225,102,80,"Show system files",(atr & 4));
  CreateIcon(6,225,110,80,"Show volume labels",(atr & 8));
  do
    {
    lflag=0;
    DrawIcon(4); DrawIcon(5); DrawIcon(6);
    noe=FSSubGetDir(entr,pname,atr);
    dpos=BoundBy(dpos,0,BoundBy(noe-20,0,noe-20));
    dchc=-1;
    FSSubDisData(pname,fname,noe); FSSubDisplay(entr,dpos,dchc,noe);
    do
      {
      finc=InCom();
      if (finc.b)
	switch (IconIn(finc.x,finc.y))
	  {
	  case 0: lflag=1; 						         break;
	  case 1: lflag=2; 						         break;
	  case 2: if (dpos>0)      { dpos--; FSSubDisplay(entr,dpos,dchc,noe); } break;
	  case 3: if (dpos<noe-20) { dpos++; FSSubDisplay(entr,dpos,dchc,noe); } break;
	  case 4: if (atr & 2) atr-=2; else atr|=2; lflag=3; Icon[4].icac=(atr & 2); break;
	  case 5: if (atr & 4) atr-=4; else atr|=4; lflag=3; Icon[5].icac=(atr & 4); break;
	  case 6: if (atr & 8) atr-=8; else atr|=8; lflag=3; Icon[6].icac=(atr & 8); break;
	  }
      switch (finc.cn)
	{
	case 27: lflag=2;						       break;
	case 13: lflag=1;						       break;
	}
      if (finc.b && Inside(finc.x,16,214) && Inside(finc.y,50,169) && (noe!=0))
	{
	odchc=dchc;
	dchc=BoundBy(dpos+(finc.y-50)/6,0,noe-1);
	sprintf(fname,"%s",entr[dchc].name);
	FSSubDisData(pname,fname,noe); FSSubDisplay(entr,dpos,dchc,noe);
	if (odchc==dchc) lflag=1;
	}
      if (finc.b && Inside(finc.x,218,222) && Inside(finc.y,57,161))
	{
	dpos=BoundBy(noe*(finc.y-57)/105-10,0,BoundBy(noe-20,0,noe-20));
	FSSubDisData(pname,fname,noe); FSSubDisplay(entr,dpos,dchc,noe);
	}
      if (finc.b && Inside(finc.x,226,304) && Inside(finc.y,49,55))
	{
	sprintf(tempstr,"%s",fname);
	LineInput("Enter new filename:",fname,13);
	if (!(*fname)) sprintf(fname,"%s",tempstr);
	lflag=4;
	}
      if (finc.b && Inside(finc.x,16,309) && Inside(finc.y,29,37))
	{
	sprintf(tempstr,"%s",pname);
	LineInput("Enter new path:",pname,70);
	if (!(*pname)) sprintf(pname,"%s",tempstr);
	lflag=4;
	}
      if (dchc>-1) if (entr[dchc].attr & 16)
	{
	ChangePath(pname,entr[dchc].name);
	fname[0]=0; lflag=3;
	}
      }
    while (lflag==0);
    }
  while (lflag==3);
  }
  while (lflag==4);
  if (lflag==2) *fname=0;
  if (*fname)
    AddPathToFile(fname,pname);
  DefCBA(0);
  }
