"""The structs and the types of all parameters and variables in the sources, as the compiler sees them.

usage: python3 tools/source_types.py FILE ...      prints them (Linux / WSL)

tools/shared_struct.py uses it. Each source is compiled once more with debugging information (DWARF 2), which lists every
struct with the offset and type of each member and every function with its parameters and local variables. So nothing has to
be parsed: typedefs, macros, base classes and version switches come out right. The result is kept in build/source_types/ and
made again for a source that changed, or whose headers did.
"""
import hashlib
import os
import pathlib
import pickle
import re
import struct
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import check_sources  # noqa: E402

ROOT = check_sources.ROOT
CACHE = ROOT / "build" / "source_types"
TAGS = {0x01: "array", 0x02: "class", 0x04: "enum", 0x05: "parameter", 0x0B: "block", 0x0D: "member", 0x0F: "pointer",
        0x10: "reference", 0x11: "unit", 0x13: "struct", 0x15: "code", 0x16: "typedef", 0x17: "union", 0x1C: "base",
        0x1F: "method pointer", 0x21: "range", 0x24: "basic", 0x26: "const", 0x2E: "function", 0x34: "variable",
        0x35: "volatile"}
NAMES = {0x03: "name", 0x0B: "size", 0x2F: "bound", 0x34: "artificial", 0x38: "at", 0x3A: "file", 0x3B: "line",
         0x3C: "declared", 0x49: "type", 0x3E: "encoding", 0x31: "origin", 0x47: "of", 0x2007: "linkage", 0x4C: "virtual"}


def sections(data):
    offset, size, count, names = struct.unpack_from("<I", data, 32)[0], *struct.unpack_from("<HHH", data, 46)
    headers = [struct.unpack_from("<10I", data, offset + k * size) for k in range(count)]
    text = headers[names]
    result = {}
    for h in headers:
        start = text[4] + h[0]
        result[data[start:data.index(b"\0", start)].decode()] = data[h[4]:h[4] + h[5]] if h[1] != 8 else b""
    return result


def leb(data, at):
    value = shift = 0
    while True:
        byte = data[at]
        at += 1
        value |= (byte & 0x7F) << shift
        shift += 7
        if byte < 0x80:
            return value, at


def text_at(data, at):
    end = data.index(b"\0", at)
    return data[at:end].decode("utf-8", "replace"), end + 1


def abbreviations(data):
    table, at = {}, 0
    while at < len(data):
        code, at = leb(data, at)
        if not code:
            break
        tag, at = leb(data, at)
        children, at, fields = data[at], at + 1, []
        while True:
            name, at = leb(data, at)
            form, at = leb(data, at)
            if not name and not form:
                break
            fields.append((NAMES.get(name), form))
        table[code] = TAGS.get(tag, hex(tag)), children, fields
    return table


def file_table(data):
    """Names of the files in .debug_line, for `decl_file` (counted from 1)."""
    at, names = 15 + data[14] - 1, [None]
    while data[at]:
        at = text_at(data, at)[1]
    at += 1
    while data[at]:
        name, at = text_at(data, at)
        for _ in range(3):
            at = leb(data, at)[1]
        names.append(name)
    return names


def entries(data):
    """The debugging information of an object as {offset: entry}; an entry is a dict with `tag` and `children`."""
    parts = sections(data)
    info, strings = parts.get(".debug_info", b""), parts.get(".debug_str", b"")
    if not info:
        return {}, {"children": []}, [None]
    table = abbreviations(parts[".debug_abbrev"])
    found, at, top = {}, 11, {"tag": "file", "children": []}
    stack = [top]
    while at < len(info):
        start = at
        code, at = leb(info, at)
        if not code:
            if len(stack) > 1:
                stack.pop()
            continue
        tag, children, fields = table[code]
        entry = {"tag": tag, "children": [], "id": start}
        for name, form in fields:
            if form == 0x08:
                value, at = text_at(info, at)
            elif form == 0x0E:
                value, at = text_at(strings, struct.unpack_from("<I", info, at)[0])[0], at + 4
            elif form in (0x0B, 0x0C, 0x11):
                value, at = info[at], at + 1
            elif form in (0x05, 0x12):
                value, at = struct.unpack_from("<H", info, at)[0], at + 2
            elif form in (0x01, 0x06, 0x13, 0x10):
                value, at = struct.unpack_from("<I", info, at)[0], at + 4
            elif form in (0x07, 0x14):
                value, at = struct.unpack_from("<Q", info, at)[0], at + 8
            elif form in (0x0D, 0x0F, 0x15):
                value, at = leb(info, at)
            elif form in (0x0A, 0x09, 0x03, 0x04):
                if form == 0x0A:
                    size, at = info[at], at + 1
                elif form == 0x03:
                    size, at = struct.unpack_from("<H", info, at)[0], at + 2
                elif form == 0x04:
                    size, at = struct.unpack_from("<I", info, at)[0], at + 4
                else:
                    size, at = leb(info, at)
                value, at = info[at:at + size], at + size
                if name == "at":
                    value = leb(value, 1)[0] if value[0] in (0x23, 0x10) else None
            else:
                raise ValueError(f"form {form:#x}")
            if name:
                entry[name] = value
        found[start] = entry
        stack[-1]["children"].append(entry)
        if children:
            stack.append(entry)
    return found, top, file_table(parts[".debug_line"]) if parts.get(".debug_line") else [None]


class Types:
    """The types of one source."""

    def __init__(self, path, data=None):
        self.path = path
        if data is None:                        # filled from the cache
            return
        self.found, top, files = entries(data)
        self.structs, self.functions = {}, []
        unit = top["children"][0]["children"] if top["children"] else []
        for entry in self.found.values():
            if entry["tag"] in ("struct", "class", "union") and not entry.get("declared"):
                self.structs[entry["id"]] = entry
                entry["path"] = files[entry["file"]] if entry.get("file") and entry["file"] < len(files) else None
        for entry in self.structs.values():
            entry["tagged"] = "name" in entry and not entry["name"].startswith("$_")
        for entry in self.found.values():
            if entry["tag"] == "typedef" and entry.get("type") in self.structs and not entry["name"].startswith("$_"):
                self.structs[entry["type"]].setdefault("name", entry["name"])
                self.structs[entry["type"]].setdefault("typedefs", []).append(entry["name"])
        for entry in unit:
            self.add_function(entry)
        for entry in self.found.values():       # what a file without debugging tags of its own names (`$_0`) has no name
            if str(entry.get("name", "")).startswith("$_") or entry.get("name") == ".":
                entry.pop("name")

    def add_function(self, entry):
        if entry["tag"] != "function" or entry.get("declared"):
            return
        data = dict(self.found.get(entry.get("of") or entry.get("origin"), {}))
        data.update({k: v for k, v in entry.items() if k != "children"})
        function = {"name": data.get("name"), "linkage": data.get("linkage"), "line": data.get("line"),
                    "parameters": [], "locals": [], "type": data.get("type")}
        origin = self.found.get(entry.get("origin"), {})

        def walk(children):
            for child in children:
                if child["tag"] in ("parameter", "variable"):
                    child = dict(self.found.get(child.get("origin"), {}), **child)
                    if child["tag"] == "parameter" and children is parameters:
                        function["parameters"].append((child.get("name"), child.get("type")))
                    elif child.get("name"):
                        function["locals"].append((child["name"], child.get("type")))
                elif child["tag"] == "block":
                    walk(child["children"])
        parameters = entry["children"] or origin.get("children", [])
        walk(parameters)
        self.functions.append(function)

    def plain(self, type_id):
        """The entry of a type without typedef, const and volatile."""
        entry = self.found.get(type_id)
        while entry and entry["tag"] in ("typedef", "const", "volatile"):
            entry = self.found.get(entry.get("type"))
        return entry

    def pointee(self, type_id):
        """The struct that a pointer or a reference points to, or None."""
        entry = self.plain(type_id)
        if entry and entry["tag"] in ("pointer", "reference"):
            target = self.plain(entry.get("type"))
            if target and target["id"] in self.structs:
                return target
        return None

    def step(self, type_id):
        """How many bytes `pointer + 1` goes on."""
        entry = self.plain(type_id)
        if entry is None or entry["tag"] not in ("pointer", "reference") or not entry.get("type"):
            return 1
        return self.size(entry["type"]) or 1

    def size(self, type_id):
        entry = self.plain(type_id)
        if entry is None:
            return 0
        if entry["tag"] in ("pointer", "reference"):
            return 4
        if entry["tag"] == "array":
            return self.size(entry.get("type")) * self.length(entry)
        return entry.get("size", 0)

    @staticmethod
    def length(entry):
        total = 1
        for child in entry["children"]:
            if child["tag"] == "range":
                bound = child.get("bound", 0)
                total *= 0 if bound == 0xFFFFFFFF else bound + 1
        return total

    def text(self, type_id, name=""):
        """The type as it is written in C, around a name."""
        entry = self.found.get(type_id)
        gap = " " if name and not name.startswith("[") else ""
        if entry is None:
            return "void" + gap + name
        tag = entry["tag"]
        if tag in ("pointer", "reference"):
            target = self.found.get(entry.get("type"))
            mark = "*" if tag == "pointer" else "&"
            if target and target["tag"] in ("code", "array"):
                return self.text(entry["type"], f"({mark}{name})")
            return self.text(entry.get("type"), mark + name)
        if tag == "array":
            lengths = [c.get("bound", 0) + 1 for c in entry["children"] if c["tag"] == "range"]
            return self.text(entry.get("type"), name + "".join(f"[{n}]" for n in lengths))
        if tag == "code":
            arguments = [self.text(c.get("type")) for c in entry["children"] if c["tag"] == "parameter"]
            return self.text(entry.get("type"), f"{name}({', '.join(arguments)})")
        if tag in ("const", "volatile"):
            target = self.found.get(entry.get("type"))
            if target and target["tag"] == "pointer":
                return self.text(entry["type"], f"{tag} {name}".strip())
            return f"{tag} {self.text(entry.get('type'), name)}"
        return (entry.get("name") or "?") + gap + name

    def members(self, entry, inside=0):
        """[(offset, name, type)] of a struct in order, with those of its base classes (their names stay plain)."""
        result = []
        for child in entry["children"]:
            if child["tag"] == "base":
                base = self.plain(child.get("type"))
                if base:
                    result += self.members(base, inside + (child.get("at") or 0))
            elif child["tag"] == "member" and child.get("at") is not None:
                result.append((inside + child["at"], child.get("name"), child.get("type")))
        return result

    def has_code(self, entry):
        """A class with functions or a base: more than a plain struct."""
        return any(c["tag"] == "base" or c["tag"] == "function" and not c.get("artificial")
                   and c.get("name") not in ("operator=", entry.get("name"), None) or c["tag"] == "function" and c.get("line")
                   and c.get("name") == entry.get("name") for c in entry["children"])


def included(path, seen):
    """All headers of a source, with their dates."""
    try:
        text = path.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return
    for name in check_sources.INCLUDE.findall(text):
        for target in (path.parent / name, ROOT / "include" / name):
            if target not in seen and target.is_file():
                seen[target] = target.stat().st_mtime_ns
                included(target, seen)


def key_of(path):
    headers = {}
    included(path, headers)
    own = path.stat()
    return hashlib.md5(repr((own.st_mtime_ns, own.st_size, sorted((str(p), t) for p, t in headers.items()),
                             pathlib.Path(__file__).stat().st_size)).encode()).hexdigest()


def load(paths, checker):
    """{path: Types} of these sources; files that do not compile are left out."""
    CACHE.mkdir(parents=True, exist_ok=True)
    result = {}

    def one(path):
        kept, key = CACHE / f"{path.stem}.pickle", key_of(path)
        if kept.exists():
            with kept.open("rb") as file:
                if pickle.load(file) == key:
                    types = Types(path)
                    types.found, types.structs, types.functions = pickle.load(file)
                    return path, types
        obj, _ = checker.compile(path, None, checker.versions[0], ("-gdwarf-2",))
        if obj is None:
            return path, None
        types = Types(path, obj.read_bytes())
        check_sources.shutil.rmtree(obj.parent, ignore_errors=True)
        part = kept.with_suffix(f".{os.getpid()}")
        with part.open("wb") as file:
            pickle.dump(key, file)
            pickle.dump((types.found, types.structs, types.functions), file)
        part.replace(kept)
        return path, types

    for path, types in checker.pool.map(one, paths):
        if types:
            result[path] = types
    return result


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    with check_sources.Checker() as checker:
        for path, types in load([pathlib.Path(a).resolve() for a in sys.argv[1:]], checker).items():
            print(path)
            for entry in types.structs.values():
                print(f"  {entry['tag']} {entry.get('name')} 0x{entry.get('size', 0):X} {entry['path']}:{entry.get('line')}"
                      f"{' (class with code)' if types.has_code(entry) else ''}")
                for at, name, kind in types.members(entry):
                    print(f"    0x{at:X}  {types.text(kind, name or '?')}")
            for function in types.functions:
                print(f"  {function['name']} {function['linkage'] or ''}")
                for what in ("parameters", "locals"):
                    print(f"    {what}: " + ", ".join(types.text(kind, name or "") for name, kind in function[what]))


if __name__ == "__main__":
    main()
