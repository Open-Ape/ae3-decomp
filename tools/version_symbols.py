"""Writes the symbol list splat needs to split another game version with the names of this repository.

usage: VERSION=SCES_536.42 python3 tools/version_symbols.py

Every name known for NTSC-U (config/symbol_addrs.txt and the labels of the NTSC-U split in asm/) is written with its
address in the selected version (config/<version>.map.txt, config/<version>.symbol_addrs.txt), to
build/<version>/symbol_addrs.txt. With it the split of that version calls a function or an object by the same name
as the NTSC-U split does, so one source file serves both. Names without a place in that version are left out.
"""
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from symbols import BASE_VERSION, BUILD_DIR, ENTRY, ROOT, VERSION, address_of  # noqa: E402

LABEL = re.compile(r"^(glabel|dlabel|jlabel) ((?:func|D|jtbl)_[0-9A-F]{8})\s*$")


def main():
    if VERSION == BASE_VERSION:
        sys.exit(__doc__)
    lines, seen, used = [], set(), {}

    def add(name, attributes):
        address = address_of(name)
        if address is None or name in seen:
            return
        if address in used:  # two names for one place (rare): the first one stays
            return
        seen.add(name)
        used[address] = name
        lines.append(f"{name} = 0x{address:08X};{' // ' + attributes if attributes else ''}")

    direct = ROOT / "config" / f"{VERSION}.symbol_addrs.txt"
    for line in direct.read_text(encoding="utf-8").splitlines() if direct.exists() else []:
        m = ENTRY.match(line)
        if m:  # functions, unless the line says that it is data
            add(m.group(1), "" if "type:data" in line else "type:func")
    for line in (ROOT / "config" / "symbol_addrs.txt").read_text(encoding="utf-8").splitlines():
        m = ENTRY.match(line)
        if m:
            comment = line.split("//", 1)[1].strip() if "//" in line else ""
            add(m.group(1), " ".join(w for w in comment.split() if w.startswith(("type:", "size:"))))
    for path in sorted((ROOT / "asm").rglob("*.s")):
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = LABEL.match(line)
            if m:
                add(m.group(2), "type:func" if m.group(1) == "glabel" and m.group(2).startswith("func_") else "")
    out = BUILD_DIR / "symbol_addrs.txt"
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")
    print(f"{out.relative_to(ROOT)}: {len(lines)} names")


if __name__ == "__main__":
    main()
