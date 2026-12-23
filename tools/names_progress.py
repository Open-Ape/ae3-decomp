#!/usr/bin/env python3
"""How many functions have a real name: the numbers, the badge and the picture in the README.

usage: python3 tools/names_progress.py            prints the numbers
       python3 tools/names_progress.py --write    also writes docs/progress/names.json (badge), names-light.svg and
                                                  names-dark.svg (picture)

A function has a real name if config/ gives its address a name without an address in it: AntLionEntity_update counts,
func_0021AFB8 and C_006B41A0_update do not. The list of all functions comes from the split of NTSC-U (asm/). With
docs/game/files.tsv, the list of the original source files, the picture also has a line for each area of the game.
"""
import bisect
import collections
import json
import pathlib
import re
import sys
from xml.sax.saxutils import escape

import symbols

ROOT = pathlib.Path(__file__).resolve().parent.parent
OUT = ROOT / "docs" / "progress"
FILES = ROOT / "docs" / "game" / "files.tsv"
ENTRY = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*0x([0-9A-Fa-f]+)\s*;")
ADDRESS = re.compile(r"[0-9A-F]{8}")
# The game's own code (NTSC-U): its functions, and behind the libraries those that several files share (inline, templates)
GAME = [(0x00100380, 0x003A6CF0), (0x00441F40, 0x00619D70)]
AREA_NAMES = {"mgs": "Mesal Gear Solid", "minigames": "Mini games"}  # the others as they are, with a capital letter
FONT = "-apple-system, BlinkMacSystemFont, 'Segoe UI', Helvetica, Arial, sans-serif"
COLOURS = {  # text, second text, bar, the rest of the bar
    "light": ("#1f2328", "#59636e", "#257de0", "#cce3fd"),
    "dark": ("#f0f6fc", "#9198a1", "#338ced", "#0e3d7e"),
}


def named_addresses():
    """The addresses that have a real name."""
    result = set()
    for path in [ROOT / "config" / "symbol_addrs.txt"] + sorted((ROOT / "config").glob("cpp_symbols*.txt")):
        for line in path.read_text(encoding="utf-8").splitlines():
            m = ENTRY.match(line)
            if m and not ADDRESS.search(m.group(1)):
                result.add(int(m.group(2), 16))
    return result


def areas(text):
    """A function that says in which area of the game an address is, from the text of files.tsv."""
    lines = text.splitlines()
    rows = [dict(zip(lines[0].split("\t"), line.split("\t"))) for line in lines[1:]]
    starts = sorted((int(row[column], 16), row["area"]) for row in rows
                    for column in ("first", "inline_first") if row[column])

    def area_of(address):
        name = starts[max(bisect.bisect_right(starts, (address, "~")) - 1, 0)][1]
        return AREA_NAMES.get(name, name.capitalize())
    return area_of


def count(functions, named, area_of=None):
    """[(name of the group, functions with a name, functions)]: all, the game, the libraries, then the areas by size."""
    total, real = collections.Counter(), collections.Counter()
    for address in functions:
        inside = any(first <= address < last for first, last in GAME)
        groups = [None, "The game's own code" if inside else "Libraries"]
        if inside and area_of:
            groups.append(area_of(address))
        for group in groups:
            total[group] += 1
            real[group] += address in named
    first = [None, "The game's own code", "Libraries"]
    rest = sorted((g for g in total if g not in first), key=lambda g: (-total[g], g))
    return [(g, real[g], total[g]) for g in first + rest if total[g]]


def percent(part, whole):
    """Never rounded up to 100, and never down to 0."""
    value = min(max(round(100 * part / whole, 1), 0.1 if part else 0), 100 if part == whole else 99.9)
    return f"{value:.1f} %"


def picture(rows, mode):
    text, second, bar, track = COLOURS[mode]
    width, left, right = 680, 190, 500
    (_, part, whole), *groups = rows
    out = []

    def write(x, y, what, size, colour, more=""):
        out.append(f'<text x="{x}" y="{y}" font-size="{size}" fill="{colour}"{more}>{escape(what)}</text>')

    def meter(name, x, y, length, height, share):
        out.append(f'<clipPath id="{name}"><rect x="{x}" y="{y}" width="{length}" height="{height}" rx="4"/></clipPath>')
        out.append(f'<g clip-path="url(#{name})"><rect x="{x}" y="{y}" width="{length}" height="{height}" fill="{track}"/>')
        if share:  # square at the start, round at the end, and visible however short it is
            filled = max(length * share, 3)
            out.append(f'<rect x="{x - 8}" y="{y}" width="{filled + 8:.1f}" height="{height}" rx="4" fill="{bar}"/>')
        out.append("</g>")

    write(0, 18, "Functions with a real name", 15, text, ' font-weight="600"')
    write(0, 64, percent(part, whole), 40, text, ' font-weight="600"')
    write(width, 64, f"{part:,} of {whole:,}", 14, second, ' text-anchor="end"')
    meter("all", 0, 80, width, 14, part / whole)
    y = 126
    for i, (name, part, whole) in enumerate(groups):
        if i == 2:
            y += 14
            write(0, y, "The game's own code by area", 13, second)
            y += 26
        write(0, y, name, 13, text)
        meter(f"g{i}", left, y - 9, right - left, 10, part / whole)
        write(right + 66, y, percent(part, whole), 13, text, ' text-anchor="end" style="font-variant-numeric: tabular-nums"')
        write(width, y, f"{part:,} of {whole:,}", 13, second, ' text-anchor="end" style="font-variant-numeric: tabular-nums"')
        y += 24
    height = y - 10
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{height}" viewBox="0 0 {width} {height}" role="img" '
            f'font-family="{FONT}">\n<title>{escape(sentence(rows))}</title>\n' + "\n".join(out) + "\n</svg>\n")


def sentence(rows):
    _, part, whole = rows[0]
    return (f"{part:,} of {whole:,} functions have a real name ({percent(part, whole)}). "
            + ". ".join(f"{name}: {percent(p, w)}" for name, p, w in rows[1:3]) + ".")


def badge(rows):
    _, part, whole = rows[0]
    return json.dumps({"schemaVersion": 1, "label": "named functions", "message": percent(part, whole), "color": "257de0"}) + "\n"


def main():
    functions = symbols.function_sizes()
    if symbols.VERSION != symbols.BASE_VERSION or not functions:
        sys.exit("needs the split of NTSC-U: asm/ (docs/build/building.md)")
    area_of = areas(FILES.read_text(encoding="utf-8")) if FILES.exists() else None
    rows = count(functions, named_addresses(), area_of)
    for name, part, whole in rows:
        print(f"{name or 'All functions':22}{part:7,} of {whole:6,}  {percent(part, whole):>7}")
    if "--write" in sys.argv:
        OUT.mkdir(parents=True, exist_ok=True)
        for name, content in [("names.json", badge(rows)), *((f"names-{mode}.svg", picture(rows, mode)) for mode in COLOURS)]:
            (OUT / name).write_bytes(content.encode("utf-8"))


if __name__ == "__main__":
    main()
