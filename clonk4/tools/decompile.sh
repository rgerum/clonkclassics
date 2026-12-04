#!/bin/sh
# Runs Ghidra headless on the original binaries and exports the decompiled C
# to decomp/<binary>/ (not committed; regenerate with this script).
# Needs: brew install ghidra openjdk@21
set -e
ROOT=$(cd "$(dirname "$0")/.." && pwd)
GHIDRA=${GHIDRA:-$(ls -d /opt/homebrew/Cellar/ghidra/*/libexec | tail -1)}
export JAVA_HOME=${JAVA_HOME:-/opt/homebrew/opt/openjdk@21}
OUT="$ROOT/decomp"
mkdir -p "$OUT/project"
for BIN in ${@:-Clonk.c4x Clonk4.exe}; do
	"$GHIDRA/support/analyzeHeadless" "$OUT/project" clonk4 \
		-import "$ROOT/original/$BIN" -overwrite \
		-scriptPath "$ROOT/tools/ghidra" -postScript ExportDecomp.java "$OUT"
done
# Map decompiled functions to their Clonk Planet 4.65 counterparts.
python3 -I "$ROOT/tools/match_planet.py" "$OUT/Clonk.c4x/index.tsv" "$ROOT/reference/planet465" > "$OUT/c4x_planet_map.tsv" || true
python3 -I "$ROOT/tools/match_planet.py" "$OUT/Clonk4.exe/index.tsv" "$ROOT/reference/planet465" > "$OUT/exe_planet_map.tsv" || true
