"""Progress report: how much of the executable's code is matched.

usage: python3 tools/progress.py [--markdown] [--badge FILE] [--largest-unmatched N] [--complete]

Counts the functions splat found in .text (asm/*.s, from `splat split`; for another version, named in VERSION,
build/<version>/asm and build/<version>/matched.txt) and the matched ones: functions named
func_XXXXXXXX that are defined in src/ and that `tools/build.sh` reported as OK (build/matched.txt). Prints counts
and the share of code bytes. Run tools/build.sh first so build/matched.txt is current.
Functions that were assembly in the original program (config/original_asm.txt) and have no source are reported on their
own line and are not part of the matched count.
--complete fails, and lists what is missing, unless every function of the executable's .text is matched or is such an
assembly function, and nothing but padding lies outside the functions (tools/prepush.sh asks for this).
--badge FILE also writes a shields.io "endpoint" JSON, labelled with the version (the README's NTSC-U and PAL badges
read docs/progress.json and docs/progress_SCES_536.42.json).
"""
import argparse
import json
import pathlib
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from compare_obj import Retail  # noqa: E402
from symbols import ASM_DIR, BASEROM, BUILD_DIR, VERSION, address_of, function_sizes, original_asm  # noqa: E402

LABELS = {"SCUS_975.01": "NTSC-U", "SCES_536.42": "PAL", "SCPS_150.96": "NTSC-J"}


def functions():
    """address -> size in bytes, from the split assembly (functions are counted by address, so a function counts
    once whether it is called func_XXXXXXXX or has a real name). The same table as compare_obj.py uses
    (tools/symbols.py: switch cases declared jtbl_label count with their function, functions in expat's handler
    tables count as functions)."""
    if not ASM_DIR.exists():
        sys.exit(f"{ASM_DIR.relative_to(ROOT)}/ not found: run `python3 -m splat split config/{VERSION}.yaml` first")
    return dict(function_sizes())


def matched():
    path = BUILD_DIR / "matched.txt"
    if not path.exists():
        return set()
    names = {line.strip() for line in path.read_text().splitlines() if line.strip()}
    return {address_of(name) for name in names} - {None}


def outside(sizes):
    """[(address, bytes)] of everything in .text that lies in no function and is not zero padding."""
    retail = Retail(BASEROM)
    text = next(s for s in retail.sections if s["name"] == ".text")
    found, at, end = [], text["address"], text["address"] + text["size"]
    for address in sorted(sizes) + [end]:
        if address > at and any(retail.bytes(at, address - at)):
            found.append((at, address - at))
        at = max(at, address + sizes.get(address, 0))
    return found


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--markdown", action="store_true")
    parser.add_argument("--badge", type=pathlib.Path, metavar="FILE")
    parser.add_argument("--largest-unmatched", type=int, metavar="N",
                        help="list the N largest unmatched function starts and their retail sizes")
    parser.add_argument("--complete", action="store_true", help="fail unless every compiled function is matched")
    args = parser.parse_args()
    if args.largest_unmatched is not None:
        if args.largest_unmatched < 1:
            parser.error("--largest-unmatched needs a positive count")
        if not (BUILD_DIR / "matched.txt").is_file():
            parser.error("run tools/build.sh first to populate build/matched.txt")
    sizes = functions()
    done = matched() & set(sizes)
    total_bytes = sum(sizes.values())
    done_bytes = sum(sizes[address] for address in done)
    if args.badge:
        badge = args.badge
        share = 100.0 * len(done) / max(1, len(sizes))
        label = LABELS.get(VERSION, VERSION)
        badge.write_text(json.dumps({"schemaVersion": 1, "label": label, "message": f"{share:.2f}% of functions",
                                     "color": "blue"}) + "\n", encoding="utf-8", newline="\n")
    if args.markdown:
        print("| | Matched | Total | Share |")
        print("|---|---|---|---|")
        print(f"| Functions | {len(done)} | {len(sizes)} | {100.0 * len(done) / max(1, len(sizes)):.2f} % |")
        print(f"| Code bytes | {done_bytes} | {total_bytes} | {100.0 * done_bytes / max(1, total_bytes):.2f} % |")
    else:
        print(f"functions: {len(done)} / {len(sizes)} matched ({100.0 * len(done) / max(1, len(sizes)):.2f} %)")
        print(f"code:      {done_bytes} / {total_bytes} bytes ({100.0 * done_bytes / max(1, total_bytes):.2f} %)")
    # Functions that were assembly in the original program: listed apart, never counted as matched C.
    asm = set(original_asm()) & set(sizes) - done
    if asm and not args.markdown:
        print(f"original assembly (config/original_asm.txt): {len(asm)} functions, "
              f"{sum(sizes[a] for a in asm)} bytes, not counted above")
    if args.complete:
        missing = sorted(sizes.keys() - done - set(original_asm()))
        for address in missing:
            print(f"not matched: 0x{address:08X}, {sizes[address]} bytes")
        stray = outside(sizes)
        for address, size in stray:
            print(f"in no function: 0x{address:08X}, {size} bytes")
        if missing or stray:
            sys.exit(1)
        print(f"complete: every compiled function of {LABELS.get(VERSION, VERSION)} is matched")
    if args.largest_unmatched:
        largest = sorted(sizes.keys() - done - set(original_asm()), key=lambda addr: (-sizes[addr], addr))[:args.largest_unmatched]
        print(f"\nLargest {len(largest)} unmatched functions ({sum(sizes[a] for a in largest):,} retail bytes)")
        if args.markdown:
            print("\n| Address | Retail bytes |\n|---|---:|")
        for address in largest:
            if args.markdown:
                print(f"| `0x{address:08X}` | {sizes[address]:,} |")
            else:
                print(f"0x{address:08X}  {sizes[address]:>7,}")


if __name__ == "__main__":
    main()
