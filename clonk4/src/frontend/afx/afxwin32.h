/* Port: the Win32 subset of the Clonk 4 frontend (mini MFC) */

/* Replaces <windows.h>, <commctrl.h>, <richedit.h>, <commdlg.h>,
   <mmsystem.h>, <shellapi.h> and <winver.h> for the frontend. It holds the
   types, constants and structures that MFC 4.2 and the 1998 app code use,
   and declares the Win32 functions the app calls directly (MFC_API.md,
   "Win32 functions the app calls directly", plus the USER/GDI calls that
   MFC's inline members compile to). They are implemented on the internal
   window system (afxwnd_impl.h) and SDL2:

   - package A (afx core): USER (windows, messages, dialogs, focus, menus,
     message box, timers, scroll bars, painting entry points);
   - package B (common controls and GDI): GDI (DCs, objects, drawing, text,
     DIBs, palettes) and the USER drawing helpers (DrawEdge, DrawText,
     FillRect ...), ImageList_*, InitCommonControls, the common dialogs;
   - package C (app core): processes and mutexes, PlaySound, MCI,
     ShellExecute, GetUserName, version info;
   - package F (afx runtime): kernel (modules, resources, files,
     directories, time, strings, memory), the registry and the CRT names.
   docs/frontend/PACKAGES.md has the details.

   Not a general Win32: what the app does not use is left out. ANSI only
   (TCHAR = char, the A functions without suffix). Paths keep their 1998
   form with '\\'; every function that reaches the file system converts
   them with StdOSPath. Handles are pointers: HWND points to the internal
   window object (struct HWND__ in afxwnd_impl.h), GDI handles to
   AfxGdiObject. Types keep their Win32 sizes where they are 32 bit in
   Win32 (DWORD, LONG, BOOL, UINT); WPARAM/LPARAM/LRESULT are pointer-sized
   as in Win64. The name is not windows.h so that SDL's own Windows headers
   are never shadowed. */

#pragma once

#include <Platform.h>
#include <StdWindows.h>     // HWND, HDC, HFONT, HBITMAP, HGDIOBJ, RECT, POINT, BITMAPINFOHEADER, RGBQUAD
#include <PlatformSystem.h> // WPARAM, LPARAM, LRESULT, WM_DESTROY, WM_KEYDOWN, WM_TIMER, MM_MCINOTIFY

#include <cstdarg>
#include <climits>
#ifndef _WIN32
#include <strings.h>
#endif

//==================================================================================
// Basic types and macros
//==================================================================================

#define WINAPI
#define CALLBACK
#define PASCAL
#define APIENTRY
#define NEAR
#define FAR
#define CONST const
#ifndef VOID
#define VOID void
#endif

typedef char CHAR;
typedef char TCHAR;
typedef unsigned char UCHAR;
typedef short SHORT;
typedef unsigned short USHORT;
typedef int INT;
typedef uint32_t ULONG;
typedef uint16_t WCHAR;
typedef BYTE BOOLEAN;
typedef intptr_t INT_PTR;
typedef uintptr_t UINT_PTR;
typedef intptr_t LONG_PTR;
typedef uintptr_t ULONG_PTR;
typedef uintptr_t DWORD_PTR;
typedef int64_t LONGLONG;
typedef uint64_t ULONGLONG;
typedef WORD ATOM;
typedef DWORD COLORREF;
typedef DWORD *LPCOLORREF;

typedef void *PVOID;
typedef void *LPVOID;
typedef const void *LPCVOID;
typedef char *LPSTR;
typedef const char *LPCSTR;
typedef char *LPTSTR;
typedef const char *LPCTSTR;
typedef char *PSTR;
typedef const char *PCSTR;
typedef BYTE *LPBYTE;
typedef BYTE *PBYTE;
typedef WORD *LPWORD;
typedef DWORD *LPDWORD;
typedef DWORD *PDWORD;
typedef int *LPINT;
typedef LONG *LPLONG;
typedef BOOL *LPBOOL;
typedef UINT *LPUINT;

#define _T(x) x
#define TEXT(x) x

// Handles (DECLARE_HANDLE). HWND, HINSTANCE, HMODULE, HDC, HFONT, HBITMAP,
// HGDIOBJ and HANDLE come from StdWindows.h.
#define DECLARE_HANDLE(name) struct name##__; typedef struct name##__ *name
DECLARE_HANDLE(HBRUSH);
DECLARE_HANDLE(HPEN);
DECLARE_HANDLE(HPALETTE);
DECLARE_HANDLE(HRGN);
DECLARE_HANDLE(HMENU);
DECLARE_HANDLE(HICON);
DECLARE_HANDLE(HRSRC);
DECLARE_HANDLE(HKEY);
DECLARE_HANDLE(HACCEL);
DECLARE_HANDLE(HDROP);
DECLARE_HANDLE(HDWP);
DECLARE_HANDLE(HPROPSHEETPAGE);
typedef HICON HCURSOR;
typedef HANDLE HGLOBAL;
typedef HANDLE HLOCAL;
typedef HKEY *PHKEY;
typedef struct _IMAGELIST *HIMAGELIST; // the image list object (package B)
typedef struct _TREEITEM *HTREEITEM;   // a tree view item (package B)

typedef LRESULT (CALLBACK *WNDPROC)(HWND, UINT, WPARAM, LPARAM);
typedef INT_PTR (CALLBACK *DLGPROC)(HWND, UINT, WPARAM, LPARAM);
typedef void (CALLBACK *TIMERPROC)(HWND, UINT, UINT_PTR, DWORD);
typedef INT_PTR (WINAPI *FARPROC)();
typedef BOOL (CALLBACK *WNDENUMPROC)(HWND, LPARAM);

#define MAKEWORD(a, b)    ((WORD)(((BYTE)((DWORD_PTR)(a) & 0xff)) | ((WORD)((BYTE)((DWORD_PTR)(b) & 0xff))) << 8))
#define MAKELONG(a, b)    ((LONG)(((WORD)((DWORD_PTR)(a) & 0xffff)) | ((DWORD)((WORD)((DWORD_PTR)(b) & 0xffff))) << 16))
#define LOWORD(l)         ((WORD)((DWORD_PTR)(l) & 0xffff))
#define HIWORD(l)         ((WORD)((DWORD_PTR)(l) >> 16))
#define LOBYTE(w)         ((BYTE)((DWORD_PTR)(w) & 0xff))
#define HIBYTE(w)         ((BYTE)((DWORD_PTR)(w) >> 8))
#define MAKEWPARAM(l, h)  ((WPARAM)(DWORD)MAKELONG(l, h))
#define MAKELPARAM(l, h)  ((LPARAM)(DWORD)MAKELONG(l, h))
#define MAKELRESULT(l, h) ((LRESULT)(DWORD)MAKELONG(l, h))
#define GET_X_LPARAM(lp)  ((int)(short)LOWORD(lp))
#define GET_Y_LPARAM(lp)  ((int)(short)HIWORD(lp))

#define MAKEINTRESOURCE(i) ((LPSTR)((ULONG_PTR)((WORD)(i))))
#define IS_INTRESOURCE(r)  ((((ULONG_PTR)(r)) >> 16) == 0)

#define RGB(r,g,b)        ((COLORREF)(((BYTE)(r)|((WORD)((BYTE)(g))<<8))|(((DWORD)(BYTE)(b))<<16)))
#define PALETTERGB(r,g,b) (0x02000000 | RGB(r,g,b))
#define PALETTEINDEX(i)   ((COLORREF)(0x01000000 | (DWORD)(WORD)(i)))
#define GetRValue(rgb)    ((BYTE)(rgb))
#define GetGValue(rgb)    ((BYTE)(((WORD)(rgb)) >> 8))
#define GetBValue(rgb)    ((BYTE)((rgb)>>16))

#define MAX_PATH 260
#define INFINITE 0xFFFFFFFF

//==================================================================================
// Structures (USER, GDI)
//==================================================================================

typedef RECT *LPRECT, *PRECT;
typedef const RECT *LPCRECT;
typedef POINT *LPPOINT, *PPOINT;
typedef RECT tagRECT;
typedef POINT tagPOINT;

struct SIZE
  {
  LONG cx, cy;
  };
typedef SIZE *LPSIZE, *PSIZE;
typedef SIZE tagSIZE;

struct MSG
  {
  HWND hwnd;
  UINT message;
  WPARAM wParam;
  LPARAM lParam;
  DWORD time;
  POINT pt;
  };
typedef MSG *LPMSG;

struct PAINTSTRUCT
  {
  HDC hdc;
  BOOL fErase;
  RECT rcPaint;
  BOOL fRestore;
  BOOL fIncUpdate;
  BYTE rgbReserved[32];
  };
typedef PAINTSTRUCT *LPPAINTSTRUCT;

struct WNDCLASS
  {
  UINT style;
  WNDPROC lpfnWndProc;
  int cbClsExtra;
  int cbWndExtra;
  HINSTANCE hInstance;
  HICON hIcon;
  HCURSOR hCursor;
  HBRUSH hbrBackground;
  LPCSTR lpszMenuName;
  LPCSTR lpszClassName;
  };
typedef WNDCLASS *LPWNDCLASS;

struct CREATESTRUCT
  {
  LPVOID lpCreateParams;
  HINSTANCE hInstance;
  HMENU hMenu;
  HWND hwndParent;
  int cy, cx, y, x;
  LONG style;
  LPCSTR lpszName;
  LPCSTR lpszClass;
  DWORD dwExStyle;
  };
typedef CREATESTRUCT *LPCREATESTRUCT;

struct WINDOWPOS
  {
  HWND hwnd;
  HWND hwndInsertAfter;
  int x, y, cx, cy;
  UINT flags;
  };
typedef WINDOWPOS *LPWINDOWPOS;

struct WINDOWPLACEMENT
  {
  UINT length;
  UINT flags;
  UINT showCmd;
  POINT ptMinPosition;
  POINT ptMaxPosition;
  RECT rcNormalPosition;
  };

struct DRAWITEMSTRUCT
  {
  UINT CtlType;
  UINT CtlID;
  UINT itemID;
  UINT itemAction;
  UINT itemState;
  HWND hwndItem;
  HDC hDC;
  RECT rcItem;
  ULONG_PTR itemData;
  };
typedef DRAWITEMSTRUCT *LPDRAWITEMSTRUCT;

struct MEASUREITEMSTRUCT
  {
  UINT CtlType;
  UINT CtlID;
  UINT itemID;
  UINT itemWidth;
  UINT itemHeight;
  ULONG_PTR itemData;
  };
typedef MEASUREITEMSTRUCT *LPMEASUREITEMSTRUCT;

struct COMPAREITEMSTRUCT
  {
  UINT CtlType;
  UINT CtlID;
  HWND hwndItem;
  UINT itemID1;
  ULONG_PTR itemData1;
  UINT itemID2;
  ULONG_PTR itemData2;
  DWORD dwLocaleId;
  };
typedef COMPAREITEMSTRUCT *LPCOMPAREITEMSTRUCT;

struct DELETEITEMSTRUCT
  {
  UINT CtlType;
  UINT CtlID;
  UINT itemID;
  HWND hwndItem;
  ULONG_PTR itemData;
  };
typedef DELETEITEMSTRUCT *LPDELETEITEMSTRUCT;

struct HELPINFO
  {
  UINT cbSize;
  int iContextType;
  int iCtrlId;
  HANDLE hItemHandle;
  DWORD_PTR dwContextId;
  POINT MousePos;
  };
typedef HELPINFO *LPHELPINFO;

struct NMHDR
  {
  HWND hwndFrom;
  UINT_PTR idFrom;
  UINT code;
  };
typedef NMHDR *LPNMHDR;

// Dialog templates as stored in RT_DIALOG (afxwnd_impl.h parses them)
#pragma pack(push, 2)
struct DLGTEMPLATE
  {
  DWORD style;
  DWORD dwExtendedStyle;
  WORD cdit;
  short x, y, cx, cy;
  };
struct DLGITEMTEMPLATE
  {
  DWORD style;
  DWORD dwExtendedStyle;
  short x, y, cx, cy;
  WORD id;
  };
#pragma pack(pop)
typedef DLGTEMPLATE *LPDLGTEMPLATE;
typedef const DLGTEMPLATE *LPCDLGTEMPLATE;

struct SYSTEMTIME
  {
  WORD wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds;
  };
typedef SYSTEMTIME *LPSYSTEMTIME;

struct FILETIME
  {
  DWORD dwLowDateTime, dwHighDateTime;
  };
typedef FILETIME *LPFILETIME;

struct WIN32_FIND_DATA
  {
  DWORD dwFileAttributes;
  FILETIME ftCreationTime;
  FILETIME ftLastAccessTime;
  FILETIME ftLastWriteTime;
  DWORD nFileSizeHigh;
  DWORD nFileSizeLow;
  DWORD dwReserved0, dwReserved1;
  CHAR cFileName[MAX_PATH];
  CHAR cAlternateFileName[14];
  };
typedef WIN32_FIND_DATA *LPWIN32_FIND_DATA;

struct SECURITY_ATTRIBUTES
  {
  DWORD nLength;
  LPVOID lpSecurityDescriptor;
  BOOL bInheritHandle;
  };
typedef SECURITY_ATTRIBUTES *LPSECURITY_ATTRIBUTES;

struct STARTUPINFO
  {
  DWORD cb;
  LPSTR lpReserved, lpDesktop, lpTitle;
  DWORD dwX, dwY, dwXSize, dwYSize, dwXCountChars, dwYCountChars, dwFillAttribute, dwFlags;
  WORD wShowWindow, cbReserved2;
  LPBYTE lpReserved2;
  HANDLE hStdInput, hStdOutput, hStdError;
  };
typedef STARTUPINFO *LPSTARTUPINFO;

struct PROCESS_INFORMATION
  {
  HANDLE hProcess;
  HANDLE hThread;
  DWORD dwProcessId;
  DWORD dwThreadId;
  };
typedef PROCESS_INFORMATION *LPPROCESS_INFORMATION;

// GDI

#define LF_FACESIZE 32

struct LOGFONT
  {
  LONG lfHeight;
  LONG lfWidth;
  LONG lfEscapement;
  LONG lfOrientation;
  LONG lfWeight;
  BYTE lfItalic;
  BYTE lfUnderline;
  BYTE lfStrikeOut;
  BYTE lfCharSet;
  BYTE lfOutPrecision;
  BYTE lfClipPrecision;
  BYTE lfQuality;
  BYTE lfPitchAndFamily;
  CHAR lfFaceName[LF_FACESIZE];
  };
typedef LOGFONT *LPLOGFONT, *PLOGFONT;
typedef LOGFONT LOGFONTA;

struct TEXTMETRIC
  {
  LONG tmHeight, tmAscent, tmDescent, tmInternalLeading, tmExternalLeading;
  LONG tmAveCharWidth, tmMaxCharWidth, tmWeight, tmOverhang;
  LONG tmDigitizedAspectX, tmDigitizedAspectY;
  BYTE tmFirstChar, tmLastChar, tmDefaultChar, tmBreakChar;
  BYTE tmItalic, tmUnderlined, tmStruckOut, tmPitchAndFamily, tmCharSet;
  };
typedef TEXTMETRIC *LPTEXTMETRIC;

struct LOGBRUSH
  {
  UINT lbStyle;
  COLORREF lbColor;
  ULONG_PTR lbHatch;
  };

struct LOGPEN
  {
  UINT lopnStyle;
  POINT lopnWidth;
  COLORREF lopnColor;
  };

struct BITMAP
  {
  LONG bmType;
  LONG bmWidth;
  LONG bmHeight;
  LONG bmWidthBytes;
  WORD bmPlanes;
  WORD bmBitsPixel;
  LPVOID bmBits;
  };
typedef BITMAP *LPBITMAP;

struct BITMAPINFO
  {
  BITMAPINFOHEADER bmiHeader;
  RGBQUAD bmiColors[1];
  };
typedef BITMAPINFO *LPBITMAPINFO;
typedef BITMAPINFOHEADER *LPBITMAPINFOHEADER;

struct RGBTRIPLE
  {
  BYTE rgbtBlue, rgbtGreen, rgbtRed;
  };

struct PALETTEENTRY
  {
  BYTE peRed, peGreen, peBlue, peFlags;
  };
typedef PALETTEENTRY *LPPALETTEENTRY;

struct LOGPALETTE
  {
  WORD palVersion;
  WORD palNumEntries;
  PALETTEENTRY palPalEntry[1];
  };
typedef LOGPALETTE *LPLOGPALETTE;

//==================================================================================
// Window messages
//==================================================================================

#define WM_NULL               0x0000
#define WM_CREATE             0x0001
// WM_DESTROY 0x0002: PlatformSystem.h
#define WM_MOVE               0x0003
#define WM_SIZE               0x0005
#define WM_ACTIVATE           0x0006
#define WM_SETFOCUS           0x0007
#define WM_KILLFOCUS          0x0008
#define WM_ENABLE             0x000A
#define WM_SETREDRAW          0x000B
#define WM_SETTEXT            0x000C
#define WM_GETTEXT            0x000D
#define WM_GETTEXTLENGTH      0x000E
#define WM_PAINT              0x000F
#define WM_CLOSE              0x0010
#define WM_QUIT               0x0012
#define WM_ERASEBKGND         0x0014
#define WM_SYSCOLORCHANGE     0x0015
#define WM_SHOWWINDOW         0x0018
#define WM_CTLCOLOR           0x0019 // MFC: the 16-bit message, used for the reflected WM_CTLCOLOR*
// WM_ACTIVATEAPP 0x001C: PlatformSystem.h
#define WM_CANCELMODE         0x001F
#define WM_SETCURSOR          0x0020
#define WM_MOUSEACTIVATE      0x0021
#define WM_DRAWITEM           0x002B
#define WM_MEASUREITEM        0x002C
#define WM_DELETEITEM         0x002D
#define WM_VKEYTOITEM         0x002E
#define WM_CHARTOITEM         0x002F
#define WM_SETFONT            0x0030
#define WM_GETFONT            0x0031
#define WM_QUERYDRAGICON      0x0037
#define WM_COMPAREITEM        0x0039
#define WM_WINDOWPOSCHANGING  0x0046
#define WM_WINDOWPOSCHANGED   0x0047
#define WM_NOTIFY             0x004E
#define WM_HELP               0x0053
#define WM_NOTIFYFORMAT       0x0055
#define WM_CONTEXTMENU        0x007B
#define WM_STYLECHANGING      0x007C
#define WM_STYLECHANGED       0x007D
#define WM_GETICON            0x007F
#define WM_SETICON            0x0080
#define WM_NCCREATE           0x0081
#define WM_NCDESTROY          0x0082
#define WM_NCCALCSIZE         0x0083
#define WM_NCHITTEST          0x0084
#define WM_NCPAINT            0x0085
#define WM_NCACTIVATE         0x0086
#define WM_GETDLGCODE         0x0087
#define WM_NCMOUSEMOVE        0x00A0
#define WM_NCLBUTTONDOWN      0x00A1
#define WM_NCLBUTTONUP        0x00A2
#define WM_NCLBUTTONDBLCLK    0x00A3
#define WM_NCRBUTTONDOWN      0x00A4
#define WM_NCRBUTTONUP        0x00A5
#define WM_KEYFIRST           0x0100
// WM_KEYDOWN 0x0100: PlatformSystem.h
#define WM_KEYUP              0x0101
#define WM_CHAR               0x0102
#define WM_SYSKEYDOWN         0x0104
#define WM_SYSKEYUP           0x0105
#define WM_SYSCHAR            0x0106
#define WM_KEYLAST            0x0108
#define WM_NEXTDLGCTL         0x0028
#define WM_INITDIALOG         0x0110
#define WM_COMMAND            0x0111
#define WM_SYSCOMMAND         0x0112
// WM_TIMER 0x0113: PlatformSystem.h
#define WM_HSCROLL            0x0114
#define WM_VSCROLL            0x0115
#define WM_INITMENU           0x0116
#define WM_INITMENUPOPUP      0x0117
#define WM_MENUSELECT         0x011F
#define WM_MENUCHAR           0x0120
#define WM_ENTERIDLE          0x0121
#define WM_CTLCOLORMSGBOX     0x0132
#define WM_CTLCOLOREDIT       0x0133
#define WM_CTLCOLORLISTBOX    0x0134
#define WM_CTLCOLORBTN        0x0135
#define WM_CTLCOLORDLG        0x0136
#define WM_CTLCOLORSCROLLBAR  0x0137
#define WM_CTLCOLORSTATIC     0x0138
#define WM_MOUSEFIRST         0x0200
#define WM_MOUSEMOVE          0x0200
#define WM_LBUTTONDOWN        0x0201
#define WM_LBUTTONUP          0x0202
#define WM_LBUTTONDBLCLK      0x0203
#define WM_RBUTTONDOWN        0x0204
#define WM_RBUTTONUP          0x0205
#define WM_RBUTTONDBLCLK      0x0206
#define WM_MBUTTONDOWN        0x0207
#define WM_MBUTTONUP          0x0208
#define WM_MBUTTONDBLCLK      0x0209
#define WM_MOUSEWHEEL         0x020A
#define WM_MOUSELAST          0x020A
#define WM_PARENTNOTIFY       0x0210
#define WM_ENTERMENULOOP      0x0211
#define WM_EXITMENULOOP       0x0212
#define WM_CAPTURECHANGED     0x0215
#define WM_CUT                0x0300 // the edit controls accept them; the port has no clipboard
#define WM_COPY               0x0301
#define WM_PASTE              0x0302
#define WM_CLEAR              0x0303
#define WM_UNDO               0x0304
#define WM_QUERYNEWPALETTE    0x030F
#define WM_PALETTEISCHANGING  0x0310
#define WM_PALETTECHANGED     0x0311
#define WM_USER               0x0400
#define WM_APP                0x8000

// Port: internal messages of the window system (WM_APP range, never seen by
// the app's message maps)
#define WM_AFX_PORT_FIRST     0xB000

// WM_SIZE
#define SIZE_RESTORED  0
#define SIZE_MINIMIZED 1
#define SIZE_MAXIMIZED 2
// WM_ACTIVATE
#define WA_INACTIVE    0
#define WA_ACTIVE      1
#define WA_CLICKACTIVE 2
// WM_MOUSEACTIVATE
#define MA_ACTIVATE         1
#define MA_ACTIVATEANDEAT   2
#define MA_NOACTIVATE       3
#define MA_NOACTIVATEANDEAT 4
// WM_SETICON
#define ICON_SMALL 0
#define ICON_BIG   1
// WM_SYSCOMMAND
#define SC_SIZE        0xF000
#define SC_MOVE        0xF010
#define SC_MINIMIZE    0xF020
#define SC_MAXIMIZE    0xF030
#define SC_CLOSE       0xF060
#define SC_RESTORE     0xF120
#define SC_CONTEXTHELP 0xF180
// WM_HELP
#define HELPINFO_WINDOW   0x0001
#define HELPINFO_MENUITEM 0x0002

// Mouse key flags
#define MK_LBUTTON 0x0001
#define MK_RBUTTON 0x0002
#define MK_SHIFT   0x0004
#define MK_CONTROL 0x0008
#define MK_MBUTTON 0x0010

// WM_NCHITTEST
#define HTERROR       (-2)
#define HTTRANSPARENT (-1)
#define HTNOWHERE     0
#define HTCLIENT      1
#define HTCAPTION     2
#define HTSYSMENU     3
#define HTGROWBOX     4
#define HTMENU        5
#define HTHSCROLL     6
#define HTVSCROLL     7
#define HTMINBUTTON   8
#define HTMAXBUTTON   9
#define HTLEFT        10
#define HTRIGHT       11
#define HTTOP         12
#define HTTOPLEFT     13
#define HTTOPRIGHT    14
#define HTBOTTOM      15
#define HTBOTTOMLEFT  16
#define HTBOTTOMRIGHT 17
#define HTBORDER      18
#define HTCLOSE       20
#define HTHELP        21

// WM_GETDLGCODE
#define DLGC_WANTARROWS      0x0001
#define DLGC_WANTTAB         0x0002
#define DLGC_WANTALLKEYS     0x0004
#define DLGC_WANTMESSAGE     0x0004
#define DLGC_HASSETSEL       0x0008
#define DLGC_DEFPUSHBUTTON   0x0010
#define DLGC_UNDEFPUSHBUTTON 0x0020
#define DLGC_RADIOBUTTON     0x0040
#define DLGC_WANTCHARS       0x0080
#define DLGC_STATIC          0x0100
#define DLGC_BUTTON          0x2000

// Owner draw
#define ODT_MENU      1
#define ODT_LISTBOX   2
#define ODT_COMBOBOX  3
#define ODT_BUTTON    4
#define ODT_STATIC    5
#define ODT_TAB       101
#define ODT_LISTVIEW  102
#define ODA_DRAWENTIRE 0x0001
#define ODA_SELECT     0x0002
#define ODA_FOCUS      0x0004
#define ODS_SELECTED     0x0001
#define ODS_GRAYED       0x0002
#define ODS_DISABLED     0x0004
#define ODS_CHECKED      0x0008
#define ODS_FOCUS        0x0010
#define ODS_DEFAULT      0x0020
#define ODS_COMBOBOXEDIT 0x1000

// WM_CTLCOLOR* (nCtlColor of CWnd::OnCtlColor)
#define CTLCOLOR_MSGBOX    0
#define CTLCOLOR_EDIT      1
#define CTLCOLOR_LISTBOX   2
#define CTLCOLOR_BTN       3
#define CTLCOLOR_DLG       4
#define CTLCOLOR_SCROLLBAR 5
#define CTLCOLOR_STATIC    6

// Virtual keys
#define VK_LBUTTON   0x01
#define VK_RBUTTON   0x02
#define VK_CANCEL    0x03
#define VK_MBUTTON   0x04
#define VK_BACK      0x08
#define VK_TAB       0x09
#define VK_CLEAR     0x0C
#define VK_RETURN    0x0D
#define VK_SHIFT     0x10
#define VK_CONTROL   0x11
#define VK_MENU      0x12
#define VK_PAUSE     0x13
#define VK_CAPITAL   0x14
#define VK_ESCAPE    0x1B
#define VK_SPACE     0x20
#define VK_PRIOR     0x21
#define VK_NEXT      0x22
#define VK_END       0x23
#define VK_HOME      0x24
#define VK_LEFT      0x25
#define VK_UP        0x26
#define VK_RIGHT     0x27
#define VK_DOWN      0x28
#define VK_SELECT    0x29
#define VK_PRINT     0x2A
#define VK_EXECUTE   0x2B
#define VK_SNAPSHOT  0x2C
#define VK_INSERT    0x2D
#define VK_DELETE    0x2E
#define VK_HELP      0x2F
#define VK_LWIN      0x5B
#define VK_RWIN      0x5C
#define VK_APPS      0x5D
#define VK_NUMPAD0   0x60
#define VK_NUMPAD1   0x61
#define VK_NUMPAD2   0x62
#define VK_NUMPAD3   0x63
#define VK_NUMPAD4   0x64
#define VK_NUMPAD5   0x65
#define VK_NUMPAD6   0x66
#define VK_NUMPAD7   0x67
#define VK_NUMPAD8   0x68
#define VK_NUMPAD9   0x69
#define VK_MULTIPLY  0x6A
#define VK_ADD       0x6B
#define VK_SEPARATOR 0x6C
#define VK_SUBTRACT  0x6D
#define VK_DECIMAL   0x6E
#define VK_DIVIDE    0x6F
#define VK_F1        0x70
#define VK_F2        0x71
#define VK_F3        0x72
#define VK_F4        0x73
#define VK_F5        0x74
#define VK_F6        0x75
#define VK_F7        0x76
#define VK_F8        0x77
#define VK_F9        0x78
#define VK_F10       0x79
#define VK_F11       0x7A
#define VK_F12       0x7B
#define VK_NUMLOCK   0x90
#define VK_SCROLL    0x91
#define VK_LSHIFT    0xA0
#define VK_RSHIFT    0xA1
#define VK_LCONTROL  0xA2
#define VK_RCONTROL  0xA3
#define VK_LMENU     0xA4
#define VK_RMENU     0xA5
#define VK_OEM_1      0xBA
#define VK_OEM_PLUS   0xBB
#define VK_OEM_COMMA  0xBC
#define VK_OEM_MINUS  0xBD
#define VK_OEM_PERIOD 0xBE
#define VK_OEM_2      0xBF
#define VK_OEM_3      0xC0
#define VK_OEM_4      0xDB
#define VK_OEM_5      0xDC
#define VK_OEM_6      0xDD
#define VK_OEM_7      0xDE
#define VK_OEM_102    0xE2

//==================================================================================
// Window styles
//==================================================================================

#define WS_OVERLAPPED   0x00000000L
#define WS_POPUP        0x80000000L
#define WS_CHILD        0x40000000L
#define WS_MINIMIZE     0x20000000L
#define WS_VISIBLE      0x10000000L
#define WS_DISABLED     0x08000000L
#define WS_CLIPSIBLINGS 0x04000000L
#define WS_CLIPCHILDREN 0x02000000L
#define WS_MAXIMIZE     0x01000000L
#define WS_CAPTION      0x00C00000L
#define WS_BORDER       0x00800000L
#define WS_DLGFRAME     0x00400000L
#define WS_VSCROLL      0x00200000L
#define WS_HSCROLL      0x00100000L
#define WS_SYSMENU      0x00080000L
#define WS_THICKFRAME   0x00040000L
#define WS_GROUP        0x00020000L
#define WS_TABSTOP      0x00010000L
#define WS_MINIMIZEBOX  0x00020000L
#define WS_MAXIMIZEBOX  0x00010000L
#define WS_TILED        WS_OVERLAPPED
#define WS_ICONIC       WS_MINIMIZE
#define WS_SIZEBOX      WS_THICKFRAME
#define WS_OVERLAPPEDWINDOW (WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_THICKFRAME|WS_MINIMIZEBOX|WS_MAXIMIZEBOX)
#define WS_POPUPWINDOW  (WS_POPUP|WS_BORDER|WS_SYSMENU)
#define WS_CHILDWINDOW  WS_CHILD

#define WS_EX_DLGMODALFRAME  0x00000001L
#define WS_EX_NOPARENTNOTIFY 0x00000004L
#define WS_EX_TOPMOST        0x00000008L
#define WS_EX_ACCEPTFILES    0x00000010L
#define WS_EX_TRANSPARENT    0x00000020L
#define WS_EX_TOOLWINDOW     0x00000080L
#define WS_EX_WINDOWEDGE     0x00000100L
#define WS_EX_CLIENTEDGE     0x00000200L
#define WS_EX_CONTEXTHELP    0x00000400L
#define WS_EX_RIGHT          0x00001000L
#define WS_EX_LEFT           0x00000000L
#define WS_EX_LEFTSCROLLBAR  0x00004000L
#define WS_EX_CONTROLPARENT  0x00010000L
#define WS_EX_STATICEDGE     0x00020000L
#define WS_EX_APPWINDOW      0x00040000L

#define DS_ABSALIGN      0x0001L
#define DS_SYSMODAL      0x0002L
#define DS_3DLOOK        0x0004L
#define DS_FIXEDSYS      0x0008L
#define DS_NOFAILCREATE  0x0010L
#define DS_LOCALEDIT     0x0020L
#define DS_SETFONT       0x0040L
#define DS_MODALFRAME    0x0080L
#define DS_NOIDLEMSG     0x0100L
#define DS_SETFOREGROUND 0x0200L
#define DS_CONTROL       0x0400L
#define DS_CENTER        0x0800L
#define DS_CENTERMOUSE   0x1000L
#define DS_CONTEXTHELP   0x2000L

// Class styles
#define CS_VREDRAW     0x0001
#define CS_HREDRAW     0x0002
#define CS_DBLCLKS     0x0008
#define CS_OWNDC       0x0020
#define CS_CLASSDC     0x0040
#define CS_PARENTDC    0x0080
#define CS_SAVEBITS    0x0800
#define CS_GLOBALCLASS 0x4000

// GetWindowLong / SetWindowLong
#define GWL_WNDPROC    (-4)
#define GWL_HINSTANCE  (-6)
#define GWL_HWNDPARENT (-8)
#define GWL_ID         (-12)
#define GWL_STYLE      (-16)
#define GWL_EXSTYLE    (-20)
#define GWL_USERDATA   (-21)
#define DWL_MSGRESULT  0
#define DWL_DLGPROC    4
#define DWL_USER       8

// GetWindow
#define GW_HWNDFIRST 0
#define GW_HWNDLAST  1
#define GW_HWNDNEXT  2
#define GW_HWNDPREV  3
#define GW_OWNER     4
#define GW_CHILD     5

// ShowWindow
#define SW_HIDE            0
#define SW_SHOWNORMAL      1
#define SW_NORMAL          1
#define SW_SHOWMINIMIZED   2
#define SW_SHOWMAXIMIZED   3
#define SW_MAXIMIZE        3
#define SW_SHOWNOACTIVATE  4
#define SW_SHOW            5
#define SW_MINIMIZE        6
#define SW_SHOWMINNOACTIVE 7
#define SW_SHOWNA          8
#define SW_RESTORE         9
#define SW_SHOWDEFAULT     10
// WM_SHOWWINDOW nStatus
#define SW_PARENTCLOSING 1
#define SW_PARENTOPENING 3

// SetWindowPos
#define SWP_NOSIZE         0x0001
#define SWP_NOMOVE         0x0002
#define SWP_NOZORDER       0x0004
#define SWP_NOREDRAW       0x0008
#define SWP_NOACTIVATE     0x0010
#define SWP_FRAMECHANGED   0x0020
#define SWP_SHOWWINDOW     0x0040
#define SWP_HIDEWINDOW     0x0080
#define SWP_NOCOPYBITS     0x0100
#define SWP_NOOWNERZORDER  0x0200
#define HWND_TOP        ((HWND)0)
#define HWND_BOTTOM     ((HWND)1)
#define HWND_TOPMOST    ((HWND)(LONG_PTR)-1)
#define HWND_NOTOPMOST  ((HWND)(LONG_PTR)-2)
#define HWND_DESKTOP    ((HWND)0)

// RedrawWindow
#define RDW_INVALIDATE      0x0001
#define RDW_INTERNALPAINT   0x0002
#define RDW_ERASE           0x0004
#define RDW_VALIDATE        0x0008
#define RDW_NOINTERNALPAINT 0x0010
#define RDW_NOERASE         0x0020
#define RDW_NOCHILDREN      0x0040
#define RDW_ALLCHILDREN     0x0080
#define RDW_UPDATENOW       0x0100
#define RDW_ERASENOW        0x0200
#define RDW_FRAME           0x0400
#define RDW_NOFRAME         0x0800

// PeekMessage
#define PM_NOREMOVE 0x0000
#define PM_REMOVE   0x0001
#define PM_NOYIELD  0x0002

// GetSystemMetrics (SM_CXSCREEN/SM_CYSCREEN are the SDL window's size)
#define SM_CXSCREEN      0
#define SM_CYSCREEN      1
#define SM_CXVSCROLL     2
#define SM_CYHSCROLL     3
#define SM_CYCAPTION     4
#define SM_CXBORDER      5
#define SM_CYBORDER      6
#define SM_CXDLGFRAME    7
#define SM_CYDLGFRAME    8
#define SM_CYVTHUMB      9
#define SM_CXHTHUMB      10
#define SM_CXICON        11
#define SM_CYICON        12
#define SM_CXCURSOR      13
#define SM_CYCURSOR      14
#define SM_CYMENU        15
#define SM_CXFULLSCREEN  16
#define SM_CYFULLSCREEN  17
#define SM_CYVSCROLL     20
#define SM_CXHSCROLL     21
#define SM_CXFRAME       32
#define SM_CYFRAME       33
#define SM_CXDOUBLECLK   36
#define SM_CYDOUBLECLK   37
#define SM_CXEDGE        45
#define SM_CYEDGE        46
#define SM_CXSMICON      49
#define SM_CYSMICON      50
#define SM_CXFIXEDFRAME  SM_CXDLGFRAME
#define SM_CYFIXEDFRAME  SM_CYDLGFRAME

// System colours (GetSysColor): Windows 95 classic values
#define COLOR_SCROLLBAR           0
#define COLOR_BACKGROUND          1
#define COLOR_ACTIVECAPTION       2
#define COLOR_INACTIVECAPTION     3
#define COLOR_MENU                4
#define COLOR_WINDOW              5
#define COLOR_WINDOWFRAME         6
#define COLOR_MENUTEXT            7
#define COLOR_WINDOWTEXT          8
#define COLOR_CAPTIONTEXT         9
#define COLOR_ACTIVEBORDER        10
#define COLOR_INACTIVEBORDER      11
#define COLOR_APPWORKSPACE        12
#define COLOR_HIGHLIGHT           13
#define COLOR_HIGHLIGHTTEXT       14
#define COLOR_BTNFACE             15
#define COLOR_BTNSHADOW           16
#define COLOR_GRAYTEXT            17
#define COLOR_BTNTEXT             18
#define COLOR_INACTIVECAPTIONTEXT 19
#define COLOR_BTNHIGHLIGHT        20
#define COLOR_3DDKSHADOW          21
#define COLOR_3DLIGHT             22
#define COLOR_INFOTEXT            23
#define COLOR_INFOBK              24
#define COLOR_DESKTOP             COLOR_BACKGROUND
#define COLOR_3DFACE              COLOR_BTNFACE
#define COLOR_3DSHADOW            COLOR_BTNSHADOW
#define COLOR_3DHIGHLIGHT         COLOR_BTNHIGHLIGHT
#define COLOR_3DHILIGHT           COLOR_BTNHIGHLIGHT
#define COLOR_BTNHILIGHT          COLOR_BTNHIGHLIGHT

// Cursors and icons (LoadCursor/LoadIcon with a NULL instance)
#define IDC_ARROW       MAKEINTRESOURCE(32512)
#define IDC_IBEAM       MAKEINTRESOURCE(32513)
#define IDC_WAIT        MAKEINTRESOURCE(32514)
#define IDC_CROSS       MAKEINTRESOURCE(32515)
#define IDC_SIZEALL     MAKEINTRESOURCE(32646)
#define IDC_NO          MAKEINTRESOURCE(32648)
#define IDC_HELP        MAKEINTRESOURCE(32651)
#define IDI_APPLICATION MAKEINTRESOURCE(32512)
#define IDI_HAND        MAKEINTRESOURCE(32513)
#define IDI_QUESTION    MAKEINTRESOURCE(32514)
#define IDI_EXCLAMATION MAKEINTRESOURCE(32515)
#define IDI_ASTERISK    MAKEINTRESOURCE(32516)

// Dialog box command IDs
#define IDOK     1
#define IDCANCEL 2
#define IDABORT  3
#define IDRETRY  4
#define IDIGNORE 5
#define IDYES    6
#define IDNO     7
#define IDCLOSE  8
#define IDHELP   9

// MessageBox
#define MB_OK                0x00000000L
#define MB_OKCANCEL          0x00000001L
#define MB_ABORTRETRYIGNORE  0x00000002L
#define MB_YESNOCANCEL       0x00000003L
#define MB_YESNO             0x00000004L
#define MB_RETRYCANCEL       0x00000005L
#define MB_ICONHAND          0x00000010L
#define MB_ICONQUESTION      0x00000020L
#define MB_ICONEXCLAMATION   0x00000030L
#define MB_ICONASTERISK      0x00000040L
#define MB_ICONWARNING       MB_ICONEXCLAMATION
#define MB_ICONERROR         MB_ICONHAND
#define MB_ICONINFORMATION   MB_ICONASTERISK
#define MB_ICONSTOP          MB_ICONHAND
#define MB_DEFBUTTON1        0x00000000L
#define MB_DEFBUTTON2        0x00000100L
#define MB_DEFBUTTON3        0x00000200L
#define MB_APPLMODAL         0x00000000L
#define MB_SYSTEMMODAL       0x00001000L
#define MB_TASKMODAL         0x00002000L
#define MB_SETFOREGROUND     0x00010000L
#define MB_TOPMOST           0x00040000L
#define MB_TYPEMASK          0x0000000FL
#define MB_ICONMASK          0x000000F0L
#define MB_DEFMASK           0x00000F00L

// Menus
#define MF_INSERT          0x00000000L
#define MF_CHANGE          0x00000080L
#define MF_APPEND          0x00000100L
#define MF_DELETE          0x00000200L
#define MF_REMOVE          0x00001000L
#define MF_BYCOMMAND       0x00000000L
#define MF_BYPOSITION      0x00000400L
#define MF_SEPARATOR       0x00000800L
#define MF_ENABLED         0x00000000L
#define MF_GRAYED          0x00000001L
#define MF_DISABLED        0x00000002L
#define MF_UNCHECKED       0x00000000L
#define MF_CHECKED         0x00000008L
#define MF_USECHECKBITMAPS 0x00000200L
#define MF_STRING          0x00000000L
#define MF_BITMAP          0x00000004L
#define MF_OWNERDRAW       0x00000100L
#define MF_POPUP           0x00000010L
#define MF_MENUBARBREAK    0x00000020L
#define MF_MENUBREAK       0x00000040L
#define MF_UNHILITE        0x00000000L
#define MF_HILITE          0x00000080L
#define MF_DEFAULT         0x00001000L
#define MF_SYSMENU         0x00002000L
#define MF_HELP            0x00004000L
#define MF_RIGHTJUSTIFY    0x00004000L
#define MF_MOUSESELECT     0x00008000L
#define MF_END             0x00000080L // menu resource: last item of a popup
#define TPM_LEFTBUTTON     0x0000L
#define TPM_RIGHTBUTTON    0x0002L
#define TPM_LEFTALIGN      0x0000L
#define TPM_CENTERALIGN    0x0004L
#define TPM_RIGHTALIGN     0x0008L
#define TPM_TOPALIGN       0x0000L
#define TPM_VCENTERALIGN   0x0010L
#define TPM_BOTTOMALIGN    0x0020L
#define TPM_NONOTIFY       0x0080L
#define TPM_RETURNCMD      0x0100L

// WinHelp
#define HELP_CONTEXT      0x0001L
#define HELP_QUIT         0x0002L
#define HELP_INDEX        0x0003L
#define HELP_CONTENTS     0x0003L
#define HELP_HELPONHELP   0x0004L
#define HELP_SETINDEX     0x0005L
#define HELP_SETCONTENTS  0x0005L
#define HELP_CONTEXTPOPUP 0x0008L
#define HELP_FORCEFILE    0x0009L
#define HELP_CONTEXTMENU  0x000AL
#define HELP_FINDER       0x000BL
#define HELP_WM_HELP      0x000CL
#define HELP_SETPOPUP_POS 0x000DL
#define HELP_KEY          0x0101L
#define HELP_COMMAND      0x0102L
#define HELP_PARTIALKEY   0x0105L
#define HELP_MULTIKEY     0x0201L
#define HELP_SETWINPOS    0x0203L

//==================================================================================
// Controls: BUTTON, STATIC, EDIT, LISTBOX, COMBOBOX, SCROLLBAR
//==================================================================================

#define BS_PUSHBUTTON      0x00000000L
#define BS_DEFPUSHBUTTON   0x00000001L
#define BS_CHECKBOX        0x00000002L
#define BS_AUTOCHECKBOX    0x00000003L
#define BS_RADIOBUTTON     0x00000004L
#define BS_3STATE          0x00000005L
#define BS_AUTO3STATE      0x00000006L
#define BS_GROUPBOX        0x00000007L
#define BS_USERBUTTON      0x00000008L
#define BS_AUTORADIOBUTTON 0x00000009L
#define BS_OWNERDRAW       0x0000000BL
#define BS_TYPEMASK        0x0000000FL
#define BS_LEFTTEXT        0x00000020L
#define BS_TEXT            0x00000000L
#define BS_ICON            0x00000040L
#define BS_BITMAP          0x00000080L
#define BS_LEFT            0x00000100L
#define BS_RIGHT           0x00000200L
#define BS_CENTER          0x00000300L
#define BS_TOP             0x00000400L
#define BS_BOTTOM          0x00000800L
#define BS_VCENTER         0x00000C00L
#define BS_PUSHLIKE        0x00001000L
#define BS_MULTILINE       0x00002000L
#define BS_NOTIFY          0x00004000L
#define BS_FLAT            0x00008000L
#define BN_CLICKED       0
#define BN_PAINT         1
#define BN_HILITE        2
#define BN_UNHILITE      3
#define BN_DISABLE       4
#define BN_DOUBLECLICKED 5
#define BN_DBLCLK        BN_DOUBLECLICKED
#define BN_SETFOCUS      6
#define BN_KILLFOCUS     7
#define BM_GETCHECK 0x00F0
#define BM_SETCHECK 0x00F1
#define BM_GETSTATE 0x00F2
#define BM_SETSTATE 0x00F3
#define BM_SETSTYLE 0x00F4
#define BM_CLICK    0x00F5
#define BM_GETIMAGE 0x00F6
#define BM_SETIMAGE 0x00F7
#define BST_UNCHECKED     0x0000
#define BST_CHECKED       0x0001
#define BST_INDETERMINATE 0x0002
#define BST_PUSHED        0x0004
#define BST_FOCUS         0x0008

#define SS_LEFT           0x00000000L
#define SS_CENTER         0x00000001L
#define SS_RIGHT          0x00000002L
#define SS_ICON           0x00000003L
#define SS_BLACKRECT      0x00000004L
#define SS_GRAYRECT       0x00000005L
#define SS_WHITERECT      0x00000006L
#define SS_BLACKFRAME     0x00000007L
#define SS_GRAYFRAME      0x00000008L
#define SS_WHITEFRAME     0x00000009L
#define SS_USERITEM       0x0000000AL
#define SS_SIMPLE         0x0000000BL
#define SS_LEFTNOWORDWRAP 0x0000000CL
#define SS_OWNERDRAW      0x0000000DL
#define SS_BITMAP         0x0000000EL
#define SS_ENHMETAFILE    0x0000000FL
#define SS_ETCHEDHORZ     0x00000010L
#define SS_ETCHEDVERT     0x00000011L
#define SS_ETCHEDFRAME    0x00000012L
#define SS_TYPEMASK       0x0000001FL
#define SS_NOPREFIX       0x00000080L
#define SS_NOTIFY         0x00000100L
#define SS_CENTERIMAGE    0x00000200L
#define SS_RIGHTJUST      0x00000400L
#define SS_REALSIZEIMAGE  0x00000800L
#define SS_SUNKEN         0x00001000L
#define STN_CLICKED 0
#define STN_DBLCLK  1
#define STN_ENABLE  2
#define STN_DISABLE 3
#define STM_SETICON  0x0170
#define STM_GETICON  0x0171
#define STM_SETIMAGE 0x0172
#define STM_GETIMAGE 0x0173
#define IMAGE_BITMAP 0
#define IMAGE_ICON   1
#define IMAGE_CURSOR 2

#define ES_LEFT        0x0000L
#define ES_CENTER      0x0001L
#define ES_RIGHT       0x0002L
#define ES_MULTILINE   0x0004L
#define ES_UPPERCASE   0x0008L
#define ES_LOWERCASE   0x0010L
#define ES_PASSWORD    0x0020L
#define ES_AUTOVSCROLL 0x0040L
#define ES_AUTOHSCROLL 0x0080L
#define ES_NOHIDESEL   0x0100L
#define ES_OEMCONVERT  0x0400L
#define ES_READONLY    0x0800L
#define ES_WANTRETURN  0x1000L
#define ES_NUMBER      0x2000L
#define EN_SETFOCUS  0x0100
#define EN_KILLFOCUS 0x0200
#define EN_CHANGE    0x0300
#define EN_UPDATE    0x0400
#define EN_ERRSPACE  0x0500
#define EN_MAXTEXT   0x0501
#define EN_HSCROLL   0x0601
#define EN_VSCROLL   0x0602
#define EM_GETSEL              0x00B0
#define EM_SETSEL              0x00B1
#define EM_GETRECT             0x00B2
#define EM_SETRECT             0x00B3
#define EM_SCROLL              0x00B5
#define EM_LINESCROLL          0x00B6
#define EM_SCROLLCARET         0x00B7
#define EM_GETMODIFY           0x00B8
#define EM_SETMODIFY           0x00B9
#define EM_GETLINECOUNT        0x00BA
#define EM_LINEINDEX           0x00BB
#define EM_LINELENGTH          0x00C1
#define EM_REPLACESEL          0x00C2
#define EM_GETLINE             0x00C4
#define EM_LIMITTEXT           0x00C5
#define EM_SETLIMITTEXT        EM_LIMITTEXT
#define EM_CANUNDO             0x00C6
#define EM_UNDO                0x00C7
#define EM_LINEFROMCHAR        0x00C9
#define EM_GETFIRSTVISIBLELINE 0x00CE
#define EM_SETREADONLY         0x00CF
#define EM_SETMARGINS          0x00D3
#define EM_GETMARGINS          0x00D4
#define EM_GETLIMITTEXT        0x00D5
#define EC_LEFTMARGIN  0x0001
#define EC_RIGHTMARGIN 0x0002
#define EC_USEFONTINFO 0xffff

#define LBS_NOTIFY            0x0001L
#define LBS_SORT              0x0002L
#define LBS_NOREDRAW          0x0004L
#define LBS_MULTIPLESEL       0x0008L
#define LBS_OWNERDRAWFIXED    0x0010L
#define LBS_OWNERDRAWVARIABLE 0x0020L
#define LBS_HASSTRINGS        0x0040L
#define LBS_USETABSTOPS       0x0080L
#define LBS_NOINTEGRALHEIGHT  0x0100L
#define LBS_MULTICOLUMN       0x0200L
#define LBS_WANTKEYBOARDINPUT 0x0400L
#define LBS_EXTENDEDSEL       0x0800L
#define LBS_DISABLENOSCROLL   0x1000L
#define LBS_NODATA            0x2000L
#define LBS_NOSEL             0x4000L
#define LBS_STANDARD          (LBS_NOTIFY|LBS_SORT|WS_VSCROLL|WS_BORDER)
#define LBN_ERRSPACE  (-2)
#define LBN_SELCHANGE 1
#define LBN_DBLCLK    2
#define LBN_SELCANCEL 3
#define LBN_SETFOCUS  4
#define LBN_KILLFOCUS 5
#define LB_OKAY    0
#define LB_ERR     (-1)
#define LB_ERRSPACE (-2)
#define LB_ADDSTRING           0x0180
#define LB_INSERTSTRING        0x0181
#define LB_DELETESTRING        0x0182
#define LB_SELITEMRANGEEX      0x0183
#define LB_RESETCONTENT        0x0184
#define LB_SETSEL              0x0185
#define LB_SETCURSEL           0x0186
#define LB_GETSEL              0x0187
#define LB_GETCURSEL           0x0188
#define LB_GETTEXT             0x0189
#define LB_GETTEXTLEN          0x018A
#define LB_GETCOUNT            0x018B
#define LB_SELECTSTRING        0x018C
#define LB_DIR                 0x018D
#define LB_GETTOPINDEX         0x018E
#define LB_FINDSTRING          0x018F
#define LB_GETSELCOUNT         0x0190
#define LB_GETSELITEMS         0x0191
#define LB_SETTABSTOPS         0x0192
#define LB_GETHORIZONTALEXTENT 0x0193
#define LB_SETHORIZONTALEXTENT 0x0194
#define LB_SETCOLUMNWIDTH      0x0195
#define LB_ADDFILE             0x0196
#define LB_SETTOPINDEX         0x0197
#define LB_GETITEMRECT         0x0198
#define LB_GETITEMDATA         0x0199
#define LB_SETITEMDATA         0x019A
#define LB_SELITEMRANGE        0x019B
#define LB_SETANCHORINDEX      0x019C
#define LB_GETANCHORINDEX      0x019D
#define LB_SETCARETINDEX       0x019E
#define LB_GETCARETINDEX       0x019F
#define LB_SETITEMHEIGHT       0x01A0
#define LB_GETITEMHEIGHT       0x01A1
#define LB_FINDSTRINGEXACT     0x01A2
#define LB_ITEMFROMPOINT       0x01A9

#define CBS_SIMPLE            0x0001L
#define CBS_DROPDOWN          0x0002L
#define CBS_DROPDOWNLIST      0x0003L
#define CBS_OWNERDRAWFIXED    0x0010L
#define CBS_OWNERDRAWVARIABLE 0x0020L
#define CBS_AUTOHSCROLL       0x0040L
#define CBS_OEMCONVERT        0x0080L
#define CBS_SORT              0x0100L
#define CBS_HASSTRINGS        0x0200L
#define CBS_NOINTEGRALHEIGHT  0x0400L
#define CBS_DISABLENOSCROLL   0x0800L
#define CBN_ERRSPACE     (-1)
#define CBN_SELCHANGE    1
#define CBN_DBLCLK       2
#define CBN_SETFOCUS     3
#define CBN_KILLFOCUS    4
#define CBN_EDITCHANGE   5
#define CBN_EDITUPDATE   6
#define CBN_DROPDOWN     7
#define CBN_CLOSEUP      8
#define CBN_SELENDOK     9
#define CBN_SELENDCANCEL 10
#define CB_OKAY 0
#define CB_ERR  (-1)
#define CB_ERRSPACE (-2)
#define CB_GETEDITSEL            0x0140
#define CB_LIMITTEXT             0x0141
#define CB_SETEDITSEL            0x0142
#define CB_ADDSTRING             0x0143
#define CB_DELETESTRING          0x0144
#define CB_DIR                   0x0145
#define CB_GETCOUNT              0x0146
#define CB_GETCURSEL             0x0147
#define CB_GETLBTEXT             0x0148
#define CB_GETLBTEXTLEN          0x0149
#define CB_INSERTSTRING          0x014A
#define CB_RESETCONTENT          0x014B
#define CB_FINDSTRING            0x014C
#define CB_SELECTSTRING          0x014D
#define CB_SETCURSEL             0x014E
#define CB_SHOWDROPDOWN          0x014F
#define CB_GETITEMDATA           0x0150
#define CB_SETITEMDATA           0x0151
#define CB_GETDROPPEDCONTROLRECT 0x0152
#define CB_SETITEMHEIGHT         0x0153
#define CB_GETITEMHEIGHT         0x0154
#define CB_SETEXTENDEDUI         0x0155
#define CB_GETEXTENDEDUI         0x0156
#define CB_GETDROPPEDSTATE       0x0157
#define CB_FINDSTRINGEXACT       0x0158

#define SBS_HORZ 0x0000L
#define SBS_VERT 0x0001L
#define SB_HORZ 0
#define SB_VERT 1
#define SB_CTL  2
#define SB_BOTH 3
#define SB_LINEUP        0
#define SB_LINELEFT      0
#define SB_LINEDOWN      1
#define SB_LINERIGHT     1
#define SB_PAGEUP        2
#define SB_PAGELEFT      2
#define SB_PAGEDOWN      3
#define SB_PAGERIGHT     3
#define SB_THUMBPOSITION 4
#define SB_THUMBTRACK    5
#define SB_TOP           6
#define SB_LEFT          6
#define SB_BOTTOM        7
#define SB_RIGHT         7
#define SB_ENDSCROLL     8

//==================================================================================
// Common controls (commctrl.h, comctl32 4.71)
//==================================================================================

#define WC_TABCONTROL   "SysTabControl32"
#define WC_LISTVIEW     "SysListView32"
#define WC_TREEVIEW     "SysTreeView32"
#define WC_HEADER       "SysHeader32"
#define UPDOWN_CLASS    "msctls_updown32"
#define HOTKEY_CLASS    "msctls_hotkey32"
#define PROGRESS_CLASS  "msctls_progress32"
#define TRACKBAR_CLASS  "msctls_trackbar32"
#define RICHEDIT_CLASS  "RICHEDIT"

struct INITCOMMONCONTROLSEX
  {
  DWORD dwSize;
  DWORD dwICC;
  };
#define ICC_LISTVIEW_CLASSES 0x00000001
#define ICC_TREEVIEW_CLASSES 0x00000002
#define ICC_TAB_CLASSES      0x00000008
#define ICC_UPDOWN_CLASS     0x00000010
#define ICC_HOTKEY_CLASS     0x00000040
#define ICC_WIN95_CLASSES    0x000000FF

// Generic notifications
#define NM_FIRST      (0U-  0U)
#define NM_OUTOFMEMORY (NM_FIRST-1)
#define NM_CLICK      (NM_FIRST-2)
#define NM_DBLCLK     (NM_FIRST-3)
#define NM_RETURN     (NM_FIRST-4)
#define NM_RCLICK     (NM_FIRST-5)
#define NM_RDBLCLK    (NM_FIRST-6)
#define NM_SETFOCUS   (NM_FIRST-7)
#define NM_KILLFOCUS  (NM_FIRST-8)
#define LVN_FIRST     (0U-100U)
#define PSN_FIRST     (0U-200U)
#define TVN_FIRST     (0U-400U)
#define TCN_FIRST     (0U-550U)
#define UDN_FIRST     (0U-721U)

// Image lists
#define CLR_NONE    0xFFFFFFFFL
#define CLR_DEFAULT 0xFF000000L
#define ILC_MASK     0x0001
#define ILC_COLOR    0x0000
#define ILC_COLORDDB 0x00FE
#define ILC_COLOR4   0x0004
#define ILC_COLOR8   0x0008
#define ILC_COLOR16  0x0010
#define ILC_COLOR24  0x0018
#define ILC_COLOR32  0x0020
#define ILD_NORMAL      0x0000
#define ILD_TRANSPARENT 0x0001
#define ILD_MASK        0x0010
#define ILD_IMAGE       0x0020
#define ILD_BLEND25     0x0002
#define ILD_BLEND50     0x0004
#define ILD_SELECTED    ILD_BLEND50
#define ILD_FOCUS       ILD_BLEND25
#define ILD_OVERLAYMASK 0x0F00
#define INDEXTOOVERLAYMASK(i) ((i) << 8)

struct IMAGEINFO
  {
  HBITMAP hbmImage;
  HBITMAP hbmMask;
  int Unused1, Unused2;
  RECT rcImage;
  };

// Tab control
#define TCS_SCROLLOPPOSITE    0x0001
#define TCS_BOTTOM            0x0002
#define TCS_RIGHT             0x0002
#define TCS_MULTISELECT       0x0004
#define TCS_FLATBUTTONS       0x0008
#define TCS_FORCEICONLEFT     0x0010
#define TCS_FORCELABELLEFT    0x0020
#define TCS_HOTTRACK          0x0040
#define TCS_VERTICAL          0x0080
#define TCS_TABS              0x0000
#define TCS_BUTTONS           0x0100
#define TCS_SINGLELINE        0x0000
#define TCS_MULTILINE         0x0200
#define TCS_RIGHTJUSTIFY      0x0000
#define TCS_FIXEDWIDTH        0x0400
#define TCS_RAGGEDRIGHT       0x0800
#define TCS_FOCUSONBUTTONDOWN 0x1000
#define TCS_OWNERDRAWFIXED    0x2000
#define TCS_TOOLTIPS          0x4000
#define TCS_FOCUSNEVER        0x8000
#define TCM_FIRST             0x1300
#define TCM_GETIMAGELIST      (TCM_FIRST + 2)
#define TCM_SETIMAGELIST      (TCM_FIRST + 3)
#define TCM_GETITEMCOUNT      (TCM_FIRST + 4)
#define TCM_GETITEM           (TCM_FIRST + 5)
#define TCM_SETITEM           (TCM_FIRST + 6)
#define TCM_INSERTITEM        (TCM_FIRST + 7)
#define TCM_DELETEITEM        (TCM_FIRST + 8)
#define TCM_DELETEALLITEMS    (TCM_FIRST + 9)
#define TCM_GETITEMRECT       (TCM_FIRST + 10)
#define TCM_GETCURSEL         (TCM_FIRST + 11)
#define TCM_SETCURSEL         (TCM_FIRST + 12)
#define TCM_HITTEST           (TCM_FIRST + 13)
#define TCM_SETITEMEXTRA      (TCM_FIRST + 14)
#define TCM_ADJUSTRECT        (TCM_FIRST + 40)
#define TCM_SETITEMSIZE       (TCM_FIRST + 41)
#define TCM_REMOVEIMAGE       (TCM_FIRST + 42)
#define TCM_SETPADDING        (TCM_FIRST + 43)
#define TCM_GETROWCOUNT       (TCM_FIRST + 44)
#define TCM_GETCURFOCUS       (TCM_FIRST + 47)
#define TCM_SETCURFOCUS       (TCM_FIRST + 48)
#define TCIF_TEXT       0x0001
#define TCIF_IMAGE      0x0002
#define TCIF_RTLREADING 0x0004
#define TCIF_PARAM      0x0008
#define TCHT_NOWHERE     0x0001
#define TCHT_ONITEMICON  0x0002
#define TCHT_ONITEMLABEL 0x0004
#define TCHT_ONITEM      (TCHT_ONITEMICON | TCHT_ONITEMLABEL)
#define TCN_KEYDOWN      (TCN_FIRST - 0)
#define TCN_SELCHANGE    (TCN_FIRST - 1)
#define TCN_SELCHANGING  (TCN_FIRST - 2)

struct TCITEM
  {
  UINT mask;
  DWORD dwState;
  DWORD dwStateMask;
  LPSTR pszText;
  int cchTextMax;
  int iImage;
  LPARAM lParam;
  };
typedef TCITEM TC_ITEM;
typedef TCITEM *LPTCITEM;

struct TCHITTESTINFO
  {
  POINT pt;
  UINT flags;
  };
typedef TCHITTESTINFO TC_HITTESTINFO;
typedef TCHITTESTINFO *LPTCHITTESTINFO;

struct NMTCKEYDOWN
  {
  NMHDR hdr;
  WORD wVKey;
  UINT flags;
  };
typedef NMTCKEYDOWN TC_KEYDOWN;

// List view
#define LVS_ICON            0x0000
#define LVS_REPORT          0x0001
#define LVS_SMALLICON       0x0002
#define LVS_LIST            0x0003
#define LVS_TYPEMASK        0x0003
#define LVS_SINGLESEL       0x0004
#define LVS_SHOWSELALWAYS   0x0008
#define LVS_SORTASCENDING   0x0010
#define LVS_SORTDESCENDING  0x0020
#define LVS_SHAREIMAGELISTS 0x0040
#define LVS_NOLABELWRAP     0x0080
#define LVS_AUTOARRANGE     0x0100
#define LVS_EDITLABELS      0x0200
#define LVS_OWNERDRAWFIXED  0x0400
#define LVS_ALIGNTOP        0x0000
#define LVS_ALIGNLEFT       0x0800
#define LVS_ALIGNMASK       0x0c00
#define LVS_OWNERDATA       0x1000
#define LVS_NOSCROLL        0x2000
#define LVS_NOCOLUMNHEADER  0x4000
#define LVS_NOSORTHEADER    0x8000
#define LVS_EX_GRIDLINES        0x00000001
#define LVS_EX_SUBITEMIMAGES    0x00000002
#define LVS_EX_CHECKBOXES       0x00000004
#define LVS_EX_TRACKSELECT      0x00000008
#define LVS_EX_HEADERDRAGDROP   0x00000010
#define LVS_EX_FULLROWSELECT    0x00000020
#define LVS_EX_ONECLICKACTIVATE 0x00000040
#define LVS_EX_TWOCLICKACTIVATE 0x00000080
#define LVM_FIRST                    0x1000
#define LVM_GETBKCOLOR               (LVM_FIRST + 0)
#define LVM_SETBKCOLOR               (LVM_FIRST + 1)
#define LVM_GETIMAGELIST             (LVM_FIRST + 2)
#define LVM_SETIMAGELIST             (LVM_FIRST + 3)
#define LVM_GETITEMCOUNT             (LVM_FIRST + 4)
#define LVM_GETITEM                  (LVM_FIRST + 5)
#define LVM_SETITEM                  (LVM_FIRST + 6)
#define LVM_INSERTITEM               (LVM_FIRST + 7)
#define LVM_DELETEITEM               (LVM_FIRST + 8)
#define LVM_DELETEALLITEMS           (LVM_FIRST + 9)
#define LVM_GETCALLBACKMASK          (LVM_FIRST + 10)
#define LVM_SETCALLBACKMASK          (LVM_FIRST + 11)
#define LVM_GETNEXTITEM              (LVM_FIRST + 12)
#define LVM_FINDITEM                 (LVM_FIRST + 13)
#define LVM_GETITEMRECT              (LVM_FIRST + 14)
#define LVM_SETITEMPOSITION          (LVM_FIRST + 15)
#define LVM_GETITEMPOSITION          (LVM_FIRST + 16)
#define LVM_GETSTRINGWIDTH           (LVM_FIRST + 17)
#define LVM_HITTEST                  (LVM_FIRST + 18)
#define LVM_ENSUREVISIBLE            (LVM_FIRST + 19)
#define LVM_SCROLL                   (LVM_FIRST + 20)
#define LVM_REDRAWITEMS              (LVM_FIRST + 21)
#define LVM_ARRANGE                  (LVM_FIRST + 22)
#define LVM_EDITLABEL                (LVM_FIRST + 23)
#define LVM_GETEDITCONTROL           (LVM_FIRST + 24)
#define LVM_GETCOLUMN                (LVM_FIRST + 25)
#define LVM_SETCOLUMN                (LVM_FIRST + 26)
#define LVM_INSERTCOLUMN             (LVM_FIRST + 27)
#define LVM_DELETECOLUMN             (LVM_FIRST + 28)
#define LVM_GETCOLUMNWIDTH           (LVM_FIRST + 29)
#define LVM_SETCOLUMNWIDTH           (LVM_FIRST + 30)
#define LVM_GETHEADER                (LVM_FIRST + 31)
#define LVM_CREATEDRAGIMAGE          (LVM_FIRST + 33)
#define LVM_GETVIEWRECT              (LVM_FIRST + 34)
#define LVM_GETTEXTCOLOR             (LVM_FIRST + 35)
#define LVM_SETTEXTCOLOR             (LVM_FIRST + 36)
#define LVM_GETTEXTBKCOLOR           (LVM_FIRST + 37)
#define LVM_SETTEXTBKCOLOR           (LVM_FIRST + 38)
#define LVM_GETTOPINDEX              (LVM_FIRST + 39)
#define LVM_GETCOUNTPERPAGE          (LVM_FIRST + 40)
#define LVM_GETORIGIN                (LVM_FIRST + 41)
#define LVM_UPDATE                   (LVM_FIRST + 42)
#define LVM_SETITEMSTATE             (LVM_FIRST + 43)
#define LVM_GETITEMSTATE             (LVM_FIRST + 44)
#define LVM_GETITEMTEXT              (LVM_FIRST + 45)
#define LVM_SETITEMTEXT              (LVM_FIRST + 46)
#define LVM_SETITEMCOUNT             (LVM_FIRST + 47)
#define LVM_SORTITEMS                (LVM_FIRST + 48)
#define LVM_SETITEMPOSITION32        (LVM_FIRST + 49)
#define LVM_GETSELECTEDCOUNT         (LVM_FIRST + 50)
#define LVM_GETITEMSPACING           (LVM_FIRST + 51)
#define LVM_SETICONSPACING           (LVM_FIRST + 53)
#define LVM_SETEXTENDEDLISTVIEWSTYLE (LVM_FIRST + 54)
#define LVM_GETEXTENDEDLISTVIEWSTYLE (LVM_FIRST + 55)
#define LVIF_TEXT        0x0001
#define LVIF_IMAGE       0x0002
#define LVIF_PARAM       0x0004
#define LVIF_STATE       0x0008
#define LVIF_INDENT      0x0010
#define LVIF_DI_SETITEM  0x1000
#define LVIS_FOCUSED        0x0001
#define LVIS_SELECTED       0x0002
#define LVIS_CUT            0x0004
#define LVIS_DROPHILITED    0x0008
#define LVIS_OVERLAYMASK    0x0F00
#define LVIS_STATEIMAGEMASK 0xF000
#define INDEXTOSTATEIMAGEMASK(i) ((i) << 12)
#define LPSTR_TEXTCALLBACK ((LPSTR)-1L)
#define I_IMAGECALLBACK    (-1)
#define LVNI_ALL         0x0000
#define LVNI_FOCUSED     0x0001
#define LVNI_SELECTED    0x0002
#define LVNI_CUT         0x0004
#define LVNI_DROPHILITED 0x0008
#define LVNI_ABOVE       0x0100
#define LVNI_BELOW       0x0200
#define LVNI_TOLEFT      0x0400
#define LVNI_TORIGHT     0x0800
#define LVSIL_NORMAL 0
#define LVSIL_SMALL  1
#define LVSIL_STATE  2
#define LVIR_BOUNDS       0
#define LVIR_ICON         1
#define LVIR_LABEL        2
#define LVIR_SELECTBOUNDS 3
#define LVHT_NOWHERE         0x0001
#define LVHT_ONITEMICON      0x0002
#define LVHT_ONITEMLABEL     0x0004
#define LVHT_ONITEMSTATEICON 0x0008
#define LVHT_ONITEM          (LVHT_ONITEMICON | LVHT_ONITEMLABEL | LVHT_ONITEMSTATEICON)
#define LVHT_ABOVE           0x0008
#define LVHT_BELOW           0x0010
#define LVHT_TORIGHT         0x0020
#define LVHT_TOLEFT          0x0040
#define LVCF_FMT     0x0001
#define LVCF_WIDTH   0x0002
#define LVCF_TEXT    0x0004
#define LVCF_SUBITEM 0x0008
#define LVCFMT_LEFT   0x0000
#define LVCFMT_RIGHT  0x0001
#define LVCFMT_CENTER 0x0002
#define LVCFMT_JUSTIFYMASK 0x0003
#define LVSCW_AUTOSIZE           (-1)
#define LVSCW_AUTOSIZE_USEHEADER (-2)
#define LVA_DEFAULT    0x0000
#define LVA_ALIGNLEFT  0x0001
#define LVA_ALIGNTOP   0x0002
#define LVA_SNAPTOGRID 0x0005
#define LVFI_PARAM     0x0001
#define LVFI_STRING    0x0002
#define LVFI_PARTIAL   0x0008
#define LVN_ITEMCHANGING    (LVN_FIRST-0)
#define LVN_ITEMCHANGED     (LVN_FIRST-1)
#define LVN_INSERTITEM      (LVN_FIRST-2)
#define LVN_DELETEITEM      (LVN_FIRST-3)
#define LVN_DELETEALLITEMS  (LVN_FIRST-4)
#define LVN_BEGINLABELEDIT  (LVN_FIRST-5)
#define LVN_ENDLABELEDIT    (LVN_FIRST-6)
#define LVN_COLUMNCLICK     (LVN_FIRST-8)
#define LVN_BEGINDRAG       (LVN_FIRST-9)
#define LVN_BEGINRDRAG      (LVN_FIRST-11)
#define LVN_GETDISPINFO     (LVN_FIRST-50)
#define LVN_SETDISPINFO     (LVN_FIRST-51)
#define LVN_KEYDOWN         (LVN_FIRST-55)

struct LVITEM
  {
  UINT mask;
  int iItem;
  int iSubItem;
  UINT state;
  UINT stateMask;
  LPSTR pszText;
  int cchTextMax;
  int iImage;
  LPARAM lParam;
  int iIndent;
  };
typedef LVITEM LV_ITEM;
typedef LVITEM *LPLVITEM;

struct LVCOLUMN
  {
  UINT mask;
  int fmt;
  int cx;
  LPSTR pszText;
  int cchTextMax;
  int iSubItem;
  };
typedef LVCOLUMN LV_COLUMN;
typedef LVCOLUMN *LPLVCOLUMN;

struct LVFINDINFO
  {
  UINT flags;
  LPCSTR psz;
  LPARAM lParam;
  POINT pt;
  UINT vkDirection;
  };
typedef LVFINDINFO LV_FINDINFO;

struct LVHITTESTINFO
  {
  POINT pt;
  UINT flags;
  int iItem;
  };
typedef LVHITTESTINFO LV_HITTESTINFO;

struct NMLISTVIEW
  {
  NMHDR hdr;
  int iItem;
  int iSubItem;
  UINT uNewState;
  UINT uOldState;
  UINT uChanged;
  POINT ptAction;
  LPARAM lParam;
  };
typedef NMLISTVIEW NM_LISTVIEW;
typedef NMLISTVIEW *LPNMLISTVIEW;

struct NMLVKEYDOWN
  {
  NMHDR hdr;
  WORD wVKey;
  UINT flags;
  };
typedef NMLVKEYDOWN LV_KEYDOWN;

struct NMLVDISPINFO
  {
  NMHDR hdr;
  LVITEM item;
  };
typedef NMLVDISPINFO LV_DISPINFO;

typedef int (CALLBACK *PFNLVCOMPARE)(LPARAM, LPARAM, LPARAM);

// Tree view
#define TVS_HASBUTTONS      0x0001
#define TVS_HASLINES        0x0002
#define TVS_LINESATROOT     0x0004
#define TVS_EDITLABELS      0x0008
#define TVS_DISABLEDRAGDROP 0x0010
#define TVS_SHOWSELALWAYS   0x0020
#define TVS_NOTOOLTIPS      0x0080
#define TVS_CHECKBOXES      0x0100
#define TVS_TRACKSELECT     0x0200
#define TV_FIRST              0x1100
#define TVM_INSERTITEM        (TV_FIRST + 0)
#define TVM_DELETEITEM        (TV_FIRST + 1)
#define TVM_EXPAND            (TV_FIRST + 2)
#define TVM_GETITEMRECT       (TV_FIRST + 4)
#define TVM_GETCOUNT          (TV_FIRST + 5)
#define TVM_GETINDENT         (TV_FIRST + 6)
#define TVM_SETINDENT         (TV_FIRST + 7)
#define TVM_GETIMAGELIST      (TV_FIRST + 8)
#define TVM_SETIMAGELIST      (TV_FIRST + 9)
#define TVM_GETNEXTITEM       (TV_FIRST + 10)
#define TVM_SELECTITEM        (TV_FIRST + 11)
#define TVM_GETITEM           (TV_FIRST + 12)
#define TVM_SETITEM           (TV_FIRST + 13)
#define TVM_EDITLABEL         (TV_FIRST + 14)
#define TVM_GETEDITCONTROL    (TV_FIRST + 15)
#define TVM_GETVISIBLECOUNT   (TV_FIRST + 16)
#define TVM_HITTEST           (TV_FIRST + 17)
#define TVM_CREATEDRAGIMAGE   (TV_FIRST + 18)
#define TVM_SORTCHILDREN      (TV_FIRST + 19)
#define TVM_ENSUREVISIBLE     (TV_FIRST + 20)
#define TVM_SORTCHILDRENCB    (TV_FIRST + 21)
#define TVM_ENDEDITLABELNOW   (TV_FIRST + 22)
#define TVIF_TEXT          0x0001
#define TVIF_IMAGE         0x0002
#define TVIF_PARAM         0x0004
#define TVIF_STATE         0x0008
#define TVIF_HANDLE        0x0010
#define TVIF_SELECTEDIMAGE 0x0020
#define TVIF_CHILDREN      0x0040
#define TVIS_SELECTED       0x0002
#define TVIS_CUT            0x0004
#define TVIS_DROPHILITED    0x0008
#define TVIS_BOLD           0x0010
#define TVIS_EXPANDED       0x0020
#define TVIS_EXPANDEDONCE   0x0040
#define TVIS_OVERLAYMASK    0x0F00
#define TVIS_STATEIMAGEMASK 0xF000
#define TVIS_USERMASK       0xF000
#define I_CHILDRENCALLBACK (-1)
#define TVI_ROOT  ((HTREEITEM)(ULONG_PTR)-0x10000)
#define TVI_FIRST ((HTREEITEM)(ULONG_PTR)-0x0FFFF)
#define TVI_LAST  ((HTREEITEM)(ULONG_PTR)-0x0FFFE)
#define TVI_SORT  ((HTREEITEM)(ULONG_PTR)-0x0FFFD)
#define TVE_COLLAPSE      0x0001
#define TVE_EXPAND        0x0002
#define TVE_TOGGLE        0x0003
#define TVE_COLLAPSERESET 0x8000
#define TVSIL_NORMAL 0
#define TVSIL_STATE  2
#define TVGN_ROOT            0x0000
#define TVGN_NEXT            0x0001
#define TVGN_PREVIOUS        0x0002
#define TVGN_PARENT          0x0003
#define TVGN_CHILD           0x0004
#define TVGN_FIRSTVISIBLE    0x0005
#define TVGN_NEXTVISIBLE     0x0006
#define TVGN_PREVIOUSVISIBLE 0x0007
#define TVGN_DROPHILITE      0x0008
#define TVGN_CARET           0x0009
#define TVHT_NOWHERE         0x0001
#define TVHT_ONITEMICON      0x0002
#define TVHT_ONITEMLABEL     0x0004
#define TVHT_ONITEMINDENT    0x0008
#define TVHT_ONITEMBUTTON    0x0010
#define TVHT_ONITEMRIGHT     0x0020
#define TVHT_ONITEMSTATEICON 0x0040
#define TVHT_ONITEM          (TVHT_ONITEMICON | TVHT_ONITEMLABEL | TVHT_ONITEMSTATEICON)
#define TVHT_ABOVE           0x0100
#define TVHT_BELOW           0x0200
#define TVHT_TORIGHT         0x0400
#define TVHT_TOLEFT          0x0800
#define TVC_UNKNOWN    0x0000
#define TVC_BYMOUSE    0x0001
#define TVC_BYKEYBOARD 0x0002
#define TVN_SELCHANGING    (TVN_FIRST-1)
#define TVN_SELCHANGED     (TVN_FIRST-2)
#define TVN_GETDISPINFO    (TVN_FIRST-3)
#define TVN_SETDISPINFO    (TVN_FIRST-4)
#define TVN_ITEMEXPANDING  (TVN_FIRST-5)
#define TVN_ITEMEXPANDED   (TVN_FIRST-6)
#define TVN_BEGINDRAG      (TVN_FIRST-7)
#define TVN_BEGINRDRAG     (TVN_FIRST-8)
#define TVN_DELETEITEM     (TVN_FIRST-9)
#define TVN_BEGINLABELEDIT (TVN_FIRST-10)
#define TVN_ENDLABELEDIT   (TVN_FIRST-11)
#define TVN_KEYDOWN        (TVN_FIRST-12)

struct TVITEM
  {
  UINT mask;
  HTREEITEM hItem;
  UINT state;
  UINT stateMask;
  LPSTR pszText;
  int cchTextMax;
  int iImage;
  int iSelectedImage;
  int cChildren;
  LPARAM lParam;
  };
typedef TVITEM TV_ITEM;
typedef TVITEM *LPTVITEM;

struct TVINSERTSTRUCT
  {
  HTREEITEM hParent;
  HTREEITEM hInsertAfter;
  TVITEM item;
  };
typedef TVINSERTSTRUCT TV_INSERTSTRUCT;
typedef TVINSERTSTRUCT *LPTVINSERTSTRUCT, *LPTV_INSERTSTRUCT;

struct TVHITTESTINFO
  {
  POINT pt;
  UINT flags;
  HTREEITEM hItem;
  };
typedef TVHITTESTINFO TV_HITTESTINFO;

struct NMTREEVIEW
  {
  NMHDR hdr;
  UINT action;
  TVITEM itemOld;
  TVITEM itemNew;
  POINT ptDrag;
  };
typedef NMTREEVIEW NM_TREEVIEW;
typedef NMTREEVIEW *LPNMTREEVIEW;

struct NMTVKEYDOWN
  {
  NMHDR hdr;
  WORD wVKey;
  UINT flags;
  };
typedef NMTVKEYDOWN TV_KEYDOWN;

typedef int (CALLBACK *PFNTVCOMPARE)(LPARAM, LPARAM, LPARAM);
struct TVSORTCB
  {
  HTREEITEM hParent;
  PFNTVCOMPARE lpfnCompare;
  LPARAM lParam;
  };

// Up-down control
#define UDS_WRAP        0x0001
#define UDS_SETBUDDYINT 0x0002
#define UDS_ALIGNRIGHT  0x0004
#define UDS_ALIGNLEFT   0x0008
#define UDS_AUTOBUDDY   0x0010
#define UDS_ARROWKEYS   0x0020
#define UDS_HORZ        0x0040
#define UDS_NOTHOUSANDS 0x0080
#define UD_MAXVAL 0x7fff
#define UD_MINVAL (-UD_MAXVAL)
#define UDM_SETRANGE (WM_USER+101)
#define UDM_GETRANGE (WM_USER+102)
#define UDM_SETPOS   (WM_USER+103)
#define UDM_GETPOS   (WM_USER+104)
#define UDM_SETBUDDY (WM_USER+105)
#define UDM_GETBUDDY (WM_USER+106)
#define UDM_SETACCEL (WM_USER+107)
#define UDM_GETACCEL (WM_USER+108)
#define UDM_SETBASE  (WM_USER+109)
#define UDM_GETBASE  (WM_USER+110)
#define UDN_DELTAPOS (UDN_FIRST - 1)

struct UDACCEL
  {
  UINT nSec;
  UINT nInc;
  };

struct NMUPDOWN
  {
  NMHDR hdr;
  int iPos;
  int iDelta;
  };
typedef NMUPDOWN NM_UPDOWN;
typedef NMUPDOWN *LPNMUPDOWN;

// Hot key control
#define HKM_SETHOTKEY (WM_USER+1)
#define HKM_GETHOTKEY (WM_USER+2)
#define HKM_SETRULES  (WM_USER+3)
#define HOTKEYF_SHIFT   0x01
#define HOTKEYF_CONTROL 0x02
#define HOTKEYF_ALT     0x04
#define HOTKEYF_EXT     0x08
#define HKCOMB_NONE 0x0001
#define HKCOMB_S    0x0002
#define HKCOMB_C    0x0004
#define HKCOMB_A    0x0008
#define HKCOMB_SC   0x0010
#define HKCOMB_SA   0x0020
#define HKCOMB_CA   0x0040
#define HKCOMB_SCA  0x0080

// Rich edit control (richedit.h, RichEdit 1.0)
#define EM_CANPASTE          (WM_USER + 50)
#define EM_DISPLAYBAND       (WM_USER + 51)
#define EM_EXGETSEL          (WM_USER + 52)
#define EM_EXLIMITTEXT       (WM_USER + 53)
#define EM_EXLINEFROMCHAR    (WM_USER + 54)
#define EM_EXSETSEL          (WM_USER + 55)
#define EM_FINDTEXT          (WM_USER + 56)
#define EM_FORMATRANGE       (WM_USER + 57)
#define EM_GETCHARFORMAT     (WM_USER + 58)
#define EM_GETEVENTMASK      (WM_USER + 59)
#define EM_GETOLEINTERFACE   (WM_USER + 60)
#define EM_GETPARAFORMAT     (WM_USER + 61)
#define EM_GETSELTEXT        (WM_USER + 62)
#define EM_HIDESELECTION     (WM_USER + 63)
#define EM_PASTESPECIAL      (WM_USER + 64)
#define EM_REQUESTRESIZE     (WM_USER + 65)
#define EM_SELECTIONTYPE     (WM_USER + 66)
#define EM_SETBKGNDCOLOR     (WM_USER + 67)
#define EM_SETCHARFORMAT     (WM_USER + 68)
#define EM_SETEVENTMASK      (WM_USER + 69)
#define EM_SETOLECALLBACK    (WM_USER + 70)
#define EM_SETPARAFORMAT     (WM_USER + 71)
#define EM_SETTARGETDEVICE   (WM_USER + 72)
#define EM_STREAMIN          (WM_USER + 73)
#define EM_STREAMOUT         (WM_USER + 74)
#define EM_GETTEXTRANGE      (WM_USER + 75)
#define EM_FINDWORDBREAK     (WM_USER + 76)
#define EM_SETOPTIONS        (WM_USER + 77)
#define EM_GETOPTIONS        (WM_USER + 78)
#define EM_FINDTEXTEX        (WM_USER + 79)
#define ES_SAVESEL        0x00008000
#define ES_SUNKEN         0x00004000
#define ES_DISABLENOSCROLL 0x00002000
#define ES_SELECTIONBAR   0x01000000
#define SF_TEXT      0x0001
#define SF_RTF       0x0002
#define SF_RTFNOOBJS 0x0003
#define SFF_SELECTION 0x8000
#define SCF_DEFAULT   0x0000
#define SCF_SELECTION 0x0001
#define SCF_WORD      0x0002
#define SCF_ALL       0x0004
#define CFM_BOLD      0x00000001
#define CFM_ITALIC    0x00000002
#define CFM_UNDERLINE 0x00000004
#define CFM_STRIKEOUT 0x00000008
#define CFM_PROTECTED 0x00000010
#define CFM_SIZE      0x80000000
#define CFM_COLOR     0x40000000
#define CFM_FACE      0x20000000
#define CFM_OFFSET    0x10000000
#define CFM_CHARSET   0x08000000
#define CFE_BOLD      0x0001
#define CFE_ITALIC    0x0002
#define CFE_UNDERLINE 0x0004
#define CFE_STRIKEOUT 0x0008
#define CFE_PROTECTED 0x0010
#define CFE_AUTOCOLOR 0x40000000
#define PFM_STARTINDENT 0x00000001
#define PFM_RIGHTINDENT 0x00000002
#define PFM_OFFSET      0x00000004
#define PFM_ALIGNMENT   0x00000008
#define PFA_LEFT   0x0001
#define PFA_RIGHT  0x0002
#define PFA_CENTER 0x0003
#define ENM_NONE      0x00000000
#define ENM_CHANGE    0x00000001
#define ENM_UPDATE    0x00000002
#define ENM_SELCHANGE 0x00080000
#define EN_MSGFILTER  0x0700
#define EN_REQUESTRESIZE 0x0701
#define EN_SELCHANGE  0x0702

struct CHARRANGE
  {
  LONG cpMin;
  LONG cpMax;
  };

struct CHARFORMAT
  {
  UINT cbSize;
  DWORD dwMask;
  DWORD dwEffects;
  LONG yHeight;  // twips
  LONG yOffset;
  COLORREF crTextColor;
  BYTE bCharSet;
  BYTE bPitchAndFamily;
  char szFaceName[LF_FACESIZE];
  };
typedef CHARFORMAT CHARFORMATA;

#define MAX_TAB_STOPS 32
struct PARAFORMAT
  {
  UINT cbSize;
  DWORD dwMask;
  WORD wNumbering;
  WORD wReserved;
  LONG dxStartIndent;
  LONG dxRightIndent;
  LONG dxOffset;
  WORD wAlignment;
  short cTabCount;
  LONG rgxTabs[MAX_TAB_STOPS];
  };

typedef DWORD (CALLBACK *EDITSTREAMCALLBACK)(DWORD_PTR dwCookie, LPBYTE pbBuff, LONG cb, LONG *pcb);
struct EDITSTREAM
  {
  DWORD_PTR dwCookie;
  DWORD dwError;
  EDITSTREAMCALLBACK pfnCallback;
  };

// Property sheets (prsht.h)
#define PSP_DEFAULT      0x0000
#define PSP_DLGINDIRECT  0x0001
#define PSP_USEHICON     0x0002
#define PSP_USEICONID    0x0004
#define PSP_USETITLE     0x0008
#define PSP_RTLREADING   0x0010
#define PSP_HASHELP      0x0020
#define PSP_USEREFPARENT 0x0040
#define PSP_USECALLBACK  0x0080
#define PSH_DEFAULT       0x0000
#define PSH_PROPTITLE     0x0001
#define PSH_USEHICON      0x0002
#define PSH_USEICONID     0x0004
#define PSH_PROPSHEETPAGE 0x0008
#define PSH_WIZARD        0x0020
#define PSH_USEPSTARTPAGE 0x0040
#define PSH_NOAPPLYNOW    0x0080
#define PSH_USECALLBACK   0x0100
#define PSH_HASHELP       0x0200
#define PSH_MODELESS      0x0400
#define PSH_RTLREADING    0x0800
#define PSM_SETCURSEL           (WM_USER + 101)
#define PSM_REMOVEPAGE          (WM_USER + 102)
#define PSM_ADDPAGE             (WM_USER + 103)
#define PSM_CHANGED             (WM_USER + 104)
#define PSM_RESTARTWINDOWS      (WM_USER + 105)
#define PSM_REBOOTSYSTEM        (WM_USER + 106)
#define PSM_CANCELTOCLOSE       (WM_USER + 107)
#define PSM_QUERYSIBLINGS       (WM_USER + 108)
#define PSM_UNCHANGED           (WM_USER + 109)
#define PSM_APPLY               (WM_USER + 110)
#define PSM_SETTITLE            (WM_USER + 111)
#define PSM_SETWIZBUTTONS       (WM_USER + 112)
#define PSM_PRESSBUTTON         (WM_USER + 113)
#define PSM_SETCURSELID         (WM_USER + 114)
#define PSM_SETFINISHTEXT       (WM_USER + 115)
#define PSM_GETTABCONTROL       (WM_USER + 116)
#define PSM_ISDIALOGMESSAGE     (WM_USER + 117)
#define PSM_GETCURRENTPAGEHWND  (WM_USER + 118)
#define PSN_SETACTIVE    (PSN_FIRST-0)
#define PSN_KILLACTIVE   (PSN_FIRST-1)
#define PSN_APPLY        (PSN_FIRST-2)
#define PSN_RESET        (PSN_FIRST-3)
#define PSN_HELP         (PSN_FIRST-5)
#define PSN_WIZBACK      (PSN_FIRST-6)
#define PSN_WIZNEXT      (PSN_FIRST-7)
#define PSN_WIZFINISH    (PSN_FIRST-8)
#define PSN_QUERYCANCEL  (PSN_FIRST-9)
#define PSNRET_NOERROR              0
#define PSNRET_INVALID              1
#define PSNRET_INVALID_NOCHANGEPAGE 2
#define PSBTN_BACK     0
#define PSBTN_NEXT     1
#define PSBTN_FINISH   2
#define PSBTN_OK       3
#define PSBTN_APPLYNOW 4
#define PSBTN_CANCEL   5
#define PSBTN_HELP     6
#define ID_PSRESTARTWINDOWS 0x2
#define ID_PSREBOOTSYSTEM   (ID_PSRESTARTWINDOWS | 0x1)

struct PROPSHEETPAGE;
typedef UINT (CALLBACK *LPFNPSPCALLBACK)(HWND hwnd, UINT uMsg, PROPSHEETPAGE *ppsp);
typedef int (CALLBACK *PFNPROPSHEETCALLBACK)(HWND, UINT, LPARAM);

struct PROPSHEETPAGE
  {
  DWORD dwSize;
  DWORD dwFlags;
  HINSTANCE hInstance;
  union { LPCSTR pszTemplate; LPCDLGTEMPLATE pResource; };
  union { HICON hIcon; LPCSTR pszIcon; };
  LPCSTR pszTitle;
  DLGPROC pfnDlgProc;
  LPARAM lParam;
  LPFNPSPCALLBACK pfnCallback;
  UINT *pcRefParent;
  };
typedef PROPSHEETPAGE *LPPROPSHEETPAGE;
typedef const PROPSHEETPAGE *LPCPROPSHEETPAGE;

struct PROPSHEETHEADER
  {
  DWORD dwSize;
  DWORD dwFlags;
  HWND hwndParent;
  HINSTANCE hInstance;
  union { HICON hIcon; LPCSTR pszIcon; };
  LPCSTR pszCaption;
  UINT nPages;
  union { UINT nStartPage; LPCSTR pStartPage; };
  union { LPCPROPSHEETPAGE ppsp; HPROPSHEETPAGE *phpage; };
  PFNPROPSHEETCALLBACK pfnCallback;
  };
typedef PROPSHEETHEADER *LPPROPSHEETHEADER;

struct PSHNOTIFY
  {
  NMHDR hdr;
  LPARAM lParam;
  };

//==================================================================================
// Common dialogs (commdlg.h)
//==================================================================================

#define OFN_READONLY             0x00000001
#define OFN_OVERWRITEPROMPT      0x00000002
#define OFN_HIDEREADONLY         0x00000004
#define OFN_NOCHANGEDIR          0x00000008
#define OFN_SHOWHELP             0x00000010
#define OFN_ENABLEHOOK           0x00000020
#define OFN_ENABLETEMPLATE       0x00000040
#define OFN_ENABLETEMPLATEHANDLE 0x00000080
#define OFN_NOVALIDATE           0x00000100
#define OFN_ALLOWMULTISELECT     0x00000200
#define OFN_EXTENSIONDIFFERENT   0x00000400
#define OFN_PATHMUSTEXIST        0x00000800
#define OFN_FILEMUSTEXIST        0x00001000
#define OFN_CREATEPROMPT         0x00002000
#define OFN_SHAREAWARE           0x00004000
#define OFN_NOREADONLYRETURN     0x00008000
#define OFN_NOTESTFILECREATE     0x00010000
#define OFN_EXPLORER             0x00080000
#define OFN_NODEREFERENCELINKS   0x00100000
#define OFN_LONGNAMES            0x00200000

typedef UINT_PTR (CALLBACK *LPOFNHOOKPROC)(HWND, UINT, WPARAM, LPARAM);
struct OPENFILENAME
  {
  DWORD lStructSize;
  HWND hwndOwner;
  HINSTANCE hInstance;
  LPCSTR lpstrFilter;
  LPSTR lpstrCustomFilter;
  DWORD nMaxCustFilter;
  DWORD nFilterIndex;
  LPSTR lpstrFile;
  DWORD nMaxFile;
  LPSTR lpstrFileTitle;
  DWORD nMaxFileTitle;
  LPCSTR lpstrInitialDir;
  LPCSTR lpstrTitle;
  DWORD Flags;
  WORD nFileOffset;
  WORD nFileExtension;
  LPCSTR lpstrDefExt;
  LPARAM lCustData;
  LPOFNHOOKPROC lpfnHook;
  LPCSTR lpTemplateName;
  };
typedef OPENFILENAME *LPOPENFILENAME;

#define CF_SCREENFONTS          0x00000001
#define CF_PRINTERFONTS         0x00000002
#define CF_BOTH                 (CF_SCREENFONTS | CF_PRINTERFONTS)
#define CF_SHOWHELP             0x00000004
#define CF_ENABLEHOOK           0x00000008
#define CF_ENABLETEMPLATE       0x00000010
#define CF_ENABLETEMPLATEHANDLE 0x00000020
#define CF_INITTOLOGFONTSTRUCT  0x00000040
#define CF_USESTYLE             0x00000080
#define CF_EFFECTS              0x00000100
#define CF_APPLY                0x00000200
#define CF_ANSIONLY             0x00000400
#define CF_SCRIPTSONLY          CF_ANSIONLY
#define CF_NOVECTORFONTS        0x00000800
#define CF_NOOEMFONTS           CF_NOVECTORFONTS
#define CF_NOSIMULATIONS        0x00001000
#define CF_LIMITSIZE            0x00002000
#define CF_FIXEDPITCHONLY       0x00004000
#define CF_WYSIWYG              0x00008000
#define CF_FORCEFONTEXIST       0x00010000
#define CF_SCALABLEONLY         0x00020000
#define CF_TTONLY               0x00040000
#define CF_NOFACESEL            0x00080000
#define CF_NOSTYLESEL           0x00100000
#define CF_NOSIZESEL            0x00200000
#define SCREEN_FONTTYPE         0x2000

typedef UINT_PTR (CALLBACK *LPCFHOOKPROC)(HWND, UINT, WPARAM, LPARAM);
struct CHOOSEFONT
  {
  DWORD lStructSize;
  HWND hwndOwner;
  HDC hDC;
  LPLOGFONT lpLogFont;
  INT iPointSize; // tenths of a point
  DWORD Flags;
  COLORREF rgbColors;
  LPARAM lCustData;
  LPCFHOOKPROC lpfnHook;
  LPCSTR lpTemplateName;
  HINSTANCE hInstance;
  LPSTR lpszStyle;
  WORD nFontType;
  INT nSizeMin;
  INT nSizeMax;
  };
typedef CHOOSEFONT *LPCHOOSEFONT;

//==================================================================================
// GDI constants
//==================================================================================

#define TRANSPARENT 1
#define OPAQUE      2

#define R2_BLACK   1
#define R2_NOT     6
#define R2_XORPEN  7
#define R2_NOP     11
#define R2_COPYPEN 13
#define R2_WHITE   16

#define SRCCOPY     (DWORD)0x00CC0020
#define SRCPAINT    (DWORD)0x00EE0086
#define SRCAND      (DWORD)0x008800C6
#define SRCINVERT   (DWORD)0x00660046
#define SRCERASE    (DWORD)0x00440328
#define NOTSRCCOPY  (DWORD)0x00330008
#define NOTSRCERASE (DWORD)0x001100A6
#define MERGECOPY   (DWORD)0x00C000CA
#define MERGEPAINT  (DWORD)0x00BB0226
#define PATCOPY     (DWORD)0x00F00021
#define PATPAINT    (DWORD)0x00FB0A09
#define PATINVERT   (DWORD)0x005A0049
#define DSTINVERT   (DWORD)0x00550009
#define BLACKNESS   (DWORD)0x00000042
#define WHITENESS   (DWORD)0x00FF0062

#define BLACKONWHITE 1
#define WHITEONBLACK 2
#define COLORONCOLOR 3
#define HALFTONE     4
#define STRETCH_DELETESCANS COLORONCOLOR

// Stock objects
#define WHITE_BRUSH         0
#define LTGRAY_BRUSH        1
#define GRAY_BRUSH          2
#define DKGRAY_BRUSH        3
#define BLACK_BRUSH         4
#define NULL_BRUSH          5
#define HOLLOW_BRUSH        NULL_BRUSH
#define WHITE_PEN           6
#define BLACK_PEN           7
#define NULL_PEN            8
#define OEM_FIXED_FONT      10
#define ANSI_FIXED_FONT     11
#define ANSI_VAR_FONT       12
#define SYSTEM_FONT         13
#define DEVICE_DEFAULT_FONT 14
#define DEFAULT_PALETTE     15
#define SYSTEM_FIXED_FONT   16
#define DEFAULT_GUI_FONT    17

// GetObjectType
#define OBJ_PEN     1
#define OBJ_BRUSH   2
#define OBJ_DC      3
#define OBJ_PAL     5
#define OBJ_FONT    6
#define OBJ_BITMAP  7
#define OBJ_REGION  8
#define OBJ_MEMDC   10

#define PS_SOLID       0
#define PS_DASH        1
#define PS_DOT         2
#define PS_DASHDOT     3
#define PS_DASHDOTDOT  4
#define PS_NULL        5
#define PS_INSIDEFRAME 6
#define BS_SOLID   0
#define BS_NULL    1
#define BS_HOLLOW  BS_NULL
#define BS_HATCHED 2
#define BS_PATTERN 3
#define HS_HORIZONTAL 0
#define HS_VERTICAL   1
#define HS_FDIAGONAL  2
#define HS_BDIAGONAL  3
#define HS_CROSS      4
#define HS_DIAGCROSS  5

// Regions
#define ERROR         0
#define NULLREGION    1
#define SIMPLEREGION  2
#define COMPLEXREGION 3
#define RGN_AND  1
#define RGN_OR   2
#define RGN_XOR  3
#define RGN_DIFF 4
#define RGN_COPY 5

// GetDeviceCaps (32-bit screen, 96 dpi; no palette device)
#define DRIVERVERSION 0
#define TECHNOLOGY    2
#define HORZSIZE      4
#define VERTSIZE      6
#define HORZRES       8
#define VERTRES       10
#define BITSPIXEL     12
#define PLANES        14
#define NUMBRUSHES    16
#define NUMPENS       18
#define NUMFONTS      22
#define NUMCOLORS     24
#define RASTERCAPS    38
#define LOGPIXELSX    88
#define LOGPIXELSY    90
#define SIZEPALETTE   104
#define NUMRESERVED   106
#define COLORRES      108
#define RC_BITBLT     1
#define RC_PALETTE    0x0100
#define RC_DIBTODEV   0x0200
#define RC_STRETCHBLT 0x0800
#define RC_STRETCHDIB 0x2000

// DIBs and palettes
#define BI_RGB       0L
#define BI_RLE8      1L
#define BI_RLE4      2L
#define BI_BITFIELDS 3L
#define DIB_RGB_COLORS 0
#define DIB_PAL_COLORS 1
#define CBM_INIT       0x04L
#define PC_RESERVED   0x01
#define PC_EXPLICIT   0x02
#define PC_NOCOLLAPSE 0x04

// Fonts
#define FW_DONTCARE   0
#define FW_THIN       100
#define FW_EXTRALIGHT 200
#define FW_LIGHT      300
#define FW_NORMAL     400
#define FW_REGULAR    400
#define FW_MEDIUM     500
#define FW_SEMIBOLD   600
#define FW_BOLD       700
#define FW_EXTRABOLD  800
#define FW_HEAVY      900
#define ANSI_CHARSET    0
#define DEFAULT_CHARSET 1
#define SYMBOL_CHARSET  2
#define OEM_CHARSET     255
#define OUT_DEFAULT_PRECIS  0
#define OUT_TT_PRECIS       4
#define CLIP_DEFAULT_PRECIS 0
#define DEFAULT_QUALITY     0
#define DRAFT_QUALITY       1
#define PROOF_QUALITY       2
#define DEFAULT_PITCH  0
#define FIXED_PITCH    1
#define VARIABLE_PITCH 2
#define FF_DONTCARE   (0<<4)
#define FF_ROMAN      (1<<4)
#define FF_SWISS      (2<<4)
#define FF_MODERN     (3<<4)

// Text
#define TA_NOUPDATECP 0
#define TA_UPDATECP   1
#define TA_LEFT       0
#define TA_RIGHT      2
#define TA_CENTER     6
#define TA_TOP        0
#define TA_BOTTOM     8
#define TA_BASELINE   24
#define ETO_OPAQUE  0x0002
#define ETO_CLIPPED 0x0004
#define DT_TOP             0x00000000
#define DT_LEFT            0x00000000
#define DT_CENTER          0x00000001
#define DT_RIGHT           0x00000002
#define DT_VCENTER         0x00000004
#define DT_BOTTOM          0x00000008
#define DT_WORDBREAK       0x00000010
#define DT_SINGLELINE      0x00000020
#define DT_EXPANDTABS      0x00000040
#define DT_TABSTOP         0x00000080
#define DT_NOCLIP          0x00000100
#define DT_EXTERNALLEADING 0x00000200
#define DT_CALCRECT        0x00000400
#define DT_NOPREFIX        0x00000800
#define DT_INTERNAL        0x00001000
#define DT_EDITCONTROL     0x00002000
#define DT_PATH_ELLIPSIS   0x00004000
#define DT_END_ELLIPSIS    0x00008000

// Mapping modes (MM_TEXT only)
#define MM_TEXT 1

// DrawEdge
#define BDR_RAISEDOUTER 0x0001
#define BDR_SUNKENOUTER 0x0002
#define BDR_RAISEDINNER 0x0004
#define BDR_SUNKENINNER 0x0008
#define BDR_OUTER       (BDR_RAISEDOUTER | BDR_SUNKENOUTER)
#define BDR_INNER       (BDR_RAISEDINNER | BDR_SUNKENINNER)
#define BDR_RAISED      (BDR_RAISEDOUTER | BDR_RAISEDINNER)
#define BDR_SUNKEN      (BDR_SUNKENOUTER | BDR_SUNKENINNER)
#define EDGE_RAISED     (BDR_RAISEDOUTER | BDR_RAISEDINNER)
#define EDGE_SUNKEN     (BDR_SUNKENOUTER | BDR_SUNKENINNER)
#define EDGE_ETCHED     (BDR_SUNKENOUTER | BDR_RAISEDINNER)
#define EDGE_BUMP       (BDR_RAISEDOUTER | BDR_SUNKENINNER)
#define BF_LEFT     0x0001
#define BF_TOP      0x0002
#define BF_RIGHT    0x0004
#define BF_BOTTOM   0x0008
#define BF_TOPLEFT     (BF_TOP | BF_LEFT)
#define BF_TOPRIGHT    (BF_TOP | BF_RIGHT)
#define BF_BOTTOMLEFT  (BF_BOTTOM | BF_LEFT)
#define BF_BOTTOMRIGHT (BF_BOTTOM | BF_RIGHT)
#define BF_RECT     (BF_LEFT | BF_TOP | BF_RIGHT | BF_BOTTOM)
#define BF_DIAGONAL 0x0010
#define BF_MIDDLE   0x0800
#define BF_SOFT     0x1000
#define BF_ADJUST   0x2000
#define BF_FLAT     0x4000
#define BF_MONO     0x8000

// DrawFrameControl (check boxes and radio buttons, scroll arrows, caption buttons)
#define DFC_CAPTION   1
#define DFC_MENU      2
#define DFC_SCROLL    3
#define DFC_BUTTON    4
#define DFCS_CAPTIONCLOSE  0x0000
#define DFCS_CAPTIONHELP   0x0004
#define DFCS_MENUARROW     0x0000
#define DFCS_MENUCHECK     0x0001
#define DFCS_SCROLLUP      0x0000
#define DFCS_SCROLLDOWN    0x0001
#define DFCS_SCROLLLEFT    0x0002
#define DFCS_SCROLLRIGHT   0x0003
#define DFCS_SCROLLCOMBOBOX 0x0005
#define DFCS_BUTTONCHECK   0x0000
#define DFCS_BUTTONRADIO   0x0004
#define DFCS_BUTTON3STATE  0x0008
#define DFCS_BUTTONPUSH    0x0010
#define DFCS_INACTIVE      0x0100
#define DFCS_PUSHED        0x0200
#define DFCS_CHECKED       0x0400
#define DFCS_FLAT          0x4000
#define DFCS_MONO          0x8000

//==================================================================================
// Kernel, registry, multimedia, shell
//==================================================================================

#define RT_CURSOR       MAKEINTRESOURCE(1)
#define RT_BITMAP       MAKEINTRESOURCE(2)
#define RT_ICON         MAKEINTRESOURCE(3)
#define RT_MENU         MAKEINTRESOURCE(4)
#define RT_DIALOG       MAKEINTRESOURCE(5)
#define RT_STRING       MAKEINTRESOURCE(6)
#define RT_FONTDIR      MAKEINTRESOURCE(7)
#define RT_FONT         MAKEINTRESOURCE(8)
#define RT_ACCELERATOR  MAKEINTRESOURCE(9)
#define RT_RCDATA       MAKEINTRESOURCE(10)
#define RT_MESSAGETABLE MAKEINTRESOURCE(11)
#define RT_GROUP_CURSOR MAKEINTRESOURCE(12)
#define RT_GROUP_ICON   MAKEINTRESOURCE(14)
#define RT_VERSION      MAKEINTRESOURCE(16)
#define RT_DLGINIT      MAKEINTRESOURCE(240) // MFC: combo box/list box initial strings

#define LR_DEFAULTCOLOR     0x0000
#define LR_LOADFROMFILE     0x0010
#define LR_LOADTRANSPARENT  0x0020
#define LR_DEFAULTSIZE      0x0040
#define LR_CREATEDIBSECTION 0x2000
#define LR_SHARED           0x8000

#define GENERIC_READ    0x80000000L
#define GENERIC_WRITE   0x40000000L
#define FILE_SHARE_READ   0x00000001
#define FILE_SHARE_WRITE  0x00000002
#define CREATE_NEW        1
#define CREATE_ALWAYS     2
#define OPEN_EXISTING     3
#define OPEN_ALWAYS       4
#define TRUNCATE_EXISTING 5
#define FILE_ATTRIBUTE_READONLY  0x00000001
#define FILE_ATTRIBUTE_HIDDEN    0x00000002
#define FILE_ATTRIBUTE_SYSTEM    0x00000004
#define FILE_ATTRIBUTE_DIRECTORY 0x00000010
#define FILE_ATTRIBUTE_ARCHIVE   0x00000020
#define FILE_ATTRIBUTE_NORMAL    0x00000080
#define FILE_ATTRIBUTE_TEMPORARY 0x00000100
#define INVALID_FILE_ATTRIBUTES  ((DWORD)-1)
#define INVALID_HANDLE_VALUE     ((HANDLE)(LONG_PTR)-1)
#define FILE_BEGIN   0
#define FILE_CURRENT 1
#define FILE_END     2

#define WAIT_OBJECT_0  0x00000000L
#define WAIT_ABANDONED 0x00000080L
#define WAIT_TIMEOUT   0x00000102L
#define WAIT_FAILED    ((DWORD)0xFFFFFFFF)
#define STILL_ACTIVE   0x00000103L
#define NORMAL_PRIORITY_CLASS 0x00000020
#define STARTF_USESHOWWINDOW  0x00000001
#define SYNCHRONIZE        0x00100000L
#define MUTEX_ALL_ACCESS   0x001F0001L

#define ERROR_SUCCESS        0L
#define ERROR_FILE_NOT_FOUND 2L
#define ERROR_PATH_NOT_FOUND 3L
#define ERROR_ACCESS_DENIED  5L
#define ERROR_INVALID_HANDLE 6L
#define ERROR_NO_MORE_FILES  18L
#define ERROR_ALREADY_EXISTS 183L
#define NO_ERROR             0L

#define HKEY_CLASSES_ROOT   ((HKEY)(ULONG_PTR)((LONG)0x80000000))
#define HKEY_CURRENT_USER   ((HKEY)(ULONG_PTR)((LONG)0x80000001))
#define HKEY_LOCAL_MACHINE  ((HKEY)(ULONG_PTR)((LONG)0x80000002))
#define HKEY_USERS          ((HKEY)(ULONG_PTR)((LONG)0x80000003))
#define KEY_QUERY_VALUE        0x0001
#define KEY_SET_VALUE          0x0002
#define KEY_CREATE_SUB_KEY     0x0004
#define KEY_ENUMERATE_SUB_KEYS 0x0008
#define KEY_NOTIFY             0x0010
#define KEY_READ               0x20019
#define KEY_WRITE              0x20006
#define KEY_ALL_ACCESS         0xF003F
#define REG_NONE      0
#define REG_SZ        1
#define REG_EXPAND_SZ 2
#define REG_BINARY    3
#define REG_DWORD     4
#define REG_OPTION_NON_VOLATILE 0x00000000L
#define REG_CREATED_NEW_KEY     0x00000001L
#define REG_OPENED_EXISTING_KEY 0x00000002L
typedef DWORD REGSAM;

// MCI (mmsystem.h). MM_MCINOTIFY 0x3B9 comes from PlatformSystem.h.
typedef DWORD MCIERROR;
#define MCI_NOTIFY_SUCCESSFUL 0x0001
#define MCI_NOTIFY_SUPERSEDED 0x0002
#define MCI_NOTIFY_ABORTED    0x0004
#define MCI_NOTIFY_FAILURE    0x0008

// PlaySound
#define SND_SYNC      0x0000
#define SND_ASYNC     0x0001
#define SND_NODEFAULT 0x0002
#define SND_MEMORY    0x0004
#define SND_LOOP      0x0008
#define SND_NOSTOP    0x0010
#define SND_PURGE     0x0040
#define SND_NOWAIT    0x00002000L
#define SND_ALIAS     0x00010000L
#define SND_FILENAME  0x00020000L
#define SND_RESOURCE  0x00040004L

// Version resources (winver.h)
struct VS_FIXEDFILEINFO
  {
  DWORD dwSignature;
  DWORD dwStrucVersion;
  DWORD dwFileVersionMS;
  DWORD dwFileVersionLS;
  DWORD dwProductVersionMS;
  DWORD dwProductVersionLS;
  DWORD dwFileFlagsMask;
  DWORD dwFileFlags;
  DWORD dwFileOS;
  DWORD dwFileType;
  DWORD dwFileSubtype;
  DWORD dwFileDateMS;
  DWORD dwFileDateLS;
  };

// DllGetVersion (shlwapi.h): GetComCtlVersion asks comctl32 for it
struct DLLVERSIONINFO
  {
  DWORD cbSize;
  DWORD dwMajorVersion;
  DWORD dwMinorVersion;
  DWORD dwBuildNumber;
  DWORD dwPlatformID;
  };
typedef HRESULT (CALLBACK *DLLGETVERSIONPROC)(DLLVERSIONINFO *);
#define S_OK    ((HRESULT)0L)
#define S_FALSE ((HRESULT)1L)
#define E_FAIL  ((HRESULT)0x80004005L)
#define SUCCEEDED(hr) (((HRESULT)(hr)) >= 0)
#define FAILED(hr)    (((HRESULT)(hr)) < 0)

//==================================================================================
// Functions: USER (package A unless noted)
//==================================================================================

// Window classes and windows
ATOM RegisterClass(const WNDCLASS *lpWndClass);
BOOL UnregisterClass(LPCSTR lpClassName, HINSTANCE hInstance);
BOOL GetClassInfo(HINSTANCE hInstance, LPCSTR lpClassName, LPWNDCLASS lpWndClass);
int GetClassName(HWND hWnd, LPSTR lpClassName, int nMaxCount);
HWND CreateWindowEx(DWORD dwExStyle, LPCSTR lpClassName, LPCSTR lpWindowName, DWORD dwStyle,
                    int X, int Y, int nWidth, int nHeight, HWND hWndParent, HMENU hMenu,
                    HINSTANCE hInstance, LPVOID lpParam);
inline HWND CreateWindow(LPCSTR lpClassName, LPCSTR lpWindowName, DWORD dwStyle, int X, int Y,
                         int nWidth, int nHeight, HWND hWndParent, HMENU hMenu,
                         HINSTANCE hInstance, LPVOID lpParam)
  { return CreateWindowEx(0, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight, hWndParent, hMenu, hInstance, lpParam); }
BOOL DestroyWindow(HWND hWnd);
BOOL IsWindow(HWND hWnd);
BOOL IsChild(HWND hWndParent, HWND hWnd);
BOOL IsWindowVisible(HWND hWnd);
BOOL IsWindowEnabled(HWND hWnd);
BOOL IsIconic(HWND hWnd);
BOOL IsZoomed(HWND hWnd);
BOOL EnableWindow(HWND hWnd, BOOL bEnable);
BOOL ShowWindow(HWND hWnd, int nCmdShow);
BOOL MoveWindow(HWND hWnd, int X, int Y, int nWidth, int nHeight, BOOL bRepaint);
BOOL SetWindowPos(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags);
BOOL GetWindowPlacement(HWND hWnd, WINDOWPLACEMENT *lpwndpl);
BOOL BringWindowToTop(HWND hWnd);
HWND GetParent(HWND hWnd);
HWND SetParent(HWND hWndChild, HWND hWndNewParent);
HWND GetWindow(HWND hWnd, UINT uCmd);
HWND GetTopWindow(HWND hWnd);
HWND GetDesktopWindow();
HWND GetLastActivePopup(HWND hWnd);
HWND WindowFromPoint(POINT Point);
HWND ChildWindowFromPoint(HWND hWndParent, POINT Point);
BOOL EnumChildWindows(HWND hWndParent, WNDENUMPROC lpEnumFunc, LPARAM lParam);
LONG GetWindowLong(HWND hWnd, int nIndex);
LONG SetWindowLong(HWND hWnd, int nIndex, LONG dwNewLong);
LONG_PTR GetWindowLongPtr(HWND hWnd, int nIndex); // Port: pointer-sized (GWL_WNDPROC, GWL_USERDATA, DWL_DLGPROC)
LONG_PTR SetWindowLongPtr(HWND hWnd, int nIndex, LONG_PTR dwNewLong);
int GetWindowText(HWND hWnd, LPSTR lpString, int nMaxCount);
int GetWindowTextLength(HWND hWnd);
BOOL SetWindowText(HWND hWnd, LPCSTR lpString);
int GetDlgCtrlID(HWND hWnd);
HMENU GetMenu(HWND hWnd);
BOOL SetMenu(HWND hWnd, HMENU hMenu);
BOOL DrawMenuBar(HWND hWnd);
HMENU GetSystemMenu(HWND hWnd, BOOL bRevert);

// Geometry. "Screen" coordinates are the SDL window's client pixels.
BOOL GetWindowRect(HWND hWnd, LPRECT lpRect);
BOOL GetClientRect(HWND hWnd, LPRECT lpRect);
BOOL ClientToScreen(HWND hWnd, LPPOINT lpPoint);
BOOL ScreenToClient(HWND hWnd, LPPOINT lpPoint);
int MapWindowPoints(HWND hWndFrom, HWND hWndTo, LPPOINT lpPoints, UINT cPoints);
BOOL AdjustWindowRectEx(LPRECT lpRect, DWORD dwStyle, BOOL bMenu, DWORD dwExStyle);
int GetSystemMetrics(int nIndex);
BOOL GetCursorPos(LPPOINT lpPoint);
BOOL SetCursorPos(int X, int Y);

// Messages
LRESULT SendMessage(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
BOOL PostMessage(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
void PostQuitMessage(int nExitCode);
BOOL GetMessage(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax);
BOOL PeekMessage(LPMSG lpMsg, HWND hWnd, UINT wMsgFilterMin, UINT wMsgFilterMax, UINT wRemoveMsg);
BOOL TranslateMessage(const MSG *lpMsg);
LRESULT DispatchMessage(const MSG *lpMsg);
BOOL WaitMessage();
DWORD GetMessageTime();
DWORD GetMessagePos();
BOOL InSendMessage();
LRESULT CallWindowProc(WNDPROC lpPrevWndFunc, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
LRESULT DefWindowProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);

// Dialogs
HWND CreateDialogIndirectParam(HINSTANCE hInstance, LPCDLGTEMPLATE lpTemplate, HWND hWndParent,
                               DLGPROC lpDialogFunc, LPARAM dwInitParam);
HWND CreateDialogParam(HINSTANCE hInstance, LPCSTR lpTemplateName, HWND hWndParent,
                       DLGPROC lpDialogFunc, LPARAM dwInitParam);
INT_PTR DialogBoxIndirectParam(HINSTANCE hInstance, LPCDLGTEMPLATE hDialogTemplate, HWND hWndParent,
                               DLGPROC lpDialogFunc, LPARAM dwInitParam);
BOOL EndDialog(HWND hDlg, INT_PTR nResult);
LRESULT DefDlgProc(HWND hDlg, UINT Msg, WPARAM wParam, LPARAM lParam);
HWND GetDlgItem(HWND hDlg, int nIDDlgItem);
BOOL SetDlgItemText(HWND hDlg, int nIDDlgItem, LPCSTR lpString);
UINT GetDlgItemText(HWND hDlg, int nIDDlgItem, LPSTR lpString, int cchMax);
BOOL SetDlgItemInt(HWND hDlg, int nIDDlgItem, UINT uValue, BOOL bSigned);
UINT GetDlgItemInt(HWND hDlg, int nIDDlgItem, BOOL *lpTranslated, BOOL bSigned);
LRESULT SendDlgItemMessage(HWND hDlg, int nIDDlgItem, UINT Msg, WPARAM wParam, LPARAM lParam);
BOOL CheckDlgButton(HWND hDlg, int nIDButton, UINT uCheck);
UINT IsDlgButtonChecked(HWND hDlg, int nIDButton);
BOOL CheckRadioButton(HWND hDlg, int nIDFirstButton, int nIDLastButton, int nIDCheckButton);
HWND GetNextDlgGroupItem(HWND hDlg, HWND hCtl, BOOL bPrevious);
HWND GetNextDlgTabItem(HWND hDlg, HWND hCtl, BOOL bPrevious);
BOOL IsDialogMessage(HWND hDlg, LPMSG lpMsg);
BOOL MapDialogRect(HWND hDlg, LPRECT lpRect);
LONG GetDialogBaseUnits();

// Focus, capture, activation, input state
HWND SetFocus(HWND hWnd);
HWND GetFocus();
HWND SetActiveWindow(HWND hWnd);
HWND GetActiveWindow();
BOOL SetForegroundWindow(HWND hWnd);
HWND GetForegroundWindow();
HWND SetCapture(HWND hWnd);
HWND GetCapture();
BOOL ReleaseCapture();
SHORT GetKeyState(int nVirtKey);
SHORT GetAsyncKeyState(int vKey);
HCURSOR SetCursor(HCURSOR hCursor);
int ShowCursor(BOOL bShow);
void MessageBeep(UINT uType);

// Scroll bars of windows with WS_HSCROLL/WS_VSCROLL (drawn in the non-client
// area by DefWindowProc) and SCROLLBAR controls
#define SIF_RANGE           0x0001
#define SIF_PAGE            0x0002
#define SIF_POS             0x0004
#define SIF_DISABLENOSCROLL 0x0008
#define SIF_TRACKPOS        0x0010
#define SIF_ALL             (SIF_RANGE | SIF_PAGE | SIF_POS | SIF_TRACKPOS)
#define ESB_ENABLE_BOTH     0x0000
#define ESB_DISABLE_BOTH    0x0003
#define SW_SCROLLCHILDREN   0x0001
#define SW_INVALIDATE       0x0002
#define SW_ERASE            0x0004
struct SCROLLINFO
  {
  UINT cbSize;
  UINT fMask;
  int nMin;
  int nMax;
  UINT nPage;
  int nPos;
  int nTrackPos;
  };
typedef SCROLLINFO *LPSCROLLINFO;
typedef const SCROLLINFO *LPCSCROLLINFO;
int SetScrollInfo(HWND hwnd, int nBar, LPCSCROLLINFO lpsi, BOOL redraw);
BOOL GetScrollInfo(HWND hwnd, int nBar, LPSCROLLINFO lpsi);
int SetScrollPos(HWND hWnd, int nBar, int nPos, BOOL bRedraw);
int GetScrollPos(HWND hWnd, int nBar);
BOOL SetScrollRange(HWND hWnd, int nBar, int nMinPos, int nMaxPos, BOOL bRedraw);
BOOL GetScrollRange(HWND hWnd, int nBar, LPINT lpMinPos, LPINT lpMaxPos);
BOOL ShowScrollBar(HWND hWnd, int wBar, BOOL bShow);
BOOL EnableScrollBar(HWND hWnd, UINT wSBflags, UINT wArrows);
BOOL ScrollWindow(HWND hWnd, int XAmount, int YAmount, const RECT *lpRect, const RECT *lpClipRect);
int ScrollWindowEx(HWND hWnd, int dx, int dy, const RECT *prcScroll, const RECT *prcClip, HRGN hrgnUpdate, LPRECT prcUpdate, UINT flags);

// Keyboard names and state (the hot key control shows key names)
int GetKeyNameText(LONG lParam, LPSTR lpString, int cchSize);
UINT MapVirtualKey(UINT uCode, UINT uMapType);
BOOL GetKeyboardState(BYTE *lpKeyState);

// Painting (A); the drawing helpers DrawEdge ... GrayString are package B
HDC BeginPaint(HWND hWnd, LPPAINTSTRUCT lpPaint);
BOOL EndPaint(HWND hWnd, const PAINTSTRUCT *lpPaint);
HDC GetDC(HWND hWnd);
HDC GetWindowDC(HWND hWnd);
int ReleaseDC(HWND hWnd, HDC hDC);
BOOL InvalidateRect(HWND hWnd, const RECT *lpRect, BOOL bErase);
BOOL ValidateRect(HWND hWnd, const RECT *lpRect);
BOOL InvalidateRgn(HWND hWnd, HRGN hRgn, BOOL bErase);
BOOL UpdateWindow(HWND hWnd);
BOOL RedrawWindow(HWND hWnd, const RECT *lprcUpdate, HRGN hrgnUpdate, UINT flags);
BOOL GetUpdateRect(HWND hWnd, LPRECT lpRect, BOOL bErase);
BOOL LockWindowUpdate(HWND hWndLock);
DWORD GetSysColor(int nIndex);
HBRUSH GetSysColorBrush(int nIndex);
BOOL DrawEdge(HDC hdc, LPRECT qrc, UINT edge, UINT grfFlags);
BOOL DrawFocusRect(HDC hDC, const RECT *lprc);
BOOL DrawFrameControl(HDC hdc, LPRECT lprc, UINT uType, UINT uState);
int FillRect(HDC hDC, const RECT *lprc, HBRUSH hbr);
int FrameRect(HDC hDC, const RECT *lprc, HBRUSH hbr);
BOOL InvertRect(HDC hDC, const RECT *lprc);
int DrawText(HDC hDC, LPCSTR lpString, int nCount, LPRECT lpRect, UINT uFormat);
BOOL DrawIcon(HDC hDC, int X, int Y, HICON hIcon);
BOOL GrayString(HDC hDC, HBRUSH hBrush, void *lpOutputFunc, LPARAM lpData, int nCount, int X, int Y, int nWidth, int nHeight);

// Rectangles (inline in the port; Win32 exports them from USER; Intersect/Union/Subtract: B)
inline BOOL SetRect(LPRECT lprc, int xLeft, int yTop, int xRight, int yBottom)
  { lprc->left=xLeft; lprc->top=yTop; lprc->right=xRight; lprc->bottom=yBottom; return TRUE; }
inline BOOL SetRectEmpty(LPRECT lprc) { return SetRect(lprc,0,0,0,0); }
inline BOOL CopyRect(LPRECT lprcDst, const RECT *lprcSrc) { *lprcDst=*lprcSrc; return TRUE; }
inline BOOL InflateRect(LPRECT lprc, int dx, int dy)
  { lprc->left-=dx; lprc->top-=dy; lprc->right+=dx; lprc->bottom+=dy; return TRUE; }
inline BOOL OffsetRect(LPRECT lprc, int dx, int dy)
  { lprc->left+=dx; lprc->top+=dy; lprc->right+=dx; lprc->bottom+=dy; return TRUE; }
inline BOOL IsRectEmpty(const RECT *lprc) { return lprc->right<=lprc->left || lprc->bottom<=lprc->top; }
inline BOOL PtInRect(const RECT *lprc, POINT pt)
  { return pt.x>=lprc->left && pt.x<lprc->right && pt.y>=lprc->top && pt.y<lprc->bottom; }
inline BOOL EqualRect(const RECT *a, const RECT *b)
  { return a->left==b->left && a->top==b->top && a->right==b->right && a->bottom==b->bottom; }
BOOL IntersectRect(LPRECT lprcDst, const RECT *lprcSrc1, const RECT *lprcSrc2);
BOOL UnionRect(LPRECT lprcDst, const RECT *lprcSrc1, const RECT *lprcSrc2);
BOOL SubtractRect(LPRECT lprcDst, const RECT *lprcSrc1, const RECT *lprcSrc2);

// Timers: WM_TIMER is posted while the message loop runs
UINT_PTR SetTimer(HWND hWnd, UINT_PTR nIDEvent, UINT uElapse, TIMERPROC lpTimerFunc);
BOOL KillTimer(HWND hWnd, UINT_PTR uIDEvent);
DWORD GetTickCount();

// Menus
HMENU CreateMenu();
HMENU CreatePopupMenu();
BOOL DestroyMenu(HMENU hMenu);
BOOL IsMenu(HMENU hMenu);
HMENU LoadMenu(HINSTANCE hInstance, LPCSTR lpMenuName);
HMENU LoadMenuIndirect(const void *lpMenuTemplate);
HMENU GetSubMenu(HMENU hMenu, int nPos);
int GetMenuItemCount(HMENU hMenu);
UINT GetMenuItemID(HMENU hMenu, int nPos);
UINT GetMenuState(HMENU hMenu, UINT uId, UINT uFlags);
int GetMenuString(HMENU hMenu, UINT uIDItem, LPSTR lpString, int nMaxCount, UINT uFlag);
BOOL AppendMenu(HMENU hMenu, UINT uFlags, UINT_PTR uIDNewItem, LPCSTR lpNewItem);
BOOL InsertMenu(HMENU hMenu, UINT uPosition, UINT uFlags, UINT_PTR uIDNewItem, LPCSTR lpNewItem);
BOOL ModifyMenu(HMENU hMnu, UINT uPosition, UINT uFlags, UINT_PTR uIDNewItem, LPCSTR lpNewItem);
BOOL DeleteMenu(HMENU hMenu, UINT uPosition, UINT uFlags);
BOOL RemoveMenu(HMENU hMenu, UINT uPosition, UINT uFlags);
BOOL EnableMenuItem(HMENU hMenu, UINT uIDEnableItem, UINT uEnable);
DWORD CheckMenuItem(HMENU hmenu, UINT uIDCheckItem, UINT uCheck);
BOOL TrackPopupMenu(HMENU hMenu, UINT uFlags, int x, int y, int nReserved, HWND hWnd, const RECT *prcRect);

// Message box: a modal Win95-style box drawn by the window system (A)
int MessageBox(HWND hWnd, LPCSTR lpText, LPCSTR lpCaption, UINT uType);

// Resources (from the PE resource reader in StdResStr.cpp; package F,
// except LoadBitmap/LoadIcon/LoadCursor/LoadImage: B)
HRSRC FindResource(HMODULE hModule, LPCSTR lpName, LPCSTR lpType);
HGLOBAL LoadResource(HMODULE hModule, HRSRC hResInfo);
LPVOID LockResource(HGLOBAL hResData);
DWORD SizeofResource(HMODULE hModule, HRSRC hResInfo);
BOOL FreeResource(HGLOBAL hResData);
int LoadString(HINSTANCE hInstance, UINT uID, LPSTR lpBuffer, int cchBufferMax);
HBITMAP LoadBitmap(HINSTANCE hInstance, LPCSTR lpBitmapName);
HICON LoadIcon(HINSTANCE hInstance, LPCSTR lpIconName);
HCURSOR LoadCursor(HINSTANCE hInstance, LPCSTR lpCursorName);
HANDLE LoadImage(HINSTANCE hInst, LPCSTR name, UINT type, int cx, int cy, UINT fuLoad);
BOOL DestroyIcon(HICON hIcon);
BOOL DestroyCursor(HCURSOR hCursor);

// Help: Port: there is no WinHelp; it opens nothing and returns TRUE (package A)
BOOL WinHelp(HWND hWndMain, LPCSTR lpszHelp, UINT uCommand, ULONG_PTR dwData);

//==================================================================================
// Functions: GDI (package B)
//==================================================================================

HDC CreateCompatibleDC(HDC hdc);
HDC CreateDC(LPCSTR lpszDriver, LPCSTR lpszDevice, LPCSTR lpszOutput, const void *lpInitData);
BOOL DeleteDC(HDC hdc);
int SaveDC(HDC hdc);
BOOL RestoreDC(HDC hdc, int nSavedDC);
HGDIOBJ SelectObject(HDC hdc, HGDIOBJ h);
BOOL DeleteObject(HGDIOBJ ho);
HGDIOBJ GetStockObject(int i);
int GetObject(HANDLE h, int c, LPVOID pv);
DWORD GetObjectType(HGDIOBJ h);
HGDIOBJ GetCurrentObject(HDC hdc, UINT type);
int GetDeviceCaps(HDC hdc, int index);
HWND WindowFromDC(HDC hDC);

HPEN CreatePen(int iStyle, int cWidth, COLORREF color);
HPEN CreatePenIndirect(const LOGPEN *plpen);
HBRUSH CreateSolidBrush(COLORREF color);
HBRUSH CreateHatchBrush(int iHatch, COLORREF color);
HBRUSH CreatePatternBrush(HBITMAP hbm);
HBRUSH CreateBrushIndirect(const LOGBRUSH *plbrush);
HFONT CreateFontIndirect(const LOGFONT *lplf);
// Port: StdFont.h declares the engine's 3-argument CreateFont; the frontend has no other.
HBITMAP CreateBitmap(int nWidth, int nHeight, UINT nPlanes, UINT nBitCount, const void *lpBits);
HBITMAP CreateCompatibleBitmap(HDC hdc, int cx, int cy);
HBITMAP CreateDIBitmap(HDC hdc, const BITMAPINFOHEADER *pbmih, DWORD flInit, const void *pjBits,
                       const BITMAPINFO *pbmi, UINT iUsage);
HBITMAP CreateDIBSection(HDC hdc, const BITMAPINFO *pbmi, UINT usage, void **ppvBits, HANDLE hSection, DWORD offset);
int GetDIBits(HDC hdc, HBITMAP hbm, UINT start, UINT cLines, LPVOID lpvBits, LPBITMAPINFO lpbmi, UINT usage);
int SetDIBits(HDC hdc, HBITMAP hbm, UINT start, UINT cLines, const void *lpBits, const BITMAPINFO *lpbmi, UINT ColorUse);
HPALETTE CreatePalette(const LOGPALETTE *plpal);
UINT GetPaletteEntries(HPALETTE hpal, UINT iStart, UINT cEntries, LPPALETTEENTRY pPalEntries);
UINT SetPaletteEntries(HPALETTE hpal, UINT iStart, UINT cEntries, const PALETTEENTRY *pPalEntries);
UINT GetNearestPaletteIndex(HPALETTE h, COLORREF color);
HPALETTE SelectPalette(HDC hdc, HPALETTE hPal, BOOL bForceBkgd);
UINT RealizePalette(HDC hdc);
HRGN CreateRectRgn(int x1, int y1, int x2, int y2);
HRGN CreateRectRgnIndirect(const RECT *lprect);
int CombineRgn(HRGN hrgnDst, HRGN hrgnSrc1, HRGN hrgnSrc2, int iMode);
int SelectClipRgn(HDC hdc, HRGN hrgn);
int IntersectClipRect(HDC hdc, int left, int top, int right, int bottom);
int ExcludeClipRect(HDC hdc, int left, int top, int right, int bottom);
int GetClipBox(HDC hdc, LPRECT lprect);
BOOL PtVisible(HDC hdc, int x, int y);
BOOL RectVisible(HDC hdc, const RECT *lprect);

COLORREF SetTextColor(HDC hdc, COLORREF color);
COLORREF GetTextColor(HDC hdc);
COLORREF SetBkColor(HDC hdc, COLORREF color);
COLORREF GetBkColor(HDC hdc);
int SetBkMode(HDC hdc, int mode);
int GetBkMode(HDC hdc);
int SetROP2(HDC hdc, int rop2);
int SetStretchBltMode(HDC hdc, int mode);
UINT SetTextAlign(HDC hdc, UINT align);
int SetMapMode(HDC hdc, int iMode);
BOOL SetViewportOrgEx(HDC hdc, int x, int y, LPPOINT lppt);
BOOL GetViewportOrgEx(HDC hdc, LPPOINT lppoint);
BOOL OffsetViewportOrgEx(HDC hdc, int x, int y, LPPOINT lppt);
BOOL SetWindowOrgEx(HDC hdc, int x, int y, LPPOINT lppt);
BOOL MoveToEx(HDC hdc, int x, int y, LPPOINT lppt);
BOOL LineTo(HDC hdc, int x, int y);
BOOL Rectangle(HDC hdc, int left, int top, int right, int bottom);
BOOL Ellipse(HDC hdc, int left, int top, int right, int bottom);
BOOL Polygon(HDC hdc, const POINT *apt, int cpt);
BOOL Polyline(HDC hdc, const POINT *apt, int cpt);
BOOL PatBlt(HDC hdc, int x, int y, int w, int h, DWORD rop);
COLORREF SetPixel(HDC hdc, int x, int y, COLORREF color);
COLORREF GetPixel(HDC hdc, int x, int y);
BOOL BitBlt(HDC hdc, int x, int y, int cx, int cy, HDC hdcSrc, int x1, int y1, DWORD rop);
BOOL StretchBlt(HDC hdcDest, int xDest, int yDest, int wDest, int hDest, HDC hdcSrc,
                int xSrc, int ySrc, int wSrc, int hSrc, DWORD rop);
int StretchDIBits(HDC hdc, int xDest, int yDest, int DestWidth, int DestHeight, int xSrc, int ySrc,
                  int SrcWidth, int SrcHeight, const void *lpBits, const BITMAPINFO *lpbmi,
                  UINT iUsage, DWORD rop);
int SetDIBitsToDevice(HDC hdc, int xDest, int yDest, DWORD w, DWORD h, int xSrc, int ySrc,
                      UINT StartScan, UINT cLines, const void *lpvBits, const BITMAPINFO *lpbmi, UINT ColorUse);
BOOL TextOut(HDC hdc, int x, int y, LPCSTR lpString, int c);
BOOL ExtTextOut(HDC hdc, int x, int y, UINT options, const RECT *lprect, LPCSTR lpString, UINT c, const INT *lpDx);
LONG TabbedTextOut(HDC hdc, int x, int y, LPCSTR lpString, int chCount, int nTabPositions,
                   const INT *lpnTabStopPositions, int nTabOrigin);
BOOL GetTextExtentPoint(HDC hdc, LPCSTR lpString, int c, LPSIZE lpsz);
BOOL GetTextExtentPoint32(HDC hdc, LPCSTR lpString, int c, LPSIZE psizl);
BOOL GetTextMetrics(HDC hdc, LPTEXTMETRIC lptm);
int GetTextFace(HDC hdc, int c, LPSTR lpName);
inline int MulDiv(int nNumber, int nNumerator, int nDenominator)
  {
  if (!nDenominator) return -1;
  int64_t v=(int64_t)nNumber*nNumerator;
  // Win32 rounds half away from zero
  int64_t d=nDenominator;
  if ((v<0)!=(d<0)) return (int)((v - d/2) / d);
  return (int)((v + d/2) / d);
  }

//==================================================================================
// Functions: KERNEL, ADVAPI (package F unless noted)
//==================================================================================

// Modules: LoadLibrary loads a resource module (C4Lng*.dll, Clonk4.exe) with
// LoadResourceModule; other DLLs the app names (RichEd32.dll, comctl32.dll)
// return a dummy handle, and GetProcAddress knows "DllGetVersion" of comctl32.
HMODULE LoadLibrary(LPCSTR lpLibFileName);
BOOL FreeLibrary(HMODULE hLibModule);
FARPROC GetProcAddress(HMODULE hModule, LPCSTR lpProcName);
HMODULE GetModuleHandle(LPCSTR lpModuleName);
// Port: the frontend executable's directory with "Clonk4.exe" as the file name
DWORD GetModuleFileName(HMODULE hModule, LPSTR lpFilename, DWORD nSize);

// Files and directories (paths in 1998 form, converted with StdOSPath)
DWORD GetCurrentDirectory(DWORD nBufferLength, LPSTR lpBuffer);
BOOL SetCurrentDirectory(LPCSTR lpPathName);
DWORD GetTempPath(DWORD nBufferLength, LPSTR lpBuffer);
UINT GetWindowsDirectory(LPSTR lpBuffer, UINT uSize);
BOOL CreateDirectory(LPCSTR lpPathName, LPSECURITY_ATTRIBUTES lpSecurityAttributes);
BOOL RemoveDirectory(LPCSTR lpPathName);
BOOL DeleteFile(LPCSTR lpFileName);
BOOL MoveFile(LPCSTR lpExistingFileName, LPCSTR lpNewFileName);
BOOL CopyFile(LPCSTR lpExistingFileName, LPCSTR lpNewFileName, BOOL bFailIfExists);
DWORD GetFileAttributes(LPCSTR lpFileName);
BOOL SetFileAttributes(LPCSTR lpFileName, DWORD dwFileAttributes);
HANDLE CreateFile(LPCSTR lpFileName, DWORD dwDesiredAccess, DWORD dwShareMode,
                  LPSECURITY_ATTRIBUTES lpSecurityAttributes, DWORD dwCreationDisposition,
                  DWORD dwFlagsAndAttributes, HANDLE hTemplateFile);
BOOL ReadFile(HANDLE hFile, LPVOID lpBuffer, DWORD nNumberOfBytesToRead, LPDWORD lpNumberOfBytesRead, void *lpOverlapped);
BOOL WriteFile(HANDLE hFile, LPCVOID lpBuffer, DWORD nNumberOfBytesToWrite, LPDWORD lpNumberOfBytesWritten, void *lpOverlapped);
DWORD GetFileSize(HANDLE hFile, LPDWORD lpFileSizeHigh);
DWORD SetFilePointer(HANDLE hFile, LONG lDistanceToMove, LONG *lpDistanceToMoveHigh, DWORD dwMoveMethod);
BOOL GetFileTime(HANDLE hFile, LPFILETIME lpCreationTime, LPFILETIME lpLastAccessTime, LPFILETIME lpLastWriteTime);
HANDLE FindFirstFile(LPCSTR lpFileName, LPWIN32_FIND_DATA lpFindFileData);
BOOL FindNextFile(HANDLE hFindFile, LPWIN32_FIND_DATA lpFindFileData);
BOOL FindClose(HANDLE hFindFile);
DWORD GetFullPathName(LPCSTR lpFileName, DWORD nBufferLength, LPSTR lpBuffer, LPSTR *lpFilePart);
BOOL FileTimeToLocalFileTime(const FILETIME *lpFileTime, LPFILETIME lpLocalFileTime);
BOOL FileTimeToSystemTime(const FILETIME *lpFileTime, LPSYSTEMTIME lpSystemTime);
// CloseHandle: files, find handles, processes, mutexes (package F; the
// process and mutex handles of package C go on to AfxCloseProcessHandle,
// afxwnd_impl.h)
BOOL CloseHandle(HANDLE hObject);
DWORD GetLastError();
void SetLastError(DWORD dwErrCode);

// Time
void GetLocalTime(LPSYSTEMTIME lpSystemTime);
void GetSystemTime(LPSYSTEMTIME lpSystemTime);
void Sleep(DWORD dwMilliseconds);

// Strings (lstr*: no CRT locale)
inline LPSTR lstrcpy(LPSTR lpString1, LPCSTR lpString2) { return strcpy(lpString1, lpString2); }
inline LPSTR lstrcpyn(LPSTR lpString1, LPCSTR lpString2, int iMaxLength)
  { if (iMaxLength<=0) return lpString1; strncpy(lpString1, lpString2, iMaxLength-1); lpString1[iMaxLength-1]=0; return lpString1; }
inline LPSTR lstrcat(LPSTR lpString1, LPCSTR lpString2) { return strcat(lpString1, lpString2); }
inline int lstrlen(LPCSTR lpString) { return lpString ? (int)strlen(lpString) : 0; }
// lstrcmp/lstrcmpi compare by the user locale (word sort) in Win32; the port
// compares Windows-1252 text case-sensitively/-insensitively (package A)
int lstrcmp(LPCSTR lpString1, LPCSTR lpString2);
int lstrcmpi(LPCSTR lpString1, LPCSTR lpString2);
int wsprintf(LPSTR lpOut, LPCSTR lpFmt, ...);
int wvsprintf(LPSTR lpOut, LPCSTR lpFmt, va_list arglist);
LPSTR CharUpper(LPSTR lpsz);
LPSTR CharLower(LPSTR lpsz);
LPSTR CharNext(LPCSTR lpsz);
LPSTR CharPrev(LPCSTR lpszStart, LPCSTR lpszCurrent);
BOOL IsCharAlpha(CHAR ch);
BOOL IsCharAlphaNumeric(CHAR ch);
void OutputDebugString(LPCSTR lpOutputString);

// Memory (CPropertySheet/Page and the clipboard-free edit controls)
#define GMEM_FIXED    0x0000
#define GMEM_MOVEABLE 0x0002
#define GMEM_ZEROINIT 0x0040
#define GHND          (GMEM_MOVEABLE | GMEM_ZEROINIT)
#define GPTR          (GMEM_FIXED | GMEM_ZEROINIT)
HGLOBAL GlobalAlloc(UINT uFlags, size_t dwBytes);
LPVOID GlobalLock(HGLOBAL hMem);
BOOL GlobalUnlock(HGLOBAL hMem);
HGLOBAL GlobalFree(HGLOBAL hMem);
size_t GlobalSize(HGLOBAL hMem);

// Registry: Port: the values go to the engine's config file (StdRegistry,
// Clonk4.ini); HKEY_CURRENT_USER\Software\RedWolf Design\... keeps its key
// names. HKEY_CLASSES_ROOT (file classes) is accepted and ignored.
LONG RegOpenKeyEx(HKEY hKey, LPCSTR lpSubKey, DWORD ulOptions, REGSAM samDesired, PHKEY phkResult);
LONG RegCreateKeyEx(HKEY hKey, LPCSTR lpSubKey, DWORD Reserved, LPSTR lpClass, DWORD dwOptions,
                    REGSAM samDesired, LPSECURITY_ATTRIBUTES lpSecurityAttributes, PHKEY phkResult,
                    LPDWORD lpdwDisposition);
LONG RegCloseKey(HKEY hKey);
LONG RegQueryValueEx(HKEY hKey, LPCSTR lpValueName, LPDWORD lpReserved, LPDWORD lpType, LPBYTE lpData, LPDWORD lpcbData);
LONG RegSetValueEx(HKEY hKey, LPCSTR lpValueName, DWORD Reserved, DWORD dwType, const BYTE *lpData, DWORD cbData);
LONG RegDeleteValue(HKEY hKey, LPCSTR lpValueName);
LONG RegDeleteKey(HKEY hKey, LPCSTR lpSubKey);
LONG RegEnumKey(HKEY hKey, DWORD dwIndex, LPSTR lpName, DWORD cchName);

//==================================================================================
// Functions: processes, sound, shell, user name, version (package C)
//==================================================================================

// Port: CreateProcess splits lpCommandLine into argv (quotes respected) and
// starts it with posix_spawn (CreateProcess on Windows). A first argument
// "Clonk.c4x" (any case, any directory) starts the engine executable
// clonk4-engine found next to the frontend. lpApplicationName is NULL in
// the app. The process handle lives until CloseHandle.
BOOL CreateProcess(LPCSTR lpApplicationName, LPSTR lpCommandLine,
                   LPSECURITY_ATTRIBUTES lpProcessAttributes, LPSECURITY_ATTRIBUTES lpThreadAttributes,
                   BOOL bInheritHandles, DWORD dwCreationFlags, LPVOID lpEnvironment,
                   LPCSTR lpCurrentDirectory, LPSTARTUPINFO lpStartupInfo,
                   LPPROCESS_INFORMATION lpProcessInformation);
DWORD WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);
BOOL GetExitCodeProcess(HANDLE hProcess, LPDWORD lpExitCode);
// Port: named mutexes become lock files in the config directory
// (CLONK4_CONFIG_DIR), so a second frontend finds the first.
HANDLE CreateMutex(LPSECURITY_ATTRIBUTES lpMutexAttributes, BOOL bInitialOwner, LPCSTR lpName);
HANDLE OpenMutex(DWORD dwDesiredAccess, BOOL bInheritHandle, LPCSTR lpName);
BOOL ReleaseMutex(HANDLE hMutex);

// PlaySound with SND_MEMORY (the click WAVE resource) or a file name, on SDL audio
BOOL PlaySound(LPCSTR pszSound, HMODULE hmod, DWORD fdwSound);
// MCI command strings: "open <file> type sequencer alias <a>", "play <a> [from 0] notify",
// "seek <a> to start", "stop <a>", "close <a>"; MIDI through the engine's
// PlatformMidiPlay. "notify" posts MM_MCINOTIFY to hwndCallback when the
// music ends.
MCIERROR mciSendString(LPCSTR lpstrCommand, LPSTR lpstrReturnString, UINT uReturnLength, HWND hwndCallback);
BOOL mciGetErrorString(MCIERROR mcierr, LPSTR pszText, UINT cchText);
// ShellExecute: Port: SDL_OpenURL for files and URLs; "sndvol32.exe" does nothing.
HINSTANCE ShellExecute(HWND hwnd, LPCSTR lpOperation, LPCSTR lpFile, LPCSTR lpParameters, LPCSTR lpDirectory, INT nShowCmd);
// GetUserName: the login name (getenv USER/USERNAME), as the registration name default
BOOL GetUserName(LPSTR lpBuffer, LPDWORD pcbBuffer);
// Version info: the VS_VERSIONINFO resource of a PE file, through the PE
// reader (StdFindResource). The language DLLs and the original Clonk4.exe
// and Clonk.c4x in the data directory have one; for "Clonk.c4x" the port
// reads that original file, as the engine is clonk4-engine now.
DWORD GetFileVersionInfoSize(LPCSTR lptstrFilename, LPDWORD lpdwHandle);
BOOL GetFileVersionInfo(LPCSTR lptstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData);
BOOL VerQueryValue(const void *pBlock, LPCSTR lpSubBlock, LPVOID *lplpBuffer, UINT *puLen);

//==================================================================================
// Functions: common controls and common dialogs (package B)
//==================================================================================

void InitCommonControls();
BOOL InitCommonControlsEx(const INITCOMMONCONTROLSEX *picce);

HIMAGELIST ImageList_Create(int cx, int cy, UINT flags, int cInitial, int cGrow);
BOOL ImageList_Destroy(HIMAGELIST himl);
int ImageList_GetImageCount(HIMAGELIST himl);
BOOL ImageList_SetImageCount(HIMAGELIST himl, UINT uNewCount);
int ImageList_Add(HIMAGELIST himl, HBITMAP hbmImage, HBITMAP hbmMask);
int ImageList_AddMasked(HIMAGELIST himl, HBITMAP hbmImage, COLORREF crMask);
int ImageList_ReplaceIcon(HIMAGELIST himl, int i, HICON hicon);
BOOL ImageList_Replace(HIMAGELIST himl, int i, HBITMAP hbmImage, HBITMAP hbmMask);
BOOL ImageList_Remove(HIMAGELIST himl, int i);
COLORREF ImageList_SetBkColor(HIMAGELIST himl, COLORREF clrBk);
COLORREF ImageList_GetBkColor(HIMAGELIST himl);
BOOL ImageList_Draw(HIMAGELIST himl, int i, HDC hdcDst, int x, int y, UINT fStyle);
BOOL ImageList_DrawEx(HIMAGELIST himl, int i, HDC hdcDst, int x, int y, int dx, int dy, COLORREF rgbBk, COLORREF rgbFg, UINT fStyle);
BOOL ImageList_GetIconSize(HIMAGELIST himl, int *cx, int *cy);
BOOL ImageList_GetImageInfo(HIMAGELIST himl, int i, IMAGEINFO *pImageInfo);
HICON ImageList_GetIcon(HIMAGELIST himl, int i, UINT flags);
HIMAGELIST ImageList_LoadImage(HINSTANCE hi, LPCSTR lpbmp, int cx, int cGrow, COLORREF crMask, UINT uType, UINT uFlags);

// Property sheets: CPropertySheet uses the internal sheet directly (afxwnd_impl.h);
// PropertySheet() runs a PROPSHEETHEADER modally/modeless as in comctl32.
INT_PTR PropertySheet(const PROPSHEETHEADER *lppsph);
HPROPSHEETPAGE CreatePropertySheetPage(const PROPSHEETPAGE *lppsp);
BOOL DestroyPropertySheetPage(HPROPSHEETPAGE hPage);

// Port: the open/save dialog is an own simple file browser (a modal dialog
// with a folder list, file list, file name edit and the filter combo box).
BOOL GetOpenFileName(LPOPENFILENAME lpofn);
BOOL GetSaveFileName(LPOPENFILENAME lpofn);
short GetFileTitle(LPCSTR lpszFile, LPSTR lpszTitle, WORD cchSize);
DWORD CommDlgExtendedError();
// Port: the font dialog lists the frontend's fonts (the one bitmap font
// face under its 1998 names) with sizes; CProgramPage uses it.
BOOL ChooseFont(LPCHOOSEFONT lpcf);

//==================================================================================
// Port: MSVC C runtime names the app uses (package F)
//==================================================================================

// _findfirst/_findnext/_findclose and _finddata_t come from StdFile.h.
int _mkdir(const char *szPath);
int _rmdir(const char *szPath);
int _chdir(const char *szPath);
char *_getcwd(char *szBuffer, int iMaxLen);
#define _S_IREAD  0x0100
#define _S_IWRITE 0x0080
int _chmod(const char *szPath, int iMode);
long _filelength(int fd);
#ifndef _WIN32
inline int _fileno(FILE *fh) { return fileno(fh); }
inline char *_strdup(const char *sz) { return strdup(sz); }
inline int _stricmp(const char *a, const char *b) { return strcasecmp(a, b); }
inline int _strnicmp(const char *a, const char *b, size_t n) { return strncasecmp(a, b, n); }
#endif
struct _utimbuf
  {
  time32_t actime;
  time32_t modtime;
  };
int _utime(const char *szPath, _utimbuf *pTimes);
// Multibyte (_MBCS) string functions as CString uses them; single-byte code page
inline int _mbscmp(const unsigned char *a, const unsigned char *b) { return strcmp((const char*)a, (const char*)b); }
int _mbsicmp(const unsigned char *a, const unsigned char *b);
inline const unsigned char *_mbsstr(const unsigned char *a, const unsigned char *b)
  { return (const unsigned char*)strstr((const char*)a, (const char*)b); }
