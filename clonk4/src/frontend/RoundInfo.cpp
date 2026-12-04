/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The round records of the frontend: CRoundInfo (one scenario) and
   CFolderInfo (one round folder with its scenarios). The CArray instances
   (CRoundInfoArray, CFolderInfoArray) are the template code of afxtempl.h.

   4.07: the load functions report errors through a log call that was
   compiled out: they still pass their message or hGroup.GetError() to an
   empty function (0x41051f, COMDAT-folded with CMainDlg::OnDeveloperCommand).
   Those calls are kept as comments. */

#include "stdafx.h"
#include "resource.h"
#include "RoundInfo.h"
#include "ClonkApp.h"
#include "FrontendGroup.h"
#include "FrontendUtil.h"

#include <C4Id.h>

//------------------------------------ CRoundInfo ---------------------------------

// 4.07: 0x401673
CRoundInfo::CRoundInfo()
  {
  m_iFolder=-1;
  m_pDesc=NULL; m_iDescSize=0;
  m_bUnknown0x3524=0;
  m_bDeleted=0;
  }

// 4.07: 0x4016e3
CRoundInfo::~CRoundInfo()
  {
  delete [] m_pDesc;
  }

// 4.07: 0x401741
BOOL CRoundInfo::Load(C4Group &hGroup)
  {
  CClonkApp *pApp=(CClonkApp*)AfxGetApp();
  int iSize;

  // Scenario core
  if (!C4Scenario::Load(hGroup))
    {
    // Log("\nLoad round failure"); 4.07: removed log call (0x41051f)
    return FALSE;
    }

  // Maker
  m_strMaker=hGroup.GetMaker();

  // Title: the line "<language code>:<title>" of Title.txt
  char *pTitles=NULL;
  if (hGroup.AccessEntry(LoadResString(IDS_FILE_TITLETXT),&iSize))
    {
    pTitles=new char[iSize+1];
    if (!hGroup.Read(pTitles,iSize))
      { /* Log(hGroup.GetError()); 4.07: removed log call (0x41051f) */ }
    pTitles[iSize]=0;
    }
  if (pTitles)
    {
    CString strLine;
    char *pTok=pTitles;
    while (TRUE)
      {
      strLine=strtok(pTok,"\n\r");
      if (strLine.IsEmpty()) break;
      if (strLine.Mid(0,2)==pApp->m_strLanguage)
        lstrcpy(Head.Title,strLine.Mid(3));
      pTok=NULL;
      }
    delete [] pTitles;
    }
  // Default title
  if (!Head.Title[0])
    lstrcpy(Head.Title,LoadResString(IDS_ROUNDTITLE));

  // Description: Desc<language>.rtf, else any Desc*.rtf
  CString strDesc="Desc"+pApp->m_strLanguage+".rtf";
  if (hGroup.AccessEntry(strDesc,&iSize)
   || hGroup.AccessEntry(LoadResString(IDS_FILE_DESCRTF),&iSize))
    {
    delete [] m_pDesc;
    m_pDesc=new char[iSize];
    m_iDescSize=iSize;
    if (!hGroup.Read(m_pDesc,iSize))
      { /* Log(hGroup.GetError()); 4.07: removed log call (0x41051f) */ }
    }

  // Title picture
  m_dibTitle.LoadFromGroup(hGroup,LoadResString(IDS_FILE_TITLEBMP));

  return TRUE;
  }

// 4.07: 0x4019ec
void CRoundInfo::Clear()
  {
  m_bDeleted=1;
  lstrcpy(Head.Title,LoadResString(IDS_OBJECT_DELETED));
  delete [] m_pDesc; m_pDesc=NULL;
  m_strFilename.Empty();
  m_dibTitle.Clear();
  }

// 4.07: 0x401a67
void CRoundInfo::AddCooperativeGoalObjects()
  {
  // Cooperative round
  if (Game.Mode==0)
    {
    // Goldmine: gold in the earth
    if (Game.CooperativeGoal==1)
      {
      if (!Landscape.InEarth.GetIDCount(C4Id("GOLD")))
        Landscape.InEarth.SetIDCount(C4Id("GOLD"),1,TRUE);
      Landscape.Layers.Set("Gold",5);
      }
    // Monsterkill: monsters
    else if (Game.CooperativeGoal==2)
      {
      if (!Animals.FreeLife.GetIDCount(C4Id("MONS")))
        Animals.FreeLife.SetIDCount(C4Id("MONS"),3,TRUE);
      }
    }
  }

//------------------------------------ CFolderInfo --------------------------------

// 4.07: 0x401aff
CFolderInfo::CFolderInfo()
  {
  m_pDesc=NULL; m_iDescSize=0;
  m_bDeleted=0;
  }

// 4.07: 0x401b56
CFolderInfo::~CFolderInfo()
  {
  delete [] m_pDesc;
  }

// 4.07: 0x401bb3
BOOL CFolderInfo::Load(CStringArray &rFailed)
  {
  CClonkApp *pApp=(CClonkApp*)AfxGetApp();
  C4FrontendGroup hGroup;
  int iSize;
  char szEntry[_MAX_PATH+1];

  // Open folder
  if (!hGroup.Open(m_strFilename))
    {
    // Log(hGroup.GetError()); 4.07: removed log call (0x41051f)
    return FALSE;
    }

  // Title picture
  m_dibTitle.LoadFromGroup(hGroup,LoadResString(IDS_FILE_TITLEBMP));

  // Titles: one line "<language code>:<title>" per language
  char *pTitles=NULL;
  if (hGroup.AccessEntry(LoadResString(IDS_FILE_TITLETXT),&iSize))
    {
    pTitles=new char[iSize+1];
    if (!hGroup.Read(pTitles,iSize))
      {
      // Log(hGroup.GetError()); 4.07: removed log call (0x41051f)
      delete [] pTitles; pTitles=NULL;
      }
    else
      pTitles[iSize]=0;
    }
  if (pTitles)
    {
    CString strTitles(pTitles);
    CStringArray astrLines;
    int iLines=StrSegmentCount(strTitles,"\r\n");
    int cnt;
    for (cnt=0; cnt<iLines; cnt++)
      astrLines.Add(StrGetSegment(strTitles,"\r\n",cnt));
    for (cnt=0; cnt<iLines; cnt++)
      m_mapTitles[astrLines[cnt].Left(2)]=astrLines[cnt].Mid(3);
    delete [] pTitles;
    }

  // Description: Desc<language>.rtf, else any Desc*.rtf
  // 4.07 bug: a description loaded before is not freed (Load runs once per entry)
  CString strDesc="Desc"+pApp->m_strLanguage+".rtf";
  if (hGroup.AccessEntry(strDesc,&iSize)
   || hGroup.AccessEntry(LoadResString(IDS_FILE_DESCRTF),&iSize))
    {
    m_pDesc=new char[iSize];
    m_iDescSize=iSize;
    if (!hGroup.Read(m_pDesc,iSize))
      { /* Log(hGroup.GetError()); 4.07: removed log call (0x41051f) */ }
    }

  // Scenarios: each one a new entry of the round array
  hGroup.ResetSearch();
  while (hGroup.FindNextEntry("*.c4s",szEntry))
    {
    C4FrontendGroup hRound;
    if (!hRound.OpenAsChild(&hGroup,szEntry))
      { /* Log(hRound.GetError()); 4.07: removed log call (0x41051f) */ }
    pApp->m_Rounds.SetSize(pApp->m_Rounds.GetSize()+1);
    CRoundInfo *pRound=&pApp->m_Rounds[pApp->m_Rounds.GetSize()-1];
    if (!pRound->Load(hRound))
      {
      pApp->m_Rounds.RemoveAt(pApp->m_Rounds.GetSize()-1);
      rFailed.Add(GetFileName(m_strFilename)+"\\"+szEntry);
      }
    else
      {
      pRound->m_strFilename=szEntry;
      // 4.07: the folder is the last entry of the folder array (CClonkApp::LoadRounds)
      pRound->m_iFolder=pApp->m_Folders.GetSize()-1;
      m_Rounds.Add(pApp->m_Rounds.GetSize()-1);
      }
    if (!hRound.Close())
      { /* Log(hRound.GetError()); 4.07: removed log call (0x41051f) */ }
    }

  // Close folder
  if (!hGroup.Close())
    { /* Log(hGroup.GetError()); 4.07: removed log call (0x41051f) */ }

  return TRUE;
  }

// 4.07: 0x4020a0
void CFolderInfo::Clear()
  {
  m_bDeleted=1;
  delete [] m_pDesc; m_pDesc=NULL;
  m_dibTitle.Clear();
  }
