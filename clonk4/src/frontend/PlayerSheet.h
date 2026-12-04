/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The player properties sheet: page "Player" (name, rank, colour, control,
   side, portrait, statistics) and page "Crew" (the player's clonks).

   4.07: CPlayerRosterPage::DoPlayerProperties creates the sheet on the
   stack (caption string 0xe070 'Player properties', PSH_NOAPPLYNOW). The
   crew page works on the player whose index is in the global
   g_iSheetPlayer, which DoPlayerProperties sets before DoModal. */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "SkinControls.h"
#include "IconComboBox.h"
#include "Dib.h"

class CClonkApp;

// 4.07: 0x469624 (DAT_00469624) index of the player whose sheet is open
extern int g_iSheetPlayer;

// 4.07: vtable 0x458ed8, sizeof 0x840 (CPlayerSheet +0x88 .. +0x8c8)
class CPlayerPage : public CPropertyPage
  {
  public:
    CPlayerPage(); // 4.07: 0x416165 (CPropertyPage(147); Rank 1, PrefColor/PrefControl/PrefPosition -1)
    virtual ~CPlayerPage(); // 4.07: 0x41647b (scalar deleting 0x41645f)
  public:
    CString m_strPortrait;      // +0x8c portrait file chosen with Load portrait, or "remove"
    CDib *m_pPortrait;          // +0x90 the player's current portrait (CPlayerInfo +0x3e8), NULL when cleared
  public:
    //{{AFX_DATA(CPlayerPage)
    enum { IDD = IDD_PLAYER };
    CTransparentStatic m_stc1310;        // +0x94  1310
    CTransparentStatic m_stc1309;        // +0xd0  1309
    CTransparentStatic m_stc1311;        // +0x10c 1311
    CTransparentStatic m_stc1281;        // +0x148 1281
    CTransparentStatic m_stcComment;     // +0x184 1279 comment
    CTransparentStatic m_stcScore;       // +0x1c0 1304
    CTransparentStatic m_stcRoundsWon;   // +0x1fc 1302
    CTransparentStatic m_stcRounds;      // +0x238 1300
    CTransparentStatic m_stcRoundsLost;  // +0x274 1298
    CTransparentStatic m_stcRankName;    // +0x2b0 1296
    CTransparentStatic m_stcPlayingTime; // +0x2ec 1288
    CTransparentStatic m_stc1303;        // +0x328 1303 label
    CTransparentStatic m_stc1301;        // +0x364 1301 label
    CTransparentStatic m_stc1299;        // +0x3a0 1299 label
    CTransparentStatic m_stc1297;        // +0x3dc 1297 label
    CTransparentStatic m_stc1287;        // +0x418 1287 label
    CTransparentStatic m_stc1278;        // +0x454 1278 label
    CTransparentStatic m_stc1277;        // +0x490 1277 label
    CTransparentStatic m_stc1295;        // +0x4cc 1295 label
    CStatic          m_ctlPortrait;      // +0x508 1290 portrait frame
    CBitmapButtonEx  m_btnLoadPortrait;  // +0x544 1291 Load portrait...
    CBitmapButtonEx  m_btnClearPortrait; // +0x584 1289 Clear portrait
    CEdit            m_edtName;          // +0x5c4 1284
    CEdit            m_edtRank;          // +0x600 1293
    CTransparentButton m_btnSide1;       // +0x63c 1305 side radio buttons
    CTransparentButton m_btnSide2;       // +0x678 1306
    CTransparentButton m_btnSide3;       // +0x6b4 1307
    CTransparentButton m_btnSide4;       // +0x6f0 1308
    CIconComboBox    m_cbxColor;         // +0x72c 1276
    CIconComboBox    m_cbxControl;       // +0x774 1280
    CSpinButtonCtrl  m_spnRank;          // +0x7bc 1294 (range 0..100)
    CString m_strName;                   // +0x7f8 1284 (DDV_MaxChars)
    CString m_strScore;                  // +0x7fc 1304
    CString m_strRoundsWon;              // +0x800 1302
    CString m_strRounds;                 // +0x804 1300
    CString m_strRoundsLost;             // +0x808 1298
    CString m_strRankName;               // +0x80c 1296
    CString m_strPlayingTime;            // +0x810 1288
    CString m_strComment;                // +0x814 1279
    int m_iRank;                         // +0x818 1293 DDX_Text
    int m_iPrefColor;                    // +0x81c 1276 DDX_CBIndex
    int m_iPrefControl;                  // +0x820 1280 DDX_CBIndex
    int m_iPrefPosition;                 // +0x824 1305 DDX_Radio
    //}}AFX_DATA
    CClonkApp *m_pApp;                   // +0x828
    CDib *m_pBackground;                 // +0x82c &app->m_dibBackground (+0x16c)
    CDib m_dibNewPortrait;               // +0x830 portrait loaded with Load portrait
  //{{AFX_VIRTUAL(CPlayerPage)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x416714
  //}}AFX_VIRTUAL
  protected:
    //{{AFX_MSG(CPlayerPage)
    virtual BOOL OnInitDialog();             // 4.07: 0x416a34
    afx_msg void OnLoadPortrait();           // 4.07: 0x416dae BN_CLICKED 1291
    afx_msg void OnClearPortrait();          // 4.07: 0x416e63 BN_CLICKED 1289
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);     // 4.07: 0x416eca
    afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo); // 4.07: 0x416ee0 WinHelp(ctrl id, HELP_CONTEXTPOPUP)
    afx_msg void OnPaint();                  // 4.07: 0x416efd
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x458e40, GetMessageMap 0x416a2e
  };

// 4.07: vtable 0x458a38, sizeof 0x1dc (CPlayerSheet +0x8c8 .. +0xaa4).
// Works on theApp.m_Players[g_iSheetPlayer].m_Crew.
class CCrewPage : public CPropertyPage
  {
  public:
    CCrewPage(); // 4.07: 0x413744 (CPropertyPage(145); state icons 0x69; SortColumn from the profile)
    virtual ~CCrewPage(); // 4.07: 0x413861 (scalar deleting 0x413845) writes SortColumn
  public:
    CImageList m_imlState;       // +0x8c participation state icons, bitmap 0x69
    CClonkApp *m_pApp;           // +0x94
    CDib *m_pBackground;         // +0x98 &app->m_dibBackground (+0x16c)
    int m_iSortColumn;           // +0x9c profile "SortColumn"
  public:
    //{{AFX_DATA(CCrewPage)
    enum { IDD = IDD_CREW };
    CBitmapButtonEx m_btnRecruit;       // +0xa0  1046 +Recruit
    CBitmapButtonEx m_btnProperties;    // +0xe0  1048 &Properties
    CBitmapButtonEx m_btnParticipation; // +0x120 1047 P&articipation
    CBitmapButtonEx m_btnRetire;        // +0x160 1044 &Retire
    CListCtrl       m_ctlCrewList;      // +0x1a0 1045 (Name, Experience, Rounds, Deaths; icon = rank)
    //}}AFX_DATA
  public:
    void FillCrewList();                     // 4.07: 0x413bf7
    void MakeUniqueClonkName(CString &rName); // 4.07: 0x414481 appends a counter while another crew member has the name
    // 4.07: 0x41471d LVM_SORTITEMS callback: Name, Experience, Rounds, DeathCount
    static int CALLBACK CompareClonks(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
  //{{AFX_VIRTUAL(CCrewPage)
  public:
    virtual void OnOK(); // 4.07: 0x413997 4.07?: no decompile (a few bytes; empty or a jump to CPropertyPage::OnOK)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x41392a
  //}}AFX_VIRTUAL
  protected:
    //{{AFX_MSG(CCrewPage)
    virtual BOOL OnInitDialog();                                        // 4.07: 0x4139b2
    afx_msg void OnProperties();                                        // 4.07: 0x413ea2 BN_CLICKED 1048 (CClonkPropertiesDlg)
    afx_msg void OnRetire();                                            // 4.07: 0x4141d1 BN_CLICKED 1044
    afx_msg void OnParticipation();                                     // 4.07: 0x4142e4 BN_CLICKED 1047
    afx_msg void OnRecruit();                                           // 4.07: 0x414383 BN_CLICKED 1046 (name from Names.txt)
    afx_msg BOOL OnHelpInfo(HELPINFO* pHelpInfo);                       // 4.07: 0x414464
    afx_msg void OnCrewListItemChanged(NMHDR* pNMHDR, LRESULT* pResult); // 4.07: 0x41458e LVN_ITEMCHANGED 1045
    afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);               // 4.07: 0x414608 menu 154 sub 2
    afx_msg void OnCrewListColumnClick(NMHDR* pNMHDR, LRESULT* pResult); // 4.07: 0x4146ef LVN_COLUMNCLICK 1045
    afx_msg void OnCrewListKeyDown(NMHDR* pNMHDR, LRESULT* pResult);    // 4.07: 0x41484b LVN_KEYDOWN 1045 (Enter -> OnProperties)
    afx_msg void OnCrewListDblClk(NMHDR* pNMHDR, LRESULT* pResult);     // 4.07: 0x4142d5 NM_DBLCLK 1045 -> OnParticipation
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);                                // 4.07: 0x41399c
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x458910, GetMessageMap 0x413991
  };

// 4.07: vtable 0x458ff0, sizeof 0xaac
class CPlayerSheet : public CPropertySheet
  {
  public:
    // 4.07: 0x416fa9 AddPage(player), AddPage(crew), tab image list 0x70
    CPlayerSheet(LPCTSTR pszCaption, CWnd* pParentWnd = NULL, UINT iSelectPage = 0);
    virtual ~CPlayerSheet(); // 4.07: 0x41705a (scalar deleting 0x41703e)
  public:
    CPlayerPage m_pagePlayer;  // +0x88
    CCrewPage m_pageCrew;      // +0x8c8
    CImageList m_imlTabs;      // +0xaa4 bitmap 0x70 (16 px, mask magenta), tab icons 7 and 9
  //{{AFX_VIRTUAL(CPlayerSheet)
  public:
    virtual BOOL OnInitDialog(); // 4.07: 0x4170bf WS_EX_CONTEXTHELP; tab icons if app+0x424 > 400
  //}}AFX_VIRTUAL
  protected:
    //{{AFX_MSG(CPlayerSheet)
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x458fd0 (empty), GetMessageMap 0x4170b9
  };
