#!/bin/sh
# Runs every scenario of the original release headless for a number of
# frames and checks that it gets there without crashing.
#
#   tests/test_scenarios.sh [build dir] [frames] [folders...]
#
#   build dir  default build (use build-asan for the address sanitizer)
#   frames     default 1000
#   folders    default Missions Easy Tutorial Worlds Maps Demos
#
# Each scenario runs with Joki.c4p (and Twonky.c4p for the melees: Melee, Lake, Castle) under
# SDL's dummy video and audio drivers, as fast as it can, with the test
# harness's frame limit (CLONK4_MAX_FRAMES). A run passes when the engine
# reports that it reached the frame limit or a game over message, exits
# with code 2 (4.07's "round ended normally", which the frontend expects), and the sanitizers (if any) report nothing. The last picture of
# each run is saved in <build dir>/shots/scn/, the log in
# <build dir>/scn-logs/.
#
# The demos (Demos.c4f) are replayed with /Replay. Their record scripts end
# with GameOver() at the recorded frame (Settle 3229, Melee 2805, Rattle
# 3046, Pearls 765), so a replay should end there.

cd "$(dirname "$0")/.."
BUILD=${1:-build}
FRAMES=${2:-1000}
shift 2 2>/dev/null
FOLDERS=${*:-Missions Easy Tutorial Worlds Maps Demos}

if [ ! -x "$BUILD/clonk4-engine" ]; then
	echo "clonk4-engine not found in $BUILD (cmake --build $BUILD)" >&2
	exit 2
fi
cd "$BUILD"
mkdir -p cfg shots/scn scn-logs

export CLONK4_CONFIG_DIR="$PWD/cfg"
export CLONK4_LOG_STDOUT=1
export SDL_VIDEODRIVER=dummy
export SDL_AUDIODRIVER=dummy
export CLONK4_MAX_FRAMES="$FRAMES"
export ASAN_OPTIONS=${ASAN_OPTIONS:-detect_leaks=0}
export UBSAN_OPTIONS=${UBSAN_OPTIONS:-print_stacktrace=1}

pass=0; fail=0; failed=""
for folder in $FOLDERS; do
	for scn in $(./c4group "$folder.c4f" -l '*.c4s' 2>/dev/null | awk '/\.c4s/ {print $1}'); do
		name="${folder}_${scn%.c4s}"
		players="Joki.c4p"
		# The melees (Game.Mode 1) end at once with only one player
		case "$folder/$scn" in Easy/Melee.c4s|Easy/Lake.c4s|Easy/Castle.c4s) players="Joki.c4p Twonky.c4p" ;; esac
		# The demos bring their players
		frames=$FRAMES
		if [ "$folder" = Demos ]; then players="/Replay"; frames=100000; fi
		log="scn-logs/$name.log"
		CLONK4_FINAL_SHOT="shots/scn/$name.bmp" CLONK4_MAX_FRAMES=$frames \
			timeout 600 ./clonk4-engine "$folder.c4f\\$scn" $players >"$log" 2>&1
		code=$?
		result=$(grep -E '^\[test\] (quit|game over) at frame' "$log" | head -1)
		if [ $code -eq 2 ] && [ -n "$result" ] && ! grep -qE 'runtime error|ERROR: AddressSanitizer' "$log"; then
			pass=$((pass+1))
			printf '%-28s ok   %s\n' "$name" "${result#\[test\] }"
		else
			fail=$((fail+1)); failed="$failed $name"
			printf '%-28s FAIL exit %s %s\n' "$name" "$code" "$(grep -E 'runtime error|ERROR: Addr|^[A-Z].*(not|nicht|error|Error)' "$log" | head -1)"
		fi
	done
done
echo "$pass passed, $fail failed${failed:+:$failed}"
[ $fail -eq 0 ]
