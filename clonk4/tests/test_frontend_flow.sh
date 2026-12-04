#!/bin/sh
# Plays the frontend's main flows headless, with the engine, and checks the
# results:
#
#   tests/test_frontend_flow.sh [build dir]
#
#   build dir  default build (cmake --build <dir> --target clonk4)
#
# The frontend (clonk4) runs under SDL's dummy drivers with the test harness
# (CLONK4FE_TEST_SCRIPT, docs/frontend/AFX.md "Test harness"). It starts the
# engine (clonk4-engine) as 1998's frontend did; the engine inherits the
# environment, so CLONK4_MAX_FRAMES limits its rounds.
#
# Test data, made fresh in <build dir>/fe-flow/ (never in original/):
#   players/  copies of Joki.c4p and Twonky.c4p (PlayerPath). Joki is at the
#             last named rank (12) with a score just below rank 13, Twonky has
#             a score for rank 1, so a round promotes both: Joki to a rank
#             without a name (the rank name dialog), Twonky to "Beginner".
#   rounds/   (RoundPath) Easy.c4f and Demos.c4f, and two scenarios made from
#             Easy.c4f's Goldmine: "Quick test" (its cooperative goal "remove
#             all ZZZZ" is met at once, so the round ends at the engine's
#             first game over check, frame 255) and "Broken test" (it needs
#             engine 4.0.8 exactly, so the engine refuses it and exits 0).
#
# The runs:
#   flow     roster (participation, a new player with the player sheet and
#            its crew page, delete), round selection (the Easy Worlds book,
#            the Quick test round with its description), Start: the engine
#            plays the round, exits with 2, the round evaluation, the rank
#            name and the promotion dialogs. Then the player files must show
#            the round and the promotions.
#   error    Broken test: the engine fails, the error dialog shows Clonk4.log.
#   options  Quick test, Round Options with every page in Pro mode, Start
#            (the edited round ~EditRound.c4s), evaluation; then Save writes
#            a scenario into RoundPath.
#   demos    the intro dialog's Melee demo (/replay), then a demo from the
#            Demos book (/Replay).
#
# Screenshots go to <build dir>/shots/fe-flow/, logs to <build dir>/fe-logs/.

cd "$(dirname "$0")/.."
BUILD=${1:-build}

if [ ! -x "$BUILD/clonk4" ] || [ ! -x "$BUILD/clonk4-engine" ]; then
	echo "clonk4 or clonk4-engine not found in $BUILD (cmake --build $BUILD)" >&2
	exit 2
fi
cd "$BUILD"
SHOTS=shots/fe-flow
DATA=fe-flow
rm -rf "$DATA" "$SHOTS"
mkdir -p "$DATA/players" "$DATA/rounds" "$DATA/tmp" "$SHOTS" fe-logs

export SDL_VIDEODRIVER=dummy
export SDL_AUDIODRIVER=dummy
export CLONK4FE_TEST_TIMEOUT=${CLONK4FE_TEST_TIMEOUT:-150}
export CLONK4_MAX_FRAMES=1000
export ASAN_OPTIONS=${ASAN_OPTIONS:-detect_leaks=0}
export UBSAN_OPTIONS=${UBSAN_OPTIONS:-print_stacktrace=1}

fail=0
failed() { echo "FAIL: $*"; fail=1; }

#------------------------------------------------------------------ test data

# A field of a binary core: dump.sh <file.c4b> <field>
core_field() { ./c4dump "$1" | sed -n "s/^$2 = //p"; }

# Players: Joki (rank 12 "General", score 9360 of 9374 for rank 13) and
# Twonky (score 250 of 200 for rank 1). C4PlayerInfoCore: Rank +0x8c,
# RankName +0x90, Score +0xb0.
for plr in Joki Twonky; do
	rm -rf "$DATA/tmp/$plr"
	./c4group "$plr.c4p" -x "$DATA/tmp/$plr" >/dev/null || failed "cannot extract $plr.c4p"
done
python3 -I - "$DATA/tmp" <<'EOF' || failed "cannot patch the players"
import struct, sys
def patch(path, rank, rankname, score):
    d = bytearray(open(path, 'rb').read())
    struct.pack_into('<i', d, 0x8c, rank)
    d[0x90:0x90 + len(rankname) + 1] = rankname.encode() + b'\0'
    struct.pack_into('<i', d, 0xb0, score)
    open(path, 'wb').write(d)
patch(sys.argv[1] + '/Joki/C4Player.c4b', 12, 'General', 9360)
patch(sys.argv[1] + '/Twonky/C4Player.c4b', 0, 'Novice', 250)
EOF
for plr in Joki Twonky; do
	(cd "$DATA/tmp/$plr" && ../../../c4group "../../players/$plr.c4p" -n -a '*' >/dev/null) || failed "cannot pack $plr.c4p"
done

# Rounds: Easy.c4f, Demos.c4f, and the two test scenarios from Goldmine
cp Easy.c4f Demos.c4f "$DATA/rounds/"
rm -rf "$DATA/tmp/Easy" "$DATA/tmp/Goldmine"
./c4group Easy.c4f -x "$DATA/tmp/Easy" >/dev/null &&
./c4group "$DATA/tmp/Easy/Goldmine.c4s" -x "$DATA/tmp/Goldmine" >/dev/null || failed "cannot extract Goldmine.c4s"
# C4Scenario: Game (+0x31c) ClearObjects (+0x1cc) id[0], ClearMaterial
# (+0x2bc) name 0; Head C4XVerMode (+0x260), C4XVer1..3
python3 -I - "$DATA/tmp/Goldmine/C4Scenario.c4b" "$DATA/tmp" <<'EOF' || failed "cannot make the test scenarios"
import os, shutil, struct, sys
src, tmp = sys.argv[1], sys.argv[2]
core = bytearray(open(src, 'rb').read())
for name, title in (('Quick', 'Quick test'), ('Broken', 'Broken test')):
    d = bytearray(core)
    if name == 'Quick':
        d[0x31c + 0x1cc:0x31c + 0x1cc + 4] = b'ZZZZ'
        d[0x31c + 0x2bc:0x31c + 0x2bc + 0x1f] = bytes(0x1f)
    else:
        struct.pack_into('<iiii', d, 0x260, 1, 4, 0, 8)
    out = tmp + '/' + name
    shutil.copytree(os.path.dirname(src), out)
    open(out + '/C4Scenario.c4b', 'wb').write(d)
    open(out + '/Title.txt', 'wb').write(b'DE:%s\r\nUS:%s\r\n' % (title.encode(), title.encode()))
EOF
for scn in Quick Broken; do
	(cd "$DATA/tmp/$scn" && ../../../c4group "../../rounds/$scn.c4s" -n -a '*' >/dev/null) || failed "cannot pack $scn.c4s"
done

#------------------------------------------------------------------ the runs

# run <name> <script> [user mode] [intro]: runs the frontend with a fresh
# configuration; the log is fe-logs/flow-<name>.log
run() {
	name=$1
	cfg="$PWD/$DATA/cfg-$name"
	mkdir -p "$cfg"
	cat > "$cfg/preset.ini" <<EOT
; Clonk 4 settings for the frontend flow test

[Software\\RedWolf Design\\Clonk 4\\General]
"UserName"="Freeware Player"
"RegCode"="3212739588"
"Language"="US"
"PlayerPath"="$DATA\\\\players\\\\"
"RoundPath"="$DATA\\\\rounds\\\\"
"UserMode"=dword:0000000${3:-0}

[Software\\RedWolf Design\\Clonk 4\\ShowDlgs]
"IntroDlg"=dword:0000000${4:-0}
"SplashDlg"=dword:00000000
EOT
	log=fe-logs/flow-$name.log
	CLONK4_CONFIG_DIR="$cfg" CLONK4FE_CONFIG="$cfg/preset.ini" CLONK4FE_TEST_SCRIPT="$2" \
		timeout 300 ./clonk4 >"$log" 2>&1
	code=$?
	if [ $code -ne 0 ]; then
		failed "$name: clonk4 exited with $code (see $BUILD/$log)"
	fi
	if grep -qE 'runtime error|ERROR: AddressSanitizer' "$log"; then
		failed "$name: sanitizer report (see $BUILD/$log)"
	fi
}

# Coordinates are SDL window pixels: the menu bar at the top (19 pixels),
# the main dialog below it. Main buttons: Previous 64,404, Next 184,404,
# Save 430,404, Start 550,404. Roster buttons: Participation 552,267,
# New 552,298, Delete 552,331, Properties 552,363. Rounds tree rows are
# 17 pixels apart from 68: Demos, Easy Worlds, Broken test, Quick test,
# and with the Easy Worlds book open its six rounds after Easy Worlds.
S=$SHOTS
run flow "\
wait:800ms;shot:$S/01_roster.bmp;\
click:60,88;click:552,267;wait:300ms;\
click:552,298;wait:1000ms;text:Tester;wait:200ms;shot:$S/02_new_player.bmp;\
key:ctrl+Tab;wait:500ms;shot:$S/03_crew.bmp;\
click:372,387;wait:800ms;shot:$S/04_roster_new.bmp;\
click:552,331;wait:800ms;shot:$S/05_delete.bmp;key:Return;wait:800ms;\
click:184,404;wait:800ms;\
dblclick:70,85;wait:500ms;shot:$S/06_rounds_book.bmp;\
click:80,221;wait:800ms;shot:$S/07_round.bmp;\
click:550,404;wait:3000ms;shot:$S/08_evaluation.bmp;\
key:Return;wait:800ms;shot:$S/09_rank_name.bmp;\
text:Supreme;key:Return;wait:800ms;shot:$S/10_promotion.bmp;\
key:Return;wait:800ms;shot:$S/11_promotion2.bmp;\
key:Return;wait:800ms;\
click:64,404;wait:800ms;shot:$S/12_roster_after.bmp;\
quit"

# Results of the flow run
log=fe-logs/flow-flow.log
grep -q 'CreateProcess: .*Clonk.c4x ".*fe-flow\\rounds\\Quick.c4s" ".*\\Joki.c4p" ".*\\Twonky.c4p"' "$log" ||
	failed "flow: the engine command line is not 'Clonk.c4x \"...Quick.c4s\" \"...Joki.c4p\" \"...Twonky.c4p\"' (see $BUILD/$log)"
grep -q 'CreateProcess: .* exited with 2' "$log" || failed "flow: the engine did not exit with 2"
[ -e "$DATA/players/Tester.c4p" ] && failed "flow: the new player Tester.c4p was not deleted"
for plr in Joki Twonky; do
	rm -rf "$DATA/tmp/out-$plr"
	./c4group "$DATA/players/$plr.c4p" -x "$DATA/tmp/out-$plr" >/dev/null
	rounds=$(core_field "$DATA/tmp/out-$plr/C4Player.c4b" Rounds)
	title=$(core_field "$DATA/tmp/out-$plr/C4Player.c4b" LastRound.Title)
	rank=$(core_field "$DATA/tmp/out-$plr/C4Player.c4b" Rank)
	rankname=$(core_field "$DATA/tmp/out-$plr/C4Player.c4b" RankName)
	echo "     $plr: rounds $rounds, last round '$title', rank $rank '$rankname'"
	[ "$rounds" = 1 ] || failed "flow: $plr has $rounds rounds, not 1"
	[ "$title" = "Quick test" ] || failed "flow: $plr's last round is '$title'"
done
[ "$(core_field "$DATA/tmp/out-Joki/C4Player.c4b" RankName)" = Supreme ] || failed "flow: Joki's new rank is not 'Supreme'"
[ "$(core_field "$DATA/tmp/out-Twonky/C4Player.c4b" RankName)" = Beginner ] || failed "flow: Twonky's new rank is not 'Beginner'"

# The engine refuses Broken test: the error dialog with Clonk4.log
run error "\
wait:800ms;click:184,404;wait:800ms;\
click:80,102;wait:800ms;click:550,404;wait:3000ms;shot:$S/30_error.bmp;\
key:Escape;wait:500ms;quit"
log=fe-logs/flow-error.log
grep -q 'CreateProcess: .* exited with 0' "$log" || failed "error: the engine did not fail (exit 0) on Broken test"

# Round options in Pro mode: the tabs are Game 30, Landscape 80,
# Equipment 133, Environment 190, Weather 250, Disasters 300, Pro 345
run options "\
wait:800ms;click:184,404;wait:800ms;\
click:80,119;wait:800ms;click:184,404;wait:1500ms;shot:$S/20_opt_game.bmp;\
click:80,41;wait:800ms;shot:$S/21_opt_landscape.bmp;\
click:133,41;wait:500ms;shot:$S/22_opt_equipment.bmp;\
click:190,41;wait:500ms;shot:$S/23_opt_environment.bmp;\
click:250,41;wait:500ms;shot:$S/24_opt_weather.bmp;\
click:300,41;wait:500ms;shot:$S/25_opt_disasters.bmp;\
click:345,41;wait:500ms;shot:$S/26_opt_pro.bmp;\
click:30,41;wait:500ms;\
click:550,404;wait:3000ms;shot:$S/27_opt_evaluation.bmp;key:Return;wait:800ms;\
click:430,404;wait:1000ms;shot:$S/28_opt_save.bmp;\
click:300,296;key:Home;key:shift+End;text:Saved.c4s;key:Return;wait:1500ms;\
shot:$S/29_opt_saved.bmp;quit" 2
log=fe-logs/flow-options.log
grep -q 'CreateProcess: .*Clonk.c4x "".*~EditRound.c4s"' "$log" ||
	failed "options: the engine did not get ~EditRound.c4s (see $BUILD/$log)"
grep -q 'CreateProcess: .* exited with 2' "$log" || failed "options: the engine did not exit with 2"
[ -e "$DATA/rounds/Saved.c4s" ] || failed "options: Save wrote no Saved.c4s into $DATA/rounds"

# Demos: the intro's Melee demo, then Settlement from the Demos book
run demos "\
wait:800ms;shot:$S/40_intro.bmp;click:80,343;wait:2000ms;\
click:435,383;wait:1000ms;\
click:184,404;wait:800ms;dblclick:60,68;wait:500ms;click:90,85;wait:800ms;\
shot:$S/41_demos.bmp;click:550,404;wait:2000ms;shot:$S/42_after_demo.bmp;\
quit" 0 1
log=fe-logs/flow-demos.log
grep -qi 'CreateProcess: .*Clonk.c4x /replay ".*melee.c4s"' "$log" || failed "demos: the intro did not start the Melee demo"
grep -q 'CreateProcess: .*Demos.c4f\\Settle.c4s" .*"/Replay"' "$log" || failed "demos: the Demos book did not replay Settle.c4s"
[ "$(grep -c 'exited with 2' "$log")" = 2 ] || failed "demos: not both replays ended with exit code 2"

#------------------------------------------------------------------ screenshots

for file in "$SHOTS"/*.bmp; do
	[ -f "$file" ] || { failed "no screenshots"; break; }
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
		failed "screenshot $file is blank ($colours colours)"
	fi
done
count=$(ls "$SHOTS"/*.bmp 2>/dev/null | wc -l | tr -d ' ')
[ "$count" -ge 26 ] || failed "only $count of 26 screenshots"

if [ $fail -ne 0 ]; then
	echo "frontend flow test FAILED (logs: $BUILD/fe-logs/flow-*.log, shots: $BUILD/$SHOTS/)"
	exit 1
fi
echo "frontend flow test passed ($count screenshots in $BUILD/$SHOTS/)"
exit 0
