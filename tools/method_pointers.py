"""Replaces the local structs that stand for a pointer to a method by the shared MethodPointer (include/game/types.h).

usage: python3 tools/method_pointers.py [--area AREA,...] [--not-area AREA,...] [--write]      (Linux / WSL)

An object that runs through steps or states keeps a pointer to the method that is called next. In GCC 3 that is 8 bytes: the
address of the function (or, for a virtual one, its place in the table plus 1) and a number that is added to `this`. The
sources copy such pointers from constants and call them State, Handler, Action, Pair and so on.

A local struct is one of them if it has two members of 4 bytes and every constant of its type in the source holds the address
of a function and a zero in the executable. As in tools/shared_struct.py a source is changed only if it still matches in all
versions. Without --write nothing is changed.
"""
import argparse
import re
import struct
import sys

import check_sources
import compare_obj
import object_flow
import shared_struct
import shared_struct_write
import source_types
import symbols

ROOT = shared_struct.ROOT
CONSTANTS = re.compile(r"^[ \t]*(?:extern\s+)?(?:\"C\"\s+)?(?:const\s+)?(?:struct\s+)?(\w+)\s+(?:const\s+)?(D_[0-9A-F]{8}[^;(){}]*);", re.M)


class Pointer:
    """What shared_struct_write.Source needs to know of the header."""
    name, header, start, base = "MethodPointer", "game/types.h", 0, None
    size = 8
    items = [(0, 4, "const void *", "function"), (4, 4, "s32", "adjustment")]
    find = shared_struct_write.Header.find


def is_method(retail, functions, address):
    """The constant at this address is {function, 0}, or {0, 0}: no method."""
    try:
        function, adjustment = struct.unpack("<Ii", retail.bytes(address, 8))
    except (struct.error, TypeError, ValueError):
        return None
    if adjustment != 0:
        return False
    return function in functions or (None if function == 0 else False)


def candidates(paths, checker, retail, functions):
    """{path: (Types, {struct id})}: the structs that stand for a pointer to a method."""
    result = {}
    for path, types in source_types.load(paths, checker).items():
        text = path.read_text(encoding="utf-8", errors="replace")
        constants = {}
        for m in CONSTANTS.finditer(text):
            for name in re.findall(r"D_([0-9A-F]{8})\b(?!\s*\[)", m.group(2)):
                constants.setdefault(m.group(1), set()).add(is_method(retail, functions, int(name, 16)))
        found = set()
        for number, entry in types.structs.items():
            names = {entry.get("name"), *entry.get("typedefs", ())}
            kinds = set().union(*(constants.get(n, set()) for n in names))
            members = types.members(entry)
            if entry.get("size") == 8 and entry.get("path") == path.name and not types.has_code(entry) and \
                    [(o, types.size(k)) for o, _, k in members] == [(0, 4), (4, 4)] and True in kinds and False not in kinds:
                found.add(number)
        if found:
            result[path] = types, found
    return result


class Join:
    """The part of shared_struct.Join that Source uses, for a struct that is not a class of the game."""

    def __init__(self, checker, types, ties):
        self.checker, self.types, self.ties, self.known_uses = checker, types, ties, {}
        self.target = shared_struct.Target("MethodPointer", "MethodPointer")
        self.functions = {}

    @staticmethod
    def parameters(_):
        return {}

    view = shared_struct.Join.view
    is_vector = staticmethod(shared_struct.Join.is_vector)
    written = staticmethod(shared_struct.Join.written)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--area")
    parser.add_argument("--not-area")
    parser.add_argument("--write", action="store_true")
    parser.add_argument("--jobs", type=int)
    args = parser.parse_args()
    retail = compare_obj.Retail(compare_obj.BASEROM)
    functions = {symbols.base_address_of(name) for name in object_flow.program().functions}
    paths = [p for p in shared_struct.all_sources() if re.search(r"\bstruct\b", text := p.read_text(encoding="utf-8")) and
             re.search(r"\bD_[0-9A-F]{8}\b", text)]
    with check_sources.Checker(jobs=args.jobs) as checker:
        found = candidates(shared_struct_write.in_areas(paths, args), checker, retail, functions)
        join = Join(checker, {p: t for p, (t, _) in found.items()},
                    {p: {s: {"MethodPointer"} for s in structs} for p, (_, structs) in found.items()})
        changed = left = 0

        def one(path):
            return path, *shared_struct_write.attempt(join, Pointer(), path)
        for path, text, reason in checker.pool.map(one, sorted(found)):
            if text is None:
                left += 1
                print(f"left as it was: {path.relative_to(ROOT).as_posix()}: {reason}")
                continue
            changed += 1
            if args.write:
                path.write_text(text, encoding="utf-8", newline="\n")
    print(f"MethodPointer: {changed} source(s) {'changed' if args.write else 'would change'}, {left} left as they were")


if __name__ == "__main__":
    sys.exit(main())
