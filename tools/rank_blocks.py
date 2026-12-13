"""Find shared instruction windows in large US functions after tools/build.sh.

The report ranks investigation leads, never matches. Each target is counted
once. Coverage is the union of windows shared with its best single example.
"""
import argparse
import csv
import struct
from collections import defaultdict

from rank_families import BASEROM, ROOT, TEXT_OFFSET, TEXT_VRAM, address_of, function_sizes


def token(word):
    """Keep direct calls, register choices and special instructions intact."""
    op = word >> 26
    if op == 2:  # local J
        return word & 0xfc000000
    if op in (0, 3, 16, 17, 18, 19, 28):
        return word
    return word & 0xffff0000


def windows(image, address, size, width):
    offset = TEXT_OFFSET + address - TEXT_VRAM
    if offset < 0 or offset + size > len(image) or size % 4:
        raise ValueError(f"Invalid function extent at {address:08X}")
    words = [token(w) for w, in struct.iter_unpack("<I", image[offset:offset + size])]
    packed = struct.pack(f"<{len(words)}I", *words)
    for i in range(len(words) - width + 1):
        yield packed[i*4:(i+width)*4], i


def rank(image, sizes, matched, minimum, width, max_users):
    targets = sorted(a for a, size in sizes.items() if a not in matched and size >= minimum)
    index = {}
    for a in targets:
        for key, _ in windows(image, a, sizes[a], width):
            users = index.setdefault(key, [])
            if len(users) <= max_users and (not users or users[-1] != a):
                users.append(a)
    # Only index verified examples that overlap a target.
    for a in sorted(matched.intersection(sizes)):
        for key, _ in windows(image, a, sizes[a], width):
            users = index.get(key)
            if users and len(users) <= max_users and users[-1] != a:
                users.append(a)

    rows = []
    for a in targets:
        covered = defaultdict(int)
        ends = defaultdict(int)
        first = {}
        for key, i in windows(image, a, sizes[a], width):
            users = index[key]
            if len(users) > max_users:
                continue
            for b in users:
                if b == a:
                    continue
                first.setdefault(b, a + 4*i)
                covered[b] += 4 * (i + width - max(i, ends[b]))
                ends[b] = i + width
        if covered:
            b = max(covered, key=lambda x: (covered[x], x in matched, -x))
            seed = max((x for x in covered if x in matched),
                       key=lambda x: (covered[x], -x), default=None)
            rows.append((covered[b], sizes[a], a, b, first[b], seed, covered.get(seed, 0)))
    return sorted(rows, reverse=True)


def spans(image, sizes, target, example, width):
    """Greedily align nonoverlapping target runs. Example ranges may repeat."""
    positions = defaultdict(list)
    for key, i in windows(image, example, sizes[example], width):
        positions[key].append(i)
    items = list(windows(image, target, sizes[target], width))
    i = 0
    while i < len(items):
        starts = positions.get(items[i][0])
        if not starts:
            i += 1
            continue
        length = 1
        while i + length < len(items):
            following = positions.get(items[i + length][0], ())
            extended = [j for j in starts if j + length in following]
            if not extended:
                break
            starts = extended
            length += 1
        count = length + width - 1
        yield target + i*4, example + starts[0]*4, count*4
        i += count


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--min-bytes", type=int, default=512)
    parser.add_argument("--width", type=int, default=16, help="instructions per window")
    parser.add_argument("--max-users", type=int, default=12, help="ignore common windows")
    parser.add_argument("--csv", type=str, required=True)
    parser.add_argument("--spans", help="optional CSV of aligned runs against verified examples, "
                        "including common windows excluded from ranking")
    args = parser.parse_args()
    if args.min_bytes < 1 or args.width < 2 or args.max_users < 2:
        parser.error("require positive size, width >= 2 and max-users >= 2")
    sizes = function_sizes()
    if not sizes:
        parser.error("split the US executable first")
    matched = {address_of(n) for n in (ROOT / "build/matched.txt").read_text().split()}
    image = memoryview(BASEROM.read_bytes())
    rows = rank(image, sizes, matched,
                args.min_bytes, args.width, args.max_users)
    with open(args.csv, "w", newline="", encoding="utf-8") as out:
        writer = csv.writer(out)
        writer.writerow(("shared_bytes", "size", "target", "example", "first_window", "verified_example", "verified_shared_bytes"))
        for count, size, a, b, start, seed, overlap in rows:
            writer.writerow((count, size, f"{a:08X}", f"{b:08X}", f"{start:08X}",
                             f"{seed:08X}" if seed is not None else "", overlap))
    if args.spans:
        with open(args.spans, "w", newline="", encoding="utf-8") as out:
            writer = csv.writer(out)
            writer.writerow(("target", "example", "target_start", "example_start", "bytes"))
            for _, _, a, _, _, seed, _ in rows:
                if seed is not None:
                    for x, y, count in spans(image, sizes, a, seed, args.width):
                        writer.writerow((f"{a:08X}", f"{seed:08X}", f"{x:08X}", f"{y:08X}", count))
    for label, batch, col in [("All", rows, 0), ("Verified example", [r for r in rows if r[6]], 6)]:
        print(f"{label}: {len(batch)} targets, {sum(r[1] for r in batch)} target bytes, "
              f"{sum(r[col] for r in batch)} shared window bytes")


if __name__ == "__main__":
    main()
