/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CLandscapePage: round options tab "Landscape" */

#include "stdafx.h"
#include "LandscapePage.h"
#include "ClonkApp.h"
#include "MessageDlg.h"
#include "FrontendGroup.h"
#include "FrontendUtil.h"

#include <Standard.h>

// 4.07: 0x40a145
CLandscapePage::CLandscapePage(CWnd* pParent /*=NULL*/)
  : CDialog(CLandscapePage::IDD, pParent)
  {
  m_pApp=(CClonkApp*)AfxGetApp();
  //{{AFX_DATA_INIT(CLandscapePage)
  m_iPreviewPlayers = 0;
  m_fScaleWidth = FALSE;
  m_fBottomOpen = FALSE;
  m_fTopOpen = FALSE;
  m_fLayers = FALSE;
  m_fScreenSize = TRUE;
  //}}AFX_DATA_INIT
  m_pBackground=&m_pApp->m_dibTab;
  }

// 4.07: 0x40a3a9
CLandscapePage::~CLandscapePage()
  {
  }

// 4.07: 0x40a5a3
void CLandscapePage::DoDataExchange(CDataExchange* pDX)
  {
  //{{AFX_DATA_MAP(CLandscapePage)
  DDX_Control(pDX, IDC_LAND_MAPTYPE_LABEL, m_stcMapType);
  DDX_Control(pDX, IDC_LAND_ZOOM_LABEL, m_stcZoom);
  DDX_Control(pDX, IDC_LAND_WIDTH_LABEL, m_stcWidth);
  DDX_Control(pDX, IDC_LAND_WATERLEVEL_LABEL, m_stcWaterLevel);
  DDX_Control(pDX, IDC_LAND_RANDOM_LABEL, m_stcRandom);
  DDX_Control(pDX, IDC_LAND_PHASE_LABEL, m_stcPhase);
  DDX_Control(pDX, IDC_LAND_PERIOD_LABEL, m_stcPeriod);
  DDX_Control(pDX, IDC_LAND_HEIGHT_LABEL, m_stcHeight);
  DDX_Control(pDX, IDC_LAND_AMPLITUDE_LABEL, m_stcAmplitude);
  DDX_Control(pDX, IDC_LAND_DETAILS_LABEL, m_stcDetails);
  DDX_Control(pDX, IDC_LAND_PREVIEWFOR_LABEL, m_stcPreviewFor);
  DDX_Control(pDX, IDC_LAND_LOADMAP, m_btnLoadMap);
  DDX_Control(pDX, IDC_LAND_CLEARMAP, m_btnClearMap);
  DDX_Control(pDX, IDC_LAND_LAYERS, m_btnLayers);
  DDX_Control(pDX, IDC_LAND_SCREENSIZE, m_btnScreenSize);
  DDX_Control(pDX, IDC_LAND_PREVIEW1, m_btnPlayers1);
  DDX_Control(pDX, IDC_LAND_PREVIEW2, m_btnPlayers2);
  DDX_Control(pDX, IDC_LAND_PREVIEW3, m_btnPlayers3);
  DDX_Control(pDX, IDC_LAND_PREVIEW4, m_btnPlayers4);
  DDX_Control(pDX, IDC_LAND_SCALEWIDTH, m_btnScaleWidth);
  DDX_Control(pDX, IDC_LAND_TOPOPEN, m_btnTopOpen);
  DDX_Control(pDX, IDC_LAND_BOTTOMOPEN, m_btnBottomOpen);
  DDX_Control(pDX, IDC_LAND_PREVIEW, m_ctlMapPreview);
  DDX_Control(pDX, IDC_LAND_ZOOM, m_sldZoom);
  DDX_Control(pDX, IDC_LAND_WIDTH, m_sldWidth);
  DDX_Control(pDX, IDC_LAND_HEIGHT, m_sldHeight);
  DDX_Control(pDX, IDC_LAND_WATERLEVEL, m_sldWaterLevel);
  DDX_Control(pDX, IDC_LAND_RANDOM, m_sldRandom);
  DDX_Control(pDX, IDC_LAND_PHASE, m_sldPhase);
  DDX_Control(pDX, IDC_LAND_PERIOD, m_sldPeriod);
  DDX_Control(pDX, IDC_LAND_AMPLITUDE, m_sldAmplitude);
  DDX_Radio(pDX, IDC_LAND_PREVIEW1, m_iPreviewPlayers);
  DDX_Check(pDX, IDC_LAND_SCREENSIZE, m_fScreenSize);
  DDX_Check(pDX, IDC_LAND_SCALEWIDTH, m_fScaleWidth);
  DDX_Check(pDX, IDC_LAND_BOTTOMOPEN, m_fBottomOpen);
  DDX_Check(pDX, IDC_LAND_TOPOPEN, m_fTopOpen);
  DDX_Check(pDX, IDC_LAND_LAYERS, m_fLayers);
  //}}AFX_DATA_MAP
  }

// 4.07: map 0x4571e8
BEGIN_MESSAGE_MAP(CLandscapePage, CDialog)
  //{{AFX_MSG_MAP(CLandscapePage)
  ON_WM_ERASEBKGND()
  ON_WM_SHOWWINDOW()
  ON_BN_CLICKED(IDC_LAND_SCREENSIZE, OnScreenSize)
  ON_BN_CLICKED(IDC_LAND_PREVIEW1, OnPreviewPlayers)
  ON_BN_CLICKED(IDC_LAND_SCALEWIDTH, OnScaleWidthToPlayerNumber)
  ON_BN_CLICKED(IDC_LAND_TOPOPEN, OnChange)
  ON_BN_CLICKED(IDC_LAND_LAYERS, OnLayers)
  ON_CONTROL(VSN_CHANGE, IDC_LAND_WIDTH, OnChange)
  ON_CONTROL(VSN_CHANGE, IDC_LAND_HEIGHT, OnChange)
  ON_CONTROL(VSN_CHANGE, IDC_LAND_ZOOM, OnChange)
  ON_CONTROL(VSN_CHANGE, IDC_LAND_AMPLITUDE, OnChange)
  ON_CONTROL(VSN_CHANGE, IDC_LAND_PHASE, OnChange)
  ON_CONTROL(VSN_CHANGE, IDC_LAND_PERIOD, OnChange)
  ON_CONTROL(VSN_CHANGE, IDC_LAND_RANDOM, OnChange)
  ON_CONTROL(VSN_CHANGE, IDC_LAND_WATERLEVEL, OnChange)
  ON_BN_CLICKED(IDC_LAND_PREVIEW2, OnPreviewPlayers)
  ON_BN_CLICKED(IDC_LAND_PREVIEW3, OnPreviewPlayers)
  ON_BN_CLICKED(IDC_LAND_PREVIEW4, OnPreviewPlayers)
  ON_BN_CLICKED(IDC_LAND_BOTTOMOPEN, OnChange)
  ON_BN_CLICKED(IDC_LAND_CLEARMAP, OnClearMap)
  ON_BN_CLICKED(IDC_LAND_LOADMAP, OnLoadMap)
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x40a84b
BOOL CLandscapePage::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x40a861
BOOL CLandscapePage::OnInitDialog()
  {
  CDialog::OnInitDialog();
  // Fonts
  m_stcWidth.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcHeight.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcZoom.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcAmplitude.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcPeriod.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcPhase.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcRandom.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcWaterLevel.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcMapType.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnTopOpen.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnBottomOpen.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcDetails.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnScreenSize.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnLayers.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnScaleWidth.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcPreviewFor.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnPlayers1.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnPlayers2.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnPlayers3.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnPlayers4.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnLoadMap.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_btnClearMap.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  // Map size and zoom have no random band; slider colours
  m_sldWidth.m_fRandom=false;
  m_sldWidth.m_clrKnob=m_sldWidth.m_clrFocus=RGB(0xff,0,0);
  m_sldHeight.m_fRandom=false;
  m_sldHeight.m_clrKnob=m_sldHeight.m_clrFocus=RGB(0xd7,0,0);
  m_sldZoom.m_fRandom=false;
  m_sldZoom.m_clrKnob=m_sldZoom.m_clrFocus=RGB(0xc3,0,0);
  m_sldAmplitude.m_clrKnob=m_sldAmplitude.m_clrFocus=RGB(0,0xd7,0);
  m_sldPhase.m_clrKnob=m_sldPhase.m_clrFocus=RGB(0,0xc3,0);
  m_sldPeriod.m_clrKnob=m_sldPeriod.m_clrFocus=RGB(0,0xaf,0);
  m_sldRandom.m_clrKnob=m_sldRandom.m_clrFocus=RGB(0,0x9b,0);
  m_sldWaterLevel.m_clrKnob=m_sldWaterLevel.m_clrFocus=RGB(0,0,0xff);
  return TRUE;
  }

// 4.07: 0x40c2cc (the empty function shared by the pages)
void CLandscapePage::OnOK()
  {
  }

// 4.07: 0x40c2cc
void CLandscapePage::OnCancel()
  {
  }

// 4.07: 0x40ab97
void CLandscapePage::SaveScenario()
  {
  C4SLandscape &rLandscape=m_pApp->m_EditRound.Landscape;
  rLandscape.MapWdt.Std=m_sldWidth.GetStd();
  rLandscape.MapHgt.Std=m_sldHeight.GetStd();
  rLandscape.MapZoom.Std=m_sldZoom.GetStd();
  rLandscape.Amplitude.Std=m_sldAmplitude.GetStd();
  rLandscape.Amplitude.Rnd=m_sldAmplitude.GetRnd();
  rLandscape.Phase.Std=m_sldPhase.GetStd();
  rLandscape.Phase.Rnd=m_sldPhase.GetRnd();
  rLandscape.Period.Std=m_sldPeriod.GetStd();
  rLandscape.Period.Rnd=m_sldPeriod.GetRnd();
  rLandscape.Random.Std=m_sldRandom.GetStd();
  rLandscape.Random.Rnd=m_sldRandom.GetRnd();
  rLandscape.LiquidLevel.Std=m_sldWaterLevel.GetStd();
  rLandscape.LiquidLevel.Rnd=m_sldWaterLevel.GetRnd();
  rLandscape.TopOpen=(int32_t)m_btnTopOpen.SendMessage(BM_GETCHECK,0,0);
  rLandscape.BottomOpen=(int32_t)m_btnBottomOpen.SendMessage(BM_GETCHECK,0,0);
  rLandscape.MapPlayerExtend=(int32_t)m_btnScaleWidth.SendMessage(BM_GETCHECK,0,0);
  m_ctlMapPreview.Update();
  }

// 4.07: 0x40acd0 (a jump to SaveScenario)
void CLandscapePage::OnChange()
  {
  SaveScenario();
  }

// 4.07: 0x40acd5
void CLandscapePage::OnShowWindow(BOOL bShow, UINT nStatus)
  {
  Default();
  if (bShow)
    m_ctlMapPreview.Update();
  }

// 4.07: 0x40acf3
void CLandscapePage::OnScreenSize()
  {
  m_ctlMapPreview.m_fScreenSize=(BOOL)m_btnScreenSize.SendMessage(BM_GETCHECK,0,0);
  m_fScreenSize=(BOOL)m_btnScreenSize.SendMessage(BM_GETCHECK,0,0);
  m_ctlMapPreview.Update();
  }

// 4.07: 0x40ad38
void CLandscapePage::OnPreviewPlayers()
  {
  m_ctlMapPreview.m_iPlayers=GetCheckedRadioButton(IDC_LAND_PREVIEW1,IDC_LAND_PREVIEW4)-IDC_LAND_PREVIEW1+1;
  m_ctlMapPreview.Update();
  }

// 4.07: 0x40ad62
void CLandscapePage::OnScaleWidthToPlayerNumber()
  {
  EnablePlayerRadios(m_btnScaleWidth.SendMessage(BM_GETCHECK,0,0)!=0);
  SaveScenario();
  }

// 4.07: 0x40ad92
void CLandscapePage::EnablePlayerRadios(bool fEnable)
  {
  m_btnPlayers1.EnableWindow(fEnable);
  m_btnPlayers2.EnableWindow(fEnable);
  m_btnPlayers3.EnableWindow(fEnable);
  m_btnPlayers4.EnableWindow(fEnable);
  }

// 4.07: 0x40add0
void CLandscapePage::EnableDynamicMapControls(bool fEnable)
  {
  m_sldWidth.EnableWindow(fEnable);
  m_sldHeight.EnableWindow(fEnable);
  m_sldAmplitude.EnableWindow(fEnable);
  m_sldPhase.EnableWindow(fEnable);
  m_sldPeriod.EnableWindow(fEnable);
  m_sldRandom.EnableWindow(fEnable);
  m_sldWaterLevel.EnableWindow(fEnable);
  m_btnScaleWidth.EnableWindow(fEnable);
  m_btnLayers.EnableWindow(fEnable);
  Invalidate();
  }

// 4.07: 0x40ae57
void CLandscapePage::LoadScenario()
  {
  C4SLandscape &rLandscape=m_pApp->m_EditRound.Landscape;
  // Slider ranges
  m_sldWidth.m_iMin=rLandscape.MapWdt.Min;          m_sldWidth.m_iMax=rLandscape.MapWdt.Max;
  m_sldHeight.m_iMin=rLandscape.MapHgt.Min;         m_sldHeight.m_iMax=rLandscape.MapHgt.Max;
  m_sldZoom.m_iMin=rLandscape.MapZoom.Min;          m_sldZoom.m_iMax=rLandscape.MapZoom.Max;
  m_sldAmplitude.m_iMin=rLandscape.Amplitude.Min;   m_sldAmplitude.m_iMax=rLandscape.Amplitude.Max;
  m_sldPhase.m_iMin=rLandscape.Phase.Min;           m_sldPhase.m_iMax=rLandscape.Phase.Max;
  m_sldPeriod.m_iMin=rLandscape.Period.Min;         m_sldPeriod.m_iMax=rLandscape.Period.Max;
  m_sldRandom.m_iMin=rLandscape.Random.Min;         m_sldRandom.m_iMax=rLandscape.Random.Max;
  m_sldWaterLevel.m_iMin=rLandscape.LiquidLevel.Min; m_sldWaterLevel.m_iMax=rLandscape.LiquidLevel.Max;
  // Values
  m_sldWidth.SetStd(rLandscape.MapWdt.Std);
  m_sldHeight.SetStd(rLandscape.MapHgt.Std);
  m_sldZoom.SetStd(rLandscape.MapZoom.Std);
  m_sldAmplitude.SetStd(rLandscape.Amplitude.Std);  m_sldAmplitude.SetRnd(rLandscape.Amplitude.Rnd);
  m_sldPhase.SetStd(rLandscape.Phase.Std);          m_sldPhase.SetRnd(rLandscape.Phase.Rnd);
  m_sldPeriod.SetStd(rLandscape.Period.Std);        m_sldPeriod.SetRnd(rLandscape.Period.Rnd);
  m_sldRandom.SetStd(rLandscape.Random.Std);        m_sldRandom.SetRnd(rLandscape.Random.Rnd);
  m_sldWaterLevel.SetStd(rLandscape.LiquidLevel.Std); m_sldWaterLevel.SetRnd(rLandscape.LiquidLevel.Rnd);
  // Preview
  m_ctlMapPreview.m_dibMap.Clear();
  m_ctlMapPreview.AllocBuffer();
  m_ctlMapPreview.SetSkyColor();
  m_ctlMapPreview.m_fStaticMap=false;
  m_ctlMapPreview.LoadStaticMap();
  m_ctlMapPreview.m_iPlayers=BoundBy(m_pApp->CountParticipants(),1,4);
  m_iPreviewPlayers=m_ctlMapPreview.m_iPlayers-1;
  if (m_ctlMapPreview.m_fStaticMap) SetStaticMap(false);
  else SetDynamicMap();
  // Checks
  m_fTopOpen=rLandscape.TopOpen;
  m_fBottomOpen=rLandscape.BottomOpen;
  m_fScaleWidth=rLandscape.MapPlayerExtend;
  UpdateData(FALSE);
  UpdateComplexity();
  }

// 4.07: 0x40b0a0
void CLandscapePage::UpdateComplexity()
  {
  // Zoom, open top and bottom, layers and player preview from Advanced on
  int nShow = (m_pApp->m_iUserMode<1) ? SW_HIDE : SW_SHOW;
  m_btnLayers.ShowWindow(nShow);
  m_stcPreviewFor.ShowWindow(nShow);
  m_btnPlayers1.ShowWindow(nShow);
  m_btnPlayers2.ShowWindow(nShow);
  m_btnPlayers3.ShowWindow(nShow);
  m_btnPlayers4.ShowWindow(nShow);
  m_btnScaleWidth.ShowWindow(nShow);
  m_sldZoom.ShowWindow(nShow);
  m_stcZoom.ShowWindow(nShow);
  m_btnTopOpen.ShowWindow(nShow);
  m_btnBottomOpen.ShowWindow(nShow);
  // Static maps in Pro
  nShow = (m_pApp->m_iUserMode<2) ? SW_HIDE : SW_SHOW;
  m_btnLoadMap.ShowWindow(nShow);
  m_btnClearMap.ShowWindow(nShow);
  }

// 4.07: 0x40b16f
void CLandscapePage::OnLayers()
  {
  m_ctlMapPreview.m_fLayers=(BOOL)m_btnLayers.SendMessage(BM_GETCHECK,0,0);
  m_fLayers=(BOOL)m_btnLayers.SendMessage(BM_GETCHECK,0,0);
  m_ctlMapPreview.Update();
  }

// 4.07: 0x40b1b4
void CLandscapePage::OnClearMap()
  {
  CMessageDlg dlg(IDS_MSG_REMOVESTATICMAP,TRUE);
  if (dlg.DoModal()==IDOK)
    {
    C4FrontendGroup hGroup;
    if (hGroup.Open(m_pApp->m_strTempPath+LoadResString(IDS_FILE_EDITROUNDTMP),FALSE))
      {
      hGroup.Delete("Landscape.bmp");
      hGroup.Close();
      CMessageDlg dlg2(IDS_MSG_ADJUSTSTARTPOS);
      dlg2.DoModal();
      SetDynamicMap();
      }
    }
  }

// 4.07: 0x40b2e0
void CLandscapePage::OnLoadMap()
  {
  // A hint first
  CMessageDlg dlg(IDS_ERR_INVALIDMAPBMP);
  dlg.DoModal();
  CString strFilename;
  strFilename=OpenFileDialog(LoadResString(IDS_FILTER_BMP));
  if (!strFilename.IsEmpty())
    {
    C4FrontendGroup hGroup;
    if (hGroup.Open(m_pApp->m_strTempPath+LoadResString(IDS_FILE_EDITROUNDTMP),FALSE))
      {
      hGroup.Add(strFilename,"Landscape.bmp");
      hGroup.Close();
      SetStaticMap(true);
      }
    }
  }

// 4.07: 0x40b432
void CLandscapePage::SetStaticMap(bool fLoad)
  {
  if (fLoad) m_ctlMapPreview.LoadStaticMap();
  EnableDynamicMapControls(false);
  EnablePlayerRadios(m_pApp->m_EditRound.Landscape.MapPlayerExtend!=0);
  m_btnClearMap.EnableWindow(TRUE);
  m_stcMapType.SetWindowText(LoadResString(IDS_MAP_STATIC));
  m_ctlMapPreview.Update();
  }

// 4.07: 0x40b4c3
void CLandscapePage::SetDynamicMap()
  {
  m_ctlMapPreview.m_fStaticMap=false;
  EnableDynamicMapControls(true);
  EnablePlayerRadios(m_pApp->m_EditRound.Landscape.MapPlayerExtend!=0);
  m_btnClearMap.EnableWindow(FALSE);
  m_ctlMapPreview.m_dibMap.Clear();
  m_stcMapType.SetWindowText(LoadResString(IDS_MAP_DYNAMIC));
  m_ctlMapPreview.Update();
  }
