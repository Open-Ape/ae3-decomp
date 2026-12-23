#!/usr/bin/env bash
# Compiles C/C++ sources with the original compiler settings and compares every function with a known address
# (func_XXXXXXXX, or a name from config/symbol_addrs.txt) with retail.
# Runs on Linux / WSL. usage: bash tools/build.sh [source dir, default src]
#   EE_GCC_DIR  EE GCC 3.2 build 040921 (bin/, ee/bin/, lib/gcc-lib/ee/<version>/); default ~/ee-toolchains/x040921.
#               The other compilers, which some folders name in build.compiler, have to be next to it.
#   CFLAGS      default: -Os -G0 (see docs/build/toolchain.md); a folder may override it with a build.flags file
#   JOBS        files compiled at the same time; default: half of the processors
#   VERSION     the game version to compare with: SCUS_975.01 (NTSC-U, default), SCES_536.42 (PAL) or SCPS_150.96
#               (NTSC-J). Another version than NTSC-U keeps its results in build/<version>/ and is compiled with
#               -DVERSION_<id> (SCES_536.42: VERSION_SCES_53642). A file without such a switch compiles to the same
#               object for every version, so its NTSC-U object (build/obj, if newer than the source) is compared
#               instead of compiling.
set -u

# One file: compile it, or take the NTSC-U object. The compiler's output goes to $STAGE/log/<name>.log, and a
# <name>.fail beside it marks a failed compile. Run by the main part below.
if [ "${1:-}" = "--one" ]; then
  file="$2"
  name="$(basename "${file%.*}")"  # of the object; see object_name in tools/symbols.py
  case "/$file" in */src/game/*) name="${file##*src/game/}"; name="${name%.*}"; name="${name//\//.}" ;; esac
  obj="$OUT/obj/$name.o"
  dir="$(dirname "$file")"
  log="$STAGE/log/$name"
  # A folder can set its own flags in build.flags (e.g. src/lib/zlib-1.2.1 was built with -O2 by the original
  # developers); a folder with its own headers is staged as a whole so "local.h" includes work.
  flags="$FLAGS"; [ -f "$dir/build.flags" ] && flags="$(tr -d '\r\n' < "$dir/build.flags")"
  # {include} in build.flags stands for the staged include/ folder (src/lib/newlib-2002-04: -I{include}/newlib).
  flags="${flags//\{include\}/$STAGE/include}"
  # A folder can also name the compiler build in build.compiler (e.g. x030926 for the libraries), looked up next to
  # EE_GCC_DIR (all builds sit side by side in ~/ee-toolchains).
  cc="$CC_DIR"; lib="$LIB_DIR"
  if [ -f "$dir/build.compiler" ]; then
    cc="$(dirname "$CC_DIR")/$(tr -d '\r\n' < "$dir/build.compiler")"
    lib="$(ls -d "$cc"/lib/gcc-lib/ee/*/ 2>/dev/null | head -1)"
    [ -x "$cc/bin/ee-gcc" ] || { echo "compiler not found: $cc (named in $dir/build.compiler)" > "$log.log"; : > "$log.fail"; exit 0; }
  fi
  assembler_bin="$cc/ee/bin"
  if [ -f "$dir/build.assembler" ]; then
    assembler_bin="$(dirname "$CC_DIR")/$(tr -d '\r\n' < "$dir/build.assembler")/ee/bin"
    [ -x "$assembler_bin/as" ] || { echo "assembler not found: $assembler_bin/as (named in $dir/build.assembler)" > "$log.log"; : > "$log.fail"; exit 0; }
  fi
  shared="$ROOT/build/obj/$name.o"
  if [ -n "$DEFINE" ] && [ "$shared" -nt "$file" ] && [ "$shared" -nt "$dir/build.flags" ] &&
     ! grep -q -e 'VERSION_S' -f "$STAGE/versioned" "$file"; then
    cp "$shared" "$obj"
  else
    sdir="$STAGE"
    # Its own staging folder for a folder with headers, and for those of src/game/, which can have files of the same name
    case "/$dir/" in */src/game/*) own=1 ;; *) own=""; ls "$dir"/*.h >/dev/null 2>&1 && own=1 ;; esac
    [ -z "$own" ] || { sdir="$STAGE/d/$(printf '%s' "$dir" | md5sum | cut -c1-12)"; mkdir -p "$sdir"; }
    staged="$sdir/$(basename "$file")"
    # A folder staged as a whole already holds its .c files. Copying one again would leave it empty for a moment, while
    # another source may be including it.
    [ -e "$staged" ] || cp "$file" "$staged"
    rm -f "$obj"
    # Compiled by its bare name: assert messages hold __FILE__, which is "xmlparse.c" in the game.
    if (cd "$sdir" && "$cc/bin/ee-gcc" -B"$lib" -B"$assembler_bin/" $flags $DEFINE -I"$STAGE/include" -I"$STAGE/include/libc" -I. -c -o "$staged.o" "$(basename "$staged")") > "$log.log" 2>&1; then
      cp "$staged.o" "$obj"
    else
      : > "$log.fail"
    fi
  fi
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
mkdir -p "$STAGE/log"
python3 "$ROOT/tools/stage_sources.py" "$SRC" "$STAGE" || exit 2
tr '\n' '\0' < "$STAGE/list" | xargs -0 -P "$JOBS" -n 1 bash "$0" --one
python3 "$ROOT/tools/compare_all.py" "$STAGE/list" "$STAGE/log"; status=$?
python3 "$ROOT/tools/progress.py"
exit $status
