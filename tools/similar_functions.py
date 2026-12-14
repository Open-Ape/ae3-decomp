"""Lists, for every unmatched function, the matched functions whose instruction sequence is closest to it.

usage (Linux / WSL, after tools/build.sh): python3 tools/similar_functions.py [--min 0.80] [--jobs 4] > similar.tsv

A function that differs from an already matched one in a few instructions is usually the same source with other
constants, fields or callees, so the matched source is the best starting point for it. The measure is the
normalised Levenshtein similarity of the two opcode sequences (operands ignored), 1.0 = same opcodes in the same
order. Only matched functions within 25 % of the length are compared. Output, best first: unmatched function, its
size in bytes, then up to three "similarity name" pairs. Needs the rapidfuzz package.
"""
import argparse
import multiprocessing
import re
import sys

from rapidfuzz import process
from rapidfuzz.distance import Levenshtein

from symbols import ASM_DIR, BUILD_DIR, address_of

GLABEL = re.compile(r"^glabel (\S+)")
INSN = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]+ [0-9A-F]+ \*/\s+(\S+)")


def opcode_strings():
    """{function: its opcodes as a string, one character per instruction}."""
    codes, out, name = {}, {}, None
    for path in sorted(ASM_DIR.glob("*.s")):
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = GLABEL.match(line)
            if m:
                name = m.group(1)
                out[name] = []
                continue
            if line.startswith("endlabel"):
                name = None
                continue
            m = INSN.match(line)
            if m and name:
                out[name].append(chr(0x100 + codes.setdefault(m.group(1), len(codes))))
    return {k: "".join(v) for k, v in out.items() if v}


def best(args):
    name, text, choices, minimum = args
    found = process.extract(text, choices, scorer=Levenshtein.normalized_similarity, score_cutoff=minimum, limit=3)
    return name, len(text) * 4, [(score, key) for _, score, key in found]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--min", type=float, default=0.80, help="lowest similarity to list")
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--min-size", type=int, default=32, help="smallest unmatched function, in bytes")
    args = parser.parse_args()
    funcs = opcode_strings()
    # A function matched under its C++ name is listed with that name, the split names it func_XXXXXXXX: compare
    # addresses, not names.
    matched_at = {address_of(n) for n in (BUILD_DIR / "matched.txt").read_text(encoding="utf-8").split()}
    matched = {k for k in funcs if address_of(k) in matched_at}
    known = {k: v for k, v in funcs.items() if k in matched}
    by_length = sorted(known.items(), key=lambda kv: len(kv[1]))
    lengths = [len(v) for _, v in by_length]
    work = []
    import bisect
    for name, text in funcs.items():
        if name in matched or len(text) * 4 < args.min_size:
            continue
        lo = bisect.bisect_left(lengths, int(len(text) * 0.75))
        hi = bisect.bisect_right(lengths, int(len(text) * 1.25) + 1)
        work.append((name, text, {k: v for k, v in by_length[lo:hi]}, args.min))
    with multiprocessing.Pool(args.jobs) as pool:
        rows = [r for r in pool.imap_unordered(best, work, chunksize=16) if r[2]]
    rows.sort(key=lambda r: (-r[2][0][0], -r[1]))
    for name, size, found in rows:
        print("\t".join([name, str(size)] + [f"{score:.3f} {key}" for score, key in found]))
    print(f"{len(rows)} of {len(work)} unmatched functions have a matched function at {args.min:.2f} or closer",
          file=sys.stderr)


if __name__ == "__main__":
    main()
