#!/usr/bin/env python3
"""Gives functions, data and types a new name everywhere: sources, headers, documents, file names, the lists in config/.

usage: python3 tools/rename.py OLD NEW "reason"     shows what would change
       python3 tools/rename.py LIST.tsv             the same for many at once: OLD, NEW and reason on each line, with tabs
       with --write                                 changes the files

OLD is the present name: func_00371718, D_006B4150, a name from config/symbol_addrs.txt, or a class or struct of the
sources, which has no address. The reason says how others can check the name; it goes behind the name in
config/symbol_addrs.txt (docs/contributing/style.md). For a type it is only printed.

Nothing is written if a new name is taken: known in config/ already, given twice, or used for something else in a file
that would get it. The same if OLD is an address that has a name: splat reads one name for each address. Names never change the compiled code, but run the checks of docs/contributing/workflow.md afterwards:
a function named like a built-in of the compiler (memcpy, abs) can compile differently.
"""
import collections
import pathlib
import re
import sys

import symbols

IDENTIFIER = re.compile(r"[A-Za-z_]\w*")
TOKEN = re.compile(r"(?<![0-9A-Za-z_$])[A-Za-z_][\w$]*")
# func_00219BD8__0021AA74 is a second declaration of func_00219BD8, C_006A7AE0_State a type that belongs to C_006A7AE0
PART = re.compile(r"((?:func|D|jtbl|B|C)_[0-9A-F]{8})(_\w+)")
NOT_CODE = re.compile(r"/\*[\s\S]*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"")
DIGITS = re.compile(r"[0-9]+")
ENTRY = re.compile(r"^\s*([A-Za-z_]\w*)\s*=\s*(0x[0-9A-Fa-f]+)\s*;\s*(?://\s*(.*?))?\s*$")
SOURCES, TEXTS = (".c", ".cpp", ".h", ".inc", ".S"), (".md", ".tsv")


class Renaming:
    """What gets which name. `names` is {old: new}, `lines` {old: (address, is a function, reason)} for those with an address."""

    def __init__(self, jobs):
        sizes, known = symbols.function_sizes(), symbols.named_addresses()
        self.names, self.lines, self.sizes, self.errors = {}, {}, sizes, []
        for old, new, reason in jobs:
            address = symbols.base_address_of(old)
            if not IDENTIFIER.fullmatch(new):
                self.errors.append(f"{new}: not a name")
            if new in known:
                self.errors.append(f"{old}: {new} is the name of 0x{known[new]:08X}")
            if old in self.names:
                self.errors.append(f"{old}: listed twice")
            if new in self.names.values():
                self.errors.append(f"{new}: given twice")
            if address is not None and (not reason or re.search("[:;]", reason)):
                self.errors.append(f"{old}: needs a reason without colon and semicolon (splat reads the line)")
            self.names[old] = new
            if address is not None:
                self.lines[old] = (address, address in sizes, reason)
        # a function is sometimes declared as data at the same address
        self.names.update({f"D_{a:08X}": self.names[old] for old, (a, function, _) in list(self.lines.items())
                           if function and f"D_{a:08X}" not in self.names})

    def word(self, token):
        """The token with its new name; also inside a mangled C++ name, where the length stands in front."""
        if token in self.names:
            return self.names[token]
        if (m := PART.fullmatch(token)) and m[1] in self.names:
            return self.names[m[1]] + m[2]
        if "_Z" not in token:
            return token
        out, i = "", 0
        while i < len(token):
            m = DIGITS.match(token, i)
            if not m:
                out, i = out + token[i], i + 1
                continue
            end = m.end() + int(m[0])
            new = self.names.get(token[m.end():end]) if int(m[0]) < 200 else None
            out, i = (f"{out}{len(new)}{new}", end) if new else (out + m[0], m.end())
        return out

    def text(self, text):
        return TOKEN.sub(lambda m: self.word(m[0]), text)

    def clashes(self, text):
        """New names that the code of this file uses already, and old ones that would become the same."""
        used = set(IDENTIFIER.findall(NOT_CODE.sub(" ", text)))
        here = collections.defaultdict(set)
        for token in used:
            if (new := self.word(token)) != token:
                here[new].add(token)
        return [(new, " and ".join(sorted(old | ({new} & used)))) for new, old in sorted(here.items())
                if new in used or len(old) > 1 and len({symbols.base_address_of(x) for x in old}) > 1]

    def config_lines(self, text):
        """config/symbol_addrs.txt: the line of an old name is replaced where it stands, a name without a line gets one."""
        lines, done = [], set()
        for line in text.split("\n"):
            m = ENTRY.match(line)
            if m and m[1] in self.lines:
                line = self.line(m[1], m[3] or "")
                done.add(m[1])
            lines.append(line)
        while lines and not lines[-1].strip():
            lines.pop()
        lines += [self.line(old, "") for old in sorted(self.lines, key=lambda x: self.lines[x][0]) if old not in done]
        return "\n".join(lines) + "\n"

    def line(self, old, comment):
        address, function, reason = self.lines[old]
        words = [w for w in comment.split() if re.fullmatch(r"[a-z_]+:\S+", w)]
        if function and not any(w.startswith("type:") for w in words):
            words = ["type:func", f"size:0x{self.sizes[address]:X}"]
        words += [reason] + (["located-only"] if comment.split()[-1:] == ["located-only"] else [])
        return f"{self.names[old]} = 0x{address:08X}; // {' '.join(words)}"


def read(path):
    return path.read_bytes().decode("utf-8")


def run(root, jobs, write):
    """Returns (what changed, errors). Writes only without errors."""
    r = Renaming(jobs)
    errors, new_texts, moves, seen = list(r.errors), {}, [], set()
    files = [p for d in ("src", "include", "docs") for p in sorted((root / d).rglob("*")) if p.suffix in SOURCES + TEXTS]
    names_of_files = {(p.parent, p.stem) for p in files}
    for path in files:
        text = read(path)
        tokens = set(TOKEN.findall(text))
        if any(r.word(t) != t for t in tokens):
            seen |= tokens
            new_texts[path] = r.text(text)
            if path.suffix in SOURCES:
                errors += [f"{path.relative_to(root).as_posix()}: {new} is taken ({old})" for new, old in r.clashes(text)]
        if path.suffix in (".c", ".cpp", ".S") and (new := r.names.get(path.stem)):
            seen.add(path.stem)
            if (path.parent, new) in names_of_files:
                errors.append(f"{path.relative_to(root).as_posix()}: {new}{path.suffix} is there already")
            moves.append((path, path.with_name(new + path.suffix)))
    config = root / "config"
    names = config / "symbol_addrs.txt"
    new_texts[names] = r.config_lines(read(names))
    listed = {int(m[2], 16): m[1] for m in map(ENTRY.match, read(names).split("\n")) if m}
    errors += [f"{old}: is {listed[address]} in config/symbol_addrs.txt, give that name" for old, (address, _, _) in r.lines.items()
               if symbols.ADDRESS_NAME.match(old) and listed.get(address, old) != old]
    for path in [*sorted(config.glob("*.txt")), *sorted(config.glob("*.yaml"))]:
        if path != names:
            text = read(path)
            if (new := r.text(text)) != text:
                new_texts[path] = new
                seen |= set(TOKEN.findall(text))
    errors += [f"{old}: not found" for old in r.names if old not in seen and old not in r.lines and not old.startswith("D_")]
    if write and not errors:
        for path, text in new_texts.items():
            path.write_bytes(text.encode("utf-8"))
        for old, new in moves:
            old.rename(new)
            skip = old.parent / "build.skip"
            if skip.exists() and old.name in read(skip).split():
                skip.write_bytes(re.sub(rf"(?<!\S){re.escape(old.name)}(?!\S)", new.name, read(skip)).encode("utf-8"))
    return f"{len(jobs)} names, {len(new_texts)} files changed, {len(moves)} renamed", errors


def main():
    arguments = [a for a in sys.argv[1:] if a != "--write"]
    if len(arguments) == 3:
        jobs = [tuple(arguments)]
    elif len(arguments) == 1 and pathlib.Path(arguments[0]).is_file():
        rows = [line.split("\t") for line in read(pathlib.Path(arguments[0])).splitlines()
                if line.strip() and not line.startswith("#")]
        if bad := [row for row in rows if len(row) != 3]:
            sys.exit(f"not three columns: {bad[0]}")
        jobs = [tuple(x.strip() for x in row) for row in rows]
    else:
        sys.exit(__doc__)
    write = "--write" in sys.argv
    result, errors = run(symbols.ROOT, jobs, write)
    for old, new, reason in jobs[:20]:
        print(f"{old} -> {new}: {reason}")
    for error in errors[:60]:
        print("  " + error)
    if errors:
        sys.exit(f"{len(errors)} mistakes, nothing is changed")
    print(result + ("" if write else " (only shown; --write changes the files)"))


if __name__ == "__main__":
    main()
