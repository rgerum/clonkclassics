/* Port: internals of the afx core (package A) */

/* Private to package A (docs/frontend/PACKAGES.md): what the window
   manager (wincore.cpp), the message queue and MFC dispatch (winmsg.cpp),
   painting (winpaint.cpp), the SDL window (winsdl.cpp), the dialog
   manager (dlg*.cpp), menus and the standard controls (ctl_*.cpp) share.
   Everything other packages need is in afxwnd_impl.h. */

#pragma once

#include "afxwnd_impl.h"

#include <string>
#include <vector>

//==================================================================================
// MFC internals
//==================================================================================

// WM_CTLCOLOR as MFC delivers it to ON_WM_CTLCOLOR(_REFLECT) handlers
struct AFX_CTLCOLOR
  {
  HWND hWnd;
  HDC hDC;
  UINT nCtlType;
  };

// MFC's private messages (afxpriv.h)
#define WM_IDLEUPDATECMDUI 0x0363
#define WM_INITIALUPDATE   0x0364
#define WM_COMMANDHELP     0x0365
#define WM_HELPHITTEST     0x0366
#define WM_KICKIDLE        0x036A
// WM_ENTERIDLE codes
#define MSGF_DIALOGBOX 0
#define MSGF_MENU      2
// System commands not in afxwin32.h
#ifndef SC_KEYMENU
#define SC_KEYMENU 0xF100
#endif

// The message being dispatched by AfxCallWndProc (MFC's m_lastSentMsg)
MSG &AfxLastSentMsg();

// Access to CWnd's protected members from the window system (MFC's own
// implementation files are friends or members; the port's helpers use this)
class CWndPeer : public CWnd
  {
  public:
    static CWndPeer *Of(CWnd *pWnd) { return (CWndPeer*)pWnd; }
    static WNDPROC *SuperWndProcAddr(CWnd *pWnd) { return Of(pWnd)->GetSuperWndProcAddr(); }
    static UINT &Flags(CWnd *pWnd) { return Of(pWnd)->m_nFlags; }
    static WNDPROC &Super(CWnd *pWnd) { return Of(pWnd)->m_pfnSuper; }
    static int &ModalResult(CWnd *pWnd) { return Of(pWnd)->m_nModalResult; }
    static HWND &OwnerHwnd(CWnd *pWnd) { return Of(pWnd)->m_hWndOwner; }
    static BOOL CallOnCommand(CWnd *pWnd, WPARAM w, LPARAM l) { return Of(pWnd)->OnCommand(w, l); }
    static void CallPostNcDestroy(CWnd *pWnd) { Of(pWnd)->PostNcDestroy(); }
    static LRESULT CallWindowProc(CWnd *pWnd, UINT m, WPARAM w, LPARAM l) { return Of(pWnd)->WindowProc(m, w, l); }
  };

// Case-insensitive ASCII comparison
inline BOOL AfxStrEqualNoCase(const char *a, const char *b)
  {
  for (;; a++, b++)
    {
    char ca = *a, cb = *b;
    if (ca >= 'A' && ca <= 'Z') ca += 32;
    if (cb >= 'A' && cb <= 'Z') cb += 32;
    if (ca != cb) return FALSE;
    if (!ca) return TRUE;
    }
  }

//==================================================================================
// Windows (wincore.cpp)
//==================================================================================

// Win95 classic metrics in pixels
#define AFX_CYCAPTION   19  // caption including the line below it
#define AFX_CYMENU      19  // menu bar
#define AFX_CXVSCROLL   16
#define AFX_CYHSCROLL   16
#define AFX_CXDLGFRAME  3
#define AFX_CXFRAME     4
#define AFX_CXEDGE      2

// The top-level window of a window (itself if it is top-level)
HWND AfxTopLevel(HWND hWnd);
// The window is alive (not destroyed); NULL is not
BOOL AfxIsLiveWindow(HWND hWnd);
// hWnd is hAncestor or one of its descendants
BOOL AfxIsSelfOrChild(HWND hAncestor, HWND hWnd);
// Visible and all ancestors visible
BOOL AfxIsReallyVisible(HWND hWnd);
// The non-client parts of a window in screen coordinates (empty if absent)
struct AfxNCRects
  {
  int iFrame;          // frame width
  RECT rcCaption;      // the caption bar (without the line below)
  RECT rcCloseBtn, rcHelpBtn, rcIcon;
  RECT rcMenu;         // the menu bar
  RECT rcVScroll, rcHScroll, rcSizeBox;
  int iEdge;           // client edge width (WS_EX_CLIENTEDGE 2, WS_EX_STATICEDGE 1, WS_BORDER 1)
  BOOL fBorderFlat;    // WS_BORDER (black line) rather than a 3D edge
  };
void AfxGetNCRects(HWND hWnd, AfxNCRects &nc);
// The window has these non-client parts
BOOL AfxHasCaption(HWND hWnd);
// z-order: raise a top-level window (its owned windows stay above it)
void AfxRaiseTopLevel(HWND hWnd);
// Activates another top-level window after hWnd was hidden or destroyed
void AfxActivateOtherWindow(HWND hWnd);
// The SDL window must follow the desktop window (size, title, visibility)
void AfxDesktopChanged();
// Called when the window list changes: the composed screen is out of date
void AfxScreenChanged();
// The window procedure of the placeholder for unknown control classes
LRESULT CALLBACK AfxPlaceholderWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam);

//==================================================================================
// Messages and input (winmsg.cpp, winsdl.cpp)
//==================================================================================

// MFC's m_hLockoutNotifyWindow: control notifications to it are ignored
// while UpdateData runs
HWND &AfxLockoutNotifyWindow();
// Milliseconds until the next timer is due (-1 if none)
int AfxNextTimerDelay();
// Queued messages
BOOL AfxQueueEmpty();
void AfxRemoveMessagesFor(HWND hWnd);   // DestroyWindow
void AfxRemovePendingMouseMove(HWND hWnd); // coalescing
// Raw input in the queue, resolved to a window when it is retrieved
void AfxPostRawInput(UINT nKind, WPARAM wParam, LPARAM lParam, POINT pt);
BOOL AfxIsRawInput(const MSG &msg);
BOOL AfxResolveRawInput(MSG &msg); // FALSE: the input is dropped
void AfxForgetTempWnd(HWND hWnd);          // a temporary CWnd of a destroyed window
void AfxKillTimersFor(HWND hWnd);
// Input state
void AfxSetKeyDown(int nVirtKey, BOOL fDown);
void AfxKeyStateFromMsg(const MSG &msg); // GetKeyState follows the retrieved input
void AfxSetCursorPosInternal(POINT pt);
// Mouse input to a window: the posted message for a screen point
// (capture, hit test, disabled windows, activation, double clicks)
void AfxRouteMouse(UINT nButtonMsg, POINT ptScreen, UINT nKeyFlags);
// Key input (VK codes) and text (Windows-1252) to the focus window
void AfxRouteKey(UINT nVirtKey, BOOL fDown, BOOL fAlt, BOOL fRepeat);
void AfxRouteChar(BYTE ch);
// UTF-8 to Windows-1252 ('?' for what is not there)
std::string AfxUtf8ToAnsi(const char *szUtf8);
std::string AfxAnsiToUtf8(const char *szAnsi);
// VK code of an SDL keycode (0 if none)
UINT AfxVKFromSDLKey(int iSDLKey);
// Runs messages until the predicate says stop: a nested loop for menus,
// caption drags, scroll bar tracking and drop-down lists. pfnFilter sees
// every message first; returns TRUE if it handled it.
typedef BOOL (*AfxTrackFilter)(MSG &msg, void *pData);
void AfxTrackLoop(AfxTrackFilter pfnFilter, void *pData, BOOL *pfDone);

//==================================================================================
// Painting (winpaint.cpp)
//==================================================================================

// Win95 classic: a 3D face colour etc. as COLORREF
COLORREF AfxSysColorRef(int nIndex);
// Fills a rect with a COLOR_* colour
void AfxFillSysColor(HDC hDC, const RECT &rc, int nIndex);
// Draws a line of text with the window's font, colours as set in the DC
HFONT AfxWindowFont(HWND hWnd);
// '&' mnemonics: draws text with the underline, hides '&'
void AfxDrawMnemonicText(HDC hDC, const char *szText, RECT rc, UINT nFormat);
// The mnemonic character of a text ('&x'), lower case; 0 if none
char AfxGetMnemonic(const char *szText);
// Scroll bar drawing and hit testing (non-client and SCROLLBAR controls)
enum AfxSBPart { SBP_NONE = 0, SBP_LINEUP, SBP_PAGEUP, SBP_THUMB, SBP_PAGEDOWN, SBP_LINEDOWN };
void AfxScrollBarDraw(HDC hDC, const RECT &rc, BOOL fVert, const SCROLLINFO &si, BOOL fEnabled, int iPressed);
int AfxScrollBarHitTest(const RECT &rc, BOOL fVert, const SCROLLINFO &si, POINT pt);
void AfxScrollBarThumb(const RECT &rc, BOOL fVert, const SCROLLINFO &si, int &iThumbPos, int &iThumbLen);
// Tracks a click on a scroll bar (screen rect): sends WM_HSCROLL/WM_VSCROLL
// to hNotify (lParam hCtl for SCROLLBAR controls, NULL for window bars)
void AfxScrollBarTrack(HWND hWnd, int nBar, const RECT &rcBarScreen, POINT ptScreen);
SCROLLINFO *AfxGetScrollInfoPtr(HWND hWnd, int nBar);
int AfxScrollBarPressedPart(HWND hWnd, int nBar);
// The composed screen needs presenting (and clears the flag)
BOOL AfxTakeScreenDirty();
// Paints the dirty windows of one top-level window
void AfxPaintTopLevel(HWND hWnd);

//==================================================================================
// Dialogs (dlgcore.cpp, dlgtempl.cpp)
//==================================================================================

// The dialog manager's per-dialog state (pCtrlData of "#32770" windows)
struct AfxDlgData
  {
  UINT nDefID;        // DM_SETDEFID
  BOOL fHasDefID;
  HFONT hFont;        // DS_SETFONT font
  BOOL fOwnFont;
  BOOL fOwnerDisabled; // DialogBox/MessageBox disabled the owner
  };
AfxDlgData *AfxGetDlgData(HWND hDlg);
LRESULT CALLBACK AfxDefDlgWndProc(HWND hWnd, UINT nMsg, WPARAM wParam, LPARAM lParam);
// Focus to a dialog control as the dialog manager does it (select the
// text of edits, move the default push button)
void AfxDlgSetFocus(HWND hDlg, HWND hCtl);
// Win32's CheckDefPushButton: the push button with the focus, else the
// dialog's default ID, shows as the default button
void AfxCheckDefPushButton(HWND hDlg, HWND hNewFocus);
// CWinApp::SetDialogBkColor
void AfxSetDialogBkColor(COLORREF clrCtlBk, COLORREF clrCtlText);
// The dialog that a control belongs to (the nearest "#32770" ancestor)
HWND AfxGetParentDialog(HWND hCtl);
// UTF-16 to Windows-1252
std::string AfxWideToAnsi(const WORD *pwsz, size_t nLen);
// Dialog base units
#define AFX_DLGBASEX 6
#define AFX_DLGBASEY 13

//==================================================================================
// Window procedures of the standard classes (ctl_*.cpp, menu.cpp)
//==================================================================================

LRESULT CALLBACK AfxButtonWndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK AfxStaticWndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK AfxEditWndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK AfxListBoxWndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK AfxComboBoxWndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK AfxComboLBoxWndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK AfxScrollBarWndProc(HWND, UINT, WPARAM, LPARAM);
LRESULT CALLBACK AfxPopupMenuWndProc(HWND, UINT, WPARAM, LPARAM);

// Menu bar of a top-level window: item rects (screen) and tracking
void AfxDrawMenuBar(HWND hWnd, HDC hWindowDC);
int AfxMenuBarItemFromPoint(HWND hWnd, POINT ptScreen);
void AfxMenuBarTrack(HWND hWnd, int iItem, BOOL fKeyboard);
// The menu bar item with mnemonic ch, -1 if none
int AfxMenuBarFindMnemonic(HWND hWnd, char ch);
