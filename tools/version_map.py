"""Builds the address map of another game version from the two executables.

usage: python3 tools/version_map.py <version, e.g. SCES_536.42>

Symbol names in this repository carry NTSC-U addresses (func_XXXXXXXX, D_XXXXXXXX) or are listed with their NTSC-U
address in config/symbol_addrs.txt. Another version of the game holds the same functions and data at other addresses.
This tool finds them and writes config/<version>.map.txt, which tools/symbols.py reads to place a name in that version.

Functions: every NTSC-U function (asm/*.s) is searched in the other executable with its address fields masked (call
targets, upper halves, and offsets from a register other than $zero and $sp). A call target seen at the same place in both
versions fixes the address of the called function; the remaining ones follow their neighbours. A function that has
no equal counterpart is listed as `none`: it was changed in that version and needs its own look.
Data: address fields at the same place in an equal function pair name the same object, which gives its address in
both versions ($gp offsets, %hi/%lo pairs).

Needs both executables in baserom/ and the NTSC-U split (asm/).
"""
import bisect
import collections
import pathlib
import re
import struct
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
BASE = "SCUS_975.01"
TEXT_VRAM, TEXT_OFFSET = 0x00100000, 0x1000
GLABEL = re.compile(r"^glabel ([A-Za-z_]\w*)\s*$")
INSN = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/")
IMMEDIATE = set([9, 13, 26, 27, 30, 31]) | set(range(32, 64))  # addiu, ori, loads and stores


def sections(data):
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    raw = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]
    names = raw[shstrndx][4]
    return {data[names + s[0]:data.index(b"\0", names + s[0])].decode(): s for s in raw}


def gp_value(data):
    return struct.unpack_from("<I", data, sections(data)[".reginfo"][4] + 20)[0]


def words(data, address, size):
    return struct.unpack_from("<%dI" % (size // 4), data, address - TEXT_VRAM + TEXT_OFFSET)


def mask(word):
    op = word >> 26
    if op in (2, 3):
        return word & 0xFC000000
    if op == 15 or (op in IMMEDIATE and (word >> 21) & 31 not in (0, 29)):  # not constants or stack slots
        return word & 0xFFFF0000
    return word


def sext16(value):
    value &= 0xFFFF
    return value - 0x10000 if value & 0x8000 else value


def base_functions():
    """[(name, address, size)] of the NTSC-U split, in address order."""
    out = []
    for path in sorted((ROOT / "asm").glob("*.s")):
        current = None
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = GLABEL.match(line)
            if m:
                current = [m.group(1), None, 0]
                out.append(current)
                continue
            m = INSN.match(line)
            if m and current is not None:
                address = int(m.group(1), 16)
                if current[1] is None:
                    current[1] = address
                current[2] = address + 4 - current[1]
            if line.startswith("endlabel"):
                current = None
    return sorted((f[1], f[0], f[2]) for f in out if f[1] is not None)


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    version = sys.argv[1]
    base = (ROOT / "baserom" / BASE).read_bytes()
    other = (ROOT / "baserom" / version).read_bytes()
    text = sections(other)[".text"]
    text_start, text_size = text[3], text[5]
    other_masked = [mask(w) for w in words(other, text_start, text_size)]

    def other_equal(address, masked):
        i = (address - text_start) // 4
        return i >= 0 and other_masked[i:i + len(masked)] == masked

    funcs = base_functions()
    masked = {a: [mask(w) for w in words(base, a, size)] for a, _, size in funcs}

    # first pass: in address order, at the offset of the function before or the nearest offset that fits
    first, delta = {}, 0
    for address, _, size in funcs:
        tries = [delta] + ([delta + s * 4 * k for k in range(1, 8192) for s in (1, -1)] if size >= 16 else [])
        for d in tries:
            if other_equal(address + d, masked[address]):
                first[address] = delta = d
                break

    # call targets and data addresses seen at the same place in both versions
    gp_base, gp_other = gp_value(base), gp_value(other)
    calls = collections.defaultdict(collections.Counter)
    data = collections.defaultdict(collections.Counter)
    for address, _, size in funcs:
        if address not in first:
            continue
        upper = {}
        for a, b in zip(words(base, address, size), words(other, address + first[address], size)):
            op, rs, rt = a >> 26, (a >> 21) & 31, (a >> 16) & 31
            if op in (2, 3):
                calls[(a & 0x3FFFFFF) << 2][(b & 0x3FFFFFF) << 2] += 1
            elif op == 15:
                upper[rt] = ((a & 0xFFFF) << 16, (b & 0xFFFF) << 16)
            elif op in IMMEDIATE:
                if rs == 28:
                    data[gp_base + sext16(a)][gp_other + sext16(b)] += 1
                elif rs in upper:
                    hi_a, hi_b = upper[rs]
                    if op == 13:
                        pair = hi_a | (a & 0xFFFF), hi_b | (b & 0xFFFF)
                    else:
                        pair = (hi_a + sext16(a)) & 0xFFFFFFFF, (hi_b + sext16(b)) & 0xFFFFFFFF
                    data[pair[0]][pair[1]] += 1
                if op in (9, 13) or op < 40 or op == 55:  # the instruction writes rt
                    upper.pop(rt, None)
            elif op == 0:
                upper.pop((a >> 11) & 31, None)

    # second pass: called functions are fixed by their call sites, the others follow the fixed ones around them
    sizes = {a: size for a, _, size in funcs}
    anchors = {a: c.most_common(1)[0][0] - a for a, c in calls.items()
               if a in sizes and other_equal(c.most_common(1)[0][0], masked[a])}
    anchor_list = sorted(anchors)
    final = {}
    for address, _, size in funcs:
        if address in anchors:
            final[address] = anchors[address]
            continue
        i = bisect.bisect_left(anchor_list, address)
        before = anchors[anchor_list[i - 1]] if i > 0 else None
        after = anchors[anchor_list[i]] if i < len(anchor_list) else None
        fits = [d for d in dict.fromkeys([after, before, first.get(address)])
                if d is not None and other_equal(address + d, masked[address])]
        if fits:
            final[address] = before if before == after and before in fits else \
                (first[address] if first.get(address) in fits and before != after else fits[0])
    # two functions never share an address in the other version: on a clash the earlier one takes its other fit
    order = [a for a, _, _ in funcs if a in final]
    for a, b in zip(order, order[1:]):
        if a + final[a] + sizes[a] > b + final[b]:
            final[a] = final[b] if other_equal(a + final[b], masked[a]) else final[a]

    lines = [f"# Addresses of {version} for the names of this repository (NTSC-U addresses). Written by",
             f"# tools/version_map.py {version}; read by tools/symbols.py when VERSION={version}.",
             "# text <first NTSC-U function> <offset>: functions from this address on sit at address + offset",
             "#   (`none`: no equal counterpart, the function differs in this version).",
             "# data <first NTSC-U address> <offset>: the same for data, from address fields of equal functions.",
             f"gp 0x{gp_other:08X}"]
    previous = "start"
    for address, _, _ in funcs:
        d = final.get(address)
        if d != previous:
            lines.append(f"text 0x{address:08X} {'none' if d is None else f'{d:+#x}'}")
            previous = d
    data_start = sections(base)[".vutext"][3]
    previous = None
    for address in sorted(a for a in data if a >= data_start):
        d = data[address].most_common(1)[0][0] - address
        if d != previous:
            lines.append(f"data 0x{address:08X} {d:+#x}")
            previous = d
    out = ROOT / "config" / f"{version}.map.txt"
    out.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    missing = [name for a, name, _ in funcs if a not in final]
    print(f"{out.relative_to(ROOT)}: {len(final)} of {len(funcs)} functions placed, {len(missing)} differ: "
          + " ".join(missing))


if __name__ == "__main__":
    main()
