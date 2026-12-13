"""Shared symbol lookup: a function or data name to its address in SCUS_975.01.

Names of the form func_XXXXXXXX, D_XXXXXXXX or jtbl_XXXXXXXX carry their address; every other name is looked up in
config/symbol_addrs.txt (lines like `name = 0x00123456; // comment`).
"""
import json
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parent.parent
ADDRESS_NAME = re.compile(r"^(?:func|D|jtbl)_([0-9A-F]+)$")
ENTRY = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;")

_names = None


def named_addresses():
    """{name: address} from config/symbol_addrs.txt, plus config/cpp_symbols*.txt: C++ names (vtables, destructors)
    that only the comparison tools need. splat reads symbol_addrs.txt alone, so those names never rename asm/."""
    global _names
    if _names is None:
        _names = {}
        for path in [ROOT / "config" / "symbol_addrs.txt"] + sorted((ROOT / "config").glob("cpp_symbols*.txt")):
            if path.exists():
                for line in path.read_text(encoding="utf-8").splitlines():
                    m = ENTRY.match(line)
                    if m:
                        _names.setdefault(m.group(1), int(m.group(2), 16))
    return _names


def located_only():
    """Names whose address is known but whose code is not expected to match yet (`located-only` in
    config/symbol_addrs.txt): their call sites can be checked, and they count as matched only if they match."""
    path = ROOT / "config" / "symbol_addrs.txt"
    if not path.exists():
        return set()
    return {m.group(1) for line in path.read_text(encoding="utf-8").splitlines()
            for m in [ENTRY.match(line)] if m and line.rstrip().endswith("located-only")}


def address_of(name):
    """Address of a symbol name, or None if it is not known."""
    m = ADDRESS_NAME.match(name)
    if m:
        return int(m.group(1), 16)
    return named_addresses().get(name)


_sizes = None
# A function starts at `glabel name`, or at `jlabel name` when the split also found its address in a table (expat's
# tables of handler functions): such a block is a function too, unless it is a switch case declared jtbl_label_*.
GLABEL = re.compile(r"^(?:glabel|jlabel) (?!jtbl_label_)([A-Za-z_]\w*)\s*$")
JTBL_BLOCK = re.compile(r"^jlabel jtbl_label_[0-9A-F]+\s*$")
INSN = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/")


def function_sizes():
    """{address: size in bytes} of every function in the split assembly (asm/*.s), or {} before the split."""
    global _sizes
    if _sizes is not None:
        return _sizes
    sources = sorted((ROOT / "asm").glob("*.s"))
    stamp = [[p.name, p.stat().st_mtime_ns, p.stat().st_size] for p in sources]
    cache = ROOT / "build" / "function_sizes.json"
    if cache.exists():  # one read of the split per change of asm/, not one per compared object
        data = json.loads(cache.read_text(encoding="utf-8"))
        if data.get("stamp") == stamp:
            _sizes = {int(k): v for k, v in data["sizes"].items()}
            return _sizes
    if _sizes is None:
        _sizes = {}
        for path in sources:
            start, count, inside, last = None, 0, False, None
            continuing = False
            for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
                if GLABEL.match(line):
                    start, count, inside, continuing = None, 0, True, False
                    continue
                if JTBL_BLOCK.match(line) and last is not None:
                    # a switch case the split cut off as a block of its own (declared `type:jtbl_label` in
                    # config/symbol_addrs.txt): it belongs to the function before it
                    start, inside, continuing = last, True, True
                    continue
                m = INSN.match(line)
                if inside and m:
                    address = int(m.group(1), 16)
                    if start is None:
                        start = address
                    if continuing:
                        _sizes[start] = address + 4 - start
                    else:
                        count += 1
                if line.startswith("endlabel"):
                    if start is not None and not continuing:
                        _sizes[start] = count * 4
                        last = start
                    inside = False
        if sources:
            cache.parent.mkdir(exist_ok=True)
            cache.write_text(json.dumps({"stamp": stamp, "sizes": _sizes}), encoding="utf-8")
    return _sizes


def original_asm():
    """address -> kind for the functions that were assembly in the original program (config/original_asm.txt)."""
    path = ROOT / "config" / "original_asm.txt"
    table = {}
    if path.exists():
        for line in path.read_text(encoding="utf-8").splitlines():
            m = re.match(r"\s*([A-Za-z_]\w*)\s*=\s*(\w+)", line)
            if m and address_of(m.group(1)) is not None:
                table[address_of(m.group(1))] = m.group(2)
    return table
