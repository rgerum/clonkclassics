#!/bin/sh
# Runs Ghidra headless on the original binaries, applies names/<binary>.tsv
# and exports the decompiled C to decomp/<binary>/ (not committed).
#   tools/decompile.sh            full import + analysis of both binaries
#   tools/decompile.sh -r [BIN]   refresh: reapply names and re-export only
# Needs: brew install ghidra openjdk@21
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
GHIDRA=${GHIDRA:-$(ls -d /opt/homebrew/Cellar/ghidra/*/libexec | tail -1)}
export JAVA_HOME=${JAVA_HOME:-/opt/homebrew/opt/openjdk@21}
OUT="$ROOT/decomp"
REFRESH=
if [ "$1" = "-r" ]; then REFRESH=1; shift; fi
mkdir -p "$OUT/project"
for BIN in ${@:-Clonk.c4x Clonk4.exe}; do
	rm -rf "$OUT/$BIN/functions"
	if [ -n "$REFRESH" ]; then
		"$GHIDRA/support/analyzeHeadless" "$OUT/project" clonk4 -process "$BIN" -noanalysis \
			-scriptPath "$ROOT/tools/ghidra" -preScript ApplyNames.java "$ROOT/names" \
			-postScript ExportDecomp.java "$OUT" > "$OUT/$BIN.log" 2>&1
	else
		"$GHIDRA/support/analyzeHeadless" "$OUT/project" clonk4 \
			-import "$ROOT/original/$BIN" -overwrite \
			-scriptPath "$ROOT/tools/ghidra" -postScript ApplyNames.java "$ROOT/names" \
			-postScript ExportDecomp.java "$OUT" > "$OUT/$BIN.log" 2>&1
	fi
	grep -E 'Applied|No function|ERROR' "$OUT/$BIN.log" || true
done
# Map decompiled functions to their Clonk Planet 4.65 counterparts.
python3 -I "$ROOT/tools/match_planet.py" "$OUT/Clonk.c4x/index.tsv" "$ROOT/reference/planet465" > "$OUT/c4x_planet_map.tsv" || true
python3 -I "$ROOT/tools/match_planet.py" "$OUT/Clonk4.exe/index.tsv" "$ROOT/reference/planet465" > "$OUT/exe_planet_map.tsv" || true
