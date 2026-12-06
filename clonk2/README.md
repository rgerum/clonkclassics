# Clonk 2 Debakel

The 1994 DOS game *Clonk 2 Debakel* by Matthes Bender / RedWolf Design,
ported from its published source code to modern systems with SDL2.

Debakel is a turn-based strategy game on a hex map for two to four
players. When two armies meet, the fight is played out as a real-time
Clonk battle on a shared keyboard.

## Layout

| Path | Contents |
| --- | --- |
| `original/` | The source release (`clonk20src.zip`) byte for byte: DOS sources in code page 437 with CRLF line endings, game data, the DOS executables, and the RedWolf helper library in `original/Standard/`. |
| `src/` | The game sources, converted to UTF-8 with LF line endings. Changes to the 1994 code are marked with `Port:`. |
| `src/dl/` | A rewrite of the DOS helper libraries (VGA mode X pages, palette, 3x5 font, sprites, AGC pictures, mouse, keyboard, Sound Blaster, SVI user interface, DOS files) on top of SDL2. |

The programs are:

* `debakel`: the game (DEBAKEL.CPP, DGAMECON.CPP, CLONK2.CPP, AUTOBAT.CPP, INTRO.CPP, MAPMAKE.CPP)
* `szenedit`: the scenario editor (SZENEDIT.CPP, DGAMECON.CPP, MAPMAKE.CPP)
* `debakel-setup`: key configuration (SETUP.CPP)

## Building

You need CMake 3.16+, a C++17 compiler and SDL2 (or `sdl2-compat` on top of SDL3).

```sh
# macOS:          brew install cmake sdl2
# Debian/Ubuntu:  sudo apt install cmake g++ libsdl2-dev
cmake -S . -B build
cmake --build build -j
./build/debakel
```

The build copies the game data next to the executables. The programs look
for data in, in this order:

1. the per-user directory
2. `$CLONK2_DATA`
3. the executable's directory and its `data/` subdirectory
4. `../Resources` (macOS bundle) and `../share/clonk2` (`cmake --install`)
5. the current directory

## Playing

* The main menu, the map and all dialogs use the mouse. Esc cancels, and Enter
  or the cursor keys work in dialogs.
* Battle keys (attacker / defender): captain left, stop, right `Y X C` / `1 2 3`;
  crew left, stop, right `A S D` / `4 5 6`; jump, throw, dig `Q W E` / `7 8 9`;
  retreat Esc / `-`. The letter keys follow their physical position, so on a US
  keyboard the first key is `Z`. F5 and F6 change the speed, F1 opens the battle
  menu. `debakel-setup` redefines the keys.
* F11 or Alt+Enter toggles full screen.

The game is the shareware version 1.0, but it starts registered: it is free
now. `./build/debakel --shareware` plays the historic shareware version,
with the notice at start, nag messages, limited playing time, no saving and
only the three "Debakel" scenarios. The game offers to enter the password at
the locked features; it is `HERRDESDEBAKELS` (in the published source).
Entering it stores the registration in `DEBAKEL.CFG`, so later
`--shareware` runs count as registered too.

## Files

The DOS game kept everything in its own directory, and that directory is
virtual now. The file selector lists the files of the per-user directory
together with the data directories, and new files (`DEBAKEL.CFG`, savegames
`*.SVG`, scenarios `*.SCN`) are written to the per-user directory:

* macOS: `~/Library/Application Support/RedWolf Design/Clonk2/`
* Linux: `~/.local/share/RedWolf Design/Clonk2/`
* Windows: `%APPDATA%\RedWolf Design\Clonk2\`

Savegames, scenarios and the configuration keep the exact DOS file format
(16 bit integers, byte-packed records), so files from the DOS version can be
loaded and files written by the port keep that layout. All shipped scenarios
convert to the native structures and back without a byte changing.

## Notes on the port

* Video is emulated as the 256 KB of mode X video memory with four
  320×200 pages, shown with the 4:3 aspect ratio of a VGA monitor. The
  page flip waits for a 70 Hz retrace, which gives the battle its
  original pacing.
* The intro, map and battle sounds are the original Creative Voice data,
  resampled and played through SDL.
* The assembly modules (`BMove`, page copies, pixel access) and parts of
  the helper libraries were never released. They were rewritten from the
  way the game uses them.
* The Sound Blaster driver, IRQ and port settings and the SVI help system
  are gone. The scenario editor's `SZENMAKE.PAL` was not part of the
  release, so the editor builds its palette from the game colors.
* The DOS game had no icon. The window icon puts the C and the 2 of the
  title lettering (`CLONK.AGC`) together, like the "C4" of Clonk 4. It is
  embedded in `src/dl/icon.h` (made from `tools/icons/clonk2.png`).
* `CLONK2_TEST_SCRIPT` feeds scripted key presses, clicks and screenshots
  in for automated smoke tests, also with `SDL_VIDEODRIVER=dummy`. See
  `src/dl/vga.cpp`.

## License

The source code is copyright 1994-2002 Matthes Bender, RedWolf Design GmbH,
released under the terms in `original/License.txt`, which allows use and
modification provided the copyright notices stay in place. The game
content (graphics, sounds, scenarios) comes from the freely distributable
shareware release. "Clonk" is a registered trademark of Matthes Bender.
