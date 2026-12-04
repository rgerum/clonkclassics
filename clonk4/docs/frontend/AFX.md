# The mini MFC (`src/frontend/afx/`)

Port code. It replaces MFC 4.2 and the parts of Win32 that the frontend uses,
built on SDL2, so that the reconstructed app code (`src/frontend/*.cpp`) reads
like the 1998 source. `PORT.md` gives the goals; this file records the design
decisions that the header contract fixes. `PACKAGES.md` says who implements
what.

| Header | Contents |
|---|---|
| `afxwin32.h` | the Win32 subset: types, constants, structures, and USER/GDI/kernel/registry/comctl/commdlg/MCI function declarations. It replaces `<windows.h>`. Its name is different so that it never shadows SDL's Windows headers. |
| `afx.h`, `afxcoll.h`, `afxtempl.h` | CObject, CString, CTime/CTimeSpan, CFile/CArchive, CFileFind, the collections, and CArray. CArray is complete in the header. |
| `afxwin.h` | CRect/CPoint/CSize, GDI objects, CDC, CMenu, message maps, CCmdTarget, CWnd, CDialog, the standard controls, DDX/DDV, CWinThread/CWinApp, Afx* |
| `afxcmn.h`, `afxdlgs.h` | CImageList, the common control wrappers, CPropertySheet/Page, CFileDialog, CFontDialog |
| `afxext.h`, `afxres.h` | AppWizard's includes, and MFC's standard IDs (ID_APP_ABOUT, ID_HELP_FINDER, IDC_STATIC) |
| `afxwnd_impl.h` | internal: the window system that packages A, B and F share. The app never includes it. |
| `../stdafx.h` | the 1998 precompiled header. It includes the MFC headers. |

Classes keep MFC 4.2's names, member names, signatures and virtual-function
order, so the slot numbers in `MFC_API.md` still match. Members that MFC 4.2
has inline (mostly `::SendMessage` on `m_hWnd`) are inline here too. Object
layouts follow MFC where it was cheap to do so. The offsets in comments are
the 1998 ones; the app never reads MFC members by offset, so 64-bit layouts
are fine.

**Deliberate differences**
- `AFX_MSGMAP` holds a function that returns the base map, and
  `BEGIN_MESSAGE_MAP` defines `ThisClass`, as in later MFCs. Standard C++ needs
  `&Class::Member` to take a member's address. The entries and the AfxSig
  numbers are MFC 4.2's.
- MFC code compares `this` with NULL (`GetSafeHwnd` on a NULL `CWnd*`). The
  frontend is compiled with `-fno-delete-null-pointer-checks`.
- Exceptions: there are none. `CDataExchange::Fail` sets `m_bFailed`, and
  `UpdateData` returns FALSE.
- Paths stay in 1998 form, with `\` as separator. Every function that returns
  a path (GetModuleFileName, GetCurrentDirectory, GetTempPath, CFileFind) uses
  `\`, and every function that reaches the file system converts with
  `StdOSPath`. This is the same convention as the engine's StdFile.
- `GetModuleFileName` gives the frontend's directory plus `Clonk4.exe`. That
  directory is also the data directory: the build copies `original/` there.

## Window model

`HWND` points to `struct HWND__` (`afxwnd_impl.h`). Each window has a class
(`AfxWndClass`), a window procedure, a style, a text, a font, an ID, and its
rects in screen coordinates. A window has either a parent (`WS_CHILD`) or an
owner (a top-level window). Children are kept in z-order, top first. The first
control created from a dialog template is on top.

Top-level windows (no `WS_CHILD`) each own a 32-bit backing surface the size of
their window rect. Children draw into their top-level window's surface. Package
A registers the built-in classes: Button, Static, Edit, ListBox, ComboBox and
its ComboLBox drop-down list, ScrollBar, `#32770` (dialogs), `#32768` (popup
menus) and AfxWnd. Package B registers the comctl classes.

MFC sits on top as in MFC 4.2:
- A `CWnd` is attached to its `HWND__` (`pCWnd`, the permanent map).
  `FromHandle` creates temporary objects that are deleted at idle time.
- Every window created through a CWnd gets the window procedure `AfxWndProc`.
- `DDX_Control` subclasses dialog controls (`SubclassWindow`). The old window
  procedure becomes `m_pfnSuper`, which `DefWindowProc`/`Default` call.
- Dialogs are attached before `WM_INITDIALOG` by `AfxHookWindowCreate`, which
  replaces MFC's CBT hook.

## Coordinates and the SDL window

There is one SDL window. "Screen" coordinates are its logical pixels.
- **Desktop window.** The bottom-most visible top-level window without an
  owner. It is normally the main dialog; before the main dialog exists, it is
  the intro dialog or splash. It sits at (0,0).
- **SDL window size.** The desktop window's size, without frame or caption. The
  OS title bar shows the desktop window's caption; its menu bar (menu 156) is
  drawn inside the window. The main dialog (136, 410x249 dialog units) gives
  615x405 client pixels plus the menu bar.
- **Hidden desktop window.** When the desktop window is hidden (while the
  engine runs), the SDL window is hidden too.
- **Other top-level windows.** Modal dialogs, property sheets, message boxes,
  file dialogs, popup menus and drop-down lists are drawn on top of the desktop
  window in z-order, as Win95 windows with a frame and caption. Dialogs are
  centred on their owner (CenterWindow, DS_CENTER) and can be dragged by their
  caption.
- **Screen metrics.** `GetSystemMetrics(SM_CXSCREEN/SM_CYSCREEN)` is the SDL
  window size. `GetDeviceCaps(BITSPIXEL)` is 32, with no palette device.
- **Dialog units.** They become pixels with the MS Sans Serif 8 base units:
  x*6/4, y*13/8 (`MapDialogRect`).
- **Presentation.** All visible top-level surfaces are composed into the screen
  surface and presented once per message-loop idle pass, and only if something
  changed. `CLONK4FE_SCALE=2` doubles the window. `SDL_VIDEODRIVER=dummy`
  works headless; screenshots are taken from the composed screen.

## Messages

There is one thread and one queue, with Win32 semantics:
- **Sending and posting.** `SendMessage` calls the window procedure directly.
  `PostMessage` appends to the queue.
- **Waiting.** `GetMessage`/`PeekMessage` take queued messages. When the queue
  is empty, they generate `WM_TIMER` for due timers and `WM_PAINT` for windows
  that need painting, then present. Then `GetMessage` blocks in
  `SDL_WaitEventTimeout` until the next event or the next timer.
- **Input.** SDL events become posted input messages:
  - Mouse messages go to the capture window, or else to the window under the
    cursor, found with `WM_NCHITTEST`.
  - Key messages go to the focus window as `WM_KEYDOWN`/`WM_KEYUP` with VK
    codes. Alt gives `WM_SYSKEYDOWN`.
  - SDL text input becomes `WM_CHAR` in Windows-1252.
  - Closing the SDL window sends `WM_CLOSE` to the desktop window.
- **Disabled windows.** Input to a window disabled by a modal dialog is dropped,
  and the modal dialog is activated instead.
- **Dialog keys.** `IsDialogMessage` does the dialog keyboard interface: Tab
  and Shift+Tab, arrows within groups, Enter for the default button
  (`DM_GETDEFID`), Esc for IDCANCEL, and Alt or plain mnemonics.
- **MFC dispatch.** `AfxWndProc` → `CWnd::WindowProc` → `OnWndMsg`, which
  searches the message map chain by `AfxSig` (`MessageMapFunctions` in
  `afxwnd_impl.h`).
  - `WM_COMMAND` goes through `OnCommand` and then `OnCmdMsg`. This covers
    `ON_COMMAND`, `ON_BN_*`, the app's own `ON_CONTROL(7, ...)` and the ranges.
  - `WM_NOTIFY` goes through `OnNotify`.
  - Both first try `ReflectLastMsg`, so that `ON_*_REFLECT` entries of the
    control win. This also covers `WM_CTLCOLOR*` (reflected as `WM_CTLCOLOR`),
    `WM_DRAWITEM` and `WM_MEASUREITEM`.

## Painting

- **Invalidation.** `InvalidateRect` adds to a window's update rect (a union of
  rects, in client coordinates) and to the overlapping parts of its
  descendants. The 1998 dialogs have no `WS_CLIPCHILDREN`: a parent's paint
  covers its children, which then paint again on top.
- **Paint order.** A paint pass sends `WM_NCPAINT`, `WM_ERASEBKGND` and
  `WM_PAINT` to a window, then to its children bottom-up (reverse z-order).
  Each DC is clipped to the window's visible client rect within its ancestors.
  `UpdateWindow` runs the pass at once; the message loop runs it when idle.
- **DCs.** `BeginPaint`/`CPaintDC` give a DC clipped to the update rect, which
  `EndPaint` validates. `GetDC`/`CClientDC` give the whole client rect.
- **Default drawing.** Control backgrounds come from `WM_CTLCOLOR*`, which the
  app's transparent controls answer with `NULL_BRUSH` and `TRANSPARENT`.
  Owner-drawn buttons, tabs, list boxes and combo boxes send `WM_DRAWITEM`.
  `DefWindowProc` draws the non-client parts: Win95 frames, the navy caption,
  the menu bar, client edges and scroll bars.
- **GDI.** HDCs are views on 32-bit surfaces (`HDC__`). They carry an origin,
  a clip rect, the selected objects, colours, background mode and ROP2.
  - Colours are COLORREF. Palettes are kept but realized as identity:
    `PALETTEINDEX` resolves through the selected palette.
  - DIBs (`StretchDIBits`, `CreateDIBitmap`, `LoadBitmap`, the app's CDib) are
    converted from 4, 8 and 24 bit.
  - A handle that the frontend GDI does not know is an engine `HBITMAP__`, an
    8-bit DIB from `C4Group::ReadDDBSection` (e.g. `C4Def::Image` for the
    image lists). It is converted when used.
  - Text uses the engine's bitmap font (`StdFontData`, through
    `FontGetGlyph`), scaled by integer factors, with bold drawn twice. Every
    face name maps to it.
- **System colours.** The Windows 95 classic scheme: 3D face C0C0C0, shadow
  808080, navy caption and highlight, white window, teal desktop.

## Modal dialogs and menus

- **CDialog::DoModal.**
  1. Creates the dialog from its template, hidden.
  2. Disables the owner. In MFC this is the top-level parent: the main dialog,
     whose SDL window stays visible underneath.
  3. Runs `CWnd::RunModalLoop` until `EndDialog`.
  4. Re-enables and reactivates the owner.

  Nested modal dialogs stack in z-order. `CPropertySheet::DoModal` builds the
  sheet window itself (package B). `MessageBox`/`AfxMessageBox` build a
  `#32770` dialog in memory.
- **Popups.** `TrackPopupMenu`, the menu bar and combo box drop-downs open
  popup top-level windows and run a nested loop until something is chosen or
  the popup is cancelled. A click outside the popup cancels it.

## Resources, profile, engine

- **Resources.** They come from PE files through the engine's reader:
  `LoadResourceModule` and `StdFindResource` in `StdResStr.h`, which this port
  extends to keep every resource type.
  - `AfxGetInstanceHandle()` is the original `Clonk4.exe`, with the German set
    and the version resource.
  - The resource handle is the language DLL. `LoadLibrary("C4LngUS.dll")`
    loads it, and the app makes it the resource handle with
    `AfxSetResourceHandle`, as in 1998.
  - Dialogs, menus, bitmaps, icons, cursors, DLGINIT, strings, the WAVE and
    VERSION resources are parsed when used.
- **Profile.** The profile and the direct registry calls use the engine's
  `StdRegistry` (`Clonk4.ini`, in `CLONK4_CONFIG_DIR` or SDL's preference
  path). Keys are `Software\RedWolf Design\Clonk 4\<section>`, so the frontend
  and the engine share one configuration. `HKEY_CLASSES_ROOT` (the file
  classes) is accepted and ignored.
- **The engine.** `CreateProcess` maps `Clonk.c4x` to `clonk4-engine` next to
  the frontend, splits the 1998 command line into argv, and starts it with
  `posix_spawn` (`CreateProcess` on Windows). `WaitForSingleObject` waits for
  it; `GetExitCodeProcess` gives its exit code: 0 failed, 2 round ended.
- **Other system calls.**
  - MIDI (`mciSendString`) uses the engine's `PlatformMidi*`.
  - `PlaySound` uses SDL audio.
  - `WinHelp` shows nothing: there is no help viewer.
  - `ShellExecute` uses `SDL_OpenURL`.
  - The one-instance mutex becomes a lock file.
  - `GetComCtlVersion` gives 4.71 through the `DllGetVersion` that
    `GetProcAddress` returns for comctl32.

## Test harness

`CLONK4FE_TEST_SCRIPT` holds `;`-separated commands. They run whenever the
frontend waits for messages, including inside modal loops, so scripts can click
through dialogs:
- `click:X,Y`, `rclick:X,Y`, `dblclick:X,Y`, `move:X,Y`
- `key:NAME` (an SDL key name) and `text:STRING`
- `wait:Nms` or `wait:Nf` (presented frames)
- `shot:FILE.bmp`, `log:TEXT`, `quit`

It runs headless with `SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy`. The
interface is in the "Test harness" section of `afxwnd_impl.h`.
