"""Rank disjoint groups of large unmatched US functions that share direct callees.

Run after tools/build.sh. Each row is a lead for investigating shared types or
calling conventions. Its byte count is the size of its callers in the split.
"""
import argparse
import csv
import struct
from collections import defaultdict
from itertools import combinations
from pathlib import Path

from diff_func import BASEROM, TEXT_OFFSET, TEXT_VRAM
from symbols import address_of, function_sizes

ROOT = Path(__file__).resolve().parent.parent


def direct_calls(image, sizes):
    callers = defaultdict(set)
    for address, size in sizes.items():
        offset = TEXT_OFFSET + address - TEXT_VRAM
        for (word,) in struct.iter_unpack("<I", image[offset:offset + size]):
            if word >> 26 == 3:  # JAL in the US .text segment.
                target = ((address + 4) & 0xf0000000) | ((word & 0x03ffffff) << 2)
                if target != address and target in sizes:
                    callers[target].add(address)
    return callers


def rank(sizes, matched, callers, minimum, limit):
    targets = defaultdict(list)
    for callee, users in callers.items():
        if 3 <= len(users) <= 64:  # Ignore ubiquitous services and pairs with too little evidence.
            for addr in users - matched:
                if sizes[addr] >= minimum:
                    targets[addr].append(callee)
    pairs = defaultdict(set)
    for addr, callees in targets.items():
        for pair in combinations(sorted(callees), 2):
            pairs[pair].add(addr)
    groups = [(pair, users) for pair, users in pairs.items() if len(users) >= 3]
    for _ in range(limit):
        if not groups:
            return
        pair, users = max(groups, key=lambda item: (sum(sizes[a] for a in item[1]), item[0]))
        yield pair, sorted(users, key=lambda a: (-sizes[a], a))
        remaining = []
        for other_pair, members in groups:
            unclaimed = members - users
            if len(unclaimed) >= 3:
                remaining.append((other_pair, unclaimed))
        groups = remaining


def call_sequences(image, sizes, matched, minimum, length, limit):
    """Rank disjoint unmatched callers sharing runs of JALs in instruction order.

    A matched example can be smaller than the candidate cutoff. Unknown targets
    and indirect calls break the run. No control flow or equivalence is inferred.
    """
    groups = defaultdict(set)
    for address, size in sizes.items():
        if size < minimum and address not in matched:
            continue
        offset = TEXT_OFFSET + address - TEXT_VRAM
        if offset < 0 or offset + size > len(image):
            raise ValueError(f"Retail function outside executable: {address:08X}")
        run = []
        for (word,) in struct.iter_unpack("<I", image[offset:offset + size]):
            if (word & 0xfc00003f) == 9:  # JALR
                run.clear()
            if word >> 26 != 3:
                continue
            target = ((address + 4) & 0xf0000000) | ((word & 0x03ffffff) << 2)
            if target not in sizes or target == address:
                run.clear()
                continue
            run.append(target)
            if len(run) == length:
                if len(set(run)) > 1:
                    groups[tuple(run)].add(address)
                run.pop(0)

    candidates = [(key, users - matched, users & matched) for key, users in groups.items()
                  if len(users - matched) >= 2]
    claimed = set()
    for _ in range(limit):
        if not candidates:
            return
        key, users, examples = max(candidates, key=lambda row: (
            sum(sizes[a] for a in row[1]), bool(row[2]), row[0]))
        yield key, sorted(users, key=lambda a: (-sizes[a], a)), sorted(examples)
        claimed.update(users)
        candidates = [(k, u - claimed, e) for k, u, e in candidates if len(u - claimed) >= 2]


def identical_bodies(image, sizes, matched, minimum):
    groups = defaultdict(list)
    for address, size in sizes.items():
        if size >= minimum and address not in matched:
            offset = TEXT_OFFSET + address - TEXT_VRAM
            if offset < 0 or offset + size > len(image):
                raise ValueError(f"Retail function outside executable: {address:08X}")
            groups[image[offset:offset + size]].append(address)
    families = [sorted(users) for users in groups.values() if len(users) > 1]
    return sorted(families, key=lambda users: (-len(users) * sizes[users[0]], users[0]))


def similar_bodies(image, sizes, matched, minimum):
    """Find unseeded shape-transfer families with at least two distinct bodies."""
    from shape_transfer import parse_asm, shape

    groups = defaultdict(list)
    for instructions in parse_asm().values():
        address = instructions[0][0]
        size = sizes.get(address, 0)
        if size < minimum or len(instructions) * 4 != size:
            continue
        key, _, _ = shape(instructions)
        groups[key].append(address)

    families = []
    for users in groups.values():
        if len(users) < 2 or not matched.isdisjoint(users):
            continue
        size = sizes[users[0]]
        offsets = [TEXT_OFFSET + address - TEXT_VRAM for address in users]
        if any(offset < 0 or offset + size > len(image) for offset in offsets):
            raise ValueError("Retail function outside executable")
        if len({image[offset:offset + size] for offset in offsets}) > 1:
            families.append(sorted(users))
    return sorted(families, key=lambda users: (-len(users) * sizes[users[0]], users[0]))


def priority_rows(image, sizes, matched, minimum, limit):
    """Claim each address once. Prefer exact copies, then shapes, then call runs."""
    pending = sizes.keys() - matched

    def claim(kind, groups):
        rows = []
        for users, examples in groups:
            remaining = pending.intersection(users)
            if len(remaining) < 2:
                continue
            pending.difference_update(remaining)
            ordered = sorted(remaining, key=lambda a: (-sizes[a], a))
            rows.append((kind, sum(sizes[a] for a in ordered), len(ordered),
                         " ".join(f"{a:08X}" for a in ordered),
                         " ".join(f"{a:08X}" for a in examples)))
        return sorted(rows, key=lambda row: (-row[1], row[3]))

    for label, group in (("identical", identical_bodies), ("similar", similar_bodies)):
        yield from claim(label, ((u, ()) for u in group(image, sizes, matched, minimum)))
    runs = call_sequences(image, sizes, matched, max(1024, minimum), 6, limit)
    yield from claim("shared calls", ((u, e) for _, u, e in runs if e))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--min-bytes", type=int, default=1024)
    parser.add_argument("--limit", type=int, default=10)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--queue", type=Path, metavar="CSV",
                      help="write disjoint families and seeded six-call runs to CSV. "
                           "Use --min-bytes 64 for small copies. --limit bounds runs scanned.")
    mode.add_argument("--identical", action="store_true",
                      help="rank unmatched retail functions with identical instruction bytes")
    mode.add_argument("--similar", action="store_true",
                      help="rank unseeded instruction shapes with different constants or symbols")
    mode.add_argument("--sequence", type=int, metavar="N",
                      help="rank shared runs of N direct calls and list matched examples")
    args = parser.parse_args()
    if args.sequence is not None and args.sequence < 2:
        parser.error("--sequence must be at least two")
    if args.min_bytes < 1 or args.limit < 1:
        parser.error("--min-bytes and --limit must be positive")
    sizes = function_sizes()
    if not sizes:
        parser.error("split the US executable before ranking")
    matched = {address_of(n) for n in (ROOT / "build/matched.txt").read_text().split()}
    image = memoryview(BASEROM.read_bytes())
    if args.queue:
        rows = list(priority_rows(image, sizes, matched, args.min_bytes, args.limit))
        with args.queue.open("w", newline="", encoding="utf-8") as output:
            writer = csv.writer(output)
            writer.writerow(["Group", "Candidate bytes", "Functions", "US addresses", "Matched examples"])
            writer.writerows(rows)
        return
    if args.sequence:
        print("bytes\tfunctions\tcall_sequence\tmatched_examples\tcallers_by_size")
        for key, users, examples in call_sequences(image, sizes, matched, args.min_bytes, args.sequence, args.limit):
            fields = [" ".join(f"{a:08X}" for a in group) for group in (key, examples, users)]
            print(f"{sum(sizes[a] for a in users)}\t{len(users)}\t" + "\t".join(fields))
        return
    if args.identical or args.similar:
        group = similar_bodies if args.similar else identical_bodies
        families = group(image, sizes, matched, args.min_bytes)
        print("bytes\tfunctions\tbytes_per_function\taddresses")
        for users in families[:args.limit]:
            size = sizes[users[0]]
            print(f"{len(users) * size}\t{len(users)}\t{size}\t" + " ".join(f"{a:08X}" for a in users))
        return
    callers = direct_calls(image, sizes)
    print("bytes\tfunctions\tshared_callee_1\tshared_callee_2\tcallers_by_size")
    for pair, users in rank(sizes, matched, callers, args.min_bytes, args.limit):
        print(f"{sum(sizes[a] for a in users)}\t{len(users)}\t{pair[0]:08X}\t{pair[1]:08X}\t" +
              " ".join(f"{a:08X}" for a in users))


if __name__ == "__main__":
    main()
