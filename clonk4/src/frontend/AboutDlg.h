/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* The About box (dialog 125): a borderless picture (bitmap 0x9f) with an
   OK button. It can be dragged by the picture; a double click shows the
   file versions of Clonk4.exe and Clonk.c4x. */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "Dib.h"
#include "SkinControls.h"

class CClonkApp;

// 4.07: sizeof 0xb0, vtable 0x456628
class CAboutDlg : public CDialog
  {
  public:
    CAboutDlg(CWnd *pParent=NULL); // 4.07: 0x401000 (loads bitmap 0x9f)
    virtual ~CAboutDlg(); // 4.07: 0x401084 (scalar deleting 0x401068)
  public:
    CClonkApp *m_pApp; // +0x5c
    CDib m_dibAbout;   // +0x60 bitmap 0x9f
    //{{AFX_DATA(CAboutDlg)
    enum { IDD = IDD_ABOUT };
    CBitmapButtonEx m_btnOK; // +0x70 IDOK
    //}}AFX_DATA
  protected:
    //{{AFX_VIRTUAL(CAboutDlg)
    virtual void DoDataExchange(CDataExchange *pDX); // 4.07: 0x4010ce (DDX_Control IDOK)
    //}}AFX_VIRTUAL
    //{{AFX_MSG(CAboutDlg)
    afx_msg BOOL OnEraseBkgnd(CDC *pDC); // 4.07: 0x4010e6 (CDib::Draw of bitmap 0x9f, TRUE)
    // Font, sizes the dialog to the bitmap, centres it, OK at y=190
    virtual BOOL OnInitDialog(); // 4.07: 0x401103
    afx_msg UINT OnNcHitTest(CPoint point); // 4.07: 0x4011c3 (HTCAPTION: the picture can be dragged)
    // Message box with the FileVersion of clonk4.exe and clonk.c4x (57524/57525, CVersionInfo)
    afx_msg void OnNcLButtonDblClk(UINT nHitTest, CPoint point); // 4.07: 0x4011c9
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x4565c0, GetMessageMap 0x4010e0
  };
