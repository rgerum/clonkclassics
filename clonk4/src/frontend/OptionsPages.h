/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The pages of the Options property sheet: Graphics, Sound, Keyboard,
   Game Pad, Program and Mode

   4.07: every page keeps AfxGetApp() in m_pApp (+0x8c), reads its values
   in the constructor or OnInitDialog and writes them in OnOK, which the
   sheet calls for every page that was activated when the user presses OK.
   Nothing is written on Cancel. The registry sections are string
   resources: "General" (theApp.m_strSection), "Graphics" 57465, "Sound"
   57473, "Controls" 57463, "ShowDlgs" 57472. The RX* values are the
   engine's (Clonk.c4x reads the same keys), the FE* values the frontend's. */

#pragma once

#include "stdafx.h"
#include "resource.h"

class CClonkApp;

//------------------------------------ CProgramPage ------------------------------------

// 4.07: vtable 0x457ff8, IDD 138 "Program", sizeof 0x290. Language, the
// frontend and game fonts, and the "Show dialogs" check list (intro,
// splash screen and the confirmation messages of CMessageDlg).
class CProgramPage : public CPropertyPage
  {
  public:
    CProgramPage(); // 4.07: 0x4106d6
    ~CProgramPage(); // 4.07: 0x410905 (scalar deleting 0x4108e9)

  public:
    CClonkApp* m_pApp;          // +0x8c
    BYTE m_bRestart;            // +0x90 the language or the frontend font changed: OnOK shows CMessageDlg 57439
    //{{AFX_DATA(CProgramPage)
    enum { IDD = IDD_PROGRAM };
    // 4.07: the plain MFC CCheckListBox; its vtable 0x4580f0 and scalar deleting
    // destructor 0x411445 were emitted in the app because the ctor is inline
    // (its empty DoDataExchange/Dump slots are folded into 0x401670).
    CCheckListBox m_lstShowDialogs; // +0x94  1263 "Show dialogs"
    CComboBox m_cmbLanguage;        // +0xd8  1237
    CButton m_btnGameFont;          // +0x114 1260 "Load..." (game font)
    CButton m_btnFrontendFont;      // +0x150 1210 "&Load..." (frontend font)
    CEdit m_edtFrontendFontSize;    // +0x18c 1211
    CEdit m_edtGameFontSize;        // +0x1c8 1261
    CEdit m_edtGameFontName;        // +0x204 1258
    CEdit m_edtFrontendFontName;    // +0x240 1208
    CString m_strLanguage;          // +0x27c 1237 DDX_CBString: "<code> - <name>"
    CString m_strGameFontName;      // +0x280 1258 RXFontName (default 57490 "MS Sans Serif")
    CString m_strFrontendFontName;  // +0x284 1208 FEFontName (default 57489 "MS Sans Serif")
    int m_iFrontendFontSize;        // +0x288 1211 FEFontSize (8)
    int m_iGameFontSize;            // +0x28c 1261 RXFontSize (10)
    //}}AFX_DATA

    //{{AFX_VIRTUAL(CProgramPage)
  public:
    virtual void OnOK(); // 4.07: 0x410ec3
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x4109d6
    //}}AFX_VIRTUAL

  protected:
    //{{AFX_MSG(CProgramPage)
    virtual BOOL OnInitDialog(); // 4.07: 0x410ad1
    // 4.07: 0x41111c BN_CLICKED 1210: CFontDialog seeded with the frontend
    // font, sizes 8..10 (CF_LIMITSIZE); GetFaceName (inline, emitted at
    // 0x411466) and size/10; UpdateData(FALSE), m_bRestart=1
    afx_msg void OnFrontendFont();
    afx_msg void OnGameFont(); // 4.07: 0x411241 BN_CLICKED 1260: the same for the game font, sizes 6..16, no restart
    afx_msg void OnSelChangeLanguage(); // 4.07: 0x41135f CBN_SELCHANGE 1237: m_bRestart=1
    afx_msg void OnGameFontDefault(); // 4.07: 0x411367 BN_CLICKED 1259
    afx_msg void OnFrontendFontDefault(); // 4.07: 0x4113c8 BN_CLICKED 1209
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x457f60, GetMessageMap 0x410acb
  };

//------------------------------------ CGraphicsPage -----------------------------------

// 4.07: vtable 0x4581f0, IDD 139 "Graphics", sizeof 0xb8. The engine's
// graphics settings (registry section "Graphics" 57465). No destructor of
// its own: the scalar deleting destructor 0x4124b5 (folded with
// CModePage's) only calls ~CPropertyPage.
class CGraphicsPage : public CPropertyPage
  {
  public:
    // 4.07: 0x411484 reads Resolution (1), Smoke (1), LargeSkydefs (1),
    // MergeSplitscreens (0), TrackProjectiles (1), ColorAnimation (1),
    // ShowBaseCommandOptions (1), AnnounceDeath (1), AnnounceNoEntry (1),
    // AnnounceStuck (1)
    CGraphicsPage();

  public:
    CClonkApp* m_pApp;           // +0x8c
    //{{AFX_DATA(CGraphicsPage)
    enum { IDD = IDD_GRAPHICS };
    int m_iResolution;           // +0x90 1254 radio (320x200 / 640x480 / 800x600 / 1024x768)
    int m_iSmoke;                // +0x94 1264 radio (on / automatic / off)
    BOOL m_bLargeSkydefs;        // +0x98 1238
    BOOL m_bMergeSplitscreens;   // +0x9c 1239
    BOOL m_bTrackProjectiles;    // +0xa0 1275
    BOOL m_bColorAnimation;      // +0xa4 1207
    BOOL m_bShowBaseCommands;    // +0xa8 1262 ShowBaseCommandOptions
    BOOL m_bAnnounceDeath;       // +0xac 1204
    BOOL m_bAnnounceNoEntry;     // +0xb0 1205
    BOOL m_bAnnounceStuck;       // +0xb4 1206
    //}}AFX_DATA

    //{{AFX_VIRTUAL(CGraphicsPage)
  public:
    virtual void OnOK(); // 4.07: 0x4116c4 writes the ten values to "Graphics"
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x4115f4
    //}}AFX_VIRTUAL

  protected:
    //{{AFX_MSG(CGraphicsPage)
    virtual BOOL OnInitDialog(); // 4.07: 0x4116bb (only CPropertyPage::OnInitDialog)
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4581d0 (empty), GetMessageMap 0x4116b5
  };

//------------------------------------ CKeyboardPage -----------------------------------

// 4.07: vtable 0x458350, IDD 140 "Keyboard", sizeof 0x58c. Edits one of the
// four keyboard blocks at a time: Controls\Kbd<block>Key<1..10> (format
// string 57469), virtual key codes. Key order: Select left, Select, Select
// right, Throw, Up/Jump, Dig, Left, Down/Stop, Right, Menu.
class CKeyboardPage : public CPropertyPage
  {
  public:
    CKeyboardPage(); // 4.07: 0x411800 (image list from bitmap 108, 32 px, mask magenta; m_nBlock=1)
    ~CKeyboardPage(); // 4.07: 0x411a2d (scalar deleting 0x411a11)

  public:
    CClonkApp* m_pApp;           // +0x8c
    CImageList m_imlKeys;        // +0x90 key icons (bitmap 108, shared with CGamePadPage)
    int m_nBlock;                // +0x98 block shown, 1..4
    BYTE m_bNoSave;              // +0x9c set while (re)loading: the next OnKeyboardBlock does not save the old block
    //{{AFX_DATA(CKeyboardPage)
    enum { IDD = IDD_KEYBOARD };
    CButton m_btnBlock1;         // +0xa0 1212 "Block 1"
    // +0xdc..+0x2f8 (stride 0x3c): 1217, 1221, 1223, 1225, 1227, 1229, 1231,
    // 1233, 1235, 1218 = Key1..Key10
    CHotKeyCtrl m_hkKey[10];
    // +0x334..+0x550: icon placeholders 1220, 1222, 1224, 1226, 1228, 1230,
    // 1232, 1234, 1236, 1219
    CStatic m_stcIcon[10];
    //}}AFX_DATA

    //{{AFX_VIRTUAL(CKeyboardPage)
  public:
    virtual void OnOK(); // 4.07: 0x412230 OnKeyboardBlock(1211+m_nBlock) to store the shown block, then CPropertyPage::OnOK
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x411ba3 (DDX_Control only)
    //}}AFX_VIRTUAL

  public:
    // 4.07: 0x412e1e ImageList_Draw(m_imlKeys, nImage) at the top-left of
    // pStatic in this page's client coordinates (ILD_TRANSPARENT). The same
    // code serves CGamePadPage::DrawControlIcon (identical-code folded).
    void DrawControlIcon(CDC* pDC, CWnd* pStatic, int nImage);

  protected:
    //{{AFX_MSG(CKeyboardPage)
    virtual BOOL OnInitDialog(); // 4.07: 0x412246 m_bNoSave=1, HKM_SETRULES(0xfe), check "Block 1", OnKeyboardBlock(1212)
    // 4.07: 0x411d30 ON_COMMAND_RANGE 1212..1215: unless m_bNoSave, writes the
    // 10 hotkeys (HKM_GETHOTKEY) to Kbd<m_nBlock>Key*; m_nBlock = nID-1211;
    // loads the new block's keys (HKM_SETHOTKEY, low byte); m_bNoSave=0
    afx_msg void OnKeyboardBlock(UINT nID);
    // 4.07: 0x412305 BN_CLICKED 1216: AfxMessageBox(57438, MB_OKCANCEL|
    // MB_ICONQUESTION); on IDOK CClonkApp::SetDefaultKeys, m_bNoSave=1,
    // OnKeyboardBlock(1212), CheckRadioButton(1212, 1215, 1212)
    afx_msg void OnSetToDefault();
    afx_msg void OnPaint(); // 4.07: 0x41234c DrawControlIcon for the ten icon statics
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4582e8, GetMessageMap 0x411d2a
  };

//-------------------------------------- CModePage -------------------------------------

// 4.07: vtable 0x458468, IDD 141 "Mode", sizeof 0x94: the frontend
// complexity (Beginner 0, Advanced 1, Pro 2; theApp.m_iUserMode, app+0xc4).
// No destructor of its own (scalar deleting destructor 0x4124b5, shared
// with CGraphicsPage).
class CModePage : public CPropertyPage
  {
  public:
    CModePage(); // 4.07: 0x412466 m_nUserMode = app+0xc4

  public:
    CClonkApp* m_pApp;           // +0x8c
    //{{AFX_DATA(CModePage)
    enum { IDD = IDD_MODE };
    int m_nUserMode;             // +0x90 1242 radio (1242 Beginner, 1240 Advanced, 1241 Pro in tab order)
    //}}AFX_DATA

    //{{AFX_VIRTUAL(CModePage)
  public:
    // 4.07: 0x412529 General\UserMode = m_nUserMode; AfxMessageBox(57498,
    // MB_ICONEXCLAMATION) when switching to Pro from a lower mode; app+0xc4
    virtual void OnOK();
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x4124d1
    //}}AFX_VIRTUAL

  protected:
    //{{AFX_MSG(CModePage)
    virtual BOOL OnInitDialog(); // 4.07: 0x4124ef hides "Pro" (1241) unless app+0xc0 >= 2 or the mode is already Pro
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x458448 (empty), GetMessageMap 0x4124e9
  };

//------------------------------------ CGamePadPage ------------------------------------

// 4.07: vtable 0x4585b0, IDD 142 "Game Pad", sizeof 0x308. The buttons of
// pad 1 for keys 1, 2, 3, 4, 6 and 10 (Controls\Pad1Key%i, format string
// 57470, button numbers 1..10); the directions come from the pad axes.
// Same layout as CKeyboardPage up to the image list.
class CGamePadPage : public CPropertyPage
  {
  public:
    CGamePadPage(); // 4.07: 0x4125bb (image list from bitmap 108, 32 px; defaults 1,2,3,7,8,10)
    ~CGamePadPage(); // 4.07: 0x412740 (scalar deleting 0x412724)

  public:
    CClonkApp* m_pApp;           // +0x8c
    CImageList m_imlKeys;        // +0x90 the keyboard page's icons (bitmap 108)
    //{{AFX_DATA(CGamePadPage)
    enum { IDD = IDD_GAMEPAD };
    // +0x98..+0x2b4: icon placeholders 1220, 1222, ..., 1236, 1219
    CStatic m_stcIcon[10];
    int m_iSelectLeft;           // +0x2f0 1243 Pad1Key1 (1)
    int m_iSelect;               // +0x2f4 1245 Pad1Key2 (2)
    int m_iSelectRight;          // +0x2f8 1246 Pad1Key3 (3)
    int m_iThrow;                // +0x2fc 1247 Pad1Key4 (7)
    int m_iDig;                  // +0x300 1249 Pad1Key6 (8)
    int m_iMenu;                 // +0x304 1244 Pad1Key10 (10)
    //}}AFX_DATA

    //{{AFX_VIRTUAL(CGamePadPage)
  public:
    virtual void OnOK(); // 4.07: 0x412bd1 writes Pad1Key1,2,3,4,6,10
  protected:
    // 4.07: 0x412811 DDX_Control for the statics; DDX_Text(int) and
    // DDV_MinMaxInt(1, 10) for the six edits
    virtual void DoDataExchange(CDataExchange* pDX);
    //}}AFX_VIRTUAL

  public:
    // 4.07: 0x412e1e CKeyboardPage::DrawControlIcon (identical-code folded:
    // the same body, m_imlKeys at +0x90 in both pages)
    void DrawControlIcon(CDC* pDC, CWnd* pStatic, int nImage);

  protected:
    //{{AFX_MSG(CGamePadPage)
    // 4.07: 0x41298d reads the six values, UpdateData(FALSE), and fills the
    // read-only edits 1248/1250/1251/1252 (directions) with 57452 "Game pad"
    virtual BOOL OnInitDialog();
    afx_msg void OnPaint(); // 4.07: 0x412d20 DrawControlIcon for the ten icon statics
    // 4.07: 0x412e78 BN_CLICKED 1253 "Test": busy-loops StdGetJoyPos(0, ...)
    // until a button is down, then GetJoyButtonIndex and discards the result
    // (4.07 bug: the test blocks the UI and shows nothing)
    afx_msg void OnTest();
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x458560, GetMessageMap 0x412987
  };

//------------------------------------- CSoundPage -------------------------------------

// 4.07: vtable 0x458818, IDD 143 "Sound", sizeof 0x19c. The frontend values
// live in the app (app+0x1c0 FEMusic, app+0x1c4 FESamples); the RX* values
// are read in the constructor from "Sound" (57473).
class CSoundPage : public CPropertyPage
  {
  public:
    CSoundPage(); // 4.07: 0x413216
    ~CSoundPage(); // 4.07: 0x412fd0 (scalar deleting 0x41336b)

  public:
    CClonkApp* m_pApp;           // +0x8c
    //{{AFX_DATA(CSoundPage)
    enum { IDD = IDD_SOUND };
    CButton m_chkSpeech;         // +0x90  1272
    CButton m_chkSoundEffects;   // +0xcc  1271 (game)
    CButton m_chkSoundLoops;     // +0x108 1269
    CButton m_chkCaptions;       // +0x144 1273
    BOOL m_bFEMusic;             // +0x180 1267 FEMusic (app+0x1c0)
    BOOL m_bFESamples;           // +0x184 1268 FESamples (app+0x1c4)
    BOOL m_bRXSoundLoops;        // +0x188 1269 RXSoundLoops (1)
    BOOL m_bRXSound;             // +0x18c 1271 RXSound (1)
    BOOL m_bRXMusic;             // +0x190 1270 RXMusic (1)
    BOOL m_bRXSpeech;            // +0x194 1272 RXSpeech (1)
    BOOL m_bRXSubtitles;         // +0x198 1273 RXSubtitles (0)
    //}}AFX_DATA

    //{{AFX_VIRTUAL(CSoundPage)
  public:
    virtual void OnOK(); // 4.07: 0x41345e app+0x1c0/+0x1c4, then the seven values to "Sound"
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x413387
    //}}AFX_VIRTUAL

  protected:
    //{{AFX_MSG(CSoundPage)
    // 4.07: 0x413627 BN_CLICKED 1274: ShellExecute(NULL, NULL, "sndvol32.exe", ...).
    // Port: there is no Windows volume control (see docs/frontend/PORT.md).
    afx_msg void OnVolumeControl();
    afx_msg void OnSoundEffects(); // 4.07: 0x41363b BN_CLICKED 1271: enables "Looping sounds" (1269) while checked
    afx_msg void OnSpeech(); // 4.07: 0x4136bf BN_CLICKED 1272: enables "Captions" (1273) while checked
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4587b0, GetMessageMap 0x413458
  };
