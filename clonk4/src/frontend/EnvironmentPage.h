/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CEnvironmentPage: round options tab (dialog 128) "Animals" (Beginner,
   Advanced) or "Environment" (Pro): animals, nests, vegetation and objects
   in earth as ID lists, vegetation and in-earth levels as sliders. A right
   click on a list opens menu 154 submenu 3 (Add / Remove / "- name" /
   "+ name"), which is forwarded to CIDListBox::OnKeyDown.

   4.07: vtable 0x456c98, base CDialog, sizeof 0x524 (CMainDlg+0x2b84). The
   MFC inlines of the CMenu used by OnContextMenu were emitted out of line
   after this class's code: CMenu::~CMenu 0x407932 (scalar deleting
   0x407916) and CMenu::LoadMenu(UINT) 0x407965. */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "Dib.h"
#include "SkinControls.h"
#include "ValueSlider.h"
#include "IDListBox.h"

class CClonkApp;

class CEnvironmentPage : public CDialog
  {
  // Construction
  public:
    CEnvironmentPage(CWnd* pParent = NULL); // 4.07: 0x406dbf
    virtual ~CEnvironmentPage(); // 4.07: 0x406f17 (scalar deleting 0x406efb)

  // Dialog Data
  public:
    //{{AFX_DATA(CEnvironmentPage)
    enum { IDD = IDD_ENVIRONMENT };
    CValueSlider m_sldInEarthLevel;        // +0x5c 1063 Landscape.InEarthLevel (C4Scenario+0x2728)
    CValueSlider m_sldVegetationLevel;     // +0xd0 1071 Landscape.VegLevel (+0x2628)
    CTransparentStatic m_stcVegetationLevel; // +0x144 1073 'Vegetation level:'
    CTransparentStatic m_stcInEarthLevel;  // +0x180 1065 'Objects in earth level:'
    CTransparentStatic m_stcAnimals;       // +0x1bc 1060 '&Animals:'
    CTransparentStatic m_stcNests;         // +0x1f8 1068 '&Nests:'
    CTransparentStatic m_stcVegetation;    // +0x234 1072 '&Vegetation types:'
    CTransparentStatic m_stcInEarth;       // +0x270 1064 '&Objects in earth:'
    CIDListHeader m_hdrAnimals;            // +0x2ac 1058
    CIDListBox m_lstAnimals;               // +0x2f4 1059 Animals.FreeLife (+0x2c30), 0x1000 C4D_SelectAnimal
    CIDListHeader m_hdrNests;              // +0x348 1066
    CIDListBox m_lstNests;                 // +0x390 1067 Animals.EarthNest (+0x2d20), 0x2000 C4D_SelectNest
    CIDListHeader m_hdrVegetation;         // +0x3e4 1069
    CIDListBox m_lstVegetation;            // +0x42c 1070 Landscape.Vegetation (+0x2638), 0x8000 C4D_SelectVegetation
    CIDListHeader m_hdrInEarth;            // +0x480 1061
    CIDListBox m_lstInEarth;               // +0x4c8 1062 Landscape.InEarth (+0x2738), 0x4000 C4D_SelectInEarth
    //}}AFX_DATA
    CClonkApp *m_pApp;                     // +0x51c
    CDib *m_pBackground;                   // +0x520 app+0x14c

  // Operations
  public:
    void LoadScenario(); // 4.07: 0x407699 binds the lists (ConsolidateValids against app->Defs, Refresh), sliders
    void SaveScenario(); // 4.07: 0x4077b3 copies the four 0xf0-byte C4IDLists back, sliders -> levels
    void UpdateComplexity(); // 4.07: 0x40784a nests from Advanced, vegetation and in-earth from Pro

  // Overrides
    //{{AFX_VIRTUAL(CEnvironmentPage)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x407030
    //}}AFX_VIRTUAL

  // Implementation
  protected:
    //{{AFX_MSG(CEnvironmentPage)
    // 4.07: 0x407160 fonts; LB_SETITEMHEIGHT = list.m_iItemHeight and
    // LB_SETCOLUMNWIDTH 32 per list; categories and captions; links the headers
    virtual BOOL OnInitDialog();
    virtual void OnOK();     // 4.07: 0x40c2cc (empty, shared)
    virtual void OnCancel(); // 4.07: 0x40c2cc (empty, shared)
    afx_msg BOOL OnEraseBkgnd(CDC* pDC); // 4.07: 0x407462
    // 4.07: 0x407478 menu 0x9a submenu 3 (IDs 0x800d-0x8010) on one of the four
    // lists, forwarded as Insert/Delete/-/+ to CIDListBox::OnKeyDown
    afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x456c48, GetMessageMap 0x40715a
  };
