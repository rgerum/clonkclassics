/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CDisastersPage: round options tab "Disasters" (dialog 127): earthquakes,
   volcanoes and meteorites as value sliders over C4Scenario.Disasters.

   The round option pages are modeless child dialogs embedded by value in
   CMainDlg, created with CDialog::Create on the main tab control. They edit
   the C4Scenario at app+0x440 directly; CMainDlg calls LoadScenario after
   creating them and SaveScenario (0x40fd88) before saving or starting.

   4.07: vtable 0x456b70, base CDialog, sizeof 0x358 (CMainDlg+0x30a8). */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "Dib.h"
#include "SkinControls.h"
#include "ValueSlider.h"

class CClonkApp;

class CDisastersPage : public CDialog
  {
  // Construction
  public:
    CDisastersPage(CWnd* pParent = NULL); // 4.07: 0x4067fa loads bitmaps 0x75/0x74/0x78
    virtual ~CDisastersPage(); // 4.07: 0x406951 (scalar deleting 0x406935)

  // Dialog Data
  public:
    //{{AFX_DATA(CDisastersPage)
    enum { IDD = IDD_DISASTERS };
    CStatic m_stcEarthquakeIcon;           // +0x5c 1052
    CStatic m_stcVolcanoIcon;              // +0x98 1055
    CStatic m_stcMeteoriteIcon;            // +0xd4 1049
    CTransparentStatic m_stcEarthquakes;   // +0x110 1054 '&Earthquakes:'
    CTransparentStatic m_stcVolcanoes;     // +0x14c 1057 '&Volcanoes:'
    CTransparentStatic m_stcMeteorites;    // +0x188 1051 '&Meteorites:'
    CValueSlider m_sldEarthquake;          // +0x1c4 1053 Disasters.Earthquake (C4Scenario+0x31b0)
    CValueSlider m_sldVolcano;             // +0x238 1056 Disasters.Volcano (+0x31a0)
    CValueSlider m_sldMeteorite;           // +0x2ac 1050 Disasters.Meteorite (+0x31c0)
    //}}AFX_DATA
    CClonkApp *m_pApp;                     // +0x320
    CDib *m_pBackground;                   // +0x324 &app->(+0x14c)
    CDib m_dibEarthquake;                  // +0x328 bitmap 0x75 (drawn into 1052)
    CDib m_dibMeteorite;                   // +0x338 bitmap 0x74 (into 1049)
    CDib m_dibVolcano;                     // +0x348 bitmap 0x78 (into 1055)

  // Operations
  public:
    void LoadScenario(); // 4.07: 0x406c8d slider Min/Max from C4SVal.Min/Max, then SetStd/SetRnd
    void SaveScenario(); // 4.07: 0x406d4a sliders -> Std+Rnd

  // Overrides
    //{{AFX_VIRTUAL(CDisastersPage)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x406a2e
    //}}AFX_VIRTUAL

  // Implementation
  protected:
    //{{AFX_MSG(CDisastersPage)
    virtual BOOL OnInitDialog(); // 4.07: 0x406ae0 fonts
    virtual void OnOK();     // 4.07: 0x40c2cc (empty, shared) 4.07?: not listed for this page in CLASSES.md
    virtual void OnCancel(); // 4.07: 0x40c2cc (empty, shared)
    afx_msg void OnPaint(); // 4.07: 0x406b56 the three bitmaps into the icon statics
    afx_msg BOOL OnEraseBkgnd(CDC* pDC); // 4.07: 0x406c77 tiles m_pBackground (CDib::Tile), TRUE
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x456b20 (base CDialog 0x45a2a8), GetMessageMap 0x406ada
  };
