"""Shared symbol lookup: a function or data name to its address in the game version being worked on.

Names of the form func_XXXXXXXX, D_XXXXXXXX or jtbl_XXXXXXXX carry their NTSC-U address; every other name is looked
up in config/symbol_addrs.txt (lines like `name = 0x00123456; // comment`), which also holds NTSC-U addresses.

The environment variable VERSION selects the game version (default SCUS_975.01, NTSC-U). For another version the
NTSC-U address of a name is moved to that version with config/<version>.map.txt (written by tools/version_map.py),
and config/<version>.symbol_addrs.txt can place a name directly (a function that differs in that version). The split
assembly and the build results of another version are kept under build/<version>/.
"""
import bisect
import json
import os
import pathlib
import re

ROOT = pathlib.Path(__file__).resolve().parent.parent
BASE_VERSION = "SCUS_975.01"
VERSION = os.environ.get("VERSION") or BASE_VERSION
BASEROM = ROOT / "baserom" / VERSION
BUILD_DIR = ROOT / "build" if VERSION == BASE_VERSION else ROOT / "build" / VERSION
ASM_DIR = ROOT / "asm" if VERSION == BASE_VERSION else BUILD_DIR / "asm"
ADDRESS_NAME = re.compile(r"^(?:func|D|jtbl)_([0-9A-F]+)$")
ENTRY = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;")
# func_JP_XXXXXXXX, D_JP_XXXXXXXX: something that only the Japanese version has, with its address there. The split of that
# version names everything this way that has no NTSC-U name (`symbol_name_format` in its splat configuration), so an
# address of one version is never taken for an address of another.
VERSION_TAG = {"SCPS_150.96": "JP", "SCES_536.42": "PAL"}
TAGGED_NAME = re.compile(r"^(?:func|D|jtbl)_(JP|PAL)_([0-9A-F]{8})$")



def object_name(source):
    """The name of the object of a source in build/obj/, without .o: that of the source. Below src/game/, where every
    area has the files of the original and two areas can have one of the same name, the folders come first:
    src/game/bosses/camera.cpp is bosses.camera. tools/build.sh does the same."""
    parts = pathlib.PurePath(source).with_suffix("").parts
    for i in range(len(parts) - 2, 0, -1):
        if parts[i - 1:i + 1] == ("src", "game"):
            return ".".join(parts[i + 1:])
    return parts[-1]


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
    config/symbol_addrs.txt, or in config/<version>.symbol_addrs.txt for that version): their call sites can be
    checked, and they count as matched only if they match."""
    names = set()
    for path in [ROOT / "config" / "symbol_addrs.txt"] + (
            [ROOT / "config" / f"{VERSION}.symbol_addrs.txt"] if VERSION != BASE_VERSION else []):
        if path.exists():
            names |= {m.group(1) for line in path.read_text(encoding="utf-8").splitlines()
                      for m in [ENTRY.match(line)] if m and line.rstrip().endswith("located-only")}
    return names


_map = None


def version_map():
    """config/<version>.map.txt as {"gp": value, "text": ([addresses], [offsets]), "data": (...)}, or None for
    NTSC-U."""
    global _map
    if _map is None and VERSION != BASE_VERSION:
        path = ROOT / "config" / f"{VERSION}.map.txt"
        if not path.exists():
            raise SystemExit(f"{path.name} not found: run `python3 tools/version_map.py {VERSION}` first")
        _map = {"gp": None, "text": ([], []), "data": ([], [])}
        for line in path.read_text(encoding="utf-8").splitlines():
            parts = line.split("#")[0].split()
            if len(parts) == 2 and parts[0] == "gp":
                _map["gp"] = int(parts[1], 16)
            elif len(parts) == 3 and parts[0] in ("text", "data"):
                _map[parts[0]][0].append(int(parts[1], 16))
                _map[parts[0]][1].append(None if parts[2] == "none" else int(parts[2], 16))
        _map["direct"], _map["moved"] = {}, {}
        direct = ROOT / "config" / f"{VERSION}.symbol_addrs.txt"
        if direct.exists():
            for line in direct.read_text(encoding="utf-8").splitlines():
                m = ENTRY.match(line)
                if m:
                    _map["direct"][m.group(1)] = int(m.group(2), 16)
                    base = base_address_of(m.group(1))
                    if base is not None:
                        _map["moved"].setdefault(base, int(m.group(2), 16))
    return _map


def to_version(address):
    """The address in the selected version of an NTSC-U address, or None where that version differs."""
    table = version_map()
    if table is None or address is None:
        return address
    starts, offsets = table["data"] if table["data"][0] and address >= table["data"][0][0] else table["text"]
    i = max(bisect.bisect_right(starts, address) - 1, 0)
    return None if not starts or offsets[i] is None else address + offsets[i]


def base_address_of(name):
    """NTSC-U address of a symbol name, or None if it is not known."""
    m = ADDRESS_NAME.match(name)
    if m:
        return int(m.group(1), 16)
    return named_addresses().get(name)


def address_of(name):
    """Address of a symbol name in the selected version, or None if it is not known there."""
    table = version_map()
    if table is not None and name in table["direct"]:
        return table["direct"][name]
    m = TAGGED_NAME.match(name)
    if m:
        return int(m.group(2), 16) if VERSION_TAG.get(VERSION) == m.group(1) else None
    base = base_address_of(name)
    if table is not None and base in table["moved"]:  # another name of a function or object that is placed directly
        return table["moved"][base]
    return to_version(base)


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
    sources = sorted(ASM_DIR.glob("*.s"))
    stamp = [[p.name, p.stat().st_mtime_ns, p.stat().st_size] for p in sources]
    cache = BUILD_DIR / "function_sizes.json"
    if cache.exists():  # one read of the split per change of asm/, not one per compared object
        try:
            data = json.loads(cache.read_text(encoding="utf-8"))
        except ValueError:
            data = {}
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
                if line.startswith(("endlabel", "enddlabel")):  # splat ends a function it could not decode like data
                    if start is not None and not continuing:
                        _sizes[start] = count * 4
                        last = start
                    inside = False
        if sources:
            cache.parent.mkdir(parents=True, exist_ok=True)
            part = cache.with_suffix(f".{os.getpid()}.tmp")  # written aside: comparisons run in parallel
            part.write_text(json.dumps({"stamp": stamp, "sizes": _sizes}), encoding="utf-8")
            part.replace(cache)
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
