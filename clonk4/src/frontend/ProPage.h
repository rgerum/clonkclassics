/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CProPage: round options tab "Pro" (dialog 158, tab label 0xe09f),
   inserted only in Pro complexity. It edits raw scenario settings: default
   sky, liquid, precipitation, icon, maximum player count, required engine
   version, open sides, underground layers, the extended-goal object lists
   (enabled only while app+0x39bc, "extended game goals", is set) and the
   files in the scenario group. Earlier working name CScenarioPage.

   4.07: vtable 0x457540, base CDialog, sizeof 0x1c8 (CMainDlg+0x3400; the
   members end at 0x1c4, the last 4 bytes are padding or unused). The
   scalar deleting destructor of the plain CListBox (0x40c096) was emitted
   with this class (inline constructor). */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "Dib.h"
#include "IDListBox.h"
#include "IconComboBox.h"

class CClonkApp;

class CProPage : public CDialog
  {
  // Construction
  public:
    CProPage(CWnd* pParent = NULL); // 4.07: 0x40b552
    virtual ~CProPage(); // 4.07: 0x40b6c2 (scalar deleting 0x40b6a6)

  // Dialog Data
  public:
    //{{AFX_DATA(CProPage)
    enum { IDD = IDD_PRO };
    CListBox m_lstFiles;                   // +0x5c 1393 entries of the round group
    CIconComboBox m_cbxIcon;               // +0x98 1384 Head.Icon (C4Scenario+0x250)
    CIDListBox m_lstRemoveObjects;         // +0xe0 1366 Game.ClearObjects (+0x4e8), category 0xf600, min count 0
    CIDListBox m_lstCreateObjects;         // +0x134 1365 Game.CreateObjects (+0x3f8), category 0x400
    CString m_strLiquid;                   // +0x188 1353 Landscape.Liquid (+0x2aa0), DDV_MaxChars 30
    CString m_strPrecipitation;            // +0x18c 1354 Weather.Precipitation (+0x3000), 15
    CString m_strSky;                      // +0x190 1352 Landscape.SkyDef (+0x283c), 100
    BOOL m_fAllowRoundOptions;             // +0x194 1355 Head.EnableRoundOptions (+0x248)
    int m_iVersion1;                       // +0x198 1356 shown as 4 (C4XVer1)
    int m_iVersion2;                       // +0x19c 1357 C4XVer2 (+0x268)
    int m_iVersion3;                       // +0x1a0 1358 C4XVer3 (+0x26c); save sets C4XVerMode=2, C4XVer1=4
    int m_iMaxPlayer;                      // +0x1a4 1360 Head.MaxPlayer (+0x25c)
    int m_iLeftOpen;                       // +0x1a8 1361 Landscape.LeftOpen (+0x2830)
    int m_iRightOpen;                      // +0x1ac 1362 Landscape.RightOpen (+0x2834)
    BOOL m_fAutoScanSideOpen;              // +0x1b0 1363 Landscape.AutoScanSideOpen (+0x2838)
    CString m_strRemoveLayers;             // +0x1b4 1367 Game.ClearMaterial (+0x5d8) as text
    CString m_strLayers;                   // +0x1b8 1379 Landscape.Layers (+0x2940) as text
    //}}AFX_DATA
    CClonkApp *m_pApp;                     // +0x1bc
    CDib *m_pBackground;                   // +0x1c0 app+0x14c

  // Operations
  public:
    // 4.07: 0x40b9d0 binds the ID lists, ClearMaterial and Layers as text
    // (C4NameList::Write 0x41cce0), Head.Icon -> combo, lists the round group's files
    void LoadScenario();
    // 4.07: 0x40bc5f UpdateData(TRUE), members -> scenario; Layers from text
    // (0x41cbd0); ClearMaterial only for a cooperative round with goal 4
    void SaveScenario();

  // Overrides
    //{{AFX_VIRTUAL(CProPage)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x40b772
    //}}AFX_VIRTUAL

  // Implementation
  protected:
    //{{AFX_MSG(CProPage)
    virtual BOOL OnInitDialog(); // 4.07: 0x40b8d1 captions, CIconComboBox::Init
    virtual void OnOK();     // 4.07: 0x40c2cc (empty, shared)
    virtual void OnCancel(); // 4.07: 0x40c2cc (empty, shared)
    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus); // 4.07: 0x40bd6a enables 1365/1366/1367 only with app+0x39bc
    afx_msg void OnAdd(); // 4.07: 0x40bdd9 BN_CLICKED 1394: file dialog, C4Group::Add to the round group, LB_ADDSTRING
    afx_msg void OnDelete(); // 4.07: 0x40bf3f BN_CLICKED 1395: C4Group::Delete of the selected file
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4574d8, GetMessageMap 0x40b8cb
  };
