/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The application object: start-up (configuration, language DLL, players,
   rounds, object definitions, rank systems, intro and splash), the main
   dialog, and the player/round lists that every dialog uses. */

#include "stdafx.h"
#include "ClonkApp.h"
#include "resource.h"
#include "FrontendUtil.h"
#include "FrontendGroup.h"
#include "FrontendEngine.h"
#include "AboutDlg.h"
#include "IntroDlg.h"
#include "MessageDlg.h"
#include "MainDlg.h"

#include <StdFile.h>
#include <C4Config.h> // CalcRegistrationCode

// 4.07: 0x46f118. CRT initializer 0x4030b5, atexit destructor 0x4030cb.
CClonkApp theApp;

// 4.07: 0x456870 (base CWinApp 0x45bbf0)
BEGIN_MESSAGE_MAP(CClonkApp, CWinApp)
  //{{AFX_MSG_MAP(CClonkApp)
  ON_COMMAND(ID_APP_ABOUT, OnAppAbout)
  //}}AFX_MSG_MAP
  ON_COMMAND(ID_HELP_FINDER, CWinApp::OnHelpFinder)
END_MESSAGE_MAP()

// 4.07: 0x402c22
CClonkApp::CClonkApp()
  {
  // 4.07: C4RankSystem::Default on both rank systems (the port's
  // C4RankSystem constructor calls it already)
  m_PlayerRanks.Default();
  m_ClonkRanks.Default();
  m_hResBitmaps=NULL;
  m_hLangDll=NULL;
  m_hResource=NULL;
  // Frontend version 4.0.7, serial version 12
  m_iVersion1=4; m_iVersion2=0; m_iVersion3=7;
  m_iSerialVersion=12;
  m_Players.SetSize(0,0x10);
  m_Folders.SetSize(0,8);
  m_Rounds.SetSize(0,0x20);
  }

// 4.07: 0x402eb8 (the members only)
CClonkApp::~CClonkApp()
  {
  }

// 4.07: 0x4030d5
BOOL CClonkApp::InitInstance()
  {
  // One instance only: a second frontend quits without a message
  if (OpenMutex(MUTEX_ALL_ACCESS,TRUE,LoadResString(57446))) return FALSE;
  CreateMutex(NULL,TRUE,LoadResString(57446));

  srand((unsigned)time(NULL));
  m_strSection=LoadResString(57464); // "General"
  SetRegistryKey(LoadResString(57462)); // "RedWolf Design"

  // Paths and configuration
  InitPaths();
  LoadConfig();
  CreateDirectory(m_strPlayerPath,NULL);
  CreateDirectory(m_strRoundPath,NULL);
  // CD mode
  if (IsDirWritable(m_strPlayerPath)) m_bCDMode=false;
  else m_bCDMode=true;
  RegisterFileClasses(m_strExePath+"Clonk.c4x");
  m_iComCtlVersion=GetComCtlVersion();
  if (m_iComCtlVersion==0) m_iComCtlVersion=400;

  // Language
  LoadLanguageList();
  LoadLanguageDll();
  SetHelpFile();
  m_hResBitmaps=AfxGetResourceHandle();
  m_hResource=AfxGetResourceHandle();

  if (m_bFirstRun) SetDefaultKeys();

  // Fonts, palette, skins, image lists
  CreateFonts();
  LoadPaletteResource(0x71,&m_Palette);
  m_dibTab.LoadResource(0x66,NULL);
  m_dibButton.LoadResource(0x64,NULL);
  m_dibBackground.LoadResource(0x65,NULL);
  CreateImageLists();

  // Intro and splash
  CIntroDlg dlgIntro;
  if (m_bShowIntro) dlgIntro.DoModal();
  if (m_bShowSplash) dlgIntro.CreateSplash();

  CheckRegistration();

  // Leftovers of the last run
  EraseItem(m_strTempPath+LoadResString(57365)); // ~EditRound.c4s
  DeleteFile(m_strTempPath+LoadResString(57491)); // ~Music.tmp

  m_hRichEdit=LoadLibrary(LoadResString(57461)); // RichEd32.dll
  if (m_hRichEdit)
    {
    // Downgrading
    if (m_iSerialVersion<m_iSerialFEVersion)
      {
      CMessageDlg dlgMessage(57523); // "Downgrading is uncool."
      dlgMessage.DoModal();
      }
    WriteProfileInt(m_strSection,"SerialFEVersion",m_iSerialVersion);

    // Players and rounds
    LoadPlayers();
    LoadRounds();

    // Loose object definitions
    if (!ImportNewObjects(m_strExePath+"*.c4d",m_strExePath+"Objects.c4g",m_strExePath+"Sound.c4g",LoadResString(57394)))
      AfxMessageBox(57395,MB_ICONEXCLAMATION);

    // Object definitions
    if (!m_Defs.Load(m_strExePath+"Objects.c4g",0x28,m_strLanguage))
      AfxMessageBox(57425,MB_ICONEXCLAMATION);

    // Rank systems
    m_PlayerRanks.Init("Software\\RedWolf Design\\Clonk 4\\PlayerRanks",LoadResString(57355),200);
    m_ClonkRanks.Init("Software\\RedWolf Design\\Clonk 4\\ClonkRanks",LoadResString(57353),1000);

    // Splash off
    dlgIntro.DestroyWindow();

    // Colour depth
    if (GetScreenBitsPerPixel()<15)
      {
      CMessageDlg dlgMessage(57421);
      dlgMessage.DoModal();
      }

    WriteProfileInt(m_strSection,"FirstRun",0);

    // The main dialog
    CMainDlg dlg;
    m_pMainWnd=&dlg;
    dlg.DoModal();
    SaveParticipants();
    }

  // No message loop of its own
  return FALSE;
  }

// 4.07: 0x403776
int CClonkApp::ExitInstance()
  {
  EraseItem(m_strTempPath+LoadResString(57365)); // ~EditRound.c4s
  DeleteFile(m_strTempPath+LoadResString(57491)); // ~Music.tmp
  if (m_hRichEdit) FreeLibrary(m_hRichEdit);
  if (m_hLangDll) FreeLibrary(m_hLangDll);
  return CWinApp::ExitInstance();
  }

// 4.07: 0x40384a
void CClonkApp::OnAppAbout()
  {
  CAboutDlg aboutDlg;
  aboutDlg.DoModal();
  }

// 4.07: 0x403891
void CClonkApp::LoadPlayers()
  {
  BeginWaitCursor();
  m_Players.SetSize(0);
  CFileFind ffFind;
  CStringArray astrFailed;
  BOOL fFound=ffFind.FindFile(m_strPlayerPath+"*.c4p");
  while (fFound)
    {
    fFound=ffFind.FindNextFile();
    if (!LoadPlayer(m_strPlayerPath+ffFind.GetFileName()))
      astrFailed.Add(GetFileName(ffFind.GetFileName()));
    }
  // Invalid players: 'Invalid players: "a", "b".'
  if (astrFailed.GetSize())
    {
    CString strMessage=LoadResString(57418);
    for (int cnt=0; cnt<astrFailed.GetSize(); cnt++)
      strMessage+="\""+astrFailed[cnt]+"\", ";
    strMessage.SetAt(strMessage.GetLength()-2,'.');
    AfxMessageBox(strMessage,MB_ICONEXCLAMATION,0);
    }
  RestoreParticipants();
  EndWaitCursor();
  }

// 4.07: 0x403a81
BOOL CClonkApp::LoadPlayer(CString strFilename, int iIndex)
  {
  CPlayerInfo *pPlayer;
  if (iIndex==-1)
    {
    m_Players.SetSize(m_Players.GetSize()+1);
    pPlayer=&m_Players[m_Players.GetSize()-1];
    pPlayer->m_strFilename=strFilename;
    }
  else
    pPlayer=&m_Players[iIndex];
  BOOL fResult=pPlayer->Load();
  if (!fResult && (iIndex==-1))
    m_Players.RemoveAt(m_Players.GetSize()-1);
  return fResult;
  }

// 4.07: 0x403b33
void CClonkApp::LoadRounds()
  {
  BeginWaitCursor();
  m_Folders.SetSize(0);
  m_Rounds.SetSize(0);
  CFileFind ffFind;
  CStringArray astrFailed;

  // Folders
  BOOL fFound=ffFind.FindFile(m_strRoundPath+"*.c4f");
  while (fFound)
    {
    fFound=ffFind.FindNextFile();
    m_Folders.SetSize(m_Folders.GetSize()+1);
    CFolderInfo &rFolder=m_Folders[m_Folders.GetSize()-1];
    rFolder.m_strFilename=m_strRoundPath+ffFind.GetFileName();
    if (!rFolder.Load(astrFailed))
      {
      m_Folders.RemoveAt(m_Folders.GetSize()-1);
      astrFailed.Add(GetFileName(ffFind.GetFileName()));
      }
    }
  ffFind.Close();

  // Single rounds
  C4FrontendGroup hGroup;
  fFound=ffFind.FindFile(m_strRoundPath+"*.c4s");
  while (fFound)
    {
    fFound=ffFind.FindNextFile();
    // 4.07 bug: the entry is added before the '~' check, so a temporary
    // round ("~...") leaves an empty CRoundInfo in the list.
    m_Rounds.SetSize(m_Rounds.GetSize()+1);
    CRoundInfo *pRound=&m_Rounds[m_Rounds.GetSize()-1];
    if (GetFileName(ffFind.GetFileName()).Left(1)!="~")
      {
      // 4.07: a failed Open/Close calls the empty 0x41051f with
      // hGroup.GetError() (a removed log call)
      if (!hGroup.Open(ffFind.GetFilePath())) { }
      if (!pRound->Load(hGroup))
        {
        m_Rounds.RemoveAt(m_Rounds.GetSize()-1);
        astrFailed.Add(GetFileName(ffFind.GetFileName()));
        }
      else
        pRound->m_strFilename=m_strRoundPath+ffFind.GetFileName();
      if (!hGroup.Close()) { }
      }
    }

  // Invalid rounds
  if (astrFailed.GetSize())
    {
    CString strMessage=LoadResString(57419);
    for (int cnt=0; cnt<astrFailed.GetSize(); cnt++)
      strMessage+="\""+astrFailed[cnt]+"\", ";
    strMessage.SetAt(strMessage.GetLength()-2,'.');
    AfxMessageBox(strMessage,MB_ICONEXCLAMATION,0);
    }

  EndWaitCursor();
  }

// 4.07: 0x403fa3
void CClonkApp::PrepareEditRound(CRoundInfo *pRound)
  {
  CString strTempFile=m_strTempPath+LoadResString(57364); // ~EditRound.tmp
  _chmod(strTempFile,_S_IWRITE);
  EraseItem(strTempFile);
  // Copy the scenario file, or extract it from its folder
  if (pRound->m_iFolder==-1)
    {
    CopyItem(pRound->m_strFilename,strTempFile);
    _chmod(strTempFile,_S_IWRITE);
    }
  else
    {
    // 4.07: failures call the empty 0x41051f with hGroup.GetError()
    C4FrontendGroup hGroup;
    if (!hGroup.Open(m_Folders[pRound->m_iFolder].m_strFilename)) { }
    if (!hGroup.ExtractEntry(pRound->m_strFilename,strTempFile)) { }
    if (!hGroup.Close()) { }
    }
  // The scenario core and the round data
  memcpy((void*)(C4Scenario*)&m_EditRound,(void*)(C4Scenario*)pRound,0x3500);
  m_EditRound.m_strMaker=pRound->m_strMaker;
  m_EditRound.m_strFilename=pRound->m_strFilename;
  if (pRound->m_iFolder==-1)
    m_strEditRoundPath.Empty();
  else
    m_strEditRoundPath=m_Folders[pRound->m_iFolder].m_strFilename;
  m_EditRound.m_iFolder=pRound->m_iFolder;
  // The round's own definitions (Pro mode)
  m_Defs.RemoveTemporary();
  if (m_iUserMode>1)
    m_Defs.Load(strTempFile,0x68,m_strLanguage);
  }

// 4.07: 0x4041b0
void CClonkApp::RestoreParticipants()
  {
  CString strEntry;
  CString strName;
  CStringArray astrNames;
  int cnt,cnt2;
  // Section "PlayerPage", values "Participant%i"; the first defaults to Twonky
  for (cnt=0; cnt<4; cnt++)
    {
    strEntry.Format(LoadResString(57466),cnt);
    strName=GetProfileString(LoadResString(57468),strEntry,(cnt==0) ? "Twonky" : "");
    if (strName.GetLength())
      astrNames.Add(strName);
    }
  for (cnt=0; cnt<astrNames.GetSize(); cnt++)
    for (cnt2=0; cnt2<m_Players.GetSize(); cnt2++)
      if (astrNames[cnt]==m_Players[cnt2].Name)
        m_Players[cnt2].m_fParticipating=TRUE;
  }

// 4.07: 0x404327
void CClonkApp::SaveParticipants()
  {
  CStringArray astrNames;
  int iCount=0;
  astrNames.SetSize(4);
  for (int cnt=0; cnt<m_Players.GetSize(); cnt++)
    if (m_Players[cnt].m_fParticipating)
      astrNames[iCount++]=m_Players[cnt].Name;
  // 4.07: all four values are written; unused ones become ""
  CString strEntry;
  for (int cnt=0; cnt<astrNames.GetSize(); cnt++)
    {
    strEntry.Format(LoadResString(57466),cnt);
    WriteProfileString(LoadResString(57468),strEntry,astrNames[cnt]);
    }
  }

// 4.07: 0x404438
int CClonkApp::CountParticipants()
  {
  int iCount=0;
  for (int cnt=0; cnt<m_Players.GetSize(); cnt++)
    if (m_Players[cnt].m_fParticipating)
      iCount++;
  return iCount;
  }

// 4.07: 0x404460
void CClonkApp::SetDefaultKeys()
  {
  int iKeys[4*10] =
    {
    'Q','W','E','A','S','D','Z','X','C','V',
    VK_NUMPAD7,VK_NUMPAD8,VK_NUMPAD9,VK_NUMPAD4,VK_NUMPAD5,VK_NUMPAD6,VK_NUMPAD1,VK_NUMPAD2,VK_NUMPAD3,VK_NUMPAD0,
    'I','O','P','K','L',0xc0,0xbc,0xbe,0xbd,'M', // VK_OEM_3, VK_OEM_COMMA, VK_OEM_PERIOD, VK_OEM_MINUS
    '1','2','3','4','5','6','7','8','9','0'
    };
  CString strEntry;
  CString strFormat=LoadResString(57469); // "Kbd%iKey%i"
  CString strSection=LoadResString(57463); // "Controls"
  int *pKey=iKeys;
  for (int iSet=1; iSet<=4; iSet++)
    for (int iKey=1; iKey<=10; iKey++)
      {
      strEntry.Format(strFormat,iSet,iKey);
      WriteProfileInt(strSection,strEntry,*pKey++);
      }
  }

// 4.07: 0x404664
void CClonkApp::InitPaths()
  {
  char szPath[_MAX_PATH+1];
  // Start directory
  GetCurrentDirectory(_MAX_PATH,szPath);
  m_strStartPath=CString(szPath)+"\\";
  // Exe directory
  GetModuleFileName(AfxGetInstanceHandle(),szPath,_MAX_PATH);
  m_strExePath=GetPath(CString(szPath));
  // Temp path: the system's, else the exe directory, else the Windows directory
  GetTempPath(_MAX_PATH,szPath);
  m_strTempPath=szPath;
  if (m_strTempPath.GetLength()==0) m_strTempPath=m_strExePath;
  if (!IsDirWritable(m_strTempPath))
    {
    GetWindowsDirectory(szPath,_MAX_PATH);
    m_strTempPath=CString(szPath)+"\\";
    }
  WriteProfileString(m_strSection,"TempPath",m_strTempPath);
  // Log path: the exe directory if writable, else the temp path
  m_strLogPath = IsDirWritable(m_strExePath) ? m_strExePath : m_strTempPath;
  WriteProfileString(m_strSection,"LogPath",m_strLogPath);
  }

// GetLangName/GetVersion of the language DLLs
typedef void (*LangNameProc)(char *szName);
typedef void (*LangVersionProc)(int *piVer1, int *piVer2, int *piVer3);

// 4.07: 0x404838
void CClonkApp::LoadLanguageList()
  {
  // German is built into Clonk4.exe
  m_astrLangCodes.Add("DE");
  m_astrLangNames.Add("Deutsch");
  // C4Lng*.dll of the right version
  CFileFind ffFind;
  BOOL fFound=ffFind.FindFile("C4Lng*.dll");
  while (fFound)
    {
    fFound=ffFind.FindNextFile();
    CString strFilename=ffFind.GetFileName();
    char szName[100]=""; // 4.07: memset from the empty string 0x472adc
    LangNameProc fnGetLangName=NULL;
    LangVersionProc fnGetVersion=NULL;
    int iVer1,iVer2,iVer3;
    HMODULE hModule=LoadLibrary(strFilename);
    if (hModule)
      {
      fnGetLangName=(LangNameProc)GetProcAddress(hModule,"GetLangName");
      if (hModule) fnGetVersion=(LangVersionProc)GetProcAddress(hModule,"GetVersion");
      }
    if (fnGetLangName) fnGetLangName(szName);
    if (fnGetVersion) fnGetVersion(&iVer1,&iVer2,&iVer3);
    if (hModule) FreeLibrary(hModule);
    if (szName[0] && fnGetLangName && fnGetVersion)
      if ((iVer1==m_iVersion1) && (iVer2==m_iVersion2) && (iVer3==m_iVersion3))
        {
        // "C4Lng" + code + ".dll"
        m_astrLangCodes.Add(strFilename.Mid(5,2));
        m_astrLangNames.Add(szName);
        }
    }
  ffFind.Close();
  }

// 4.07: 0x4049ef
void CClonkApp::LoadConfig()
  {
  m_strPlayerPath=m_strExePath+GetProfileString(m_strSection,"PlayerPath","");
  m_strRoundPath=m_strExePath+GetProfileString(m_strSection,"RoundPath","");
  m_bNarrowColumns=GetProfileInt(m_strSection,"NarrowColumns",0);
  m_bFirstRun=GetProfileInt(m_strSection,"FirstRun",1);
  m_iUserMode=GetProfileInt(m_strSection,"UserMode",0);
  m_iSerialFEVersion=GetProfileInt(m_strSection,"SerialFEVersion",0);
  // 4.07: all four in ShowDlgs (57472), also FEMusic and FESamples
  m_bShowIntro=GetProfileInt(LoadResString(57472),"IntroDlg",1);
  m_bShowSplash=GetProfileInt(LoadResString(57472),"SplashDlg",1);
  m_bMusic=GetProfileInt(LoadResString(57472),"FEMusic",1);
  m_bSamples=GetProfileInt(LoadResString(57472),"FESamples",1);
  }

// 4.07: 0x404bfb
void CClonkApp::CreateFonts()
  {
  LOGFONT lf;
  memset(&lf,0,sizeof(lf)); // 4.07: 0x3c
  lf.lfHeight=GetProfileInt(m_strSection,"FEFontSize",8)*10;
  lstrcpy(lf.lfFaceName,GetProfileString(m_strSection,"FEFontName",LoadResString(57489))); // "MS Sans Serif"
  m_fntNormal.CreatePointFontIndirect(&lf,NULL);
  // Bold: 2 pt larger
  lf.lfHeight+=20;
  lf.lfWeight=700;
  m_fntBold.CreatePointFontIndirect(&lf,NULL);
  }

// 4.07: 0x404cc4
void CClonkApp::CheckRegistration()
  {
  m_strUserName=GetProfileString(m_strSection,"UserName","");
  CString strRegCode=GetProfileString(m_strSection,"RegCode","");
  CString strCalcCode=CalcRegistrationCode(m_strUserName,"Monsterangriff");
  if ((strRegCode==strCalcCode) && strCalcCode.GetLength())
    m_iRegistered=1;
  else
    m_iRegistered=0;
  // Developer levels by command line (string 57358: US "Disasters", DE "Katastrophen")
  if (m_iRegistered==1)
    {
    if (LoadResString(57358)==m_lpCmdLine)
      m_iRegistered=2;
    else if (LoadResString(57358)+"_"==m_lpCmdLine)
      m_iRegistered=3;
    }
  }

// 4.07: 0x404e37
void CClonkApp::CreateImageLists()
  {
  LoadImageListResource(0x6b,&m_imlIcons,32,32);
  m_imlSmallIcons.Create(0x68,16,0,RGB(255,0,255));
  }

// 4.07: 0x404e67
void CClonkApp::SetHelpFile()
  {
  CString strHelpFile;
  strHelpFile=m_strExePath+"Clonk4"+m_strLanguage+".hlp";
  if (FileExists(strHelpFile))
    {
    if (m_pszHelpFilePath) free((void*)m_pszHelpFilePath);
    m_pszHelpFilePath=_strdup(strHelpFile);
    }
  }

// 4.07: 0x404f45
void CClonkApp::LoadLanguageDll()
  {
  CString strEntry="Language";
  m_strLanguage=GetProfileString(m_strSection,strEntry,"US");
  WriteProfileString(m_strSection,strEntry,m_strLanguage);
  CString strDll="C4Lng"+m_strLanguage+".dll";
  // 4.07: the result of comparing the language with "DE" is not used
  // (a removed branch)
  m_hLangDll=LoadLibrary(strDll);
  if (m_hLangDll)
    AfxSetResourceHandle(m_hLangDll);
  }
