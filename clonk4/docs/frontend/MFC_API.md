# MFC and CRT API used by the Clonk 4.07 frontend

`Clonk4.exe` links MFC 4.2 statically ("AfxWnd42s", non-AFXDLL, ANSI/_MBCS,
release build) and the multithreaded MSVC 5 C runtime. This is the exact API
that the frontend code (0x401000–0x41c600, plus the shared engine code up to
0x424400) uses. A replacement "mini MFC" for the port has to provide all of
it; nothing else from MFC is reached from app code. Addresses are in
`Clonk4.exe`; the names are in `names/Clonk4.exe.tsv`.

The list was built from every direct `call`/`jmp` from 0x401000–0x424400 into
the library code (0x424400 and up), the vtable slots that app classes
override, the message-map entries, and the Win32 calls/`SendMessage`
messages that inline MFC members (afxwin.inl, afxcmn.inl) compile to.

## Object layouts the app depends on

The app code reads these MFC members directly (inline functions), so a
replacement must either keep the layout or the reconstructed source must use
accessors instead:

| class | member | offset |
|---|---|---|
| CObject | vptr | +0x00 |
| CCmdTarget | m_dwRef, m_pOuterUnknown, m_xInnerUnknown, m_xDispatch, m_bResultExpected, m_xConnPtContainer | +0x04..+0x18 (sizeof 0x1c) |
| CWnd | m_hWnd | +0x1c |
| CWnd | m_hWndOwner, m_nFlags, m_pfnSuper, m_nModalResult, m_pDropTarget | +0x20..+0x30 |
| CWnd | m_pCtrlCont / m_pCtrlSite | +0x34 / +0x38 (sizeof CWnd 0x3c) |
| CDialog | m_nIDHelp, m_lpszTemplateName, m_hDialogTemplate, m_lpDialogTemplate, m_lpDialogInit, m_pParentWnd, m_hWndTop, m_pOccDialogInfo | +0x3c..+0x58 (sizeof 0x5c) |
| CPropertyPage | m_psp (PROPSHEETPAGE) at +0x5c, m_strCaption +0x84, m_bFirstSetActive | sizeof 0x8c |
| CPropertySheet | m_psh (PROPSHEETHEADER) +0x3c, m_pages (CPtrArray) +0x64, m_strCaption +0x78, m_pParentWnd, m_bStacked, m_bModeless | sizeof 0x88 |
| CWinApp | m_pszAppName +0x78, m_pszRegistryKey +0x7c, m_pszProfileName +0x90 | sizeof 0xc4 |
| CString | m_pchData → data after CStringData {nRefs (-0xc), nDataLength (-8), nAllocLength (-4)} | 4 bytes |
| CDC | m_hDC +4, m_hAttribDC +8, m_bPrinting +0xc | 0x10 |
| CPaintDC | m_hWnd +0x10, m_ps (PAINTSTRUCT) +0x14 | 0x54 |
| CGdiObject (CFont, CBrush, CBitmap, CPalette) | m_hObject +4 | 8 |
| CImageList | m_hImageList +4 | 8 |
| CMenu | m_hMenu +4 | 8 |
| CFileFind | m_pFoundInfo +4, m_pNextInfo +8, m_hContext +0xc, m_bGotLast +0x10, m_strRoot +0x14, m_chDirSeparator +0x18 | 0x1c |
| CArray/CStringArray/CUIntArray | vptr, m_pData +4, m_nSize +8, m_nMaxSize +0xc, m_nGrowBy +0x10 | 0x14 |
| AFX_MODULE_STATE | m_pCurrentWinApp +4 (AfxGetApp), m_hCurrentInstanceHandle +8, m_hCurrentResourceHandle +0xc (AfxGetResourceHandle) | |

## Message maps

Non-AFXDLL layout: `AFX_MSGMAP {const AFX_MSGMAP* pBaseMap; const AFX_MSGMAP_ENTRY* lpEntries;}`,
entries `{UINT nMessage, nCode, nID, nLastID; UINT nSig; AFX_PMSG pfn;}` (24
bytes), terminated by `{0,0,0,0,AfxSig_end,0}`. `GetMessageMap` is CCmdTarget
vtable slot 12. Macros and signatures that occur (AfxSig numbering of MFC 4.2):

| macro | message | AfxSig | uses |
|---|---|---|---|
| ON_WM_PAINT | WM_PAINT | vv (12) | 16 |
| ON_WM_ERASEBKGND | WM_ERASEBKGND | bD (1) | 21 |
| ON_WM_HELPINFO | WM_HELP | bHELPINFO (42) | 5 |
| ON_WM_CONTEXTMENU | WM_CONTEXTMENU | vWp (25) | 5 |
| ON_WM_SHOWWINDOW | WM_SHOWWINDOW | vbw = vww (14) | 3 |
| ON_WM_LBUTTONDOWN / UP, ON_WM_RBUTTONDOWN / UP / DBLCLK, ON_WM_MOUSEMOVE | | vwp (49) | 12 |
| ON_WM_NCLBUTTONDBLCLK | 0xa3 | vwp | 1 |
| ON_WM_NCHITTEST | WM_NCHITTEST | wp (34) | 1 |
| ON_WM_KEYDOWN | WM_KEYDOWN | vwww (16) | 2 |
| ON_WM_SETFOCUS / ON_WM_KILLFOCUS | | vW (23) | 2 |
| ON_WM_GETDLGCODE | WM_GETDLGCODE | wv (35) | 1 |
| ON_WM_PALETTECHANGED | WM_PALETTECHANGED | vW | 1 |
| ON_WM_QUERYNEWPALETTE | WM_QUERYNEWPALETTE | bv = wv | 1 |
| ON_MESSAGE(MM_MCINOTIFY, ...) | 0x3b9 | lwl (10) | 1 |
| ON_WM_DRAWITEM_REFLECT | WM_REFLECT_BASE+WM_DRAWITEM (0xbc2b) | vs (31) | 2 |
| ON_WM_CTLCOLOR_REFLECT | WM_REFLECT_BASE+WM_CTLCOLOR (0xbc19) | hDw (5) | 2 |
| ON_BN_CLICKED / ON_COMMAND | WM_COMMAND, code 0 | vv | 69 |
| ON_COMMAND_RANGE / ON_CONTROL_RANGE(BN_CLICKED) | WM_COMMAND, nID..nLastID | vw (13) | 2 |
| ON_EN_KILLFOCUS | WM_COMMAND, 0x200 | vv | 5 |
| ON_CBN_SELCHANGE | WM_COMMAND, 1 | vv | 1 |
| ON_CONTROL(7, id, ...) | WM_COMMAND, custom code 7 sent by the app's own slider/list controls | vv | 14 |
| ON_NOTIFY (UDN_DELTAPOS, TCN_SELCHANGE, LVN_ITEMCHANGED, LVN_COLUMNCLICK, LVN_KEYDOWN, NM_DBLCLK, TVN_SELCHANGED, TVN_ITEMEXPANDED) | WM_NOTIFY | vNMHDRpl (38) | 15 |
| ON_COMMAND(ID_HELP_FINDER, CWinApp::OnHelpFinder) | | vv | 1 |

The dispatch (CWnd::OnWndMsg, CCmdTarget::OnCmdMsg, reflection through
CWnd::OnChildNotify / ReflectChildNotify) must follow these signatures.

## Virtual functions the app overrides

Vtable slots (MFC 4.2 release; CObject 0–4, CCmdTarget 5–21, CWnd 22–47):

| slot | function | overridden in |
|---|---|---|
| 1 | destructor (scalar deleting) | every class |
| 2 | CObject::Serialize | the four CArray<> instantiations of CClonkApp |
| 12 | CCmdTarget::GetMessageMap | every CCmdTarget class |
| 22 | CWnd::PreSubclassWindow | 3 CStatic subclasses, 1 CListBox subclass |
| 35 | CWnd::DoDataExchange | all 21 CDialog and 8 CPropertyPage subclasses |
| 48 | CButton/CTabCtrl/CListBox/CComboBox::DrawItem (owner draw) | 4 classes |
| 49 | CComboBox::MeasureItem | 1 |
| 48 | CDialog::DoModal | CMessageDlg |
| 49 | CDialog::OnInitDialog | 18 dialogs, 7 pages |
| 51 | CDialog::OnOK | 11 dialogs (tab pages: empty), 7 pages |
| 52 | CDialog::OnCancel | 9 dialogs (tab pages: empty) |
| 50 | CPropertySheet::OnInitDialog | both sheets |
| 22 | CWinThread::InitInstance | CClonkApp |
| 28 | CWinThread::ExitInstance | CClonkApp |

Other slots called from the app through the base (so they must exist with
the same semantics): CWinApp::DoMessageBox (37, via AfxMessageBox),
CWinApp::DoWaitCursor (38, via Begin/EndWaitCursor), CWinApp::WinHelp (40),
CWnd::DestroyWindow (24), CWnd::DefWindowProc (42, via Default),
CWnd::DoDataExchange (35, via UpdateData), CPropertyPage::OnOK.

## Inline members used (compiled into app code)

These have no library address; they show up in the app as direct Win32
calls on `m_hWnd` (+0x1c) or `SendMessage` with the message below.

- CWnd: `SetFont`/`GetFont` (WM_SETFONT, 197 sites), `SetRedraw` (WM_SETREDRAW), `SetIcon` (WM_SETICON), `SendMessage`, `GetParent`, `GetClientRect`, `GetWindowRect`, `ScreenToClient`, `Invalidate`/`InvalidateRect`, `UpdateWindow`, `SetCapture`/`ReleaseCapture`, `GetFocus`, `GetDC`/`ReleaseDC`, `GetMenu`, `GetWindowLong`/`SetWindowLong` (style), `EnableWindow` on child handles
- CButton: `GetCheck` (BM_GETCHECK), `SetCheck` (BM_SETCHECK)
- CEdit: `SetMargins` (EM_SETMARGINS), `LimitText`
- CListBox: `AddString`, `DeleteString`, `ResetContent`, `GetCount`, `GetCurSel`, `SetCurSel`, `GetItemData`, `SetItemData`, `GetItemRect`, `SetItemHeight`, `SetColumnWidth`
- CComboBox: `AddString`, `GetCurSel`, `SetCurSel`, `SelectString`, `SetItemHeight`
- CListCtrl: `InsertItem(const LV_ITEM*)`, `DeleteAllItems`, `GetNextItem`, `SetColumnWidth`, `SetImageList`, `SortItems`, `GetSelectedCount`, `Update`, `EnsureVisible`; plus raw LVM_SETEXTENDEDLISTVIEWSTYLE (0x1036, not wrapped by MFC 4.2)
- CTreeCtrl: `GetNextItem`/`GetChildItem`/`GetNextSiblingItem`/`GetParentItem`/`GetSelectedItem`/`GetRootItem` (TVM_GETNEXTITEM), `SelectItem` (TVM_SELECTITEM), `SetImageList`, `DeleteItem`/`DeleteAllItems`
- CTabCtrl: `InsertItem`, `SetItem`, `GetItem`, `DeleteAllItems`, `GetItemRect`, `GetCurSel`, `SetCurSel`, `AdjustRect`, `GetRowCount`, `SetImageList`
- CSpinButtonCtrl: `SetRange` (UDM_SETRANGE)
- CHotKeyCtrl: `SetHotKey`, `GetHotKey`, `SetRules` (HKM_*)
- CRichEditCtrl: `StreamIn` (EM_STREAMIN), `HideSelection` (EM_HIDESELECTION)
- CPropertySheet: `GetTabControl` (PSM_GETTABCONTROL)
- CDC: `SelectObject(CFont*/CBitmap*/CBrush*/CPen*)` (via CDC::SelectGdiObject), `BitBlt`, `DrawEdge`, `DrawFocusRect`, `FrameRect`, `RealizePalette`, `GetDeviceCaps`, `GetTextExtent`, `CreateCompatibleDC`, `SelectPalette`, `StretchDIBits` (raw), `GetStockObject` (raw)
- CBitmap: `LoadBitmap`, `CreateCompatibleBitmap`; CPalette: `CreatePalette`; CMenu: `LoadMenu`, `GetSubMenu`, `EnableMenuItem`, `ModifyMenu`, `DeleteMenu`
- CImageList: `Add(CBitmap*, COLORREF)` (ImageList_AddMasked), `Draw` (ImageList_Draw), `GetImageCount`
- CRect/CPoint/CSize: `PtInRect`, `InflateRect`, `OffsetRect`, `CopyRect`, `SetRect`
- CWinApp: `LoadIcon` (LoadIconA on AfxGetResourceHandle()); globals `AfxGetApp()`, `AfxGetResourceHandle()`, `AfxGetInstanceHandle()`

Win32 functions the app calls directly (besides the inline members above):
GetUserNameA (registration), CreateMutexA/OpenMutexA (one instance),
CreateProcessA/WaitForSingleObject/GetExitCodeProcess/CloseHandle (engine
launch), ShellExecuteA, LoadLibraryA/GetProcAddress/FreeLibrary (language DLL,
RichEd32.dll), GetModuleFileNameA, GetCurrentDirectoryA, GetTempPathA,
GetWindowsDirectoryA, DeleteFileA, MoveFileA, CreateFileA, GetLocalTime,
FindResource/LoadResource/LockResource, LoadStringA, lstrcpyA/lstrcmpA/lstrlenA,
MulDiv, PlaySoundA, mciSendStringA (frontend MIDI), joyGetPosEx (game pad
test), GetFileVersionInfo*/VerQueryValueA (version display), the Reg* registry
functions (shared engine config code), MessageBoxA.

### MFC code compiled into the app's own range

Inline MFC members and template code that the compiler emitted out of line
in the app module (named in `names/Clonk4.exe.tsv`, so they look like app
functions): `AfxGetApp` (0x41be46), `CMenu::LoadMenu` (0x407965),
`CFontDialog::GetFaceName`, `CPropertySheet::GetTabControl`,
`CTabCtrl::SetImageList`, the scalar deleting destructors of CStatic, CEdit,
CButton, CListBox, CComboBox, CMenu, CSpinButtonCtrl, CHotKeyCtrl,
CListCtrl, CRichEditCtrl and CCheckListBox (their constructors are inline),
the CCheckListBox/CPalette/CFont vtables, and the four `CArray<>`
instantiations of CClonkApp (SetSize, RemoveAt, Serialize with
CArchive::Read/Write/ReadCount/WriteCount). A replacement needs these as
ordinary (inline or template) members.

## Out-of-line MFC functions called by the app

Call sites = direct `call`/`jmp` instructions from 0x401000–0x424400.

### Global functions and operators

| address | function | call sites |
|---|---|---|
| 0x44d80b | `AFX_MODULE_STATE* AfxGetModuleState() (thread-local _afxModuleThreadState->m_pModuleState or _afxBaseModuleState); +4 m_pCurrentWinApp, +0xc m_hCurrentResourceHandle` | 26 |
| 0x446cce | `int AfxMessageBox(LPCTSTR lpszText, UINT nType=MB_OK, UINT nIDHelp=0)` | 5 |
| 0x446cef | `int AFXAPI AfxMessageBox(UINT nIDPrompt, UINT nType=MB_OK, UINT nIDHelp=(UINT)-1)` | 18 |
| 0x446a61 | `void AFXAPI DDV_MaxChars(CDataExchange* pDX, CString const& value, int nChars)` | 9 |
| 0x446a35 | `void AFXAPI DDV_MinMaxInt(CDataExchange* pDX, int value, int minVal, int maxVal)` | 6 |
| 0x446960 | `void AFXAPI DDX_CBIndex(CDataExchange* pDX, int nIDC, int& index)` | 2 |
| 0x4468e0 | `void AFXAPI DDX_CBString(CDataExchange* pDX, int nIDC, CString& value)` | 1 |
| 0x4467fd | `void AFXAPI DDX_Check(CDataExchange* pDX, int nIDC, int& value)` | 35 |
| 0x446b09 | `void AFXAPI DDX_Control(CDataExchange* pDX, int nIDC, CWnd& rControl)` | 320 |
| 0x44684f | `void AFXAPI DDX_Radio(CDataExchange* pDX, int nIDC, int& value)` | 9 |
| 0x4467ab | `void AFXAPI DDX_Text(CDataExchange* pDX, int nIDC, CString& value)` | 27 |
| 0x44677c | `void AFXAPI DDX_Text(CDataExchange* pDX, int nIDC, int& value)` | 17 |
| 0x4429ef | `void operator delete(void*) (calls free)` | 118 |
| 0x4429b3 | `void* operator new(size_t)` | 37 |
| 0x442d3a | `CString operator+(const CString&, const CString&) (ConcatCopy)` | 45 |
| 0x442da0 | `CString operator+(const CString&, LPCTSTR)` | 53 |
| 0x442e14 | `CString operator+(LPCTSTR, const CString&)` | 13 |
| 0x43c710 | `CString operator+(const CString& string, TCHAR ch)` | 4 |
| 0x43c772 | `CString operator+(TCHAR ch, const CString& string)` | 1 |

### CArchive

| address | function | call sites |
|---|---|---|
| 0x445077 | `UINT Read(void* lpBuf, UINT nMax)` | 4 |
| 0x44537f | `DWORD ReadCount()` | 4 |
| 0x445185 | `void Write(const void* lpBuf, UINT nMax)` | 4 |
| 0x445351 | `void WriteCount(DWORD dwCount) (used by the CArray<> Serialize instantiations)` | 4 |

### CBrush

| address | function | call sites |
|---|---|---|
| 0x444e86 | `CBrush(int nIndex, COLORREF crColor)` | 1 |

### CButton

| address | function | call sites |
|---|---|---|
| 0x447110 | `virtual ~CButton()` | 10 |

### CCheckListBox

| address | function | call sites |
|---|---|---|
| 0x448529 | `int GetCheck(int nIndex)` | 3 |
| 0x4484ae | `void SetCheck(int nIndex, int nCheck)` | 3 |

### CCmdTarget

| address | function | call sites |
|---|---|---|
| 0x4426e4 | `AfxGetApp()->DoWaitCursor(1) (vtbl+0x98)` | 6 |
| 0x4426f9 | `AfxGetApp()->DoWaitCursor(-1)` | 7 |

### CComboBox

| address | function | call sites |
|---|---|---|
| 0x4472fa | `virtual ~CComboBox()` | 3 |

### CDC

| address | function | call sites |
|---|---|---|
| 0x444656 | `BOOL Attach(HDC hDC)` | 3 |
| 0x44458c | `CDC()` | 3 |
| 0x4473f3 | `void FillSolidRect(LPCRECT lpRect, COLORREF clr)` | 10 |
| 0x444640 | `static CDC* PASCAL FromHandle(HDC)` | 5 |
| 0x444791 | `static CGdiObject* PASCAL SelectGdiObject(HDC hDC, HGDIOBJ h)` | 6 |
| 0x444840 | `CPalette* SelectPalette(CPalette* pPalette, BOOL bForceBackground)` | 2 |
| 0x44489a | `int SetBkMode(int nBkMode) (m_hDC and m_hAttribDC)` | 4 |
| 0x4446be | `DeleteDC(Detach()) if m_hDC` | 3 |

### CDialog

| address | function | call sites |
|---|---|---|
| 0x43ed8d | `CDialog(UINT nIDTemplate, CWnd* pParentWnd)` | 21 |
| 0x43eac4 | `BOOL Create(LPCTSTR lpszTemplateName, CWnd* pParentWnd=NULL) (modeless; CreateIndirect); used via inline Create(UINT nIDTemplate, CWnd*)` | 2 |
| 0x43ee3b | `int DoModal()` | 13 |
| 0x43f141 | `virtual void OnCancel()` | 1 |
| 0x43f0c3 | `ExecuteDlgInit(m_lpDialogInit or m_lpszTemplateName), UpdateData(FALSE), GetDlgItem(ID_HELP)->ShowWindow` | 25 |
| 0x43f128 | `virtual void OnOK()` | 1 |
| 0x43ea86 | `FID single match; DestroyWindow if m_hWnd` | 30 |

### CEdit

| address | function | call sites |
|---|---|---|
| 0x447399 | `vtbl 0x45aebc (GetRuntimeClass -> "CEdit"); DestroyWindow; ~CWnd. Shared (identical-code folded) dtor of CStatic/CButton/CEdit/... subclasses` | 16 |

### CFileDialog

| address | function | call sites |
|---|---|---|
| 0x43d0a7 | `CFileDialog(BOOL bOpenFileDialog, LPCTSTR lpszDefExt=NULL, LPCTSTR lpszFileName=NULL, DWORD dwFlags=OFN_HIDEREADONLY|OFN_OVERWRITEPROMPT, LPCTSTR lpszFilter=NULL, CWnd* pParentWnd=NULL)` | 2 |
| 0x43d219 | `virtual int DoModal()` | 2 |
| 0x43d2d6 | `CString GetPathName() const` | 2 |

### CFileFind

| address | function | call sites |
|---|---|---|
| 0x42b18d | `m_pFoundInfo=m_pNextInfo=m_hContext=0, m_chDirSeparator='\\'` | 4 |
| 0x42b233 | `FID single match` | 2 |
| 0x42b27d | `BOOL FindFile(LPCTSTR pstrName=NULL, DWORD dwUnused=0)` | 5 |
| 0x42b4a2 | `virtual BOOL FindNextFile()` | 4 |
| 0x42b698 | `virtual CString GetFileName() const` | 8 |
| 0x42b571 | `virtual CString GetFilePath() const` | 1 |
| 0x42b1f1 | `Close(); ~m_strRoot` | 4 |

### CFont

| address | function | call sites |
|---|---|---|
| 0x44741d | `BOOL CreatePointFontIndirect(const LOGFONT* lpLogFont, CDC* pDC=NULL)` | 2 |

### CFontDialog

| address | function | call sites |
|---|---|---|
| 0x43cd51 | `CFontDialog(LPLOGFONT lplfInitial=NULL, DWORD dwFlags=CF_EFFECTS|CF_SCREENFONTS, CDC* pdcPrinter=NULL, CWnd* pParentWnd=NULL)` | 2 |
| 0x43ce4f | `virtual int DoModal()` | 2 |

### CGdiObject

| address | function | call sites |
|---|---|---|
| 0x444dcf | `BOOL Attach(HGDIOBJ hObject)` | 4 |
| 0x444e26 | `BOOL DeleteObject()` | 12 |
| 0x444db9 | `static CGdiObject* PASCAL FromHandle(HGDIOBJ)` | 1 |

### CHotKeyCtrl

| address | function | call sites |
|---|---|---|
| 0x42acfb | `virtual ~CHotKeyCtrl()` | 11 |

### CImageList

| address | function | call sites |
|---|---|---|
| 0x42ae14 | `vtbl -> "CImageList", m_hImageList=0` | 13 |
| 0x42af66 | `BOOL Create(int cx,int cy,UINT nFlags,int nInitial,int nGrow)` | 2 |
| 0x42af8e | `BOOL Create(LPCTSTR lpszBitmapID, int cx, int nGrow, COLORREF crMask)` | 9 |
| 0x42af0a | `BOOL DeleteImageList()` | 2 |
| 0x42af34 | `static CImageList* PASCAL FromHandle(HIMAGELIST)` | 8 |
| 0x42ae3d | `DeleteImageList` | 14 |

### CListBox

| address | function | call sites |
|---|---|---|
| 0x44727f | `void GetText(int nIndex, CString& rString) const` | 1 |
| 0x4472c2 | `UINT ItemFromPoint(CPoint pt, BOOL& bOutside) const` | 2 |
| 0x44719e | `virtual ~CListBox()` | 5 |

### CListCtrl

| address | function | call sites |
|---|---|---|
| 0x42aa8a | `DWORD GetItemData(int nItem) const` | 6 |
| 0x42a9e9 | `int InsertColumn(int nCol, LPCTSTR lpszColumnHeading, int nFormat=LVCFMT_LEFT, int nWidth=-1, int nSubItem=-1)` | 15 |
| 0x42aa3c | `BOOL SetItem(int nItem, int nSubItem, UINT nMask, LPCTSTR lpszItem, int nImage, UINT nState, UINT nStateMask, LPARAM lParam)` | 15 |
| 0x42a9b1 | `virtual ~CListCtrl()` | 4 |

### CMapPtrToPtr

| address | function | call sites |
|---|---|---|
| 0x43e531 | `CMapPtrToPtr(int nBlockSize=10)` | 0 |

### CMapStringToString

| address | function | call sites |
|---|---|---|
| 0x43e22a | `CMapStringToString(int nBlockSize=10)` | 1 |
| 0x43e3c4 | `BOOL Lookup(LPCTSTR key, CString& rValue) const` | 1 |
| 0x43e3ea | `CString& operator[](LPCTSTR key)` | 1 |
| 0x43e2c7 | `RemoveAll` | 1 |

### CMenu

| address | function | call sites |
|---|---|---|
| 0x4439ef | `BOOL Attach(HMENU hMenu)` | 1 |
| 0x443a46 | `BOOL DestroyMenu()` | 6 |
| 0x4439bd | `static CMenu* PASCAL FromHandle(HMENU)` | 6 |
| 0x440218 | `BOOL TrackPopupMenu(UINT nFlags, int x, int y, CWnd* pWnd, LPCRECT lpRect=0)` | 5 |

### CPaintDC

| address | function | call sites |
|---|---|---|
| 0x444c7c | `CPaintDC(CWnd* pWnd)` | 16 |
| 0x444cee | `EndPaint, Detach` | 16 |

### CPropertyPage

| address | function | call sites |
|---|---|---|
| 0x447511 | `CPropertyPage(UINT nIDTemplate, UINT nIDCaption=0)` | 8 |
| 0x447854 | `virtual void OnOK()` | 7 |
| 0x447617 | `Cleanup, GlobalFree(m_hDialogTemplate?), ~m_strCaption (+0x84), ~CDialog` | 9 |

### CPropertySheet

| address | function | call sites |
|---|---|---|
| 0x447fdf | `void AddPage(CPropertyPage* pPage)` | 8 |
| 0x447b64 | `CPropertySheet(LPCTSTR pszCaption, CWnd* pParentWnd=NULL, UINT iSelectPage=0)` | 2 |
| 0x447db0 | `virtual int DoModal()` | 2 |
| 0x4480a2 | `virtual BOOL OnInitDialog()` | 2 |
| 0x447fb7 | `BOOL SetActivePage(int nPage)` | 2 |
| 0x447c20 | `delete[] m_psh.ppsp(+0x5c), ~m_strCaption, ~m_pages, ~CWnd` | 2 |

### CRichEditCtrl

| address | function | call sites |
|---|---|---|
| 0x42b711 | `void SetSel(long nStartChar, long nEndChar)` | 2 |
| 0x42b73a | `BOOL SetSelectionCharFormat(CHARFORMAT& cf)` | 1 |
| 0x42addc | `virtual ~CRichEditCtrl()` | 2 |

### CSpinButtonCtrl

| address | function | call sites |
|---|---|---|
| 0x42acc3 | `virtual ~CSpinButtonCtrl()` | 6 |

### CStatic

| address | function | call sites |
|---|---|---|
| 0x4470d8 | `virtual ~CStatic()` | 54 |

### CString

| address | function | call sites |
|---|---|---|
| 0x442a00 | `CString()` | 91 |
| 0x442a10 | `CString(const CString& stringSrc) (refcount copy)` | 40 |
| 0x442bb9 | `CString(LPCTSTR lpsz) (HIWORD==0 -> LoadString)` | 34 |
| 0x442ad6 | `void Empty()` | 3 |
| 0x43c9a0 | `int ReverseFind(TCHAR ch) const` | 5 |
| 0x43cc67 | `void AFX_CDECL Format(LPCTSTR lpszFormat, ...) -> FormatV` | 35 |
| 0x43cc7a | `void AFX_CDECL Format(UINT nFormatID, ...)` | 35 |
| 0x442f3b | `LPTSTR GetBuffer(int nMinBufLength)` | 2 |
| 0x43c8ff | `CString Left(int nCount) const` | 8 |
| 0x443a5c | `BOOL LoadString(UINT nID)` | 1 |
| 0x43c7d4 | `CString Mid(int nFirst) const -> Mid(nFirst, GetLength()-nFirst)` | 5 |
| 0x43c7f7 | `CString Mid(int nFirst, int nCount) const` | 4 |
| 0x442f8a | `void ReleaseBuffer(int nNewLength=-1)` | 2 |
| 0x43c882 | `CString Right(int nCount) const` | 1 |
| 0x442fd2 | `void SetAt(int nIndex, TCHAR ch)` | 4 |
| 0x43c976 | `CString SpanExcluding(LPCTSTR lpszCharSet) const` | 1 |
| 0x43cd0c | `void TrimLeft()` | 1 |
| 0x43ccc3 | `void TrimRight()` | 1 |
| 0x442c93 | `const CString& operator=(LPCTSTR lpsz)` | 37 |
| 0x442c44 | `const CString& operator=(const CString& stringSrc)` | 63 |
| 0x442f23 | `const CString& operator+=(const CString& string)` | 11 |
| 0x442ee7 | `const CString& operator+=(LPCTSTR lpsz)` | 9 |
| 0x442b4b | `InterlockedDecrement nRefs (data-0xc) unless _afxPchNil, delete` | 484 |

### CStringArray

| address | function | call sites |
|---|---|---|
| 0x43dd62 | `vtbl -> "CStringArray"` | 7 |
| 0x43df4e | `void SetAtGrow(int nIndex, LPCTSTR newElement)` | 10 |
| 0x43ddfb | `void SetSize(int nNewSize, int nGrowBy=-1)` | 1 |
| 0x43dd95 | `DestructElements + delete[] m_pData` | 7 |

### CTabCtrl

| address | function | call sites |
|---|---|---|
| 0x42ad39 | `virtual ~CTabCtrl()` | 1 |

### CTimeSpan

| address | function | call sites |
|---|---|---|
| 0x43cf7b | `CString Format(LPCTSTR pFormat) const` | 1 |

### CTreeCtrl

| address | function | call sites |
|---|---|---|
| 0x42ab68 | `DWORD GetItemData(HTREEITEM hItem) const` | 1 |
| 0x42ac38 | `HTREEITEM HitTest(CPoint pt, UINT* pFlags=NULL) const` | 1 |
| 0x42abe4 | `HTREEITEM InsertItem(UINT nMask, LPCTSTR lpszItem, int nImage, int nSelectedImage, UINT nState, UINT nStateMask, LPARAM lParam, HTREEITEM hParent, HTREEITEM hInsertAfter)` | 3 |
| 0x42ab96 | `BOOL SetItem(HTREEITEM hItem, UINT nMask, LPCTSTR lpszItem, int nImage, int nSelectedImage, UINT nState, UINT nStateMask, LPARAM lParam)` | 5 |
| 0x42ab30 | `virtual ~CTreeCtrl()` | 1 |

### CUIntArray

| address | function | call sites |
|---|---|---|
| 0x43dbae | `vtbl -> "CUIntArray"` | 1 |
| 0x43dd3b | `void SetAtGrow(int nIndex, UINT newElement)` | 1 |
| 0x43dbe1 | `delete[] m_pData` | 1 |

### CWinApp

| address | function | call sites |
|---|---|---|
| 0x44cddb | `CWinApp(LPCTSTR lpszAppName=NULL)` | 1 |
| 0x44d096 | `SaveStdProfileSettings unless m_pCmdInfo->m_nShellCommand==AppUnregister; m_lpfnDaoTerm; return m_msgCur.wParam` | 1 |
| 0x44d2ff | `UINT GetProfileInt(LPCTSTR lpszSection, LPCTSTR lpszEntry, int nDefault)` | 49 |
| 0x44d36b | `CString GetProfileString(LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszDefault=NULL)` | 14 |
| 0x446e40 | `void OnHelpFinder()` | 0 |
| 0x44d1ed | `void SetRegistryKey(LPCTSTR lpszRegistryKey)` | 1 |
| 0x446e4d | `BOOL WriteProfileInt(LPCTSTR lpszSection, LPCTSTR lpszEntry, int nValue)` | 47 |
| 0x446ec2 | `BOOL WriteProfileString(LPCTSTR lpszSection, LPCTSTR lpszEntry, LPCTSTR lpszValue)` | 10 |
| 0x44cf25 | `deletes m_pDocManager, m_pRecentFileList, frees m_hDevMode/m_hDevNames, GlobalDeleteAtom` | 1 |

### CWnd

| address | function | call sites |
|---|---|---|
| 0x43f334 | `CWnd()` | 103 |
| 0x441a7d | `void CenterWindow(CWnd* pAlternateOwner = NULL)` | 3 |
| 0x44207f | `void CheckRadioButton(int nIDFirst, int nIDLast, int nIDCheck)` | 3 |
| 0x43f5f4 | `LRESULT Default()` | 4 |
| 0x43ff99 | `virtual BOOL DestroyWindow() (CWnd vtable slot 24)` | 1 |
| 0x442358 | `BOOL EnableWindow(BOOL bEnable)` | 72 |
| 0x43f69f | `static CWnd* PASCAL FromHandle(HWND)` | 13 |
| 0x447148 | `int GetCheckedRadioButton(int nIDFirstButton, int nIDLastButton)` | 2 |
| 0x44226b | `int GetDlgCtrlID() const` | 4 |
| 0x4420b1 | `CWnd* GetDlgItem(int nID) const` | 16 |
| 0x44011e | `void GetWindowText(CString& rString) const` | 5 |
| 0x44233d | `BOOL IsWindowEnabled() const` | 2 |
| 0x4421c6 | `BOOL ModifyStyleEx(DWORD dwRemove, DWORD dwAdd, UINT nFlags=0)` | 2 |
| 0x442286 | `void MoveWindow(int x,int y,int nWidth,int nHeight,BOOL bRepaint=TRUE)` | 14 |
| 0x43ff87 | `empty virtual (slot 22 of CWnd vtables; COMDAT-folded empty 'ret')` | 2 |
| 0x44237f | `CWnd* SetFocus()` | 5 |
| 0x4421fa | `void SetWindowText(LPCTSTR lpszString)` | 27 |
| 0x442316 | `BOOL ShowWindow(int nCmdShow) (m_pCtrlSite check)` | 77 |
| 0x4419c4 | `BOOL UpdateData(BOOL bSaveAndValidate=TRUE)` | 11 |

## C runtime (MSVC 5, multithreaded libcmt)

| address | function | call sites |
|---|---|---|
| 0x42bd20 | `__EH_prolog`: C++ EH frame setup (ExceptionList = frame) | 235 |
| 0x42e720 | `_chdir`: int _chdir(const char*): SetCurrentDirectoryA + "=X:" env var | 1 |
| 0x42bf30 | `_chkstk`: _alloca_probe (same bytes as Clonk.c4x 0x435900) | 30 |
| 0x42c560 | `_chmod`: int _chmod(const char*, int mode): Get/SetFileAttributes (FILE_ATTRIBUTE_READONLY unless _S_IWRITE) | 6 |
| 0x42d430 | `_filelength`: long _filelength(int fd): _lseek(fd,0,SEEK_CUR/SEEK_END) | 2 |
| 0x43c570 | `_fileno`: int _fileno(FILE*): stream->_file (+0x10) | 1 |
| 0x42ded0 | `_findclose`: int _findclose(long): FindClose | 8 |
| 0x42dc80 | `_findfirst`: long _findfirst(const char*, struct _finddata_t*) | 7 |
| 0x42ddb0 | `_findnext`: int _findnext(long, struct _finddata_t*) | 4 |
| 0x42d2f0 | `_fread_lk`: unlocked fread (same bytes as Clonk.c4x fread 0x4364e0) | 0 |
| 0x42d56c | `_ftol`: __ftol (same bytes as Clonk.c4x 0x4352c0) | 3 |
| 0x42e8c0 | `_fwrite_lk`: unlocked fwrite (same bytes as Clonk.c4x fwrite 0x436620) | 0 |
| 0x42e580 | `_getcwd`: char* _getcwd(char*, int): _ENV_LOCK + _getdcwd(0,...) | 1 |
| 0x42bd40 | `_mbscmp`: int _mbscmp(const uchar*,const uchar*) (MBCS ctype table, _MB_CP_LOCK 0x19); used by CString::Compare/operator== | 21 |
| 0x42c810 | `_mbsicmp`: int _mbsicmp(const uchar*,const uchar*) (stricmp under _MBCS; CString::CompareNoCase) | 5 |
| 0x42ce80 | `_mbsstr`: uchar* _mbsstr(const uchar*,const uchar*) (falls back to strstr when not MBCS codepage); CString::Find(LPCTSTR) | 2 |
| 0x42e550 | `_mkdir`: int _mkdir(const char*): CreateDirectoryA | 2 |
| 0x42e800 | `_rmdir`: int _rmdir(const char*): RemoveDirectoryA | 1 |
| 0x42c5b0 | `_strdup`: char* _strdup(const char*) (strlen + malloc + copy) | 1 |
| 0x42e180 | `_utime`: int _utime(const char*, struct _utimbuf*) (same bytes as Clonk.c4x 0x435fd0) | 1 |
| 0x42d4e0 | `abs`: int abs(int) | 2 |
| 0x42c390 | `atexit`: int atexit(void(*)(void)): _onexit(f)==NULL ? -1 : 0 (same bytes as Clonk.c4x atexit 0x436830); registers global object destructors | 3 |
| 0x42d640 | `atoi`: int atoi(const char*) -> atol (0x42d5a0) | 1 |
| 0x42d5a0 | `atol`: long atol(const char*) | 0 |
| 0x42c670 | `fclose`: int fclose(FILE*) (locked) | 6 |
| 0x42e830 | `fgetc`: int fgetc(FILE*) (locked) | 3 |
| 0x42c720 | `fgets`: char* fgets(char*, int, FILE*) | 2 |
| 0x42c7f0 | `fopen`: FILE* fopen(const char*, const char*) -> _fsopen(..., _SH_DENYNO) (same bytes as Clonk.c4x 0x435580) | 7 |
| 0x42d2b0 | `fread`: size_t fread(void*, size_t, size_t, FILE*) (locked wrapper of _fread_lk 0x42d2f0) | 2 |
| 0x42c600 | `free`: void free(void*) (_HEAP_LOCK 9, small-block heap, HeapFree) | 1 |
| 0x42e880 | `fwrite`: size_t fwrite(const void*, size_t, size_t, FILE*) (locked wrapper of _fwrite_lk 0x42e8c0 = Clonk.c4x fwrite) | 1 |
| 0x42bf60 | `memcpy`: void* memcpy(void*,const void*,size_t) (overlap-safe MSVC memcpy/memmove code) | 14 |
| 0x42ca70 | `memmove`: void* memmove(void*,const void*,size_t) | 1 |
| 0x42c2a0 | `memset`: FID _memset | 19 |
| 0x42e330 | `pow`: double pow(double, double) (same bytes as Clonk.c4x 0x436d20) | 1 |
| 0x42dc20 | `printf`: int printf(const char*, ...): _stbuf/_output(stdout 0x46dfc0) | 13 |
| 0x42c400 | `rand`: int rand(): ptd->_holdrand*214013+2531011 | 12 |
| 0x42e7c0 | `rename`: int rename(const char*, const char*): MoveFileA | 1 |
| 0x42d860 | `rewind`: void rewind(FILE*): _flush, clear _IOERR|_IOEOF, _lseek(fd,0,0) (locked) | 3 |
| 0x42dbb0 | `sprintf`: int sprintf(char*, const char*, ...) (same bytes as Clonk.c4x 0x435f60) | 11 |
| 0x42c3f0 | `srand`: void srand(unsigned): ptd->_holdrand = seed | 1 |
| 0x42d4f0 | `strlen`: FID _strlen | 2 |
| 0x42be40 | `strtok`: char* strtok(char*, const char*): 32-byte delimiter bitmap, per-thread _token (ptd+0x18) | 1 |
| 0x42d8e0 | `strtol`: long strtol(const char*, char**, int) (same bytes as Clonk.c4x 0x436a70) | 2 |
| 0x42c430 | `time`: time_t time(time_t*): GetLocalTime/GetTimeZoneInformation | 2 |

## zlib 1.0.4 (used only by the shared C4Group code)

| address | function | call sites |
|---|---|---|
| 0x424ca0 | `gzclose`: int gzclose(gzFile) (zlib 1.0.4) | 3 |
| 0x424400 | `gzopen`: gzFile gzopen(const char* path, const char* mode) -> gz_open(path, mode, -1) (zlib 1.0.4) | 4 |
| 0x4248f0 | `gzread`: int gzread(gzFile, voidp, unsigned) (zlib 1.0.4) | 3 |
| 0x424af0 | `gzwrite`: int gzwrite(gzFile, const voidp, unsigned) (zlib 1.0.4) | 1 |

## Import thunks

| address | function | call sites |
|---|---|---|
| 0x43c3c6 | `GetFileVersionInfoA_thunk`: jmp [GetFileVersionInfoA] (import thunk, VERSION.dll) | 1 |
| 0x43c3cc | `GetFileVersionInfoSizeA_thunk`: jmp [GetFileVersionInfoSizeA] (import thunk, VERSION.dll) | 1 |
| 0x43c3c0 | `VerQueryValueA_thunk`: jmp [VerQueryValueA] (import thunk, VERSION.dll) | 2 |
