#!/usr/bin/env bash
# Compiles C/C++ sources with the original compiler settings and compares every function with a known address
# (func_XXXXXXXX, or a name from config/symbol_addrs.txt) with retail.
# Runs on Linux / WSL. usage: bash tools/build.sh [source dir, default src]
#   EE_GCC_DIR  the EE GCC 3.2 installation (bin/, ee/bin/, lib/gcc-lib/ee/<version>/); default ~/ee-toolchains/x040921
#   CFLAGS      default: -Os -G0 (see docs/build/toolchain.md); a folder may override it with a build.flags file
#   VERSION     the game version to compare with: SCUS_975.01 (NTSC-U, default) or SCES_536.42 (PAL). Another version
#               than NTSC-U keeps its results in build/<version>/ and is compiled with -DVERSION_<id> (SCES_536.42:
#               VERSION_SCES_53642). A file that does not mention VERSION_ compiles to the same object for every
#               version, so its NTSC-U object (build/obj, if newer than the source) is compared instead of compiling.
set -u
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BASE_VERSION="SCUS_975.01"
export VERSION="${VERSION:-$BASE_VERSION}"
if [ "$VERSION" = "$BASE_VERSION" ]; then OUT="$ROOT/build"; DEFINE=""; else OUT="$ROOT/build/$VERSION"; DEFINE="-DVERSION_$(printf '%s' "$VERSION" | tr -d '.')"; fi
SRC="${1:-$ROOT/src}"
CC_DIR="${EE_GCC_DIR:-$HOME/ee-toolchains/x040921}"
LIB_DIR="$(ls -d "$CC_DIR"/lib/gcc-lib/ee/*/ 2>/dev/null | head -1)"
FLAGS="${CFLAGS:--Os -G0}"
[ -x "$CC_DIR/bin/ee-gcc" ] || { echo "compiler not found: $CC_DIR (set EE_GCC_DIR)"; exit 2; }
python3 "$ROOT/tools/check_baserom.py" || exit 2
mkdir -p "$OUT/obj"
# The 32-bit compiler cannot stat files on Windows drives under WSL ("Value too large for defined data type"), so
# sources and headers are staged in a Linux temporary directory first.
STAGE="$(mktemp -d)"; trap 'rm -rf "$STAGE"' EXIT
cp -r "$ROOT/include" "$STAGE/include"
status=0; count=0
: > "$OUT/matched.txt"   # functions reported OK, for tools/progress.py
while IFS= read -r -d '' file; do
  obj="$OUT/obj/$(basename "${file%.*}").o"
  dir="$(dirname "$file")"
  # Files listed in a folder's build.skip are only included by other files (e.g. expat's xmltok_impl.c).
  if [ -f "$dir/build.skip" ] && tr -d '\r' < "$dir/build.skip" | grep -qx "$(basename "$file")"; then continue; fi
  # A folder can set its own flags in build.flags (e.g. src/lib/zlib-1.2.1 was built with -O2 by the original
  # developers); a folder with its own headers is staged as a whole so "local.h" includes work.
  flags="$FLAGS"; [ -f "$dir/build.flags" ] && flags="$(tr -d '\r\n' < "$dir/build.flags")"
  # {include} in build.flags stands for the staged include/ folder (src/lib/newlib-2002-04: -I{include}/newlib).
  flags="${flags//\{include\}/$STAGE/include}"
  # A folder can also name the compiler build in build.compiler (e.g. x030926 for the libraries), looked up next to
  # EE_GCC_DIR (both builds sit side by side in ~/ee-toolchains).
  cc="$CC_DIR"; lib="$LIB_DIR"
  if [ -f "$dir/build.compiler" ]; then
    cc="$(dirname "$CC_DIR")/$(tr -d '\r\n' < "$dir/build.compiler")"
    lib="$(ls -d "$cc"/lib/gcc-lib/ee/*/ 2>/dev/null | head -1)"
    [ -x "$cc/bin/ee-gcc" ] || { echo "compiler not found: $cc (named in $dir/build.compiler)"; status=1; continue; }
  fi
  assembler_bin="$cc/ee/bin"
  if [ -f "$dir/build.assembler" ]; then
    assembler_bin="$(dirname "$CC_DIR")/$(tr -d '\r\n' < "$dir/build.assembler")/ee/bin"
    [ -x "$assembler_bin/as" ] || { echo "assembler not found: $assembler_bin/as (named in $dir/build.assembler)" >&2; status=1; continue; }
  fi
  shared="$ROOT/build/obj/$(basename "${file%.*}").o"
  if [ -n "$DEFINE" ] && [ "$shared" -nt "$file" ] && ! grep -q 'VERSION_' "$file"; then
    cp "$shared" "$obj"
    report="$(python3 "$ROOT/tools/compare_obj.py" "$obj")" || status=1
    echo "$report"
    echo "$report" | sed -n 's/^\([A-Za-z_][A-Za-z0-9_]*\): .*: OK (matches)$/\1/p' >> "$OUT/matched.txt"
    count=$((count + 1)); continue
  fi
  if ls "$dir"/*.h >/dev/null 2>&1; then
    sdir="$STAGE/d/$(printf '%s' "$dir" | md5sum | cut -c1-12)"
    # *.def: files a header includes, such as GCC's machmode.def (src/lib/libgcc-3.2)
    [ -d "$sdir" ] || { mkdir -p "$sdir"; cp "$dir"/*.h "$dir"/*.c "$sdir/"; cp "$dir"/*.def "$sdir/" 2>/dev/null || true; }
  else
    sdir="$STAGE"
  fi
  staged="$sdir/$(basename "$file")"
  cp "$file" "$staged"
  if ! (cd "$sdir" && "$cc/bin/ee-gcc" -B"$lib" -B"$assembler_bin/" $flags $DEFINE -I"$STAGE/include" -I"$STAGE/include/libc" -I. -c -o "$staged.o" "$staged"); then
    echo "compile failed: $file"; status=1; continue
  fi
  cp "$staged.o" "$obj"
  report="$(python3 "$ROOT/tools/compare_obj.py" "$obj")" || status=1
  echo "$report"
  echo "$report" | sed -n 's/^\([A-Za-z_][A-Za-z0-9_]*\): .*: OK (matches)$/\1/p' >> "$OUT/matched.txt"
  count=$((count + 1))
done < <(find "$SRC" -type f \( -name '*.c' -o -name '*.cpp' \) -print0 | sort -z)
echo "$count file(s) compiled; $([ $status -eq 0 ] && echo 'all functions match' || echo 'some functions differ or failed')"
# The badge file reflects src/ only: test builds of other folders (drafts, permuter output) must not overwrite it.
if [ "$(cd "$SRC" && pwd)" = "$ROOT/src" ]; then
  badge="$ROOT/docs/progress.json"; [ "$VERSION" = "$BASE_VERSION" ] || badge="$ROOT/docs/progress_$VERSION.json"
  python3 "$ROOT/tools/progress.py" --badge "$badge"
else
  python3 "$ROOT/tools/progress.py"
fi
exit $status
