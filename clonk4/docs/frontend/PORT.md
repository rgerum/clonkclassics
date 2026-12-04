# Frontend port design

The goal: the 1998 frontend (`Clonk4.exe`), reconstructed from its decompile
like the engine, so that it looks and behaves as it did, on SDL2.

## Programs

| 1998 | Port | Role |
|---|---|---|
| `Clonk4.exe` | `clonk4` | the frontend; this is what players start |
| `Clonk.c4x` | `clonk4-engine` | the engine, started by the frontend |

The frontend starts the engine as a child process with the 4.07 command line
(`"<scenario>" "<player>.c4p" ... [/Replay] [/Record:<file>]`) and waits for
it, then reads its exit code (0 = failed, show Clonk4.log; 2 = round ended,
evaluate) as 4.07 did. Port: the Windows command line string is split into
argv (with quotes respected) and the engine is started with posix_spawn, or
CreateProcess on Windows. The engine executable is found next to the
frontend's.

## Mini MFC (`src/frontend/afx/`)

Port: a small replacement for MFC 4.2 and the Win32 USER/GDI parts that the
app uses, written on SDL2. It provides exactly the API listed in
`docs/frontend/MFC_API.md`, with MFC's class names, member names and
semantics (CString, CWnd, CDialog, CPropertySheet/Page, DDX, message maps
with the BEGIN_MESSAGE_MAP/ON_COMMAND/ON_NOTIFY... macros, CArray...). The
reconstructed app code then reads like the 1998 source. It is not a general
MFC: whatever the app does not use is left out.

- **Windows**: an internal window tree (HWND = pointer to an internal window
  object) with window classes, window procedures, messages (WM_*),
  SendMessage/PostMessage, a message queue, focus, keyboard navigation (Tab,
  arrow keys, Enter = default button, Esc = cancel, Alt+mnemonic), enable,
  show and timers. MFC's CWnd sits on top of it as in real MFC.
- **One SDL window**: the main dialog defines its size. Modal dialogs,
  property sheets, message boxes and file dialogs are drawn on top as
  Win95-style windows with a caption bar, centered, and can be moved by
  their caption. The menu bar (menu 156) is drawn in the main window.
- **Look**: Windows 95/98 classic: 3D button faces, sunken edits, the system
  colours, a proportional "MS Sans Serif 8"-style bitmap font (reuse the
  engine's StdFontData) in normal and bold. Dialog units are converted with
  the MS Sans Serif 8 base units (x*6/4, y*13/8). The app's own skin (CDib
  textures, owner-drawn and transparent controls, palette) is drawn by the
  app code through the GDI subset.
- **GDI subset**: HDC on 32-bit RGB surfaces, CDC/CPaintDC/CClientDC,
  bitmaps (DIBs from resources and files), brushes, pens, fonts, text output
  (TextOut, DrawText with the flags used), BitBlt/StretchBlt with the ROPs
  used, palettes (realized as identity on 32-bit), image lists.
- **Controls**: BUTTON (push, default, check, auto-check, radio, group box,
  owner-draw), STATIC (text, icon/bitmap, frames, etched), EDIT (single and
  multi-line, read-only, number), LISTBOX (incl. owner-draw, multi-select as
  used), COMBOBOX (drop-down list), SysTabControl32, SysListView32 (report
  and icon views with image lists, columns, sorting callbacks, as used),
  SysTreeView32, msctls_updown32, msctls_hotkey32, RICHEDIT (read-only: an
  RTF subset with paragraphs, bold/italic, font size and colour, enough for
  the scenario descriptions), plus whatever trackbar/progress the app uses.
  Common dialogs: CFileDialog (an own simple file browser dialog), CFontDialog
  only if reachable.
- **Resources**: dialogs, bitmaps, strings, menus, icons, cursors and the
  WAVE resource are loaded at runtime from the language DLL `C4LngUS.dll`
  (and `Clonk4.exe` for the German set) with a portable PE resource reader,
  as AfxSetResourceHandle did. Reuse the engine's PE reader in StdResStr.cpp.
- **Profile/registry**: CWinApp::GetProfile*/WriteProfile* and the direct
  registry calls go through the engine's StdRegistry (Clonk4.ini), so the
  frontend and the engine share one configuration, under the same key names
  as 1998.
- **Other Win32**: MCI MIDI → the engine's Midi functions (PlatformMidi*),
  PlaySound (the click sound) → SDL audio, WinHelp → Port: not available
  (open nothing, or show a message), ShellExecute → SDL_OpenURL,
  mutex → a lock file, GetComCtlVersion → 4.71.

## App code (`src/frontend/`)

One `.h`/`.cpp` pair per app class or group, named after the classes in
`docs/frontend/CLASSES.md`. The same rules as the engine apply
(`docs/CONVENTIONS.md`): every function reconstructed from its decompile,
`// 4.07: 0xADDR`, `4.07?` for doubts, `Port:` for platform changes, and 4.07
bugs kept. The shared engine code (C4Group, cores, map creator, rank system,
def list ...) is the engine's own reconstructed code, linked from c4engine.
Where the frontend's copy differs from the engine's (an older C4Group, a
frontend def list), the difference is reconstructed in the frontend.

## Tests

The frontend gets the same kind of headless harness as the engine:
CLONK4FE_TEST_SCRIPT with clicks, keys, waits and screenshots, run with
SDL_VIDEODRIVER=dummy.
