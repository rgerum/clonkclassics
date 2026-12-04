/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The pages of the Options property sheet: Program, Graphics, Keyboard,
   Mode, Game Pad and Sound (OptionsPages.h) */

#include "stdafx.h"
#include "OptionsPages.h"
#include "ClonkApp.h"
#include "MessageDlg.h"
#include "FrontendUtil.h"
#include "FrontendEngine.h"

#include <StdJoystick.h>

#include <SDL.h>

//------------------------------------ CProgramPage ------------------------------------

// 4.07: 0x4106d6
CProgramPage::CProgramPage() : CPropertyPage(CProgramPage::IDD)
  {
  m_pApp = (CClonkApp*) AfxGetApp();
  m_bRestart = 0;
  m_strGameFontName = m_pApp->GetProfileString(m_pApp->m_strSection, "RXFontName", LoadResString(IDS_DEFAULT_RXFONT));
  m_strFrontendFontName = m_pApp->GetProfileString(m_pApp->m_strSection, "FEFontName", LoadResString(IDS_DEFAULT_FEFONT));
  m_iFrontendFontSize = m_pApp->GetProfileInt(m_pApp->m_strSection, "FEFontSize", 8);
  m_iGameFontSize = m_pApp->GetProfileInt(m_pApp->m_strSection, "RXFontSize", 10);
  }

// 4.07: 0x410905
CProgramPage::~CProgramPage()
  {
  }

// 4.07: 0x4109d6
void CProgramPage::DoDataExchange(CDataExchange* pDX)
  {
  DDX_Control(pDX, IDC_PROGRAM_SHOWDLGS, m_lstShowDialogs);
  DDX_Control(pDX, IDC_PROGRAM_LANGUAGE, m_cmbLanguage);
  DDX_Control(pDX, IDC_PROGRAM_RXFONTLOAD, m_btnGameFont);
  DDX_Control(pDX, IDC_PROGRAM_FEFONTLOAD, m_btnFrontendFont);
  DDX_Control(pDX, IDC_PROGRAM_FEFONTSIZE, m_edtFrontendFontSize);
  DDX_Control(pDX, IDC_PROGRAM_RXFONTSIZE, m_edtGameFontSize);
  DDX_Control(pDX, IDC_PROGRAM_RXFONTNAME, m_edtGameFontName);
  DDX_Control(pDX, IDC_PROGRAM_FEFONTNAME, m_edtFrontendFontName);
  DDX_CBString(pDX, IDC_PROGRAM_LANGUAGE, m_strLanguage);
  DDX_Text(pDX, IDC_PROGRAM_RXFONTNAME, m_strGameFontName);
  DDX_Text(pDX, IDC_PROGRAM_FEFONTNAME, m_strFrontendFontName);
  DDX_Text(pDX, IDC_PROGRAM_FEFONTSIZE, m_iFrontendFontSize);
  DDX_Text(pDX, IDC_PROGRAM_RXFONTSIZE, m_iGameFontSize);
  }

BEGIN_MESSAGE_MAP(CProgramPage, CPropertyPage)
  //{{AFX_MSG_MAP(CProgramPage)
  ON_BN_CLICKED(IDC_PROGRAM_FEFONTLOAD, OnFrontendFont)
  ON_BN_CLICKED(IDC_PROGRAM_RXFONTLOAD, OnGameFont)
  ON_BN_CLICKED(IDC_PROGRAM_RXFONTDEFAULT, OnGameFontDefault)
  ON_BN_CLICKED(IDC_PROGRAM_FEFONTDEFAULT, OnFrontendFontDefault)
  ON_CBN_SELCHANGE(IDC_PROGRAM_LANGUAGE, OnSelChangeLanguage)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x410ad1
BOOL CProgramPage::OnInitDialog()
  {
  CPropertyPage::OnInitDialog();

  // The dialogs: splash dialog and splash screen, then the confirmation
  // messages with their text id as item data
  m_lstShowDialogs.AddString(LoadResString(IDS_SHOWDLG_INTRO));
  m_lstShowDialogs.SetItemData(0, 0);
  m_lstShowDialogs.AddString(LoadResString(IDS_SHOWDLG_SPLASH));
  m_lstShowDialogs.SetItemData(1, 0);
  m_lstShowDialogs.AddString(LoadResString(IDS_SHOWDLG_DELETEPLAYER));
  m_lstShowDialogs.SetItemData(2, IDS_MSG_DELETEPLAYER);
  m_lstShowDialogs.AddString(LoadResString(IDS_SHOWDLG_RETIRECLONKS));
  m_lstShowDialogs.SetItemData(3, IDS_MSG_RETIRECLONKS);
  m_lstShowDialogs.AddString(LoadResString(IDS_SHOWDLG_DELETEROUND));
  m_lstShowDialogs.SetItemData(4, IDS_MSG_DELETESCENARIO);
  m_lstShowDialogs.AddString(LoadResString(IDS_SHOWDLG_DELETEFOLDER));
  m_lstShowDialogs.SetItemData(5, IDS_MSG_DELETEFOLDER);
  m_lstShowDialogs.AddString(LoadResString(IDS_SHOWDLG_SETTINGSALLPLAYERS));
  m_lstShowDialogs.SetItemData(6, IDS_MSG_SETTINGSALLPLAYERS);
  m_lstShowDialogs.AddString(LoadResString(IDS_SHOWDLG_LOWCOLORDEPTH));
  m_lstShowDialogs.SetItemData(7, IDS_MSG_LOWCOLORDEPTH);

  // Checks of the messages
  CString strEntry;
  for (int iItem = 0; iItem < m_lstShowDialogs.GetCount(); iItem++)
    {
    int iTextID = (int) m_lstShowDialogs.GetItemData(iItem);
    if (iTextID > 0)
      {
      strEntry.Format("%i", iTextID);
      if (m_pApp->GetProfileInt("ShowDlgs", strEntry, 1))
        m_lstShowDialogs.SetCheck(iItem, 1);
      }
    }
  if (m_pApp->m_bShowIntro) m_lstShowDialogs.SetCheck(0, 1);
  if (m_pApp->m_bShowSplash) m_lstShowDialogs.SetCheck(1, 1);

  // Languages: "<code>: <name>"
  for (int iLang = 0; iLang < m_pApp->m_astrLangNames.GetSize(); iLang++)
    {
    CString strLanguage;
    strLanguage = m_pApp->m_astrLangCodes[iLang] + ": " + m_pApp->m_astrLangNames[iLang];
    m_cmbLanguage.AddString(strLanguage);
    }
  m_cmbLanguage.SelectString(0, m_pApp->m_strLanguage);

  return TRUE;
  }

// 4.07: 0x410ec3
void CProgramPage::OnOK()
  {
  m_pApp->WriteProfileString(m_pApp->m_strSection, "Language", m_strLanguage.Left(2));
  m_pApp->WriteProfileString(m_pApp->m_strSection, "FEFontName", m_strFrontendFontName);
  m_pApp->WriteProfileString(m_pApp->m_strSection, "RXFontName", m_strGameFontName);
  m_pApp->WriteProfileInt(m_pApp->m_strSection, "FEFontSize", m_iFrontendFontSize);
  m_pApp->WriteProfileInt(m_pApp->m_strSection, "RXFontSize", m_iGameFontSize);

  // The messages
  CString strEntry;
  for (int iItem = 0; iItem < m_lstShowDialogs.GetCount(); iItem++)
    {
    int iTextID = (int) m_lstShowDialogs.GetItemData(iItem);
    if (iTextID > 0)
      {
      strEntry.Format("%i", iTextID);
      m_pApp->WriteProfileInt(LoadResString(IDS_SECTION_SHOWDLGS), strEntry, m_lstShowDialogs.GetCheck(iItem));
      }
    }
  // Splash dialog and screen
  m_pApp->WriteProfileInt(LoadResString(IDS_SECTION_SHOWDLGS), "IntroDlg", m_lstShowDialogs.GetCheck(0));
  m_pApp->WriteProfileInt(LoadResString(IDS_SECTION_SHOWDLGS), "SplashDlg", m_lstShowDialogs.GetCheck(1));

  // Language or frontend font changed: restart notice
  if (m_bRestart)
    {
    CMessageDlg dlgMessage(IDS_MSG_RESTARTNEEDED);
    dlgMessage.DoModal();
    }

  CPropertyPage::OnOK();
  }

// 4.07: 0x41111c
void CProgramPage::OnFrontendFont()
  {
  LOGFONT lf;
  memset(&lf, 0, sizeof(LOGFONT));
  lstrcpy(lf.lfFaceName, m_strFrontendFontName);
  HDC hDC = ::GetDC(NULL);
  lf.lfHeight = -MulDiv(m_iFrontendFontSize, GetDeviceCaps(hDC, LOGPIXELSY), 72);
  ::ReleaseDC(NULL, hDC);
  CFontDialog dlgFont(NULL, CF_EFFECTS|CF_SCREENFONTS);
  dlgFont.m_cf.Flags ^= CF_EFFECTS;
  // CF_SCREENFONTS|CF_INITTOLOGFONTSTRUCT|CF_NOVECTORFONTS|CF_NOSIMULATIONS|
  // CF_LIMITSIZE|CF_FORCEFONTEXIST|CF_NOSCRIPTSEL|CF_NOVERTFONTS
  dlgFont.m_cf.Flags |= 0x1813841;
  dlgFont.m_cf.lpLogFont = &lf;
  dlgFont.m_cf.nSizeMin = 8;
  dlgFont.m_cf.nSizeMax = 10;
  if (dlgFont.DoModal() == IDOK)
    {
    m_strFrontendFontName = dlgFont.GetFaceName();
    m_iFrontendFontSize = dlgFont.m_cf.iPointSize / 10;
    UpdateData(FALSE);
    m_bRestart = 1;
    }
  }

// 4.07: 0x411241
void CProgramPage::OnGameFont()
  {
  LOGFONT lf;
  memset(&lf, 0, sizeof(LOGFONT));
  lstrcpy(lf.lfFaceName, m_strGameFontName);
  HDC hDC = ::GetDC(NULL);
  lf.lfHeight = -MulDiv(m_iGameFontSize, GetDeviceCaps(hDC, LOGPIXELSY), 72);
  ::ReleaseDC(NULL, hDC);
  CFontDialog dlgFont(NULL, CF_EFFECTS|CF_SCREENFONTS);
  dlgFont.m_cf.Flags ^= CF_EFFECTS;
  dlgFont.m_cf.Flags |= 0x1813841;
  dlgFont.m_cf.lpLogFont = &lf;
  dlgFont.m_cf.nSizeMin = 6;
  dlgFont.m_cf.nSizeMax = 16;
  if (dlgFont.DoModal() == IDOK)
    {
    m_strGameFontName = dlgFont.GetFaceName();
    m_iGameFontSize = dlgFont.m_cf.iPointSize / 10;
    UpdateData(FALSE);
    }
  }

// 4.07: 0x41135f
void CProgramPage::OnSelChangeLanguage()
  {
  m_bRestart = 1;
  }

// 4.07: 0x411367
void CProgramPage::OnGameFontDefault()
  {
  m_strGameFontName = LoadResString(IDS_DEFAULT_RXFONT);
  m_iGameFontSize = 10;
  m_bRestart = 1;
  UpdateData(FALSE);
  }

// 4.07: 0x4113c8
void CProgramPage::OnFrontendFontDefault()
  {
  m_strFrontendFontName = LoadResString(IDS_DEFAULT_FEFONT);
  m_iFrontendFontSize = 8;
  m_bRestart = 1;
  UpdateData(FALSE);
  }

//------------------------------------ CGraphicsPage -----------------------------------

// 4.07: 0x411484
CGraphicsPage::CGraphicsPage() : CPropertyPage(CGraphicsPage::IDD)
  {
  m_pApp = (CClonkApp*) AfxGetApp();
  CString strSection = LoadResString(IDS_SECTION_GRAPHICS);
  m_iResolution = m_pApp->GetProfileInt(strSection, "Resolution", 1);
  m_iSmoke = m_pApp->GetProfileInt(strSection, "Smoke", 1);
  m_bLargeSkydefs = m_pApp->GetProfileInt(strSection, "LargeSkydefs", 1);
  m_bMergeSplitscreens = m_pApp->GetProfileInt(strSection, "MergeSplitscreens", 0);
  m_bTrackProjectiles = m_pApp->GetProfileInt(strSection, "TrackProjectiles", 1);
  m_bColorAnimation = m_pApp->GetProfileInt(strSection, "ColorAnimation", 1);
  m_bShowBaseCommands = m_pApp->GetProfileInt(strSection, "ShowBaseCommandOptions", 1);
  m_bAnnounceDeath = m_pApp->GetProfileInt(strSection, "AnnounceDeath", 1);
  m_bAnnounceNoEntry = m_pApp->GetProfileInt(strSection, "AnnounceNoEntry", 1);
  m_bAnnounceStuck = m_pApp->GetProfileInt(strSection, "AnnounceStuck", 1);
  }

// 4.07: 0x4115f4
void CGraphicsPage::DoDataExchange(CDataExchange* pDX)
  {
  DDX_Radio(pDX, IDC_GRAPHICS_RES320, m_iResolution);
  DDX_Radio(pDX, IDC_GRAPHICS_SMOKEON, m_iSmoke);
  DDX_Check(pDX, IDC_GRAPHICS_LARGESKYDEFS, m_bLargeSkydefs);
  DDX_Check(pDX, IDC_GRAPHICS_MERGESPLITSCREENS, m_bMergeSplitscreens);
  DDX_Check(pDX, IDC_GRAPHICS_TRACKPROJECTILES, m_bTrackProjectiles);
  DDX_Check(pDX, IDC_GRAPHICS_COLORANIMATION, m_bColorAnimation);
  DDX_Check(pDX, IDC_GRAPHICS_BASECOMMANDS, m_bShowBaseCommands);
  DDX_Check(pDX, IDC_GRAPHICS_ANNOUNCEDEATH, m_bAnnounceDeath);
  DDX_Check(pDX, IDC_GRAPHICS_ANNOUNCENOENTRY, m_bAnnounceNoEntry);
  DDX_Check(pDX, IDC_GRAPHICS_ANNOUNCESTUCK, m_bAnnounceStuck);
  }

BEGIN_MESSAGE_MAP(CGraphicsPage, CPropertyPage)
  //{{AFX_MSG_MAP(CGraphicsPage)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x4116bb
BOOL CGraphicsPage::OnInitDialog()
  {
  return CPropertyPage::OnInitDialog();
  }

// 4.07: 0x4116c4
void CGraphicsPage::OnOK()
  {
  CString strSection = LoadResString(IDS_SECTION_GRAPHICS);
  m_pApp->WriteProfileInt(strSection, "AnnounceDeath", m_bAnnounceDeath);
  m_pApp->WriteProfileInt(strSection, "AnnounceStuck", m_bAnnounceStuck);
  m_pApp->WriteProfileInt(strSection, "AnnounceNoEntry", m_bAnnounceNoEntry);
  m_pApp->WriteProfileInt(strSection, "Smoke", m_iSmoke);
  m_pApp->WriteProfileInt(strSection, "Resolution", m_iResolution);
  m_pApp->WriteProfileInt(strSection, "LargeSkydefs", m_bLargeSkydefs);
  m_pApp->WriteProfileInt(strSection, "TrackProjectiles", m_bTrackProjectiles);
  m_pApp->WriteProfileInt(strSection, "MergeSplitscreens", m_bMergeSplitscreens);
  m_pApp->WriteProfileInt(strSection, "ColorAnimation", m_bColorAnimation);
  m_pApp->WriteProfileInt(strSection, "ShowBaseCommandOptions", m_bShowBaseCommands);
  CPropertyPage::OnOK();
  }

//------------------------------------ CKeyboardPage -----------------------------------

// 4.07: 0x411800
CKeyboardPage::CKeyboardPage() : CPropertyPage(CKeyboardPage::IDD)
  {
  m_pApp = (CClonkApp*) AfxGetApp();
  m_nBlock = 1;
  m_imlKeys.Create(MAKEINTRESOURCE(IDB_KEYICONS), 32, 0, RGB(255,0,255));
  }

// 4.07: 0x411a2d
CKeyboardPage::~CKeyboardPage()
  {
  }

// 4.07: 0x411ba3
void CKeyboardPage::DoDataExchange(CDataExchange* pDX)
  {
  DDX_Control(pDX, IDC_KEYBOARD_BLOCK1, m_btnBlock1);
  DDX_Control(pDX, IDC_KEY1, m_hkKey[0]);
  DDX_Control(pDX, IDC_KEY2, m_hkKey[1]);
  DDX_Control(pDX, IDC_KEY3, m_hkKey[2]);
  DDX_Control(pDX, IDC_KEY4, m_hkKey[3]);
  DDX_Control(pDX, IDC_KEY5, m_hkKey[4]);
  DDX_Control(pDX, IDC_KEY6, m_hkKey[5]);
  DDX_Control(pDX, IDC_KEY7, m_hkKey[6]);
  DDX_Control(pDX, IDC_KEY8, m_hkKey[7]);
  DDX_Control(pDX, IDC_KEY9, m_hkKey[8]);
  DDX_Control(pDX, IDC_KEY10, m_hkKey[9]);
  DDX_Control(pDX, IDC_KEYICON1, m_stcIcon[0]);
  DDX_Control(pDX, IDC_KEYICON2, m_stcIcon[1]);
  DDX_Control(pDX, IDC_KEYICON3, m_stcIcon[2]);
  DDX_Control(pDX, IDC_KEYICON4, m_stcIcon[3]);
  DDX_Control(pDX, IDC_KEYICON5, m_stcIcon[4]);
  DDX_Control(pDX, IDC_KEYICON6, m_stcIcon[5]);
  DDX_Control(pDX, IDC_KEYICON7, m_stcIcon[6]);
  DDX_Control(pDX, IDC_KEYICON8, m_stcIcon[7]);
  DDX_Control(pDX, IDC_KEYICON9, m_stcIcon[8]);
  DDX_Control(pDX, IDC_KEYICON10, m_stcIcon[9]);
  }

BEGIN_MESSAGE_MAP(CKeyboardPage, CPropertyPage)
  //{{AFX_MSG_MAP(CKeyboardPage)
  ON_BN_CLICKED(IDC_KEYBOARD_DEFAULT, OnSetToDefault)
  ON_WM_PAINT()
  //}}AFX_MSG_MAP
  ON_COMMAND_RANGE(IDC_KEYBOARD_BLOCK1, IDC_KEYBOARD_BLOCK4, OnKeyboardBlock)
END_MESSAGE_MAP()

// 4.07: 0x411d30
void CKeyboardPage::OnKeyboardBlock(UINT nID)
  {
  CString strEntry;
  CString strSection = LoadResString(IDS_SECTION_CONTROLS);
  int iKey;
  // Store the keys of the block shown
  if (!m_bNoSave)
    for (iKey = 0; iKey < 10; iKey++)
      {
      strEntry.Format(IDS_ENTRY_KBDKEY, m_nBlock, iKey+1);
      m_pApp->WriteProfileInt(strSection, strEntry, (int) m_hkKey[iKey].GetHotKey());
      }
  // Show the new block
  m_bNoSave = 0;
  m_nBlock = nID - (IDC_KEYBOARD_BLOCK1-1);
  for (iKey = 0; iKey < 10; iKey++)
    {
    strEntry.Format(IDS_ENTRY_KBDKEY, m_nBlock, iKey+1);
    m_hkKey[iKey].SendMessage(HKM_SETHOTKEY, m_pApp->GetProfileInt(strSection, strEntry, 0) & 0xff, 0);
    }
  }

// 4.07: 0x412230
// (stores the block shown, then shows block 1 again)
void CKeyboardPage::OnOK()
  {
  OnKeyboardBlock(IDC_KEYBOARD_BLOCK1);
  CPropertyPage::OnOK();
  }

// 4.07: 0x412246
BOOL CKeyboardPage::OnInitDialog()
  {
  CPropertyPage::OnInitDialog();
  m_bNoSave = 1;
  // No modifier combinations
  for (int iKey = 0; iKey < 10; iKey++)
    m_hkKey[iKey].SendMessage(HKM_SETRULES, 0xfe, 0);
  m_btnBlock1.SendMessage(BM_SETCHECK, 1, 0);
  OnKeyboardBlock(IDC_KEYBOARD_BLOCK1);
  return TRUE;
  }

// 4.07: 0x412305
void CKeyboardPage::OnSetToDefault()
  {
  if (AfxMessageBox(IDS_MSG_RESTOREDEFAULTKEYS, MB_OKCANCEL|MB_ICONEXCLAMATION, 0) == IDOK)
    {
    m_pApp->SetDefaultKeys();
    m_bNoSave = 1;
    OnKeyboardBlock(IDC_KEYBOARD_BLOCK1);
    CheckRadioButton(IDC_KEYBOARD_BLOCK1, IDC_KEYBOARD_BLOCK4, IDC_KEYBOARD_BLOCK1);
    }
  }

// 4.07: 0x41234c
void CKeyboardPage::OnPaint()
  {
  CPaintDC dc(this);
  for (int iKey = 0; iKey < 10; iKey++)
    DrawControlIcon(&dc, &m_stcIcon[iKey], iKey);
  }

// 4.07: 0x412e1e
void CKeyboardPage::DrawControlIcon(CDC* pDC, CWnd* pStatic, int nImage)
  {
  CRect rect;
  ::GetWindowRect(pStatic->m_hWnd, &rect);
  ::ScreenToClient(m_hWnd, (LPPOINT)&rect.left);
  ::ScreenToClient(m_hWnd, (LPPOINT)&rect.right);
  ImageList_Draw(m_imlKeys.m_hImageList, nImage, pDC->GetSafeHdc(), rect.left, rect.top, ILD_TRANSPARENT);
  }

//-------------------------------------- CModePage -------------------------------------

// 4.07: 0x412466
CModePage::CModePage() : CPropertyPage(CModePage::IDD)
  {
  m_pApp = (CClonkApp*) AfxGetApp();
  m_nUserMode = m_pApp->m_iUserMode;
  }

// 4.07: 0x4124d1
void CModePage::DoDataExchange(CDataExchange* pDX)
  {
  DDX_Radio(pDX, IDC_MODE_BEGINNER, m_nUserMode);
  }

BEGIN_MESSAGE_MAP(CModePage, CPropertyPage)
  //{{AFX_MSG_MAP(CModePage)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x4124ef
BOOL CModePage::OnInitDialog()
  {
  CPropertyPage::OnInitDialog();
  // Pro mode only for developers or who already has it
  if ((m_pApp->m_iRegistered < 2) && (m_pApp->m_iUserMode < 2))
    GetDlgItem(IDC_MODE_PRO)->ShowWindow(SW_HIDE);
  return TRUE;
  }

// 4.07: 0x412529
void CModePage::OnOK()
  {
  m_pApp->WriteProfileInt(LoadResString(IDS_SECTION_GENERAL), "UserMode", m_nUserMode);
  if ((m_nUserMode == 2) && (m_pApp->m_iUserMode < 2))
    AfxMessageBox(IDS_MSG_PROMODE, MB_ICONEXCLAMATION);
  m_pApp->m_iUserMode = m_nUserMode;
  CPropertyPage::OnOK();
  }

//------------------------------------ CGamePadPage ------------------------------------

// 4.07: 0x4125bb
CGamePadPage::CGamePadPage() : CPropertyPage(CGamePadPage::IDD)
  {
  m_pApp = (CClonkApp*) AfxGetApp();
  m_imlKeys.Create(MAKEINTRESOURCE(IDB_KEYICONS), 32, 0, RGB(255,0,255));
  m_iSelectLeft = 1;
  m_iSelect = 2;
  m_iSelectRight = 3;
  m_iThrow = 7;
  m_iDig = 8;
  m_iMenu = 10;
  }

// 4.07: 0x412740
CGamePadPage::~CGamePadPage()
  {
  }

// 4.07: 0x412811
void CGamePadPage::DoDataExchange(CDataExchange* pDX)
  {
  DDX_Control(pDX, IDC_KEYICON1, m_stcIcon[0]);
  DDX_Control(pDX, IDC_KEYICON2, m_stcIcon[1]);
  DDX_Control(pDX, IDC_KEYICON3, m_stcIcon[2]);
  DDX_Control(pDX, IDC_KEYICON4, m_stcIcon[3]);
  DDX_Control(pDX, IDC_KEYICON5, m_stcIcon[4]);
  DDX_Control(pDX, IDC_KEYICON6, m_stcIcon[5]);
  DDX_Control(pDX, IDC_KEYICON7, m_stcIcon[6]);
  DDX_Control(pDX, IDC_KEYICON8, m_stcIcon[7]);
  DDX_Control(pDX, IDC_KEYICON9, m_stcIcon[8]);
  DDX_Control(pDX, IDC_KEYICON10, m_stcIcon[9]);
  DDX_Text(pDX, IDC_PAD_KEY1, m_iSelectLeft);
  DDV_MinMaxInt(pDX, m_iSelectLeft, 1, 10);
  DDX_Text(pDX, IDC_PAD_KEY2, m_iSelect);
  DDV_MinMaxInt(pDX, m_iSelect, 1, 10);
  DDX_Text(pDX, IDC_PAD_KEY3, m_iSelectRight);
  DDV_MinMaxInt(pDX, m_iSelectRight, 1, 10);
  DDX_Text(pDX, IDC_PAD_KEY4, m_iThrow);
  DDV_MinMaxInt(pDX, m_iThrow, 1, 10);
  DDX_Text(pDX, IDC_PAD_KEY6, m_iDig);
  DDV_MinMaxInt(pDX, m_iDig, 1, 10);
  DDX_Text(pDX, IDC_PAD_KEY10, m_iMenu);
  DDV_MinMaxInt(pDX, m_iMenu, 1, 10);
  }

BEGIN_MESSAGE_MAP(CGamePadPage, CPropertyPage)
  //{{AFX_MSG_MAP(CGamePadPage)
  ON_WM_PAINT()
  ON_BN_CLICKED(IDC_PAD_TEST, OnTest)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x41298d
BOOL CGamePadPage::OnInitDialog()
  {
  CPropertyPage::OnInitDialog();
  CString strEntry;
  CString strSection = LoadResString(IDS_SECTION_CONTROLS);
  strEntry.Format(IDS_ENTRY_PADKEY, 1, 1);
  m_iSelectLeft = m_pApp->GetProfileInt(strSection, strEntry, m_iSelectLeft);
  strEntry.Format(IDS_ENTRY_PADKEY, 1, 2);
  m_iSelect = m_pApp->GetProfileInt(strSection, strEntry, m_iSelect);
  strEntry.Format(IDS_ENTRY_PADKEY, 1, 3);
  m_iSelectRight = m_pApp->GetProfileInt(strSection, strEntry, m_iSelectRight);
  strEntry.Format(IDS_ENTRY_PADKEY, 1, 4);
  m_iThrow = m_pApp->GetProfileInt(strSection, strEntry, m_iThrow);
  strEntry.Format(IDS_ENTRY_PADKEY, 1, 6);
  m_iDig = m_pApp->GetProfileInt(strSection, strEntry, m_iDig);
  strEntry.Format(IDS_ENTRY_PADKEY, 1, 10);
  m_iMenu = m_pApp->GetProfileInt(strSection, strEntry, m_iMenu);
  UpdateData(FALSE);
  // The directions come from the pad's axes
  GetDlgItem(IDC_PAD_KEY5)->SetWindowText(LoadResString(IDS_GAMEPAD));
  GetDlgItem(IDC_PAD_KEY7)->SetWindowText(LoadResString(IDS_GAMEPAD));
  GetDlgItem(IDC_PAD_KEY8)->SetWindowText(LoadResString(IDS_GAMEPAD));
  GetDlgItem(IDC_PAD_KEY9)->SetWindowText(LoadResString(IDS_GAMEPAD));
  return TRUE;
  }

// 4.07: 0x412bd1
void CGamePadPage::OnOK()
  {
  CString strEntry;
  CString strSection = LoadResString(IDS_SECTION_CONTROLS);
  strEntry.Format(IDS_ENTRY_PADKEY, 1, 1);
  m_pApp->WriteProfileInt(strSection, strEntry, m_iSelectLeft);
  strEntry.Format(IDS_ENTRY_PADKEY, 1, 2);
  m_pApp->WriteProfileInt(strSection, strEntry, m_iSelect);
  strEntry.Format(IDS_ENTRY_PADKEY, 1, 3);
  m_pApp->WriteProfileInt(strSection, strEntry, m_iSelectRight);
  strEntry.Format(IDS_ENTRY_PADKEY, 1, 4);
  m_pApp->WriteProfileInt(strSection, strEntry, m_iThrow);
  strEntry.Format(IDS_ENTRY_PADKEY, 1, 6);
  m_pApp->WriteProfileInt(strSection, strEntry, m_iDig);
  strEntry.Format(IDS_ENTRY_PADKEY, 1, 10);
  m_pApp->WriteProfileInt(strSection, strEntry, m_iMenu);
  CPropertyPage::OnOK();
  }

// 4.07: 0x412d20
void CGamePadPage::OnPaint()
  {
  CPaintDC dc(this);
  for (int iKey = 0; iKey < 10; iKey++)
    DrawControlIcon(&dc, &m_stcIcon[iKey], iKey);
  }

// 4.07: 0x412e1e (CKeyboardPage::DrawControlIcon, identical code folded)
void CGamePadPage::DrawControlIcon(CDC* pDC, CWnd* pStatic, int nImage)
  {
  CRect rect;
  ::GetWindowRect(pStatic->m_hWnd, &rect);
  ::ScreenToClient(m_hWnd, (LPPOINT)&rect.left);
  ::ScreenToClient(m_hWnd, (LPPOINT)&rect.right);
  ImageList_Draw(m_imlKeys.m_hImageList, nImage, pDC->GetSafeHdc(), rect.left, rect.top, ILD_TRANSPARENT);
  }

// 4.07: 0x412e78
// 4.07 bug: waits for a button of pad 1 without processing messages (the
// frontend hangs until one is pressed, forever without a pad) and shows
// nothing
void CGamePadPage::OnTest()
  {
  DWORD dwX, dwY, dwButtons = 0;
  do
    {
    SDL_JoystickUpdate(); // Port: SDL updates the joystick state only on request
    StdGetJoyPos(0, dwX, dwY, dwButtons);
    }
  while (!dwButtons);
  GetJoyButtonIndex(dwButtons);
  }

//------------------------------------- CSoundPage -------------------------------------

// 4.07: 0x413216
CSoundPage::CSoundPage() : CPropertyPage(CSoundPage::IDD)
  {
  m_pApp = (CClonkApp*) AfxGetApp();
  CString strSection = LoadResString(IDS_SECTION_SOUND);
  m_bFEMusic = m_pApp->m_bMusic;
  m_bFESamples = m_pApp->m_bSamples;
  m_bRXSoundLoops = m_pApp->GetProfileInt(strSection, "RXSoundLoops", 1);
  m_bRXSound = m_pApp->GetProfileInt(strSection, "RXSound", 1);
  m_bRXMusic = m_pApp->GetProfileInt(strSection, "RXMusic", 1);
  m_bRXSpeech = m_pApp->GetProfileInt(strSection, "RXSpeech", 1);
  m_bRXSubtitles = m_pApp->GetProfileInt(strSection, "RXSubtitles", 0);
  }

// 4.07: 0x412fd0
CSoundPage::~CSoundPage()
  {
  }

// 4.07: 0x413387
void CSoundPage::DoDataExchange(CDataExchange* pDX)
  {
  DDX_Control(pDX, IDC_SOUND_SPEECH, m_chkSpeech);
  DDX_Control(pDX, IDC_SOUND_SOUND, m_chkSoundEffects);
  DDX_Control(pDX, IDC_SOUND_LOOPS, m_chkSoundLoops);
  DDX_Control(pDX, IDC_SOUND_SUBTITLES, m_chkCaptions);
  DDX_Check(pDX, IDC_SOUND_FEMUSIC, m_bFEMusic);
  DDX_Check(pDX, IDC_SOUND_FESAMPLES, m_bFESamples);
  DDX_Check(pDX, IDC_SOUND_LOOPS, m_bRXSoundLoops);
  DDX_Check(pDX, IDC_SOUND_SOUND, m_bRXSound);
  DDX_Check(pDX, IDC_SOUND_MUSIC, m_bRXMusic);
  DDX_Check(pDX, IDC_SOUND_SPEECH, m_bRXSpeech);
  DDX_Check(pDX, IDC_SOUND_SUBTITLES, m_bRXSubtitles);
  }

BEGIN_MESSAGE_MAP(CSoundPage, CPropertyPage)
  //{{AFX_MSG_MAP(CSoundPage)
  ON_BN_CLICKED(IDC_SOUND_VOLUME, OnVolumeControl)
  ON_BN_CLICKED(IDC_SOUND_SOUND, OnSoundEffects)
  ON_BN_CLICKED(IDC_SOUND_SPEECH, OnSpeech)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x41345e
void CSoundPage::OnOK()
  {
  m_pApp->m_bMusic = m_bFEMusic;
  m_pApp->m_bSamples = m_bFESamples;
  m_pApp->WriteProfileInt(LoadResString(IDS_SECTION_SOUND), "FEMusic", m_bFEMusic);
  m_pApp->WriteProfileInt(LoadResString(IDS_SECTION_SOUND), "FESamples", m_bFESamples);
  m_pApp->WriteProfileInt(LoadResString(IDS_SECTION_SOUND), "RXSound", m_bRXSound);
  m_pApp->WriteProfileInt(LoadResString(IDS_SECTION_SOUND), "RXSoundLoops", m_bRXSoundLoops);
  m_pApp->WriteProfileInt(LoadResString(IDS_SECTION_SOUND), "RXMusic", m_bRXMusic);
  m_pApp->WriteProfileInt(LoadResString(IDS_SECTION_SOUND), "RXSpeech", m_bRXSpeech);
  m_pApp->WriteProfileInt(LoadResString(IDS_SECTION_SOUND), "RXSubtitles", m_bRXSubtitles);
  CPropertyPage::OnOK();
  }

// 4.07: 0x413627
// Port: there is no Windows volume control; ShellExecute does nothing for
// "sndvol32.exe" (docs/frontend/PORT.md)
void CSoundPage::OnVolumeControl()
  {
  ShellExecute(NULL, NULL, "sndvol32.exe", NULL, NULL, SW_SHOWNORMAL);
  }

// 4.07: 0x41363b
// Looping sounds only with sound effects: unchecking the effects
// remembers and clears the loops check, checking them restores it
void CSoundPage::OnSoundEffects()
  {
  static int s_iSoundLoops = m_bRXSoundLoops; // 4.07: 0x472aec (guard 0x472ae4 bit 0)
  BOOL fChecked = (BOOL) m_chkSoundEffects.SendMessage(BM_GETCHECK, 0, 0);
  if (fChecked)
    m_chkSoundLoops.SendMessage(BM_SETCHECK, s_iSoundLoops, 0);
  else
    {
    s_iSoundLoops = (int) m_chkSoundLoops.SendMessage(BM_GETCHECK, 0, 0);
    m_chkSoundLoops.SendMessage(BM_SETCHECK, 0, 0);
    }
  m_chkSoundLoops.EnableWindow(fChecked != 0);
  }

// 4.07: 0x4136bf
// Captions only matter with speech: unchecking speech remembers the
// captions check and sets it, checking speech restores it
void CSoundPage::OnSpeech()
  {
  static int s_iCaptions = m_bRXSubtitles; // 4.07: 0x472ae0 (guard 0x472ae8 bit 0)
  BOOL fChecked = (BOOL) m_chkSpeech.SendMessage(BM_GETCHECK, 0, 0);
  if (fChecked)
    m_chkCaptions.SendMessage(BM_SETCHECK, s_iCaptions, 0);
  else
    {
    s_iCaptions = (int) m_chkCaptions.SendMessage(BM_GETCHECK, 0, 0);
    m_chkCaptions.SendMessage(BM_SETCHECK, 1, 0);
    }
  m_chkCaptions.EnableWindow(fChecked != 0);
  }
