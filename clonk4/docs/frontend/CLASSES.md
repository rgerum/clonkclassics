# Clonk 4.07 frontend classes (Clonk4.exe)

The frontend is an MFC 4.2 dialog application. Its own classes live at
0x401000–0x41c600; 0x41c600–0x424400 is code shared with the engine (C4Group,
cores, C4DefList, C4RankSystem, the map creator...). All dialogs and pages
are created by value (members or stack objects); the app never calls
`operator new` for a window class, so every sizeof below comes from member
offsets in the containing object or from stack frames. Function names are in
`names/Clonk4.exe.tsv`; the MFC API is in `MFC_API.md`.

Conventions: offsets are hexadecimal from the start of the object.
sizeof(CWnd) = 0x3c, CDialog = 0x5c, CPropertyPage = 0x8c, CPropertySheet =
0x88, CWinApp = 0xc0. `pApp`/`app+X` is the `CClonkApp` returned by
`AfxGetApp()` (an out-of-line copy at 0x41be46). String IDs refer to the
string table of the language DLL (`build/res/us/strings.txt`); dialog titles
are from `build/res/us/dialogs.txt` (US, C4LngUS.dll). Message map entries
are decoded from `GetMessageMap` (vtable slot 12): AFX_MSGMAP {pBaseMap,
lpEntries}, entries {nMessage, nCode, nID, nLastID, nSig, pfn}.

## Class index

| class | base | vtable | dialog | sizeof | purpose |
|---|---|---|---|---|---|
| CClonkApp | CWinApp | 0x4568c0 |  | 0x39bc | application object (theApp 0x46f118) |
| CAboutDlg | CDialog | 0x456628 | 125 '' | 0xb0 | About box |
| CBarCtrl | CStatic | 0x456798 |  | 0x58 | value bar (energy, breath, skills) |
| CClonkInfoArray | CArray<> (CObject) | 0x456858 |  | 0x14 | CArray of crew members (CClonkInfo) |
| CRoundInfoArray | CArray<> (CObject) | 0x456998 |  | 0x14 | CArray of rounds/scenarios |
| CFolderInfoArray | CArray<> (CObject) | 0x4569b0 |  | 0x14 | CArray of round folders |
| CPlayerInfoArray | CArray<> (CObject) | 0x4569c8 |  | 0x14 | CArray of players (CPlayerInfo) |
| CClonkPropertiesDlg | CDialog | 0x456a48 | 126 'Clonk Properties' | 0xb84 | clonk properties |
| CDisastersPage | CDialog | 0x456b70 | 127 '' | 0x358 | round options tab "Disasters" |
| CEnvironmentPage | CDialog | 0x456c98 | 128 '' | 0x524 | round options tab "Animals"/"Environment" |
| CEquipmentPage | CDialog | 0x456f10 | 129 '' | 0x9f0 | round options tab "Equipment" |
| CGameRulesPage | CDialog | 0x457110 | 130 '' | 0x758 | round options tab "Game" |
| CLandscapePage | CDialog | 0x457400 | 131 '' | 0xdd0 | round options tab "Landscape" |
| CProPage | CDialog | 0x457540 | 158 '' | 0x1c8 | round options tab "Pro" (sky, liquid, version, goals, files) |
| CWeatherPage | CDialog | 0x457668 | 132 '' | 0x610 | round options tab "Weather" |
| CIconComboBox | CComboBox | 0x457760 |  | 0x48 | owner-draw combo box with icons/colors |
| CIntroDlg | CDialog | 0x4578c8 | 134 '' | 0x170 | intro / splash dialog |
| CMapPreview | CStatic | 0x4579f0 |  | 0x484 | live map preview (C4MapCreator) |
| CErrorDlg | CDialog | 0x457ad0 | 135 'Clonk 4 Error' | 0x60 | "Errors on round execution" log viewer |
| CMainDlg | CDialog | 0x457d78 | 136 'Clonk 4' | 0x35f0 | main window: tab control with roster / round selection / round options |
| CRankNameDlg | CDialog | 0x457e88 | 137 'New rank name' | 0x120 | "New rank name" |
| CProgramPage | CPropertyPage | 0x457ff8 | 138 'Program' | 0x290 | options "Program" |
| CCheckListBox | CListBox (MFC class) | 0x4580f0 |  |  | MFC CCheckListBox (vtable emitted in the app) |
| CGraphicsPage | CPropertyPage | 0x4581f0 | 139 'Graphics' | 0xb8 | options "Graphics" |
| CKeyboardPage | CPropertyPage | 0x458350 | 140 'Keyboard' | 0x58c | options "Keyboard" |
| CModePage | CPropertyPage | 0x458468 | 141 'Mode' | 0x94 | options "Mode" |
| CGamePadPage | CPropertyPage | 0x4585b0 | 142 'Game Pad' | 0x308 | options "Game Pad" |
| COptionsSheet | CPropertySheet | 0x4586e0 |  | 0xe9c | Options property sheet |
| CSoundPage | CPropertyPage | 0x458818 | 143 'Sound' | 0x19c | options "Sound" |
| CCrewPage | CPropertyPage | 0x458a38 | 145 'Crew' | 0x1dc | player sheet "Crew" |
| CPlayerRosterPage | CDialog | 0x458c58 | 144 '' | 0x1f8 | tab "Players" (player roster) |
| CPromotionDlg | CDialog | 0x458d68 | 146 'Player promotion' | 0x16c | "Player promotion" |
| CPlayerPage | CPropertyPage | 0x458ed8 | 147 'Player' | 0x840 | player sheet "Player" |
| CPlayerSheet | CPropertySheet | 0x458ff0 |  | 0xaac | player properties sheet |
| CMessageDlg | CDialog | 0x459110 | 148 'Clonk 4' | 0x1a8 | message box with "Don't display again" |
| CExtensionRegDlg | CDialog | 0x459220 | 150 'Extension pack registration' | 0x60 | extension pack registration |
| CRegistrationDlg | CDialog | 0x459318 | 149 'Clonk 4 Registration' | 0x64 | registration |
| CRoundEvaluationDlg | CDialog | 0x4594a0 | 152 'Round evaluation' | 0x410 | "Round evaluation" |
| CRoundSelectPage | CDialog | 0x459688 | 151 '' | 0x284 | tab "Rounds" (round selection) |
| CValueSlider | CStatic | 0x4598c0 |  | 0x74 | owner-drawn slider (code 7 on change) |
| CIDListBox | CListBox | 0x4599b8 |  | 0x54 | ID list with counts (code 7 on change) |
| CIDListHeader | CStatic | 0x459ae8 |  | 0x48 | header/button over a CIDListBox |
| CUnitSelectDlg | CDialog | 0x459c40 | 153 'Objects' | 0x2d4 | "Objects" selection list |
| CBitmapButtonEx | CButton | 0x459d70 |  | 0x40 | skinned owner-draw button with click sound |
| CTransparentButton | CButton | 0x459e70 |  | 0x3c | check/radio button with transparent background |
| CTransparentStatic | CStatic | 0x459f70 |  | 0x3c | static with transparent background |
| CMainTabCtrl | CTabCtrl | 0x45a080 |  | 0x40 | skinned owner-draw tab control |
| CRoundTreeCtrl | CTreeCtrl | 0x45a180 |  | 0x3c | round tree with right-click select |

Dialogs 133 ("Gruppendateieditor", group file editor) and 162 (a
registration-code generator, whose orphan message map at 0x459760 is linked
in) have resources but are never created in 4.07.

## How the frontend works

1. **CRT start-up** builds the globals: `theApp` (0x46f118, initializer
   0x4030b5, atexit destructor 0x4030cb), the click sound `g_ClickSound`
   (0x472c40, 0x41bfdf) and a `CDib` at 0x472b08 (0x419f4e). Then
   `AfxWinMain` calls `CClonkApp::InitInstance` (0x4030d5).
2. **InitInstance** does the following, in order:
   - `OpenMutex("Clonk4FE_OneInstanceOnly_Mutex")` (57446). If a second
     instance is running, it returns FALSE without a message. Otherwise it
     calls `CreateMutex`.
   - Calls `srand(time(NULL))`, sets `m_strSection` (+0x11c) to "General"
     (57464) and calls `SetRegistryKey("RedWolf Design")` (57462). The
     profile therefore lives under `HKCU\Software\RedWolf Design\Clonk 4\...`.
   - `InitPaths` (0x404664) sets the exe directory, TempPath and LogPath.
     `LoadConfig` (0x4049ef) reads PlayerPath, RoundPath, NarrowColumns,
     FirstRun, UserMode, SerialFEVersion and the ShowDlgs flags (IntroDlg,
     SplashDlg, FEMusic, FESamples). It then creates the player and round
     directories.
   - `IsDirWritable(PlayerPath)` decides CD mode (+0x43c), which disables
     saving and player editing. `RegisterFileClasses` (0x41c680) registers the
     Clonk4.* shell file types. `GetComCtlVersion` is stored at +0x424.
   - Loads the language: `LoadLanguageList` finds the C4Lng*.dll files whose
     version is 4.0.7. `LoadLanguageDll` loads the DLL named by the profile
     value "Language" and makes it the MFC resource handle. `SetHelpFile`
     picks Clonk4<lang>.hlp.
   - On FirstRun, `SetDefaultKeys` writes the keyboard sets. `CreateFonts`
     builds the normal and bold frontend fonts. It loads the palette from
     bitmap 0x71, the shared skins 0x66 (tab), 0x64 (button) and 0x65 into
     CDibs, and the image lists.
   - **Intro and splash**: if ShowDlgs\IntroDlg is set, `CIntroDlg` (IDD 134)
     runs modally. Its buttons are Welcome (help), Melee demo, Settle demo
     (`Clonk.c4x /replay "..."`) and Start game. If ShowDlgs\SplashDlg is
     set, the same dialog object is created modeless without buttons
     (`CreateSplash`, 0x40d126) and stays up while loading runs.
   - **Registration check**: `CheckRegistration` (0x404cc4) sets
     `m_iRegistered` (+0xc0) to 1 when the RegCode profile value equals
     `CalcRegistrationCode(UserName, "Monsterangriff")`. A registered copy is
     raised to level 2 when the command line equals string 57358 (US
     "Disasters", DE "Katastrophen"), and to level 3 when it is that string
     plus "_". Level 3 or higher keeps the Developer menu. Level 4 or higher
     shows the "+Record" check box, but no code was found that sets level 4.
   - Removes leftover temporary files (~EditRound.c4s, ~Music.tmp) and loads
     RichEd32.dll. If the stored SerialFEVersion is newer than 12 it shows
     CMessageDlg 57523 ("Downgrading is uncool."), then writes the current
     version.
   - `LoadPlayers` (*.c4p) and `LoadRounds` (*.c4f, *.c4s). `ImportNewObjects`
     (0x421100) packs loose *.c4d files into Objects.c4g after asking. Loads
     the object definitions (`CFrontendDefList::Load`) and the two
     `C4RankSystem`s (PlayerRanks: 57355, 200 points; ClonkRanks: 57353, 1000
     points).
   - Destroys the splash window. Warns with CMessageDlg 57421 when the screen
     depth is below 15 bpp, and writes FirstRun=0.
   - Runs `CMainDlg dlg` modally on the stack (`m_pMainWnd=&dlg`), then calls
     `SaveParticipants`, and returns FALSE because the app has no message loop
     of its own.
3. **CMainDlg** (IDD 136) is one tab control with three modes (+0x1d8):
   - **0, player roster**: one tab "Players" with `CPlayerRosterPage` (144).
     Previous reads "&Quit" and calls `DestroyWindow`. Next reads "Round
     &Selection ->".
   - **1, round selection**: one tab "Rounds" with `CRoundSelectPage` (151).
     Start is shown. Next ("Round &Options ->") is enabled only if the round
     allows options (C4Scenario +0x248), was made by this user (maker ==
     UserName), or the level is above 3.
   - **2, round options**: `PrepareEditRound` copies the scenario to
     TempPath\~EditRound.tmp. The tabs are Game (130), Landscape (131),
     Equipment (129), Animals or, in user mode 2 and up, Environment (128),
     Weather (132), Disasters (127), and "Pro" (158, user mode 2 and up only).
     Each tab's lParam selects the page in `OnMainTabSelChange`. All pages
     are created modeless (`ShowPage`) and filled from theApp's C4Scenario.
     Save and Start are shown.
4. **Start** (`OnStart`, 0x40e9df):
   - Checks registration: starting from the round options needs
     registration (57441), registered-only rounds give 57443, extension packs
     are checked with `C4SHead::IsUnregisteredExtension` against the profile
     value AddOnRegCodes (57424), and missions with `C4SHead::NoMissionAccess`
     against MissionPasswords (57429).
   - If "+Record" is checked, asks for the record file in a save dialog
     ("<title> (Aufnahme).c4s").
   - Builds the command line `Clonk.c4x "<RoundPath\folder\scenario.c4s>"`.
     In round-options mode it calls `SaveEditRound` and passes
     TempPath\~EditRound.c4s instead. Then it appends `"<player.c4p>"` for
     each participating player, ordered by the player's start slot
     (CPlayerInfo +0x3e0, 0..3), then `"/Replay"` for demo rounds
     (C4Scenario +0x254) and `"/Record:<file>"`.
   - Checks the player count against the minimum for the game mode
     (C4Scenario +0x31c: cooperative 1, melee 2, teamwork 3; messages
     57430-57432) and against the maximum (+0x25c, 57422).
   - Hides the dialog, stops the MIDI and renames ~EditRound.tmp to
     ~EditRound.c4s. `CreateProcess`, then `WaitForSingleObject(INFINITE)`.
     Renames the file back, restores the window and resumes the music.
   - Exit code 0 means the round failed: `ShowErrorLog` shows
     LogPath\Clonk4.log in `CErrorDlg` (135), or 57410 if there is no log.
     Exit code 2 means the round ended normally and was not a replay:
     `EvaluateRound` shows `CRoundEvaluationDlg` (152). Then, for each
     participant that was promoted, it asks for a new rank name in
     `CRankNameDlg` (137) if the rank has none, shows `CPromotionDlg` (146,
     "%s is promoted to %s"), saves the player and refreshes the roster.
     After a recording it reloads the rounds.
5. **Menu** (menu 156):
   - Options: `COptionsSheet` (pages 138-143).
   - Register Clonk 4: `CRegistrationDlg` (149). The code 4472982458 shows a
     descrambled master-code text.
   - Import Clonk 3 Players: Clonk.dat import (0x4213d0).
   - The Developer items (Group File Editor, Object Manager, MüsliScrambler,
     Test) all point to one empty function (0x41051f). The group file editor
     dialog 133 and dialog 162 are never created.
   - Help: Contents (`CWinApp::OnHelpFinder`) and About (`CAboutDlg`, 125).
   - Command 32777, extension pack registration (`CExtensionRegDlg`, 150),
     has a handler but no menu item.
6. **Music**: `CMidiMusic` (CMainDlg+0x35e8) extracts Frontend.mid from
   Music.c4g into ~Music.tmp and plays it through MCI with notify. On
   `MM_MCINOTIFY` it seeks to the start and plays again, so the music loops.

## Global objects

| Address | Type | Meaning |
|---|---|---|
| 0x46f118 | CClonkApp (0x39bc bytes) | `theApp`, init 0x4030b5, atexit 0x4030bf / 0x4030cb |
| 0x472c40 | CWaveSound (8) | `g_ClickSound`, button click WAVE 0x9d, loaded on the first CBitmapButtonEx ctor (flag 0x472c44); init 0x41bfdf |
| 0x472c38 | int | destructor guard of g_ClickSound |
| 0x472b08 | CDib (0x10) | file-static CDib (init 0x419f4e, dtor 0x419f6e, guard 0x472b00), used near CIDListHeader (0x419f89) |
| 0x472b28 | int | CMidiMusic instance counter (MCI alias "music%i") |
| 0x472b30 | char[256] | LoadResStringStatic buffer |
| 0x4696b4 | bool (=1) | CMessageDlg "Maybe/Dunno" joke, once per run on the 1st of a month |
| 0x472adc | char[] "" | empty string used for CString defaults |

## Shared facts about the app object

Common facts used below:

- `AfxGetApp()` (0x41be46) returns the CClonkApp. Every dialog keeps it in a member and uses
  `app+0x1a0` (HFONT for all controls, sent with WM_SETFONT), `app+0x1a8` (large font),
  `app+0x14c` / `app+0x16c` (background painters for OnEraseBkgnd, 0x41ad43), `app+0x188`
  (HIMAGELIST of clonk rank icons), `app+0xc0` (access level: below 4 the expert controls — rank
  editing, skills, Recruit — are hidden), `app+0xc4` (frontend complexity: Beginner 0 / Advanced 1 /
  Pro 2), `app+0x43c` (running from CD: players cannot be created or edited, string 0xe09d),
  `app+0x424` (screen height, > 400 enables tab icons), `app+0x420` (registration name or code
  compared with a scenario's +0x3504), `app+0x120` (language code for folder titles).
- Player list: `app+0xc8` is `CPlayerInfoArray` (CArray, vtable 0x4569c8, element 0x410 =
  `CPlayerInfo`). Folder list `app+0xdc` (`CFolderInfoArray`, 0x4569b0, element 0x50), scenario list
  `app+0xf0` (`CRoundInfoArray`, 0x456998, element 0x3528). The fourth CArray instance, vtable
  0x456858, is `CClonkInfoArray` (element 0x1d8), the crew of a player entry.
- `DAT_00469624` (global int) is the index of the player whose sheet is open (read by CCrewPage).
- Context menus come from menu resource 154 (0x9a): sub 0 `PlayerList`, sub 1 `RoundTree`
  (32779 &Start, 1322 &Delete, 32778 &Round Options...), sub 2 `CrewList`, sub 3 `UnitList`.
- Sizes of the MFC parts: CDialog 0x5c, CPropertyPage 0x8c, CPropertySheet 0x88, CStatic/CEdit/
  CListCtrl/CTreeCtrl/CRichEditCtrl/CSpinButtonCtrl 0x3c, CImageList 8, CString 4. App controls:
  CTransparentStatic / CTransparentButton 0x3c, CBitmapButtonEx 0x40, CIconComboBox 0x48,
  CBarCtrl 0x58, bitmap holder (0x41a95f ctor) 0x10.

### Data: CPlayerInfo (0x410, element of app+0xc8)

| Off | Type | Meaning |
|---|---|---|
| 0x000 | C4PlayerInfoCore (0x3e4) | Ver1/Ver2, Name +0x8, Comment +0x27, Rank +0x8c, RankName +0x90, Score +0xb0, Rounds +0xb4, RoundsWon +0xb8, RoundsLost +0xbc, TotalPlayingTime +0xc0, LastRound +0x18c (Title, Duration +0x394...), PrefColor +0x3d8, PrefControl +0x3dc, PrefPosition +0x3e0 |
| 0x3e4 | CString | file name of the .c4p |
| 0x3e8 | bitmap (0x10) | portrait (Portrait.bmp) |
| 0x3f8 | CClonkInfoArray | crew (0x1d8 = C4ObjectInfoCore 0x1d4 + byte "retire" flag +0x1d4) |
| 0x40c | BOOL | participates in the next round (at most 4) |

Methods: `CPlayerInfo::Save` 0x4022c5 (group: C4Player.c4b, delete *.c4o, `C4ObjectInfoCore::Add`
per clonk, portrait). New players: `C4PlayerInfoCore::Default` 0x41d720 (frontend-only, "Neuling").

Common facts for the seven round option pages:

- They are modeless child dialogs (`WS_CHILD`, no caption) embedded by value in
  `CMainDlg` and created with `CDialog::Create` (0x40e859) on the main tab
  control. CMainDlg's constructor (0x40db80) builds them in this order. The
  offsets give every sizeof: CGameRulesPage +0x65c, CEquipmentPage +0xdb4,
  CLandscapePage +0x17a4, CWeatherPage +0x2574, CEnvironmentPage +0x2b84,
  CDisastersPage +0x30a8, CProPage +0x3400. The next member is at +0x35c8.
- Each page stores `CClonkApp* m_pApp` (from `AfxGetApp()`, 0x41be46) and
  `&m_pApp->m_Background` (app+0x14c) at its end. OnEraseBkgnd tiles that
  bitmap with 0x41ad43 and returns TRUE. OnInitDialog sends WM_SETFONT with
  the app's label font (the CFont at app+0x19c, HFONT at +0x1a0) to the
  caption statics.
- The round being edited is a `C4Scenario` at **app+0x440**. It is
  constructed by 0x401673 together with extra round data: CStrings at
  +0x3500/+0x3504, a bitmap at +0x3508 and a buffer at +0x3518. The pages
  read and write its fields directly (offsets below are relative to the
  C4Scenario). `app+0xc4` is the frontend complexity (0 Beginner,
  1 Advanced, 2 Pro). Every page has an `UpdateComplexity()` that shows or
  hides controls, called from `CMainDlg::OnMenu32775`. `app+0x39bc` (BOOL8)
  is "extended game goals", set by the Game page and read by the Pro page.
  `app+0x1cc` is the `C4DefList` of all object definitions. `app+0x1d4` is
  the HIMAGELIST of their icons, and `app+0x17c`/`app+0x180` are small icon
  image lists.
- `CMainDlg` 0x40e4c6 opens the round options. It inserts the tabs in this
  order: Game (0xe012), Landscape (0xe013), Equipment (0xe011), "Animals"
  (0xe00f, Beginner/Advanced) or "Environment" (0xe010, Pro), Weather
  (0xe016), Disasters (0xe00e), and "Pro" (0xe09f, Pro only). It creates the
  seven pages and then calls each page's `LoadScenario()`. 0x40fd88 calls the
  `SaveScenario()` methods.
- **Notification code 7.** The custom controls `CValueSlider` and
  `CIDListBox` tell their parent that the value changed by sending
  `WM_COMMAND(MAKEWPARAM(id, 7), hwnd)`. The pages catch it with
  `ON_CONTROL(7, id, ...)` entries (code 7 in the message maps).
- Most pages override `OnOK`/`OnCancel` (vtable slots 51/52) with the same
  empty function 0x40c2cc, so Enter and Esc do nothing inside a tab.

## Configuration

Registry: `CWinApp::SetRegistryKey(57462 "RedWolf Design")` in InitInstance, so all values live under `HKCU\Software\RedWolf Design\<application name>\<section>`. Section names are string resources; the "General" name is kept in the app (CString app+0x11c).

| Section | Value | Type | Default | Edited by |
|---|---|---|---|---|
| General | Language | string (2 chars) | | CProgramPage (combo 1237) |
| General | FEFontName / FEFontSize | string / int | "MS Sans Serif" / 8 | CProgramPage |
| General | RXFontName / RXFontSize | string / int | "MS Sans Serif" / 10 | CProgramPage |
| General | UserMode | int 0..2 | 0 | CModePage (app+0xc4) |
| General | PlayerPath, RoundPath, NarrowColumns (app+0x1c8), FirstRun (app+0x1bc), SerialFEVersion (app+0x438) | | | read by 0x4049ef, not on these pages |
| ShowDlgs | IntroDlg / SplashDlg | int | 1 | CProgramPage items 0/1 (app+0x1b4/+0x1b8) |
| ShowDlgs | `<message string id>` ("%i") | int | 1 | CProgramPage items 2..7; also the "Don't display this message again" box of CMessageDlg |
| Graphics | Resolution, Smoke, LargeSkydefs, MergeSplitscreens, TrackProjectiles, ColorAnimation, ShowBaseCommandOptions, AnnounceDeath, AnnounceNoEntry, AnnounceStuck | int | see CGraphicsPage | CGraphicsPage |
| Sound | FEMusic, FESamples | int | 1 | CSoundPage (app+0x1c0/+0x1c4) |
| Sound | RXSound, RXSoundLoops, RXMusic, RXSpeech | int | 1 | CSoundPage |
| Sound | RXSubtitles | int | 0 | CSoundPage |
| Controls | Kbd1Key1 .. Kbd4Key10 | int (VK code) | 0x404460 | CKeyboardPage |
| Controls | Pad1Key1,2,3,4,6,10 | int (button 1..10) | 1,2,3,7,8,10 | CGamePadPage |

All pages write in their `OnOK` (called by the sheet for every page that was activated, when the user presses OK). Nothing is written on Cancel. The FE prefix is the frontend (Clonk4.exe), RX the engine (Clonk.c4x), which reads the same keys.

# Application, main dialog and small dialogs

## CClonkApp

- Base: CWinApp. Vtable 0x4568c0. Ctor 0x402c22, dtor 0x402eb8.
- sizeof: 0x39bc. The last member is the CString at +0x39b8.
- Overrides: InitInstance (slot 22) 0x4030d5, ExitInstance (slot 28) 0x403776.
- Message map 0x456870 (base CWinApp 0x45bbf0):

| Command | Handler |
|---|---|
| ID_APP_ABOUT 0xE140 | 0x40384a CClonkApp::OnAppAbout (CAboutDlg modal) |
| ID_HELP_FINDER 0xE143 | 0x446e40 CWinApp::OnHelpFinder |

Members (sizeof(CWinApp) = 0xc0):

| Off | Type | Meaning |
|---|---|---|
| c0 | int | m_iRegistered: 0 unregistered, 1 registered, 2/3 developer levels (see above) |
| c4 | int | UserMode (frontend complexity 0..2: Beginner/Advanced/Pro) |
| c8 | CPlayerInfoArray (CArray, 0x14) | players; element CPlayerInfo 0x410 (pData +0xcc, size +0xd0) |
| dc | CFolderInfoArray | folders (*.c4f); element CFolderInfo 0x50 (pData +0xe0, size +0xe4) |
| f0 | CRoundInfoArray | rounds (*.c4s); element CRoundInfo 0x3528 (pData +0xf4, size +0xf8) |
| 104 | CString | LogPath |
| 108 | CString | exe directory |
| 10c | CString | start directory |
| 110 | CString | TempPath |
| 114 | CString | PlayerPath |
| 118 | CString | RoundPath |
| 11c | CString | profile section "General" (57464) |
| 120 | CString | language ("Language") |
| 124 | CStringArray | language DLL name parts |
| 138 | CStringArray | language display names ("Deutsch" first) |
| 14c | CDib | tab skin (bitmap 0x66), used by CMainTabCtrl |
| 15c | CDib | button skin (0x64), used by CBitmapButtonEx |
| 16c | CDib | bitmap 0x65 (dialog background; CMessageDlg/CRankNameDlg keep &+0x16c) |
| 17c | CImageList | image list (LoadImageListResource) |
| 184 | CImageList | 16-pixel icons from bitmap 0x68 (CMessageDlg draws icon 3) |
| 18c | HMODULE | language DLL C4Lng*.dll |
| 190 | HMODULE | RichEd32.dll |
| 194 | HINSTANCE | resource module for bitmaps (the language DLL) |
| 198 | HINSTANCE | copy of the resource handle |
| 19c | CFont | frontend font (FEFontName/FEFontSize); every dialog sends WM_SETFONT with it |
| 1a4 | CFont | bold font (+2 pt, weight 700) |
| 1ac | CPalette | 256-colour palette from bitmap 0x71 (CDib::Draw selects it) |
| 1b4 | int | ShowDlgs\IntroDlg |
| 1b8 | int | ShowDlgs\SplashDlg |
| 1bc | int | FirstRun |
| 1c0 | int | ShowDlgs\FEMusic |
| 1c4 | int | ShowDlgs\FESamples |
| 1c8 | int | NarrowColumns |
| 1cc | CFrontendDefList (0xc) | C4DefList + CImageList of object pictures |
| 1d8 | C4RankSystem (0x124) | player ranks (PlayerRanks, 57355) |
| 2fc | C4RankSystem | clonk ranks (ClonkRanks, 57353) |
| 420 | CString | UserName |
| 424 | int | comctl32 version x100 |
| 428/42c/430 | int | frontend version 4/0/7 (must match the language DLL) |
| 434 | int | frontend serial version 12 |
| 438 | int | SerialFEVersion from the profile |
| 43c | bool | CD mode (PlayerPath not writable) |
| 440 | CRoundInfo (0x3528) | the round being edited in round-options mode (C4Scenario at +0) |
| 3968 | CFolderInfo (0x50) | current folder |
| 39b8 | CString | path of the selected/saved scenario |

## CPlayerInfoArray, CFolderInfoArray, CRoundInfoArray, CClonkInfoArray

These are `CArray<T,T&>` template instances with their vtables in the app
module. Each object is 0x14 bytes: vtbl, m_pData, m_nSize, m_nMaxSize,
m_nGrowBy. The only override is Serialize (slot 2, the standard
`CArray::Serialize`).

| Vtable | Name | Element (size) | Where | SetSize | Serialize | dtor |
|---|---|---|---|---|---|---|
| 0x4569c8 | CPlayerInfoArray | CPlayerInfo (0x410) | theApp+0xc8 | 0x40502f | 0x405217 | 0x4051d0 |
| 0x4569b0 | CFolderInfoArray | CFolderInfo (0x50) | theApp+0xdc | 0x405256 | 0x405427 | 0x4053e0 |
| 0x456998 | CRoundInfoArray | CRoundInfo (0x3528) | theApp+0xf0 | 0x4028d9 | 0x4054ad | 0x405466 |
| 0x456858 | CClonkInfoArray | CClonkInfo (0x1d8) | CPlayerInfo+0x3f8 | 0x40271c | 0x40289a | 0x40285e |

Element structs, which have no vtable:

- **CPlayerInfo** (0x410, ctor 0x4020d1, dtor 0x40213d, Load 0x40218b,
  Save 0x4022c5):

  | Off | Type | Meaning |
  |---|---|---|
  | 0 | C4PlayerInfoCore | Name +8, Comment +0x27, Rank +0x8c, RankName +0x90 ... |
  | 3e0 | int | start slot (0..3), the order on the command line |
  | 3e4 | CString | file name |
  | 3e8 | CDib | portrait |
  | 3f8 | CClonkInfoArray | crew |
  | 40c | int | participates |

- **CClonkInfo** (0x1d8, ctor 0x4020be): C4ObjectInfoCore + bool.
- **CRoundInfo** (0x3528, ctor 0x401673, dtor 0x4016e3, Load 0x401741):

  | Off | Type | Meaning |
  |---|---|---|
  | 0 | C4Scenario | the scenario; relative to C4Scenario: +0x248 options allowed, +0x254 replay, +0x258 registered only, +0x25c max players, +0x31c game mode |
  | 3500 | CString | path |
  | 3504 | CString | maker |
  | 3508 | CDib | title bitmap |
  | 3518 | buffer | |
  | 3520 | int | folder index (-1 when the round is not in a folder) |

- **CFolderInfo** (0x50, ctor 0x401aff, dtor 0x401b56, Load 0x401bb3,
  Clear 0x4020a0): CString path, CDib +4, buffer +0x14, CUIntArray +0x1c,
  CMapStringToString titles +0x30, bool +0x4c.

`CPalette`/`CFont` vtables 0x456968/0x456980 are app-module copies of MFC
vtables, emitted because their constructors are inline (only the scalar
deleting destructors 0x4056f2/0x4056a3 are app code).

## CMainDlg

- Base: CDialog. Vtable 0x457d78. Ctor 0x40db80, dtor 0x40dd25.
- Dialog 136 "Clonk 4": the main tab window.
- sizeof 0x35f0. Stack object in InitInstance at ebp-0x3930. The next local
  is CMessageDlg at ebp-0x340, and the last member, CMidiMusic, is at +0x35e8
  and 8 bytes long.
- Overrides: DoDataExchange 0x40de71, OnInitDialog 0x40deed, OnOK 0x40c2cc
  (empty, so Enter does not close the dialog).
- Message map 0x457ba8 (base CDialog 0x45a2a8):

| Message / control | Handler |
|---|---|
| WM_ERASEBKGND | 0x40f7b3 OnEraseBkgnd: tiles the background CDib (+0x35c8, bitmap 0x67) |
| WM_HELP | 0x40f7c9 OnHelpInfo: WinHelp(iCtrlId, HELP_CONTEXTPOPUP) |
| TCN_SELCHANGE 1201 "MainTab" | 0x40e0d6 OnMainTabSelChange: option page by tab lParam |
| BN_CLICKED 1196 "<- Previous" | 0x40e1da OnPrevious |
| BN_CLICKED 1197 "Next ->" | 0x40e1fb OnNext |
| 32775 Options... | 0x40e909 OnOptions (COptionsSheet) |
| 32774 Import Clonk 3 Players... | 0x4101c9 OnImportClonk3Players |
| BN_CLICKED 1200 "&Start" | 0x40e9df OnStart |
| BN_CLICKED 1199 "S&ave..." | 0x40f905 OnSave |
| WM_PALETTECHANGED | 0x40f8c1 OnPaletteChanged |
| WM_QUERYNEWPALETTE | 0x40f8cf OnQueryNewPalette (invalidate) |
| MM_MCINOTIFY 0x3b9 | 0x40f8e0 OnMciNotify: loops the music |
| 32773 Group File Editor / 32780 Test / 32785 MüsliScrambler / 32786 Object Manager | 0x41051f OnDeveloperCommand (empty) |
| 32776 Register Clonk 4... | 0x40ffc2 OnRegister |
| 32777 (no menu item) | 0x41039a OnRegisterExtension |

DDX (all DDX_Control):

| ID | Control | Member |
|---|---|---|
| 1198 | +Record | +0x5c CTransparentButton (check box) |
| 1201 | MainTab | +0x98 CMainTabCtrl |
| 1199 | Save | +0xd8 CBitmapButtonEx |
| 1200 | Start | +0x118 CBitmapButtonEx |
| 1196 | Previous | +0x158 CBitmapButtonEx |
| 1197 | Next | +0x198 CBitmapButtonEx |

Members:

| Off | Type | Meaning |
|---|---|---|
| 5c | CTransparentButton | +Record |
| 98 | CMainTabCtrl | tab control |
| d8/118/158/198 | CBitmapButtonEx | Save/Start/Previous/Next |
| 1d8 | int | mode: 0 roster, 1 round selection, 2 round options |
| 1e0 | CPlayerRosterPage (0x1f8) | IDD 144 |
| 3d8 | CRoundSelectPage (0x284) | IDD 151; its +0x5c (dlg+0x434) is the selected round index |
| 65c | CGameRulesPage (0x758) | IDD 130 |
| db4 | CEquipmentPage (0x9f0) | IDD 129 |
| 17a4 | CLandscapePage (0xdd0) | IDD 131 |
| 2574 | CWeatherPage (0x610) | IDD 132 |
| 2b84 | CEnvironmentPage (0x524) | IDD 128 |
| 30a8 | CDisastersPage (0x358) | IDD 127 |
| 3400 | CProPage (0x1c4) | IDD 158; tab label "Pro" (57503) |
| 35c4 | CClonkApp* | pApp |
| 35c8 | CDib | background bitmap 0x67 |
| 35d8 | CImageList | tab icons (bitmap 0x70) |
| 35e0 | int | last option tab index |
| 35e4 | CDialog* | page shown now |
| 35e8 | CMidiMusic | frontend music |

Helpers: ShowPlayerRoster 0x40e214, ShowRoundSelection 0x40e33b,
ShowRoundOptions 0x40e4c6, ShowPage 0x40e859, HidePage 0x40e8ec, SetCaption
0x4102a0, InvalidateTabArea 0x40f7e6, SaveEditRound 0x40fd88, ShowErrorLog
0x40f240, EvaluateRound 0x40f310, ShowRoundEvaluation 0x40f5de.

## CIntroDlg

- Base: CDialog. Vtable 0x4578c8. Ctor 0x40ce8a, dtor 0x40367f.
- Dialog 134: the intro screen with Melee-Demo, Settle-Demo, Welcome and
  Start game.
- sizeof 0x170. Stack object at ebp-0x198 in InitInstance; the last member
  is the CDib at +0x160.
- Overrides: DoDataExchange 0x40cf41, OnInitDialog 0x40cf99, OnOK 0x40c2cc
  (empty).
- Message map 0x457830:

| Control | Handler |
|---|---|
| BN_CLICKED 1161 "&Start game" | 0x40d179 OnStartGame: OnCancel(), closes the intro |
| BN_CLICKED 1162 "&Welcome" | 0x40d181 OnWelcome: WinHelp("Welcome", HELP_KEY) |
| BN_CLICKED 1159 "&Melee-Demo" | 0x40d1d1 OnMeleeDemo: PlayDemo("demos.c4f\melee.c4s") |
| BN_CLICKED 1160 "Settle-&Demo" | 0x40d1fe OnSettleDemo: PlayDemo("demos.c4f\settle.c4s") |
| WM_ERASEBKGND | 0x40d458: stretches the intro bitmap 0x7b |

- DDX_Control: 1162 → +0x5c, 1161 → +0x9c, 1160 → +0xdc, 1159 → +0x11c, all
  CBitmapButtonEx.
- Members: +0x15c pApp, +0x160 CDib.
- Other functions: CreateSplash 0x40d126 (modeless, buttons hidden),
  PlayDemo 0x40d22b (`Clonk.c4x /replay "<RoundPath><file>"`, waits).

## CAboutDlg

- Base: CDialog. Vtable 0x456628. Ctor 0x401000, dtor 0x401084.
- Dialog 125: borderless picture with an OK button.
- sizeof 0xb0: CBitmapButtonEx at +0x70 is the last member.
- Overrides: DoDataExchange 0x4010ce (DDX_Control IDOK → +0x70), OnInitDialog
  0x401103 (sizes the dialog to the bitmap, OK at y=190).
- Message map 0x4565c0:

| Message | Handler |
|---|---|
| WM_ERASEBKGND | 0x4010e6: draws the CDib (bitmap 0x9f) |
| WM_NCHITTEST | 0x4011c3: returns HTCAPTION, so the picture can be dragged |
| WM_NCLBUTTONDBLCLK | 0x4011c9: message box with the FileVersion of clonk4.exe and clonk.c4x (57524/57525, CVersionInfo 0x40cb01) |

- Members: +0x5c pApp, +0x60 CDib, +0x70 CBitmapButtonEx OK.

## CErrorDlg

- Base: CDialog. Vtable 0x457ad0. Ctor 0x40daf4, dtor 0x40d427.
- Dialog 135 "Clonk 4 Error" ("Errors on round execution").
- sizeof 0x60. Stack object in ShowErrorLog at ebp-0x70; m_strLog is at
  ebp-0x14.
- DoDataExchange 0x40db65: DDX_Text 1163 (edit) → +0x5c m_strLog.
- The message map is empty. ShowErrorLog fills m_strLog from Clonk4.log with
  fgets.

## CMessageDlg

- Base: CDialog. Vtable 0x459110. Ctor 0x4171c0, which takes
  `(UINT nTextID, BOOL bCancel, CWnd* pParent)`. Dtor 0x4036f3.
- Dialog 148: a message with "Don't display this message again".
- sizeof 0x1a8. In InitInstance it sits at ebp-0x340 and CIntroDlg follows at
  ebp-0x198; the last member is +0x1a4.
- Overrides:
  - DoModal 0x417510: if the profile value `ShowDlgs\<nTextID>` is 0 it
    returns IDOK without showing anything. Otherwise it calls
    CDialog::DoModal and stores !m_bDontShow.
  - OnInitDialog 0x417356: hides Cancel and centres OK when there is no
    Cancel button. On the 1st of a month, once per run, OK and Cancel read
    "Maybe" and "Dunno".
  - OnCancel 0x417651: UpdateData(TRUE) so the check box value is kept, then
    CDialog::OnCancel.
  - DoDataExchange 0x4172d0.
- Message map 0x4590c0: WM_PAINT 0x4175b1 draws icon 3 of theApp's image
  list (+0x180) at control 1316; WM_ERASEBKGND 0x41763b.

DDX:

| ID | Control | Member |
|---|---|---|
| 1317 'Text' | DDX_Control | +0x5c CTransparentStatic |
| 1317 | DDX_Text | +0x194 CString m_strText |
| 1316 (icon placeholder) | DDX_Control | +0x98 CStatic |
| IDCANCEL | DDX_Control | +0xd4 CBitmapButtonEx |
| IDOK | DDX_Control | +0x114 CBitmapButtonEx |
| 1315 "Don't display..." | DDX_Control | +0x154 CTransparentButton |
| 1315 | DDX_Check | +0x190 int m_bDontShow |

- Other members: +0x198 pApp, +0x19c `&pApp->dib(+0x16c)`, +0x1a0 bCancel,
  +0x1a4 nTextID.

## CRegistrationDlg

- Base: CDialog. Vtable 0x459318. Ctor 0x41774e, dtor 0x410185.
- Dialog 149 "Clonk 4 Registration".
- sizeof 0x64: two CStrings.
- DoDataExchange 0x4177f1:
  - DDX_Text 1318 "Registration code" → +0x5c m_strCode, DDV_MaxChars 10.
  - DDX_Text 1320 "Name" → +0x60 m_strName, which defaults to
    `GetUserName`.
- The message map is empty. CMainDlg::OnRegister checks the code against
  `CalcRegistrationCode(name, "Monsterangriff")`.

## CExtensionRegDlg

- Base: CDialog. Vtable 0x459220. Ctor 0x417664, dtor 0x4104ee.
- Dialog 150 "Extension pack registration".
- sizeof 0x60.
- DoDataExchange 0x4176d5: DDX_Text 1006 "Extension code" → +0x5c,
  DDV_MaxChars 10.
- Message map 0x4591e8: BN_CLICKED 1369 "&Help" → 0x4176fe OnHelp,
  WinHelp("Extension packs" 57506, HELP_KEY).
- The code is appended to the profile value AddOnRegCodes.

## CRankNameDlg

- Base: CDialog. Vtable 0x457e88. Ctor 0x410520, dtor 0x40f4e7.
- Dialog 137 "New rank name".
- sizeof 0x120: pApp at +0x118, the CDib pointer at +0x11c.
- DoDataExchange 0x4105dc:
  - DDX_Control 1203 → +0x5c CTransparentStatic.
  - DDX_Control IDOK → +0x98 CBitmapButtonEx.
  - DDX_Control 1202 → +0xd8 CEdit.
  - DDX_Text 1202 → +0x114 CString m_strName, DDV_MaxChars 30.
- OnInitDialog 0x410639 sets the fonts and EM_SETMARGINS 3.
- Message map 0x457e50: WM_ERASEBKGND 0x4106c0.
- EvaluateRound uses it when a new player rank has no name. The name is
  stored with the C4RankSystem function at 0x420f80 (writes `Rank%03d`) and
  copied into C4PlayerInfoCore +0x90; an empty name is replaced by "New
  Rank" (57354).

## CMainTabCtrl

- Base: CTabCtrl. Vtable 0x45a080. Ctor 0x41c2e3, dtor 0x41c33b.
- sizeof 0x40: +0x3c is `&pApp->dibTab` (+0x14c).
- DrawItem (slot 48) 0x41c352: draws the tab skin and centred text with a
  white shadow; text is 1 px lower for comctl versions above 4.00.
- Message map 0x45a030:
  - WM_DRAWITEM reflect (0xbc2b) → 0x41c247, which calls the virtual
    DrawItem.
  - WM_ERASEBKGND → 0x41c34c, which returns TRUE.

## CBitmapButtonEx

- Base: CButton (owner-draw push button). Vtable 0x459d70. Ctor 0x41c01a,
  dtor 0x41c092.
- sizeof 0x40: +0x3c is `&pApp->dibButton` (+0x15c).
- The first constructed button loads g_ClickSound (WAVE 0x9d).
- DrawItem (slot 48) 0x41c0a3: tiled skin, DrawEdge raised or sunken (1 px
  text shift), text with a white shadow (grey when disabled), focus rect.
- Message map 0x459d20:
  - DRAWITEM reflect → 0x41c247.
  - WM_LBUTTONDOWN → 0x41c22f: plays the click sound, then Default().
- Used by every dialog for OK/Cancel and the main buttons.

## CTransparentButton / CTransparentStatic

- CTransparentButton: CButton, vtable 0x459e70, ctor 0x41c24f, dtor
  0x41c27d. Used for check boxes and radio buttons.
- CTransparentStatic: CStatic, vtable 0x459f70, ctor 0x41c2a4, dtor 0x41c2d2.
- Both are 0x3c bytes and add no members.
- Each message map has one entry: WM_CTLCOLOR reflect (0xbc19, AfxSig_hDw)
  → the shared 0x41c28e CtlColor, which calls SetBkMode(TRANSPARENT) and
  returns `GetStockObject(NULL_BRUSH)`. This lets the tiled dialog
  backgrounds show through.

## Shared helpers (not classes)

- CDib (0x10, no vtable): ctor 0x41a95f, Clear/dtor 0x41a974, GetBits
  0x41a99c, LoadResource 0x41a9c9, Draw 0x41ac8f, StretchToWindow 0x41ac58,
  Tile 0x41ad43. Packed DIBs loaded from the language DLL, drawn with
  StretchDIBits under theApp's palette.
- CWaveSound (8): 0x41afb7 / 0x41afc1 / 0x41afdd.
- CMidiMusic (8): 0x41b00a / 0x41b020 / Open 0x41b055 / Play 0x41b1fe /
  Rewind 0x41b2f3 / StopMidi 0x41b2dd.
- Path string helpers: 0x41b946 GetFileName, 0x41b9a7 GetPath,
  0x41ba09 AddBackslash, 0x41ba91 GetFileTitle, 0x41bb36 GetExtension,
  0x41bb98 FileExists, 0x41bbf2 IsDirWritable, 0x41b854 MakeValidFileName.
- Resource strings: LoadResString 0x41b511, LoadResStringStatic 0x41b566.
- Scrambling: ScrambleString/UnscrambleString 0x41b5f2/0x41b6ae (a Vigenère
  cipher over 0x20..0x7e, key "+$-)&*#+,!").
- File dialogs: OpenFileDialog 0x41bcd1, SaveFileDialog 0x41bda6.
- Others: RegisterFileClasses 0x41c680, GetComCtlVersion 0x41bf49,
  GetScreenBitsPerPixel 0x41b473, LoadPaletteResource 0x41b362,
  LoadImageListResource 0x41b3f3, TimeString 0x41b79c.

# Round option pages and their controls

## CDisastersPage
- Base: CDialog. vtable 0x456b70, message map 0x456b20 (base CDialog::messageMap 0x45a2a8)
- Dialog 127 (child, no title): earthquakes, volcanoes and meteorites as value sliders. Tab "Disasters".
- sizeof 0x358 (CMainDlg+0x30a8 .. +0x3400)
- ctor 0x4067fa, dtor 0x406951, scalar dtor 0x406935
- Virtuals: DoDataExchange 0x406a2e, OnInitDialog 0x406ae0 (fonts), GetMessageMap 0x406ada

| Message | Handler |
|---|---|
| WM_PAINT | 0x406b56 OnPaint: bitmaps 0x75/0x74/0x78 into the icon statics 1052/1049/1055 |
| WM_ERASEBKGND | 0x406c77 OnEraseBkgnd |

DDX (all DDX_Control): 1054 'Earthquakes:' → +0x110 CTransparentStatic; 1053 → +0x1c4 CValueSlider; 1052 → +0x5c CStatic (icon); 1057 'Volcanoes:' → +0x14c; 1056 → +0x238 slider; 1055 → +0x98 CStatic; 1051 'Meteorites:' → +0x188; 1050 → +0x2ac slider; 1049 → +0xd4 CStatic.

| Offset | Type | Meaning |
|---|---|---|
| 0x5c, 0x98, 0xd4 | CStatic | icon frames for earthquake, volcano, meteorite |
| 0x110, 0x14c, 0x188 | CTransparentStatic | captions |
| 0x1c4 | CValueSlider | Disasters.Earthquake (C4Scenario+0x31b0) |
| 0x238 | CValueSlider | Disasters.Volcano (+0x31a0) |
| 0x2ac | CValueSlider | Disasters.Meteorite (+0x31c0) |
| 0x320 | CClonkApp* | m_pApp |
| 0x324 | bitmap* | &app->background |
| 0x328, 0x338, 0x348 | bitmap (0x10, loader 0x41a95f/0x41a9c9) | resource bitmaps 0x75, 0x74, 0x78 |

Methods: LoadScenario 0x406c8d (slider Min/Max from C4SVal.Min/Max, then SetStd/SetRnd), SaveScenario 0x406d4a.

## CEnvironmentPage
- Base: CDialog. vtable 0x456c98, message map 0x456c48
- Dialog 128: animals, nests, vegetation, objects in earth (ID lists) and two level sliders. The tab reads "Animals" below Pro and "Environment" in Pro.
- sizeof 0x524 (CMainDlg+0x2b84 .. +0x30a8)
- ctor 0x406dbf, dtor 0x406f17, scalar dtor 0x406efb. Virtuals: DDX 0x407030, OnInitDialog 0x407160, OnOK/OnCancel 0x40c2cc (empty)

| Message | Handler |
|---|---|
| WM_ERASEBKGND | 0x407462 OnEraseBkgnd |
| WM_CONTEXTMENU | 0x407478 OnContextMenu: menu 0x9a submenu 3 (Add / Remove / "- name" / "+ name", IDs 0x800d-0x8010) on one of the four ID lists, then forwarded as Insert/Delete/-/+ to CIDListBox::OnKeyDown |

DDX (DDX_Control): 1063 → +0x5c slider; 1071 → +0xd0 slider; 1073 'Vegetation level:' → +0x144; 1065 'Objects in earth level:' → +0x180; 1060 'Animals:' → +0x1bc; 1068 'Nests:' → +0x1f8; 1072 'Vegetation types:' → +0x234; 1064 'Objects in earth:' → +0x270; 1058 → +0x2ac header; 1059 → +0x2f4 list; 1066 → +0x348 header; 1067 → +0x390 list; 1069 → +0x3e4 header; 1070 → +0x42c list; 1061 → +0x480 header; 1062 → +0x4c8 list.

| Offset | Type | Meaning |
|---|---|---|
| 0x5c | CValueSlider | Landscape.InEarthLevel (C4Scenario+0x2728) |
| 0xd0 | CValueSlider | Landscape.VegLevel (+0x2628) |
| 0x144..0x270 | 6 × CTransparentStatic | captions |
| 0x2ac/0x2f4 | CIDListHeader/CIDListBox | animals: Animals.FreeLife (+0x2c30), category 0x1000 C4D_SelectAnimal |
| 0x348/0x390 | header/list | nests: Animals.EarthNest (+0x2d20), 0x2000 C4D_SelectNest |
| 0x3e4/0x42c | header/list | vegetation: Landscape.Vegetation (+0x2638), 0x8000 C4D_SelectVegetation |
| 0x480/0x4c8 | header/list | objects in earth: Landscape.InEarth (+0x2738), 0x4000 C4D_SelectInEarth |
| 0x51c | CClonkApp* | m_pApp |
| 0x520 | bitmap* | background |

OnInitDialog sets fonts and gives each list LB_SETITEMHEIGHT = list.m_nItemHeight and LB_SETCOLUMNWIDTH 32. It sets each list's category and its caption (LoadResString) and links every header to its list (header+0x3c).
Methods: LoadScenario 0x407699 (ConsolidateValids against app->Defs, then Refresh), SaveScenario 0x4077b3 (copies the four 0xf0-byte C4IDLists back), UpdateComplexity 0x40784a (nests from Advanced, vegetation and in-earth from Pro).

## CEquipmentPage
- Base: CDialog. vtable 0x456f10, message map 0x456d70
- Dialog 129: per-player start equipment (player 1-4 or all players): crew, wealth, start X/Y and six ID lists. Tab "Equipment".
- sizeof 0x9f0 (CMainDlg+0xdb4 .. +0x17a4)
- ctor 0x407989, dtor 0x407c4f, scalar dtor 0x407c33. Virtuals: DDX 0x407e94, OnInitDialog 0x40812c, OnOK/OnCancel 0x40c2cc

| Message / control | Handler |
|---|---|
| WM_ERASEBKGND | 0x408700 OnEraseBkgnd |
| WM_PAINT | 0x408716 OnPaint: images 1 and 2 of app+0x180 into statics 1084/1107 |
| EN_KILLFOCUS 1083 (crew edit) | 0x408b69 OnKillFocusCrew |
| EN_KILLFOCUS 1106 (wealth edit) | 0x408baf OnKillFocusWealth |
| UDN_DELTAPOS 1085 (crew spin) | 0x408e94 OnDeltaPosCrew |
| UDN_DELTAPOS 1108 (wealth spin) | 0x408ea3 OnDeltaPosWealth |
| WM_CONTEXTMENU | 0x408c5f OnContextMenu (as on the Environment page, six lists) |
| code 7 1075 Buildings | 0x408eb2 OnChangeBuildings |
| code 7 1104 Vehicles | 0x408eea OnChangeVehicles |
| code 7 1088 Equipment | 0x408f22 OnChangeEquipment |
| code 7 1078 Producable | 0x408f5a OnChangeProducable |
| code 7 1081 Purchasable | 0x408f92 OnChangePurchasable |
| code 7 1101 Resupply | 0x408fca OnChangeResupply |
| EN_KILLFOCUS 1096 'Start X' | 0x408bf5 OnKillFocusStartX (bounded -1..1000) |
| EN_KILLFOCUS 1098 'Start Y' | 0x408c2a OnKillFocusStartY |
| BN_CLICKED range 1090..1094 'Player 1..4 / All players' | 0x40882d OnPlayerSelect |

The six OnChange* handlers copy the edited list into all four PlrStart when "All players" is selected.

DDX (DDX_Control): 1099 'Start Y:' → +0x5c; 1097 'Start X:' → +0x98; 1098 → +0xd4 CEdit; 1096 → +0x110 CEdit; 1103 → +0x14c header; 1074 → +0x194 header; 1108 → +0x1dc CSpinButtonCtrl; 1085 → +0x218 spin; 1105 'Vehicles:' → +0x254; 1104 → +0x290 list; 1076 'Buildings:' → +0x2e4; 1075 → +0x320 list; 1107 → +0x374 CStatic; 1084 → +0x3b0 CStatic; 1095 'Settings for:' → +0x3ec; 1086 'Crew:' → +0x428; 1109 'Wealth:' → +0x464; 1094/1090/1091/1092/1093 → +0x4a0/+0x4dc/+0x518/+0x554/+0x590 CTransparentButton; 1083 → +0x5cc CEdit; 1106 → +0x608 CEdit; 1089 'Equipment:' → +0x644; 1079 'Producable objects:' → +0x680; 1080 → +0x6bc header; 1102 'Resupply...' → +0x704; 1082 'Purchasable objects:' → +0x740; 1101 → +0x77c list; 1081 → +0x7d0 list; 1077 → +0x824 header; 1087 → +0x86c header; 1100 → +0x8b4 header; 1088 → +0x8fc list; 1078 → +0x950 list.

| Offset | Type | Meaning |
|---|---|---|
| 0x320 | CIDListBox | Buildings: PlrStart[i].ReadyBase (C4Scenario+0x8c8+i*0x758+0x28), 0x80 C4D_SelectBuilding |
| 0x290 | CIDListBox | Vehicles: ReadyVehic (+0x118), 0x100 |
| 0x8fc | CIDListBox | Equipment: ReadyMaterial (+0x208), 0x200 |
| 0x950 | CIDListBox | Producable: BuildKnowledge (+0x2f8), 0x400, no counts (+0x998 = 0) |
| 0x7d0 | CIDListBox | Purchasable: HomeBaseMaterial (+0x3e8), 0x800 |
| 0x77c | CIDListBox | Resupply: HomeBaseProduction (+0x4d8), 0x800 |
| 0x9a4 | int[4] | crew per player (PlrStart.Crew.Std) |
| 0x9b4 | int[4] | wealth (Wealth.Std) |
| 0x9c4 | int[4] | start X (PositionX) |
| 0x9d4 | int[4] | start Y (PositionY) |
| 0x9e4 | CClonkApp* | m_pApp |
| 0x9e8 | bitmap* | background |
| 0x9ec | int | current player 0-3, 4 = all players |

OnInitDialog sets fonts, EM_SETMARGINS(3,3) on the four edits, the item heights and column widths of the lists, the categories and captions, and links the headers to their lists.
Methods: LoadScenario 0x409002 (spin ranges from PlrStart[0].Crew/Wealth Min/Max. If all four PlrStart are equal, compared with 0x41d370, it selects "All players", otherwise player 1), SaveScenario 0x4090e5, SelectPlayer 0x4087ec, ShowPlayer 0x408986, UpdateComplexity 0x409124 (home base lists from Advanced, start position from Pro).

## CGameRulesPage
- Base: CDialog. vtable 0x457110, message map 0x456fe8
- Dialog 130: game mode, rules, realism, elimination, cooperative goal. Tab "Game".
- sizeof 0x758 (CMainDlg+0x65c .. +0xdb4)
- ctor 0x409214, dtor 0x4094a3, scalar dtor 0x409487. Virtuals: DDX 0x40967f, OnInitDialog 0x40994b (EM_SETMARGINS on 1134, spin 1135 range 100..30000), OnOK/OnCancel 0x40c2cc

| Message / control | Handler |
|---|---|
| WM_PAINT | 0x409c24 OnPaint: images 4,5,2,6,7 of app+0x17c into statics 1139/1127/1132/1147/1144 |
| WM_ERASEBKGND | 0x409cf7 |
| BN_CLICKED 1137 'Cooperative/single' | 0x409f4b OnCooperative |
| BN_CLICKED 1138 'Melee', 1141 'Melee teamwork' | 0x409f61 OnMelee |
| BN_CLICKED 1131 'No goal', 1129 'Goldmine', 1130 'Monsterkill' | 0x40a064 OnGoalPlain |
| BN_CLICKED 1133 'Economy score:' | 0x40a090 OnEconomyScore |
| BN_CLICKED 1368 'Extended' | 0x40a0bc OnExtended |
| EN_KILLFOCUS 1134 | 0x40a0e8 OnKillFocusValueGain (bounded 100..30000) |

DDX_Control: 1386 'Share cooperative score' → +0x5c; 1135 → +0x98 spin; 1134 → +0xd4 CEdit; 1147/1127/1144/1139/1132 → +0x110/+0x14c/+0x188/+0x1c4/+0x200 CStatic (icons); 1146 → +0x23c; 1145/1143/1142 → +0x278/+0x2b4/+0x2f0; 1131/1129/1130/1133/1368 → +0x32c..+0x41c; 1136 → +0x458; 1150 → +0x494; 1149 → +0x4d0; 1128 → +0x50c; 1140 → +0x548; 1124/1125/1126/1148 → +0x584..+0x638; 1137/1138/1141 → +0x674/+0x6b0/+0x6ec (CTransparentButton/CTransparentStatic).
Value DDX:

| Control | Member | DDX | Scenario field (C4Scenario offset) |
|---|---|---|---|
| 1124 Kill the captain (group) | +0x728 | DDX_Radio | Game.Elimination (+0x320) |
| 1137 Cooperative (group) | +0x72c | DDX_Radio | Game.Mode (+0x31c) |
| 1131 No goal (group) | +0x730 | DDX_Radio | Game.CooperativeGoal (+0x738): 0 none, 1 Goldmine, 2 Monsterkill, 3 Economy, 4 Extended |
| 1150 Surrender | +0x734 | DDX_Check | Game.EnableSurrender (+0x328) |
| 1142 Construction demands material | +0x738 | DDX_Check | Realism.ConstructionNeedsMaterial (+0x3360) |
| 1143 Machines demand energy | +0x73c | DDX_Check | Realism.StructuresNeedEnergy (+0x3368) |
| 1148 Flag is removeable | +0x740 | DDX_Check | Game.EnableRemoveFlag (+0x324) |
| 1145 Structures snow in | +0x744 | DDX_Check | Realism.StructuresSnowIn (+0x336c) |
| 1134 economy edit | +0x748 | DDX_Text(int) | Game.ValueGain (+0x3f4) |
| 1386 Share cooperative score | +0x74c | DDX_Check | Game.AverageScore (+0x32c) |

Other members: +0x750 m_pApp, +0x754 background.
Methods: LoadScenario 0x409d0d, SaveScenario 0x409de4 (cooperative goals are written into Game: Goldmine = ClearObjects 'GOLD' plus ClearMaterial "Gold" 150, Monsterkill = ClearObjects 'MONS', Economy = ValueGain >= 100. 0x41d2f0 resets the goal fields first), EnableGoalControls 0x409f77.

## CLandscapePage
- Base: CDialog. vtable 0x457400, message map 0x4571e8
- Dialog 131: map size, zoom, shape sliders, water level, open top and bottom, static map loading, live map preview. Tab "Landscape".
- sizeof 0xdd0 (CMainDlg+0x17a4 .. +0x2574)
- ctor 0x40a145, dtor 0x40a3a9, scalar dtor 0x40a38d. Virtuals: DDX 0x40a5a3, OnInitDialog 0x40a861 (turns off the random band on zoom, width and water, and sets the slider colours), OnOK/OnCancel 0x40c2cc

| Message / control | Handler |
|---|---|
| WM_ERASEBKGND | 0x40a84b |
| WM_SHOWWINDOW | 0x40acd5 OnShowWindow (preview Update) |
| BN_CLICKED 1188 'Screen size' | 0x40acf3 OnScreenSize |
| BN_CLICKED 1179-1182 '1-4 Player' (four entries) | 0x40ad38 OnPreviewPlayers |
| BN_CLICKED 1178 'Scale width to player number' | 0x40ad62 OnScaleWidthToPlayerNumber |
| BN_CLICKED 1173 'Top open', 1172 'Bottom open'; code 7 from sliders 1192,1169,1194,1164,1176,1174,1185,1190 | 0x40acd0 OnChange (jmp SaveScenario 0x40ab97) |
| BN_CLICKED 1187 'Layers' | 0x40b16f OnLayers |
| BN_CLICKED 1168 'Clear map' | 0x40b1b4 OnClearMap |
| BN_CLICKED 1171 'Load map...' | 0x40b2e0 OnLoadMap |

DDX_Control: 1167 'Dynamic/static map:' → +0x5c; 1195 'Zoom:' → +0x98; 1193 'Width:' → +0xd4; 1191 'Water level:' → +0x110; 1186 'Random:' → +0x14c; 1177 'Phase:' → +0x188; 1175 'Period:' → +0x1c4; 1170 'Height:' → +0x200; 1165 'Amplitude:' → +0x23c; 1189 'Details:' → +0x278; 1183 'Preview for:' → +0x2b4; 1171 → +0x2f0 CBitmapButtonEx; 1168 → +0x330 CBitmapButtonEx; 1187/1188/1179/1180/1181/1182/1178/1173/1172 → +0x370/+0x3ac/+0x3e8/+0x424/+0x460/+0x49c/+0x4d8/+0x514/+0x550 CTransparentButton; 1166 → +0x58c CMapPreview; 1194/1192/1169/1190/1185/1176/1174/1164 → +0xa10/+0xa84/+0xaf8/+0xb6c/+0xbe0/+0xc54/+0xcc8/+0xd3c CValueSlider.
Value DDX: 1179 radio → +0xdb0 (preview players-1); checks 1188 → +0xdb4 (screen size, default 1), 1178 → +0xdb8, 1172 → +0xdbc, 1173 → +0xdc0, 1187 → +0xdc4.

| Slider | Scenario field (C4Scenario offset) |
|---|---|
| +0xa84 Width | Landscape.MapWdt (+0x28bc) |
| +0xaf8 Height | MapHgt (+0x28cc) |
| +0xa10 Zoom | MapZoom (+0x28dc) |
| +0xd3c Amplitude | Amplitude (+0x28ec) |
| +0xc54 Phase | Phase (+0x28fc) |
| +0xcc8 Period | Period (+0x290c) |
| +0xbe0 Random | Random (+0x291c) |
| +0xb6c Water level | LiquidLevel (+0x292c) |
| check Top open / Bottom open / Scale width | TopOpen (+0x282c) / BottomOpen (+0x2828) / MapPlayerExtend (+0x293c) |

Other members: +0xdc8 m_pApp, +0xdcc background.
Methods: LoadScenario 0x40ae57, SaveScenario 0x40ab97, EnablePlayerRadios 0x40ad92, EnableDynamicMapControls 0x40add0, UpdateComplexity 0x40b0a0, SetStaticMap 0x40b432, SetDynamicMap 0x40b4c3. Load map and Clear map edit `Landscape.bmp` in the round group (C4Group open 0x41de70, Add 0x41f270, Delete, Close 0x41e5e0).

## CProPage (earlier working name CScenarioPage)
- Base: CDialog. vtable 0x457540, message map 0x4574d8
- Dialog 158: the "Pro" tab (string 0xe09f 'Pro'). CMainDlg inserts it only in Pro complexity. It edits the raw scenario settings: default sky, liquid, precipitation, icon, maximum player count, required engine version, open sides, underground layers, the extended-goal object lists, and the files inside the scenario group.
- sizeof 0x1c8 (CMainDlg+0x3400 .. +0x35c8. Members end at 0x1c4, the last 4 bytes are unused or padding)
- ctor 0x40b552, dtor 0x40b6c2, scalar dtor 0x40b6a6. Virtuals: DDX 0x40b772, OnInitDialog 0x40b8d1, OnOK/OnCancel 0x40c2cc

| Message / control | Handler |
|---|---|
| WM_SHOWWINDOW | 0x40bd6a OnShowWindow: enables 1365/1366/1367 only with app->fExtendedGoals |
| BN_CLICKED 1394 'Add...' | 0x40bdd9 OnAdd: file dialog, C4Group::Add to the round group, LB_ADDSTRING |
| BN_CLICKED 1395 'Delete' | 0x40bf3f OnDelete: C4Group::Delete of the selected file |

DDX:

| Control | Member | DDX | Scenario field |
|---|---|---|---|
| 1393 files | +0x5c | Control (CListBox) | entries of the round group |
| 1384 icon | +0x98 | Control (CIconComboBox) | Head.Icon (+0x250), CB_SETCURSEL/GETCURSEL |
| 1366 remove objects | +0xe0 | Control (CIDListBox) | Game.ClearObjects (+0x4e8), category 0xf600, minimum count 0 |
| 1365 create objects | +0x134 | Control (CIDListBox) | Game.CreateObjects (+0x3f8), category 0x400 |
| 1353 liquid | +0x188 CString | DDX_Text + DDV_MaxChars 30 | Landscape.Liquid (+0x2aa0) |
| 1354 precipitation | +0x18c CString | Text + MaxChars 15 | Weather.Precipitation (+0x3000) |
| 1352 default sky | +0x190 CString | Text + MaxChars 100 | Landscape.SkyDef (+0x283c) |
| 1355 Allow round options | +0x194 | Check | Head.EnableRoundOptions (+0x248) |
| 1356/1357/1358 version | +0x198/+0x19c/+0x1a0 | Text(int) | C4XVer1 is shown as 4; C4XVer2/3 (+0x268/+0x26c); save sets C4XVerMode=2, C4XVer1=4 |
| 1360 max players | +0x1a4 | Text(int) | Head.MaxPlayer (+0x25c) |
| 1361/1362 open left/right | +0x1a8/+0x1ac | Text(int) | Landscape.LeftOpen/RightOpen (+0x2830/+0x2834) |
| 1363 Auto | +0x1b0 | Check | Landscape.AutoScanSideOpen (+0x2838) |
| 1367 remove these layers | +0x1b4 CString | Text | Game.ClearMaterial (+0x5d8) as text (0x41cce0/0x41cbd0, saved only for a cooperative round with goal 4) |
| 1379 underground layers | +0x1b8 CString | Text | Landscape.Layers (+0x2940) as text |

Other members: +0x1bc m_pApp, +0x1c0 background. Methods: LoadScenario 0x40b9d0, SaveScenario 0x40bc5f.

## CWeatherPage
- Base: CDialog. vtable 0x457668, message map 0x457618
- Dialog 132: temperature, season and time scale, rain, lightning, wind. Tab "Weather".
- sizeof 0x610 (CMainDlg+0x2574 .. +0x2b84)
- ctor 0x40c0b2, dtor 0x40c2e9, scalar dtor 0x40c2cd. Virtuals: DDX 0x40c46b, OnInitDialog 0x40c5ad (fonts), OnOK/OnCancel 0x40c2cc

| Message | Handler |
|---|---|
| WM_ERASEBKGND | 0x40c86c |
| WM_PAINT | 0x40c65b OnPaint: bitmaps 0x72 (1335), 0x77 (1344), 0x7a (1350), 0x76 (1341), 0x73 (1338), plus 0x79 (1347, wind) from Advanced |

DDX_Control: 1349 'Wind:' → +0x5c; 1346 'Starting season and time scale:' → +0x98; 1343 'Rain:' → +0xd4; 1340 'Lightning:' → +0x110; 1337 'Average temperature:' → +0x14c; 1348 → +0x188 slider; 1347 → +0x1fc CStatic; 1351 → +0x238 slider; 1350 → +0x2ac CStatic; 1345 → +0x2e8 slider; 1344 → +0x35c CStatic; 1342 → +0x398 slider; 1341 → +0x40c CStatic; 1339 → +0x448 slider; 1338 → +0x4bc CStatic; 1335 → +0x4f8 CStatic; 1336 → +0x534 slider.

| Slider | Scenario field |
|---|---|
| +0x534 (1336) | Weather.Climate (+0x2fa0) |
| +0x2e8 (1345) | StartSeason (+0x2fb0) |
| +0x238 (1351) | YearSpeed (+0x2fc0) |
| +0x398 (1342) | Rain (+0x2fd0) |
| +0x448 (1339) | Lightning (+0x2fe0) |
| +0x188 (1348) | Wind (+0x2ff0) |

Other members: +0x5a8 m_pApp, +0x5ac background, +0x5b0..+0x600 six bitmaps (0x10 each). Methods: LoadScenario 0x40c882, SaveScenario 0x40c9ee, UpdateComplexity 0x40cac3 (wind from Advanced).

## CValueSlider
- Base: CStatic (subclassed static, DDX_Control). vtable 0x4598c0, message map 0x4597b0 (base CWnd::messageMap 0x45a510)
- Edits a C4SVal: a knob for the standard value and, from Advanced on, a coloured band around it for the random deviation. Used on the Disasters, Environment, Landscape and Weather pages.
- sizeof 0x74 (page member spacing)
- ctor 0x41915f, dtor 0x4191e0, scalar dtor 0x4191c4. Virtual: PreSubclassWindow 0x419614 (height = 2*knob)

| Message | Handler |
|---|---|
| WM_PAINT | 0x41931b OnPaint |
| WM_MOUSEMOVE | 0x419495 OnMouseMove (left drag sets the value, right drag the random band; sends code 7) |
| WM_LBUTTONDOWN, WM_RBUTTONDOWN | 0x4195e2 OnLButtonDown (SetCapture + OnMouseMove) |
| WM_LBUTTONUP, WM_RBUTTONUP | 0x41960b OnLButtonUp (ReleaseCapture) |
| WM_KEYDOWN | 0x4196ad OnKeyDown (arrows, sends code 7) |
| WM_KILLFOCUS, WM_SETFOCUS | 0x41969b (invalidate the knob) |
| WM_GETDLGCODE | 0x4197d3 (DLGC_WANTARROWS) |

| Offset | Type | Meaning |
|---|---|---|
| 0x3c, 0x40 | int | Min, Max of the value (default 0, 100; LoadScenario copies C4SVal.Min/Max) |
| 0x44, 0x48 | int | random min/max (0, 100) |
| 0x4c | BOOL8 | random band allowed (default 1) |
| 0x50 | COLORREF | knob colour (COLOR_3DFACE, the pages set their own) |
| 0x54 | COLORREF | focused colour (COLOR_HIGHLIGHT) |
| 0x58 | int | knob half width (5) |
| 0x5c | int | knob position in pixels |
| 0x60 | int | random band half width in pixels |
| 0x64 | RECT | invalidated knob rect |

Methods: GetStd 0x4191f1, GetRnd 0x419225, SetStd 0x419254, SetRnd 0x4192ba (pixel ↔ value through ScaleValue 0x41be58 and BoundBy 0x41beb9).

## CIDListBox
- Base: CListBox (owner-draw, multi-column). vtable 0x4599b8, message map 0x459980
- Edits a C4IDList (object ID → count) of the scenario as a row of def icons with counts.
- sizeof 0x54
- ctor 0x419913, dtor 0x419982, scalar dtor 0x419966. Virtuals: DrawItem 0x4199bf, PreSubclassWindow 0x419bd8 (height = item height + 4)

| Message | Handler |
|---|---|
| WM_KEYDOWN | 0x419c99 OnKeyDown: Insert opens CUnitSelectDlg and merges the chosen IDs (counts bounded by C4DefCore.MaxUserSelect, def+0x5b0, then sorted by 0x41ca90); Delete removes; numpad +/- changes the count (removed below +0x4c); arrows move; sends code 7 |

| Offset | Type | Meaning |
|---|---|---|
| 0x3c | C4IDList* | list being edited (points into app's C4Scenario) |
| 0x40 | DWORD | C4D_Select* category for the selection dialog (-1 = all) |
| 0x44 | CString | caption appended to the selection dialog title |
| 0x48 | BOOL8 | show counts ("%ix") and allow counting (default 1) |
| 0x4c | int | count below which an entry is removed (default 1) |
| 0x50 | int | item height (0x30) |

Methods: Refresh 0x419c48 (one LB item per ID, max 30).

## CIDListHeader
- Base: CStatic. vtable 0x459ae8, message map 0x459a90
- A small +/-/add button strip (bitmap 0x7c, shared static object at 0x472b08) beside each CIDListBox.
- sizeof 0x48
- ctor 0x419f89, dtor 0x419fff, scalar dtor 0x419fe3. Virtual: PreSubclassWindow 0x41a0ab (resize to +0x44 × +0x40)

| Message | Handler |
|---|---|
| WM_PAINT | 0x41a010 OnPaint |
| WM_LBUTTONDOWN | 0x41a05d OnLButtonDown: y in the top part → list OnKeyDown(VK_ADD), middle → VK_SUBTRACT, bottom → VK_INSERT |

Members: +0x3c CIDListBox* (set by the page's OnInitDialog), +0x40 height 0x34, +0x44 width 0x17. Static helpers: 0x419f58 (bitmap init), 0x419f62/0x419f6e (atexit destructor).

## CMapPreview
- Base: CStatic. vtable 0x4579f0, message map 0x4579a0. WM_ERASEBKGND goes to 0x41c34c, shared with CMainTabCtrl.
- Live preview of the dynamic map for the Landscape page. It runs the engine's C4MapCreator in the frontend and colours the map through its own TexMap/MaterialMap. It shows Landscape.bmp for static maps.
- sizeof 0x484 (CLandscapePage+0x58c .. +0xa10)
- ctor 0x40d46e (loads Material.c4g: TexMap.txt and the materials, builds the palette), dtor 0x40d667, scalar dtor 0x40d64b

| Message | Handler |
|---|---|
| WM_PAINT | 0x40d7fd OnPaint (stretched DIB, frame of the screen size from profile "Resolution") |
| WM_ERASEBKGND | 0x41c34c |

| Offset | Type | Meaning |
|---|---|---|
| 0x3c | BOOL | show screen-size frame (1) |
| 0x40 | BOOL | draw layers (Layers check) |
| 0x44 | int | preview player count (1) |
| 0x48 | bitmap (0x10) | DIB of the preview |
| 0x58 | BOOL8 | static map loaded |
| 0x5c | BYTE* | map buffer; 0x60 pitch, 0x64 height |
| 0x68, 0x6c, 0x70 | int | map width, height, zoom |
| 0x74 | C4TextureMap | |
| 0x7c | C4MaterialMap | |
| 0x84 | RGBQUAD[256] | palette (0..127 materials, 128..255 copies) |

Methods: AllocBuffer 0x40d6d4, Update 0x40d72f, LoadStaticMap 0x40d976, SetSkyColor 0x40da63.

## CIconComboBox
- Base: CComboBox (owner-draw, images only). vtable 0x457760, message map 0x457740 (no entries)
- Used for the scenario icon (CProPage 1384) and on the player page (colour 1276, other fork).
- sizeof 0x48
- ctor 0x40cc84, dtor 0x40cce4, scalar dtor 0x40ccc8. Virtuals: DrawItem 0x40cd21 (ImageList_Draw item index), MeasureItem 0x40cd6c
- Members: +0x3c CImageList, +0x44 item height (0x10). Method: Init 0x40cd79.

## CBarCtrl
- Base: CStatic. vtable 0x456798, message map 0x456700
- Horizontal value bar (energy, breath, walk...) on the "Clonk Properties" dialog 126 (other fork).
- sizeof 0x58
- ctor 0x4013d2, dtor 0x401448, scalar dtor 0x40142c. Virtual: PreSubclassWindow 0x401579

| Message | Handler |
|---|---|
| WM_PAINT | 0x401459 OnPaint |
| WM_LBUTTONDOWN | 0x401593 (SetCapture + OnMouseMove) |
| WM_MOUSEMOVE | 0x4015bc (drag changes the value) |
| WM_LBUTTONUP | 0x41960b (CValueSlider::OnLButtonUp, identical code) |
| WM_RBUTTONDBLCLK | 0x401619: cheat, doubles the maximum if app+0xc0 > 3 |

Members: +0x3c value (-1 means unset), +0x40 min 0, +0x44 max 100, +0x48 BOOL8 hide bar, +0x4c colour, +0x50 focus colour, +0x54 bar width in pixels. Method: SetValue 0x40152d.

## CUnitSelectDlg (earlier working name CObjectSelectDlg)
- Base: CDialog. vtable 0x459c40, message map 0x459ba8
- Dialog 153 "Objects": picks object definitions to add to an ID list. The registry section is "UnitSelectDlg" (keys SortColumn, ViewMode), hence the name.
- sizeof 0x2d4: a stack object in CIDListBox::OnKeyDown at ebp-0x2f8, with the next local at ebp-0x24.
- ctor 0x41a120 (reads the profile), dtor 0x41a254 (writes the profile), scalar dtor 0x41a238. Virtuals: DDX 0x41a329, OnInitDialog 0x41a3b3, OnOK 0x41a714

| Message / control | Handler |
|---|---|
| WM_ERASEBKGND | 0x41a6fe |
| NM_DBLCLK 1331 | 0x41a759 OnListDblClk → OnOK |
| LVN_COLUMNCLICK 1331 | 0x41a8ad OnListColumnClick (toggle direction 0x472b1c, LVM_SORTITEMS) |
| BN_CLICKED 1332 'Icons', 1333 'Details' | 0x41a78b OnViewMode |

DDX: 1332 → +0x154, 1333 → +0x190 CTransparentButton; 1334 'View:' → +0x1cc CTransparentStatic; 1331 → +0x208 CListCtrl; IDOK → +0x244, IDCANCEL → +0x284 CBitmapButtonEx; DDX_Radio 1332 → +0x2c4.

| Offset | Type | Meaning |
|---|---|---|
| 0x5c | DWORD | category filter for C4DefList::GetDef (-1 = all; CIDListBox sets it) |
| 0x60 | CString | caption, appended to the window title |
| 0x64 | C4IDList (0xf0) | result: the selected IDs, count 1 each |
| 0x208 | CListCtrl | the list of definitions (icons from app+0x1d4; columns name, value def+0x558, description def+0x7e0) |
| 0x2c4 | int | view mode 0 icons / 1 details |
| 0x2c8 | CClonkApp* | m_pApp |
| 0x2cc | bitmap* | background (app+0x16c) |
| 0x2d0 | int | sort column |

Methods: UpdateViewMode 0x41a7b1, CompareItems 0x41a8e7 (LVM_SORTITEMS callback).

Helpers named on the way: AfxGetApp 0x41be46 (an out-of-line copy of the inline), ScaleValue 0x41be58, RoundToInt 0x41be90, BoundBy 0x41beb9, BoundEditValue 0x41bed3, CVersionInfo (0x40cb01/0x40cb25/0x40cb39/0x40cbae, 0x40139c GetFileVersion, used by CAboutDlg). MFC inlines emitted into the app module, which the MFC vtables point into: CMenu::~CMenu 0x407932, CMenu::scalar_deleting_destructor 0x407916, CMenu::LoadMenu 0x407965, CListBox::scalar_deleting_destructor 0x40c096, CComboBox::scalar_deleting_destructor 0x40ce6e, CEdit::SetMargins 0x40a0ff, CSpinButtonCtrl::SetRange 0x40a122, CGdiObject::~CGdiObject 0x40dac1. Library functions missing from the lib list: CWnd::GetCheckedRadioButton 0x447148, DDX_Text(int&) 0x44677c.

# Players, crew, round selection and evaluation

## CPlayerRosterPage

- Base: CDialog (a child page of CMainDlg's tab control, not a CPropertyPage)
- vtable 0x458c58, ctor 0x4148d1, dtor 0x414a09
- Dialog 144 (no title): list view `PlayerList` 1283, portrait frame 1290, buttons P&articipation /
  &New / &Delete / &Properties. The "Player roster" tab.
- sizeof 0x1f8: member of CMainDlg at +0x1e0, next member (CRoundSelectPage) at +0x3d8.
- Overrides: DoDataExchange 0x414ae4, OnInitDialog 0x414b63, GetMessageMap 0x414b5d.

| Message | Control | Handler | Does |
|---|---|---|---|
| BN_CLICKED | 1285 &New | OnNew 0x414dd4 | new player 'New player' / "I'm the new guy." with one clonk, saved as .c4p, then properties |
| BN_CLICKED | 1282 &Delete | OnDelete 0x41519a | confirm (CMessageDlg), EraseItem, remove from the array |
| BN_CLICKED | 1292 &Properties | OnProperties 0x415277 | DoPlayerProperties |
| BN_CLICKED | 1286 P&articipation | OnParticipation 0x4155e6 | toggles +0x40c (max 4), state icon |
| NM_DBLCLK | 1283 list | OnPlayerListDblClk 0x4155d7 | OnParticipation |
| LVN_ITEMCHANGED | 1283 | OnPlayerListItemChanged 0x415910 | selection, portrait, enable buttons |
| LVN_COLUMNCLICK | 1283 | OnPlayerListColumnClick 0x4156af | sort by column (ComparePlayers 0x4156da) |
| LVN_KEYDOWN | 1283 | OnPlayerListKeyDown 0x415ec7 | Enter -> OnProperties |
| WM_CONTEXTMENU | | OnContextMenu 0x415843 | menu 154/0 |
| WM_PAINT | | OnPaint 0x415d03 | portrait of the selected player into 1290 |
| WM_ERASEBKGND | | OnEraseBkgnd 0x415db8 | background painter |

DDX (all DDX_Control): 1290 CStatic +0x80, 1282 CBitmapButtonEx +0xbc, 1292 +0xfc, 1286 +0x13c,
1285 +0x17c, 1283 CListCtrl +0x1bc.

| Off | Type | Meaning |
|---|---|---|
| 0x5c | CImageList | (unused here) |
| 0x64 | CImageList | state icons, bitmap 0x6e, 16 px, mask magenta |
| 0x6c | CClonkApp* | app |
| 0x70 | painter* | app+0x14c |
| 0x74 | int | sort column (profile "SortColumn" in the section of string 0xe0..) |
| 0x78 | int | selected player index (-1) |
| 0x80 | CStatic | portrait frame 1290 |
| 0xbc..0x17c | CBitmapButtonEx x4 | Delete, Properties, Participation, New |
| 0x1bc | CListCtrl | player list (columns Name, Rank, Score, Rounds, Won, Lost, Playing time, Comment) |

Helpers: FillPlayerList 0x4159cc, SetPlayerListItem 0x415aef, MakeUniquePlayerName 0x415dcb,
Refresh 0x415eaa, EditPlayer(entry*) 0x41522e, DoPlayerProperties 0x41527f (runs CPlayerSheet;
renames the file when the name changed; saves; restores the crew on Cancel).

## CPlayerSheet

- Base: CPropertySheet; vtable 0x458ff0, ctor 0x416fa9, dtor 0x41705a
- Caption 'Player properties' (0xe070), PSH_NOAPPLYNOW; created on the stack in
  CPlayerRosterPage::DoPlayerProperties (sheet at ebp-0xae0).
- sizeof 0xaac: CPlayerPage +0x88 (0x840), CCrewPage +0x8c8 (0x1dc), CImageList +0xaa4 (bitmap 0x70,
  tab icons 7 and 9).
- Overrides: OnInitDialog 0x4170bf (slot 50), GetMessageMap 0x4170b9 (empty map 0x458fd0).

## CPlayerPage

- Base: CPropertyPage; vtable 0x458ed8, ctor 0x416165, dtor 0x41647b
- Dialog 147 'Player': name, rank, colour and control combos, side radio buttons, portrait,
  statistics.
- sizeof 0x840 (CPlayerSheet +0x88 .. +0x8c8).
- Overrides: DoDataExchange 0x416714, OnInitDialog 0x416a34, GetMessageMap 0x416a2e.

| Message | Control | Handler | Does |
|---|---|---|---|
| BN_CLICKED | 1291 Load portrait... | OnLoadPortrait 0x416dae | BMP file dialog, load into +0x830 |
| BN_CLICKED | 1289 Clear portrait | OnClearPortrait 0x416e63 | +0x8c = "remove" |
| WM_ERASEBKGND / WM_HELP / WM_PAINT | | 0x416eca / 0x416ee0 / 0x416efd | background, WinHelp popup, portrait |

DDX: Control 1305..1308 side radios (CTransparentButton +0x63c/+0x678/+0x6b4/+0x6f0), statics
1310 +0x94, 1309 +0xd0, 1311 +0x10c, 1281 +0x148, 1279 +0x184, 1304 +0x1c0, 1302 +0x1fc, 1300 +0x238,
1298 +0x274, 1296 +0x2b0, 1288 +0x2ec, 1303 +0x328, 1301 +0x364, 1299 +0x3a0, 1297 +0x3dc, 1287 +0x418,
1278 +0x454, 1277 +0x490, 1295 +0x4cc; 1290 CStatic +0x508; 1291 CBitmapButtonEx +0x544, 1289 +0x584;
1284 CEdit +0x5c4, 1293 CEdit +0x600; 1276 CIconComboBox +0x72c, 1280 CIconComboBox +0x774;
1294 CSpinButtonCtrl +0x7bc.
Values: Text 1293 -> int +0x818 (Rank), CBIndex 1276 -> +0x81c (PrefColor), Text 1284 -> CString
+0x7f8 (Name, DDV_MaxChars), Text 1304/1302/1300/1298/1296/1288/1279 -> CString +0x7fc/+0x800/+0x804/
+0x808/+0x80c/+0x810/+0x814 (Score, RoundsWon, Rounds, RoundsLost, RankName, playing time, Comment),
CBIndex 1280 -> +0x820 (PrefControl), Radio 1305 -> +0x824 (PrefPosition).

| Off | Type | Meaning |
|---|---|---|
| 0x8c | CString | portrait file chosen, or "remove" |
| 0x90 | bitmap* | the player's current portrait (entry+0x3e8) |
| 0x7f8..0x814 | CString x8 | see DDX |
| 0x818..0x824 | int x4 | Rank, PrefColor, PrefControl, PrefPosition (ctor: 1, -1, -1, -1) |
| 0x828 | CClonkApp* | app |
| 0x82c | painter* | app+0x16c |
| 0x830 | bitmap (0x10) | newly loaded portrait |

## CCrewPage

- Base: CPropertyPage; vtable 0x458a38, ctor 0x413744, dtor 0x413861
- Dialog 145 'Crew': list view 1045, +Recruit, P&articipation, &Retire, &Properties.
- sizeof 0x1dc (CPlayerSheet +0x8c8 .. +0xaa4).
- Overrides: DoDataExchange 0x41392a, OnInitDialog 0x4139b2, GetMessageMap 0x413991. Works on the
  crew of player `DAT_00469624`.

| Message | Control | Handler | Does |
|---|---|---|---|
| BN_CLICKED | 1048 &Properties | OnProperties 0x413ea2 | CClonkPropertiesDlg for the selected clonk |
| BN_CLICKED | 1044 &Retire | OnRetire 0x4141d1 | confirm, remove the selected clonks |
| BN_CLICKED | 1047 P&articipation | OnParticipation 0x4142e4 | toggle Participation |
| BN_CLICKED | 1046 +Recruit | OnRecruit 0x414383 | new clonk named from Names.txt |
| WM_HELP | | OnHelpInfo 0x414464 | WinHelp popup |
| LVN_ITEMCHANGED | 1045 | OnCrewListItemChanged 0x41458e | enable Retire / Properties |
| WM_CONTEXTMENU | | OnContextMenu 0x414608 | menu 154/2 |
| LVN_COLUMNCLICK | 1045 | OnCrewListColumnClick 0x4146ef | sort (CompareClonks 0x41471d) |
| LVN_KEYDOWN | 1045 | OnCrewListKeyDown 0x41484b | Enter -> OnProperties |
| NM_DBLCLK | 1045 | OnCrewListDblClk 0x4142d5 | OnParticipation |
| WM_ERASEBKGND | | OnEraseBkgnd 0x41399c | background |

DDX (Control): 1046 CBitmapButtonEx +0xa0, 1048 +0xe0, 1047 +0x120, 1044 +0x160, 1045 CListCtrl +0x1a0.

| Off | Type | Meaning |
|---|---|---|
| 0x8c | CImageList | state icons (bitmap 0x69) |
| 0x94 | CClonkApp* | app |
| 0x98 | painter* | app+0x16c |
| 0x9c | int | sort column ("SortColumn") |
| 0xa0..0x160 | CBitmapButtonEx x4 | Recruit, Properties, Participation, Retire |
| 0x1a0 | CListCtrl | crew list: Name, Experience, Rounds, Deaths; icon = rank |

Helpers: FillCrewList 0x413bf7, MakeUniqueClonkName 0x414481.

## CClonkPropertiesDlg

- Base: CDialog; vtable 0x456a48, ctor 0x40574e, dtor 0x405b2c
- Dialog 126 'Clonk Properties': name, rank icon and name, physical bars, skills.
- sizeof 0xb84 (last member +0xb80); created on the stack in CCrewPage::OnProperties (ebp-0xba4).
- Overrides: DoDataExchange 0x405df8, OnInitDialog 0x4061b4, GetMessageMap 0x4061ae.

| Message | Handler | Does |
|---|---|---|
| WM_ERASEBKGND | OnEraseBkgnd 0x4066e4 | background |
| WM_HELP | OnHelpInfo 0x4066fa | WinHelp popup |
| WM_PAINT | OnPaint 0x406717 | rank icon (app+0x188, index = rank) into static 1029 |

DDX: Control 1371 +0x5c, 1372 +0x98, 1029 CStatic +0xd4, labels 1032/1043/1041/1039/1035/1027/1023/
1021/1019/1016/1013/1008 +0x110..+0x368; bars (CBarCtrl) 1042 Walk +0x3a4, 1040 Throw +0x3fc, 1038 Swim
+0x454, 1034 Scale +0x4ac, 1026 Push +0x504, 1022 Magic +0x55c, 1020 Jump +0x5b4, 1018 Hangle +0x60c,
1015 Fight +0x664, 1012 Dig +0x6bc, 1036 Energy +0x9e4, 1007 Breath +0xa3c; check boxes
(CTransparentButton) 1033 Scale +0x714, 1017 Hangle +0x750, 1014 swim-dig +0x78c, 1011 Dig +0x7c8,
1010 Chop +0x804, 1009 Build +0x840; labels 1037/1031/1025/1005 +0x87c..+0x930; edits 1028 +0x96c,
1024 +0x9a8; OK/Cancel CBitmapButtonEx +0xad4/+0xa94; spin 1030 +0xb14.
Values: Text 1024 -> CString +0xb50 (Name), Check 1009/1010/1011/1014/1017/1033 -> +0xb54..+0xb68
(CanConstruct, CanChop, CanDig, CanSwimDig, CanHangle, CanScale), Text 1028 -> int +0xb6c (Rank),
Text 1032 -> +0xb70 (RankName), 1372 -> +0xb74 ('Promotion to %s at %d.'), 1371 -> +0xb78 ('Type: %s,
Experience: %d'). +0xb7c app, +0xb80 painter (app+0x16c). Bar values come from
C4ObjectInfoCore.Physical (+0x128..+0x154); a disabled skill greys its bar.

## CPromotionDlg

- Base: CDialog; vtable 0x458d68, ctor 0x415f2a, dtor 0x40f54c
- Dialog 146 'Player promotion': promotion text 1314, comment edit 1312, OK. Shown after a round
  (caller 0x40f310) with '%s is promoted to %s. Congratulations!'.
- sizeof 0x16c: +0x5c OK CBitmapButtonEx, +0x9c/+0xd8 CTransparentStatic (1314, 1313), +0x114 CEdit
  (1312), +0x150 CString comment (DDX_Text 1312, DDV_MaxChars), +0x154 CString text (DDX_Text 1314),
  +0x158 app, +0x15c background bitmap 0xa3 (own OnEraseBkgnd 0x41614f).
- Overrides: DoDataExchange 0x416027, OnInitDialog 0x4160aa.

## CRoundSelectPage

- Base: CDialog (tab page of CMainDlg); vtable 0x459688, ctor 0x417fa6, dtor 0x4180d5
- Dialog 151: tree view `RoundTree` 1330, RichEdit description 1324, title picture frame 1329,
  &Reload, &Delete. The "Round selection" tab.
- sizeof 0x284: CMainDlg +0x3d8 .. +0x65c (next: CGameRulesPage).
- Overrides: DoDataExchange 0x41818b, OnInitDialog 0x41822e, GetMessageMap 0x418228.

| Message | Control | Handler | Does |
|---|---|---|---|
| BN_CLICKED | 1322 &Delete | OnDelete 0x418c98 | delete scenario or folder file |
| TVN_SELCHANGED | 1330 | OnRoundTreeSelChanged 0x41836c | select, enable Start/Next, description |
| TVN_ITEMEXPANDED | 1330 | OnRoundTreeItemExpanded 0x41833c | open/closed folder icon |
| WM_CONTEXTMENU | | OnContextMenu 0x4186ee | menu 154/1 |
| BN_CLICKED | 1328 &Reload | OnReload 0x418ea4 | rescan scenarios |
| COMMAND | 32779 &Start | OnStart 0x418f07 | jmp CMainDlg::OnStart |
| COMMAND | 32778 &Round Options... | OnRoundOptions 0x418f12 | jmp CMainDlg::OnNext |
| WM_SHOWWINDOW | | OnShowWindow 0x418f50 | refill once if +0x64 is set |
| WM_PAINT / WM_ERASEBKGND | | 0x418ad8 / 0x418bb4 | Title.bmp, background |

DDX (Control): 1322 CBitmapButtonEx +0x9c, 1328 +0xdc, 1327 CStatic +0x11c, 1323 +0x158, 1325 +0x194,
1329 +0x1d0, 1324 CRichEditCtrl +0x20c, 1330 CRoundTreeCtrl +0x248.

| Off | Type | Meaning |
|---|---|---|
| 0x5c | int | selected scenario index (-1) |
| 0x60 | int | selected folder index (-1) |
| 0x64 | bool | refill the tree when shown |
| 0x68 | CClonkApp* | app |
| 0x6c | CImageList | |
| 0x74 | painter* | app+0x14c |
| 0x78 | bool | tree being rebuilt (ignore notifications) |
| 0x7c | RECT | description rect without title picture |
| 0x8c | RECT | description rect next to the title picture |

Tree item data: scenario index, or 1000 + folder index. Scenario entry (0x3528): +8 title, +0x248
'allowed' flag, +0x250 icon, +0x3500 file name, +0x3504 registration key, +0x3508 Title.bmp,
+0x3518/+0x351c description RTF, +0x3520 folder (-1 = top level), +0x3525 deleted. Folder entry
(0x50): +0 file name, +4 Title.bmp, +0x14/+0x18 RTF, +0x20/+0x24 scenario indices, +0x30
CMapStringToString titles per language, +0x4c deleted.
Helpers: FillRoundTree 0x418847, ClearRoundTree 0x418f1d, RefillRoundTree 0x418ef6,
ShowDescription 0x418587 (EM_STREAMIN SF_RTF), stream callbacks 0x418bc7 (scenario) / 0x418c34 (folder).

## CRoundTreeCtrl

- Base: CTreeCtrl; vtable 0x45a180, ctor 0x41c54f, dtor 0x41c57d; sizeof 0x3c.
- Message map 0x45a148: WM_RBUTTONDOWN -> OnRButtonDown 0x41c58e (select the item under the cursor
  so the context menu acts on it).

## CRoundEvaluationDlg

- Base: CDialog; vtable 0x4594a0, ctor 0x41782d, dtor 0x40f69f
- Dialog 152 'Round evaluation'; created on the stack by CMainDlg after a won round (0x40f5de).
- sizeof 0x410.
- Overrides: DoDataExchange 0x4179a8, OnInitDialog 0x417ac3.

| Message | Control | Handler |
|---|---|---|
| BN_CLICKED | 1110 / 1113 / 1116 / 1119 Properties | OnProperties1..4 0x417f5a/0x417f6d/0x417f80/0x417f93 -> roster->EditPlayer(player n) |
| WM_PAINT | | OnPaint 0x417e56 (portraits) |
| WM_ERASEBKGND | | OnEraseBkgnd 0x417f44 |

DDX (Control): 1110 +0x5c, 1113 +0x9c, 1116 +0xdc, 1119 +0x11c, 1 OK +0x15c (CBitmapButtonEx);
1123 +0x19c, 1121 +0x1d8, 1118 +0x214, 1115 +0x250, 1112 +0x28c (CTransparentStatic); 1120 +0x2c8,
1117 +0x304, 1114 +0x340, 1111 +0x37c (CStatic portrait frames); 1122 +0x3b8.

| Off | Type | Meaning |
|---|---|---|
| 0x3f4 | CPlayerInfo*[4] | participating players (null = unused slot) |
| 0x404 | CPlayerRosterPage* | for Properties |
| 0x408 | CClonkApp* | app |
| 0x40c | painter* | app+0x16c |

Texts: 'Round: %s' (LastRound.Title), 'Time: %s' (TimeString(LastRound.Duration)), per player
'%s\n%s\n\nValue: %d\nBonus: %d\nLevel: %d%%\n\nScore: %d'.

## Notes

- Message map 0x459760 (EN_CHANGE on 1380/1382 -> 0x418f9b) belongs to no vtable: the class for
  dialog 162 (a registration-code generator: name/code in, codes from 0x41b5f2/0x41b6ae out) was
  linked but is never created.
- The MFC classes with inline constructors got their scalar deleting destructors compiled into the
  app range: CStatic 0x4067a6, CEdit 0x4067c2, CSpinButtonCtrl 0x4067de, CListCtrl 0x4148b5,
  CRichEditCtrl 0x418f7f.
- 0x42aa3c is CListCtrl::SetItem (LVM_SETITEM); Ghidra's function ID calls it CTreeCtrl::SetItem.

# Options sheet

## COptionsSheet

- Base: `CPropertySheet`
- Vtable: 0x4586e0 (GetRuntimeClass -> "CPropertySheet"; no DECLARE_DYNAMIC of its own)
- Constructor 0x412ea9 `COptionsSheet(LPCTSTR pszCaption, CWnd* pParent, UINT iSelectPage)`, destructor 0x413038, scalar deleting destructor 0x412fb4
- Created on the stack by `CMainDlg` 0x40e909 (menu command 32775 "Options"): caption = LoadString(57451 "Options"), parent = the main dialog, page 0. Stack frame: sheet at ebp-0xeac, the caption CString at ebp-0x10.
- **sizeof = 0xe9c** (last member CImageList at +0xe94, 8 bytes; fits the stack slot exactly)
- Before `DoModal` the caller sets `m_psh.dwFlags |= PSH_NOAPPLYNOW` (byte +0x40 |= 0x80). After DoModal the main dialog restarts the frontend music (StopMidi/0x41b1fe on CMainDlg+0x35e8) and, if CMainDlg+0x1d8 == 2, refreshes the round option pages.

Pages (in tab order, all added with `AddPage` in the constructor):

| Offset | Member | Page | IDD |
|---|---|---|---|
| +0x088 | CGraphicsPage | Graphics | 139 |
| +0x140 | CSoundPage | Sound | 143 |
| +0x2dc | CKeyboardPage | Keyboard | 140 |
| +0x868 | CGamePadPage | Game Pad | 142 |
| +0xb70 | CProgramPage | Program | 138 |
| +0xe00 | CModePage | Mode | 141 |
| +0xe94 | CImageList | tab icons, `Create(MAKEINTRESOURCE(0x70) /*bitmap 112*/, 16, 0, RGB(255,0,255))` | |

Virtual overrides: slot 1 scalar deleting dtor, slot 12 GetMessageMap 0x4130d3, slot 50 OnInitDialog 0x4130d9.

`OnInitDialog`: `CPropertySheet::OnInitDialog`; `ModifyStyleEx(0, WS_EX_CONTEXTHELP)` (the "?" caption button); if `AfxGetApp()+0x424 > 400` (screen height, presumably) it gives the tab control the image list (`GetTabControl()->SetImageList(&m_imlTabs)`) and sets image i on tab i (TCM_SETITEM, TCIF_IMAGE) for the 6 tabs; `SetActivePage(0)`.

Message map 0x4586a8 (base CPropertySheet 0x45bf30):

| Message | Handler | What |
|---|---|---|
| WM_HELP | 0x4131ba OnHelpInfo | `AfxGetApp()->WinHelp(pHelpInfo->iCtrlId, HELP_CONTEXTPOPUP)`; returns TRUE |

## CGraphicsPage

- Base `CPropertyPage`, vtable 0x4581f0, IDD 139 "Graphics", ctor 0x411484, sdtor 0x4124b5 (folded with CModePage's: only `~CPropertyPage`)
- **sizeof = 0xb8** (distance to the next page in COptionsSheet; last member +0xb4)
- Overrides: DoDataExchange 0x4115f4, GetMessageMap 0x4116b5 (empty map 0x4581d0), OnInitDialog 0x4116bb (base only), OnOK 0x4116c4
- Constructor reads all values from registry section "Graphics" (string 57465); OnOK writes them back.

DDX:

| Control | Label | Member | DDX | Registry value (default) |
|---|---|---|---|---|
| 1254 (group 1254..1257) | 320x200 / 640x480 / 800x600 / 1024x768 | +0x90 int | DDX_Radio | Resolution (1) |
| 1264 (group 1264..1266) | On / Automatic / Off (Smoke) | +0x94 int | DDX_Radio | Smoke (1) |
| 1238 | Use high resolution backgrounds | +0x98 | DDX_Check | LargeSkydefs (1) |
| 1239 | Join splitscreens | +0x9c | DDX_Check | MergeSplitscreens (0) |
| 1275 | Track projectiles | +0xa0 | DDX_Check | TrackProjectiles (1) |
| 1207 | Color animation | +0xa4 | DDX_Check | ColorAnimation (1) |
| 1262 | Show base commands | +0xa8 | DDX_Check | ShowBaseCommandOptions (1) |
| 1204 | Deaths | +0xac | DDX_Check | AnnounceDeath (1) |
| 1205 | No entrance | +0xb0 | DDX_Check | AnnounceNoEntry (1) |
| 1206 | Stuck objects | +0xb4 | DDX_Check | AnnounceStuck (1) |

Members: +0x8c `CClonkApp* m_pApp` (AfxGetApp(), same in every page of this sheet), +0x90..+0xb4 the ints above.

## CSoundPage

- Base `CPropertyPage`, vtable 0x458818, IDD 143 "Sound", ctor 0x413216, dtor 0x412fd0, sdtor 0x41336b
- **sizeof = 0x19c**
- Overrides: DoDataExchange 0x413387, GetMessageMap 0x413458, OnOK 0x41345e (no OnInitDialog override)
- Registry section "Sound" (57473). The FE values are kept in the app object (read at start-up by 0x4049ef): ctor copies app+0x1c0/+0x1c4, OnOK writes them back to the app and the registry.

DDX:

| Control | Label | Member | DDX | Value (default) |
|---|---|---|---|---|
| 1272 | Speech | +0x090 CButton | DDX_Control | |
| 1271 | Sound effects | +0x0cc CButton | DDX_Control | |
| 1269 | Looping sounds | +0x108 CButton | DDX_Control | |
| 1273 | Captions | +0x144 CButton | DDX_Control | |
| 1267 | Music (frontend) | +0x180 | DDX_Check | FEMusic (app+0x1c0, 1) |
| 1268 | Sound effects (frontend) | +0x184 | DDX_Check | FESamples (app+0x1c4, 1) |
| 1269 | Looping sounds | +0x188 | DDX_Check | RXSoundLoops (1) |
| 1271 | Sound effects (game) | +0x18c | DDX_Check | RXSound (1) |
| 1270 | Music (game) | +0x190 | DDX_Check | RXMusic (1) |
| 1272 | Speech | +0x194 | DDX_Check | RXSpeech (1) |
| 1273 | Captions | +0x198 | DDX_Check | RXSubtitles (0) |

Message map 0x4587b0:

| Control | Handler | What |
|---|---|---|
| 1274 "Volume control" BN_CLICKED | 0x413627 OnVolumeControl | `ShellExecute(NULL, NULL, "sndvol32.exe", ...)` |
| 1271 "Sound effects" BN_CLICKED | 0x41363b OnSoundEffects | enables "Looping sounds" only while game sound effects are checked |
| 1272 "Speech" BN_CLICKED | 0x4136bf OnSpeech | enables "Captions" only while speech is checked |

## CKeyboardPage

- Base `CPropertyPage`, vtable 0x458350, IDD 140 "Keyboard", ctor 0x411800, dtor 0x411a2d, sdtor 0x411a11
- **sizeof = 0x58c** (last member CStatic at +0x550)
- Overrides: DoDataExchange 0x411ba3, GetMessageMap 0x411d2a, OnInitDialog 0x412246, OnOK 0x412230 (= `OnKeyboardBlock(current)` to store the shown block, then CPropertyPage::OnOK)
- Registry section "Controls" (57463), values `Kbd%iKey%i` (string 57469; block 1..4, key 1..10), value = virtual key code. The page edits one block at a time.

Members:

| Offset | Type | Meaning |
|---|---|---|
| +0x8c | CClonkApp* | app |
| +0x90 | CImageList | key icons, `Create(MAKEINTRESOURCE(0x6c) /*bitmap 108*/, 32, 0, RGB(255,0,255))` (shared bitmap with the game pad page) |
| +0x98 | int m_nBlock | block shown (1..4), ctor 1 |
| +0x9c | BYTE m_bNoSave | set while (re)loading: the next OnKeyboardBlock does not save the old block |
| +0xa0 | CButton | 1212 "Block 1" |
| +0xdc..+0x2f8 | CHotKeyCtrl[10] (stride 0x3c) | 1217, 1221, 1223, 1225, 1227, 1229, 1231, 1233, 1235, 1218 = Select left, Select, Select right, Throw, Up/Jump, Dig, Left, Down/Stop, Right, Menu = Key1..Key10 |
| +0x334..+0x550 | CStatic[10] | icon placeholders 1220, 1222, 1224, 1226, 1228, 1230, 1232, 1234, 1236, 1219 |

DDX: only `DDX_Control` for the controls above (1212 -> +0xa0; hotkeys; statics).

Message map 0x4582e8:

| Message / control | Handler | What |
|---|---|---|
| 1216 "Set to default" BN_CLICKED | 0x412305 OnSetToDefault | AfxMessageBox(57438 "restore default keys?", MB_OKCANCEL\|MB_ICONQUESTION); on OK `CClonkApp::SetDefaultKeys` (0x404460), reload block 1, CheckRadioButton(1212,1215,1212) |
| WM_PAINT | 0x41234c OnPaint | draws image i of the image list at the top-left of icon static i (helper 0x412e1e) |
| 1212..1215 BN_CLICKED (ON_COMMAND_RANGE) | 0x411d30 OnKeyboardBlock(UINT nID) | unless m_bNoSave: reads the 10 hotkeys (HKM_GETHOTKEY) and writes Kbd<old>Key1..10; m_nBlock = nID-1211; loads Kbd<new>Key1..10 into the hotkeys (HKM_SETHOTKEY, low byte) |

OnInitDialog: m_bNoSave=1; HKM_SETRULES(0xfe) on all hotkeys (no modifier combinations); BM_SETCHECK on "Block 1"; OnKeyboardBlock(1212).

Default keys (0x404460, written when "Set to default" or on first run): block 1 `Q W E A S D Z X C V`; block 2 numpad `7 8 9 4 5 6 1 2 3 0`; block 3 `I O P K L VK_OEM_3 , . - M` (German layout Ö , . -); block 4 `1 2 3 4 5 6 7 8 9 0`.

## CGamePadPage

- Base `CPropertyPage`, vtable 0x4585b0, IDD 142 "Game Pad", ctor 0x4125bb, dtor 0x412740, sdtor 0x412724
- **sizeof = 0x308**
- Overrides: DoDataExchange 0x412811, GetMessageMap 0x412987, OnInitDialog 0x41298d, OnOK 0x412bd1
- Registry section "Controls", values `Pad%iKey%i` (string 57470), always pad 1; value = joystick button number 1..10.

Members:

| Offset | Type | Meaning |
|---|---|---|
| +0x8c | CClonkApp* | app |
| +0x90 | CImageList | same icons as the keyboard page (bitmap 108, 32 px) |
| +0x98..+0x2b4 | CStatic[10] | icon placeholders 1220, 1222, ..., 1236, 1219 |
| +0x2f0 | int | Pad1Key1 Select left (default 1) |
| +0x2f4 | int | Pad1Key2 Select (2) |
| +0x2f8 | int | Pad1Key3 Select right (3) |
| +0x2fc | int | Pad1Key4 Throw (7) |
| +0x300 | int | Pad1Key6 Dig (8) |
| +0x304 | int | Pad1Key10 Menu (10) |

DDX: DDX_Control for the statics; `DDX_Text`(int) + `DDV_MinMaxInt(1,10)`: 1243 -> +0x2f0, 1245 -> +0x2f4, 1246 -> +0x2f8, 1247 -> +0x2fc, 1249 -> +0x300, 1244 -> +0x304.

OnInitDialog: reads the six values (defaults = the ctor values), UpdateData(FALSE), and sets the read-only edits 1248 (Up/Jump), 1250 (Left), 1251 (Down), 1252 (Right) to string 57452 "Game pad" (directions come from the pad axes). Keys 5,7,8,9 are not configurable.

Message map 0x458560:

| Message / control | Handler | What |
|---|---|---|
| WM_PAINT | 0x412d20 OnPaint | key icons as on the keyboard page (same helper 0x412e1e) |
| 1253 "Test" BN_CLICKED | 0x412e78 OnTest | busy-loops `StdGetJoyPos(0,&x,&y,&buttons)` until any button is pressed, then computes the lowest set bit (0x4241a0) and discards it: the button blocks the UI until a pad button is pressed and shows nothing |

## CProgramPage

- Base `CPropertyPage`, vtable 0x457ff8, IDD 138 "Program", ctor 0x4106d6, dtor 0x410905, sdtor 0x4108e9
- **sizeof = 0x290**
- Overrides: DoDataExchange 0x4109d6, GetMessageMap 0x410acb, OnInitDialog 0x410ad1, OnOK 0x410ec3
- Uses the plain MFC `CCheckListBox` (vtable 0x4580f0 is CCheckListBox's own vtable, emitted in the app module because its constructor is inline; there is no app subclass and GetMessageMap is MFC's 0x4484a8).

Members:

| Offset | Type | Meaning |
|---|---|---|
| +0x8c | CClonkApp* | app |
| +0x90 | BYTE m_bRestart | language or frontend font changed: OnOK shows CMessageDlg(57439 "...only after you restart Clonk 4") |
| +0x94 | CCheckListBox | 1263 "Show dialogs" |
| +0xd8 | CComboBox | 1237 Language |
| +0x114 | CButton | 1260 (game font "Load...") |
| +0x150 | CButton | 1210 (frontend font "&Load...") |
| +0x18c | CEdit | 1211 frontend font size |
| +0x1c8 | CEdit | 1261 game font size |
| +0x204 | CEdit | 1258 game font name |
| +0x240 | CEdit | 1208 frontend font name |
| +0x27c | CString | language combo text |
| +0x280 | CString | RXFontName (game; default string 57490 "MS Sans Serif") |
| +0x284 | CString | FEFontName (frontend; default 57489 "MS Sans Serif") |
| +0x288 | int | FEFontSize (8) |
| +0x28c | int | RXFontSize (10) |

DDX: DDX_Control 1263->+0x94, 1237->+0xd8, 1260->+0x114, 1210->+0x150, 1211->+0x18c, 1261->+0x1c8, 1258->+0x204, 1208->+0x240; DDX_CBString 1237->+0x27c; DDX_Text(CString) 1258->+0x280, 1208->+0x284; DDX_Text(int) 1211->+0x288, 1261->+0x28c.

OnInitDialog fills the check list: item 0 "Splash dialog" (57486, checked from app+0x1b4 IntroDlg), item 1 "Splash screen" (57521, app+0x1b8 SplashDlg), then the confirmation messages with item data = the message's string ID: 57482/57406 player deletion, 57480/57403 clonk retirement, 57483/57407 round deletion, 57481/57404 folder deletion, 57485/57409 start settings override, 57487/57421 low colour depth; each is checked if `ShowDlgs\<id>` (format "%i") != 0. Language combo: for i < app+0x140, `code[i] + " - " + name[i]` from two CStringArrays in the app (+0x124 codes, +0x138 names), CB_SELECTSTRING app+0x120 (current language).

OnOK writes, in section "General" (app+0x11c): Language = first 2 chars of the combo text, FEFontName, RXFontName, FEFontSize, RXFontSize; section "ShowDlgs" (57472): `<string id>` = check for items with item data, IntroDlg = item 0, SplashDlg = item 1; then the restart notice if m_bRestart.

Message map 0x457f60:

| Control | Handler | What |
|---|---|---|
| 1210 "&Load..." | 0x41111c OnFrontendFont | CFontDialog (CF_LIMITSIZE..., sizes 8..10) seeded with FEFontName/FEFontSize; on OK takes GetFaceName + size/10, UpdateData(FALSE), m_bRestart=1 |
| 1260 "Load..." | 0x411241 OnGameFont | same for the game font (sizes 6..16), no restart flag |
| 1259 "Default" | 0x411367 OnGameFontDefault | RXFontName = 57490, size 10, m_bRestart=1, UpdateData(FALSE) |
| 1209 "&Default" | 0x4113c8 OnFrontendFontDefault | FEFontName = 57489, size 8, m_bRestart=1, UpdateData(FALSE) |
| 1237 CBN_SELCHANGE | 0x41135f OnSelChangeLanguage | m_bRestart = 1 |

## CModePage

- Base `CPropertyPage`, vtable 0x458468, IDD 141 "Mode" (frontend complexity), ctor 0x412466, sdtor 0x4124b5 (shared with CGraphicsPage)
- **sizeof = 0x94**
- Overrides: DoDataExchange 0x4124d1, GetMessageMap 0x4124e9 (empty map 0x458448), OnInitDialog 0x4124ef, OnOK 0x412529
- Members: +0x8c CClonkApp*, +0x90 int m_nUserMode (ctor: app+0xc4)
- DDX: DDX_Radio 1242 (Beginner=0, Advanced=1, Pro=2; 1242, 1240, 1241 in tab order) -> +0x90
- OnInitDialog hides the "Pro" radio (1241) unless app+0xc0 >= 2 or the current UserMode >= 2.
- OnOK: "General"\UserMode = m_nUserMode; switching to Pro from a lower mode shows AfxMessageBox(57498 "professional mode ... at your own risk", MB_ICONEXCLAMATION); app+0xc4 = m_nUserMode.

## Shared engine code check (0x41c000-0x424400)

Lower-similarity matches from exe_engine_map.tsv, checked against decomp/Clonk.c4x:

| exe | engine | name | result |
|---|---|---|---|
| 0x41c780 | 0x41c0c0 | C4Id | same (operand order only) |
| 0x41ca90 | (0x41c490) | **C4IDList::SortByCategory** | not SortByValue: bubble-sorts by `Def->Category & 0x1f` (+0x560) instead of Value (+0x558); Planet has `C4IDList::SortByCategory`. Frontend only (called by CIDListBox::OnKeyDown) |
| 0x41de70 | 0x403640 | C4Group::Open | same; mother group `new C4Group` is 0x1d30 bytes (engine 0x1d38) |
| 0x41e2c0 | 0x403a90 | C4Group::AddEntry | same (control flow only) |
| 0x41e5e0 | 0x403df0 | C4Group::Close | same |
| 0x41ea80 | 0x404290 | C4Group::AppendEntry2StdFile | same |
| 0x41f3d0 | 0x404c20 | C4Group::ExtractEntry | same; member offsets 8 bytes lower; the engine has an extra ResetSearch |
| 0x41f6f0 | 0x404f40 | C4Group::OpenAsChild | same; the engine also calls SetStdOutput and ResetSearch |
| 0x41fbe0 | 0x405450 | C4Group::FindNextEntry | same except the engine's `if (iSize)` null check |
| 0x420a60 | 0x40e4f0 | C4DefList::Load | same |
| 0x421fb0 | 0x406990 | WildcardMatch | same |
| 0x423520 | 0x41e360 | C4MaterialMap::Load | same |
| 0x40e8ec | (0x4202d0) | - | false match: frontend code (hides and clears a CWnd* at CMainDlg+0x35e4) |

The frontend's C4Group is 8 bytes smaller than the engine's (0x1d30 vs 0x1d38): a slightly older C4Group was linked in.

Newly named (unmatched) functions: 0x41c680 RegisterFileClasses (9 x SetRegFileClass: Clonk4.Executable/Folder/Group/Scenario/Player/Definition/Object/Material/Binary), 0x424340 SetRegFileClass (Planet StdRegistry, without content type), 0x41cce0 C4NameList::Write, 0x41d080 C4Scenario::Save, 0x41d800 C4PlayerInfoCore::Save, 0x41d720 C4PlayerInfoCore::Default ("Neuling"), 0x41fc30 C4Group::Add (in-memory), 0x41f270 C4Group::Add(file, as) ("Adding %s as %s"), 0x420230 C4Group::Sort, 0x420190 SortRank, 0x420f80 C4RankSystem::Check ("Rank%03d"), 0x4241a0 joystick lowest-button helper.

