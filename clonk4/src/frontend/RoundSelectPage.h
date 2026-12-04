/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The "Rounds" tab of the main dialog: the round tree (folders with their
   scenarios, then the top-level scenarios), the title picture and the RTF
   description of the selected round or folder, Reload and Delete.

   4.07: a modeless child CDialog (IDD 151) embedded in CMainDlg at +0x3d8.
   Tree item data is the round index, or 1000 + the folder index. The
   description is streamed into the RichEdit with EM_STREAMIN (SF_RTF) by
   two EDITSTREAMCALLBACKs whose read positions are globals. */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "SkinControls.h"
#include "RoundTreeCtrl.h"

class CClonkApp;
class CDib;

// 4.07: vtable 0x459688, sizeof 0x284
class CRoundSelectPage : public CDialog
  {
  public:
    CRoundSelectPage(CWnd* pParent = NULL); // 4.07: 0x417fa6 (CDialog(151, pParent))
    virtual ~CRoundSelectPage(); // 4.07: 0x4180d5 (scalar deleting 0x4180b9)
  public:
    int m_iScenario;             // +0x5c selected round index, -1 (CMainDlg reads it at +0x434)
    int m_iFolder;               // +0x60 selected folder index, -1
    BYTE m_bNeedRefill;          // +0x64 refill the tree when shown next
    CClonkApp *m_pApp;           // +0x68
    CImageList m_imlTree;        // +0x6c
    CDib *m_pBackground;         // +0x74 &app->m_dibTab (+0x14c)
    BYTE m_bUpdating;            // +0x78 the tree is being rebuilt: ignore its notifications
    RECT m_rcDescription;        // +0x7c the RichEdit's own rect (next to the title picture)
    RECT m_rcDescriptionTitle;   // +0x8c frame 1323: the description rect when there is no title picture
  public:
    //{{AFX_DATA(CRoundSelectPage)
    enum { IDD = IDD_ROUNDSELECT };
    CBitmapButtonEx m_btnDelete;      // +0x9c  1322 &Delete
    CBitmapButtonEx m_btnReload;      // +0xdc  1328 &Reload
    CStatic         m_ctl1327;        // +0x11c 1327
    CStatic         m_ctl1323;        // +0x158 1323
    CStatic         m_ctl1325;        // +0x194 1325
    CStatic         m_ctlTitle;       // +0x1d0 1329 title picture frame
    CRichEditCtrl   m_ctlDescription; // +0x20c 1324
    CRoundTreeCtrl  m_ctlRoundTree;   // +0x248 1330 RoundTree
    //}}AFX_DATA
  public:
    // 4.07: 0x418587 resizes the RichEdit (bNoTitle: the round or folder
    // has no title picture, which is then hidden), EM_STREAMIN SF_RTF, font
    // FEFontName. dwCookie is the CRoundInfo* or CFolderInfo* (Port: DWORD_PTR).
    void ShowDescription(DWORD_PTR dwCookie, EDITSTREAMCALLBACK pfnCallback, bool bNoTitle);
    void FillRoundTree();   // 4.07: 0x418847
    void RefillRoundTree(); // 4.07: 0x418ef6 ClearRoundTree + FillRoundTree
    void ClearRoundTree();  // 4.07: 0x418f1d m_bUpdating=1, WM_SETREDRAW off, TVM_DELETEITEM(TVI_ROOT)
    // 4.07: 0x418bc7 reads CRoundInfo::m_pDesc of the round dwCookie
    // (a CRoundInfo*); position in the global 0x472af8
    static DWORD CALLBACK StreamScenarioDesc(DWORD_PTR dwCookie, LPBYTE pbBuff, LONG cb, LONG *pcb);
    // 4.07: 0x418c34 reads CFolderInfo::m_pDesc (dwCookie: a CFolderInfo*); position in the global 0x472af4
    static DWORD CALLBACK StreamFolderDesc(DWORD_PTR dwCookie, LPBYTE pbBuff, LONG cb, LONG *pcb);
  //{{AFX_VIRTUAL(CRoundSelectPage)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x41818b
  //}}AFX_VIRTUAL
  protected:
    //{{AFX_MSG(CRoundSelectPage)
    virtual BOOL OnInitDialog();                                          // 4.07: 0x41822e
    afx_msg void OnDelete();                                              // 4.07: 0x418c98 BN_CLICKED 1322
    afx_msg void OnRoundTreeSelChanged(NMHDR* pNMHDR, LRESULT* pResult);  // 4.07: 0x41836c TVN_SELCHANGED 1330
    afx_msg void OnRoundTreeItemExpanded(NMHDR* pNMHDR, LRESULT* pResult); // 4.07: 0x41833c TVN_ITEMEXPANDED 1330
    afx_msg void OnContextMenu(CWnd* pWnd, CPoint point);                 // 4.07: 0x4186ee menu 154 sub 1
    afx_msg void OnReload();                                              // 4.07: 0x418ea4 BN_CLICKED 1328
    afx_msg void OnStart();                                               // 4.07: 0x418f07 COMMAND 32779: CMainDlg::OnStart
    afx_msg void OnRoundOptions();                                        // 4.07: 0x418f12 COMMAND 32778: CMainDlg::OnNext
    afx_msg void OnShowWindow(BOOL bShow, UINT nStatus);                  // 4.07: 0x418f50 Default(); refill once if m_bNeedRefill
    afx_msg void OnPaint();                                               // 4.07: 0x418ad8 Title.bmp into 1329
    afx_msg BOOL OnEraseBkgnd(CDC* pDC);                                  // 4.07: 0x418bb4
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x459578, GetMessageMap 0x418228
  };

// 4.07: 0x472af8 / 0x472af4 read positions of the description stream callbacks
extern LONG g_lScenarioDescPos;
extern LONG g_lFolderDescPos;
