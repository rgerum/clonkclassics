/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* A message box with "Don't display this message again" (dialog 148). The
   text is a string resource; the profile value ShowDlgs\<text id> ("%i")
   switches it off, and CProgramPage lists some of them. */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "SkinControls.h"

class CClonkApp;
class CDib;

// 4.07: sizeof 0x1a8, vtable 0x459110
class CMessageDlg : public CDialog
  {
  public:
    // m_strText = LoadResString(nTextID)
    CMessageDlg(UINT nTextID, BOOL bCancel=FALSE, CWnd *pParent=NULL); // 4.07: 0x4171c0
    virtual ~CMessageDlg(); // 4.07: 0x4036f3 (scalar deleting 0x4172b4)
  public:
    //{{AFX_DATA(CMessageDlg)
    enum { IDD = IDD_MESSAGE };
    CTransparentStatic m_ctlText;   // +0x5c 1317
    CStatic m_ctlIcon;              // +0x98 1316 icon placeholder
    CBitmapButtonEx m_btnCancel;    // +0xd4 IDCANCEL
    CBitmapButtonEx m_btnOK;        // +0x114 IDOK
    CTransparentButton m_chkDontShow; // +0x154 1315
    BOOL m_bDontShow;               // +0x190 DDX_Check 1315
    CString m_strText;              // +0x194 DDX_Text 1317
    //}}AFX_DATA
    CClonkApp *m_pApp;     // +0x198
    CDib *m_pBackground;   // +0x19c &theApp.m_dibBackground (+0x16c)
    BOOL m_bCancel;        // +0x1a0 show Cancel
    UINT m_nTextID;        // +0x1a4
  public:
    //{{AFX_VIRTUAL(CMessageDlg)
    // Returns IDOK without showing anything if ShowDlgs\<m_nTextID> is 0;
    // else CDialog::DoModal and stores !m_bDontShow
    virtual int DoModal(); // 4.07: 0x417510
  protected:
    virtual void DoDataExchange(CDataExchange *pDX); // 4.07: 0x4172d0
    virtual void OnCancel(); // 4.07: 0x417651 (UpdateData(TRUE), CDialog::OnCancel)
    //}}AFX_VIRTUAL
    //{{AFX_MSG(CMessageDlg)
    // Fonts; without m_bCancel hides Cancel and centres OK; once per run on
    // the 1st of a month OK/Cancel read "Maybe"/"Dunno" (57500/57499, g_bMessageDlgJoke)
    virtual BOOL OnInitDialog(); // 4.07: 0x417356
    afx_msg void OnPaint(); // 4.07: 0x4175b1 (ImageList_Draw image 3 of theApp+0x180, the HIMAGELIST of m_imlIcons, at 1316)
    afx_msg BOOL OnEraseBkgnd(CDC *pDC); // 4.07: 0x41763b
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4590c0, GetMessageMap 0x417350
  };

extern bool g_bMessageDlgJoke; // 4.07: 0x4696b4 (=1; cleared after the "Maybe/Dunno" joke)
