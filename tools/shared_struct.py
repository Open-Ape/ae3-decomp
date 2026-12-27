"""Joins the local structs and M2C_FIELD accesses that describe one object into one struct in a shared header.

usage: python3 tools/shared_struct.py CLASS                             what all sources and the machine code say about it
       python3 tools/shared_struct.py CLASS --write HEADER [--name N]   writes the header and changes the sources
       python3 tools/shared_struct.py CLASS --fields LIST.tsv --write   gives names to its fields, in all sources
       python3 tools/shared_struct.py --most-used [N]                   the classes with the most local structs

CLASS is one of
       AntLionEntity, D_006B4188     a class with a table of virtual functions: its name or the name of its table
       --constructor FUNCTION        the class whose object this function makes
       --functions F:0,G:1,... --name N     a struct without a table: functions and which parameter (from 0) points to it
       --at D_00712345 --name N      an object with a fixed address

docs/contributing/shared_structs.md explains the tables that it prints and how to go on from there. Linux / WSL.
"""
import argparse
import collections
import pathlib
import pickle
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import check_sources  # noqa: E402
import object_flow  # noqa: E402
import source_text  # noqa: E402
import source_types  # noqa: E402
import symbols  # noqa: E402

sys.modules.setdefault("shared_struct", sys.modules[__name__])      # shared_struct_write.py imports it by this name

ROOT = symbols.ROOT
LIST = ROOT / "config" / "shared_types.tsv"
SOLVED = ROOT / "build" / "object_flow_solved.pickle"
INDEX = ROOT / "build" / "source_index.pickle"
BASIC = {"s8": 1, "u8": 1, "s16": 2, "u16": 2, "s32": 4, "u32": 4, "f32": 4, "s64": 8, "u64": 8, "f64": 8, "s128": 16,
         "u128": 16, "SimdVector": 16, "b8": 1}
WRITTEN = {"char": "char", "signed char": "s8", "unsigned char": "u8", "short": "s16", "short int": "s16",
           "short unsigned int": "u16", "int": "s32", "unsigned int": "u32", "long int": "s64", "long unsigned int": "u64",
           "long long int": "s64", "long long unsigned int": "u64", "float": "f32", "double": "f64", "bool": "b8", "_Bool": "b8"}
FROM_CODE = {"lb": "s8", "lbu": "u8", "sb": "u8", "lh": "s16", "lhu": "u16", "sh": "s16", "lw": "s32", "lwu": "u32",
             "sw": "s32", "lwc1": "f32", "swc1": "f32", "ld": "s64", "sd": "s64", "lq": "SimdVector", "sq": "SimdVector",
             "lqc2": "SimdVector", "sqc2": "SimdVector"}
PLACEHOLDER = re.compile(r"^(?:_?pad\w*|(?:unk|unknown|field|word|member|value|gap|fill|space|at|off|[a-z]|_)_?"
                         r"(?:0x[0-9A-Fa-f]+|[0-9A-F]{1,5}|(?=[a-f]*\d)[0-9a-f]{1,5})(?:_\w+)?|[a-z]|data|raw|bytes|reserved\w*|"
                         r"unused\w*|dummy\w*|unk\w?)$")
FILLER = re.compile(r"^_*(?:pad|gap|fill|filler|padding)_?(?:0x)?[0-9A-Fa-f_]*$")
M2C = re.compile(r"\bM2C_FIELD\s*\(\s*(\w+)\s*,\s*([^,()]*?(?:\([^()]*\)[^,()]*)*?)\s*\*\s*,\s*(-?(?:0x)?[0-9A-Fa-f]+)\s*\)")
RAW = re.compile(r"\*\s*\(\s*((?:const |struct |unsigned |signed |volatile )*\w+(?: ?\*)*?) ?\*\s*\)\s*\(\s*"
                 r"(\(\s*(?:u8|s8|char|unsigned char)\s*\*\s*\)\s*)?(\w+)\s*\+\s*(0x[0-9A-Fa-f]+|\d+)\s*\)")


# ------------------------------------------------------------------------------------------ what the sources contain

def all_sources():
    return [p for p in sorted((ROOT / "src").rglob("*")) if p.suffix in (".c", ".cpp") and
            p.relative_to(ROOT / "src").parts[0] not in ("lib", "asm")]


class Index:
    """Which source defines a function (by its name in asm/)."""

    def __init__(self, functions):
        self.path, self.names = {}, collections.defaultdict(list)
        self.by_address = {symbols.base_address_of(n): n for n in functions}
        kept = {}
        if INDEX.exists():
            with INDEX.open("rb") as file:
                kept = pickle.load(file)
        fresh = {}
        for path in all_sources():
            stat = path.stat()
            key = (stat.st_mtime_ns, stat.st_size)
            entry = kept.get(str(path))
            if entry is None or entry[0] != key:
                entry = key, self.read(path)
            fresh[str(path)] = entry
            for name in entry[1]:
                name = self.asm_name(name)
                if name in functions:
                    self.path.setdefault(name, path)
                    self.names[path].append(name)
        if fresh != kept:
            INDEX.parent.mkdir(exist_ok=True)
            with INDEX.open("wb") as file:
                pickle.dump(fresh, file)

    def asm_name(self, name):
        """The name of a function in asm/ for its name in an object (C++ names are encoded there)."""
        return self.by_address.get(symbols.base_address_of(name), name) if name else None

    @staticmethod
    def read(path):
        text = path.read_text(encoding="utf-8", errors="replace")
        names = set(re.findall(r"\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*(?:const\s*)?(?:throw\s*\(\s*\)\s*)?(?::[^;{}]*)?\{", text))
        names -= {"if", "for", "while", "switch", "return", "sizeof"}
        names |= set(re.findall(r"asm\s*\(\s*\"(\w+)\"\s*\)", text)) & {path.stem}
        if path.suffix == ".cpp":
            for owner, name in re.findall(r"\b(\w+)::(~?\w+)\s*\(", text):
                names |= {n for n in encoded().get(owner, ())}
            for owner in re.findall(r"\b(?:struct|class)\s+(\w+)[^;{]*\{", text):
                names |= {n for n in encoded().get(owner, ())}
        names.add(path.stem)
        return names


_encoded = None


def encoded():
    """{class: [encoded names of its functions]} from config/cpp_symbols*.txt."""
    global _encoded
    if _encoded is None:
        _encoded = collections.defaultdict(list)
        for name in symbols.named_addresses():
            m = re.match(r"_ZNK?(\d+)", name)
            if m:
                _encoded[name[m.end():m.end() + int(m.group(1))]].append(name)
    return _encoded


# ------------------------------------------------------------------------------------------ the class that is looked at

class Target:
    """The class or struct: its key among the types of object_flow, its name in C, its size and its base."""

    def __init__(self, key, name, header=None):
        self.key, self.name, self.header = key, name, header


def registry():
    """{key: Target} of all structs that have a shared header: the classes in include/game/ whose name has a table, and
    config/shared_types.tsv for the others."""
    result = {}
    for path in sorted((ROOT / "include" / "game").rglob("*.h")):
        text = path.read_text(encoding="utf-8")
        for name in re.findall(r"^(?:typedef )?struct (\w+)(?: : \w+)? \{", text, re.M):
            table = name + "_vtable"
            if table in symbols.named_addresses():
                result.setdefault(table, Target(table, name, path.relative_to(ROOT / "include").as_posix()))
    if LIST.exists():
        for line in LIST.read_text(encoding="utf-8").splitlines()[1:]:
            name, header, key = line.split("\t")[:3]
            result[key if not re.search(r":\d", key) else name] = Target(key if not re.search(r":\d", key) else name, name,
                                                                         header)
    return result


def fields_of(target):
    """[(offset, size, type, name)] in the macro NAME_FIELDS of a header that this tool has written."""
    text = (ROOT / "include" / target.header).read_text(encoding="utf-8")
    m = re.search(rf"#define {target.name}_FIELDS \\\n((?:.*\\\n)*.*)\n", text)
    return fields_in(m.group(1)) if m else []


def fields_in(text):
    """[(offset, size, type, name)] of the members in lines as this tool writes them, with the offset in a comment."""
    result = []
    for line in text.split("\n"):
        f = re.match(r"\s*(.*?)\s*(\*?)(\w+)((?:\[\d+\])*);\s*/\* 0x([0-9A-F]+)", line)
        if f:
            kind = f.group(1) + (" *" if f.group(2) else "") + f.group(4)
            size = 4 if f.group(2) else BASIC.get(f.group(1), 32)
            for length in re.findall(r"\d+", f.group(4)):
                size *= int(length)
            result.append((int(f.group(5), 16), size, kind, f.group(3)))
        elif upper := re.match(r"\s*(\w+)_FIELDS\b", line):
            result += next((fields_of(t) for t in registry().values() if t.name == upper.group(1)), [])
    return result


def seeds_in_list():
    """{name: [(function, parameter)]} of the structs without a table in config/shared_types.tsv."""
    result = {}
    if LIST.exists():
        for line in LIST.read_text(encoding="utf-8").splitlines()[1:]:
            name, _, key = line.split("\t")[:3]
            if re.search(r":\d", key):
                result[name] = parse_functions(key)
    return result


def parse_functions(text):
    result = []
    for part in text.replace(" ", ",").split(","):
        if part:
            name, _, place = part.partition(":")
            result.append((name, int(place or 0)))
    return result


def solved(seeds):
    """object_flow's program with all types, from build/ if nothing has changed."""
    program = object_flow.program()
    stamp = (object_flow.CACHE.stat().st_mtime_ns, repr(sorted(seeds.items())))
    if SOLVED.exists():
        with SOLVED.open("rb") as file:
            if pickle.load(file) == stamp:
                program.param, program.field, program.result, program.local, program.fixed, program.made, program.sure = \
                    pickle.load(file)
                return program
    program.solve(seeds)
    with SOLVED.open("wb") as file:
        pickle.dump(stamp, file)
        pickle.dump((program.param, program.field, program.result, program.local, program.fixed, program.made,
                     program.sure), file)
    return program


# ------------------------------------------------------------------------------------------ joining

class Field:
    """What is known about one offset."""

    def __init__(self, offset):
        self.offset = offset
        self.views = collections.Counter()              # (type as written, size): sources
        self.names = collections.Counter()
        self.readers, self.writers, self.code = set(), set(), collections.Counter()
        self.points_to = None
        self.to_itself = 0


class Join:
    def __init__(self, target, program, index, checker, known):
        self.target, self.program, self.index, self.checker, self.known = target, program, index, checker, known
        self.fields = {}
        self.ties = {}              # path: {struct id: name of the type}
        self.types = {}             # path: source_types.Types
        self.open = []              # functions that also get the object, but others as well
        self.known_uses = {}
        self.own_functions = set()  # functions that load or store through the object
        self.functions = self.find_functions()

    def at(self, offset):
        return self.fields.setdefault(offset, Field(offset))

    def is_mine(self, found):
        """The offset inside our class for a set of types, or None. A class derived from ours counts for our part of it."""
        one = self.program.resolve(found)
        if not one:
            return None
        if one[0] == self.target.key:
            return one[1]
        if one[0] in self.program.classes and self.target.key in self.program.ancestors(one[0]):
            size = self.size()
            return one[1] if size and one[1] < size else None
        return None

    def size(self):
        return self.program.size(self.target.key) if self.target.key in self.program.classes else None

    def base(self):
        """(Target of the base class with a header or None, offset where our own fields begin)."""
        data = self.program.classes.get(self.target.key)
        key = data and data["base"]
        if key == "Entity_vtable":
            return Target(key, "Entity", "game/entity.h"), 0x58
        if key and key in self.known and fields_of(self.known[key]):
            return self.known[key], max(o + s for o, s, _, _ in fields_of(self.known[key]))
        return None, 0

    def find_functions(self):
        """{(function, parameter): offset} of all parameters that point into our object."""
        result = {}
        for (name, place), found in self.program.param.items():
            offset = self.is_mine(found)
            if offset is not None and name in self.program.functions and self.program.is_for(name, place):
                result[(name, place)] = offset
        return result

    def handed_on(self):
        """{offset: {"function:parameter"}}: places inside the object whose address is passed to a function."""
        result, size = collections.defaultdict(set), self.size()
        for key in self.program.below(self.target.key):
            for offset, where in self.program.typed()[1].get(key, ()):
                if key == self.target.key or size and offset < size:
                    result[offset].add(where)
        return result

    def read_code(self):
        size = self.size()
        for key in self.program.below(self.target.key):
            if key != self.target.key and not size:
                continue
            for inside, function, op, indexed, count in self.program.typed()[0].get(key, ()):
                if inside < 0 or key != self.target.key and inside >= size:
                    continue
                field = self.at(inside)
                field.code[op + ("+i" if indexed else "")] += count
                path = self.index.path.get(function)
                (field.writers if op[0] == "s" else field.readers).add(path.stem if path else function)
                if key == self.target.key:
                    self.own_functions.add(function)
        for offset, field in self.fields.items():
            found = self.program.resolve(self.program.field.get((self.target.key, offset), ()))
            if found and found[1] == 0:
                field.points_to = found[0]

    # -- sources

    def read_sources(self):
        paths = {self.index.path[name] for name, _ in self.functions if name in self.index.path}
        paths |= {self.index.path[name] for name in self.own_functions if name in self.index.path}
        self.types = source_types.load(sorted(paths), self.checker)
        for path, types in self.types.items():
            self.ties[path] = self.tie(path, types)
            for struct, tied in self.ties[path].items():
                if tied == {self.target.key}:
                    self.add_struct(types, types.structs[struct])
            self.add_casts(path, types)

    def tie(self, path, types):
        """{struct id: {keys of the classes it stands for}} for the structs of one source."""
        ties = collections.defaultdict(set)
        by_name = {n: s["id"] for s in types.structs.values() for n in [s.get("name"), *s.get("typedefs", ())] if n}

        def note(struct, found):
            one = self.program.resolve(found)
            if one and one[1] == 0 and struct is not None and not one[0].startswith("&"):
                ties[struct].add(one[0])

        for name, parameters in self.parameters(types).items():
            for place, (_, kind) in enumerate(parameters):
                target = types.pointee(kind)
                if target and self.program.is_for(name, place):
                    note(target["id"], self.program.param.get((name, place), ()))
        text = path.read_text(encoding="utf-8", errors="replace")
        for m in re.finditer(r"\b(\w+)\s*\(([^(){};]*)\)\s*(?:throw\s*\(\)\s*)?;", text):
            name = self.index.asm_name(m.group(1))
            if name not in self.program.functions:
                continue
            place = 0
            for part in m.group(2).split(","):
                if re.search(r"\b(f32|float|f64|double)\b(?!.*\*)", part):
                    continue
                pointer = re.match(r"\s*(?:const\s+)?(?:struct\s+)?(\w+)\s*(?:const\s*)?[*&]\s*\w*\s*$", part)
                if pointer and pointer.group(1) in by_name and self.program.is_for(name, place):
                    note(by_name[pointer.group(1)], self.program.param.get((name, place), ()))
                place += 1
        for _ in range(4):
            before = sum(map(len, ties.values()))
            for struct in list(ties):
                if len(ties[struct]) != 1:
                    continue
                key = next(iter(ties[struct]))
                for offset, _, kind in types.members(types.structs[struct]):
                    target = types.pointee(kind)
                    if target:
                        note(target["id"], self.program.field.get((key, offset), ()))
            if sum(map(len, ties.values())) == before:
                break
        return {struct: self.nearest(keys) for struct, keys in ties.items()}

    def nearest(self, keys):
        """A struct that stands for a class and for one it is derived from stands for the derived one."""
        keys = set(keys)
        return {k for k in keys if not any(o != k and k in self.program.ancestors(o) for o in keys
                                           if o in self.program.classes)} or keys

    def parameters(self, types):
        """{function name in asm/: [(name, type)] without the parameters that travel in float registers}."""
        result = {}
        for function in types.functions:
            name = self.index.asm_name(function["linkage"] or function["name"])
            if name not in self.program.functions:
                continue
            result[name] = [(n, t) for n, t in function["parameters"]
                            if (types.plain(t) or {}).get("name") not in ("float", "double")]
            returned = types.plain(function["type"])
            if returned and returned["id"] in types.structs and types.size(returned["id"]) > 16:
                result[name].insert(0, (None, None))
        return result

    def add_struct(self, types, struct):
        for offset, name, kind in types.members(struct):
            if name is None or FILLER.match(name) or name.startswith("_vptr"):
                continue
            self.add_member(types, offset, name, kind, 1)
            target = types.pointee(kind)
            if target and target["id"] == struct["id"]:
                self.at(offset).to_itself += 1

    def add_member(self, types, offset, name, kind, votes):
        view = self.view(types, kind)
        field = self.at(offset)
        field.views[view] += votes
        field.names[name] += votes
        entry = types.plain(kind)
        if view[0].startswith("?") and entry["id"] in types.structs:    # a struct inside: its members count as well
            for inner, other, part in types.members(entry):
                if other and not FILLER.match(other):
                    self.add_member(types, offset + inner, name if PLACEHOLDER.match(other) and inner == 0 else
                                    f"{name}_{other}", part, votes / 2)

    def add_casts(self, path, types):
        """M2C_FIELD(object, type *, offset) and *(type *)(object + offset) for the parameters that are our object."""
        text = path.read_text(encoding="utf-8", errors="replace")
        for name, parameters in self.parameters(types).items():
            for place, (variable, kind_of) in enumerate(parameters):
                offset = self.functions.get((name, place))
                if offset is None or variable is None:
                    continue
                for held, kind, at in casts(text, {variable: types.step(kind_of)}):
                    if offset + at >= 0 and not kind.startswith("M2C_UNK"):
                        self.at(offset + at).views[self.written(kind)] += 0.5

    @staticmethod
    def written(kind):
        kind = re.sub(r"\s*\*", "*", re.sub(r"\*\s*const$", "*", kind.replace("volatile", "").strip())).strip()
        kind = {"unsigned": "u32", **WRITTEN}.get(kind.removeprefix("const "), kind)
        if kind.endswith("*"):
            return ("const char *" if kind == "const char*" else "char *" if kind == "char*" else "void *"), 4
        kind = {"M2C_UNK8": "s8", "M2C_UNK16": "s16", "M2C_UNK": "s32", "M2C_UNK32": "s32", "M2C_UNK64": "s64",
                "M2C_UNK128": "SimdVector", "s128": "SimdVector", "u128": "SimdVector", "v4sf": "SimdVector",
                "Vec4": "SimdVector", "bool": "b8", "_Bool": "b8", "float": "f32", "int": "s32"}.get(kind, kind)
        return kind, BASIC.get(kind, 0)

    def view(self, types, kind):
        """(type for the header, size) of a member: basic types by their short names, pointers to local structs as void *,
        everything that is 128 bits wide as a vector."""
        entry = types.plain(kind)
        size = types.size(kind)
        if entry is None:
            return "void *", 4
        if entry["tag"] in ("pointer", "reference"):
            target = types.plain(entry.get("type"))
            if target is None:
                return "void *", 4
            if target["tag"] == "basic":
                text = types.text(entry.get("type"))
                const = "const " if text.startswith("const") else ""
                return f"{const}{WRITTEN.get(target['name'], 'void')} *", 4
            if target["id"] in types.structs and target.get("path") == types.path.name and target.get("tagged") and \
                    not VAGUE.match(target["name"]):
                return f"struct {target['name']} *", 4
            return "void *", 4
        if entry["tag"] == "enum":
            return "s32", 4
        if entry["tag"] == "array":
            inner, one = self.view(types, entry["type"])
            if one and "?" not in inner:
                lengths = "".join(f"[{c.get('bound', -1) + 1}]" for c in entry["children"] if c["tag"] == "range")
                base, _, rest = inner.partition("[")
                return base + lengths + ("[" + rest if rest else ""), size
            return f"?{types.text(kind)}", size
        if entry["id"] in types.structs:
            members = types.members(entry)
            if size == 16 and (entry["path"] is None or len(members) == 1 or self.is_vector(types, members)):
                return "SimdVector", 16
            if size == 32 and [self.view(types, k)[0] for _, _, k in members] in (["SimdVector"] * 2, ["SimdVector[2]"]):
                return "SimdOctaword", 32       # a name of up to 32 letters
            return "?" + str(entry.get("name")), size
        if entry.get("name") == "__unknown__" or size == 16:
            return "SimdVector", 16
        return WRITTEN.get(entry.get("name"), "s32"), size

    @staticmethod
    def is_vector(types, members):
        kinds = [(types.plain(k) or {}).get("name") for _, _, k in members]
        return kinds in (["float"] * 4, ["int"] * 4) and [n for _, n, _ in members][0] in ("x", "a", "r", "x0", "v0")

    # -- the struct

    def layout(self):
        """[(offset, size, type, name, Field)] in order, without overlaps; what does not fit is in self.clashes."""
        _, start = self.base()
        below = [self.program.size(t) for t in self.program.below(self.target.key)] if self.size() is None else []
        limit = self.size() or min([size for size in below if size], default=1 << 20)
        choices = []
        for offset, field in self.fields.items():
            if offset < start or offset >= limit:
                continue
            widths = {object_flow.SIZES[op.split("+")[0]] for op in field.code}
            # a pointer: `void *` does not contradict a source that knows more
            pointers = collections.Counter({k: v for (k, _), v in field.views.items() if k.startswith("struct ")})
            best = pointers.most_common(1)[0][0] if pointers else None
            views = collections.Counter()
            for (kind, size), votes in field.views.items():
                views[(best, 4) if best and (kind == "void *" or kind.startswith("struct ")) else (kind, size)] += votes
            named = any(not PLACEHOLDER.match(n) for n in field.names)
            floats = any(op.startswith(("lwc1", "swc1")) for op in field.code)
            seen = False
            for (kind, size), votes in views.items():
                if kind.startswith("?"):
                    if "[" in kind and size and offset + size <= limit:     # an array of structs: only its bytes
                        choices.append((votes / 4, False, offset, size, f"u8[{size}]"))
                    continue
                if not size or offset + size > limit or size % 4 and offset % size and size <= 8:
                    continue
                seen = True
                weight = votes * (1.5 if named else 1)
                if "[" in kind:         # often only space in the source of somebody who needed nothing from there
                    weight *= 0.05 if kind.startswith("u8[") and not any("+i" in op for op in field.code) else 0.4
                if floats and kind in ("s32", "u32"):
                    weight *= 0.2
                if kind == "s32" and any(k.endswith("*") for k, _ in views):
                    weight *= 0.5
                if widths and size <= 16 and size not in widths and "[" not in kind:
                    weight *= 0.1
                choices.append((weight, kind != "void *", offset, size, kind))
            if not seen or widths and all(size not in widths for _, size in field.views):
                op = max(field.code, key=lambda o: (field.code[o], o), default=None)
                if op and op.split("+")[0] in FROM_CODE:
                    kind = "f32" if floats else FROM_CODE[op.split("+")[0]]
                    size = BASIC[kind]
                    if offset % size == 0:
                        choices.append((0.3, True, offset, size, kind))
        choices.sort(key=lambda c: (-c[0], -c[1], c[2], c[3]))
        taken, self.clashes = [], collections.defaultdict(list)
        for weight, _, offset, size, kind in choices:
            if offset + size > limit:
                continue
            other = next((t for t in taken if offset < t[0] + t[1] and t[0] < offset + size), None)
            if other:
                if (offset, kind) != (other[0], other[2]):
                    self.clashes[other[0]].append((offset, kind, weight))
            else:
                taken.append((offset, size, kind))
        base = self.base()[0]
        used, result = {name for _, _, _, name in fields_of(base)} if base else set(), []
        for offset, size, kind in sorted(taken):
            name = self.name_of(self.fields[offset], used)
            used.add(name)
            result.append((offset, size, kind, name, self.fields[offset]))
        return result

    def name_of(self, field, used):
        """The name that most sources use, or unknown_1C."""
        taken = used | KEYWORDS | (ENTITY_NAMES if self.base()[1] == 0x58 else set())
        for name, _ in sorted(field.names.items(), key=lambda e: (-e[1], -len(e[0]))):
            if not PLACEHOLDER.match(name) and name not in taken and len(name) > 1:
                return name
        return f"unknown_{field.offset:X}"


KEYWORDS = {"vtable", "class", "this", "new", "delete", "operator", "template", "virtual", "private", "public", "vt", "vtbl",
            "vtab", "methods"}
ENTITY_NAMES = {"name", "position", "className", "size", "kind", "state", "runsAlways", "references"}
# names of local structs that say nothing about what a pointer points to
VAGUE = re.compile(r"^(?:Obj|Object|Node|Entry|Item|Self|Owner|State|Actor|Data|Info|Thing|Name|Key|Pair|Vec\w*|Matrix|Handle|Rep|"
                   r"Sub|Inner|Outer|Child|Parent|Part|Target|Source|Src|Dst|Block|Record|Row|List|Link|Holder|Head|Hdr|Base|Vt\w*|"
                   r"VT\w*|Methods|Ops|Table|Type|Value|Struct\w*|Unk\w*|[A-Z]\d*|[A-Z][a-z]?|\w*_?[0-9A-F]{4,8}\w*)$")


def casts(text, variables):
    """[(variable, type, offset)] of all M2C_FIELD and pointer casts through one of these variables ({name: size of what it
    points to}, which counts where the pointer is not cast to u8 * first)."""
    result = []
    for m in M2C.finditer(text):
        if m.group(1) in variables:
            result.append((m.group(1), m.group(2), int(m.group(3), 0)))
    for m in RAW.finditer(text):
        if m.group(3) in variables:
            result.append((m.group(3), m.group(1), int(m.group(4), 0) * (1 if m.group(2) else variables[m.group(3)])))
    return result


def report(join, out=sys.stdout):
    """Prints the joined struct."""
    base, start = join.base()
    size = join.size()
    layout = join.layout()
    tied = [(p, t) for p, ties in join.ties.items() for t in ties.values() if join.target.key in t]
    print(f"{join.target.name}: {len(join.functions)} functions get it, {len(join.types)} sources, "
          f"{len(tied)} local structs; size {f'0x{size:X}' if size else 'unknown'}, base "
          f"{base.name if base else (join.program.classes.get(join.target.key) or {}).get('base') or 'none'}", file=out)
    inside = sorted(o for o in join.fields if o < start)
    if inside:
        print(f"fields of the base that are used: " + ", ".join(f"0x{o:X}" for o in inside), file=out)
    print(f"\n{'offset':>7}  {'type':14} {'name':18} {'read':>4} {'write':>5}  code; names; other types", file=out)
    for offset, size, kind, name, field in layout:
        code = " ".join(f"{op}" for op in sorted(field.code))
        names = ", ".join(f"{n} {c}" for n, c in field.names.most_common(6))
        others = [f"{k} {v:g}" for (k, s), v in field.views.most_common() if k != kind]
        others += [f"+0x{o - offset:X}: {k} {w:g}" if o != offset else k for o, k, w in join.clashes.get(offset, [])
                   if o != offset]
        points = f"  -> {object_flow.class_name(field.points_to)}" if field.points_to else ""
        print(f"0x{offset:05X}  {kind:14} {name:18} {len(field.readers):4} {len(field.writers):5}  {code}; {names}"
              + (f"; ALSO {', '.join(others)}" if others else "") + points, file=out)
    embedded = join.handed_on()
    if embedded:
        print("\nparts of the object that functions get by address (objects of their own):", file=out)
        for offset, names in sorted(embedded.items()):
            print(f"0x{offset:05X}  {', '.join(sorted(names)[:8])}{' ...' if len(names) > 8 else ''}", file=out)
    for offset, table in sorted(join.program.inside.get(join.target.key, ())):
        print(f"0x{offset:05X}  has a table of its own: {table}", file=out)


# ------------------------------------------------------------------------------------------ command line

def find_key(args, program, known):
    if args.constructor:
        own = program.own.get((args.constructor, ("p", 0)))
        if own is None:
            own = next((o for (name, _), o in program.own.items() if name == args.constructor), None)
        if own is None:
            sys.exit(f"{args.constructor} stores no table of virtual functions into an object")
        return own, args.name or object_flow.class_name(own)
    if args.functions:
        if not args.name:
            sys.exit("--functions needs --name")
        return args.name, args.name
    if args.at:
        return "&" + args.at, args.name or args.at
    for key in (args.target, f"{args.target}_vtable"):
        if key in program.classes:
            return key, args.name or object_flow.class_name(key)
    for target in known.values():
        if target.name == args.target:
            return target.key, target.name
    sys.exit(f"{args.target} is no class with a table of virtual functions and not in {LIST.name}")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("target", nargs="?")
    parser.add_argument("--constructor")
    parser.add_argument("--functions")
    parser.add_argument("--at")
    parser.add_argument("--name")
    parser.add_argument("--write", nargs="?", const="", metavar="HEADER")
    parser.add_argument("--fields", metavar="LIST")
    parser.add_argument("--most-used", nargs="?", const=40, type=int)
    parser.add_argument("--jobs", type=int)
    parser.add_argument("--area", help="change only sources of these areas (docs/game/files.tsv), with commas")
    parser.add_argument("--not-area", help="change no sources of these areas")
    parser.add_argument("--at-least", type=int, default=0, metavar="N", help="write nothing if fewer sources would change")
    parser.add_argument("--joined", action="store_true", help="check with the options of src/game/ (tools/check_sources.py)")
    parser.add_argument("--dry-run", action="store_true", help="check, but change nothing")
    args = parser.parse_args()
    if not (args.target or args.constructor or args.functions or args.at or args.most_used):
        parser.error("which class?")
    seeds = seeds_in_list()
    if args.functions:
        seeds[args.name] = parse_functions(args.functions)
    known = registry()
    program = solved(seeds)
    index = Index(program.functions)
    with check_sources.Checker(jobs=args.jobs, joined=args.joined) as checker:
        if args.most_used:
            return most_used(program, index, checker, known, args.most_used)
        key, name = find_key(args, program, known)
        target = known.get(key) or Target(key, name)
        join = Join(target, program, index, checker, known)
        join.read_code()
        join.read_sources()
        if args.fields or args.write is not None:
            import shared_struct_write
            return shared_struct_write.run(join, args)
        report(join)


def most_used(program, index, checker, known, count):
    """Which classes have the most sources, and how much is still written down in each source by itself."""
    functions = collections.Counter()
    for (name, place), found in program.param.items():
        one = program.resolve(found)
        if one and one[1] == 0 and name in index.path and not one[0].startswith("&"):
            functions[one[0]] += 1
    for key, number in functions.most_common(count):
        print(f"{number:5}  {object_flow.class_name(key):40} {known[key].header if key in known else ''}")


if __name__ == "__main__":
    main()
