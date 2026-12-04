/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CDisastersPage: round options tab "Disasters" */

#include "stdafx.h"
#include "DisastersPage.h"
#include "ClonkApp.h"

// 4.07: 0x4067fa
CDisastersPage::CDisastersPage(CWnd* pParent /*=NULL*/)
  : CDialog(CDisastersPage::IDD, pParent)
  {
  //{{AFX_DATA_INIT(CDisastersPage)
  //}}AFX_DATA_INIT
  m_pApp=(CClonkApp*)AfxGetApp();
  m_pBackground=&m_pApp->m_dibTab;
  m_dibEarthquake.LoadResource(IDB_EARTHQUAKE);
  m_dibMeteorite.LoadResource(IDB_METEORITE);
  m_dibVolcano.LoadResource(IDB_VOLCANO);
  }

// 4.07: 0x406951
CDisastersPage::~CDisastersPage()
  {
  }

// 4.07: 0x406a2e
void CDisastersPage::DoDataExchange(CDataExchange* pDX)
  {
  //{{AFX_DATA_MAP(CDisastersPage)
  DDX_Control(pDX, IDC_DISASTERS_EARTHQUAKE_LABEL, m_stcEarthquakes);
  DDX_Control(pDX, IDC_DISASTERS_EARTHQUAKE, m_sldEarthquake);
  DDX_Control(pDX, IDC_DISASTERS_EARTHQUAKE_ICON, m_stcEarthquakeIcon);
  DDX_Control(pDX, IDC_DISASTERS_VOLCANO_LABEL, m_stcVolcanoes);
  DDX_Control(pDX, IDC_DISASTERS_VOLCANO, m_sldVolcano);
  DDX_Control(pDX, IDC_DISASTERS_VOLCANO_ICON, m_stcVolcanoIcon);
  DDX_Control(pDX, IDC_DISASTERS_METEORITE_LABEL, m_stcMeteorites);
  DDX_Control(pDX, IDC_DISASTERS_METEORITE, m_sldMeteorite);
  DDX_Control(pDX, IDC_DISASTERS_METEORITE_ICON, m_stcMeteoriteIcon);
  //}}AFX_DATA_MAP
  }

// 4.07: map 0x456b20
BEGIN_MESSAGE_MAP(CDisastersPage, CDialog)
  //{{AFX_MSG_MAP(CDisastersPage)
  ON_WM_PAINT()
  ON_WM_ERASEBKGND()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x406ae0
BOOL CDisastersPage::OnInitDialog()
  {
  CDialog::OnInitDialog();
  m_stcEarthquakes.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcVolcanoes.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  m_stcMeteorites.SendMessage(WM_SETFONT,(WPARAM)m_pApp->m_fntNormal.GetSafeHandle(),TRUE);
  return TRUE;
  }

// 4.07: 0x406b56
void CDisastersPage::OnPaint()
  {
  CPaintDC dc(this);
  CRect rect;
  m_stcEarthquakeIcon.GetWindowRect(&rect); ScreenToClient(&rect);
  m_dibEarthquake.Draw(dc.GetSafeHdc(),rect.left,rect.top,rect.Width(),rect.Height(),true);
  m_stcVolcanoIcon.GetWindowRect(&rect); ScreenToClient(&rect);
  m_dibVolcano.Draw(dc.GetSafeHdc(),rect.left,rect.top,rect.Width(),rect.Height(),true);
  m_stcMeteoriteIcon.GetWindowRect(&rect); ScreenToClient(&rect);
  m_dibMeteorite.Draw(dc.GetSafeHdc(),rect.left,rect.top,rect.Width(),rect.Height(),true);
  }

// 4.07: 0x406c77
BOOL CDisastersPage::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x406c8d
void CDisastersPage::LoadScenario()
  {
  C4SDisasters &rDisasters=m_pApp->m_EditRound.Disasters;
  m_sldEarthquake.m_iMin=rDisasters.Earthquake.Min;
  m_sldEarthquake.m_iMax=rDisasters.Earthquake.Max;
  m_sldVolcano.m_iMin=rDisasters.Volcano.Min;
  m_sldVolcano.m_iMax=rDisasters.Volcano.Max;
  m_sldMeteorite.m_iMin=rDisasters.Meteorite.Min;
  m_sldMeteorite.m_iMax=rDisasters.Meteorite.Max;
  m_sldEarthquake.SetStd(rDisasters.Earthquake.Std);
  m_sldEarthquake.SetRnd(rDisasters.Earthquake.Rnd);
  m_sldVolcano.SetStd(rDisasters.Volcano.Std);
  m_sldVolcano.SetRnd(rDisasters.Volcano.Rnd);
  m_sldMeteorite.SetStd(rDisasters.Meteorite.Std);
  m_sldMeteorite.SetRnd(rDisasters.Meteorite.Rnd);
  }

// 4.07: 0x406d4a
void CDisastersPage::SaveScenario()
  {
  C4SDisasters &rDisasters=m_pApp->m_EditRound.Disasters;
  rDisasters.Earthquake.Std=m_sldEarthquake.GetStd();
  rDisasters.Earthquake.Rnd=m_sldEarthquake.GetRnd();
  rDisasters.Volcano.Std=m_sldVolcano.GetStd();
  rDisasters.Volcano.Rnd=m_sldVolcano.GetRnd();
  rDisasters.Meteorite.Std=m_sldMeteorite.GetStd();
  rDisasters.Meteorite.Rnd=m_sldMeteorite.GetRnd();
  }
