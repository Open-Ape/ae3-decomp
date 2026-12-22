#!/usr/bin/env bash
# Run before every push: nothing forbidden is tracked, every function in src/ still matches retail, and no compiled
# function of the game is without a matching source.
# Runs on Linux / WSL (the build needs the compiler, see docs/build/building.md).
# NTSC-U (SCUS_975.01) is always checked. Every other version whose executable is in baserom/ and whose split exists
# (build/<version>/asm) is checked after it; that pass compiles only the sources with a version switch and takes the
# NTSC-U objects of all others.
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
python3 "$ROOT/tools/check_repo.py"
bash "$ROOT/tools/build.sh"
python3 "$ROOT/tools/progress.py" --complete
for map in "$ROOT"/config/*.map.txt; do
  [ -e "$map" ] || continue
  version="$(basename "$map" .map.txt)"
  if [ -f "$ROOT/baserom/$version" ] && [ -d "$ROOT/build/$version/asm" ]; then
    VERSION="$version" bash "$ROOT/tools/build.sh"
    VERSION="$version" python3 "$ROOT/tools/progress.py" --complete
  else
    echo "prepush: $version not checked (baserom/$version or its split is missing)"
  fi
done
echo "prepush: OK"
