/* Clonk 4 frontend (Clonk4.exe, 1998) */

/* CUnitSelectDlg: dialog 153 "Objects", picks object definitions to add to
   an ID list (CIDListBox::OnKeyDown, Insert). A list view of the
   definitions of one category (icons from the app's def image list, app+0x1d4;
   columns name, value def+0x558, description def+0x7e0) in icon or details
   view. The profile section "UnitSelectDlg" (SortColumn, ViewMode) gives
   the class its name.

   4.07: vtable 0x459c40, base CDialog, sizeof 0x2d4 (stack object in
   CIDListBox::OnKeyDown at ebp-0x2f8). Earlier working name
   CObjectSelectDlg. The sort direction of CompareItems is the global int
   0x472b1c (set to 1 by the constructor, negated by OnListColumnClick); a
   file static of UnitSelectDlg.cpp. */

#pragma once

#include "stdafx.h"
#include "resource.h"
#include "Dib.h"
#include "SkinControls.h"
#include <C4IDList.h>

class CClonkApp;

class CUnitSelectDlg : public CDialog
  {
  // Construction
  public:
    CUnitSelectDlg(CWnd* pParent = NULL); // 4.07: 0x41a120 reads SortColumn/ViewMode from the profile
    virtual ~CUnitSelectDlg(); // 4.07: 0x41a254 (scalar deleting 0x41a238) writes the profile

  // Dialog Data
  public:
    DWORD m_dwCategory;        // +0x5c category filter for C4DefList::GetDef (-1: all; CIDListBox sets it)
    CString m_strCaption;      // +0x60 appended to the window title
    C4IDList m_IDList;         // +0x64 result: the selected IDs, count 1 each
    //{{AFX_DATA(CUnitSelectDlg)
    enum { IDD = IDD_UNITSELECT };
    CTransparentButton m_btnIcons;     // +0x154 1332 '&Icons'
    CTransparentButton m_btnDetails;   // +0x190 1333 '&Details'
    CTransparentStatic m_stcView;      // +0x1cc 1334 'View:'
    CListCtrl m_ctlList;               // +0x208 1331
    CBitmapButtonEx m_btnOK;           // +0x244 IDOK
    CBitmapButtonEx m_btnCancel;       // +0x284 IDCANCEL
    int m_iViewMode;                   // +0x2c4 DDX_Radio 1332: 0 icons, 1 details
    //}}AFX_DATA
    CClonkApp *m_pApp;                 // +0x2c8
    CDib *m_pBackground;               // +0x2cc &app->m_dib... (app+0x16c)
    int m_iSortColumn;                 // +0x2d0

  // Overrides
    //{{AFX_VIRTUAL(CUnitSelectDlg)
  protected:
    virtual void DoDataExchange(CDataExchange* pDX); // 4.07: 0x41a329
    //}}AFX_VIRTUAL

  // Implementation
  public:
    // 4.07: 0x41a7b1 LVS_ICON / LVS_REPORT, LVM_SORTITEMS with CompareItems, LVM_ARRANGE, column widths
    void UpdateViewMode();
    // 4.07: 0x41a8e7 LVM_SORTITEMS callback (lParamSort = column): 0 by name
    // (lstrcmp), 1 by Value (def+0x558), times the sort direction (0x472b1c)
    static int CALLBACK CompareItems(LPARAM lParam1, LPARAM lParam2, LPARAM lParamSort);

  protected:
    //{{AFX_MSG(CUnitSelectDlg)
    virtual BOOL OnInitDialog(); // 4.07: 0x41a3b3 columns, one item per definition of the category
    afx_msg BOOL OnEraseBkgnd(CDC* pDC); // 4.07: 0x41a6fe
    virtual void OnOK(); // 4.07: 0x41a714 adds each selected item's ID (item data) with count 1, CDialog::OnOK
    afx_msg void OnListDblClk(NMHDR* pNMHDR, LRESULT* pResult); // 4.07: 0x41a759 NM_DBLCLK 1331: OnOK if an item is selected
    afx_msg void OnViewMode(); // 4.07: 0x41a78b BN_CLICKED 1332/1333: GetCheckedRadioButton, UpdateViewMode
    afx_msg void OnListColumnClick(NMHDR* pNMHDR, LRESULT* pResult); // 4.07: 0x41a8ad LVN_COLUMNCLICK 1331: toggle direction, sort
    //}}AFX_MSG
    DECLARE_MESSAGE_MAP() // 4.07: map 0x459ba8, GetMessageMap 0x41a3ad
  };
