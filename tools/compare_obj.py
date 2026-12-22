"""Compares functions in a compiled object file with the retail executable, including relocated fields.

usage: python3 tools/compare_obj.py <object.o> [function ...] [--unresolved]

Each function with a known retail address in .text, .text.* or .gnu.linkonce.t.* is compared over its whole length with
the retail executable (SCUS_975.01, or the version named in VERSION) at that address. Relocated fields are filled in
first, by the linker's own rules:

- Symbols are named after their retail address (func_XXXXXXXX, D_XXXXXXXX, jtbl_XXXXXXXX, or a name from config/), so
  call targets, %hi/%lo address halves and $gp offsets of named things are computed and must come out as in retail. An
  R_MIPS_HI16 takes the low half of the next R_MIPS_LO16 in the relocation table.
- A reference to the object's own data (a string, a table, a constant) has no name. Its address is the one the retail
  instructions load, and what lies there has to be the same: the whole string, every entry of the table, the whole
  constant. It has to lie in the same kind of section. One item of the object can have only one address, and two items
  cannot share bytes; otherwise no linker could make the retail file from this object.
  The numbers that a function loads from memory have to stand in the same order and at the same distances as in retail:
  the compiler lists them in the order in which the source needs them, so another order means another source.
- A reference that cannot be placed stays masked; the report counts it as "unresolved" (--unresolved lists them).

Data that the object defines under a name with a known address is compared as well. Exit code 0 only if everything that
was compared matches.
"""
import bisect
import pathlib
import struct
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from symbols import BASEROM, address_of, base_address_of, function_sizes, located_only  # noqa: E402

FILE_OFFSET = 0x000FF000  # .text to .sdata are one segment: file offset = address - 0xFF000
SHT_PROGBITS, SHT_SYMTAB, SHT_REL, SHT_REGINFO, SHF_EXECINSTR = 1, 2, 9, 0x70000006, 4
STT_NOTYPE, STT_OBJECT, STT_FUNC, STT_SECTION = 0, 1, 2, 3
R_MIPS_32, R_MIPS_26, R_MIPS_HI16, R_MIPS_LO16, R_MIPS_GPREL16, R_MIPS_PC16 = 2, 4, 5, 6, 7, 10
ADDIU, LWC1 = 0x09, 0x31  # opcodes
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
    return [{"name": data[names + s[0]:data.index(b"\0", names + s[0])].decode(), "type": s[1], "flags": s[2],
             "address": s[3], "offset": s[4], "size": s[5], "link": s[6], "info": s[7]} for s in raw]


def section_kind(name):
    """The output section the linker puts an input section into."""
    for kind, prefixes in ((".rodata", (".rodata", ".gnu.linkonce.r.")), (".sdata", (".sdata", ".gnu.linkonce.s.")),
                           (".data", (".data", ".gnu.linkonce.d."))):
        if name.startswith(prefixes):
            return kind
    return name


class Retail:
    """The game's executable, by address."""

    def __init__(self, path):
        self.data = path.read_bytes()
        table = sections(self.data)
        self.sections = [s for s in table if s["address"] and s["size"]]
        reginfo = next(s for s in table if s["name"] == ".reginfo")
        self.gp, = struct.unpack_from("<I", self.data, reginfo["offset"] + 20)

    def section_of(self, address):
        for s in self.sections:
            if s["address"] <= address < s["address"] + s["size"] and s["name"] != ".reginfo":
                return s
        return None

    def bytes(self, address, size):
        """`size` bytes at `address`, or None if they are not all inside one section with contents."""
        s = self.section_of(address)
        if s is None or s["type"] != SHT_PROGBITS or address + size > s["address"] + s["size"]:
            return None
        return self.data[address - FILE_OFFSET:address - FILE_OFFSET + size]

    def word(self, address):
        data = self.bytes(address, 4)
        return None if data is None else struct.unpack("<I", data)[0]


class Object:
    """A compiled object file: its sections, symbols and relocations, and where its parts lie in the executable."""

    def __init__(self, data):
        self.data, self.sections = data, sections(data)
        self.symbols = []  # (name, value, type, section, size, is local)
        table = next(s for s in self.sections if s["type"] == SHT_SYMTAB)
        strings = self.sections[table["link"]]["offset"]
        for at in range(table["offset"], table["offset"] + table["size"], 16):
            name, value, size, info, _, index = struct.unpack_from("<IIIBBH", data, at)
            name = data[strings + name:data.index(b"\0", strings + name)].decode()
            self.symbols.append((name, value, info & 0xF, index, size, info >> 4 == 0))
        self.relocations = {}  # section index -> [(offset, type, symbol index)] in table order
        for s in self.sections:
            if s["type"] == SHT_REL:
                self.relocations.setdefault(s["info"], []).extend(
                    (offset, info & 0xFF, info >> 8) for offset, info in struct.iter_unpack(
                        "<II", data[s["offset"]:s["offset"] + s["size"]]))
        # $gp offsets to local symbols are stored relative to the object's own gp value (.reginfo ri_gp_value)
        reginfo = next((s for s in self.sections if s["type"] == SHT_REGINFO), None)
        self.gp0 = struct.unpack_from("<i", data, reginfo["offset"] + 20)[0] if reginfo else 0
        self.functions = {}  # section index -> [(name, value, size, retail address)]
        self.skipped, self.misplaced = [], []  # functions without a known address; code in a section of its own
        for name, value, kind, index, size, _ in self.symbols:
            if kind == STT_FUNC and 0 < index < len(self.sections):
                section = self.sections[index]["name"]
                if section != ".text" and not section.startswith((".text.", ".gnu.linkonce.t.")):
                    self.misplaced.append((name, section))
                elif address_of(name) is None:
                    self.skipped.append(name)
                else:
                    self.functions.setdefault(index, []).append((name, value, size, address_of(name)))

    def contents(self, index):
        s = self.sections[index]
        return self.data[s["offset"]:s["offset"] + s["size"]] if s["type"] == SHT_PROGBITS else b""

    def is_code(self, index):
        return 0 < index < len(self.sections) and bool(self.sections[index]["flags"] & SHF_EXECINSTR)

    def has_data(self, index):
        return 0 < index < len(self.sections) and not self.is_code(index)

    def code_address(self, index, offset):
        """Retail address of a position inside a known function."""
        for _, value, size, address in self.functions.get(index, ()):
            if value <= offset < value + size:
                return address + offset - value
        return None

    def named_data_address(self, index, offset):
        """Retail address of a position inside a data object with a known address. A reference to a function-local
        static goes through its section symbol plus the object's offset, so the object is looked up by that offset.
        The assembler may emit such a local without a size: then the nearest one at or below counts."""
        best = None
        for name, value, kind, section, size, _ in self.symbols:
            if (section == index and kind in (STT_NOTYPE, STT_OBJECT) and name and value <= offset
                    and (not size or offset < value + size) and (best is None or value > best[0])):
                address = address_of(name)
                if address is not None:
                    best = value, address
        return None if best is None else best[1] + offset - best[0]


class Comparison:
    def __init__(self, obj, retail):
        self.obj, self.retail = obj, retail
        self.fields = {}  # section index -> {offset: (value or None, mask)}: every relocated field
        self.trouble = {}  # section index -> {offset: text}: why the data a field refers to cannot be right
        self.uses = []  # (code section, offset, data section, item start, retail address)
        self.starts = self.item_starts()
        self.lengths = {}
        for index in obj.functions:
            self.link(index)
        self.check_layout()
        self.check_constant_order()

    def item_starts(self):
        """Where referenced items begin in each data section: named objects, targets of pointers in data, and of the
        references in the code. An item ends where the next one begins."""
        obj, starts = self.obj, {}
        for name, value, kind, index, _, _ in obj.symbols:
            if name and kind in (STT_NOTYPE, STT_OBJECT):
                starts.setdefault(index, set()).add(value)
        for index, table in obj.relocations.items():
            contents, upper = obj.contents(index), {}
            for offset, kind, sym in table:
                _, value, _, target, _, local = obj.symbols[sym]
                field, = struct.unpack_from("<I", contents, offset) if offset + 4 <= len(contents) else (0,)
                if kind == R_MIPS_HI16:
                    upper[sym] = (field & 0xFFFF) << 16
                elif kind == R_MIPS_LO16:
                    starts.setdefault(target, set()).add(value + upper.get(sym, 0) + sext16(field))
                elif kind == R_MIPS_GPREL16:
                    starts.setdefault(target, set()).add(value + sext16(field) + (obj.gp0 if local else 0))
                elif kind == R_MIPS_32:
                    starts.setdefault(target, set()).add(value + field)
        return {index: sorted(offsets) for index, offsets in starts.items()}

    def item(self, index, start):
        """Bytes of the item at `start`: up to the next item or the end of the section."""
        starts = self.starts.get(index, [])
        later = bisect.bisect_right(starts, start)
        return self.obj.contents(index)[start:starts[later] if later < len(starts) else None]

    def item_difference(self, index, start, address, size=None, inside=()):
        """None if the item at `start` in data section `index` equals the retail data at `address`, else a text.
        A pointer in it has to point to the same function, named object or place in a function; one to data without a
        name is followed. `size` limits the comparison to a named object."""
        ours = self.item(index, start) if size is None else self.obj.contents(index)[start:start + size]
        where = f"{self.obj.sections[index]['name']}+0x{start:X}"
        section = self.retail.section_of(address)
        if not ours or start < 0:
            return f"{where} has no contents to compare"
        if section is None or section["name"] != section_kind(self.obj.sections[index]["name"]):
            return f"{where} would lie in {section['name'] if section else 'no section'} at {address:08X}"
        pointers = {at - start: sym for at, kind, sym in self.obj.relocations.get(index, ())
                    if kind == R_MIPS_32 and start <= at < start + len(ours)}
        needed = len(ours)
        if size is None:
            # Zero bytes at the end can be the padding before the next item, which the linker may put elsewhere.
            text = ours.split(b"\0", 1)[0]
            if pointers and len(ours) - max(pointers) - 4 <= 8 and not any(ours[max(pointers) + 4:]):
                needed = max(pointers) + 4
            elif text and len(ours) - len(text) <= 8 and not any(ours[len(text):]) and is_text(text):
                needed = min(len(ours), len(text) + 1 + -(address + len(text) + 1) % 4)
        theirs = self.retail.bytes(address, needed)
        if theirs is None:
            return f"{where} would end outside its section at {address:08X}"
        at = 0
        while at < needed:
            if at not in pointers:
                if ours[at] != theirs[at]:
                    return f"{where} differs from {address:08X} at byte 0x{at:X}"
                at += 1
                continue
            target, = struct.unpack_from("<I", theirs, at)
            stored, = struct.unpack_from("<I", ours, at)
            name, value, _, section_index, _, _ = self.obj.symbols[pointers[at]]
            expected = address_of(name)
            if expected is not None:
                expected += stored
            elif self.obj.is_code(section_index):  # e.g. a switch jump table
                expected = self.obj.code_address(section_index, value + stored)
            elif self.obj.has_data(section_index):
                expected = self.obj.named_data_address(section_index, value + stored)
                if expected is None and (section_index, value + stored) not in inside:
                    problem = self.item_difference(section_index, value + stored, target,
                                                   inside=(*inside, (index, start)))
                    if problem:
                        return problem
                    expected = target
                elif expected is None:
                    expected = target
            if expected != target:
                return f"{where}: the pointer at 0x{at:X} differs from {address:08X}"
            at += 4
        self.lengths[index, start] = max(needed, self.lengths.get((index, start), 0))
        return None

    def link(self, index):
        """Fills in the relocated fields of code section `index`."""
        obj, retail = self.obj, self.retail
        code, table = obj.contents(index), obj.relocations.get(index, [])
        fields, trouble = self.fields.setdefault(index, {}), self.trouble.setdefault(index, {})
        word = lambda offset: struct.unpack_from("<I", code, offset)[0]

        def retail_field(offset):
            address = obj.code_address(index, offset)
            found = None if address is None else retail.word(address)
            return None if found is None else found & 0xFFFF

        def place(sym, addend, own_address):
            """Address of a symbol plus addend. For the object's own data it is own_address(), what retail loads."""
            name, value, _, section, _, _ = obj.symbols[sym]
            address = address_of(name)
            if address is not None:
                return address + addend
            if obj.is_code(section):
                return obj.code_address(section, value + addend)
            if not obj.has_data(section):
                return None
            address = obj.named_data_address(section, value + addend)
            if address is not None or obj.sections[section]["type"] != SHT_PROGBITS:
                return address
            address = own_address()
            if address is None:
                return None
            problem = self.item_difference(section, value + addend, address)
            if problem:
                trouble[offset] = problem
            self.uses.append((index, offset, section, value + addend, address))
            return address

        def pair_address(high, low):
            upper, lower = retail_field(high), retail_field(low)
            return None if upper is None or lower is None else (upper << 16) + sext16(lower)

        partner, following = {}, None  # each HI16 and the LO16 whose low half the linker adds to it
        for offset, kind, sym in reversed(table):
            if kind == R_MIPS_LO16:
                following = offset, sym
            elif kind == R_MIPS_HI16 and following and following[1] == sym:
                partner[offset] = following[0]
        upper = {}  # symbol -> its last HI16
        for offset, kind, sym in table:
            insn, target, value = word(offset), None, None
            if kind == R_MIPS_HI16:
                upper[sym] = offset
                if offset in partner:
                    low = partner[offset]
                    target = place(sym, ((insn & 0xFFFF) << 16) + sext16(word(low)), lambda: pair_address(offset, low))
                value = None if target is None else (target + 0x8000) >> 16
            elif kind == R_MIPS_LO16:
                high = upper.get(sym)
                addend = sext16(insn) + (((word(high) & 0xFFFF) << 16) if high is not None else 0)
                target = place(sym, addend, lambda: None if high is None else pair_address(high, offset))
                value = target
            elif kind == R_MIPS_26:
                target = place(sym, (insn & 0x03FFFFFF) << 2, lambda: None)
                value = None if target is None else target >> 2
            elif kind == R_MIPS_GPREL16:
                own = 0 if address_of(obj.symbols[sym][0]) is not None or not obj.symbols[sym][5] else obj.gp0
                found = retail_field(offset)
                target = place(sym, sext16(insn) + own, lambda: None if found is None else retail.gp + sext16(found))
                value = None if target is None else target - retail.gp
            elif kind == R_MIPS_PC16:
                here = obj.code_address(index, offset)
                target = place(sym, sext16(insn) << 2, lambda: None)
                value = None if target is None or here is None else (target - (here + 4)) >> 2
            fields[offset] = value, FIELD.get(kind, 0xFFFFFFFF)

    def check_layout(self):
        """One item has one address, and different items do not share bytes, or this object cannot be linked."""
        places = {}
        for _, _, index, start, address in self.uses:
            places.setdefault((index, start), set()).add(address)
        wrong = {item: "would have to lie at " + " and at ".join(f"{a:08X}" for a in sorted(found))
                 for item, found in places.items() if len(found) > 1}
        spans = sorted((address, address + self.lengths.get(item, 1), item)
                       for item, found in places.items() for address in found)
        for i, (address, end, item) in enumerate(spans):
            for other, _, item2 in spans[i + 1:]:
                if other >= end:
                    break
                if item2 != item and (item2[0] != item[0] or item2[1] - item[1] != other - address):
                    text = f"and {self.obj.sections[item2[0]]['name']}+0x{item2[1]:X} would share the bytes at {other:08X}"
                    wrong.setdefault(item, text)
                    wrong.setdefault(item2, f"would share the bytes at {other:08X} with another item")
        for index, offset, section, start, _ in self.uses:
            if (section, start) in wrong:
                self.trouble[index].setdefault(
                    offset, f"{self.obj.sections[section]['name']}+0x{start:X} {wrong[section, start]}")

    def check_constant_order(self):
        """The compiler writes the numbers that a function loads from memory into a pool of that function, in the order in
        which the source first needs them. The distances in the pool have to be those of retail. Otherwise the source
        needs the numbers in another order than the original did, or the original needed one more (or one less) of them,
        even if the instructions are the same."""
        for index, functions in self.obj.functions.items():
            contents = self.obj.contents(index)
            code = struct.unpack(f"<{len(contents) // 4}I", contents[:len(contents) & ~3])
            for _, value, size, _ in functions:
                pool = {}  # (data section, offset there) -> (retail address, first use)
                for used_in, offset, section, start, address in self.uses:
                    if (used_in == index and value <= offset < value + size
                            and self.loads_float(code, offset // 4, (value + size) // 4)):
                        pool.setdefault((section, start), (address, offset))
                numbers = sorted(pool.items())
                for ((section, start), (address, _)), ((section2, start2), (address2, use)) in zip(numbers, numbers[1:]):
                    if section == section2 and address2 - address != start2 - start:
                        name = self.obj.sections[section]["name"]
                        self.trouble[index].setdefault(
                            use, f"the numbers at {name}+0x{start:X} and +0x{start2:X} lie at {address:08X} and "
                                 f"{address2:08X} in retail, so the original needed them in another order")

    @staticmethod
    def loads_float(code, at, end):
        """True if the instruction at `at` loads a float register, or puts the address of one into a register that the
        next instruction to use it loads from."""
        insn = code[at]
        if insn >> 26 == LWC1:
            return True
        if insn >> 26 != ADDIU:
            return False
        register = insn >> 16 & 31
        for later in code[at + 1:end]:
            opcode, rs, rt, rd = later >> 26, later >> 21 & 31, later >> 16 & 31, later >> 11 & 31
            if opcode == LWC1 and rs == register:
                return later & 0xFFFF == 0
            reads_rt = opcode in (0, 4, 5, 0x14, 0x15, 0x1C, 0x1F) or opcode >= 0x28 and opcode not in (0x31, 0x36, 0x37)
            if opcode not in (2, 3, 0x0F) and rs == register or reads_rt and rt == register:
                return False
            if rd == register and opcode in (0, 0x1C) or rt == register and not reads_rt:
                return False
        return False

    def function(self, index, value, size, address):
        """(relocated fields, [(offset, symbol)] unresolved, first difference or None) of one function."""
        code, fields = self.obj.contents(index), self.fields[index]
        retail = self.retail.bytes(address, size)
        if retail is None or value + size > len(code):
            return 0, [], "it does not lie in the executable's code"
        difference = None
        for at in range(0, size, 4):
            ours, = struct.unpack_from("<I", code, value + at)
            theirs, = struct.unpack_from("<I", retail, at)
            filled, mask = fields.get(value + at, (0, 0))
            if mask:
                ours = ours & ~mask | (theirs if filled is None else filled) & mask
            if ours != theirs and difference is None:
                difference = f"first difference at +0x{at:X}"
        inside = [offset for offset in fields if value <= offset < value + size]
        if difference is None:
            wrong = min((offset for offset in self.trouble[index] if value <= offset < value + size), default=None)
            if wrong is not None:
                difference = f"data used at +0x{wrong - value:X}: {self.trouble[index][wrong]}"
        return len(inside), [offset for offset in inside if fields[offset][0] is None], difference


def is_text(data):
    try:
        data.decode("utf-8")
    except UnicodeDecodeError:
        return False
    return all(c >= 0x20 and c != 0x7F or c in b"\t\n\r\x1b" for c in data)


class Report:
    """What the comparison of one object found: lines to print, names that match completely, and whether all is well."""

    def __init__(self):
        self.lines, self.matched, self.skipped, self.compared, self.ok = [], [], [], 0, True


def compare(path, retail, wanted=(), show_unresolved=False):
    obj = Object(path.read_bytes())
    comparison = Comparison(obj, retail)
    sizes, open_functions = function_sizes(), located_only()
    report = Report()
    say = report.lines.append
    for name, section in obj.misplaced:
        say(f"{name}: code in section {section} is not compared: DIFFERS (section)")
        report.ok = False
    for index in sorted(obj.functions):
        for name, value, size, address in sorted(obj.functions[index], key=lambda f: f[1]):
            if wanted and name not in wanted:
                continue
            report.compared += 1
            # Its address is known, its code is not expected to match yet. The mark counts for the C++ names of a function too.
            is_open = name in open_functions or f"func_{base_address_of(name) or 0:08X}" in open_functions
            retail_size = sizes.get(address)
            if sizes and retail_size != size:
                # The whole function must match: a shorter or longer version is not a match, whatever its bytes.
                text = f"retail function is {retail_size} bytes" if retail_size else "no function starts at its address"
                say(f"{name}: {size} bytes: not matched yet (located only, {text})" if is_open else
                    f"{name}: {size} bytes, {text}: DIFFERS (size)")
                report.ok &= is_open
                continue
            relocated, unresolved, difference = comparison.function(index, value, size, address)
            if difference and is_open:
                say(f"{name}: {size} bytes: not matched yet (located only, {difference})")
                continue
            report.ok &= difference is None
            say(f"{name}: {size} bytes, {relocated} relocated fields, {len(unresolved)} unresolved: "
                f"{'DIFFERS' if difference else 'OK'} ({difference or 'matches'})")
            if not difference and not unresolved:
                report.matched.append(name)
            if show_unresolved:
                for offset, kind, sym in obj.relocations.get(index, ()):
                    if offset in unresolved:
                        target = obj.symbols[sym][0] or obj.sections[obj.symbols[sym][3]]["name"]
                        say(f"    +0x{offset - value:X}: relocation type {kind} to {target}")
    # Named data defined in this object (zlib's z_errmsg, a table called D_XXXXXXXX) must have the retail contents.
    for name, value, kind, index, size, _ in obj.symbols if not wanted else ():
        if kind == STT_OBJECT and obj.has_data(index) and obj.contents(index) and address_of(name) is not None:
            report.compared += 1
            problem = comparison.item_difference(index, value, address_of(name), size=size or None)
            report.ok &= problem is None
            say(f"{name}: data, {size} bytes: {f'DIFFERS ({problem})' if problem else 'same as retail'}")
    if not wanted:
        report.skipped = obj.skipped
        if obj.skipped:
            say(f"{path.name}: not compared, no known address: {', '.join(obj.skipped)}")
    if not report.compared:
        # e.g. a library file none of whose functions has been located in the game yet
        say(f"{path.name}: no functions with a known address (nothing to compare)")
    return report


def main():
    arguments = [a for a in sys.argv[1:] if a != "--unresolved"]
    if not arguments:
        sys.exit(__doc__)
    report = compare(pathlib.Path(arguments[0]), Retail(BASEROM), set(arguments[1:]), "--unresolved" in sys.argv)
    print("\n".join(report.lines))
    sys.exit(0 if report.ok else 1)


if __name__ == "__main__":
    main()
