"""Counts how far the sources of the game are on the way to sources that people can read, for all and for each area.

usage: python3 tools/readability.py            one table for the whole game, one for its areas
       python3 tools/readability.py --write    puts the tables into README.md and docs/game/files.md, each between the
                                               lines <!-- readability --> and <!-- /readability -->

Needs neither the executable nor a build: it reads src/, the names in config/ and the list of the original files
(docs/game/files.tsv, tools/original_files.py). Libraries (src/lib) and what only the Japanese version has (src/jp) are
left out. What is counted:

  named functions       have a name in config/ with no address in it (func_00123456). A template of the C++ library that
                        the game uses counts as soon as the type in it has a name
  files together again  files of the original that stand in src/game/<area>/<name>.cpp once more, with all their
                        functions. The few that only match with another option of the compiler stand beside the file,
                        in the folder src/game/<area>/<name>/
  named classes         C++ classes that own a function in config/ and whose name is not made of an address
  placeholders          the decompiler's stand-ins for what it did not know: M2C_..., arg0, temp_v0, var_s1, sp10, unk14
  matching devices      statements that only steer the compiler: marked with the comment `matching device`, variables
                        bound to a register, empty asm statements (docs/contributing/workflow.md)

The last two are numbers of places in the sources and should go towards zero.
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
MARK = re.compile(r"matching device", re.I)
DEVICE = re.compile(r"\bregister\b[^;\n]*\b(?:__)?asm(?:__)?\b|\b(?:__)?asm(?:__)?\s*(?:(?:__)?volatile(?:__)?)?\s*\(\s*\"\"")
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
    lines = {(row["area"], row["name"]): int(row["functions"]) + int(row["inline"]) for row in areas.rows}
    for path, text in sources():
        inside = path.relative_to(ROOT / "src").parts
        if inside[0] == "game":
            area = inside[1]
            if len(inside) == 3 and (area, path.stem) in lines:
                add(area, "together")
                add(area, "in them", lines[area, path.stem])
        else:  # a source counts in the area of its first function
            address = address_of.get(path.stem)
            if address is None:  # B_00103CE8: a class named after its destructor
                m = (re.search(r"func_([0-9A-F]{8})", path.stem) or DEFINITION.search(text)
                     or re.search(r"\b(?:B|T|func)_(00[0-6][0-9A-F]{5})\b", text))
                address = int(m.group(1), 16) if m else None
            area = areas.of(address) if address else None
        if area:  # else a library function whose source is not in src/lib
            add(area, "placeholders", len(PLACEHOLDER.findall(text)))
            add(area, "devices", max(len(MARK.findall(text)), len(DEVICE.findall(text))))
    return result


def share(part, whole):
    return f"{100 * part / whole:.1f} %" if whole else "-"


LINES = (("Functions with a real name", "named", "functions"),
         ("Files of the original that are together again", "together", "files"),
         ("Functions in these files", "in them", "functions"),
         ("C++ classes with a real name", "real", "classes"),
         ("Placeholders of the decompiler that are left", "placeholders", None),
         ("Matching devices that are left", "devices", None))


def whole_game(total, markdown):
    """The table for all of the game, as lines."""
    if markdown:
        yield "| The game's own code | Now | Of | Share |"
        yield "|---|---:|---:|---:|"
    else:
        yield f"{'the game without libraries':46} {'now':>7} {'of':>7} {'share':>8}"
    for title, part, whole in LINES:
        cells = (f"{total[part]:,}", f"{total[whole]:,}" if whole else "",
                 share(total[part], total[whole]) if whole else "")
        yield ("| " + " | ".join((title,) + cells) + " |" if markdown else
               f"{title:46} {cells[0]:>7} {cells[1]:>7} {cells[2]:>8}".rstrip())


def by_area(result, markdown):
    """The table of the areas, the largest first, as lines."""
    if markdown:
        yield "| Area | Files | Together again | Functions | With a real name | Bytes | Placeholders | Matching devices |"
        yield "|---|---:|---:|---:|---:|---:|---:|---:|"
    else:
        yield (f"{'area':12} {'files':>5} {'together':>8} {'functions':>9} {'named':>7} {'bytes':>9} {'placeholders':>12} "
               f"{'devices':>7}")
    for area, c in sorted(result.items(), key=lambda item: -item[1]["bytes"]):
        named = share(c["named"], c["functions"])
        yield (f"| {area} | {c['files']} | {c['together']} | {c['functions']:,} | {named} | {c['bytes']:,} | "
               f"{c['placeholders']:,} | {c['devices']:,} |" if markdown else
               f"{area:12} {c['files']:5} {c['together']:8} {c['functions']:9,} {named:>7} {c['bytes']:9,} "
               f"{c['placeholders']:12,} {c['devices']:7,}")


def put(path, lines):
    """Replaces what stands between the two marks in a document."""
    text = path.read_text(encoding="utf-8")
    first, last = "<!-- readability -->\n", "<!-- /readability -->"
    if first not in text or last not in text:
        sys.exit(f"{path.relative_to(ROOT).as_posix()} has no place for the table: {first.strip()} ... {last}")
    before, rest = text.split(first, 1)
    path.write_bytes((before + first + "\n".join(lines) + "\n" + last + rest.split(last, 1)[1]).encode("utf-8"))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--write", action="store_true", help="put the tables into README.md and docs/game/files.md")
    args = parser.parse_args()
    result = count()
    total = result.pop(None)
    print("\n".join([*whole_game(total, False), "", *by_area(result, False)]))
    if args.write:
        put(ROOT / "README.md", whole_game(total, True))
        put(LIST.with_suffix(".md"), by_area(result, True))


if __name__ == "__main__":
    main()
