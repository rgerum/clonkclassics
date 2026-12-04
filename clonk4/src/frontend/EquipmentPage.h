/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CEquipmentPage: round options tab "Equipment" (dialog 129): the start
   equipment per player (player 1-4, or all players at once): crew, wealth,
   start position and six ID lists over C4Scenario.PlrStart[i]
   (C4Scenario+0x8c8+i*0x758). In "All players" mode every list change
   (ON_CONTROL(7, ...)) is copied into all four PlrStart.

   4.07: vtable 0x456f10, base CDialog, sizeof 0x9f0 (CMainDlg+0xdb4). */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "Dib.h"
#include "SkinControls.h"
#include "IDListBox.h"

class CClonkApp;

class CEquipmentPage : public CDialog
  {
  // Construction
  public:
    CEquipmentPage(CWnd* pParent = NULL); // 4.07: 0x407989
    virtual ~CEquipmentPage(); // 4.07: 0x407c4f (scalar deleting 0x407c33)

  // Dialog Data
  public:
    //{{AFX_DATA(CEquipmentPage)
    enum { IDD = IDD_EQUIPMENT };
    CTransparentStatic m_stcStartY;        // +0x5c 1099 'Start &Y:'
    CTransparentStatic m_stcStartX;        // +0x98 1097 'Start &X:'
    CEdit m_edtStartY;                     // +0xd4 1098
    CEdit m_edtStartX;                     // +0x110 1096
    CIDListHeader m_hdrVehicles;           // +0x14c 1103
    CIDListHeader m_hdrBuildings;          // +0x194 1074
    CSpinButtonCtrl m_spnWealth;           // +0x1dc 1108
    CSpinButtonCtrl m_spnCrew;             // +0x218 1085
    CTransparentStatic m_stcVehicles;      // +0x254 1105 'Vehicles:'
    CIDListBox m_lstVehicles;              // +0x290 1104 ReadyVehic (+0x118), 0x100
    CTransparentStatic m_stcBuildings;     // +0x2e4 1076 'Buildings:'
    CIDListBox m_lstBuildings;             // +0x320 1075 ReadyBase (PlrStart+0x28), 0x80 C4D_SelectBuilding
    CStatic m_stcWealthIcon;               // +0x374 1107
    CStatic m_stcCrewIcon;                 // +0x3b0 1084
    CTransparentStatic m_stcSettingsFor;   // +0x3ec 1095 'Settings for:'
    CTransparentStatic m_stcCrew;          // +0x428 1086 '&Crew:'
    CTransparentStatic m_stcWealth;        // +0x464 1109 '&Wealth:'
    CTransparentButton m_btnAllPlayers;    // +0x4a0 1094 '&All players'
    CTransparentButton m_btnPlayer1;       // +0x4dc 1090
    CTransparentButton m_btnPlayer2;       // +0x518 1091
    CTransparentButton m_btnPlayer3;       // +0x554 1092
    CTransparentButton m_btnPlayer4;       // +0x590 1093
    CEdit m_edtCrew;                       // +0x5cc 1083
    CEdit m_edtWealth;                     // +0x608 1106
    CTransparentStatic m_stcEquipment;     // +0x644 1089 'Equipment:'
    CTransparentStatic m_stcProducable;    // +0x680 1079 'Producable objects:'
    CIDListHeader m_hdrPurchasable;        // +0x6bc 1080
    CTransparentStatic m_stcResupply;      // +0x704 1102 'Resupply of purchasable objects:'
    CTransparentStatic m_stcPurchasable;   // +0x740 1082 'Purchasable objects:'
    CIDListBox m_lstResupply;              // +0x77c 1101 HomeBaseProduction (+0x4d8), 0x800
    CIDListBox m_lstPurchasable;           // +0x7d0 1081 HomeBaseMaterial (+0x3e8), 0x800
    CIDListHeader m_hdrProducable;         // +0x824 1077
    CIDListHeader m_hdrEquipment;          // +0x86c 1087
    CIDListHeader m_hdrResupply;           // +0x8b4 1100
    CIDListBox m_lstEquipment;             // +0x8fc 1088 ReadyMaterial (+0x208), 0x200
    CIDListBox m_lstProducable;            // +0x950 1078 BuildKnowledge (+0x2f8), 0x400, no counts
    //}}AFX_DATA
    int m_iCrew[4];                        // +0x9a4 PlrStart[i].Crew.Std
    int m_iWealth[4];                      // +0x9b4 PlrStart[i].Wealth.Std
    int m_iStartX[4];                      // +0x9c4 PlrStart[i].PositionX
    int m_iStartY[4];                      // +0x9d4 PlrStart[i].PositionY
    CClonkApp *m_pApp;                     // +0x9e4
    CDib *m_pBackground;                   // +0x9e8 app+0x14c
    int m_iPlayer;                         // +0x9ec player shown 0-3, 4 = all players

  // Operations
  public:
    // 4.07: 0x409002 spin ranges from PlrStart[0].Crew/Wealth Min/Max; selects
    // "All players" if the four PlrStart are equal (0x41d370), else player 1
    void LoadScenario();
    void SaveScenario(); // 4.07: 0x4090e5 page arrays -> PlrStart (the lists are edited in place)
    void UpdateComplexity(); // 4.07: 0x409124 home base lists from Advanced, start position from Pro
    void SelectPlayer(int iPlayer); // 4.07: 0x4087ec CheckRadioButton(1090,1094,1090+i), ShowPlayer
    // 4.07: 0x408986 edits from the page arrays, points the six lists at PlrStart[iPlayer]
    void ShowPlayer(int iPlayer);

  // Overrides
    //{{AFX_VIRTUAL(CEquipmentPage)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x407e94
    //}}AFX_VIRTUAL

  // Implementation
  protected:
    //{{AFX_MSG(CEquipmentPage)
    // 4.07: 0x40812c fonts, EM_SETMARGINS(3,3) on the four edits, list item
    // heights and column widths, categories, captions, header links
    virtual BOOL OnInitDialog();
    virtual void OnOK();     // 4.07: 0x40c2cc (empty, shared)
    virtual void OnCancel(); // 4.07: 0x40c2cc (empty, shared)
    afx_msg BOOL OnEraseBkgnd(CDC* pDC); // 4.07: 0x408700
    afx_msg void OnPaint(); // 4.07: 0x408716 images 1 and 2 of app+0x180 into 1084/1107
    afx_msg void OnKillFocusCrew(); // 4.07: 0x408b69 EN_KILLFOCUS 1083: BoundEditValue
    afx_msg void OnKillFocusWealth(); // 4.07: 0x408baf EN_KILLFOCUS 1106
    afx_msg void OnKillFocusStartX(); // 4.07: 0x408bf5 EN_KILLFOCUS 1096: -1..1000
    afx_msg void OnKillFocusStartY(); // 4.07: 0x408c2a EN_KILLFOCUS 1098: -1..1000
    afx_msg void OnContextMenu(CWnd* pWnd, CPoint point); // 4.07: 0x408c5f menu 0x9a/3 on the six lists
    afx_msg void OnDeltaPosCrew(NMHDR* pNMHDR, LRESULT* pResult); // 4.07: 0x408e94 UDN_DELTAPOS 1085
    afx_msg void OnDeltaPosWealth(NMHDR* pNMHDR, LRESULT* pResult); // 4.07: 0x408ea3 UDN_DELTAPOS 1108
    afx_msg void OnChangeBuildings(); // 4.07: 0x408eb2 code 7 from 1075
    afx_msg void OnChangeVehicles(); // 4.07: 0x408eea code 7 from 1104
    afx_msg void OnChangeEquipment(); // 4.07: 0x408f22 code 7 from 1088
    afx_msg void OnChangeProducable(); // 4.07: 0x408f5a code 7 from 1078
    afx_msg void OnChangePurchasable(); // 4.07: 0x408f92 code 7 from 1081
    afx_msg void OnChangeResupply(); // 4.07: 0x408fca code 7 from 1101
    // 4.07: 0x40882d ON_COMMAND_RANGE(1090, 1094); "All players" asks (CMessageDlg)
    // and copies the current lists to all four PlrStart
    afx_msg void OnPlayerSelect(UINT nID);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x456d70, GetMessageMap 0x408126
  };
