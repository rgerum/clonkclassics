/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The "Players" tab of the main dialog: the player roster. A list view of
   all players with their statistics, the portrait of the selected player
   and the buttons Participation, New, Delete and Properties.

   4.07: a modeless child CDialog (IDD 144) embedded in CMainDlg at +0x1e0,
   not a CPropertyPage. The sort column is kept in the profile value
   "SortColumn" of the section named by a resource string. */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "SkinControls.h"

class CClonkApp;
class CDib;
class CPlayerInfo;

// 4.07: vtable 0x458c58, sizeof 0x1f8
class CPlayerRosterPage : public CDialog
  {
  public:
    CPlayerRosterPage(); // 4.07: 0x4148d1 (CDialog(144, NULL))
    virtual ~CPlayerRosterPage(); // 4.07: 0x414a09 (scalar deleting 0x4149ed) writes SortColumn
  public:
    CImageList m_imlUnused;          // +0x5c 4.07?: constructed, never created
    CImageList m_imlState;           // +0x64 participation state icons, bitmap 0x6e (16 px, mask magenta)
    CClonkApp *m_pApp;               // +0x6c
    CDib *m_pBackground;             // +0x70 &app->m_dibTab (+0x14c)
    int m_iSortColumn;               // +0x74 profile "SortColumn"
    int m_iSelected;                 // +0x78 selected player index, -1
    int m_iUnknown0x7c;              // +0x7c 4.07?: not initialized by the ctor
  public:
    //{{AFX_DATA(CPlayerRosterPage)
    enum { IDD = IDD_PLAYERROSTER };
    CStatic          m_ctlPortrait;      // +0x80  1290 portrait frame
    CBitmapButtonEx  m_btnDelete;        // +0xbc  1282 &Delete
    CBitmapButtonEx  m_btnProperties;    // +0xfc  1292 &Properties
    CBitmapButtonEx  m_btnParticipation; // +0x13c 1286 P&articipation
    CBitmapButtonEx  m_btnNew;           // +0x17c 1285 &New
    CListCtrl        m_ctlPlayerList;    // +0x1bc 1283 PlayerList (Name, Rank, Score, Rounds, Won, Lost, Playing time, Comment)
    //}}AFX_DATA
  public:
    // 4.07: 0x41522e finds the entry's index and runs DoPlayerProperties on it
    // (CRoundEvaluationDlg passes itself as the sheet's parent); m_iSelected is restored
    void EditPlayer(CPlayerInfo *pPlayer, CWnd *pParentWnd=NULL);
    void Refresh(bool bReload);            // 4.07: 0x415eaa optionally CClonkApp::LoadPlayers, then FillPlayerList
    void FillPlayerList();                 // 4.07: 0x4159cc
    void SetPlayerListItem(int iPlayer);   // 4.07: 0x415aef
    void MakeUniquePlayerName(CString &rName); // 4.07: 0x415dcb appends " (%i)" (2, 3, ...) while another player has the name
    // 4.07: 0x41527f CPlayerSheet for player m_iSelected (parent pParentWnd); renames the
    // .c4p on a name change, saves; restores the crew on Cancel
    void DoPlayerProperties(CWnd *pParentWnd=NULL);
    // 4.07: 0x4156da LVM_SORTITEMS callback (lParam1, lParam2 = player
    // indices, lParamSort = column)
    static int CALLBACK ComparePlayers(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);
  //{{AFX_VIRTUAL(CPlayerRosterPage)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x414ae4
  //}}AFX_VIRTUAL
  protected:
    //{{AFX_MSG(CPlayerRosterPage)
    virtual BOOL OnInitDialog();                                         // 4.07: 0x414b63
    afx_msg void OnNew();                                                // 4.07: 0x414dd4 BN_CLICKED 1285
    afx_msg void OnDelete();                                             // 4.07: 0x41519a BN_CLICKED 1282
    afx_msg void OnProperties();                                         // 4.07: 0x415277 BN_CLICKED 1292
    afx_msg void OnParticipation();                                      // 4.07: 0x4155e6 BN_CLICKED 1286
    afx_msg void OnPlayerListDblClk(NMHDR* pNMHDR, LRESULT* pResult);    // 4.07: 0x4155d7 NM_DBLCLK 1283
    afx_msg void OnPlayerListItemChanged(NMHDR* pNMHDR, LRESULT* pResult); // 4.07: 0x415910 LVN_ITEMCHANGED 1283
    afx_msg void OnPlayerListColumnClick(NMHDR* pNMHDR, LRESULT* pResult); // 4.07: 0x4156af LVN_COLUMNCLICK 1283
    afx_msg void OnPlayerListKeyDown(NMHDR* pNMHDR, LRESULT* pResult);   // 4.07: 0x415ec7 LVN_KEYDOWN 1283 (Enter -> OnProperties)
    afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);                // 4.07: 0x415843 menu 154 sub 0
    afx_msg void OnPaint();                                              // 4.07: 0x415d03
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);                                 // 4.07: 0x415db8
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x458b30, GetMessageMap 0x414b5d
  };
