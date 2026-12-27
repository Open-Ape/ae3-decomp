"""Identifies Sony SDK / C library functions in the executable by their code, using PS2Recomp's symbol database.

usage: python3 tools/name_sdk_functions.py <path to sce_symbol_database_data.h> [--short] [--write]

The database (in PS2Recomp, ps2xAnalyzer/include/ps2recomp/sce_symbol_database_data.h, generated from
sce-symbol-scanner) lists SDK functions with their size, the positions of their relocated fields and a SHA-1 of their
code with those fields blanked. A function found by splat matches a database entry when its first `size` bytes,
blanked the same way, give the same SHA-1. Like PS2Recomp, only unambiguous matches with at least 256 fixed bits
count. Prints the matches; with --write, adds them to config/symbol_addrs.txt (existing names are kept).

--short names the functions that are too short for this, such as the kernel call stubs. A hash alone says little about
16 bytes, so three things have to agree: the hash; the SDK release (every known function of the game's libraries fits
release 3.0, so only entries of that release count); and the place, among functions of the same library. If several
names are left, the names of the functions it calls decide. What is still open is printed and not named.

The database itself is not copied into this repository.
"""
import hashlib
import json
import pathlib
import re
import struct
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from symbols import ENTRY, function_sizes, named_addresses  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parent.parent
TEXT_VRAM, TEXT_OFFSET = 0x00100000, 0x1000
CHUNK = re.compile(r'R"PS2SDB\((.*?)\)PS2SDB"', re.S)
GLABEL = re.compile(r"^glabel (func_[0-9A-F]{8})\s*$")
INSN = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/")
ENDLABEL = re.compile(r"^endlabel (func_[0-9A-F]{8})\s*$")

# Bits of a 32-bit word kept when a relocation of this type is "disabled" (as PS2Recomp's scanner does).
KEEP = {"MIPS_26": 0xFC000000, "MIPS_HI16": 0xFFFF0000, "MIPS_LO16": 0xFFFF0000, "MIPS_GPREL16": 0xFFFF0000,
        "MIPS_LITERAL": 0xFFFF0000, "MIPS_32": 0x00000000}


def load_database(header):
    text = pathlib.Path(header).read_text(encoding="utf-8")
    # The header holds two documents (symbols, then a dependency tree); only the symbols are needed.
    start = text.index("kSymbolsJsonChunks")
    end = text.index("kTreeJsonChunks", start)
    return json.loads("".join(CHUNK.findall(text[start:end])))


def database_symbols(db):
    """(library, name, size, sha1 bytes, [(offset, keep mask)], fixed bit count) for every function variant."""
    for library, names in db.items():
        for name, hashes in names.items():
            for sha, variants in hashes.items():
                for _, info in variants.items():
                    if info.get("type") != "FUNCTION" or not info.get("size"):
                        continue
                    relocs = []
                    for offset, rel in info.get("relocations", {}).items():
                        relocs.append((int(offset, 0), KEEP.get(rel.get("type", "").upper(), 0xFFFFFFFF)))
                    size = info["size"]
                    fixed = size * 8 - sum(32 - bin(mask).count("1") for _, mask in relocs)
                    yield library, name, size, bytes.fromhex(sha), relocs, fixed


def splat_functions():
    found = {}
    for path in sorted((ROOT / "asm").glob("*.s")):
        name, count = None, 0
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = GLABEL.match(line)
            if m:
                name, count = m.group(1), 0
                continue
            if name and INSN.match(line):
                count += 1
            if name and ENDLABEL.match(line):
                found[int(name[5:], 16)] = count * 4
                name = None
    return found


RELEASE = {"3.0.0", "3.0.1", "3.0.2"}
NEAR = 12  # functions


def short_names(rom, db):
    """{address: [(name, library, scope), ...]}: what is left for each unnamed function after hash, release and place."""
    entries = {}
    for library, names in db.items():
        for name, hashes in names.items():
            for sha, variants in hashes.items():
                for info in variants.values():
                    if info.get("type") == "FUNCTION" and info.get("size") and RELEASE & set(info.get("sdk", [])):
                        relocs = tuple((int(offset, 0), KEEP.get(rel.get("type", "").upper(), 0xFFFFFFFF),
                                        rel.get("symbol") if rel.get("type") == "MIPS_26" else None)
                                       for offset, rel in info.get("relocations", {}).items())
                        entries.setdefault(info["size"], []).append(
                            (name, library, info.get("scope"), bytes.fromhex(sha), relocs))
    sizes, known = function_sizes(), {}
    for name, address in named_addresses().items():
        if not name.startswith("func_"):
            known.setdefault(address, set()).add(name)
    hits = {}
    for address, size in sizes.items():
        code, digests = rom[address - TEXT_VRAM + TEXT_OFFSET:][:size], {}
        for entry in entries.get(size, ()):
            mask = tuple((offset, keep) for offset, keep, _ in entry[4])
            if mask not in digests:
                blank = bytearray(code)
                for offset, keep in mask:
                    word, = struct.unpack_from("<I", blank, offset)
                    struct.pack_into("<I", blank, offset, word & keep)
                digests[mask] = hashlib.sha1(blank).digest()
            if digests[mask] == entry[3]:
                hits.setdefault(address, []).append(entry)
    # the library of a function: from its name, or from its only candidates once they are found
    library_of = {a: {e[1] for e in hits.get(a, ()) if e[0] in names} for a, names in known.items()}
    order, found, grew = sorted(sizes), {}, True
    while grew:
        grew = False
        for i, address in enumerate(order):
            if address in known or address in found or address not in hits:
                continue
            near = set().union(*(library_of.get(a, set()) for a in order[max(0, i - NEAR):i + NEAR + 1]))
            left = [e for e in hits[address] if e[1] in near]
            if left:
                found[address], grew = left, True
                if sizes[address] >= 16 and len({e[0] for e in left}) <= 4 and len({e[1] for e in left}) == 1:
                    library_of[address] = {left[0][1]}

    def called(address):
        return known.get(address, set()) | {e[0] for e in found.get(address, ())}

    result = {}
    for address, left in found.items():
        if len({e[0] for e in left}) > 1:
            def score(entry):
                good = [symbol in called((struct.unpack_from("<I", rom, address - TEXT_VRAM + TEXT_OFFSET + offset)[0]
                                          & 0x3FFFFFF) << 2) for offset, _, symbol in entry[4] if symbol]
                return 2 * sum(good) - len(good)
            best = max(map(score, left))
            left = [e for e in left if score(e) == best]
        result[address] = sorted({e[:3] for e in left})
    return result


def name_short(rom, db):
    result, open_, count, lines = short_names(rom, db), 0, {}, []
    for left in result.values():
        if len({n for n, _, _ in left}) == 1:
            count[left[0][0]] = count.get(left[0][0], 0) + 1
    sizes, used = function_sizes(), named_addresses()
    for address, left in sorted(result.items()):
        if len({n for n, _, _ in left}) > 1:
            open_ += 1
            print(f"0x{address:08X} open: " + ", ".join(sorted({n for n, _, _ in left})))
            continue
        name, library, scope = left[0]
        if count[name] > 1 or used.get(name, address) != address:
            name = f"{name}_{address:08X}"  # a static function that several files have
        lines.append(f"{name} = 0x{address:08X}; // type:func size:0x{sizes[address]:X} {library} "
                     f"(SDK 3.0, by code hash{', static' if scope == 'LOCAL' else ''})")
        print(lines[-1])
    print(f"{len(lines)} short functions named, {open_} open")
    return lines


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    rom = (ROOT / "baserom" / "SCUS_975.01").read_bytes()
    if "--short" in sys.argv:
        lines = name_short(rom, load_database(sys.argv[1]))
        if "--write" in sys.argv:
            with open(ROOT / "config" / "symbol_addrs.txt", "a", encoding="utf-8", newline="\n") as out:
                out.writelines(line + "\n" for line in lines)
        return
    by_size = {}
    for sym in database_symbols(load_database(sys.argv[1])):
        if sym[5] >= 256:
            by_size.setdefault(sym[2], []).append(sym)
    matches = {}
    for address, func_size in sorted(splat_functions().items()):
        start = address - TEXT_VRAM + TEXT_OFFSET
        identities = {}
        for size, symbols in by_size.items():
            if size > func_size + 64:  # splat may end a function a little early; never far
                continue
            code = bytearray(rom[start:start + size])
            for library, name, _, sha, relocs, _ in symbols:
                blank = bytearray(code)
                for offset, keep in relocs:
                    if offset + 4 <= size:
                        word, = struct.unpack_from("<I", blank, offset)
                        struct.pack_into("<I", blank, offset, word & keep)
                if hashlib.sha1(blank).digest() == sha:
                    identities.setdefault((library, name), size)
        if len(identities) == 1:
            (library, name), size = next(iter(identities.items()))
            matches[address] = (name, library, size, func_size)
    # A name found at more than one address is ambiguous (small helpers copied into several libraries), and a match
    # under 64 bytes is too short to trust on its own: both are reported but not used.
    count = {}
    for name, *_ in matches.values():
        count[name] = count.get(name, 0) + 1
    rejected = {a: m for a, m in matches.items() if count[m[0]] > 1 or m[2] < 64}
    for address, (name, library, size, func_size) in sorted(matches.items()):
        note = "" if size == func_size else f" (splat size {func_size})"
        flag = " [not used: ambiguous or short]" if address in rejected else ""
        print(f"0x{address:08X} {name} [{library}] {size} bytes{note}{flag}")
    matches = {a: m for a, m in matches.items() if a not in rejected}
    print(f"{len(matches) + len(rejected)} SDK functions identified, {len(matches)} used, {len(rejected)} not used")
    if "--write" in sys.argv:
        path = ROOT / "config" / "symbol_addrs.txt"
        lines = path.read_text(encoding="utf-8").splitlines()
        entries = [m for m in map(ENTRY.match, lines) if m]
        known, named = {m[1] for m in entries}, {int(m[2], 16) for m in entries}
        added = 0
        for address, (name, library, size, _) in sorted(matches.items()):
            if name in known or address in named:
                continue
            lines.append(f"{name} = 0x{address:08X}; // type:func size:0x{size:X} {library} (SDK, by code hash)")
            known.add(name)
            added += 1
        path.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
        print(f"{added} names added to config/symbol_addrs.txt")


if __name__ == "__main__":
    main()
