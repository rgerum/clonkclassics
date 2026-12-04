/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The application object. InitInstance loads the configuration, the
   language DLL, the players, rounds, object definitions and rank systems,
   shows the intro/splash dialog, then runs CMainDlg modally and returns
   FALSE (the app has no message loop of its own). See CLASSES.md "How the
   frontend works".

   4.07: CWinApp is 0xc0 bytes; the members below start at +0xc0. The
   profile lives under HKCU\Software\RedWolf Design\Clonk 4 (Port: the
   engine's StdRegistry config file). Every dialog keeps AfxGetApp() as
   CClonkApp* (the app-module copy of AfxGetApp at 0x41be46). */

#pragma once

#include "stdafx.h"
#include "Dib.h"
#include "PlayerInfo.h"
#include "RoundInfo.h"
#include "FrontendDefList.h"

#include <C4RankSystem.h>

// 4.07: sizeof 0x39bc according to CLASSES.md (last CString at +0x39b8),
// but the round option pages read and write a byte at +0x39bc
// (m_fExtendedGoals), so 4.07? sizeof 0x39c0. vtable 0x4568c0.
class CClonkApp : public CWinApp
  {
  public:
    // CWinApp(NULL); SetSize grow 0x10/8/0x20 of the three arrays; CDibs,
    // image lists, fonts, palette; FE version 4.0.7 serial 12
    CClonkApp(); // 4.07: 0x402c22
    virtual ~CClonkApp(); // 4.07: 0x402eb8 (scalar deleting 0x402e6b)

  public:
    int m_iRegistered;                // +0xc0 0 unregistered, 1 registered, 2/3 developer levels (CheckRegistration)
    int m_iUserMode;                  // +0xc4 frontend complexity: 0 Beginner, 1 Advanced, 2 Pro (UserMode)
    CPlayerInfoArray m_Players;       // +0xc8 *.c4p (pData +0xcc, size +0xd0)
    CFolderInfoArray m_Folders;       // +0xdc *.c4f (pData +0xe0, size +0xe4)
    CRoundInfoArray m_Rounds;         // +0xf0 *.c4s (pData +0xf4, size +0xf8)
    CString m_strLogPath;             // +0x104 exe dir if writable, else TempPath
    CString m_strExePath;             // +0x108 GetModuleFileName directory
    CString m_strStartPath;           // +0x10c current directory at start
    CString m_strTempPath;            // +0x110 GetTempPath (exe or Windows dir if not writable)
    CString m_strPlayerPath;          // +0x114 PlayerPath
    CString m_strRoundPath;           // +0x118 RoundPath
    CString m_strSection;             // +0x11c profile section "General" (57464)
    CString m_strLanguage;            // +0x120 profile "Language" (2 chars)
    CStringArray m_astrLangCodes;     // +0x124 language DLL name parts (C4Lng<code>.dll)
    CStringArray m_astrLangNames;     // +0x138 language names ("Deutsch" first); size at +0x140
    CDib m_dibTab;                    // +0x14c bitmap 0x66, tab skin (CMainTabCtrl), page backgrounds
    CDib m_dibButton;                 // +0x15c bitmap 0x64, button skin (CBitmapButtonEx)
    CDib m_dibBackground;             // +0x16c bitmap 0x65, dialog background
    CImageList m_imlIcons;            // +0x17c LoadImageListResource (HIMAGELIST at +0x180)
    CImageList m_imlSmallIcons;       // +0x184 bitmap 0x68, 16 px, magenta (HIMAGELIST at +0x188; rank icons)
    HMODULE m_hLangDll;               // +0x18c C4Lng*.dll
    HMODULE m_hRichEdit;              // +0x190 RichEd32.dll
    HINSTANCE m_hResBitmaps;          // +0x194 resource module for bitmaps (the language DLL)
    HINSTANCE m_hResource;            // +0x198 copy of the resource handle
    CFont m_fntNormal;                // +0x19c FEFontName/FEFontSize (HFONT at +0x1a0); sent with WM_SETFONT everywhere
    CFont m_fntBold;                  // +0x1a4 +2 pt, weight 700 (HFONT at +0x1a8)
    CPalette m_Palette;               // +0x1ac 256 colours from bitmap 0x71 (HPALETTE at +0x1b0)
    BOOL m_bShowIntro;                // +0x1b4 ShowDlgs\IntroDlg
    BOOL m_bShowSplash;               // +0x1b8 ShowDlgs\SplashDlg
    BOOL m_bFirstRun;                 // +0x1bc General\FirstRun
    BOOL m_bMusic;                    // +0x1c0 FEMusic
    BOOL m_bSamples;                  // +0x1c4 FESamples
    BOOL m_bNarrowColumns;            // +0x1c8 NarrowColumns
    CFrontendDefList m_Defs;          // +0x1cc (0xc) definitions and their icons (HIMAGELIST at +0x1d4)
    C4RankSystem m_PlayerRanks;       // +0x1d8 PlayerRanks (57355), 200 points
    C4RankSystem m_ClonkRanks;        // +0x2fc ClonkRanks (57353), 1000 points
    CString m_strUserName;            // +0x420 registration name (compared with a round's maker)
    int m_iComCtlVersion;             // +0x424 GetComCtlVersion (x100); > 400 enables tab icons
    int m_iVersion1, m_iVersion2, m_iVersion3; // +0x428/+0x42c/+0x430 frontend version 4.0.7 (must match the language DLL)
    int m_iSerialVersion;             // +0x434 frontend serial version 12
    int m_iSerialFEVersion;           // +0x438 SerialFEVersion from the profile
    bool m_bCDMode;                   // +0x43c PlayerPath not writable: no saving, no player editing
    CRoundInfo m_EditRound;           // +0x440 (0x3528) the round being edited (C4Scenario at +0x440, folder index +0x3960)
    CFolderInfo m_EditFolder;         // +0x3968 (0x50) its folder
    CString m_strEditRoundPath;       // +0x39b8 path of the selected/saved scenario
    bool m_fExtendedGoals;            // +0x39bc set by CGameRulesPage (goal 4 "Extended"), read by CProPage

  public:
    //{{AFX_VIRTUAL(CClonkApp)
    virtual BOOL InitInstance(); // 4.07: 0x4030d5 (slot 22)
    // Erases TempPath ~EditRound.c4s and ~Music.tmp, frees RichEd32 and the
    // language DLL, CWinApp::ExitInstance
    virtual int ExitInstance(); // 4.07: 0x403776 (slot 28)
    //}}AFX_VIRTUAL

  public:
    // Players: FindFile PlayerPath+*.c4p, LoadPlayer each, lists invalid ones (57418), RestoreParticipants
    void LoadPlayers(); // 4.07: 0x403891
    // Appends a CPlayerInfo if iIndex is -1 (else loads into that entry); removes it again on failure
    BOOL LoadPlayer(CString strFilename, int iIndex=-1); // 4.07: 0x403a81
    // Folders (*.c4f, CFolderInfo::Load) and rounds (*.c4s, CRoundInfo::Load, skips '~' files); lists invalid rounds (57419)
    void LoadRounds(); // 4.07: 0x403b33
    // Copies the scenario to TempPath+"~EditRound.tmp" (CopyItem or extract from
    // its folder group) and into m_EditRound/m_EditFolder
    void PrepareEditRound(CRoundInfo *pRound); // 4.07: 0x403fa3
    // Section "PlayerPage" (57468), values Participant0..3 (57466)
    void RestoreParticipants(); // 4.07: 0x4041b0
    void SaveParticipants(); // 4.07: 0x404327
    int CountParticipants(); // 4.07: 0x404438
    // Kbd%iKey%i: Q W E A S D Z X C V / numpad / I O P K L VK_OEM_3 , . - M / 1-0
    void SetDefaultKeys(); // 4.07: 0x404460
  protected:
    void InitPaths(); // 4.07: 0x404664
    // C4Lng*.dll with GetLangName/GetVersion 4.0.7 -> m_astrLangCodes/m_astrLangNames
    void LoadLanguageList(); // 4.07: 0x404838
    // General: PlayerPath, RoundPath, NarrowColumns, FirstRun, UserMode,
    // SerialFEVersion; ShowDlgs: IntroDlg, SplashDlg; Sound: FEMusic, FESamples;
    // creates the player and round directories
    void LoadConfig(); // 4.07: 0x4049ef
    // CFont::CreatePointFontIndirect: FEFontName/FEFontSize (8), then +2 pt bold
    void CreateFonts(); // 4.07: 0x404bfb
    // m_iRegistered = 1 if RegCode == CalcRegistrationCode(UserName, "Monsterangriff");
    // 2/3 if the command line is string 57358 (+ "_")
    void CheckRegistration(); // 4.07: 0x404cc4
    void CreateImageLists(); // 4.07: 0x404e37
    // "Clonk4"+language+".hlp" in the exe dir replaces m_pszHelpFilePath (_strdup) if it exists
    void SetHelpFile(); // 4.07: 0x404e67
    // Profile "Language"; LoadLibrary("C4Lng"+lang+".dll") -> m_hLangDll and the MFC resource handle
    void LoadLanguageDll(); // 4.07: 0x404f45

  public:
    //{{AFX_MSG(CClonkApp)
    afx_msg void OnAppAbout(); // 4.07: 0x40384a (ID_APP_ABOUT: CAboutDlg().DoModal())
    //}}AFX_MSG
    // ON_COMMAND(ID_HELP_FINDER, CWinApp::OnHelpFinder) (0x446e40)
    DECLARE_MESSAGE_MAP() // 4.07: map 0x456870 (base CWinApp 0x45bbf0), GetMessageMap 0x402c1c
  };

// 4.07: 0x46f118. CRT initializer 0x4030b5 (construct), 0x4030bf
// (atexit(0x4030cb)), 0x4030cb (~CClonkApp on theApp).
extern CClonkApp theApp;
