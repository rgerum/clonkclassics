#!/usr/bin/env bash
# Packs a built game into a folder and a zip for download:
#   tools/package.sh <game> <build dir> <os> <name>
# <os> is linux, macos or windows. Makes <name>/ and <name>.zip in the
# current directory. The folder holds the executables, the game data the
# build copied next to them, the game's README and, on macOS and Windows,
# the libraries they need (on Linux, SDL2 comes from the system).
set -euo pipefail

game=$1 build=$2 os=$3 name=$4
root=$(cd "$(dirname "$0")/.." && pwd)

rm -rf "$name" "$name.zip"
mkdir "$name"

# Everything the build put at the top of the build directory, except the
# build system's own files
find "$build" -maxdepth 1 -type f \
  ! -name 'CMakeCache.txt' ! -name '*.ninja' ! -name '.ninja_*' \
  ! -name 'cmake_install.cmake' ! -name 'CTestTestfile.cmake' \
  ! -name 'compile_commands.json' ! -name '*.a' ! -name '*.lib' \
  -exec cp {} "$name"/ \;
cp "$root/$game/README.md" "$name/README.md"
[ -f "$root/$game/LICENSE" ] && cp "$root/$game/LICENSE" "$name/LICENSE"

is_program() {
  case $os in
    windows) [[ $1 == *.exe ]] ;;
    *) [ -x "$1" ] && file -b "$1" | grep -qE 'executable|Mach-O|ELF' ;;
  esac
}

case $os in
  windows)
    # The DLLs from the MSYS2 environment the programs load (SDL2, zlib,
    # the GCC runtime)
    for exe in "$name"/*.exe; do
      ldd "$exe" | awk '{print $3}' | grep -iE '^/(ucrt64|mingw64|clang64)/' || true
    done | sort -u | while read -r dll; do cp "$dll" "$name"/; done
    ;;
  macos)
    # SDL2.framework next to the programs; they find it through their rpath
    fw=$(find "$build" -maxdepth 3 -name CMakeCache.txt -exec grep -h '^SDL2_DIR' {} \; | head -1 | sed 's/^[^=]*=//; s#/Resources/CMake/*$##')
    mkdir -p "$name/Frameworks"
    cp -R "$fw" "$name/Frameworks/"
    for f in "$name"/*; do
      [ -f "$f" ] && is_program "$f" || continue
      for rp in $(otool -l "$f" | awk '/LC_RPATH/{getline; getline; print $2}' | sort -u); do
        install_name_tool -delete_rpath "$rp" "$f"
      done
      install_name_tool -add_rpath @executable_path/Frameworks "$f"
      codesign --force --sign - "$f"
    done
    ;;
esac

zip -qry "$name.zip" "$name"
echo "Packed $name.zip:"
ls "$name"
