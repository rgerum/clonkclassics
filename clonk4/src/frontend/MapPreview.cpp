/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CMapPreview: the live map preview of the Landscape page */

#include "stdafx.h"
#include "MapPreview.h"
#include "resource.h"
#include "ClonkApp.h"
#include "FrontendUtil.h"

#include <Standard.h>
#include <C4Group.h>
#include <C4Map.h>

// 4.07: 0x4693f8 / 0x469408, the screen sizes of the Graphics\Resolution settings
static const int ScreenWdt[4] = { 320, 640, 800, 1024 };
static const int ScreenHgt[4] = { 200, 480, 600, 768 };

// 4.07: 0x40d46e
CMapPreview::CMapPreview()
  {
  m_TextureMap.Default();
  m_MaterialMap.Default();
  m_pMapBuffer=NULL;
  m_fLayers=FALSE;
  m_fStaticMap=false;
  m_fScreenSize=TRUE;
  m_iPlayers=1;
  // 4.07?: m_iBufferPitch, m_iBufferHeight and the map size are not set here
  m_iBufferPitch=m_iBufferHeight=0;
  m_iMapWdt=m_iMapHgt=m_iMapZoom=0;
  // Texture and material maps
  C4Group hGroup;
  hGroup.Open(((CClonkApp*)AfxGetApp())->m_strExePath+"Material.c4g",FALSE);
  m_TextureMap.LoadMap(hGroup,"TexMap.txt");
  int iMaterials=m_MaterialMap.Load(hGroup);
  hGroup.Close();
  if (!iMaterials)
    AfxMessageBox(IDS_ERR_NOMATERIALS,MB_ICONEXCLAMATION);
  // Palette: the material colours, again from 128 on (IFT); unknown
  // textures in grey
  for (int iIndex=0; iIndex<128; iIndex++)
    {
    CString strMatTex=m_TextureMap.GetMaterialTexture((BYTE)iIndex);
    int iMaterial=m_MaterialMap.Get(strMatTex.SpanExcluding("-"));
    if (iMaterial==-1)
      {
      m_Palette[iIndex].rgbBlue=(BYTE)iIndex;
      m_Palette[iIndex].rgbGreen=(BYTE)iIndex;
      m_Palette[iIndex].rgbRed=(BYTE)iIndex;
      m_Palette[iIndex].rgbReserved=0;
      // 4.07?: the IFT copy (iIndex+128) is left unset for unknown textures
      }
    else
      {
      m_Palette[iIndex].rgbBlue=(BYTE)m_MaterialMap.Map[iMaterial].Color[2];
      m_Palette[iIndex].rgbGreen=(BYTE)m_MaterialMap.Map[iMaterial].Color[1];
      m_Palette[iIndex].rgbRed=(BYTE)m_MaterialMap.Map[iMaterial].Color[0];
      m_Palette[iIndex].rgbReserved=0;
      m_Palette[iIndex+128]=m_Palette[iIndex];
      }
    }
  // Sky
  m_Palette[0].rgbBlue=0xff;
  m_Palette[0].rgbReserved=0;
  m_Palette[0].rgbGreen=100;
  m_Palette[0].rgbRed=100;
  }

// 4.07: 0x40d667
CMapPreview::~CMapPreview()
  {
  delete [] m_pMapBuffer; m_pMapBuffer=NULL;
  m_MaterialMap.Clear();
  m_TextureMap.Clear();
  }

// 4.07: map 0x4579a0
BEGIN_MESSAGE_MAP(CMapPreview, CStatic)
  //{{AFX_MSG_MAP(CMapPreview)
  ON_WM_PAINT()
  ON_WM_ERASEBKGND()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x40d6d4
void CMapPreview::AllocBuffer()
  {
  delete [] m_pMapBuffer; m_pMapBuffer=NULL;
  // Room for the largest map, rows DWORD aligned
  C4SLandscape &rLandscape=((CClonkApp*)AfxGetApp())->m_EditRound.Landscape;
  m_iBufferPitch=rLandscape.MapWdt.Max;
  if (m_iBufferPitch%4) m_iBufferPitch=(m_iBufferPitch&~3)+4;
  m_iBufferHeight=rLandscape.MapHgt.Max;
  m_pMapBuffer=new BYTE[m_iBufferPitch*m_iBufferHeight];
  Update();
  }

// 4.07: 0x40d72f
void CMapPreview::Update()
  {
  C4SLandscape &rLandscape=((CClonkApp*)AfxGetApp())->m_EditRound.Landscape;
  if (!m_fStaticMap)
    {
    // Dynamic map
    int iPlayers=1;
    if (rLandscape.MapPlayerExtend) iPlayers=m_iPlayers;
    rLandscape.GetMapSize(m_iMapWdt,m_iMapHgt,iPlayers);
    m_iMapZoom=rLandscape.MapZoom.Evaluate();
    int iPitch=m_iMapWdt;
    if (iPitch%4) iPitch=(iPitch&~3)+4;
    C4MapCreator MapCreator;
    // 4.07: the player count goes to the creator whether or not the map extends
    MapCreator.Create(m_pMapBuffer,iPitch,rLandscape,m_TextureMap,m_fLayers,m_iPlayers);
    m_dibMap.SetBits(m_pMapBuffer,m_iMapWdt,m_iMapHgt,m_Palette);
    Invalidate();
    }
  else
    {
    // Static map: only the zoom for the screen frame
    m_iMapZoom=rLandscape.MapZoom.Evaluate();
    Invalidate();
    }
  }

// 4.07: 0x40d7fd
void CMapPreview::OnPaint()
  {
  CPaintDC dc(this);
  CRect rcClient;
  GetClientRect(&rcClient);
  SIZE szMap;
  m_dibMap.DrawFitted(&dc,rcClient,&szMap);
  // The visible screen area of the chosen resolution
  if (m_fScreenSize && m_iMapWdt && m_iMapHgt && m_iMapZoom)
    {
    int iResolution=AfxGetApp()->GetProfileInt(LoadResString(IDS_SECTION_GRAPHICS),"Resolution",1);
    iResolution=BoundBy(iResolution,0,3);
    CRect rcScreen;
    rcScreen.left=0; rcScreen.top=0;
    rcScreen.right=ScreenWdt[iResolution]*szMap.cx/(m_iMapWdt*m_iMapZoom);
    rcScreen.bottom=ScreenHgt[iResolution]*szMap.cy/(m_iMapHgt*m_iMapZoom);
    if (rcScreen.right>=szMap.cx) rcScreen.right=szMap.cx;
    if (rcScreen.bottom>=szMap.cy) rcScreen.bottom=szMap.cy;
    CBrush brush(HS_BDIAGONAL,RGB(0,0,0));
    ::FrameRect(dc.m_hDC,&rcScreen,(HBRUSH)brush);
    }
  }

// 4.07: 0x41c34c (folded with CMainTabCtrl::OnEraseBkgnd)
BOOL CMapPreview::OnEraseBkgnd(CDC* pDC)
  {
  return TRUE;
  }

// 4.07: 0x40d976
bool CMapPreview::LoadStaticMap()
  {
  CClonkApp *pApp=(CClonkApp*)AfxGetApp();
  C4Group hGroup;
  if (hGroup.Open(pApp->m_strTempPath+LoadResString(IDS_FILE_EDITROUNDTMP),FALSE))
    {
    if (m_dibMap.LoadFromGroup(hGroup,"Landscape.bmp"))
      {
      m_fStaticMap=true;
      m_iMapWdt=m_dibMap.m_pBMIH->biWidth;
      m_iMapHgt=m_dibMap.m_pBMIH->biHeight;
      }
    hGroup.Close();
    }
  return m_fStaticMap;
  }

// 4.07: 0x40da63
void CMapPreview::SetSkyColor()
  {
  int *pFade=((CClonkApp*)AfxGetApp())->m_EditRound.Landscape.SkyDefFade;
  // The end colour of the sky fade, or a light blue
  if (pFade[3]+pFade[4]+pFade[5]==0)
    {
    m_Palette[0].rgbBlue=0xff;
    m_Palette[0].rgbRed=100;
    m_Palette[0].rgbGreen=100;
    return;
    }
  m_Palette[0].rgbRed=(BYTE)pFade[3];
  m_Palette[0].rgbGreen=(BYTE)pFade[4];
  m_Palette[0].rgbBlue=(BYTE)pFade[5];
  }
