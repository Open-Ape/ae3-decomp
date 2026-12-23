"""Counts how readable the sources of the game are: for all of them and for each area of the game.

usage: python3 tools/readability.py              one table for the whole game, one for its areas
       python3 tools/readability.py --markdown   the table for the whole game, for the README
       python3 tools/readability.py --areas      the table of the areas in Markdown, for docs/game/files.md

Needs neither the executable nor a build: it reads src/, the names in config/ and the list of the original files
(docs/game/files.tsv, tools/original_files.py). Libraries (src/lib) and what only the Japanese version has (src/jp) are
left out. What is counted:

  named functions        have a name in config/ with no address in it (func_00123456). A template of the C++ library
                         that the game uses counts as soon as the type in it has a name
  sources without        contain none of the decompiler's stand-ins: M2C_..., arg0, temp_v0, var_s1, sp10, unk14
    placeholders
  sources without        contain no statement that only steers the compiler: no comment `matching device`, no variable
    matching devices     bound to a register, no empty asm statement (docs/contributing/workflow.md)
  readable sources       have neither of both, and no name in them is made of an address
  named classes          C++ classes that own a function in config/ and whose name is not made of an address
"""
import argparse
import bisect
import collections
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
LIST = ROOT / "docs" / "game" / "files.tsv"
ENTRY = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]+)\s*;(.*)$")
ADDRESS = re.compile(r"[0-9A-F]{8}")
DEFINITION = re.compile(r"\bfunc_([0-9A-F]{8})\s*\([^;{}]*\)\s*\{")
PLACEHOLDER = re.compile(r"\bM2C_|\barg\d+\b|\b(?:temp|var|phi)_[a-z]\w*\b|\bsp[0-9A-F]{1,3}\b|\bunk_?[0-9A-Fa-f]+\b")
COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
DEVICE = re.compile(r"matching device|\bregister\b[^;\n]*\b(?:__)?asm(?:__)?\b|"
                    r"\b(?:__)?asm(?:__)?\s*(?:(?:__)?volatile(?:__)?)?\s*\(\s*\"\"", re.I)
INLINE_END = 0x00619D70  # the inline functions of the C++ library begin


class Areas:
    """The area of the game that a function belongs to, by its NTSC-U address."""

    def __init__(self):
        if not LIST.exists():
            sys.exit(f"{LIST.relative_to(ROOT).as_posix()} is missing: python3 tools/original_files.py --write")
        lines = LIST.read_text(encoding="utf-8").splitlines()
        self.rows = [dict(zip(lines[0].split("\t"), line.split("\t"))) for line in lines[1:]]
        self.names = [row["area"] or "unknown" for row in self.rows]
        self.normal = [(int(row["first"], 16), int(row["last"], 16), k)
                       for k, row in enumerate(self.rows) if row["last"]]
        self.inline = [(int(row["inline_first"], 16), k) for k, row in enumerate(self.rows) if row["inline_first"]]

    def of(self, address):
        """The area, or None for a function of a library."""
        if self.inline[0][0] <= address < INLINE_END:
            return self.names[self.inline[bisect.bisect_right(self.inline, (address, 1 << 30)) - 1][1]]
        if self.normal[0][0] <= address <= self.normal[-1][1]:
            return self.names[self.normal[bisect.bisect_right(self.normal, (address, 1 << 32, 0)) - 1][2]]
        return None


def symbols():
    """{address: {names}} of the functions in config/."""
    result = collections.defaultdict(set)
    for path in [ROOT / "config" / "symbol_addrs.txt"] + sorted((ROOT / "config").glob("cpp_symbols*.txt")):
        for line in path.read_text(encoding="utf-8").splitlines():
            m = ENTRY.match(line)
            if m and "type:func" in m.group(3):
                result[int(m.group(2), 16)].add(m.group(1))
    return result


def is_real(name):
    """False for a name that is made of an address."""
    return not ADDRESS.search(name)


def class_of(name):
    """The class in an encoded C++ name (_ZN7DbgDraw10initializeEv: DbgDraw), or None."""
    m = re.match(r"_ZNK?(?=\d)", name)
    parts, at = [], m.end() if m else len(name)
    while at < len(name) and name[at].isdigit():
        digits = re.match(r"\d+", name[at:]).group(0)
        at += len(digits)
        parts.append(name[at:at + int(digits)])
        at += int(digits)
    if name[at:at + 1] in ("C", "D"):  # constructor, destructor: the last part is the class
        return "::".join(parts)
    return "::".join(parts[:-1]) or None


def sources():
    """[(path, text)] of the game's own sources."""
    skipped = {}
    for path in sorted((ROOT / "src").rglob("*")):
        inside = path.relative_to(ROOT / "src").parts
        if path.suffix not in (".c", ".cpp") or inside[0] in ("lib", "jp"):
            continue
        folder = path.parent
        if folder not in skipped:
            skip = folder / "build.skip"
            skipped[folder] = set(skip.read_text(encoding="utf-8").split()) if skip.is_file() else set()
        if path.name not in skipped[folder]:
            yield path, path.read_text(encoding="utf-8", errors="replace")


def count():
    """{area: Counter}, with the sum under None."""
    areas, names, result = Areas(), symbols(), collections.defaultdict(collections.Counter)

    def add(area, what, n=1):
        result[area][what] += n
        result[None][what] += n

    for row, area in zip(areas.rows, areas.names):
        add(area, "files")
        add(area, "functions", int(row["functions"]) + int(row["inline"]))
        add(area, "bytes", int(row["bytes"]) + int(row["inline_bytes"]))
    address_of, classes = {}, {}
    for address, known in sorted(names.items()):
        address_of.update((name, address) for name in known)
        area = areas.of(address)
        if area:
            if any(is_real(name) for name in known):
                add(area, "named")
            for name in known:
                owner = class_of(name)
                if owner:
                    classes.setdefault(owner, area)
    for owner, area in classes.items():
        add(area, "classes")
        add(area, "real", not ADDRESS.search(owner))
    for path, text in sources():  # a source counts in the area of its first function
        address = address_of.get(path.stem)
        if address is None:  # B_00103CE8: a class named after its destructor
            m = (re.search(r"func_([0-9A-F]{8})", path.stem) or DEFINITION.search(text)
                 or re.search(r"\b(?:B|T|func)_(00[0-6][0-9A-F]{5})\b", text))
            address = int(m.group(1), 16) if m else None
        area = areas.of(address) if address else None
        if not area:  # a library function whose source is not in src/lib
            continue
        clean, plain = not PLACEHOLDER.search(text), not DEVICE.search(text)
        add(area, "sources")
        add(area, "clean", clean)
        add(area, "plain", plain)
        add(area, "readable", clean and plain and not ADDRESS.search(COMMENT.sub("", text)))
    return result


def share(part, whole):
    return f"{100 * part / whole:.1f} %" if whole else "-"


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--markdown", action="store_true", help="the table for the README")
    parser.add_argument("--areas", action="store_true", help="the table of the areas in Markdown")
    args = parser.parse_args()
    result = count()
    total = result.pop(None)
    lines = (("Functions with a real name", "named", "functions"),
             ("Sources without decompiler placeholders", "clean", "sources"),
             ("Sources without matching devices", "plain", "sources"),
             ("Sources that are readable throughout", "readable", "sources"),
             ("C++ classes with a real name", "real", "classes"))
    if not args.areas:
        print("| The game's own code | Done | Of | Share |\n|---|---:|---:|---:|" if args.markdown else
              f"{'the game without libraries':42} {'done':>7} {'of':>7} {'share':>8}")
        for title, part, whole in lines:
            if args.markdown:
                print(f"| {title} | {total[part]:,} | {total[whole]:,} | {share(total[part], total[whole])} |")
            else:
                print(f"{title:42} {total[part]:7,} {total[whole]:7,} {share(total[part], total[whole]):>8}")
    if args.areas:
        print("| Area | Files | Functions | Bytes | Named functions | Without placeholders | "
              "Without matching devices |\n|---|---:|---:|---:|---:|---:|---:|")
    elif not args.markdown:
        print(f"\n{'area':12} {'files':>5} {'functions':>9} {'bytes':>9}   named  no placeholders  no devices")
    if args.areas or not args.markdown:
        for area, c in sorted(result.items(), key=lambda item: -item[1]["bytes"]):
            cells = [share(c[part], c[whole]) for part, whole in (("named", "functions"), ("clean", "sources"),
                                                                 ("plain", "sources"))]
            if args.areas:
                print(f"| {area} | {c['files']} | {c['functions']:,} | {c['bytes']:,} | " + " | ".join(cells) + " |")
            else:
                print(f"{area:12} {c['files']:5} {c['functions']:9,} {c['bytes']:9,} {cells[0]:>7} {cells[1]:>16} "
                      f"{cells[2]:>11}")


if __name__ == "__main__":
    main()
