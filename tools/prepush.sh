#!/usr/bin/env bash
# Run before every push: nothing forbidden is tracked, and every function in src/ still matches retail.
# Runs on Linux / WSL (the build needs the compiler, see docs/build/building.md).
# NTSC-U (SCUS_975.01) is always checked. Every other version whose executable is in baserom/ and whose split exists
# (build/<version>/asm) is checked after it; that pass reuses the NTSC-U objects, so it is short.
set -e
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
python3 "$ROOT/tools/check_repo.py"
bash "$ROOT/tools/build.sh"
for map in "$ROOT"/config/*.map.txt; do
  [ -e "$map" ] || continue
  version="$(basename "$map" .map.txt)"
  if [ -f "$ROOT/baserom/$version" ] && [ -d "$ROOT/build/$version/asm" ]; then
    VERSION="$version" bash "$ROOT/tools/build.sh"
  else
    echo "prepush: $version not checked (baserom/$version or its split is missing)"
  fi
done
echo "prepush: OK"
