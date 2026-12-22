"""Compares functions in a compiled object file with the retail executable, including relocated fields.

usage: python3 tools/compare_obj.py <object.o> [function ...] [--unresolved]

Each function with a known retail address in .text, .text.* or .gnu.linkonce.t.* is compared word for word
with the retail executable (SCUS_975.01, or the version named in VERSION) at that address. Relocated fields (call targets, %hi/%lo address halves, $gp offsets,
branches to other functions) are filled in the way the linker would: symbols are named after their retail address
(func_XXXXXXXX, D_XXXXXXXX, jtbl_XXXXXXXX), and references into the object's code sections are mapped to the retail
address of the function they point into. Only references that cannot be placed (for example a string constant in the
object's own .rodata) stay masked; the report counts them as "unresolved" (--unresolved lists them). Exit code 0
only if every compared function matches.
"""
import pathlib
import re
import struct
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from symbols import BASEROM, address_of, function_sizes, located_only, version_map  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parent.parent
TEXT_VRAM, TEXT_OFFSET = 0x00100000, 0x1000
GP = version_map()["gp"] if version_map() else 0x00734070  # from .reginfo
DATA_VRAM_TO_FILE = 0x000FF000  # .data, .rodata and .sdata: file offset = address - 0xFF000
ADDRESS_NAME = re.compile(r"^(?:func|D|jtbl)_([0-9A-F]+)$")

R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_PC16 = 2, 4, 5, 6, 7, 10
FIELD = {R_MIPS_26: 0x03FFFFFF, R_MIPS_HI16: 0xFFFF, R_MIPS_LO16: 0xFFFF, R_MIPS_GPREL16: 0xFFFF,
         R_MIPS_PC16: 0xFFFF, R_MIPS_32: 0xFFFFFFFF}


def sext16(value):
    value &= 0xFFFF
    return value - 0x10000 if value & 0x8000 else value


def sections(data):
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    raw = [struct.unpack_from("<IIIIIIIIII", data, shoff + i * shentsize) for i in range(shnum)]
    names = raw[shstrndx][4]
    return [{"name": data[names + s[0]:data.index(b"\0", names + s[0])].decode(), "type": s[1], "offset": s[4],
             "size": s[5], "link": s[6], "info": s[7]} for s in raw]


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    obj = pathlib.Path(sys.argv[1]).read_bytes()
    show_unresolved = "--unresolved" in sys.argv
    wanted = set(a for a in sys.argv[2:] if a != "--unresolved")
    rom = BASEROM.read_bytes()
    secs = sections(obj)
    code_sections = {i for i, s in enumerate(secs) if s["type"] == 1 and
                     (s["name"] == ".text" or s["name"].startswith((".text.", ".gnu.linkonce.t.")))}
    symtab = next(s for s in secs if s["type"] == 2)
    strtab = secs[symtab["link"]]
    symbols, by_section, object_sizes, local_symbols = [], {}, {}, set()
    for off in range(symtab["offset"], symtab["offset"] + symtab["size"], 16):
        name_off, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", obj, off)
        name = obj[strtab["offset"] + name_off:obj.index(b"\0", strtab["offset"] + name_off)].decode()
        symbols.append((name, value, info & 0xF, shndx))
        if info >> 4 == 0:  # STB_LOCAL
            local_symbols.add(len(symbols) - 1)
        object_sizes[len(symbols) - 1] = size
        if (info & 0xF) == 2 and shndx in code_sections and address_of(name) is not None:
            by_section.setdefault(shndx, []).append((name, value, size))
    if not by_section:
        # e.g. a library file none of whose functions has been located in the game yet
        print(f"{pathlib.Path(sys.argv[1]).name}: no functions with a known address (nothing to compare)")
        sys.exit(0)

    all_ok = True
    for position, index in enumerate(sorted(by_section)):
        ok = compare_section(obj, rom, secs, index, symbols, by_section, object_sizes, local_symbols,
                             wanted, show_unresolved, check_data=position == 0)
        all_ok &= ok
    sys.exit(0 if all_ok else 1)


def compare_section(obj, rom, secs, text_index, symbols, by_section, object_sizes, local_symbols,
                    wanted, show_unresolved, check_data):
    # Each executable section has its own offsets and independent HI16/LO16 relocation groups.
    text = secs[text_index]
    code = bytearray(obj[text["offset"]:text["offset"] + text["size"]])
    functions = by_section[text_index]
    # $gp offsets to local symbols are stored relative to the object's own gp value (.reginfo ri_gp_value)
    reginfo = next((x for x in secs if x["type"] == 0x70000006), None)
    gp0 = struct.unpack_from("<i", obj, reginfo["offset"] + 20)[0] if reginfo else 0
    gprel_offset = lambda sym, insn: sext16(insn) + (gp0 if sym in local_symbols else 0)

    def text_to_retail(offset, section=text_index):
        """Retail address of a position inside a known function in the specified section."""
        for name, value, size in by_section.get(section, ()):
            if value <= offset < value + size:
                return address_of(name) + offset - value
        return None

    def symbol_address(index, addend):
        """Final address of symbol `index` plus `addend`, or None if it cannot be placed."""
        name, value, kind, shndx = symbols[index]
        address = address_of(name)
        if address is not None:
            return address + addend
        if kind == 3 and shndx not in by_section:
            # A reference to a local object (a function-local static, `b`/`d` in nm) goes through its section
            # symbol plus the object's offset. Resolve it through the object at that offset, by its own name.
            # The assembler may emit such a local as NOTYPE with size 0: then the nearest one at or below counts.
            offset, best = value + addend, None
            for o_index, (o_name, o_value, o_kind, o_shndx) in enumerate(symbols):
                if o_shndx != shndx or o_kind not in (0, 1) or not o_name or o_value > offset:
                    continue
                if address_of(o_name) is None:
                    continue
                size = object_sizes[o_index]
                if size and offset >= o_value + size:
                    continue
                if best is None or o_value > best[1]:
                    best = (o_name, o_value)
            if best is not None:
                return address_of(best[0]) + offset - best[1]
        return text_to_retail(value + addend, shndx)

    def retail_word(address):
        return struct.unpack_from("<I", rom, address - TEXT_VRAM + TEXT_OFFSET)[0]

    data_relocs = {}  # section index -> {offset in that section: symbol index} for its R_MIPS_32 pointers
    for s in secs:
        if s["type"] == 9 and s["info"] not in by_section:
            table = data_relocs.setdefault(s["info"], {})
            for off in range(s["offset"], s["offset"] + s["size"], 8):
                r_offset, r_info = struct.unpack_from("<II", obj, off)
                if r_info & 0xFF == R_MIPS_32:
                    table[r_offset] = r_info >> 8

    def same_data(shndx, start, address, depth=0, length=None):
        """True if the retail bytes at `address` equal this object's bytes at `start` in section `shndx` (`length`
        bytes for a named object; otherwise one item, see below). A pointer stored in that data (an R_MIPS_32
        relocation) cannot be compared as a number, since the retail value is a final address; instead it must
        equal the address of a named symbol or of a code position here, or the retail pointer is followed and the
        data it points to is compared the same way (one level deep)."""
        if shndx == 0 or shndx >= len(secs) or secs[shndx]["type"] != 1:  # PROGBITS only: .bss has no bytes
            return False
        section = secs[shndx]
        if length is None:
            # The compared item ends where the next item that something refers to begins (the linker may place
            # the items of a section in another order), at 16 bytes, or after a string's terminating zero
            # (alignment padding after a string is not part of it).
            later = [b for b in item_starts(shndx) if b > start]
            length = min(16, section["size"] - start, (min(later) - start) if later else 16)
            nul = obj.find(b"\0", section["offset"] + start, section["offset"] + start + length)
            text = obj[section["offset"] + start:nul] if nul >= 0 else b""
            holds_pointer = any(start <= o < start + length for o in data_relocs.get(shndx, {}))
            if text and not holds_pointer and all(32 <= c < 127 or c in (9, 10, 13) for c in text):
                length = len(text) + 1
        file_offset = address - DATA_VRAM_TO_FILE
        if length <= 0 or start < 0 or not (0 <= file_offset and file_offset + length <= len(rom)):
            return False
        ours = obj[section["offset"] + start:section["offset"] + start + length]
        theirs = rom[file_offset:file_offset + length]
        pointers = data_relocs.get(shndx, {})
        i = 0
        while i < length:
            here = start + i
            if here in pointers:
                if depth > 0 or i + 4 > length:
                    return False
                retail_pointer, = struct.unpack_from("<I", theirs, i)
                addend, = struct.unpack_from("<I", ours, i)
                p_name, p_value, _, p_shndx = symbols[pointers[here]]
                known = address_of(p_name)
                code_target = text_to_retail(p_value + addend, p_shndx)
                if known is None and code_target is not None:
                    # e.g. a switch jump table: a code position inside a function whose address is known
                    if code_target != retail_pointer:
                        return False
                elif known is not None:
                    if known + addend != retail_pointer:
                        return False
                elif not same_data(p_shndx, p_value + addend, retail_pointer, depth + 1):
                    return False
                i += 4
                continue
            if ours[i] != theirs[i]:
                return False
            i += 1
        return True

    def data_target(sym, addend, his, lo_offset):
        """For a %hi/%lo pair that points into this object's own data (a library's static table or string), take
        the address the retail instructions point to and accept it only if the retail bytes there equal this
        object's bytes at the same offset (see same_data). Returns that address, or None. The data, not the
        address, is what is checked here; the address itself is the retail one."""
        name, value, kind, shndx = symbols[sym]
        hi_place, lo_place = text_to_retail(his[-1]), text_to_retail(lo_offset)
        if hi_place is None or lo_place is None:
            return None
        address = ((retail_word(hi_place) & 0xFFFF) << 16) + sext16(retail_word(lo_place))
        return address if same_data(shndx, value + addend, address) else None

    # Fill in every relocated field the way the linker would; unresolved ones are remembered and masked.
    unresolved = {}
    relocs = []
    for s in secs:
        if s["type"] == 9 and s["info"] == text_index:  # SHT_REL for .text
            for off in range(s["offset"], s["offset"] + s["size"], 8):
                r_offset, r_info = struct.unpack_from("<II", obj, off)
                relocs.append((r_offset, r_info & 0xFF, r_info >> 8))
    word = lambda o: struct.unpack_from("<I", code, o)[0]
    put = lambda o, f, v: struct.pack_into("<I", code, o, (word(o) & ~FIELD[f]) | (v & FIELD[f]))
    # Pair %hi and %lo by the instructions themselves: the %hi `lui` sets the register that the %lo instruction uses
    # as its base. A %lo's partner is the nearest such `lui` before it (same symbol); a %hi's partners are the %lo
    # entries that chose it, and also the nearest such %lo after it (several branches may each load the %hi and then
    # share one %lo). Also recognize an explicit run of HI16 relocations followed by their shared LO16.
    # Pairs are worked out before any field is filled in.
    all_hi = [(o, s) for o, t, s in relocs if t == R_MIPS_HI16]
    all_lo = [(o, s) for o, t, s in relocs if t == R_MIPS_LO16]
    base_of = lambda o: (word(o) >> 21) & 0x1F
    rt_of = lambda o: (word(o) >> 16) & 0x1F

    def nearest(offset, candidates):
        before = [o for o in candidates if o < offset]
        if before:
            return max(before)
        return min(candidates, key=lambda o: abs(o - offset)) if candidates else None

    def hi_through_hilo(lo, sym):
        """The %hi `lui` whose value reaches the %lo instruction at `lo` through the HI/LO registers.

        Under register pressure the compiler parks a %hi there: `lui rA,%hi(X)`, `mthi rA`, ..., `mfhi rB`,
        `addiu rC,rB,%lo(X)` (also mtlo/mflo and the second pair mthi1/mfhi1, mtlo1/mflo1). Walks back in address
        order and follows that one path only: the last write of the base register must be the move from HI/LO, the
        last write of that unit a move to it, and the last write of its source the `lui` with the same symbol.
        Returns None when anything else could have written one of them. This only finds the partner; the filled-in
        halves are still compared with retail like any other pair."""
        start = next((v for n, v, size in functions if v <= lo < v + size), None)
        if start is None:
            return None
        his = {o for o, s in all_hi if s == sym}
        want, unit = base_of(lo), None  # the register, or the HI/LO unit, whose last write is looked for
        for o in range(lo - 4, start - 1, -4):
            insn = word(o)
            op, funct = insn >> 26, insn & 0x3F
            rs, rt, rd = (insn >> 21) & 0x1F, (insn >> 16) & 0x1F, (insn >> 11) & 0x1F
            if op == 3 or (op == 0 and funct == 9) or (op == 1 and rt & 0x10):
                return None  # a call may change the register or HI/LO
            # mfhi 0x10, mthi 0x11, mflo 0x12, mtlo 0x13; the same numbers under opcode 0x1C are the second pair
            if unit:
                if (op, funct) == unit:
                    want, unit = rs, None
                elif ((op in (0, 0x1C) and 0x18 <= funct <= 0x1B)  # multiply, divide
                      or (op == 0x1C and funct in (0, 1, 0x20, 0x21))  # multiply-add
                      or (op == 0x1C and funct in (9, 0x29) and ((insn >> 6) & 0x1F) not in (0x0E, 0x12, 0x13))):
                    return None  # packed operations that may write HI/LO (all but pcpyld/pcpyud, pand/por, pxor/pnor)
                continue
            written = (rd if op in (0, 0x1C) else  # register form
                       (rt if rs < 3 else None) if op in (0x10, 0x11, 0x12) else  # move from a coprocessor
                       None if op in (1, 2, 4, 5, 6, 7, 0x14, 0x15, 0x16, 0x17, 0x1F, 0x28, 0x29, 0x2A, 0x2B, 0x2C,
                                      0x2D, 0x2E, 0x31, 0x36, 0x39, 0x3E, 0x3F) else rt)  # branch, store; else rt
            if written != want:
                continue
            if op in (0, 0x1C) and funct in (0x10, 0x12):
                unit = (op, funct + 1)
            elif op == 0x0F:
                return o if o in his else None
            else:
                return None
        return None

    lo_hi = {lo: nearest(lo, [o for o, s in all_hi if s == sym and rt_of(o) == base_of(lo)]) for lo, sym in all_lo}
    for lo, sym in all_lo:
        if lo_hi[lo] is None:
            lo_hi[lo] = hi_through_hilo(lo, sym)
    hi_los = {hi: {lo for lo, h in lo_hi.items() if h == hi} for hi, _ in all_hi}
    # GAS groups alternative LUI instructions before one LO16 in the relocation table even when a branch
    # executes the last LUI in a delay slot and jumps backwards to the ADDIU. Looking for the next low
    # instruction in address order can then pick a different function's reference to the same section.
    grouped_lo = {}
    pending = []
    for offset, kind, sym in relocs:
        if kind == R_MIPS_HI16:
            if pending and pending[-1][1] != sym:
                pending.clear()
            pending.append((offset, sym))
            continue
        if kind == R_MIPS_LO16 and len(pending) > 1:
            primary = lo_hi[offset]
            if (primary, sym) in pending:
                for hi, hi_sym in pending:
                    if (not hi_los[hi] and hi_sym == sym and rt_of(hi) == base_of(offset)
                            and (word(hi) & 0xFFFF) == (word(primary) & 0xFFFF)):
                        grouped_lo[hi] = offset
        pending.clear()
    for hi, sym in all_hi:
        if hi in grouped_lo:
            hi_los[hi].add(grouped_lo[hi])
            continue
        same = [o for o, s in all_lo if s == sym and base_of(o) == rt_of(hi)]
        after = [o for o in same if o > hi]
        if after:
            hi_los[hi].add(min(after))
        elif same and not hi_los[hi]:  # the shared %lo is before it (a branch back to it)
            hi_los[hi].add(max(same))
    hi_partner = lambda lo_offset, sym: lo_hi.get(lo_offset)
    lo_targets = {}

    # Where referenced items begin in each data section (named objects, pointers stored in data, %hi/%lo pairs in
    # the code), so that a data comparison covers one item only; computed before the code is filled in below.
    starts = {}
    for name, value, kind, shndx in symbols:
        if kind == 1:
            starts.setdefault(shndx, set()).add(value)
    for shndx, table in data_relocs.items():
        for r_offset, sym in table.items():
            _, value, _, target_shndx = symbols[sym]
            stored, = struct.unpack_from("<I", obj, secs[shndx]["offset"] + r_offset)
            starts.setdefault(target_shndx, set()).add(value + stored)
    for r_offset, rtype, sym in relocs:
        if rtype == R_MIPS_GPREL16:
            starts.setdefault(symbols[sym][3], set()).add(symbols[sym][1] + gprel_offset(sym, word(r_offset)))
        if rtype == R_MIPS_LO16:
            hi = hi_partner(r_offset, sym)
            addend = sext16(word(r_offset)) + (((word(hi) & 0xFFFF) << 16) if hi is not None else 0)
            starts.setdefault(symbols[sym][3], set()).add(symbols[sym][1] + addend)
    item_starts = lambda shndx: starts.get(shndx, set())

    for r_offset, rtype, sym in relocs:
        insn = word(r_offset)
        place = text_to_retail(r_offset)
        if rtype == R_MIPS_HI16:
            continue  # filled in below, from the %lo entries paired with it
        if rtype == R_MIPS_LO16:
            lo_addend = sext16(insn)
            hi = hi_partner(r_offset, sym)
            ahl = ((word(hi) & 0xFFFF) << 16) + lo_addend if hi is not None else None
            target = symbol_address(sym, ahl if ahl is not None else lo_addend)
            if target is None and hi is not None:
                target = data_target(sym, ahl, [hi], r_offset)
            lo_targets[r_offset] = target
            if target is None:
                unresolved[r_offset] = FIELD[R_MIPS_LO16]
            else:
                put(r_offset, R_MIPS_LO16, target)
            continue
        if rtype == R_MIPS_26:
            target = symbol_address(sym, (insn & 0x03FFFFFF) << 2)
            if target is None:
                unresolved[r_offset] = FIELD[rtype]
            else:
                put(r_offset, rtype, target >> 2)
        elif rtype == R_MIPS_GPREL16:
            target = symbol_address(sym, sext16(insn))
            if target is None and place is not None:
                # into this object's own small data (e.g. expat's keyword strings with -G8): the address the
                # game's instruction computes ($gp + offset), accepted only if the data there is the same
                address = GP + sext16(retail_word(place))
                name, value, kind, shndx = symbols[sym]
                if same_data(shndx, value + gprel_offset(sym, insn), address):
                    target = address
            if target is None:
                unresolved[r_offset] = FIELD[rtype]
            else:
                put(r_offset, rtype, target - GP)
        elif rtype == R_MIPS_PC16:
            target = symbol_address(sym, sext16(insn) << 2)
            if target is None or place is None:
                unresolved[r_offset] = FIELD[rtype]
            else:
                put(r_offset, rtype, (target - (place + 4)) >> 2)
        else:
            unresolved[r_offset] = FIELD.get(rtype, 0xFFFFFFFF)
    for hi_offset, los in hi_los.items():
        # a %hi is filled in only if it has %lo partners and they all agree on its value
        targets = [lo_targets.get(lo) for lo in los]
        values = {(t + 0x8000) >> 16 for t in targets if t is not None}
        if targets and None not in targets and len(values) == 1:
            put(hi_offset, R_MIPS_HI16, values.pop())
        else:
            unresolved[hi_offset] = FIELD[R_MIPS_HI16]

    LOCATED_ONLY = located_only()
    all_ok = True
    for name, value, size in sorted(functions, key=lambda f: f[1]):
        if wanted and name not in wanted:
            continue
        vram = address_of(name)
        retail_size = function_sizes().get(vram)
        padding_only = (retail_size is not None and retail_size > size and
                        not any(rom[vram - TEXT_VRAM + TEXT_OFFSET + size:vram - TEXT_VRAM + TEXT_OFFSET + retail_size]))
        if retail_size is not None and retail_size != size and not padding_only and name in LOCATED_ONLY:
            print(f"{name}: {size} bytes: not matched yet (located only, retail {retail_size} bytes)")
            continue
        if retail_size is not None and retail_size != size and not padding_only:
            # the whole function must match: a shorter or longer version is not a match, whatever its bytes (alignment
            # padding after a function, all zero words, is not part of it)
            all_ok = False
            print(f"{name}: {size} bytes, retail function is {retail_size} bytes: DIFFERS (size)")
            continue
        start = vram - TEXT_VRAM + TEXT_OFFSET
        retail = rom[start:start + size]
        relocated = sum(1 for o, _, _ in relocs if value <= o < value + size)
        open_fields, diffs = 0, []
        for i in range(0, size, 4):
            a = word(value + i)
            b, = struct.unpack_from("<I", retail, i)
            mask = unresolved.get(value + i, 0)
            if mask:
                open_fields += 1
            if (a & ~mask) != (b & ~mask):
                diffs.append(i)
        ok = not diffs
        if not ok and name in LOCATED_ONLY:
            # address known from call evidence, code not matched yet: report it, but it is not a failure
            print(f"{name}: {size} bytes: not matched yet (located only)")
            continue
        all_ok &= ok
        detail = f"first difference at +0x{diffs[0]:X}" if diffs else "matches"
        print(f"{name}: {size} bytes, {relocated} relocated fields, {open_fields} unresolved: "
              f"{'OK' if ok else 'DIFFERS'} ({detail})")
        if show_unresolved:
            for o, rtype, sym in relocs:
                if value <= o < value + size and o in unresolved:
                    target = symbols[sym][0] or secs[symbols[sym][3]]["name"]
                    print(f"    +0x{o - value:X}: relocation type {rtype} to {target}")
    # Named data defined in this object (config/symbol_addrs.txt gives its address, e.g. zlib's z_errmsg) must have
    # the retail contents, all of it; pointers stored in it are checked as in the %hi/%lo data check.
    if not check_data:
        return all_ok
    for index, (name, value, kind, shndx) in enumerate(symbols):
        address = address_of(name) if kind == 1 and not wanted and not ADDRESS_NAME.match(name) else None
        if address is None or not 0 < shndx < len(secs) or secs[shndx]["type"] != 1:
            continue
        ok = same_data(shndx, value, address, length=object_sizes[index])
        all_ok &= ok
        print(f"{name}: data, {object_sizes[index]} bytes: {'same as retail' if ok else 'DIFFERS (data)'}")
    return all_ok


if __name__ == "__main__":
    main()
