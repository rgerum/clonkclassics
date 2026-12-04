/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CLandscapePage: round options tab "Landscape" (dialog 131): map size,
   zoom and shape sliders, water level, open top and bottom, a static map
   (Landscape.bmp in the round group: Load map / Clear map) and the live
   map preview. Every slider change (ON_CONTROL(7, ...)) and the open
   top/bottom checks save into the scenario at once (OnChange is a jump to
   SaveScenario), so the preview can follow.

   4.07: vtable 0x457400, base CDialog, sizeof 0xdd0 (CMainDlg+0x17a4). Load
   map and Clear map edit the round group with the frontend's C4Group copy
   (Open 0x41de70, Add 0x41f270, Delete, Close 0x41e5e0). */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "Dib.h"
#include "SkinControls.h"
#include "ValueSlider.h"
#include "MapPreview.h"

class CClonkApp;

class CLandscapePage : public CDialog
  {
  // Construction
  public:
    CLandscapePage(CWnd* pParent = NULL); // 4.07: 0x40a145
    virtual ~CLandscapePage(); // 4.07: 0x40a3a9 (scalar deleting 0x40a38d)

  // Dialog Data
  public:
    //{{AFX_DATA(CLandscapePage)
    enum { IDD = IDD_LANDSCAPE };
    CTransparentStatic m_stcMapType;       // +0x5c 1167 'Dynamic/static map:'
    CTransparentStatic m_stcZoom;          // +0x98 1195 '&Zoom:'
    CTransparentStatic m_stcWidth;         // +0xd4 1193 '&Width:'
    CTransparentStatic m_stcWaterLevel;    // +0x110 1191 '&Water level:'
    CTransparentStatic m_stcRandom;        // +0x14c 1186 '&Random:'
    CTransparentStatic m_stcPhase;         // +0x188 1177 '&Phase:'
    CTransparentStatic m_stcPeriod;        // +0x1c4 1175 'Per&iod:'
    CTransparentStatic m_stcHeight;        // +0x200 1170 '&Height:'
    CTransparentStatic m_stcAmplitude;     // +0x23c 1165 '&Amplitude:'
    CTransparentStatic m_stcDetails;       // +0x278 1189 'Details:'
    CTransparentStatic m_stcPreviewFor;    // +0x2b4 1183 'Preview for:'
    CBitmapButtonEx m_btnLoadMap;          // +0x2f0 1171 '&Load map...'
    CBitmapButtonEx m_btnClearMap;         // +0x330 1168 'Clear map'
    CTransparentButton m_btnLayers;        // +0x370 1187 'Layers'
    CTransparentButton m_btnScreenSize;    // +0x3ac 1188 'Screen size'
    CTransparentButton m_btnPlayers1;      // +0x3e8 1179 '&1 Player'
    CTransparentButton m_btnPlayers2;      // +0x424 1180
    CTransparentButton m_btnPlayers3;      // +0x460 1181
    CTransparentButton m_btnPlayers4;      // +0x49c 1182
    CTransparentButton m_btnScaleWidth;    // +0x4d8 1178 'Scale width to player number'
    CTransparentButton m_btnTopOpen;       // +0x514 1173 '&Top open'
    CTransparentButton m_btnBottomOpen;    // +0x550 1172 '&Bottom open'
    CMapPreview m_ctlMapPreview;           // +0x58c 1166
    CValueSlider m_sldZoom;                // +0xa10 1194 Landscape.MapZoom (C4Scenario+0x28dc)
    CValueSlider m_sldWidth;               // +0xa84 1192 MapWdt (+0x28bc)
    CValueSlider m_sldHeight;              // +0xaf8 1169 MapHgt (+0x28cc)
    CValueSlider m_sldWaterLevel;          // +0xb6c 1190 LiquidLevel (+0x292c)
    CValueSlider m_sldRandom;              // +0xbe0 1185 Random (+0x291c)
    CValueSlider m_sldPhase;               // +0xc54 1176 Phase (+0x28fc)
    CValueSlider m_sldPeriod;              // +0xcc8 1174 Period (+0x290c)
    CValueSlider m_sldAmplitude;           // +0xd3c 1164 Amplitude (+0x28ec)
    int m_iPreviewPlayers;                 // +0xdb0 DDX_Radio 1179 (players-1)
    BOOL m_fScreenSize;                    // +0xdb4 1188 (1)
    BOOL m_fScaleWidth;                    // +0xdb8 1178 Landscape.MapPlayerExtend (+0x293c)
    BOOL m_fBottomOpen;                    // +0xdbc 1172 Landscape.BottomOpen (+0x2828)
    BOOL m_fTopOpen;                       // +0xdc0 1173 Landscape.TopOpen (+0x282c)
    BOOL m_fLayers;                        // +0xdc4 1187
    //}}AFX_DATA
    CClonkApp *m_pApp;                     // +0xdc8
    CDib *m_pBackground;                   // +0xdcc app+0x14c

  // Operations
  public:
    // 4.07: 0x40ae57 slider ranges and values from the C4SVals, preview
    // AllocBuffer/SetSkyColor/LoadStaticMap, preview players = BoundBy(count,1,4)
    void LoadScenario();
    void SaveScenario(); // 4.07: 0x40ab97 sliders and checks -> Landscape
    void UpdateComplexity(); // 4.07: 0x40b0a0 zoom, layers, scale width, details from Advanced; load/clear map from Pro
    void EnablePlayerRadios(bool fEnable); // 4.07: 0x40ad92 the four 'n Player' radios
    void EnableDynamicMapControls(bool fEnable); // 4.07: 0x40add0 the 7 dynamic-map sliders, 'Scale width', 'Layers'
    // 4.07: 0x40b432 (fLoad: preview LoadStaticMap first) dynamic controls off,
    // 'Clear map' on, label 'Static landscape:'
    void SetStaticMap(bool fLoad);
    void SetDynamicMap(); // 4.07: 0x40b4c3 dynamic controls on, 'Clear map' off, preview cleared, 'Dynamic landscape:'

  // Overrides
    //{{AFX_VIRTUAL(CLandscapePage)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x40a5a3
    //}}AFX_VIRTUAL

  // Implementation
  protected:
    //{{AFX_MSG(CLandscapePage)
    afx_msg BOOL OnEraseBkgnd(CDC* pDC); // 4.07: 0x40a84b
    // 4.07: 0x40a861 random band off on zoom, width and height; slider colours
    virtual BOOL OnInitDialog();
    virtual void OnOK();     // 4.07: 0x40c2cc (empty, shared)
    virtual void OnCancel(); // 4.07: 0x40c2cc (empty, shared)
    // 4.07: 0x40acd0 jmp SaveScenario: BN_CLICKED 1173/1172 and code 7 from the
    // sliders 1192, 1169, 1194, 1164, 1176, 1174, 1185, 1190
    afx_msg void OnChange();
    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus); // 4.07: 0x40acd5 Default(); shown -> preview Update
    afx_msg void OnScreenSize(); // 4.07: 0x40acf3 BN_CLICKED 1188
    afx_msg void OnPreviewPlayers(); // 4.07: 0x40ad38 BN_CLICKED 1179..1182 (four entries)
    afx_msg void OnScaleWidthToPlayerNumber(); // 4.07: 0x40ad62 BN_CLICKED 1178
    afx_msg void OnLayers(); // 4.07: 0x40b16f BN_CLICKED 1187
    afx_msg void OnClearMap(); // 4.07: 0x40b1b4 BN_CLICKED 1168: confirm, delete Landscape.bmp, SetDynamicMap
    afx_msg void OnLoadMap(); // 4.07: 0x40b2e0 BN_CLICKED 1171: file dialog, add as Landscape.bmp, SetStaticMap
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4571e8, GetMessageMap 0x40a845
  };
