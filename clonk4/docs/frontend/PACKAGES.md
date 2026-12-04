# Frontend work packages

The frontend is split into six packages that can be implemented in parallel
against the header contract:
- `src/frontend/*.h`
- `src/frontend/afx/*.h`
- the frontend-only declarations in `src/engine/*.h`, `StdResStr.h` and
  `StdDDrawPort.h`

Every package writes `.cpp` files only. **If a header has to change, change
it in a separate commit, keep `clonk4fe-headers` compiling, and say so in the
commit message.**

## Rules for every package

- Follow `docs/CONVENTIONS.md`, `PORT.md` and `AFX.md`. App code is
  reconstructed from `decomp/Clonk4.exe/functions/<addr>.c`, one function at a
  time, with `// 4.07: 0xADDR` above each one. Doubts get `4.07?`, platform
  changes `Port:`, and 4.07 bugs are kept.
- Mini-MFC code is Port code. It follows MFC 4.2's behaviour as documented
  (and as the app relies on), not Win32 internals.
- Every `.cpp` file starts with `#include "stdafx.h"`. The mini-MFC sources
  also include `afxwnd_impl.h`.
- Message maps are written with `BEGIN_MESSAGE_MAP`/`END_MESSAGE_MAP` and the
  `ON_*` macros, in the entry order of the 1998 map. `CLASSES.md` lists them.
- Build in your own build directory. All frontend sources compile in every
  build (`clonk4fe`). The `clonk4` executable is built only with
  `--target clonk4` or `-DCLONK4_FRONTEND_IN_ALL=ON` until everything links.
  Use `tools/missing_symbols.sh`-style link checks to see what is still
  missing.
- Shared global objects are defined by the package that owns their header:
  `theApp` (C), `g_ClickSound` (C), `g_iSheetPlayer` (E), and the CIDListBox
  header bitmap (D).

## Packages

Function counts are those to write:
- **App packages (C–F):** the `names/Clonk4.exe.tsv` entries plus the
  functions newly named in the headers. Compiler-generated code (scalar
  deleting destructors, `GetMessageMap`, CArray instances, CRT initializers)
  is not counted.
- **Mini-MFC packages (A, B and F's runtime):** the non-inline declarations in
  the `afx` headers, approximately.

| | Package | Functions | Files |
|---|---|---|---|
| A | afx core: windows, messages, dialogs, basic controls, menus, SDL window | ~490 | `afx/wincore.cpp`, `afx/winmsg.cpp`, `afx/winpaint.cpp`, `afx/winsdl.cpp`, `afx/dlgcore.cpp`, `afx/dlgdata.cpp`, `afx/dlgtempl.cpp`, `afx/msgbox.cpp`, `afx/menu.cpp`, `afx/winctrl.cpp`, `afx/ctl_button.cpp`, `afx/ctl_static.cpp`, `afx/ctl_edit.cpp`, `afx/ctl_listbox.cpp`, `afx/ctl_combobox.cpp`, `afx/ctl_scrollbar.cpp`, `afx/appcore.cpp` |
| B | GDI, common controls, common dialogs | ~390 and 8 window classes | `afx/wingdi.cpp`, `afx/gdi.cpp`, `afx/gdidraw.cpp`, `afx/gditext.cpp` (with `FontGetGlyph` in `src/standard/StdFont.cpp`), `afx/imagelist.cpp`, `afx/winctrl_cmn.cpp`, `afx/ctl_tab.cpp`, `afx/ctl_listview.cpp`, `afx/ctl_treeview.cpp`, `afx/ctl_updown.cpp`, `afx/ctl_hotkey.cpp`, `afx/ctl_richedit.cpp`, `afx/checklistbox.cpp`, `afx/dlgprop.cpp`, `afx/dlgfile.cpp`, `afx/dlgfont.cpp` |
| C | app core: CClonkApp, CMainDlg, small dialogs, engine launch, music and click sound, config, registration | 157 app + 15 Win32 | `ClonkApp.cpp`, `MainDlg.cpp`, `AboutDlg.cpp`, `IntroDlg.cpp`, `ErrorDlg.cpp`, `MessageDlg.cpp`, `RegistrationDlg.cpp`, `Dib.cpp`, `Sound.cpp`, `VersionInfo.cpp`, `FrontendUtil.cpp`, `SkinControls.cpp`, `afx/process.cpp`, `afx/mmsystem.cpp`, `afx/shell.cpp` |
| D | round option pages and their custom controls | 154 | `GameRulesPage.cpp`, `EquipmentPage.cpp`, `LandscapePage.cpp`, `EnvironmentPage.cpp`, `WeatherPage.cpp`, `DisastersPage.cpp`, `ProPage.cpp`, `ValueSlider.cpp`, `IDListBox.cpp`, `MapPreview.cpp`, `IconComboBox.cpp`, `BarCtrl.cpp`, `UnitSelectDlg.cpp` |
| E | players, crew, round selection and evaluation, the CArray data | 118 | `PlayerInfo.cpp`, `RoundInfo.cpp`, `PlayerRosterPage.cpp`, `PlayerSheet.cpp`, `ClonkPropertiesDlg.cpp`, `PromotionDlg.cpp`, `RankNameDlg.cpp`, `RoundSelectPage.cpp`, `RoundTreeCtrl.cpp`, `RoundEvaluationDlg.cpp` |
| F | options sheet, frontend engine variants, afx runtime, test harness | 81 app + ~310 runtime | `OptionsSheet.cpp`, `OptionsPages.cpp`, `FrontendGroup.cpp`, `FrontendDefList.cpp`, `FrontendEngine.cpp`, `afx/strcore.cpp`, `afx/collect.cpp`, `afx/filecore.cpp`, `afx/kernel.cpp`, `afx/registry.cpp`, `afx/testharness.cpp`, `src/standard/StdResStr.cpp` (`StdFindResource`), `tests/test_frontend.sh` |

### A: afx core

The window system of `afxwnd_impl.h`:
- `HWND__`, window classes, create and destroy, geometry and non-client
  metrics, z-order, focus, capture and activation.
- The message queue and SDL input, timers, the modal loops and
  `IsDialogMessage`.
- Invalidation and the paint pass, non-client drawing (frames, caption, menu
  bar, scroll bars).
- The dialog template parser and `CreateDialog*`, DLGINIT, `MessageBox`,
  menus, `TrackPopupMenu` and the menu bar.
- The SDL window: desktop window, composition, presentation, screenshot, and
  `main`/`AfxPortMain`.

The USER part of `afxwin32.h`, except the drawing helpers.

In `afxwin.h`:
- CCmdTarget, the message map dispatch (`OnWndMsg`, `OnCmdMsg`, reflection),
  CWnd, CDialog, DDX/DDV, and CWinThread/CWinApp except the profile functions.
- `AfxMessageBox`, `AfxWinMain` and the module state.
- CStatic, CButton, CListBox, CComboBox (with its drop-down), CEdit (single and
  multi-line, read-only, number) and CScrollBar, with their window classes
  "Button" (push, default, check, auto check, radio, group box, owner draw),
  "Static" (text, icon, bitmap, frames, etched), "Edit", "ListBox" (owner
  draw, multi-column), "ComboBox", "ScrollBar" and "#32770".

### B: GDI, common controls, common dialogs

GDI:
- Surfaces, the GDI objects, DCs and the Win32 GDI functions on 32-bit
  surfaces.
- DIB conversion, and conversion of engine `HBITMAP__`.
- Text with `FontGetGlyph`, `DrawText`, `DrawEdge`, `DrawFrameControl`,
  `FillRect`/`FrameRect`, `DrawFocusRect` and the system colour brushes.
- CGdiObject … CPaintDC in `afxwin.h`.

Common controls:
- `ImageList_*` and CImageList.
- The comctl window classes: SysTabControl32 (owner draw, image lists),
  SysListView32 with SysHeader32, SysTreeView32, msctls_updown32 (buddy edit,
  `UDN_DELTAPOS`) and msctls_hotkey32.
- RICHEDIT: read-only, `EM_STREAMIN` with an RTF subset (paragraphs,
  `\b \i \ul \fs \cf`, colour and font tables, `\par \tab`), enough for the
  scenario descriptions in `original/`.
- SysListView32 covers report and icon views, columns, `LVM_SORTITEMS`, state
  image lists and `LVS_EX_FULLROWSELECT`.
- CCheckListBox.

Common dialogs:
- CPropertySheet and CPropertyPage: the sheet window built in the port.
- CFileDialog with `GetOpenFileName`/`GetSaveFileName`: an own file browser.
- CFontDialog with `ChooseFont`.

### C: app core

- CClonkApp: start-up as in CLASSES.md "How the frontend works".
- CMainDlg: modes, `OnStart` with the engine launch and evaluation, music.
- CAboutDlg, CIntroDlg (and splash), CErrorDlg, CMessageDlg,
  CRegistrationDlg, CExtensionRegDlg, CRegCodeDlg.
- CDib, CWaveSound and `g_ClickSound`, CMidiMusic, CVersionInfo, the free
  helpers, and the skin controls.
- Win32 in `afxwin32.h`:
  - processes and mutexes: `CreateProcess` → `clonk4-engine`,
    `WaitForSingleObject`, `GetExitCodeProcess`, and `AfxCloseProcessHandle`;
  - `PlaySound` and `mciSendString`;
  - `ShellExecute`, `GetUserName` and `GetFileVersionInfo*`.

### D: round options

- The seven option pages, created modeless on CMainDlg's tab control, which
  load and save the C4Scenario at `theApp.m_EditRound`.
- CValueSlider and CIDListBox, which send code 7.
- CIDListHeader, CMapPreview (`C4MapCreator`, `C4TextureMap`,
  `C4MaterialMap` of the engine), CIconComboBox, CBarCtrl (used by E's
  CClonkPropertiesDlg) and CUnitSelectDlg.

### E: players and rounds

- CPlayerInfo, CClonkInfo, CRoundInfo and CFolderInfo (load and save), and the
  four CArray classes.
- CPlayerRosterPage.
- CPlayerSheet, CPlayerPage and CCrewPage.
- CClonkPropertiesDlg, CPromotionDlg and CRankNameDlg.
- CRoundSelectPage (tree, description stream callbacks) and CRoundTreeCtrl.
- CRoundEvaluationDlg.

### F: options, engine variants, runtime, tests

App code:
- COptionsSheet and its six pages.
- C4FrontendGroup and CFrontendDefList.
- `FrontendEngine.cpp`: the frontend-only members declared in `src/engine`
  headers, `RegisterFileClasses`, `SetRegFileClass`, `ImportNewObjects` and
  the Clonk 3 player import.

The afx runtime:
- CString, the collections, CFile/CArchive, CFileFind and CTime/CTimeSpan
  (`afx.h`, `afxcoll.h`).
- The kernel part of `afxwin32.h`: modules (`LoadLibrary` of resource DLLs,
  `GetProcAddress` for `DllGetVersion`), resources (`FindResource` …
  `LoadString`, through `StdFindResource`, which F adds to `StdResStr.cpp`),
  files and directories, time, `lstr*`/`wsprintf`, memory, and the CRT names.
- The registry functions and CWinApp's `GetProfile*`/`WriteProfile*` on
  StdRegistry.

The test harness:
- `CLONK4FE_TEST_SCRIPT` (`afxwnd_impl.h` "Test harness"); A provides the
  injection functions.
- `tests/test_frontend.sh`, which clicks through the main screens headless and
  saves screenshots.

## Dependencies and order

No package waits for another to write code: everything is declared. To run
anything:
- **F's runtime** (CString, resources, profile) and **A's core** (windows,
  dialogs, SDL) come first.
- **B's GDI** is needed for anything to show.
- **C's CClonkApp/CMainDlg** start the app.

Suggested milestones:
1. A, B and F show an empty `CDialog` from the language DLL headless and take
   a screenshot with the harness.
2. With C: the intro and the main dialog with the player roster (E) and the
   round selection (E).
3. With D: the round options. With F's sheet: the options. Then starting the
   engine and the round evaluation.
