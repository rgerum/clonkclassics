/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The player records of the frontend: CPlayerInfo (one *.c4p) with its crew
   (CClonkInfo, one per *.c4o). The CArray instances (CPlayerInfoArray,
   CClonkInfoArray) are the template code of afxtempl.h.

   4.07: errors are passed to a compiled-out log call (the empty 0x41051f);
   those calls are kept as comments. */

#include "stdafx.h"
#include "resource.h"
#include "PlayerInfo.h"
#include "ClonkApp.h"
#include "FrontendGroup.h"
#include "FrontendUtil.h"

//------------------------------------ CClonkInfo ---------------------------------

// 4.07: 0x4020be
CClonkInfo::CClonkInfo()
  {
  m_bRetired=0;
  }

//------------------------------------ CPlayerInfo --------------------------------

// 4.07: 0x4020d1
CPlayerInfo::CPlayerInfo()
  {
  m_fParticipating=FALSE;
  m_Crew.SetSize(0,32);
  }

// 4.07: 0x40213d
CPlayerInfo::~CPlayerInfo()
  {
  }

// 4.07: 0x40218b
BOOL CPlayerInfo::Load()
  {
  C4FrontendGroup hGroup;

  // Open player file
  // 4.07: a failed Open only goes to the log; the core load below fails then
  if (!hGroup.Open(m_strFilename))
    { /* Log(hGroup.GetError()); 4.07: removed log call (0x41051f) */ }

  // Player core
  if (!C4PlayerInfoCore::Load(hGroup))
    {
    // Log(hGroup.GetError()); 4.07: removed log call (0x41051f)
    return FALSE;
    }

  // Portrait
  m_dibPortrait.LoadFromGroup(hGroup,LoadResString(IDS_FILE_PORTRAIT));

  // Crew
  m_Crew.SetSize(0);
  CClonkInfo ClonkInfo;
  hGroup.ResetSearch();
  while (ClonkInfo.LoadNext(hGroup))
    m_Crew.Add(ClonkInfo);

  // Close player file
  if (!hGroup.Close())
    { /* Log(hGroup.GetError()); 4.07: removed log call (0x41051f) */ }

  return TRUE;
  }

// 4.07: 0x4022c5
BOOL CPlayerInfo::Save(CString strPortrait)
  {
  C4FrontendGroup hGroup;

  // Open player file
  if (!hGroup.Open(m_strFilename,TRUE))
    { /* Log(hGroup.GetError()); 4.07: removed log call (0x41051f) */ }

  // Player core
  if (!hGroup.Add("C4Player.c4b",(C4PlayerInfoCore*)this,sizeof(C4PlayerInfoCore)))
    { /* Log(hGroup.GetError()); 4.07: removed log call (0x41051f) */ }

  // Crew: replace all clonk files
  if (!hGroup.Delete("*.c4o"))
    { /* Log(hGroup.GetError()); 4.07: removed log call (0x41051f) */ }
  for (int cnt=0; cnt<m_Crew.GetSize(); cnt++)
    if (!m_Crew[cnt].Add(hGroup))
      { /* Log(hGroup.GetError()); 4.07: removed log call (0x41051f) */ }

  // Portrait
  if (strPortrait=="remove")
    hGroup.Delete(LoadResString(IDS_FILE_PORTRAIT));
  else if (!strPortrait.IsEmpty())
    if (!hGroup.Add(strPortrait,LoadResString(IDS_FILE_PORTRAIT)))
      { /* Log(hGroup.GetError()); 4.07: removed log call (0x41051f) */ }

  // Maker and password
  hGroup.SetMaker(((CClonkApp*)AfxGetApp())->m_strUserName);
  hGroup.SetPassword("7548476146");

  // Close player file
  if (!hGroup.Close())
    { /* Log(hGroup.GetError()); 4.07: removed log call (0x41051f) */ }

  return TRUE;
  }
