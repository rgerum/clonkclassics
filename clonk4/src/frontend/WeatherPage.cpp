/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CWeatherPage: round options tab "Weather" */

#include "stdafx.h"
#include "WeatherPage.h"
#include "ClonkApp.h"

// 4.07: 0x40c0b2
CWeatherPage::CWeatherPage(CWnd* pParent /*=NULL*/)
  : CDialog(CWeatherPage::IDD, pParent)
  {
  //{{AFX_DATA_INIT(CWeatherPage)
  //}}AFX_DATA_INIT
  m_pApp=(CClonkApp*)AfxGetApp();
  m_pBackground=&m_pApp->m_dibTab;
  m_dibTemperature.LoadResource(IDB_CLIMATE);
  m_dibSeason.LoadResource(IDB_SEASON);
  m_dibYearSpeed.LoadResource(IDB_YEARSPEED);
  m_dibRain.LoadResource(IDB_RAIN);
  m_dibLightning.LoadResource(IDB_LIGHTNING);
  m_dibWind.LoadResource(IDB_WIND);
  }

// 4.07: 0x40c2e9
CWeatherPage::~CWeatherPage()
  {
  }

// 4.07: 0x40c46b
void CWeatherPage::DoDataExchange(CDataExchange* pDX)
  {
  //{{AFX_DATA_MAP(CWeatherPage)
  DDX_Control(pDX, IDC_WEATHER_WIND_LABEL, m_stcWind);
  DDX_Control(pDX, IDC_WEATHER_SEASON_LABEL, m_stcSeason);
  DDX_Control(pDX, IDC_WEATHER_RAIN_LABEL, m_stcRain);
  DDX_Control(pDX, IDC_WEATHER_LIGHTNING_LABEL, m_stcLightning);
  DDX_Control(pDX, IDC_WEATHER_CLIMATE_LABEL, m_stcTemperature);
  DDX_Control(pDX, IDC_WEATHER_WIND, m_sldWind);
  DDX_Control(pDX, IDC_WEATHER_WIND_ICON, m_stcWindIcon);
  DDX_Control(pDX, IDC_WEATHER_YEARSPEED, m_sldYearSpeed);
  DDX_Control(pDX, IDC_WEATHER_YEARSPEED_ICON, m_stcYearSpeedIcon);
  DDX_Control(pDX, IDC_WEATHER_SEASON, m_sldSeason);
  DDX_Control(pDX, IDC_WEATHER_SEASON_ICON, m_stcSeasonIcon);
  DDX_Control(pDX, IDC_WEATHER_RAIN, m_sldRain);
  DDX_Control(pDX, IDC_WEATHER_RAIN_ICON, m_stcRainIcon);
  DDX_Control(pDX, IDC_WEATHER_LIGHTNING, m_sldLightning);
  DDX_Control(pDX, IDC_WEATHER_LIGHTNING_ICON, m_stcLightningIcon);
  DDX_Control(pDX, IDC_WEATHER_CLIMATE_ICON, m_stcTemperatureIcon);
  DDX_Control(pDX, IDC_WEATHER_CLIMATE, m_sldClimate);
  //}}AFX_DATA_MAP
  }

// 4.07: map 0x457618
BEGIN_MESSAGE_MAP(CWeatherPage, CDialog)
  //{{AFX_MSG_MAP(CWeatherPage)
  ON_WM_ERASEBKGND()
  ON_WM_PAINT()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x40c5ad
BOOL CWeatherPage::OnInitDialog()
  {
  CDialog::OnInitDialog();
  m_stcWind.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcSeason.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcRain.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcLightning.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcTemperature.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  return TRUE;
  }

// 4.07: 0x40c2cc (the empty function shared by the pages)
void CWeatherPage::OnOK()
  {
  }

// 4.07: 0x40c2cc
void CWeatherPage::OnCancel()
  {
  }

// 4.07: 0x40c65b
void CWeatherPage::OnPaint()
  {
  CPaintDC dc(this);
  CRect rect;
  m_stcTemperatureIcon.GetWindowRect(&rect); ScreenToClient(&rect);
  m_dibTemperature.Draw(dc.GetSafeHdc(),rect.left,rect.top,rect.Width(),rect.Height(),true);
  m_stcSeasonIcon.GetWindowRect(&rect); ScreenToClient(&rect);
  m_dibSeason.Draw(dc.GetSafeHdc(),rect.left,rect.top,rect.Width(),rect.Height(),true);
  m_stcYearSpeedIcon.GetWindowRect(&rect); ScreenToClient(&rect);
  m_dibYearSpeed.Draw(dc.GetSafeHdc(),rect.left,rect.top,rect.Width(),rect.Height(),true);
  m_stcRainIcon.GetWindowRect(&rect); ScreenToClient(&rect);
  m_dibRain.Draw(dc.GetSafeHdc(),rect.left,rect.top,rect.Width(),rect.Height(),true);
  m_stcLightningIcon.GetWindowRect(&rect); ScreenToClient(&rect);
  m_dibLightning.Draw(dc.GetSafeHdc(),rect.left,rect.top,rect.Width(),rect.Height(),true);
  // Wind from Advanced on
  if (m_pApp->m_iUserMode>0)
    {
    m_stcWindIcon.GetWindowRect(&rect); ScreenToClient(&rect);
    m_dibWind.Draw(dc.GetSafeHdc(),rect.left,rect.top,rect.Width(),rect.Height(),true);
    }
  }

// 4.07: 0x40c86c
BOOL CWeatherPage::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x40c882
void CWeatherPage::LoadScenario()
  {
  C4SWeather &rWeather=m_pApp->m_EditRound.Weather;
  m_sldClimate.m_iMin=rWeather.Climate.Min;         m_sldClimate.m_iMax=rWeather.Climate.Max;
  m_sldSeason.m_iMin=rWeather.StartSeason.Min;      m_sldSeason.m_iMax=rWeather.StartSeason.Max;
  m_sldYearSpeed.m_iMin=rWeather.YearSpeed.Min;     m_sldYearSpeed.m_iMax=rWeather.YearSpeed.Max;
  m_sldRain.m_iMin=rWeather.Rain.Min;               m_sldRain.m_iMax=rWeather.Rain.Max;
  m_sldLightning.m_iMin=rWeather.Lightning.Min;     m_sldLightning.m_iMax=rWeather.Lightning.Max;
  m_sldWind.m_iMin=rWeather.Wind.Min;               m_sldWind.m_iMax=rWeather.Wind.Max;
  m_sldClimate.SetStd(rWeather.Climate.Std);        m_sldClimate.SetRnd(rWeather.Climate.Rnd);
  m_sldSeason.SetStd(rWeather.StartSeason.Std);     m_sldSeason.SetRnd(rWeather.StartSeason.Rnd);
  m_sldYearSpeed.SetStd(rWeather.YearSpeed.Std);    m_sldYearSpeed.SetRnd(rWeather.YearSpeed.Rnd);
  m_sldRain.SetStd(rWeather.Rain.Std);              m_sldRain.SetRnd(rWeather.Rain.Rnd);
  m_sldLightning.SetStd(rWeather.Lightning.Std);    m_sldLightning.SetRnd(rWeather.Lightning.Rnd);
  m_sldWind.SetStd(rWeather.Wind.Std);              m_sldWind.SetRnd(rWeather.Wind.Rnd);
  UpdateComplexity();
  }

// 4.07: 0x40c9ee
void CWeatherPage::SaveScenario()
  {
  C4SWeather &rWeather=m_pApp->m_EditRound.Weather;
  rWeather.Climate.Std=m_sldClimate.GetStd();         rWeather.Climate.Rnd=m_sldClimate.GetRnd();
  rWeather.StartSeason.Std=m_sldSeason.GetStd();      rWeather.StartSeason.Rnd=m_sldSeason.GetRnd();
  rWeather.YearSpeed.Std=m_sldYearSpeed.GetStd();     rWeather.YearSpeed.Rnd=m_sldYearSpeed.GetRnd();
  rWeather.Rain.Std=m_sldRain.GetStd();               rWeather.Rain.Rnd=m_sldRain.GetRnd();
  rWeather.Lightning.Std=m_sldLightning.GetStd();     rWeather.Lightning.Rnd=m_sldLightning.GetRnd();
  rWeather.Wind.Std=m_sldWind.GetStd();               rWeather.Wind.Rnd=m_sldWind.GetRnd();
  }

// 4.07: 0x40cac3
void CWeatherPage::UpdateComplexity()
  {
  // Wind from Advanced on
  int nShow = (m_pApp->m_iUserMode<1) ? SW_HIDE : SW_SHOW;
  m_stcWind.ShowWindow(nShow);
  m_stcWindIcon.ShowWindow(nShow);
  m_sldWind.ShowWindow(nShow);
  }
