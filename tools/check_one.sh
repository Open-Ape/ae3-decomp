#!/usr/bin/env bash
# Compiles one source file in a private temporary folder and compares it with retail; does not touch build/obj or
# build/matched.txt, so several can run at once (and next to tools/build.sh). Linux / WSL only.
# usage: bash tools/check_one.sh <file.c> [--diff]
#   --diff  also shows each differing function next to the retail code (tools/diff_func.py)
# Uses the folder's build.flags / build.compiler like tools/build.sh. Exit code 0 only if every function matches.
# VERSION selects the game version as in tools/build.sh (default SCUS_975.01).
set -u
export VERSION="${VERSION:-SCUS_975.01}"
DEFINE=""; [ "$VERSION" = "SCUS_975.01" ] || DEFINE="-DVERSION_$(printf '%s' "$VERSION" | tr -d '.')"
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
FILE="$(cd "$(dirname "$1")" && pwd)/$(basename "$1")"; DIFF="${2:-}"
CC_DIR="${EE_GCC_DIR:-$HOME/ee-toolchains/x040921}"
dir="$(dirname "$FILE")"
flags="${CFLAGS:--Os -G0}"; [ -f "$dir/build.flags" ] && flags="$(tr -d '\r\n' < "$dir/build.flags")"
cc="$CC_DIR"; [ -f "$dir/build.compiler" ] && cc="$(dirname "$CC_DIR")/$(tr -d '\r\n' < "$dir/build.compiler")"
lib="$(ls -d "$cc"/lib/gcc-lib/ee/*/ 2>/dev/null | head -1)"
assembler_bin="$cc/ee/bin"
if [ -f "$dir/build.assembler" ]; then
  assembler_bin="$(dirname "$CC_DIR")/$(tr -d '\r\n' < "$dir/build.assembler")/ee/bin"
  [ -x "$assembler_bin/as" ] || { echo "assembler not found: $assembler_bin/as (named in $dir/build.assembler)" >&2; exit 2; }
fi
# The 32-bit compiler cannot stat files on Windows drives under WSL, so everything is staged in /tmp.
STAGE="$(mktemp -d)"; trap 'rm -rf "$STAGE"' EXIT
flags="${flags//\{include\}/$STAGE/include}"   # as in tools/build.sh
cp -r "$ROOT/include" "$STAGE/include"
# As tools/build.sh: a folder with headers is staged with its other sources (some files #include a .c, as libgcc's
# dp_*.c include fp-bit.c) and *.def files (GCC's machmode.def)
if ls "$dir"/*.h >/dev/null 2>&1; then cp "$dir"/*.h "$dir"/*.c "$STAGE/"; cp "$dir"/*.def "$STAGE/" 2>/dev/null || true; fi
cp "$FILE" "$STAGE/"
src="$STAGE/$(basename "$FILE")"
(cd "$STAGE" && "$cc/bin/ee-gcc" -B"$lib" -B"$assembler_bin/" $flags $DEFINE -I"$STAGE/include" -I"$STAGE/include/libc" -I. \
  -c -o "$src.o" "$(basename "$src")") || { echo "compile failed: $1"; exit 1; }
report="$(python3 "$ROOT/tools/compare_obj.py" "$src.o")"; status=$?
echo "$report"
if [ "$DIFF" = "--diff" ]; then
  echo "$report" | sed -n 's/^\([A-Za-z_][A-Za-z0-9_]*\): .*DIFFERS.*/\1/p' | while read -r name; do
    python3 "$ROOT/tools/diff_func.py" "$src.o" "$name"
  done
fi
exit $status
