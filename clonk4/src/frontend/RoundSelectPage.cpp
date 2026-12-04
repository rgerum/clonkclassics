/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The "Rounds" tab of the main dialog: the round tree, the title picture
   and the description of the selected round or folder. */

#include "stdafx.h"
#include "RoundSelectPage.h"
#include "ClonkApp.h"
#include "MainDlg.h"
#include "MessageDlg.h"
#include "FrontendUtil.h"

#include <StdFile.h>

// 4.07: 0x472af8 / 0x472af4
LONG g_lScenarioDescPos=0;
LONG g_lFolderDescPos=0;

// 4.07: 0x417fa6
CRoundSelectPage::CRoundSelectPage(CWnd* pParent /*=NULL*/)
  : CDialog(CRoundSelectPage::IDD, pParent)
  {
  //{{AFX_DATA_INIT(CRoundSelectPage)
  //}}AFX_DATA_INIT
  m_pApp=(CClonkApp*)AfxGetApp();
  m_iScenario=-1;
  m_iFolder=-1;
  m_bNeedRefill=0;
  m_bUpdating=0;
  LoadImageListResource(IDB_SCENARIOICONS,&m_imlTree,16,16);
  m_pBackground=&m_pApp->m_dibTab;
  }

// 4.07: 0x4180d5
CRoundSelectPage::~CRoundSelectPage()
  {
  }

// 4.07: 0x41818b
void CRoundSelectPage::DoDataExchange(CDataExchange* pDX)
  {
  CDialog::DoDataExchange(pDX);
  //{{AFX_DATA_MAP(CRoundSelectPage)
  DDX_Control(pDX, IDC_ROUNDS_DELETE, m_btnDelete);
  DDX_Control(pDX, IDC_ROUNDS_RELOAD, m_btnReload);
  DDX_Control(pDX, IDC_ROUNDS_TITLEFRAME, m_ctl1327);
  DDX_Control(pDX, IDC_ROUNDS_DESCFULL, m_ctl1323);
  DDX_Control(pDX, IDC_ROUNDS_LINE, m_ctl1325);
  DDX_Control(pDX, IDC_ROUNDS_TITLE, m_ctlTitle);
  DDX_Control(pDX, IDC_ROUNDS_DESC, m_ctlDescription);
  DDX_Control(pDX, IDC_ROUNDS_TREE, m_ctlRoundTree);
  //}}AFX_DATA_MAP
  }

BEGIN_MESSAGE_MAP(CRoundSelectPage, CDialog)
  //{{AFX_MSG_MAP(CRoundSelectPage)
  ON_WM_ERASEBKGND()
  ON_WM_PAINT()
  ON_BN_CLICKED(IDC_ROUNDS_DELETE, OnDelete)
  ON_NOTIFY(TVN_SELCHANGED, IDC_ROUNDS_TREE, OnRoundTreeSelChanged)
  ON_NOTIFY(TVN_ITEMEXPANDED, IDC_ROUNDS_TREE, OnRoundTreeItemExpanded)
  ON_WM_CONTEXTMENU()
  ON_BN_CLICKED(IDC_ROUNDS_RELOAD, OnReload)
  ON_COMMAND(ID_ROUND_START, OnStart)
  ON_COMMAND(ID_ROUND_OPTIONS, OnRoundOptions)
  ON_WM_SHOWWINDOW()
  //}}AFX_MSG_MAP
END_MESSAGE_MAP()

// 4.07: 0x41822e
BOOL CRoundSelectPage::OnInitDialog()
  {
  CDialog::OnInitDialog();

  // Fonts
  m_ctlRoundTree.SetFont(&m_pApp->m_fntNormal);
  m_btnDelete.SetFont(&m_pApp->m_fntNormal);
  m_btnReload.SetFont(&m_pApp->m_fntNormal);
  m_ctlDescription.SetFont(&m_pApp->m_fntNormal);

  // Image list
  m_ctlRoundTree.SetImageList(&m_imlTree,TVSIL_NORMAL);

  // Description rects: next to the title picture (the RichEdit as laid
  // out) and without it (the hidden frame 1323)
  m_ctlDescription.GetWindowRect(&m_rcDescription);
  m_ctl1323.GetWindowRect(&m_rcDescriptionTitle);
  ScreenToClient(&m_rcDescription);
  ScreenToClient(&m_rcDescriptionTitle);

  FillRoundTree();

  // Reload only in pro mode
  if (m_pApp->m_iUserMode<2) m_btnReload.ShowWindow(SW_HIDE);

  return TRUE;
  }

// 4.07: 0x41833c
void CRoundSelectPage::OnRoundTreeItemExpanded(NMHDR* pNMHDR, LRESULT* pResult)
  {
  NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;
  // Folder icon: 0 closed, 1 open
  BOOL fOpen = (pNMTreeView->action==TVE_EXPAND);
  m_ctlRoundTree.SetItemImage(pNMTreeView->itemNew.hItem,fOpen,fOpen);
  *pResult = 0;
  }

// 4.07: 0x41836c
void CRoundSelectPage::OnRoundTreeSelChanged(NMHDR* pNMHDR, LRESULT* pResult)
  {
  if (m_bUpdating) return;

  CMainDlg *pMainDlg=(CMainDlg*)m_pApp->m_pMainWnd;

  int iData=(int)m_ctlRoundTree.GetItemData(m_ctlRoundTree.GetSelectedItem());

  // Scenario
  if (iData<1000)
    {
    m_iScenario=iData; m_iFolder=-1;
    CRoundInfo *pRound=&m_pApp->m_Rounds[iData];
    // Round options allowed by the round, for its maker, or for developers
    BOOL fOptions=pRound->Head.EnableRoundOptions;
    if ((_mbscmp((const unsigned char*)(LPCTSTR)pRound->m_strMaker,(const unsigned char*)(LPCTSTR)m_pApp->m_strUserName)==0)
     && (m_pApp->m_iRegistered>=1)) fOptions=TRUE;
    if (m_pApp->m_iRegistered>=4) fOptions=TRUE;
    pMainDlg->m_btnNext.EnableWindow(fOptions);
    pMainDlg->m_btnStart.EnableWindow(TRUE);
    m_btnDelete.EnableWindow(TRUE);
    ShowDescription((DWORD_PTR)&m_pApp->m_Rounds[m_iScenario],StreamScenarioDesc,!pRound->m_dibTitle.m_pBMI);
    }
  // Folder
  else
    {
    m_iScenario=-1; m_iFolder=iData-1000;
    CFolderInfo *pFolder=&m_pApp->m_Folders[m_iFolder];
    pMainDlg->m_btnNext.EnableWindow(FALSE);
    pMainDlg->m_btnStart.EnableWindow(FALSE);
    m_btnDelete.EnableWindow(FALSE);
    ShowDescription((DWORD_PTR)&m_pApp->m_Folders[m_iFolder],StreamFolderDesc,!pFolder->m_dibTitle.m_pBMI);
    }

  // Redraw title picture and frames
  CRect rect;
  m_ctlTitle.GetWindowRect(&rect); ScreenToClient(&rect);
  InvalidateRect(&rect,FALSE);
  m_ctl1325.GetWindowRect(&rect); ScreenToClient(&rect);
  InvalidateRect(&rect,TRUE);
  m_ctl1327.GetWindowRect(&rect); ScreenToClient(&rect);
  InvalidateRect(&rect,TRUE);
  m_ctlDescription.Invalidate(TRUE);

  *pResult = 0;
  }

// 4.07: 0x418587
void CRoundSelectPage::ShowDescription(DWORD_PTR dwCookie, EDITSTREAMCALLBACK pfnCallback, bool bNoTitle)
  {
  m_ctlDescription.SetRedraw(FALSE);
  m_ctlDescription.HideSelection(TRUE,TRUE);

  // Size and title picture
  if (bNoTitle)
    {
    m_ctlDescription.MoveWindow(m_rcDescriptionTitle.left,m_rcDescriptionTitle.top,
                                m_rcDescriptionTitle.right-m_rcDescriptionTitle.left,
                                m_rcDescriptionTitle.bottom-m_rcDescriptionTitle.top);
    m_ctlTitle.ShowWindow(SW_HIDE);
    }
  else
    {
    m_ctlDescription.MoveWindow(m_rcDescription.left,m_rcDescription.top,
                                m_rcDescription.right-m_rcDescription.left,
                                m_rcDescription.bottom-m_rcDescription.top);
    m_ctlTitle.ShowWindow(SW_SHOW);
    }

  // Stream in the description
  EDITSTREAM es;
  es.dwCookie=dwCookie;
  es.pfnCallback=pfnCallback;
  m_ctlDescription.StreamIn(SF_RTF,es);

  // Frontend font for the whole text
  CHARFORMAT cf;
  memset(&cf,0,sizeof(cf));
  cf.cbSize=sizeof(cf);
  cf.dwMask=CFM_FACE;
  lstrcpy(cf.szFaceName,m_pApp->GetProfileString(m_pApp->m_strSection,"FEFontName","MS Sans Serif"));
  m_ctlDescription.SetSel(0,-1);
  m_ctlDescription.SetSelectionCharFormat(cf);
  m_ctlDescription.SetSel(0,0);

  m_ctlDescription.SetRedraw(TRUE);
  }

// 4.07: 0x4186ee
void CRoundSelectPage::OnContextMenu(CWnd* pWnd, CPoint point)
  {
  // Only over the round tree
  CRect rect;
  m_ctlRoundTree.GetWindowRect(&rect);
  if (!rect.PtInRect(point)) return;

  CMenu menu;
  menu.LoadMenu(IDR_CONTEXTMENUS);
  CMenu *pPopup=menu.GetSubMenu(1);

  // Folder or nothing selected
  if ((m_iFolder>-1) || ((m_iFolder==-1) && (m_iScenario==-1)))
    {
    pPopup->EnableMenuItem(ID_ROUND_START,MF_GRAYED);
    pPopup->EnableMenuItem(ID_ROUND_OPTIONS,MF_GRAYED);
    pPopup->EnableMenuItem(IDC_ROUNDS_DELETE,MF_GRAYED);
    }
  // Scenario: round options as in OnRoundTreeSelChanged
  else if (m_iScenario>-1)
    {
    CRoundInfo *pRound=&m_pApp->m_Rounds[m_iScenario];
    BOOL fOptions=pRound->Head.EnableRoundOptions;
    if ((_mbscmp((const unsigned char*)(LPCTSTR)pRound->m_strMaker,(const unsigned char*)(LPCTSTR)m_pApp->m_strUserName)==0)
     && (m_pApp->m_iRegistered>=1)) fOptions=TRUE;
    if (m_pApp->m_iRegistered>=4) fOptions=TRUE;
    if (!fOptions) pPopup->EnableMenuItem(ID_ROUND_OPTIONS,MF_GRAYED);
    }

  pPopup->TrackPopupMenu(TPM_RIGHTBUTTON,point.x,point.y,this);
  }

// 4.07: 0x418847
void CRoundSelectPage::FillRoundTree()
  {
  CClonkApp *pApp=m_pApp;
  CString strTitle;
  int iFolder,iRound;

  m_iScenario=-1; m_iFolder=-1;

  // Folders with their rounds
  for (iFolder=0; iFolder<pApp->m_Folders.GetSize(); iFolder++)
    {
    CFolderInfo *pFolder=&pApp->m_Folders[iFolder];
    if (pFolder->m_bDeleted) continue;
    // Title in the current language, else the file name
    if (!pFolder->m_mapTitles.Lookup(m_pApp->m_strLanguage,strTitle))
      strTitle=GetFileTitle(pApp->m_Folders.ElementAt(iFolder).m_strFilename);
    HTREEITEM hFolder=m_ctlRoundTree.InsertItem(TVIF_TEXT|TVIF_IMAGE|TVIF_SELECTEDIMAGE,strTitle,0,0,0,0,0,TVI_ROOT,TVI_LAST);
    m_ctlRoundTree.SetItemData(hFolder,iFolder+1000);
    m_ctlRoundTree.SetItemState(hFolder,TVIS_BOLD,TVIS_BOLD);
    for (int cnt=0; cnt<pApp->m_Folders[iFolder].m_Rounds.GetSize(); cnt++)
      {
      iRound=pApp->m_Folders[iFolder].m_Rounds[cnt];
      CRoundInfo *pRound=&pApp->m_Rounds[iRound];
      if (pRound->m_bDeleted) continue;
      HTREEITEM hItem=m_ctlRoundTree.InsertItem(TVIF_TEXT|TVIF_IMAGE|TVIF_SELECTEDIMAGE,strTitle=pRound->Head.Title,
                                                pRound->Head.Icon,pRound->Head.Icon,0,0,0,hFolder,TVI_LAST);
      m_ctlRoundTree.SetItemData(hItem,iRound);
      }
    }

  // Top-level rounds
  for (iRound=0; iRound<pApp->m_Rounds.GetSize(); iRound++)
    {
    CRoundInfo *pRound=&pApp->m_Rounds[iRound];
    if (!pRound->m_bDeleted && (pRound->m_iFolder==-1))
      {
      HTREEITEM hItem=m_ctlRoundTree.InsertItem(TVIF_TEXT|TVIF_IMAGE|TVIF_SELECTEDIMAGE,pRound->Head.Title,
                                                pRound->Head.Icon,pRound->Head.Icon,0,0,0,TVI_ROOT,TVI_LAST);
      m_ctlRoundTree.SetItemData(hItem,iRound);
      }
    }

  // Redraw, select the first item
  m_bUpdating=0;
  m_ctlRoundTree.SetRedraw(TRUE);
  m_ctlRoundTree.SelectItem(m_ctlRoundTree.GetRootItem());
  }

// 4.07: 0x418ad8
void CRoundSelectPage::OnPaint()
  {
  if (m_bUpdating) return;

  CPaintDC dc(this); // device context for painting

  // Title picture frame
  CRect rect;
  m_ctlTitle.GetWindowRect(&rect);
  ScreenToClient(&rect);

  // Title picture of the selected round or folder
  CDib *pDib=NULL;
  if (m_iScenario>-1) pDib=&m_pApp->m_Rounds[m_iScenario].m_dibTitle;
  else if (m_iFolder>-1) pDib=&m_pApp->m_Folders[m_iFolder].m_dibTitle;
  if (pDib)
    if (pDib->m_pBMI)
      pDib->Draw(dc.GetSafeHdc(),rect.left,rect.top,rect.Width(),rect.Height(),true);
  }

// 4.07: 0x418bb4
BOOL CRoundSelectPage::OnEraseBkgnd(CDC* pDC)
  {
  m_pBackground->Tile(pDC,this);
  return TRUE;
  }

// 4.07: 0x418bc7
DWORD CALLBACK CRoundSelectPage::StreamScenarioDesc(DWORD_PTR dwCookie, LPBYTE pbBuff, LONG cb, LONG *pcb)
  {
  CRoundInfo *pRound=(CRoundInfo*)dwCookie;
  // A full buffer
  if (g_lScenarioDescPos<=pRound->m_iDescSize-cb)
    {
    memcpy(pbBuff,pRound->m_pDesc+g_lScenarioDescPos,cb);
    *pcb=cb;
    g_lScenarioDescPos+=cb;
    }
  // The rest: reset the position for the next description.
  // 4.07?: a further call after the rest starts again at the beginning; the
  // RichEdit stops reading at the end of the RTF group.
  else
    {
    cb=pRound->m_iDescSize-g_lScenarioDescPos;
    memcpy(pbBuff,pRound->m_pDesc+g_lScenarioDescPos,cb);
    *pcb=cb;
    g_lScenarioDescPos=0;
    }
  return 0;
  }

// 4.07: 0x418c34
DWORD CALLBACK CRoundSelectPage::StreamFolderDesc(DWORD_PTR dwCookie, LPBYTE pbBuff, LONG cb, LONG *pcb)
  {
  CFolderInfo *pFolder=(CFolderInfo*)dwCookie;
  if (g_lFolderDescPos<=pFolder->m_iDescSize-cb)
    {
    memcpy(pbBuff,pFolder->m_pDesc+g_lFolderDescPos,cb);
    *pcb=cb;
    g_lFolderDescPos+=cb;
    }
  else
    {
    cb=pFolder->m_iDescSize-g_lFolderDescPos;
    memcpy(pbBuff,pFolder->m_pDesc+g_lFolderDescPos,cb);
    *pcb=cb;
    g_lFolderDescPos=0;
    }
  return 0;
  }

// 4.07: 0x418c98
void CRoundSelectPage::OnDelete()
  {
  CWaitCursor wait;

  // Scenario
  if (m_iScenario>-1)
    {
    CRoundInfo *pRound=&m_pApp->m_Rounds[m_iScenario];
    CMessageDlg dlg(IDS_MSG_DELETESCENARIO,TRUE);
    if (dlg.DoModal()==IDOK)
      {
      // Top-level scenario
      if (pRound->m_iFolder==-1)
        {
        if (!EraseItem(pRound->m_strFilename))
          { AfxMessageBox(IDS_MSG_CANNOTDELETESCENARIO,MB_ICONEXCLAMATION); return; }
        }
      // Scenario in a folder: works only with unpacked folders
      else
        {
        if (!EraseItem(m_pApp->m_Folders[pRound->m_iFolder].m_strFilename+"\\"+pRound->m_strFilename))
          { AfxMessageBox(IDS_MSG_SCENARIOINFOLDER,MB_ICONEXCLAMATION); return; }
        }
      ClearRoundTree();
      m_pApp->m_Rounds[m_iScenario].Clear();
      m_iScenario=-1;
      FillRoundTree();
      }
    }

  // Folder
  else if (m_iFolder>-1)
    {
    CMessageDlg dlg(IDS_MSG_DELETEFOLDER,TRUE);
    if (dlg.DoModal()==IDOK)
      {
      CFolderInfo *pFolder=&m_pApp->m_Folders[m_iFolder];
      // 4.07 bug: DeleteFile cannot delete an unpacked folder, and its result
      // is not checked; the folder disappears from the list anyway.
      DeleteFile(pFolder->m_strFilename);
      ClearRoundTree();
      for (int cnt=0; cnt<pFolder->m_Rounds.GetSize(); cnt++)
        m_pApp->m_Rounds[pFolder->m_Rounds[cnt]].Clear();
      m_pApp->m_Folders[m_iFolder].Clear();
      m_iScenario=-1;
      FillRoundTree();
      }
    }
  }

// 4.07: 0x418ea4
void CRoundSelectPage::OnReload()
  {
  CWaitCursor wait;
  ClearRoundTree();
  m_pApp->LoadRounds();
  FillRoundTree();
  }

// 4.07: 0x418ef6
void CRoundSelectPage::RefillRoundTree()
  {
  ClearRoundTree();
  FillRoundTree();
  }

// 4.07: 0x418f07
void CRoundSelectPage::OnStart()
  {
  ((CMainDlg*)m_pApp->m_pMainWnd)->OnStart();
  }

// 4.07: 0x418f12
void CRoundSelectPage::OnRoundOptions()
  {
  ((CMainDlg*)m_pApp->m_pMainWnd)->OnNext();
  }

// 4.07: 0x418f1d
void CRoundSelectPage::ClearRoundTree()
  {
  m_bUpdating=1;
  m_ctlRoundTree.SetRedraw(FALSE);
  m_ctlRoundTree.DeleteAllItems();
  }

// 4.07: 0x418f50
void CRoundSelectPage::OnShowWindow(BOOL bShow, UINT nStatus)
  {
  CDialog::OnShowWindow(bShow, nStatus);
  if (m_bNeedRefill)
    {
    RefillRoundTree();
    m_bNeedRefill=0;
    }
  }
