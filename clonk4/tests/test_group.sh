#!/bin/sh
# Checks the reconstructed C4Group against tools/c4group.py on the original
# data:
#  1. Explodes every .c4g/.c4f/.c4p in original/ with c4group -e and with
#     c4group.py, and compares the trees byte for byte.
#  2. Extracts Objects.c4g flat with c4group -x (4.07's ExtractEntry, which
#     writes child groups as compressed group files) and checks every file
#     against the exploded tree.
#  3. Packs the flat extraction into a new group with c4group -n -a,
#     explodes it again with both tools and compares with the original.
#  4. Deletes an entry from the new group and checks the entry count.
#
# Usage: tests/test_group.sh [c4group-binary] [scratch-dir]
# Defaults: build/c4group and a fresh temporary directory.

set -eu

ROOT=$(cd "$(dirname "$0")/.." && pwd)
C4GROUP=${1:-$ROOT/build/c4group}
WORK=${2:-$(mktemp -d)}
PY="python3 -I $ROOT/tools/c4group.py"
ORIG=$ROOT/original

[ -x "$C4GROUP" ] || { echo "missing $C4GROUP (build the c4group target)"; exit 2; }
rm -rf "$WORK/ours" "$WORK/py" "$WORK/flat" "$WORK/repack"
mkdir -p "$WORK/ours" "$WORK/py" "$WORK/flat" "$WORK/repack"

fail=0
pass() { echo "ok   $1"; }
bad() { echo "FAIL $1"; fail=1; }

# 1. Explode every group
for f in "$ORIG"/*.c4g "$ORIG"/*.c4f "$ORIG"/*.c4p; do
  name=$(basename "$f")
  if ! "$C4GROUP" "$f" -e "$WORK/ours/$name" >/dev/null; then bad "explode $name"; continue; fi
  $PY "$f" "$WORK/py/$name" >/dev/null
  if diff -r "$WORK/ours/$name" "$WORK/py/$name" >/dev/null; then
    pass "explode $name ($(find "$WORK/ours/$name" -type f | wc -l | tr -d ' ') files)"
  else
    bad "explode $name"; diff -rq "$WORK/ours/$name" "$WORK/py/$name" | head -5
  fi
done

# 2. Flat extraction of a group with child groups
G=Objects.c4g
"$C4GROUP" "$ORIG/$G" -x "$WORK/flat/$G" >/dev/null || bad "extract $G"
flatok=1
for f in "$WORK/flat/$G"/*; do
  e=$(basename "$f")
  if [ -d "$WORK/py/$G/$e" ]; then
    # Child group: a compressed group file with the same contents
    rm -rf "$WORK/flatchild"
    $PY "$f" "$WORK/flatchild" >/dev/null || { flatok=0; echo "  $e is no group"; continue; }
    diff -r "$WORK/flatchild" "$WORK/py/$G/$e" >/dev/null || { flatok=0; echo "  $e differs"; }
  else
    cmp -s "$f" "$WORK/py/$G/$e" || { flatok=0; echo "  $e differs"; }
  fi
done
n_flat=$(ls "$WORK/flat/$G" | wc -l | tr -d ' ')
n_orig=$(ls "$WORK/py/$G" | wc -l | tr -d ' ')
[ "$n_flat" = "$n_orig" ] || { flatok=0; echo "  $n_flat entries, expected $n_orig"; }
[ $flatok = 1 ] && pass "extract $G flat ($n_flat entries)" || bad "extract $G flat"

# 3. Repack the flat extraction and re-extract it
NEW="$WORK/repack/$G"
rm -f "$NEW"
if "$C4GROUP" "$NEW" -n -a "$WORK/flat/$G/*.*" >/dev/null; then
  $PY "$NEW" "$WORK/repack/py" > "$WORK/repack/list.txt"
  "$C4GROUP" "$NEW" -e "$WORK/repack/ours" >/dev/null || bad "explode repacked $G"
  if diff -r "$WORK/repack/py" "$WORK/py/$G" >/dev/null \
     && diff -r "$WORK/repack/ours" "$WORK/py/$G" >/dev/null; then
    pass "repack $G ($(head -1 "$WORK/repack/list.txt"))"
  else
    bad "repack $G"; diff -rq "$WORK/repack/py" "$WORK/py/$G" | head -5
  fi
  head -1 "$WORK/repack/list.txt" | grep -q 'version 1.1, maker "Unknown"' \
    || bad "repacked header: $(head -1 "$WORK/repack/list.txt")"
else
  bad "repack $G"
fi

# 4. Delete an entry
before=$("$C4GROUP" "$NEW" -l | tail -1 | cut -d' ' -f1)
"$C4GROUP" "$NEW" -d "Bush1.c4d" >/dev/null || bad "delete"
after=$("$C4GROUP" "$NEW" -l | tail -1 | cut -d' ' -f1)
if [ "$after" = $((before - 1)) ] && ! "$C4GROUP" "$NEW" -l | grep -q '^Bush1.c4d '; then
  pass "delete Bush1.c4d ($before -> $after entries)"
else
  bad "delete Bush1.c4d ($before -> $after entries)"
fi

[ $fail = 0 ] && echo "all group tests passed" || echo "group tests FAILED"
exit $fail
