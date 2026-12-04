/* Copyright (C) 1994-2002  Matthes Bender  RedWolf Design GmbH */

/* Help system of Standard Visual Interface used in Clonk 3 */

/* This is purely nostalgic. Use at your own risk. No support. */

#include <stdio.h>

#include <standard.h>
#include <stdvga.h>
#include <svi.h>

const int MaxHLinkLen=30;

typedef struct HLINK { int start,end;
		       char link[MaxHLinkLen+1];
		       HLINK *next;
		     };


char *HelpIndex="#NO INDEX",*HPrgName;
BYTE HelpRunning=0,HelpOK=0;
FILE *HelpFile;

BYTE SearchFile(FILE *file, char *index)
  {
  int fchr,cntok,needok,inptr,loops=0;
  long lpos;
  BYTE exok=0;
  needok=SLen(index); cntok=inptr=0;
  do
    {
    fchr=fgetc(file);
    if (fchr==EOF) { rewind(file); fchr=fgetc(file); loops++; if (loops>=2) exok=2; }

    if (fchr==index[inptr])
      { cntok++; inptr++; if (cntok==needok) exok=1; }
    else
      { cntok=inptr=0; }
    }
  while (!exok);
  if (exok==1)
    {
    fchr=fgetc(file); if (fchr==EOF) rewind(file); // Advance one, assumably
    return 1;                                      // next line (jump 0x0A)
    }
  return 0;
  }

HLINK *NewHLink(HLINK *fhlink)
  {
  HLINK *rval;
  if (!(rval=new HLINK)) return 0;
  rval->next=fhlink;
  return rval;
  }

void ClearHLinks(HLINK *fhlink)
  {
  HLINK *nxtl;
  while (fhlink) { nxtl=fhlink->next; delete fhlink; fhlink=nxtl; }
  }

void Help(void)
  {
  int cic=0,fchr,tox,toy,clsptr;
  BYTE exok;
  HLINK *fhlink,*clink;
  char cindex[MaxHLinkLen],lindex[MaxHLinkLen],tindex[MaxHLinkLen];
  HelpRunning=1;
  if (!HelpOK) { Message("Help not available|due to errors"); return; }
  SCopy(HelpIndex,cindex,MaxHLinkLen);
  SCopy("#NO INDEX",lindex,MaxHLinkLen);
  DrawWindow(15,25,305,174);
  SOut("SVI Hyperhelp 1.0",20,30,WT1);
  SOut(HPrgName,300,30,WT1,-1,2);
  DFrame(20,37,300,160,WB2);
  do
    {
    fhlink=clink=0;
    Capitalize(cindex);
    DBox(21,38,299,159,WB1);
    SOut(cindex+1,22,39,WT1);
    DFrame(21,45,299,45,WB2);
    if (!SearchFile(HelpFile,cindex))
      SOut("Index not found in help file.",22,47,WT1);
    else
      {
      tox=toy=0;
      fchr=fgetc(HelpFile);
      while ((fchr!=EOF) && (fchr!='#') && (tox+toy*69<69*18))
	{
	switch (fchr)
	  {
	  case 0x0A: // Line feed
	    tox=0; toy++;
	    break;
	  case 0xE2: // HLink on/off
	    if (clink)
	      { clink->end=tox-1+toy*69; clink->link[clsptr]=0; clink=0; }
	    else
	      {
	      if (!(clink=NewHLink(fhlink)))
		{ Message("Insufficient memory for HLinks|Help aborted"); ClearHLinks(fhlink); return; }
	      fhlink=clink;
	      clink->start=tox+toy*69;
	      clink->link[0]='#'; clsptr=1;
	      }
	    break;
	  default:   // Char out
	    if (tox>68) { tox=0; toy++; }
	    COut((char)fchr,22+4*tox,47+6*toy,(clink) ? CRD : WT1,-1);
	    if (clink)
	      if (clsptr<MaxHLinkLen) clink->link[clsptr++]=fchr;
	    tox++;
	    break;
	  }
	fchr=fgetc(HelpFile);
	}
      if (fchr==EOF) rewind(HelpFile);
      if (clink) { clink->end=tox-1+toy*69; clink->link[clsptr]=0; clink=0; }
      }
    ClearIcons();
    CreateIcon(0,240,164,59,"Exit");
    CreateZone(1,22,47,274,106,0);
    CreateIcon(2,20,164,60,"Previous");
    CreateIcon(3,83,164,60,"Contents");

    do
      {
      exok=2;
      switch (EIcIncom(&cic))
	{
	case -1: case 0: exok=1; break;
	case  1:
	  tox=BoundBy((MouseX()-22)/4,0,68)+69*BoundBy((MouseY()-47)/6,0,17);
	  clink=fhlink;
	  while (clink)
	    {
	    if (Inside(tox,clink->start,clink->end))
	      {
	      SCopy(cindex,lindex,MaxHLinkLen);
	      SCopy(clink->link,cindex,MaxHLinkLen);
	      exok=0;
	      }
	    clink=clink->next;
	    }
	  break;
	case 2:
	  SCopy(cindex,tindex,MaxHLinkLen);
	  SCopy(lindex,cindex,MaxHLinkLen);
	  SCopy(tindex,lindex,MaxHLinkLen);
	  exok=0;
	  break;
	case 3:
	  SCopy(cindex,lindex,MaxHLinkLen);
	  SCopy("#CONTENTS",cindex,MaxHLinkLen);
	  exok=0;
	  break;
	}
      }
    while (exok==2);
    ClearHLinks(fhlink);
    }
  while (!exok);
  HelpRunning=0;
  }

BYTE InitHelp(char *prgname, char *fname)
  {
  if (!(HelpFile=fopen(fname,"r+"))) return 0;
  HelpOK=1;
  HPrgName=prgname;
  return 1;
  }

void DeInitHelp(void)
  {
  if (HelpOK) fclose(HelpFile);
  }