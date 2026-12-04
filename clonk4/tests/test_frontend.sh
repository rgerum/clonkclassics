#!/bin/sh
# Clicks through the main screens of the frontend (clonk4) headless and
# saves screenshots.
#
#   tests/test_frontend.sh [build dir]
#
#   build dir  default build (cmake --build <dir> --target clonk4)
#
# The frontend runs under SDL's dummy video and audio drivers with the test
# harness (CLONK4FE_TEST_SCRIPT, docs/frontend/AFX.md "Test harness") and a
# fresh configuration (CLONK4_CONFIG_DIR, preset with CLONK4FE_CONFIG so
# that the intro and splash dialogs are off). Each step saves a screenshot
# in <build dir>/shots/fe/; the log goes to <build dir>/fe-logs/main.log.
# The run passes when the frontend exits without crashing (4.07 returned
# MFC's ExitInstance code, so the value itself means nothing), every screenshot exists
# and shows a picture (not a single colour), and the sanitizers (if any)
# report nothing.
#
# Coordinates are SDL window pixels: the menu bar (menu 156, about 19
# pixels high) is at the top, the main dialog (136, 410x249 dialog units =
# 615x405 pixels) below it.

cd "$(dirname "$0")/.."
BUILD=${1:-build}

if [ ! -x "$BUILD/clonk4" ]; then
	echo "clonk4 not found in $BUILD (cmake --build $BUILD --target clonk4)" >&2
	exit 2
fi
cd "$BUILD"
rm -rf fe-cfg
mkdir -p fe-cfg shots/fe fe-logs

# The configuration: the installer's values, no intro or splash dialog
cat > fe-cfg/preset.ini <<'EOF'
; Clonk 4 settings for the frontend test

[Software\RedWolf Design\Clonk 4\General]
"UserName"="Freeware Player"
"RegCode"="3212739588"
"Language"="US"

[Software\RedWolf Design\Clonk 4\ShowDlgs]
"IntroDlg"=dword:00000000
"SplashDlg"=dword:00000000
EOF

export CLONK4_CONFIG_DIR="$PWD/fe-cfg"
export CLONK4FE_CONFIG="$PWD/fe-cfg/preset.ini"
export SDL_VIDEODRIVER=dummy
export SDL_AUDIODRIVER=dummy
export CLONK4FE_TEST_TIMEOUT=${CLONK4FE_TEST_TIMEOUT:-120}
export ASAN_OPTIONS=${ASAN_OPTIONS:-detect_leaks=0}
export UBSAN_OPTIONS=${UBSAN_OPTIONS:-print_stacktrace=1}

# The steps: the main dialog with the player roster, the round selection
# (Next ->), the Options menu, the Options sheet and its six pages, then
# Cancel, About, and quit.
SHOTS="main rounds menu opt_graphics opt_sound opt_keyboard opt_gamepad opt_program opt_mode about"
export CLONK4FE_TEST_SCRIPT="\
wait:1500ms;shot:shots/fe/main.bmp;\
click:184,404;wait:800ms;shot:shots/fe/rounds.bmp;\
click:28,9;wait:300ms;shot:shots/fe/menu.bmp;\
click:50,29;wait:800ms;shot:shots/fe/opt_graphics.bmp;\
key:ctrl+Tab;wait:300ms;shot:shots/fe/opt_sound.bmp;\
key:ctrl+Tab;wait:300ms;shot:shots/fe/opt_keyboard.bmp;\
key:ctrl+Tab;wait:300ms;shot:shots/fe/opt_gamepad.bmp;\
key:ctrl+Tab;wait:300ms;shot:shots/fe/opt_program.bmp;\
key:ctrl+Tab;wait:300ms;shot:shots/fe/opt_mode.bmp;\
key:Escape;wait:300ms;\
key:alt+H;wait:200ms;key:A;wait:500ms;shot:shots/fe/about.bmp;\
key:Escape;wait:300ms;\
quit"

rm -f shots/fe/*.bmp
log=fe-logs/main.log
timeout 300 ./clonk4 >"$log" 2>&1
code=$?

fail=0
if [ $code -ge 128 ] || [ $code -eq 124 ]; then
	echo "FAIL: clonk4 crashed or hung (exit $code) (see $BUILD/$log)"
	fail=1
fi
if grep -qE 'runtime error|ERROR: AddressSanitizer' "$log"; then
	echo "FAIL: sanitizer report (see $BUILD/$log)"
	fail=1
fi
for shot in $SHOTS; do
	file="shots/fe/$shot.bmp"
	if [ ! -f "$file" ]; then
		echo "FAIL: no screenshot $shot"
		fail=1
		continue
	fi
	# A picture has more than a handful of colours
	colours=$(python3 -I -c '
import struct, sys
d = open(sys.argv[1], "rb").read()
off, = struct.unpack_from("<I", d, 10)
w, h = struct.unpack_from("<ii", d, 18)
bpp, = struct.unpack_from("<H", d, 28)
step = bpp // 8
pitch = (w * step + 3) & ~3
cols = set()
for y in range(0, abs(h), 4):
    row = d[off + y * pitch: off + y * pitch + w * step]
    for x in range(0, len(row), step * 4):
        cols.add(row[x:x + step])
print(len(cols))
' "$file" 2>/dev/null)
	if [ -z "$colours" ] || [ "$colours" -lt 8 ]; then
		echo "FAIL: screenshot $shot is blank ($colours colours)"
		fail=1
	else
		echo "ok   $shot ($colours colours)"
	fi
done

if [ $fail -ne 0 ]; then
	echo "frontend test FAILED (log: $BUILD/$log, shots: $BUILD/shots/fe/)"
	exit 1
fi
echo "frontend test passed (shots: $BUILD/shots/fe/)"
exit 0
