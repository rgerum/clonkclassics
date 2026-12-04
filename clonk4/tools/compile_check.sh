#!/bin/sh
# Compiles the given source files with the project's flags, without linking.
# Lets one work package check its files while other packages are unfinished.
#   tools/compile_check.sh src/engine/C4Landscape.cpp src/engine/C4Map.cpp
ROOT=$(cd "$(dirname "$0")/.." && pwd)
OUT=${COMPILE_CHECK_OUT:-$(mktemp -d)}
SDL=$(sdl2-config --cflags 2>/dev/null || echo -I/opt/homebrew/include/SDL2)
FAIL=0
for f in "$@"; do
	c++ -std=c++17 -c -o "$OUT/$(basename "$f").o" \
		-fsigned-char -fno-strict-aliasing -fwrapv -Wall \
		-Wno-write-strings -Wno-writable-strings -Wno-unknown-warning-option \
		-Wno-parentheses -Wno-dangling-else -Wno-char-subscripts \
		-Wno-format-security -Wno-deprecated-declarations \
		-I"$ROOT/src/platform" -I"$ROOT/src/standard" -I"$ROOT/src/engine" $SDL \
		-I/opt/homebrew/include "$f" || FAIL=1
done
exit $FAIL
