#!/usr/bin/env bash
# Builds an objdiff progress report and uploads it to ByteMatch (bytematch.dev) for the current commit.
# Linux / WSL. usage: [VERSION=SCES_536.42] bash tools/upload_report.sh   (default version: SCUS_975.01)
# Needs: tools/build.sh run on this commit, objdiff-cli (OBJDIFF_CLI, default ~/tools/objdiff-cli) and an upload token
# created on the project's ByteMatch manage page, saved by its owner in ~/.bytematch_token (never in the repository).
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
CLI="${OBJDIFF_CLI:-$HOME/tools/objdiff-cli}"
TOKEN_FILE="${BYTEMATCH_TOKEN_FILE:-$HOME/.bytematch_token}"
export VERSION="${VERSION:-SCUS_975.01}"
OUT="build"; [ "$VERSION" = "SCUS_975.01" ] || OUT="build/$VERSION"
cd "$ROOT"
[ -s "$TOKEN_FILE" ] || { echo "no upload token in $TOKEN_FILE"; exit 2; }
commit="$(git rev-parse HEAD)"
if ! git merge-base --is-ancestor "$commit" refs/remotes/origin/main; then
  echo "commit $commit is not on origin/main yet: push first, so the report matches a public commit"; exit 2
fi
if [ ! -s "$OUT/matched.txt" ] || [ tools/build.sh -nt "$OUT/matched.txt" ]; then
  echo "run tools/build.sh for $VERSION first to verify the matches"; exit 2
fi
python3 tools/check_baserom.py
python3 tools/objdiff_setup.py --report
"$CLI" report generate -p "$OUT/objdiff" -o "$OUT/report.json"
python3 tools/objdiff_setup.py --check-report "$OUT/report.json"
gzip -9 -c "$OUT/report.json" > "$OUT/report.json.gz"  # the uncompressed report is too large for the server
msg="$(git log -1 --format=%s | python3 -c 'import sys, urllib.parse; print(urllib.parse.quote(sys.stdin.read().strip()))')"
when="$(git log -1 --format=%cI | python3 -c 'import sys, urllib.parse; print(urllib.parse.quote(sys.stdin.read().strip()))')"
code=$({ printf 'Authorization: Bearer '; tr -d '\r\n' < "$TOKEN_FILE"; printf '\n'; } |
  curl -q -sS -o "$OUT/upload_response.txt" -w '%{http_code}' -X POST \
  -H @- -H "Content-Type: application/json" \
  -H "Content-Encoding: gzip" --data-binary @"$OUT/report.json.gz" \
  "https://bytematch.dev/api/v1/projects/Open-Ape/ae3-decomp/reports?version=$VERSION&commit=$commit&commit_message=$msg&commit_timestamp=$when")
echo "HTTP $code: $(head -c 300 "$OUT/upload_response.txt")"
[ "${code:0:1}" = "2" ]
