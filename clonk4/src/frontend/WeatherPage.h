/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CWeatherPage: round options tab "Weather" (dialog 132): temperature,
   season and time scale, rain, lightning and (from Advanced) wind, as value
   sliders over C4Scenario.Weather, each with a picture.

   4.07: vtable 0x457668, base CDialog, sizeof 0x610 (CMainDlg+0x2574). */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "Dib.h"
#include "SkinControls.h"
#include "ValueSlider.h"

class CClonkApp;

class CWeatherPage : public CDialog
  {
  // Construction
  public:
    CWeatherPage(CWnd* pParent = NULL); // 4.07: 0x40c0b2 loads the six bitmaps
    virtual ~CWeatherPage(); // 4.07: 0x40c2e9 (scalar deleting 0x40c2cd)

  // Dialog Data
  public:
    //{{AFX_DATA(CWeatherPage)
    enum { IDD = IDD_WEATHER };
    CTransparentStatic m_stcWind;          // +0x5c 1349 '&Wind:'
    CTransparentStatic m_stcSeason;        // +0x98 1346 '&Starting season and time scale:'
    CTransparentStatic m_stcRain;          // +0xd4 1343 '&Rain:'
    CTransparentStatic m_stcLightning;     // +0x110 1340 '&Lightning:'
    CTransparentStatic m_stcTemperature;   // +0x14c 1337 '&Average temperature:'
    CValueSlider m_sldWind;                // +0x188 1348 Weather.Wind (C4Scenario+0x2ff0)
    CStatic m_stcWindIcon;                 // +0x1fc 1347
    CValueSlider m_sldYearSpeed;           // +0x238 1351 Weather.YearSpeed (+0x2fc0)
    CStatic m_stcYearSpeedIcon;            // +0x2ac 1350
    CValueSlider m_sldSeason;              // +0x2e8 1345 Weather.StartSeason (+0x2fb0)
    CStatic m_stcSeasonIcon;               // +0x35c 1344
    CValueSlider m_sldRain;                // +0x398 1342 Weather.Rain (+0x2fd0)
    CStatic m_stcRainIcon;                 // +0x40c 1341
    CValueSlider m_sldLightning;           // +0x448 1339 Weather.Lightning (+0x2fe0)
    CStatic m_stcLightningIcon;            // +0x4bc 1338
    CStatic m_stcTemperatureIcon;          // +0x4f8 1335
    CValueSlider m_sldClimate;             // +0x534 1336 Weather.Climate (+0x2fa0)
    //}}AFX_DATA
    CClonkApp *m_pApp;                     // +0x5a8
    CDib *m_pBackground;                   // +0x5ac app+0x14c
    CDib m_dibTemperature;                 // +0x5b0 bitmap 0x72 (1335)
    CDib m_dibSeason;                      // +0x5c0 bitmap 0x77 (1344)
    CDib m_dibYearSpeed;                   // +0x5d0 bitmap 0x7a (1350)
    CDib m_dibRain;                        // +0x5e0 bitmap 0x76 (1341)
    CDib m_dibLightning;                   // +0x5f0 bitmap 0x73 (1338)
    CDib m_dibWind;                        // +0x600 bitmap 0x79 (1347, from Advanced)

  // Operations
  public:
    void LoadScenario(); // 4.07: 0x40c882 Weather C4SVals -> sliders, UpdateComplexity
    void SaveScenario(); // 4.07: 0x40c9ee sliders -> Std+Rnd
    void UpdateComplexity(); // 4.07: 0x40cac3 wind label, icon and slider only from Advanced

  // Overrides
    //{{AFX_VIRTUAL(CWeatherPage)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x40c46b
    //}}AFX_VIRTUAL

  // Implementation
  protected:
    //{{AFX_MSG(CWeatherPage)
    virtual BOOL OnInitDialog(); // 4.07: 0x40c5ad fonts
    virtual void OnOK();     // 4.07: 0x40c2cc (empty, shared)
    virtual void OnCancel(); // 4.07: 0x40c2cc (empty, shared)
    afx_msg void OnPaint(); // 4.07: 0x40c65b the bitmaps into the icon statics
    afx_msg BOOL OnEraseBkgnd(CDC* pDC); // 4.07: 0x40c86c
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x457618, GetMessageMap 0x40c5a7
  };
