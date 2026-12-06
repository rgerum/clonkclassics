# Clonk 3 Radikal

The source code of **Clonk 3.5 Radikal** (RedWolf Design, 1997), as published
on clonk.de, ported from MS-DOS / Borland C++ to modern systems with SDL2.

- `original/` is the source release, byte for byte (CP437 with CRLF line endings), including the game data.
- `src/` is the port. Its files are the originals converted to UTF-8 with LF line endings, plus the changes needed to run on a modern OS.

## Building

You need a C++17 compiler, CMake and SDL2.

```sh
brew install cmake sdl2          # macOS
sudo apt install cmake libsdl2-dev   # Debian/Ubuntu

cmake -S . -B build
cmake --build build
./build/clonk3
```

The build copies the game data (`*.GRP`, `*.AGC`, `C3HTITLE.PCX`, `CLONK3.HLP`,
`MISSIONS.SCR`, `NAMES.TXT`) next to the executable. The game writes its
configuration and players to `CLONK.DAT` in that directory. To use another
data directory, pass it as an argument or set `CLONK3_DATA`.

### Shareware mode

`./build/clonk3 --shareware` shows how the unregistered shareware versions
(3.0 to 3.4) restricted the game. RedWolf commented these checks out for
the 3.5 retail release instead of deleting them; this option turns them
back on unchanged:

- the main menu reads "This is an unregistered shareware version!",
- rounds outside the missions can only use the Easy rule set,
- the cheat menu is for registered players only,
- after enough rounds the game reminds you to register.

It is still the 3.5 game underneath, not a recreation of the 3.4 release.
Registering is not possible: the key check called `bp()` from a library
that only exists as a DOS binary (`BPL.LIB`), so the registration dialog
explains this instead. One nag message that had lost the word "register"
in the 3.5 source has it back.

It has only been built and played on macOS (Apple Silicon) so far.
Linux and Windows builds should need little or no change, but nobody has
tried them yet.

The build also makes `c3group` and `tfcheck`, the original GROUP packer
and text-file checksum tools.

## Controls

The game plays as it did in 1997. The menus use the mouse. Every player
has ten keys, and you can change them in the game:

| Player | Keys |
|--------|------|
| 1      | `Q W E` / `A S D` / `Z X C` / `V` |
| 2      | `I O P` / `K L ;` / `, . ?` / `M` |
| 3      | numeric keypad `7 8 9` / `4 5 6` / `1 2 3` / `0` |

New players use the first key block ("Left"); the original defaulted to the
numeric keypad, which many laptops lack. Each player picks a block under
Roster → player → Color Control.

The window icon is the C and the 3 of the "CLONK 3" logo in the menu
graphics (`C3MENU1.AGC`), like the "C4" of Clonk 4. It is embedded in
`src/icon.h` (made from `tools/icons/clonk3.png`).

`F1` opens the help, `F5`/`F6` change the game speed during a round,
`Esc` opens the round menu. `Alt+Enter` switches to full screen.

## What changed in the port

The game logic is untouched apart from bug fixes. The DOS-specific parts
were replaced:

| Original | Port |
|----------|------|
| `VGA4_ASM.ASM`, `VGA4.C`: VGA mode X (four 320x200 pages, latch copies, DAC) | `src/platform/vga.cpp`: the 256 KB of VGA memory emulated in RAM, including the 16-bit offset wrap-around and the per-pixel sprite masks |
| Page flipping that waited for the vertical retrace | presenting the visible page through SDL2 at 70 Hz, which still sets the pace of the game |
| VESA mode 101h with bank switching for the hi-res title picture | a 640x480 linear buffer |
| BIOS keyboard (`kbhit`/`getch`), the NumLock/CapsLock fiddling | an emulated BIOS key buffer fed by SDL, with ASCII, CP437 umlauts and extended scan codes |
| INT 33h mouse driver | the SDL mouse, mapped to the driver's 640x200 coordinates |
| Sound Blaster through `CT-VOICE.DRV` or direct DSP writes from the timer interrupt | both methods play the VOC samples through SDL audio |
| DOS file and directory calls, CMOS clock | the C library, `std::filesystem` and the host clock; file names are resolved without regard to case, and text files are read like the Borland runtime read them (no CR, stop at `^Z`) |

Other changes for modern compilers:

- `WORD` and `DWRD` are 16 and 32 bits like under DOS, and the on-disk structures (GROUP, AGC and PCX headers) are packed.
- String literals keep their CP437 bytes as octal escapes, because the game uses characters like `Ç` (0x80) as color codes in its text.
- Borland quirks that modern C++ rejects, such as implicit `int`, `char*`/`unsigned char*` mixing and `void main`, are fixed.
- The `bp()` registration key library (`BPL.LIB`, binary only) was not used anymore and is dropped.

The original also had bugs that DOS forgave. For example, it read through
NULL pointers, which only read the start of the data segment under DOS but
crash today. These are fixed where they were found. The port was played
through randomized input runs under AddressSanitizer and
UndefinedBehaviorSanitizer:

```sh
cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=Debug \
  -DCMAKE_CXX_FLAGS="-fsanitize=address,undefined -fno-omit-frame-pointer"
cmake --build build-asan
```

### Scripted input for testing

`CLONK3_SCRIPT` feeds input and takes screenshots without anyone at the
keyboard. Each step is a time in milliseconds after start, followed by a
command:

```sh
SDL_VIDEODRIVER=dummy SDL_AUDIODRIVER=dummy \
CLONK3_SCRIPT="1500 key 27; 3000 click 45 192; 4500 click 40 192; 9000 shot round.bmp; 10000 quit" \
./build/clonk3
```

The commands are `key <ascii>`, `ext <scancode>`, `click`/`rclick`/`move
<x> <y>` (in 320x200 screen pixels), `shot <file.bmp>` and `quit`.

## License

The source code is copyright RedWolf Design GmbH. The license that comes
with this release (`original/License.txt`) allows you to use and modify
the code, or parts of it, in non-commercial and commercial products, as
long as the original copyright notices stay in place. The source code
page on clonk.de also offers the code under the ISC license.

These licenses cover the source code, not the game content (graphics,
sounds, scripts, texts) that comes with it. 'Clonk' is a registered
trademark of Matthes Bender and may only be used to say that a product
uses Clonk source code.
