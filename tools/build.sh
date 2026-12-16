#!/usr/bin/env bash
# Compiles C/C++ sources with the original compiler settings and compares every function with a known address
# (func_XXXXXXXX, or a name from config/symbol_addrs.txt) with retail.
# Runs on Linux / WSL. usage: bash tools/build.sh [source dir, default src]
#   EE_GCC_DIR  the EE GCC 3.2 installation (bin/, ee/bin/, lib/gcc-lib/ee/<version>/); default ~/ee-toolchains/x040921
#   CFLAGS      default: -Os -G0 (see docs/build/toolchain.md); a folder may override it with a build.flags file
#   JOBS        files compiled and compared at the same time; default: half of the processors
#   VERSION     the game version to compare with: SCUS_975.01 (NTSC-U, default) or SCES_536.42 (PAL). Another version
#               than NTSC-U keeps its results in build/<version>/ and is compiled with -DVERSION_<id> (SCES_536.42:
#               VERSION_SCES_53642). A file that does not mention VERSION_ compiles to the same object for every
#               version, so its NTSC-U object (build/obj, if newer than the source) is compared instead of compiling.
set -u

# One file: compile (or take the NTSC-U object) and compare; the report goes to $STAGE/rep/<name>.txt, and a
# <name>.fail beside it marks a failed compile or a function that differs. Run by the main part below.
if [ "${1:-}" = "--one" ]; then
  file="$2"
  name="$(basename "${file%.*}")"
  obj="$OUT/obj/$name.o"
  dir="$(dirname "$file")"
  rep="$STAGE/rep/$name.txt"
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
    [ -x "$cc/bin/ee-gcc" ] || { echo "compiler not found: $cc (named in $dir/build.compiler)" > "$rep"; : > "$rep.fail"; exit 0; }
  fi
  assembler_bin="$cc/ee/bin"
  if [ -f "$dir/build.assembler" ]; then
    assembler_bin="$(dirname "$CC_DIR")/$(tr -d '\r\n' < "$dir/build.assembler")/ee/bin"
    [ -x "$assembler_bin/as" ] || { echo "assembler not found: $assembler_bin/as (named in $dir/build.assembler)" > "$rep"; : > "$rep.fail"; exit 0; }
  fi
  shared="$ROOT/build/obj/$name.o"
  if [ -n "$DEFINE" ] && [ "$shared" -nt "$file" ] && ! grep -q 'VERSION_' "$file"; then
    cp "$shared" "$obj"
  else
    sdir="$STAGE"
    ls "$dir"/*.h >/dev/null 2>&1 && sdir="$STAGE/d/$(printf '%s' "$dir" | md5sum | cut -c1-12)"
    staged="$sdir/$(basename "$file")"
    cp "$file" "$staged"
    if ! (cd "$sdir" && "$cc/bin/ee-gcc" -B"$lib" -B"$assembler_bin/" $flags $DEFINE -I"$STAGE/include" -I"$STAGE/include/libc" -I. -c -o "$staged.o" "$staged") > "$rep.log" 2>&1; then
      { cat "$rep.log"; echo "compile failed: $file"; } > "$rep"; : > "$rep.fail"; exit 0
    fi
    cp "$staged.o" "$obj"
  fi
  { [ -f "$rep.log" ] && cat "$rep.log"; python3 "$ROOT/tools/compare_obj.py" "$obj" || : > "$rep.fail"; } > "$rep"
  exit 0
fi

export ROOT="$(cd "$(dirname "$0")/.." && pwd)"
BASE_VERSION="SCUS_975.01"
export VERSION="${VERSION:-$BASE_VERSION}"
if [ "$VERSION" = "$BASE_VERSION" ]; then OUT="$ROOT/build"; DEFINE=""; else OUT="$ROOT/build/$VERSION"; DEFINE="-DVERSION_$(printf '%s' "$VERSION" | tr -d '.')"; fi
export OUT DEFINE
SRC="${1:-$ROOT/src}"
export CC_DIR="${EE_GCC_DIR:-$HOME/ee-toolchains/x040921}"
export LIB_DIR="$(ls -d "$CC_DIR"/lib/gcc-lib/ee/*/ 2>/dev/null | head -1)"
export FLAGS="${CFLAGS:--Os -G0}"
JOBS="${JOBS:-$(( ($(nproc) + 1) / 2 ))}"
[ -x "$CC_DIR/bin/ee-gcc" ] || { echo "compiler not found: $CC_DIR (set EE_GCC_DIR)"; exit 2; }
python3 "$ROOT/tools/check_baserom.py" || exit 2
mkdir -p "$OUT/obj"
# The 32-bit compiler cannot stat files on Windows drives under WSL ("Value too large for defined data type"), so
# sources and headers are staged in a Linux temporary directory first.
export STAGE="$(mktemp -d)"; trap 'rm -rf "$STAGE"' EXIT
cp -r "$ROOT/include" "$STAGE/include"
mkdir -p "$STAGE/rep"
# The sizes of the retail functions are read once here, not by every comparison at the same time.
(cd "$ROOT/tools" && python3 -c "import symbols; symbols.function_sizes()")
: > "$STAGE/files"
while IFS= read -r -d '' file; do
  dir="$(dirname "$file")"
  # Files listed in a folder's build.skip are only included by other files (e.g. expat's xmltok_impl.c).
  if [ -f "$dir/build.skip" ] && tr -d '\r' < "$dir/build.skip" | grep -qx "$(basename "$file")"; then continue; fi
  if ls "$dir"/*.h >/dev/null 2>&1; then
    sdir="$STAGE/d/$(printf '%s' "$dir" | md5sum | cut -c1-12)"
    # *.def: files a header includes, such as GCC's machmode.def (src/lib/libgcc-3.2)
    [ -d "$sdir" ] || { mkdir -p "$sdir"; cp "$dir"/*.h "$dir"/*.c "$sdir/"; cp "$dir"/*.def "$sdir/" 2>/dev/null || true; }
  fi
  printf '%s\0' "$file" >> "$STAGE/files"
done < <(find "$SRC" -type f \( -name '*.c' -o -name '*.cpp' \) -print0 | sort -z)
xargs -0 -P "$JOBS" -n 1 bash "$0" --one < "$STAGE/files"
status=0; count=0
: > "$STAGE/ok.txt"
while IFS= read -r -d '' file; do
  rep="$STAGE/rep/$(basename "${file%.*}").txt"
  [ -f "$rep" ] || { echo "no result: $file"; status=1; continue; }
  cat "$rep"
  [ -f "$rep.fail" ] && status=1
  grep -q '^compile failed: ' "$rep" && continue
  sed -n 's/^\([A-Za-z_][A-Za-z0-9_]*\): .*, \([0-9][0-9]*\) unresolved: OK (matches)$/\1 \2/p' "$rep" >> "$STAGE/ok.txt"
  count=$((count + 1))
done < "$STAGE/files"
# Masked fields are not verified bytes. Keep those definitions in the duplicate check only.
awk '$2 == 0 {print $1}' "$STAGE/ok.txt" > "$OUT/matched.txt"
twice="$(awk '/^func_/ {print $1}' "$STAGE/ok.txt" | sort | uniq -d)"
if [ -n "$twice" ]; then echo "defined by more than one source file: $(echo $twice)"; status=1; fi
echo "$count file(s) compiled; $([ $status -eq 0 ] && echo 'all functions match' || echo 'some functions differ or failed')"
# The badge file reflects src/ only: test builds of other folders (drafts, permuter output) must not overwrite it.
if [ "$(cd "$SRC" && pwd)" = "$ROOT/src" ]; then
  badge="$ROOT/docs/progress.json"; [ "$VERSION" = "$BASE_VERSION" ] || badge="$ROOT/docs/progress_$VERSION.json"
  python3 "$ROOT/tools/progress.py" --badge "$badge"
else
  python3 "$ROOT/tools/progress.py"
fi
exit $status
