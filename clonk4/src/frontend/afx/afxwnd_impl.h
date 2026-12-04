/* Port: the window system behind the mini MFC (internal; packages A and B) */

/* The app never includes this header. It is the contract between the afx
   core (package A: windows, messages, dialogs, GDI, the basic controls,
   menus, the SDL window) and the common controls and dialogs (package B),
   and the hooks for the test harness (package F). docs/frontend/AFX.md
   describes the model; in short:

   - HWND points to an HWND__ (below). Top-level windows (no WS_CHILD) own a
     32-bit backing surface of their window rect; children draw into their
     top-level's surface through DCs clipped to their visible client rect.
   - "Screen" coordinates are the SDL window's logical pixels. The SDL
     window shows the desktop window (the bottom-most visible top-level
     window without an owner, normally the main dialog) without its frame
     (the OS title bar shows its caption) and all other visible top-level
     windows (owned dialogs, message boxes, menus, drop-down lists) on top
     with Win95 frames, in z-order.
   - One thread, one message queue. SDL events become posted input
     messages; SendMessage calls the window procedure directly; WM_PAINT
     and WM_TIMER are generated when the queue is empty, as in Win32. After
     the paints, the composed picture is presented if anything changed.

   Owners: everything declared here is package A, unless its section or
   line is marked (B) or (F). */

#pragma once

#include "afxwin.h"

#include <string>
#include <vector>

//==================================================================================
// Surfaces (B)
//==================================================================================

// A 32-bit surface, pixels 0x00RRGGBB, rows top-down, Pitch in pixels
struct AfxSurface
  {
  int Wdt, Hgt, Pitch;
  DWORD *Pixels;
  BOOL fOwned;
  };

AfxSurface *AfxSurfaceCreate(int iWdt, int iHgt);
void AfxSurfaceResize(AfxSurface *pSfc, int iWdt, int iHgt); // keeps the top-left contents
void AfxSurfaceDestroy(AfxSurface *pSfc);
// COLORREF (0x00BBGGRR, PALETTEINDEX/PALETTERGB resolved) <-> pixel
inline DWORD AfxColorToPixel(COLORREF cr) { return ((cr & 0xff) << 16) | (cr & 0xff00) | ((cr >> 16) & 0xff); }
inline COLORREF AfxPixelToColor(DWORD px) { return ((px & 0xff) << 16) | (px & 0xff00) | ((px >> 16) & 0xff); }

//==================================================================================
// GDI objects and DCs (B)
//==================================================================================

// Every GDI handle the frontend creates points to an AfxGdiObject. A
// handle that is not registered (AfxGdiLookup returns NULL) is an engine
// HBITMAP (StdDDrawPort.h HBITMAP__: an 8-bit DIB from C4Group::ReadDDBSection,
// e.g. C4Def::Image); SelectObject/ImageList_Add convert it on use.
struct AfxGdiObject
  {
  DWORD nType;      // OBJ_PEN, OBJ_BRUSH, OBJ_FONT, OBJ_BITMAP, OBJ_PAL, OBJ_REGION
  BOOL fStock;      // GetStockObject: DeleteObject does nothing
  virtual ~AfxGdiObject() {}
  };
struct AfxPen : AfxGdiObject
  {
  int iStyle, iWidth;
  COLORREF crColor;
  };
struct AfxBrush : AfxGdiObject
  {
  UINT nStyle;      // BS_SOLID, BS_NULL, BS_HATCHED, BS_PATTERN
  COLORREF crColor;
  int iHatch;
  struct AfxBitmap *pPattern;
  int iSysColor;    // GetSysColorBrush: the COLOR_ index, else -1
  };
// The frontend's fonts are the engine's bitmap font (StdFontData, through
// FontGetGlyph) at an integer scale, normal or bold (drawn twice, 1 px
// apart). Face names are kept but all map to that font.
struct AfxFont : AfxGdiObject
  {
  LOGFONT lf;
  int iScale;       // glyph pixel size
  int iHeight;      // cell height in pixels (tmHeight)
  int iAscent;
  BOOL fBold;
  };
struct AfxBitmap : AfxGdiObject
  {
  AfxSurface *pSurface; // 32 bit; DIBs are converted when created
  HDC hdcSelected;      // the memory DC it is selected into
  };
struct AfxPalette : AfxGdiObject
  {
  std::vector<PALETTEENTRY> Entries; // realized as identity on 32-bit surfaces
  };
struct AfxRgn : AfxGdiObject
  {
  std::vector<RECT> Rects; // a union of rectangles
  };

AfxGdiObject *AfxGdiLookup(HGDIOBJ h);      // NULL if not a frontend object
void AfxGdiRegister(AfxGdiObject *pObj);    // called by the Create* functions
void AfxGdiUnregister(AfxGdiObject *pObj);
// The 32-bit bitmap of a handle, converting an engine HBITMAP__ (cached
// until the engine bitmap is deleted by DeleteBitmap)
AfxBitmap *AfxBitmapFromHandle(HBITMAP hbm);
// A 32-bit bitmap from a packed DIB (BITMAPINFOHEADER, colours, bits;
// 1/4/8/24 bit, BI_RGB or BI_RLE8): LoadBitmap, CreateDIBitmap, (B) image lists
AfxBitmap *AfxBitmapFromDIB(const BITMAPINFO *pbmi, const void *pBits);

// An icon or cursor (LoadIcon, LoadCursor, LoadImage, ImageList_GetIcon).
// pImage holds the picture; a pixel with a non-zero high byte
// (AFX_PIXEL_TRANSPARENT) is transparent. Icons and cursors that LoadIcon/
// LoadCursor give for a NULL instance have nStockId (IDI_*/IDC_* number).
#define AFX_PIXEL_TRANSPARENT 0xFF000000
struct HICON__
  {
  int cx, cy;
  BOOL fCursor;
  POINT ptHotspot;
  UINT nStockId;
  BOOL fShared;          // from a resource or stock: DestroyIcon does nothing
  AfxSurface *pImage;
  };

// A device context
struct HDC__
  {
  AfxSurface *pSurface;  // the target: a top-level window's surface or a memory DC's bitmap
  HWND hWnd;             // window DCs: the window (GetDC, BeginPaint, GetWindowDC)
  BOOL fMemory;          // CreateCompatibleDC
  POINT ptOrigin;        // device (0,0) in surface coordinates (window client or window origin)
  POINT ptViewportOrg;   // SetViewportOrgEx, added to ptOrigin
  RECT rcClip;           // in surface coordinates; drawing never leaves it
  RECT rcClipBase;       // the window's visible rect (SelectClipRgn(NULL) returns here)
  HPEN hPen;
  HBRUSH hBrush;
  HFONT hFont;
  HBITMAP hBitmap;       // memory DCs: the selected bitmap (a 1x1 stock bitmap at first)
  HPALETTE hPalette;
  COLORREF crText, crBk;
  int iBkMode, iROP2, iStretchMode;
  UINT nTextAlign;
  POINT ptPos;           // MoveTo/LineTo
  std::vector<HDC__> SavedStates; // SaveDC/RestoreDC
  };

// DC for a window: fClient selects the client area; prcClip (client or
// window coordinates) narrows the clip further (BeginPaint: the update rect)
HDC AfxCreateWindowDC(HWND hWnd, BOOL fClient, const RECT *prcClip);
void AfxReleaseWindowDC(HDC hDC);

// Text in the frontend font (used by every control's painting)
void AfxTextExtent(HFONT hFont, const char *szText, int iLen, SIZE *pSize);
void AfxDrawTextLine(HDC hDC, int iX, int iY, const char *szText, int iLen, const RECT *prcClip);
HFONT AfxGetDefaultGuiFont(BOOL fBold = FALSE); // "MS Sans Serif" 8 pt (DEFAULT_GUI_FONT)

// Win95 3D drawing helpers shared by the controls
void AfxDraw3dFrame(HDC hDC, const RECT &rc, BOOL fSunken, BOOL fThick); // buttons, edits
void AfxDrawCheckBox(HDC hDC, const RECT &rc, UINT nState);   // DFCS_BUTTONCHECK/RADIO states
void AfxDrawScrollArrow(HDC hDC, const RECT &rc, UINT nState);

//==================================================================================
// Windows
//==================================================================================

struct AfxWndClass
  {
  std::string strName;   // compared without case
  UINT style;
  WNDPROC lpfnWndProc;
  int cbWndExtra;
  HINSTANCE hInstance;
  HICON hIcon;
  HCURSOR hCursor;
  HBRUSH hbrBackground;  // COLOR_x+1 values are system colour brushes
  };

// The built-in classes. Package A: "Button", "Static", "Edit", "ListBox",
// "ComboBox", "ComboLBox" (the drop-down list), "ScrollBar", "#32770"
// (dialogs), "#32768" (popup menus), "AfxWnd" (AfxRegisterWndClass).
// Package B: WC_TABCONTROL, WC_LISTVIEW, WC_HEADER, WC_TREEVIEW,
// UPDOWN_CLASS, HOTKEY_CLASS, RICHEDIT_CLASS and the sheet/file dialog
// classes it needs; registered by AfxRegisterCommonControls (B), which
// InitCommonControls and AfxWinInit call.
void AfxRegisterStandardClasses();
void AfxRegisterCommonControls(); // (B)
const AfxWndClass *AfxFindWndClass(LPCSTR lpszClassName);

// The internal window object
struct HWND__
  {
  const AfxWndClass *pClass;
  WNDPROC pfnWndProc;        // the current window procedure (subclassing replaces it)
  DLGPROC pfnDlgProc;        // dialogs (DWL_DLGPROC)
  HWND__ *pParent;           // WS_CHILD windows: the parent; else NULL
  HWND__ *pOwner;            // top-level windows: the owner (GW_OWNER)
  std::vector<HWND__*> Children; // z-order, top first (the first created child is on top)
  DWORD dwStyle, dwExStyle;
  UINT_PTR nID;              // children: the control ID; top-level: HMENU
  HINSTANCE hInstance;
  RECT rcWindow;             // screen coordinates
  RECT rcClient;             // screen coordinates
  std::string strText;
  HFONT hFont;               // WM_SETFONT (stored by DefWindowProc for the controls)
  HICON hIcon[2];            // WM_SETICON small/big
  HMENU hMenu;               // top-level: the menu bar
  LONG_PTR lUserData;        // GWL_USERDATA
  LONG_PTR lMsgResult;       // DWL_MSGRESULT
  LONG_PTR lDlgUser;         // DWL_USER
  std::vector<LONG_PTR> Extra; // cbWndExtra
  void *pCtrlData;           // a control's state, owned by its window procedure
  CWnd *pCWnd;               // the permanent CWnd (MFC's handle map)
  // Painting
  RECT rcUpdate;             // client coordinates; empty when valid
  BOOL fEraseBkgnd;
  BOOL fNcPaint;
  BOOL fNoRedraw;            // WM_SETREDRAW FALSE
  // State
  BOOL fDestroying;
  BOOL fDialog;              // created from a dialog template
  int iDlgResult;            // EndDialog
  BOOL fEndDialog;
  HWND__ *pDefButton;        // dialogs: the current default push button
  HWND__ *pLastFocus;        // dialogs: focus to restore on activation
  // Scroll bars (WS_HSCROLL/WS_VSCROLL)
  SCROLLINFO siHorz, siVert;
  // Top-level windows only
  AfxSurface *pSurface;      // backing store of rcWindow
  };

// Top-level windows in z-order, bottom first
std::vector<HWND> &AfxTopLevelWindows();
// The desktop window: the bottom-most visible top-level window without an
// owner. It defines the SDL window's size and is drawn without frame.
HWND AfxGetDesktopWnd();
BOOL AfxIsDesktopWnd(HWND hWnd);
// Non-client metrics of a window (frame, caption, menu bar, client edge,
// scroll bars); rcClient = rcWindow minus these
void AfxCalcClientRect(HWND hWnd, const RECT &rcWindow, RECT &rcClient);
// The window under a screen point (visible, enabled or not) and the hit
// test (WM_NCHITTEST), for mouse routing
HWND AfxWindowFromPoint(POINT ptScreen, int *piHitTest = NULL);
// Per-window control state (B's controls use these; A's too)
inline void *AfxGetCtrlData(HWND hWnd) { return hWnd ? hWnd->pCtrlData : NULL; }
inline void AfxSetCtrlData(HWND hWnd, void *pData) { if (hWnd) hWnd->pCtrlData = pData; }
// Notifications from controls to their parent
LRESULT AfxSendCommand(HWND hCtrl, UINT nCode);             // WM_COMMAND(MAKEWPARAM(id, nCode), hCtrl)
LRESULT AfxSendNotify(HWND hCtrl, UINT nCode, NMHDR *pHdr); // WM_NOTIFY; fills hwndFrom/idFrom/code
// The brush and colours a control paints its background with: sends
// WM_CTLCOLOR* to the parent (MFC reflects it as WM_CTLCOLOR+WM_REFLECT_BASE)
HBRUSH AfxGetCtlColorBrush(HWND hCtrl, HDC hDC, UINT nCtlColor);

//==================================================================================
// Painting
//==================================================================================

// Invalidating a window also invalidates the overlapping parts of its
// descendants (no WS_CLIPCHILDREN in the 1998 dialogs: a parent's paint
// covers its children, which then paint again on top).
void AfxInvalidate(HWND hWnd, const RECT *prcClient, BOOL fErase);
// Sends WM_NCPAINT/WM_ERASEBKGND/WM_PAINT to hWnd if it has an update
// region, then to its children bottom-up (reverse z-order); UpdateWindow
// and the message loop use it.
void AfxPaintWindow(HWND hWnd);
BOOL AfxPaintPending(); // paints every top-level window that needs it; TRUE if one did
// Draws the frame, caption and menu bar of a top-level window and the
// client edge and scroll bars of any window (DefWindowProc WM_NCPAINT)
void AfxDrawNonClient(HWND hWnd);

//==================================================================================
// Dialogs and resources
//==================================================================================

// A parsed RT_DIALOG template (DLGTEMPLATE, 1998 format; no DLGTEMPLATEEX)
struct AfxDlgItem
  {
  DWORD dwStyle, dwExStyle;
  short x, y, cx, cy;        // dialog units
  WORD wID;
  std::string strClass;      // predefined atoms 0x80..0x85 are mapped to "Button" ... "ComboBox"
  std::string strText;
  WORD wTextOrdinal;         // SS_ICON/SS_BITMAP resource id (text 0xffff, id), else 0
  std::vector<BYTE> CreationData;
  };
struct AfxDlgTemplate
  {
  DWORD dwStyle, dwExStyle;
  short x, y, cx, cy;
  std::string strMenu;       // or "#id"
  std::string strClass;
  std::string strTitle;
  WORD wPointSize;           // DS_SETFONT
  std::string strFont;
  std::vector<AfxDlgItem> Items;
  };
BOOL AfxParseDialogTemplate(const void *pData, DWORD dwSize, AfxDlgTemplate &rTemplate);
// Dialog units to pixels with the MS Sans Serif 8 base units:
// x*6/4, y*13/8 (MapDialogRect)
void AfxDialogUnitsToPixels(RECT &rc);
// CreateDialogIndirectParam: creates the "#32770" window, its controls
// (class, style, text, id, font), sends WM_SETFONT and WM_INITDIALOG
HWND AfxCreateDialog(HINSTANCE hInst, const AfxDlgTemplate &rTemplate, HWND hWndParent, DLGPROC lpDialogFunc, LPARAM lInitParam);
// MFC DLGINIT (RT_DLGINIT 240): list/combo box strings per control
BOOL AfxExecuteDlgInit(HWND hDlg, const BYTE *pData, DWORD dwSize);

// Menus (RT_MENU, MENUITEMTEMPLATE format)
struct AfxMenuItem
  {
  UINT nFlags;               // MF_POPUP, MF_SEPARATOR, MF_GRAYED, MF_CHECKED ...
  UINT_PTR nID;              // command id, or the HMENU of a popup
  std::string strText;       // with '&' mnemonics and "\t" accelerator text
  };
struct HMENU__
  {
  std::vector<AfxMenuItem> Items;
  BOOL fPopup;
  };
// The menu bar of the desktop window and the popup menus (TrackPopupMenu)
// run a nested loop until a command is chosen or the menu is cancelled.
UINT AfxTrackMenu(HMENU hMenu, UINT nFlags, int x, int y, HWND hWndOwner, BOOL fMenuBar);

// Resource access on the modules from LoadResourceModule (StdResStr.h):
// AfxGetInstanceHandle() is Clonk4.exe (the German set), the resource
// handle the language DLL (C4LngUS.dll)
// (F)
const BYTE *AfxFindResourceData(HINSTANCE hInst, LPCSTR lpszName, LPCSTR lpszType, DWORD *pdwSize);

//==================================================================================
// Messages, timers, modal loops
//==================================================================================

// Puts a message at the end of the queue (PostMessage)
void AfxPostMessage(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam);
// Waits until the queue has a message or a timer is due (fWait), converting
// SDL events into input messages:
// - mouse: to the capture window, else the window under the cursor
//   (WM_NCHITTEST; HTCAPTION drags a dialog by its caption); clicks on a
//   window disabled by a modal dialog are dropped and activate the dialog;
//   double clicks per CS_DBLCLKS; WM_MOUSEACTIVATE, WM_SETCURSOR
// - keys: WM_KEYDOWN/WM_KEYUP (VK codes from SDL keycodes; Alt gives
//   WM_SYSKEYDOWN) to the focus window; SDL text input gives WM_CHAR
//   (Windows-1252)
// - window close: WM_CLOSE to the desktop window (MFC: IDCANCEL)
// - expose/resize: everything is presented again
// Returns FALSE on SDL_QUIT (WM_QUIT is posted).
BOOL AfxPumpEvents(BOOL fWait);
// Timers due now become WM_TIMER messages (or TIMERPROC calls)
void AfxProcessTimers();
// The modal loop of DialogBox/MessageBox and of property sheets that are
// not CWnd-based: runs until EndDialog(hDlg); its owner is disabled meanwhile.
INT_PTR AfxRunModalLoop(HWND hDlg);
// Port: MFC creates dialogs with a CBT hook that attaches the CWnd before
// WM_INITDIALOG; here CreateWindowEx/AfxCreateDialog attach the first
// window they create to the hooked CWnd.
void AFXAPI AfxHookWindowCreate(CWnd *pWnd);
BOOL AFXAPI AfxUnhookWindowCreate();
// The MSG being dispatched (CWnd::Default, GetCurrentMessage)
MSG *AfxGetCurrentMsg();

// MFC message dispatch: the member function types behind AFX_PMSG
union MessageMapFunctions
  {
  AFX_PMSG pfn;
  BOOL (AFX_MSG_CALL CWnd::*pfn_bD)(CDC*);
  BOOL (AFX_MSG_CALL CWnd::*pfn_bb)(BOOL);
  BOOL (AFX_MSG_CALL CWnd::*pfn_bWww)(CWnd*, UINT, UINT);
  BOOL (AFX_MSG_CALL CWnd::*pfn_bHELPINFO)(HELPINFO*);
  HBRUSH (AFX_MSG_CALL CWnd::*pfn_hDWw)(CDC*, CWnd*, UINT);
  HBRUSH (AFX_MSG_CALL CWnd::*pfn_hDw)(CDC*, UINT);
  int (AFX_MSG_CALL CWnd::*pfn_iwWw)(UINT, CWnd*, UINT);
  int (AFX_MSG_CALL CWnd::*pfn_iww)(UINT, UINT);
  int (AFX_MSG_CALL CWnd::*pfn_iWww)(CWnd*, UINT, UINT);
  int (AFX_MSG_CALL CWnd::*pfn_is)(LPTSTR);
  LRESULT (AFX_MSG_CALL CWnd::*pfn_lwl)(WPARAM, LPARAM);
  LRESULT (AFX_MSG_CALL CWnd::*pfn_lwwM)(UINT, UINT, CMenu*);
  void (AFX_MSG_CALL CWnd::*pfn_vv)(void);
  void (AFX_MSG_CALL CWnd::*pfn_vw)(UINT);
  void (AFX_MSG_CALL CWnd::*pfn_vww)(UINT, UINT);
  void (AFX_MSG_CALL CWnd::*pfn_vvii)(int, int);
  void (AFX_MSG_CALL CWnd::*pfn_vwww)(UINT, UINT, UINT);
  void (AFX_MSG_CALL CWnd::*pfn_vwii)(UINT, int, int);
  void (AFX_MSG_CALL CWnd::*pfn_vwl)(WPARAM, LPARAM);
  void (AFX_MSG_CALL CWnd::*pfn_vbWW)(BOOL, CWnd*, CWnd*);
  void (AFX_MSG_CALL CWnd::*pfn_vD)(CDC*);
  void (AFX_MSG_CALL CWnd::*pfn_vM)(CMenu*);
  void (AFX_MSG_CALL CWnd::*pfn_vMwb)(CMenu*, UINT, BOOL);
  void (AFX_MSG_CALL CWnd::*pfn_vW)(CWnd*);
  void (AFX_MSG_CALL CWnd::*pfn_vWww)(CWnd*, UINT, UINT);
  void (AFX_MSG_CALL CWnd::*pfn_vWp)(CWnd*, CPoint);
  void (AFX_MSG_CALL CWnd::*pfn_vWh)(CWnd*, HANDLE);
  void (AFX_MSG_CALL CWnd::*pfn_vwW)(UINT, CWnd*);
  void (AFX_MSG_CALL CWnd::*pfn_vwWb)(UINT, CWnd*, BOOL);
  void (AFX_MSG_CALL CWnd::*pfn_vwwW)(UINT, UINT, CWnd*);
  void (AFX_MSG_CALL CWnd::*pfn_vwwx)(UINT, UINT);
  void (AFX_MSG_CALL CWnd::*pfn_vs)(LPTSTR);
  void (AFX_MSG_CALL CWnd::*pfn_vOWNER)(int, LPTSTR);
  int (AFX_MSG_CALL CWnd::*pfn_iis)(int, LPTSTR);
  UINT (AFX_MSG_CALL CWnd::*pfn_wp)(CPoint);
  UINT (AFX_MSG_CALL CWnd::*pfn_wv)(void);
  void (AFX_MSG_CALL CWnd::*pfn_vPOS)(WINDOWPOS*);
  void (AFX_MSG_CALL CWnd::*pfn_vwp)(UINT, CPoint);
  void (AFX_MSG_CALL CWnd::*pfn_vwwh)(UINT, UINT, HANDLE);
  // CCmdTarget
  void (AFX_MSG_CALL CCmdTarget::*pfn_COMMAND)();
  BOOL (AFX_MSG_CALL CCmdTarget::*pfn_bCOMMAND)();
  void (AFX_MSG_CALL CCmdTarget::*pfn_COMMAND_RANGE)(UINT);
  BOOL (AFX_MSG_CALL CCmdTarget::*pfn_COMMAND_EX)(UINT);
  void (AFX_MSG_CALL CCmdTarget::*pfn_NOTIFY)(NMHDR*, LRESULT*);
  BOOL (AFX_MSG_CALL CCmdTarget::*pfn_bNOTIFY)(NMHDR*, LRESULT*);
  void (AFX_MSG_CALL CCmdTarget::*pfn_NOTIFY_RANGE)(UINT, NMHDR*, LRESULT*);
  BOOL (AFX_MSG_CALL CCmdTarget::*pfn_NOTIFY_EX)(UINT, NMHDR*, LRESULT*);
  };

// The search of a message map chain (CWnd::OnWndMsg, CCmdTarget::OnCmdMsg)
const AFX_MSGMAP_ENTRY *AFXAPI AfxFindMessageEntry(const AFX_MSGMAP_ENTRY *lpEntry, UINT nMsg, UINT nCode, UINT nID);
struct AFX_NOTIFY
  {
  LRESULT *pResult;
  NMHDR *pNMHDR;
  };
struct AFX_CMDHANDLERINFO
  {
  CCmdTarget *pTarget;
  AFX_PMSG pmf;
  };

// (C) CloseHandle passes handles it does not know (processes from
// CreateProcess, mutexes) to package C: TRUE if it was one of them
BOOL AfxCloseProcessHandle(HANDLE hObject);

//==================================================================================
// The SDL window
//==================================================================================

// SDL_Init(VIDEO|AUDIO|TIMER|JOYSTICK) and the window (created hidden; shown
// with the desktop window). SDL_VIDEODRIVER=dummy works: nothing is shown,
// screenshots still work. CLONK4FE_SCALE=2 doubles the window.
BOOL AfxInitVideo();
void AfxDeinitVideo();
// Resizes/shows/hides the SDL window to follow the desktop window and sets
// its title to the desktop window's caption
void AfxUpdateMainWindow();
// Composes the visible top-level surfaces onto the screen and presents it
// (only when something changed since the last call; fForce redraws)
void AfxPresent(BOOL fForce = FALSE);
// The composed screen (for screenshots); fills Wdt/Hgt
const AfxSurface *AfxGetScreen();
BOOL AfxSaveScreenshot(const char *szFilename); // 24-bit BMP
// Number of presented frames since start (the test harness counts them)
DWORD AfxGetFrameCount();
// The cursor shape: arrow, wait (DoWaitCursor), the class cursor
void AfxUpdateCursor();

// Port: main() replaces WinMain: initializes SDL, loads Clonk4.exe from the
// data directory as the instance handle, joins argv[1..] into the command
// line and calls AfxWinMain. With CLONK4FE_TEST_SCRIPT set, the test
// harness runs.
int AfxPortMain(int argc, char **argv);

//==================================================================================
// Test harness (F)
//==================================================================================

// CLONK4FE_TEST_SCRIPT="cmd;cmd;...": click:X,Y (left button down and up at
// SDL window coordinates), rclick:X,Y, move:X,Y, dblclick:X,Y, key:NAME
// (SDL key name; down and up), text:STRING, wait:Nms or wait:Nf (frames),
// shot:FILE.bmp, log:TEXT, quit (WM_CLOSE to every top-level window, then
// exit 0). Commands run while the frontend waits for messages (also in
// modal loops); the frontend runs as fast as it can while a script is set.
// The harness logs "[test] ..." lines to stdout.
BOOL AfxTestInit();       // reads the environment; FALSE without a script
BOOL AfxTestActive();
// Called by AfxPumpEvents when the queue is empty: runs the next commands
// that are due; returns TRUE if it injected input
BOOL AfxTestStep();
// Input injection (A): as if SDL had delivered it
void AfxInjectMouse(UINT nMsg, int x, int y); // WM_LBUTTONDOWN/UP, WM_RBUTTONDOWN/UP, WM_MOUSEMOVE
void AfxInjectKey(int iSDLKeycode, BOOL fDown);
void AfxInjectText(const char *szText);       // UTF-8
