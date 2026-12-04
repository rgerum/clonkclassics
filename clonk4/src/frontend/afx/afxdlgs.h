/* Port: mini MFC 4.2 for the Clonk 4 frontend: standard dialogs (afxdlgs.h) */

/* CFileDialog, CFontDialog, CPropertyPage and CPropertySheet with MFC
   4.2's interface. Package B implements them:
   - the property sheet is built by the port itself (no comctl32 sheet):
     a modal Win95-style dialog with a SysTabControl32, the pages as child
     dialogs, and OK/Cancel(/Apply/Help) buttons laid out as comctl32 did;
   - the file dialog is an own simple browser (afxwin32.h GetOpenFileName);
   - the font dialog lists the faces the frontend can draw. */

#pragma once

#include "afxwin.h"
#include "afxcmn.h"

class CCommonDialog : public CDialog
  {
  public:
    CCommonDialog(CWnd *pParentWnd);
  protected:
    virtual void OnOK();
    virtual void OnCancel();
  };

// Library: ctor 0x43d0a7, DoModal 0x43d219, GetPathName 0x43d2d6
class CFileDialog : public CCommonDialog
  {
  public:
    OPENFILENAME m_ofn; // open file parameter block
    CFileDialog(BOOL bOpenFileDialog, LPCTSTR lpszDefExt = NULL, LPCTSTR lpszFileName = NULL,
                DWORD dwFlags = OFN_HIDEREADONLY | OFN_OVERWRITEPROMPT,
                LPCTSTR lpszFilter = NULL, CWnd *pParentWnd = NULL); // 4.07 lib: 0x43d0a7
    virtual int DoModal();               // 4.07 lib: 0x43d219
    CString GetPathName() const;         // 4.07 lib: 0x43d2d6
    CString GetFileName() const;
    CString GetFileExt() const;
    CString GetFileTitle() const;
    BOOL GetReadOnlyPref() const { return m_ofn.Flags & OFN_READONLY ? TRUE : FALSE; }
    POSITION GetStartPosition() const { return (POSITION)m_ofn.lpstrFile; }
    CString GetNextPathName(POSITION &pos) const;
    // 4.07: the app has the destructor 0x41bd72 out of line (~CString of
    // m_strFilter, ~CDialog)
    virtual ~CFileDialog();
  protected:
    BOOL m_bOpenFileDialog;              // TRUE for file open, FALSE for file save
    CString m_strFilter;                 // filter string with '|' replaced by '\0'
    TCHAR m_szFileTitle[64];             // contains file title after return
    TCHAR m_szFileName[MAX_PATH];        // contains full path name after return
  };

// Library: ctor 0x43cd51, DoModal 0x43ce4f
class CFontDialog : public CCommonDialog
  {
  public:
    CHOOSEFONT m_cf;
    CFontDialog(LPLOGFONT lplfInitial = NULL, DWORD dwFlags = CF_EFFECTS | CF_SCREENFONTS,
                CDC *pdcPrinter = NULL, CWnd *pParentWnd = NULL); // 4.07 lib: 0x43cd51
    virtual int DoModal();               // 4.07 lib: 0x43ce4f
    void GetCurrentFont(LPLOGFONT lplf);
    // 4.07: 0x411466 is an out-of-line copy of GetFaceName in the app
    CString GetFaceName() const { return (LPCTSTR)m_cf.lpLogFont->lfFaceName; }
    CString GetStyleName() const { return m_cf.lpszStyle; }
    int GetSize() const { return m_cf.iPointSize; }    // tenths of a point
    COLORREF GetColor() const { return m_cf.rgbColors; }
    int GetWeight() const { return (int)m_cf.lpLogFont->lfWeight; }
    BOOL IsStrikeOut() const { return m_cf.lpLogFont->lfStrikeOut ? TRUE : FALSE; }
    BOOL IsUnderline() const { return m_cf.lpLogFont->lfUnderline ? TRUE : FALSE; }
    BOOL IsBold() const { return m_cf.lpLogFont->lfWeight == FW_BOLD ? TRUE : FALSE; }
    BOOL IsItalic() const { return m_cf.lpLogFont->lfItalic ? TRUE : FALSE; }
    virtual ~CFontDialog();
  protected:
    LOGFONT m_lf;                        // default LOGFONT to store the info
    TCHAR m_szStyleName[64];             // contains style name after return
  };

// 4.07: m_psp +0x5c, m_strCaption +0x84, m_bFirstSetActive (sizeof 0x8c).
// Library: ctor 0x447511, OnOK 0x447854, dtor 0x447617.
class CPropertyPage : public CDialog
  {
  public:
    CPropertyPage();
    CPropertyPage(UINT nIDTemplate, UINT nIDCaption = 0); // 4.07 lib: 0x447511
    CPropertyPage(LPCTSTR lpszTemplateName, UINT nIDCaption = 0);
    void Construct(UINT nIDTemplate, UINT nIDCaption = 0);
    void Construct(LPCTSTR lpszTemplateName, UINT nIDCaption = 0);

    PROPSHEETPAGE m_psp;                 // +0x5c

    void CancelToClose();
    void SetModified(BOOL bChanged = TRUE);
    LRESULT QuerySiblings(WPARAM wParam, LPARAM lParam);

    // Overridables
    virtual BOOL OnApply();
    virtual void OnReset();
    virtual void OnOK();                 // 4.07 lib: 0x447854 (called by the sheet for every activated page)
    virtual void OnCancel();
    virtual BOOL OnSetActive();
    virtual BOOL OnKillActive();
    virtual BOOL OnQueryCancel();
    virtual LRESULT OnWizardBack();
    virtual LRESULT OnWizardNext();
    virtual BOOL OnWizardFinish();

    virtual ~CPropertyPage();            // 4.07 lib: 0x447617
    virtual BOOL PreTranslateMessage(MSG *pMsg);

  protected:
    CString m_strCaption;                // +0x84
    BOOL m_bFirstSetActive;              // +0x88
    void CommonConstruct(LPCTSTR lpszTemplateName, UINT nIDCaption);
    virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT *pResult);
    void EndDialog(int nEndID);          // not CDialog::EndDialog: the sheet ends
    BOOL IsButtonEnabled(int iButton);
    afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
    DECLARE_MESSAGE_MAP()
    friend class CPropertySheet;
  };

// 4.07: m_psh +0x3c, m_pages +0x64, m_strCaption +0x78, m_pParentWnd,
// m_bStacked, m_bModeless (sizeof 0x88). Library: ctor 0x447b64, dtor
// 0x447c20, DoModal 0x447db0, AddPage 0x447fdf, SetActivePage 0x447fb7,
// OnInitDialog 0x4480a2.
class CPropertySheet : public CWnd
  {
  public:
    CPropertySheet();
    CPropertySheet(UINT nIDCaption, CWnd *pParentWnd = NULL, UINT iSelectPage = 0);
    CPropertySheet(LPCTSTR pszCaption, CWnd *pParentWnd = NULL, UINT iSelectPage = 0); // 4.07 lib: 0x447b64
    void Construct(UINT nIDCaption, CWnd *pParentWnd = NULL, UINT iSelectPage = 0);
    void Construct(LPCTSTR pszCaption, CWnd *pParentWnd = NULL, UINT iSelectPage = 0);
    BOOL Create(CWnd *pParentWnd = NULL, DWORD dwStyle = (DWORD)-1, DWORD dwExStyle = 0);

    PROPSHEETHEADER m_psh;               // +0x3c

    int GetPageCount() const;
    CPropertyPage *GetActivePage() const;
    int GetActiveIndex() const;
    CPropertyPage *GetPage(int nPage) const { return (CPropertyPage*)m_pages[nPage]; }
    int GetPageIndex(CPropertyPage *pPage);
    BOOL SetActivePage(int nPage);       // 4.07 lib: 0x447fb7
    BOOL SetActivePage(CPropertyPage *pPage);
    void SetTitle(LPCTSTR lpszText, UINT nStyle = 0);
    // 4.07: 0x4131d8 is an out-of-line copy of GetTabControl in the app
    CTabCtrl *GetTabControl() const { return (CTabCtrl*)CWnd::FromHandle((HWND)::SendMessage(m_hWnd, PSM_GETTABCONTROL, 0, 0)); }
    void SetWizardMode() { m_psh.dwFlags |= PSH_WIZARD; }
    void SetFinishText(LPCTSTR lpszText);
    void SetWizardButtons(DWORD dwFlags);
    void EnableStackedTabs(BOOL bStacked) { m_bStacked = bStacked; }

    virtual int DoModal();               // 4.07 lib: 0x447db0
    void AddPage(CPropertyPage *pPage);  // 4.07 lib: 0x447fdf
    void RemovePage(CPropertyPage *pPage);
    void RemovePage(int nPage);
    void EndDialog(int nEndID);
    BOOL PressButton(int nButton);

    virtual ~CPropertySheet();           // 4.07 lib: 0x447c20
    void CommonConstruct(CWnd *pParentWnd, UINT iSelectPage);
    virtual BOOL PreTranslateMessage(MSG *pMsg);
    virtual void BuildPropPageArray();
    virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
    virtual BOOL OnInitDialog();         // 4.07 lib: 0x4480a2
    virtual BOOL ContinueModal();
    virtual BOOL OnCmdMsg(UINT nID, int nCode, void *pExtra, AFX_CMDHANDLERINFO *pHandlerInfo);

  protected:
    CPtrArray m_pages;                   // +0x64 array of CPropertyPage pointers
    CString m_strCaption;                // +0x78 caption of the pseudo-dialog
    CWnd *m_pParentWnd;                  // +0x7c parent window of property sheet
    BOOL m_bStacked;                     // +0x80 EnableStackedTabs sets this
    BOOL m_bModeless;                    // +0x84 TRUE when Create called instead of DoModal

    afx_msg BOOL OnNcCreate(LPCREATESTRUCT);
    afx_msg LRESULT HandleInitDialog(WPARAM, LPARAM);
    afx_msg HBRUSH OnCtlColor(CDC *pDC, CWnd *pWnd, UINT nCtlColor);
    afx_msg LRESULT OnCommandHelp(WPARAM, LPARAM);
    afx_msg void OnClose();
    afx_msg void OnSysCommand(UINT nID, LPARAM);
    afx_msg LRESULT OnSetDefID(WPARAM, LPARAM);
    DECLARE_MESSAGE_MAP()
    friend class CPropertyPage;
  };

// Property sheet button IDs (MFC afxres.h)
#define AFX_IDC_TAB_CONTROL 0x3020
#define ID_APPLY_NOW        0x3021
#define ID_WIZBACK          0x3023
#define ID_WIZNEXT          0x3024
#define ID_WIZFINISH        0x3025
