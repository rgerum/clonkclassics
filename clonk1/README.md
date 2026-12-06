# Clonk 1.0 (1994), ported to modern systems

This is the source code of **Clonk 1.0**, the 1994 MS-DOS shareware game by
Matthes Bender (DynaLogic/298!, later RedWolf Design), made to build and run on
current macOS, Linux and Windows with SDL2.

![Title screen](docs/title.png) ![Round 28](docs/screenshot.png)

RedWolf Design released the original source on the Clonk website as part of the
"Clonk Classics" source code, noting that it "is hopelessly outdated and most
likely cannot be compiled any more". It was written for Borland Turbo C++ and
talked to the VGA card, the mouse driver, the CMOS clock and the Sound Blaster
`CT-VOICE.DRV` directly. The assembly modules it linked against were never
published.

## Building

You need CMake 3.16+, a C++17 compiler and SDL2.

```sh
# macOS
brew install cmake sdl2
# Debian / Ubuntu
sudo apt install cmake g++ libsdl2-dev

cmake -S . -B build
cmake --build build
./build/clonk         # the game
./build/clonk-setup   # redefine keys, sound on/off
```

The build copies the game data (`CLONK.DLG`, `CLONK.PAL`, `CLONK.SND`) next to
the executables. `cmake --install` puts them in `share/clonk1`.
`ctest --test-dir build` runs a headless smoke test.

## Playing

Two players share one keyboard. Each controls a captain and a crew of clonks.
The goal is to get rid of the other player's captain. Press each key once; don't
hold it down.

| Command               | Player 1 | Player 2 (number keys / keypad) |
|-----------------------|:--------:|:-------------------------------:|
| Captain left/stop/right | Y X C  | 1 2 3 |
| Crew left/gather/right  | A S D  | 4 5 6 |
| Jump (all clonks)       | Q      | 7 |
| Throw a rock (all)      | W      | 8 |
| Dig (captain)           | E      | 9 |

The table shows the original German QWERTZ layout. On other layouts the game
uses the keys in the same physical spots, so a US keyboard gets Z X C on the
bottom row. To change the keys, run `clonk-setup`.

Other keys: **Esc** opens the game menu. **F5/F6** change the game speed.
**Alt+Enter** or **F11** toggles fullscreen.

The 1994 game was shareware, but this port starts registered because Clonk is
free now: all modes (two player, challenge, tournament, custom) are open.
`./build/clonk --shareware` plays the historic shareware version, with the
notice at start, the nag messages and only the two player mode. The locked
modes ask for the password, which is checked in plain sight in
`RegisterCheck()`: **YAHOODYNACLONK**. Entering it stores the registration in
`CLONK.CFG`, so later `--shareware` runs count as registered too.

Settings are saved to `CLONK.CFG` in the per-user data directory:
`~/Library/Application Support/DynaLogic/Clonk1/` on macOS,
`~/.local/share/DynaLogic/Clonk1/` on Linux and `%APPDATA%\DynaLogic\Clonk1\`
on Windows. The file format is unchanged, so a `CLONK.CFG` from the DOS version
works too.

The original German manual is in [original/CLONK.TXT](original/CLONK.TXT)
(encoded in code page 437).

## What was changed

* **`original/`** holds the release exactly as published: the sources, the
  1994 executables, the data files, and the helper library from
  `Standard.zip`. The first commit of this repository contains only that.
* **`src/clonk.cpp`** and **`src/setup.cpp`** are the original programs
  with as few changes as possible. Each change is marked with `Port:`. The
  main ones:
  * Includes, `main()`, `const char*` for string literals, removed
    `register`.
  * The config struct is packed so that `CLONK.CFG` stays 30 bytes.
  * The encoded credit strings are kept byte for byte as octal escapes.
  * Sound is on by default.
  * The game no longer waits for a sound to finish before opening the Esc
    menu.
  * Setup lost the Sound Blaster port, IRQ and driver path options.
* **`src/dl/`** replaces the DynaLogic helper library on top of SDL2. It
  is based on the surviving headers, with the missing parts rebuilt:
  * The four VGA "mode X" video pages are emulated as linear video memory.
    The game reads pixels back from them as its collision map.
  * Block moves snap to 4-pixel columns like the VGA latch copy, and page
    flips wait for a 70 Hz vertical retrace.
  * The 6-bit VGA palette, including the lightning flashes.
  * BIOS-style keyboard codes for `getch()`, plus the mouse.
  * Borland's `random()` generator.
  * Playback of the Creative Voice blocks in `CLONK.SND`, one sound at a
    time like the original.
  * The window and menu toolkit. The surviving `VGAICON.H` is a later
    version than the one Clonk was built with, so its API was adapted.

  The picture is shown at 4:3, like on a VGA monitor. The DOS game had no
  icon. The window icon is the stone "C" of the CLONK lettering in
  `CLONK.DLG` with a gold 1, like the "C4" of Clonk 4. It is embedded in
  `src/dl/icon.h` (made from `tools/icons/clonk1.png`).

For automated testing, the environment variable `CLONK_TEST_SCRIPT` feeds in
scripted input and saves screenshots (see `src/dl/vga.cpp`). It also works
with `SDL_VIDEODRIVER=dummy`.

## License

The source code and data are covered by the original RedWolf Design license
in [LICENSE](LICENSE): free use and modification, for non-commercial and
commercial products, with the copyright notices kept. The port is released
under the same terms.

"Clonk" is a registered trademark of Matthes Bender. This project uses the
name only to say that it is the original Clonk source code.
