"""The writing half of tools/shared_struct.py: the header of a class, and the sources that use it afterwards.

A source is changed only if it still gives the retail code in all versions. It is tried in up to three forms: with the plain
fields; with a cast to the type that the source had, where that is another one; and only its local structs, not its
M2C_FIELD. What does not match stays as it was and is listed with the reason.
"""
import collections
import pathlib
import re
import struct
import sys

import check_sources
import object_flow
import shared_struct
import source_text
import source_types

ROOT = shared_struct.ROOT
ENTITY = [(0, 4, "const void *", "vtable"), (0x10, 32, "SimdOctaword", "name"), (0x30, 16, "SimdVector", "position"), (0x40, 4, "const char *", "className"),
          (0x44, 4, "s32", "size"), (0x48, 4, "s32", "kind"), (0x4C, 4, "s32", "state"), (0x50, 1, "b8", "runsAlways"),
          (0x54, 4, "s32", "references")]
CONDITION = {"!", "&&", "||", "?"}
TIGHTER = {"->", ".", "[", "(", "++", "--"}      # these bind more tightly than a cast in front of the expression
INTEGERS = {"s8", "u8", "b8", "s16", "u16", "s32", "u32", "s64", "u64"}
PLAIN_AFTER = {";", ",", ")", "==", "!=", "&&", "||", "?", ":"}
PLAIN_BEFORE = {"=", "(", ",", "return", "==", "!=", "&&", "||", "!", "{", ";", "}", "?", ":"}


class Refused(Exception):
    """The source cannot be changed; the text is the reason."""


# ------------------------------------------------------------------------------------------ header

def guard(header):
    return re.sub(r"\W", "_", header).upper()


def declare(kind, name):
    """A member as it is written: `f32 a[3]`, `void *a`."""
    base, _, lengths = kind.partition("[")
    base = base.strip()
    return f"{base}{'' if base.endswith('*') else ' '}{name}{'[' + lengths if lengths else ''}"


def pad(at, to):
    return f"    u8 pad{at:02X}[0x{to:X} - 0x{at:X}];" if at else f"    u8 pad0[0x{to:X}];"


class Header:
    """The shared struct: its members, and the text of the file."""

    def __init__(self, join, name, header):
        self.join, self.name, self.header = join, name, header
        self.base, self.start = join.base()
        self.size = join.size()
        self.kept = False               # an old header that is not changed
        self.declarations = None        # the text for C++, if the header has a part for C
        self.items = []                 # (offset, size, type, path) with those of the base
        existing = ROOT / "include" / header
        self.only_in_cplusplus, self.retype = False, True
        self.old = existing.read_text(encoding="utf-8") if existing.exists() else None

    def pointer(self, kind, field):
        """A pointer to a struct that has a shared header gets its type."""
        target = field.points_to and self.join.known.get(field.points_to)
        pointers = sum(v for (k, _), v in field.views.items() if k.endswith("*"))
        if kind.endswith("*") and kind.startswith(("void", "struct")) and (field.points_to == self.join.target.key or field.to_itself * 2 > pointers):
            return f"struct {self.name} *"
        return f"struct {target.name} *" if kind.startswith(("void *", "struct")) and target else kind

    @staticmethod
    def others(name, field):
        """The other names that sources had for the field, for the one who decides."""
        names = [n for n, _ in field.names.most_common(4) if n != name and not shared_struct.PLACEHOLDER.match(n)] if field else []
        return f": also {', '.join(names[:3])}" if names else ""

    def make(self):
        layout = [(o, s, "b8" if k == "bool" else k.replace("bool", "b8"), n, f) for o, s, k, n, f in self.join.layout()]
        program, key = self.join.program, self.join.target.key
        table = key in program.classes
        if self.old and re.search(rf"\bstruct {self.name}\b[^;]*\{{", self.old):
            if self.base is not None and self.base.name == "Entity":
                return self.extend(layout)
            # written by this tool before: the header stays, sources that did not match then get another try
            body = re.search(rf"^typedef struct {self.name} \{{\n(.*?)^\}} {self.name};", self.old, re.M | re.S)
            self.items = shared_struct.fields_in(body.group(1)) if body else []
            own = self.join.known.get(self.join.target.key)
            if own and f"{self.name}_FIELDS" in (body.group(1) if body else ""):
                self.items += [] if self.items else shared_struct.fields_of(own)
            if not self.items:
                raise Refused(f"include/{self.header} is not written as this tool expects it: add the fields by hand")
            self.text, self.kept = self.old, True
            return self.text
        lines, at, forward = [], self.start, set()
        if self.base is None and table:
            layout = [(0, 4, "const void *", "vtable", None)] + [e for e in layout if e[0] >= 4]
        for offset, size, kind, name, field in layout:
            if offset > at:
                lines.append(pad(at, offset))
            if field is not None:
                kind = self.pointer(kind, field)
                m = re.match(r"struct (\w+) \*", kind)
                if m and m.group(1) != self.name:
                    forward.add(m.group(1))
            self.items.append((offset, size, kind, name))
            lines.append(f"    {declare(kind, name)};".ljust(40) + f"/* 0x{offset:02X}{self.others(name, field)} */")
            at = offset + size
        tail = [pad(at, self.size)] if self.size and self.size > at else []
        if self.base is not None and self.base.name != "Entity" or self.base is None and len(program.below(key)) > 1:
            return self.make_in_family(lines, tail, forward)
        lines += tail
        if self.base is not None and self.base.name == "Entity":
            self.items += ENTITY
            begin = (f"#ifdef __cplusplus\nstruct {self.name} : Entity {{\n#else\ntypedef struct {self.name} {{\n"
                     f"    ENTITY_FIELDS\n#endif\n")
            end = (f"#ifdef __cplusplus\n\n    {self.name}(const char *className, s32 size, const simd::Octaword &name, s32 kind)\n"
                   f"        : Entity(className, size, name, kind) {{}}\n}};\n#else\n}} {self.name};\n#endif\n")
            include = "game/entity.h"
        else:
            begin, end, include = f"typedef struct {self.name} {{\n", f"}} {self.name};\n", "game/types.h"
        note = f" 0x{self.size:X} bytes." if self.size else ""
        of = f" Table of virtual functions: {self.join.target.key}." if table else ""
        text = (f"#ifndef {guard(self.header)}\n#define {guard(self.header)}\n\n#include \"{include}\"\n\n"
                + "".join(f"struct {n};\n" for n in sorted(forward)) + ("\n" if forward else "")
                + (f"/*{note}{of} */\n" if note or of else "") + begin + "\n".join(lines) + "\n" + end + "\n#endif\n")
        if self.old:
            body = begin + "\n".join(lines) + "\n" + end
            text = self.old.rstrip()
            text = text[:text.rindex("#endif")] + (f"/*{note}{of} */\n" if note or of else "") + body + "\n#endif\n"
        self.text = text
        return text

    def make_in_family(self, lines, tail, forward):
        """A class that others are derived from, or a derived one: the fields stand in a macro, so that the structs of the
        derived classes begin with them, in C as well."""
        first, include = [], "game/types.h"
        if self.base is not None:
            first, include = [f"    {self.base.name}_FIELDS"], self.base.header
            self.items += shared_struct.fields_of(self.base)
        above = f", below {self.base.name}" if self.base else ""
        size = f"0x{self.size:X} bytes. " if self.size else ""
        text = f'#ifndef {guard(self.header)}\n#define {guard(self.header)}\n\n#include "{include}"\n\n'
        text += "".join(f"struct {n};\n" for n in sorted(forward)) + ("\n" if forward else "")
        text += f"/* {size}Table of virtual functions: {self.join.target.key}{above}.{' ' if len(size) else ''}"
        if len(self.join.program.below(self.join.target.key)) > 1:
            body = first + lines
            text += f"A derived class\n * begins with {self.name}_FIELDS. */\n#define {self.name}_FIELDS \\\n"
            text += " \\\n".join(body) + "\n\n"
            body = [f"    {self.name}_FIELDS"] + tail
        else:
            text += "*/\n"
            body = first + lines + tail
        text += f"typedef struct {self.name} {{\n" + "\n".join(body) + f"\n}} {self.name};\n\n#endif\n"
        self.text = text
        return text

    # -- a class that has a header already

    def extend(self, layout):
        """Keeps every line of the old declaration. New fields go into the pads; a header for C++ alone gets a part for C."""
        text = self.old
        m = re.search(rf"^(typedef )?struct {self.name}( : (\w+))? \{{\n", text, re.M)
        toks = source_text.tokens(text)
        definition = next((d for d in source_text.definitions(toks) if self.name in d.names), None)
        if m is None or (definition is None and "ENTITY_FIELDS" not in text):
            raise Refused(f"include/{self.header} is not written as this tool expects it: add the fields by hand")
        self.plain = {}
        if re.search(rf"^#else\ntypedef struct {self.name} \{{\n    ENTITY_FIELDS\n#endif", text, re.M):
            return self.keep(text)
        self.head = self.for_both(text[:m.start()])
        for name in re.findall(r"^typedef struct (\w+) \{", self.head, re.M):
            self.plain[name] = True
        if re.search(r"^#if", text[m.end():text.index("\n};", m.end())], re.M):
            raise Refused(f"include/{self.header} has version switches inside the struct: add the fields by hand")
        members = self.old_members()
        body_start, body_end = m.end(), text.index("\n};", m.end()) + 1
        lines = text[body_start:body_end].split("\n")
        data, methods, k = [], [], 0
        depth, collecting = 0, None
        for line in lines:
            code = re.sub(r"/\*.*?\*/|//.*|__attribute__\s*\(\(.*?\)\)(?=\s*;)", "", line)
            is_function = depth == 0 and collecting is None and re.search(r"\w\s*\(", code) and not re.search(r"\(\s*\*", code)
            if collecting is None and (is_function or methods and line.strip() and not self.is_data(code)):
                collecting = methods
            target = collecting if collecting is not None else (methods if methods and not self.is_data(code) else data)
            target.append(line)
            depth += code.count("{") - code.count("}")
            if collecting is not None and depth == 0 and re.search(r"[;}]\s*$", code.strip()):
                collecting = None
        known = {o: (s, k, n) for o, s, k, n, _ in members}
        inner = self.inner_members(members)
        self.items = [(o, s, k, n) for o, (s, k, n) in known.items() if not k.startswith("?")] + (
            ENTITY if self.start == 0x58 else []) + inner
        taken = [(o, o + v[0]) for o, v in known.items()]
        add = [e for e in layout if all(e[0] + e[1] <= a or e[0] >= b for a, b in taken) and e[0] >= self.start]
        names = {v[2] for v in known.values()}
        ends = sorted([o for o in known] + [self.size or max([b for _, b in taken] + [e[0] + e[1] for e in add] + [0])])
        offset_of = {v[2]: o for o, v in known.items()}
        out, at = [], self.start
        def gap(to):
            nonlocal at
            for offset, size, kind, name, field in [e for e in add if at <= e[0] < to]:
                if name in names:
                    name = f"unknown_{offset:X}"
                if offset > at:
                    out.append(pad(at, offset))
                kind = self.pointer(kind, field)
                out.append(f"    {declare(kind, name)};".ljust(40) + f"/* 0x{offset:02X} */")
                self.items.append((offset, size, kind, name))
                at = offset + size
            if to > at:
                out.append(pad(at, to))
                at = to
        for line in data:
            code = re.sub(r"/\*.*?\*/|//.*|\s*__attribute__\s*\(\(.*?\)\)(?=\s*;)", "", line)
            if re.match(r"\s*u8 (pad\w*)\[", code):
                continue
            found = [n for n in re.findall(r"(\w+)(?:\[[^\]]*\])*\s*(?=[,;])|\(\s*\*\s*(\w+)", code) for n in n
                     if n in offset_of]
            if found:
                first = min(offset_of[n] for n in found)
                aligned = first
                if any(at <= e[0] < first for e in add) or first - at >= 4 or first - at and re.search(r"pad", "".join(data)) \
                        and first - at > 0 and first % 16 == 0:
                    comments = []
                    while out and out[-1].strip().startswith(("/*", "*")) and not re.match(r"\s*\w", out[-1]):
                        comments.insert(0, out.pop())
                    gap(aligned)
                    out += comments
                last = max(offset_of[n] + known[offset_of[n]][0] for n in found)
                kinds = [known[offset_of[n]][1] for n in found]
                if any(k.startswith("?") and re.match(r"\?(\w*)", k).group(1) not in self.plain for k in kinds):
                    out += ["#ifdef __cplusplus", line, "#else"]
                    out += [f"    u8 {n}[0x{known[offset_of[n]][0]:X}];" for n in found]
                    out.append("#endif")
                    at = last
                    continue
                column = line.find("/*")
                line = re.sub(r"\bsimd::Vector\b", "SimdVector", re.sub(r"\bsimd::Octaword\b", "SimdOctaword", line))
                line = re.sub(r"\bbool\b", "b8", line)
                if 0 < line.find("/*") < column:
                    line = line[:line.find("/*")].ljust(column) + line[line.find("/*"):]
                line = re.sub(r"(?<!struct )\b(\w+)(?= \*)", lambda x: "struct " + x.group(1) if re.search(
                    rf"^struct {x.group(1)}\b", text[:m.end()], re.M) and x.group(1) not in self.plain else x.group(1), line)
                line = self.correct(line, found, offset_of, known)
                at = last
            out.append(line)
        while out and not out[-1].strip():
            out.pop()
        if ends[-1] > at and (self.size or any(e[0] >= at for e in add)):
            gap(ends[-1])
        body = "\n".join(out) + "\n"
        while methods and not methods[0].strip():
            methods.pop(0)
        joined = "\n".join(methods).rstrip()
        head, tail = text[:m.start()], text[body_end + len("};\n"):]
        head = self.head
        base = m.group(3)
        if base == "Entity":
            text = (head + f"#ifdef __cplusplus\nstruct {self.name} : Entity {{\n#else\ntypedef struct {self.name} {{\n"
                    f"    ENTITY_FIELDS\n#endif\n{body}#ifdef __cplusplus\n" + ("\n" + joined + "\n" if joined else "")
                    + f"}};\n#else\n}} {self.name};\n#endif\n" + tail)
        elif not base and not joined:
            text = head + text[m.start():m.end()] + body + "};\n" + tail
        else:
            raise Refused("a class in C++ with another base: only its C++ part can be extended by hand")
        self.text = text
        return text

    def correct(self, line, found, offset_of, known):
        """A field without a real name was often declared as s32 only because nobody knew better: f32 or a pointer, if the
        sources that use it agree."""
        name = found[0]
        field = self.join.fields.get(offset_of[name])
        if not self.retype or len(found) != 1 or not shared_struct.PLACEHOLDER.match(name) or field is None:
            return line
        size, kind, _ = known[offset_of[name]]
        votes = collections.Counter({k: v for (k, s), v in field.views.items() if s == size and k in ("s32", "f32", "u32")})
        floats = any(op.startswith(("lwc1", "swc1")) for op in field.code)
        if kind == "s32" and floats and votes["f32"] > votes["s32"] + votes["u32"]:
            self.items = [(o, s, "f32" if n == name else k, n) for o, s, k, n in self.items]
            return re.sub(r"\bs32\b", "f32", line, count=1)
        return line

    def keep(self, text):
        """A header that has its part for C already stays as it is: sources that did not match before get another try. New
        fields are added by hand."""
        only = re.sub(rf"^#else\ntypedef struct {self.name} \{{\n    ENTITY_FIELDS\n#endif", "#endif", text, flags=re.M)
        only = re.sub(rf"^#else\n\}} {self.name};\n#endif", "#endif", only, flags=re.M)
        only = re.sub(r"^#else\n(?:    u8 \w+\[0x[0-9A-F]+\];\n)+#endif", "#endif", only, flags=re.M)
        for name in re.findall(r"^typedef struct (\w+) \{", text, re.M):
            self.plain[name] = True
        self.plain.pop(self.name, None)
        self.declarations = only
        members = self.old_members()
        self.items = [(o, s, k, n) for o, s, k, n, _ in members if not k.startswith("?")] + ENTITY + \
            self.inner_members(members)
        self.text, self.kept = text, True
        return text

    @staticmethod
    def is_data(code):
        return bool(re.match(r"\s*(?!virtual\b|static\b|friend\b)[\w:]+[\s*&\w,\[\]]*;", code))

    def for_both(self, head):
        """The helper structs in front of the class: plain ones for C as well, the others stay for C++ alone."""
        toks = source_text.tokens(head)
        plain, edit, wrap = set(), source_text.Edit(head), []
        basic = set(shared_struct.BASIC) | {"SimdOctaword", "simd", "Vector", "Octaword", "bool", "void", "char", "const",
                                            "struct", "unsigned"}
        for d in source_text.definitions(toks):
            first, last = d.body
            code = any(toks[k].text == "(" and toks[k + 1].text != "*" and toks[k - 1].text != ")" or toks[k].text == "virtual"
                       for k in range(first, last)) or any(t.text == ":" for t in toks[d.first:first])
            own = {toks[k].text for k in range(first + 1, last) if toks[k].kind == "word" and
                   toks[k - 1].text in (";", "{", "const") and toks[k + 1].text != "*"}
            start, end = toks[d.first].at, toks[d.last].at + 1
            if code or own - basic - plain or toks[d.first].text != "struct" or not d.names:
                wrap.append((start, end))
                continue
            plain.add(d.names[0])
            edit.insert(start, "typedef ")
            edit.insert(toks[last].at + 1, f" {d.names[0]}")
            for k in range(first, last):
                if toks[k].text == "simd":
                    edit.replace(toks[k].at, toks[k + 2].at + len(toks[k + 2].text), "Simd" + toks[k + 2].text)
                elif toks[k].text == "bool":
                    edit.replace(toks[k].at, toks[k].at + 4, "b8")
                elif toks[k + 1].text == "*" and toks[k].text not in basic | (plain - {d.names[0]}) and toks[k].kind == "word" and \
                        toks[k - 1].text != "struct":
                    edit.insert(toks[k].at, "struct ")
        for start, end in wrap:
            comment = re.search(r"/\*(?:(?!\*/).)*\*/\n\Z", head[:start], re.S)
            edit.insert(comment.start() if comment else start, "#ifdef __cplusplus\n")
            edit.insert(head.index("\n", end) + 1, "#endif\n")
        return edit.result()

    def declared(self, text, name):
        """{member: type for the header} of a struct in the text of a header, from its declarations."""
        toks = source_text.tokens(text)
        definition = next(d for d in source_text.definitions(toks) if name in d.names)
        members, result = source_text.member_names(toks, definition), {}
        for k in sorted(members):
            first = k
            while toks[first - 1].text not in (";", "{", "}", "#", ":") and toks[first - 1].kind != "macro":
                first -= 1
            words = []
            for t in toks[first:k]:
                if t.text == ",":           # f32 radius, height; the type is the one of the first
                    words = words[:-1] if words else words
                    break
                words.append(t.text)
            stars = "*" if toks[k - 1].text == "*" else ""
            words = [w for w in words if w not in ("*", "struct", "mutable")]
            kind = "".join(w if w == "::" else w + " " for w in words).replace(" ::", "::").strip()
            kind = {"simd::Vector": "SimdVector", "simd::Octaword": "SimdOctaword", "bool": "b8"}.get(kind, kind)
            if stars:
                plain = kind.removeprefix("const ")
                if plain not in shared_struct.BASIC and plain not in ("void", "char"):
                    kind = "struct " + plain if plain[0].isupper() else "void"
                kind += " *"
            elif kind not in shared_struct.BASIC and kind != "SimdOctaword":
                kind = "?" + kind
            lengths = "".join(re.findall(r"\[[^\]]*\]", text[toks[k].at:].split(";")[0].split(",")[0]))
            if lengths:
                try:
                    lengths = "".join(f"[{int(n, 0)}]" for n in re.findall(r"\[([^\]]*)\]", lengths))
                except ValueError:
                    kind = "?" + kind
            result[members[k]] = kind + lengths
            if toks[k + 1].text == ")":
                result[members[k]] = "void *"
        return result

    def measure(self, text, names, cplusplus):
        """({member: (offset, size)}, size of the struct) in the text of the header, from the compiler."""
        checker, own = self.join.checker, self.name
        checker.set_header(self.header, text)
        names = list(names)
        values = ", ".join(f"(int)&(({own} *)16)->{n} - 16, (int)sizeof((({own} *)16)->{n})" for n in names)
        source = (f'#include "common.h"\n#include "{self.header}"\nextern const int stub_places[];\n'
                  f"const int stub_places[] = {{(int)sizeof({own}), {values}}};\n")
        path = ROOT / "src" / ("stub.cpp" if cplusplus else "stub.c")
        obj, messages = checker.compile(path, source, checker.versions[0], ())
        if obj is None:
            raise Refused(f"the header does not compile as {'C++' if cplusplus else 'C'}: " + messages[:600])
        parts = source_types.sections(obj.read_bytes())
        data = parts.get(".rodata") or parts.get(".data") or b""
        check_sources.shutil.rmtree(obj.parent, ignore_errors=True)
        if len(data) < 4 + 8 * len(names):
            raise Refused("the places of the members cannot be measured")
        words = struct.unpack_from(f"<{1 + 2 * len(names)}i", data)
        return {n: (words[1 + 2 * k], words[2 + 2 * k]) for k, n in enumerate(names)}, words[0]

    def old_members(self):
        """[(offset, size, type, name, None)] of the members that the class itself has now."""
        kinds = {n: k for n, k in self.declared(self.declarations or self.old, self.name).items()
                 if not (re.match(r"pad[0-9A-F]", n) and k.startswith("u8["))}
        places, _ = self.measure(self.old, kinds, True)
        return [(*places[n], k, n, None) for n, k in sorted(kinds.items(), key=lambda e: places[e[0]])]

    def inner_members(self, members):
        """The members of members: a helper struct of the header that is `height` gives height.value, height.start, ..."""
        kinds, waiting = {}, [(n, k) for _, _, k, n, _ in members]
        while waiting:
            name, kind = waiting.pop()
            m = re.match(r"\?(\w+)(?:\[(\d+)\])?$", kind)
            if not m or m.group(1) not in self.plain:
                if "." in name and not kind.startswith("?") and not re.match(r"pad", name.rsplit(".", 1)[1]):
                    kinds[name] = kind
                continue
            for k in range(min(int(m.group(2) or 1), 8)):
                owner = f"{name}[{k}]" if m.group(2) else name
                waiting += [(f"{owner}.{n}", inner) for n, inner in self.declared(self.declarations or self.old, m.group(1)).items()]
        if not kinds:
            return []
        places, _ = self.measure(self.old, kinds, True)
        return [(*places[n], k, n) for n, k in kinds.items()]

    def verify(self):
        """Every member of the new header is where it should be, in C and in C++."""
        for cplusplus in (True, False):
            language = "C++" if cplusplus else "C"
            if not cplusplus and self.only_in_cplusplus:
                continue
            wanted = [p for _, _, _, p in self.items if not (cplusplus and self.start and p == "vtable")]
            places, size = self.measure(self.text, wanted, cplusplus)
            for offset, _, _, path in self.items:
                if path in places and places[path][0] != offset:
                    raise Refused(f"{path} would be at 0x{places[path][0]:X}, not at 0x{offset:X} ({language})")
            if self.size and size != self.size:
                raise Refused(f"the size would be 0x{size:X}, not 0x{self.size:X} ({language})")

    def find(self, offset, size, kind):
        """(path, type of the header, exact) of the member at an offset, or None."""
        best = None
        for o, s, k, path in self.items:
            if not o <= offset < o + max(s, 1):
                continue
            if k == "SimdOctaword" and size == 16 and offset - o in (0, 16):
                return path + (".hi" if offset > o else ".lo"), "u128" if kind != "SimdVector" else kind, 0
            m = re.match(r"(.*?)\[(\d+)\]$", k)
            if m and not (o == offset and k == kind):
                inner = m.group(1).strip()
                step = s // int(m.group(2)) if int(m.group(2)) else 0
                if step and (offset - o) % step == 0 and size <= step:
                    found = (f"{path}[{(offset - o) // step}]", inner, offset - o - (offset - o) // step * step)
                else:
                    found = (path, k, offset - o)
            else:
                found = (path, k, offset - o)
            rank = (found[2] == 0, found[1] == kind, s == size, -s)
            if best is None or rank > best[0]:
                best = (rank, found)
        return best[1] if best else None


# ------------------------------------------------------------------------------------------ one source

class Source:
    def __init__(self, join, header, path, cast=False, fields=True):
        self.join, self.header, self.path, self.cast, self.fields = join, header, path, cast, fields
        self.types = join.types[path]
        self.gone = set()               # names of the structs that the shared one replaces
        self.text = path.read_text(encoding="utf-8")
        self.before = self.text
        self.cplusplus = path.suffix == ".cpp"
        self.versions = join.checker.versions if "VERSION_S" in self.text else join.checker.versions[:1]

    def messages(self, text):
        return [self.join.checker.messages(self.path, text, version) for version in self.versions]

    def uses(self, text, toks, definition):
        """source_text.uses, which asks the compiler many times: once for each text."""
        key = (self.path, text, definition.first)
        if key not in self.join.known_uses:
            try:
                self.join.known_uses[key] = source_text.uses(text, toks, definition, self.messages)
            except ValueError as error:
                self.join.known_uses[key] = error
        if isinstance(self.join.known_uses[key], ValueError):
            raise self.join.known_uses[key]
        return self.join.known_uses[key]

    def convert(self):
        """The new text, or None if the source does not describe the object."""
        changed, name = False, self.header.name
        structs = [self.types.structs[s] for s, keys in self.join.ties[self.path].items() if keys == {self.join.target.key}]
        mixed = [s for s, keys in self.join.ties[self.path].items() if len(keys) > 1 and self.join.target.key in keys]
        structs = [s for s in structs if s.get("path") == self.path.name]
        if mixed and not structs:
            raise Refused("one local struct stands for several classes")
        for struct in structs:
            self.replace_struct(struct)
            changed = True
        if self.fields:
            changed |= self.replace_casts()
        if not changed:
            return None
        self.add_include()
        # a source that reads worse than before is better left to a person
        middle = self.text.count("((u8 *)&") - self.before.count("((u8 *)&")
        casts = len(re.findall(r"\*\([\w ]+\*+\)&\w+->", self.text)) - len(re.findall(r"\*\([\w ]+\*+\)&\w+->", self.before))
        plain = len(shared_struct.RAW.findall(self.before)) + len(shared_struct.M2C.findall(self.before))
        if middle > 2 or casts > 4 and casts > plain:
            raise Refused(f"it sees other fields than most sources: {max(middle, casts)} casts would be needed")
        return self.text

    def replace_struct(self, struct):
        name, header = self.header.name, self.header
        if self.types.has_code(struct):
            raise Refused(f"{struct.get('name')} has functions or a base of its own")
        toks = source_text.tokens(self.text)
        wanted = {struct.get("name"), *struct.get("typedefs", ())} - {None}
        definition = next((d for d in source_text.definitions(toks) if set(d.names) & wanted), None)
        if definition is None or not definition.plain:
            raise Refused(f"the definition of {struct.get('name')} is not a simple one")
        if name not in definition.names and any(t.text == name for t in toks):
            raise Refused(f"the source already uses the name {name} for something else")
        try:
            uses = self.uses(self.text, toks, definition)
        except ValueError as error:
            raise Refused(f"{struct.get('name')}: {error}") from None
        edit = source_text.Edit(self.text)
        members = {n: (o, k) for o, n, k in self.types.members(struct) if n}
        self.gone |= set(definition.names)
        for use in uses:
            self.change_use(edit, toks, use, members)
        old = set(definition.names)
        self.gone |= old
        inside = range(definition.first, definition.last + 1)
        for k, t in enumerate(toks):
            if t.text in old and t.kind in ("word", "macro") and k not in inside and toks[k - 1].text not in ("->", "."):
                if toks[k - 1].text == "struct" and self.cplusplus is False and name:
                    edit.replace(t.at, t.at + len(t.text), name)
                else:
                    edit.replace(t.at, t.at + len(t.text), name)
        first, last = toks[definition.first].at, toks[definition.last].at + 1
        before = self.text[:first]
        m = re.search(r"/\*(?:(?!\*/).)*\*/\s*\Z|(?://[^\n]*\n\s*)+\Z", before, re.S)
        if m and "\n\n" not in self.text[m.start():first].split("*/")[-1] and before[:m.start()].strip():
            first = m.start()
        while self.text[last:last + 1] == "\n":
            last += 1
        if not self.text[:first].endswith("\n\n") and self.text[last - 2:last] == "\n\n":
            last -= 1
        edit.replace(first, last, "")
        body = {t.text for t in toks[definition.first:definition.last + 1]}
        try:
            self.text = edit.result()
        except ValueError as error:
            raise Refused(str(error)) from None
        self.remove_unused(body)
        self.text = re.sub(rf"^(?:typedef struct {name} {name};|struct {name};)\n", "", self.text, flags=re.M)

    def change_use(self, edit, toks, use, members):
        """self->old becomes self->new, with a cast if the types differ."""
        k = use.index
        offset, kind = members[use.name]
        end = k
        while True:             # self->timer.time is one place in the object, also if the shared struct has no `timer`
            entry = self.types.plain(kind)
            if entry and entry["id"] in self.types.structs and entry.get("path") and end + 2 < len(toks) and \
                    toks[end + 1].text == ".":
                inner = {n: (o, t) for o, n, t in self.types.members(entry) if n}
                if toks[end + 2].text in inner:
                    o, kind = inner[toks[end + 2].text]
                    offset, end = offset + o, end + 2
                    continue
            break
        new, before, after = self.place(offset, kind, source_text.context(toks, source_text.expression_start(toks, k - 1), end),
                                        toks[source_text.expression_start(toks, k - 1) - 1].text, toks[end + 1].text,
                                        toks[source_text.expression_start(toks, k - 1) - 2].text)
        if self.header.kept and shared_struct.PLACEHOLDER.match(new) and not shared_struct.PLACEHOLDER.match(use.name):
            raise Refused(f"the header calls the field at 0x{offset:X} {new}, here it is {use.name}: give it a name there first")
        start = toks[source_text.expression_start(toks, k - 1)].at
        if before.startswith(("(*(", "((")) and after == ")" and toks[end + 1].text not in TIGHTER:
            before, after = before[1:], ""
            first = source_text.expression_start(toks, k - 1)
            if before.startswith("*(") and source_text.takes_address(toks, first - 1):     # &*(T *)&x is (T *)&x
                edit.replace(toks[first - 1].at, toks[first - 1].at + 1, "")
                before = before[1:]
        before = before.replace("* *", "**")
        if before:
            edit.insert(start, before, order=-k)
        edit.replace(toks[k].at, toks[end].at + len(toks[end].text), new + after)
        if after.endswith("->") and toks[end + 1].text == ".":
            edit.replace(toks[end + 1].at, toks[end + 1].at + 1, "")

    def text_of(self, kind, name=""):
        """A type of the source as it is written after the change."""
        return re.sub(r"\b(?:struct )?(\w+)\b", lambda m: self.header.name if m.group(1) in self.gone else m.group(0),
                      self.types.text(kind, name))

    @staticmethod
    def same(view):
        return "b8" if view == "bool" else view.replace("bool", "b8")

    def place(self, offset, kind, context, left, right, before_left=""):
        """(path, text in front of the expression, text behind it) for a member of the local struct."""
        view, size = self.join.view(self.types, kind)
        view = self.same(view)
        found = self.header.find(offset, size, view)
        if not found:
            raise Refused(self.missing(offset))
        path, there, rest = found
        if self.cplusplus and self.header.start and path == "vtable":
            raise Refused("it uses the table of virtual functions by hand")
        plain = self.types.plain(kind)
        text = self.text_of(kind, "*")
        if "?" in text:
            raise Refused(f"offset 0x{offset:X} has a type without a name")
        pointer = plain is None or plain["tag"] in ("pointer", "reference")
        is_struct = plain is not None and plain["id"] in self.types.structs
        if rest == 0:
            if there == view and not pointer and not (view in ("SimdVector", "SimdOctaword") and is_struct):
                if not self.cast or context in ("address", "part"):
                    return path, "", ""
            if pointer and there.endswith("*"):
                if there == view and view != "void *":
                    return path, "", ""
                target = self.types.plain((plain or {}).get("type"))
                own = target and target.get("name") and (there == f"struct {target['name']} *" or target["name"] in self.gone
                                                         and there == f"struct {self.header.name} *")
                if own or target is None and view == "void *" and not self.cast:
                    return path, "", ""
                if context == "store" and not self.cast:
                    return path, "", ""
                if context == "value" and left in PLAIN_BEFORE and right in PLAIN_AFTER and not self.cast and (
                        not self.cplusplus or left in CONDITION or right in CONDITION or left == "(" and before_left in (
                            "if", "while") and right == ")"):
                    return path, "", ""
                if context in ("value", "part"):
                    return path, f"(({self.text_of(kind)})", ")"
            if context == "store" and {view, there} <= INTEGERS and self.width(there) == size and not self.cast:
                return path, "", ""
            integers = {"s32", "u32", "void *", "s64", "u64", "u8", "s8", "b8", "s16", "u16"}
            if (view in integers or pointer) and (there in integers or there.endswith("*")) and \
                    self.width(there) == size and context == "value" and not self.cast:
                return path, f"(({self.text_of(kind)})", ")"
        if plain is not None and plain["tag"] == "array":
            inner = self.text_of(plain["type"], "*")
            address = f"&{{0}}{path}" if "[" not in there else f"{{0}}{path}"
            if rest:
                raise Refused(f"offset 0x{offset:X} is in the middle of {path}")
            return path, f"(({inner})" + ("&" if "[" not in there else ""), ")"
        if rest:
            return path, f"(*({text})((u8 *)&", f" + {rest}))"
        if right == "." and is_struct:
            return path, f"(({text})&", ")->"
        return path, f"(*({text})&", ")"

    def missing(self, offset):
        if self.header.size and offset >= self.header.size:
            return f"offset 0x{offset:X} is behind the end: the source is about a class derived from this one"
        return f"offset 0x{offset:X} is not in the shared struct"

    @staticmethod
    def width(kind):
        return 4 if kind.endswith("*") else 1 if kind == "b8" else shared_struct.BASIC.get(kind, 0)

    def remove_unused(self, body):
        """Local structs that only the removed one needed go as well."""
        while True:
            toks = source_text.tokens(self.text)
            counts = collections.Counter(t.text for t in toks)
            for d in source_text.definitions(toks):
                own = collections.Counter(t.text for t in toks[d.first:d.last + 1])
                if d.names and set(d.names) & body and d.plain and all(counts[n] == own[n] for n in d.names):
                    start, end = toks[d.first].at, toks[d.last].at + 1
                    while self.text[end:end + 1] == "\n":
                        end += 1
                    if not self.text[:start].endswith("\n\n") and self.text[end - 2:end] == "\n\n":
                        end -= 1
                    body |= {t.text for t in toks[d.first:d.last + 1]}
                    self.text = self.text[:start] + self.text[end:]
                    break
            else:
                return

    # -- M2C_FIELD and pointer casts

    def replace_casts(self):
        changed = False
        for function, parameters in self.join.parameters(self.types).items():
            for place, (variable, kind) in enumerate(parameters):
                if self.join.functions.get((function, place)) != 0 or variable is None:
                    continue
                if self.types.pointee(kind) and self.types.pointee(kind).get("path"):
                    continue
                changed |= self.replace_parameter(function, place, variable, kind)
        return changed

    def replace_parameter(self, function, place, variable, kind):
        toks = source_text.tokens(self.text)
        spans = []
        for k, t in enumerate(toks):
            if t.text == "(" and toks[k - 1].kind == "word" and t.kind != "macro":
                end = source_text.closing(toks, k)
                if end + 1 < len(toks) and toks[end + 1].text == "{" and toks[k - 1].text in self.known_as(function) and \
                        any(x.text == variable for x in toks[k:end]):
                    spans.append((k, end, source_text.closing(toks, end + 1)))
        if len(spans) != 1:
            return False
        k, end, last = spans[0]
        name = next(x for x in range(end, k, -1) if toks[x].text == variable)
        first = name
        while toks[first - 1].text not in ("(", ","):
            first -= 1
        body_from, body_to = toks[end].at, toks[last].at + 1
        body = self.text[body_from:body_to]
        found = shared_struct.casts(body, {variable: self.types.step(kind)})
        if not found:
            return False
        new_name = "self" if re.match(r"arg\d+$|a\d$", variable) and place == 0 and not re.search(r"\bself\b", self.text) \
            else variable

        def swap(kind_text, offset, right, left):
            view, size = self.join.written(kind_text)
            own_vector = view == "SimdVector" and kind_text.strip() not in ("s128", "u128", "M2C_UNK128") and not self.cplusplus
            if not size:            # a struct of this source
                size = next((x.get("size", 0) for x in self.types.structs.values()
                             if kind_text.replace("struct ", "").strip() in (x.get("name"), *x.get("typedefs", ()))), 0)
            if kind_text.strip() == "void" or not size:
                return None
            there = self.header.find(offset, size, self.same(view))
            if not there or self.cplusplus and there[0] == "vtable":
                if self.header.size and offset >= self.header.size:
                    raise Refused(self.missing(offset))
                return None                     # stays as it is
            path, held, rest = there
            place_text = f"{new_name}->{path}"
            if self.cplusplus and path == "vtable":
                raise Refused("it uses the table of virtual functions by hand")
            if rest == 0 and not own_vector and (held == self.same(view) or held.endswith("*") and view.endswith("*") and
                              (kind_text.replace(" ", "") in ("void*", "M2C_UNK*") or right == "=") or
                              right == "=" and self.width(held) == size and {held, view} <= INTEGERS
                              or {held, view} == {"b8", "u8"}) and \
                    not (self.cast and kind_text.replace(" ", "") != held.replace(" ", "")):
                return place_text
            if rest:
                text = f"*({kind_text} *)((u8 *)&{place_text} + {rest})"
                return f"({text})" if right in TIGHTER else text
            if self.join.written(kind_text)[1] == self.width(held) and right != "=" and left != "&" and not self.cast and \
                    "f32" not in (held, view) and "SimdVector" not in (held, view):
                text = f"({kind_text}){place_text}"
            else:
                text = f"*({kind_text} *)&{place_text}"
            text = text.replace("* *", "**")
            return f"({text})" if right in TIGHTER else text

        done = []

        def replaced(pattern, groups, text):
            parts, at = [], 0
            for m in pattern.finditer(text):
                var, kind_text, offset = (m.group(g) for g in groups)
                if var != variable:
                    continue
                right = re.match(r"\s*(==|=|->|\+\+|--|\S)", text[m.end():])
                left = text[:m.start()].rstrip()[-1:]
                step = 1 if pattern is shared_struct.M2C or m.group(2) else self.types.step(kind)
                new = swap(kind_text, int(offset, 0) * step, right.group(1) if right else "", left)
                if new is None:
                    new = m.group(0) if step == 1 or pattern is shared_struct.M2C else \
                        f"*({kind_text} *)((u8 *){variable} + 0x{int(offset, 0) * step:X})"
                else:
                    done.append(offset)
                parts += [text[at:m.start()], new]
                at = m.end()
            return "".join(parts) + text[at:]

        body = replaced(shared_struct.M2C, (1, 2, 3), body)
        body = replaced(shared_struct.RAW, (3, 1, 4), body)
        if not done:
            return False
        body = re.sub(r"(?<![\w)\]&] )(?<![\w)\]&])&\*(\([\w ]+\*+\)&)", r"\1", body)
        name_at = re.compile(rf"(?<![\w.>]){variable}\b")
        body = re.sub(rf"(?<![\w.>)]){variable} \+ (0x[0-9A-Fa-f]+|\d+)\b(?!\s*[*/])",
                      lambda m: self.address(new_name, int(m.group(1), 0), kind), body)
        body = re.sub(rf"\((?:u8|s8|char) \*\)\s*{variable} \+ (0x[0-9A-Fa-f]+|\d+)\b(?!\s*[*/])",
                      lambda m: self.address(new_name, int(m.group(1), 0), None), body)
        body = name_at.sub(new_name, body)
        head = self.text[toks[k].at:toks[first].at] + f"{self.header.name} *{new_name}" + \
            self.text[toks[name].at + len(variable):toks[end].at]
        self.text = self.text[:toks[k].at] + head + body + self.text[body_to:]
        old_type = self.text  # the function may be declared above its definition as well
        for alias in self.known_as(function):
            self.text = self.redeclare(alias, place)
        return True

    def address(self, name, offset, kind):
        """`object + 0x10` as the address of a field."""
        step = 1
        entry = self.types.plain(kind) if kind is not None else None
        if entry and entry["tag"] == "pointer" and entry.get("type"):
            step = self.types.size(entry["type"]) or 1
        found = self.header.find(offset * step, 0, "")
        if found and found[2] == 0:
            return f"{name}->{found[0][:-3]}" if found[0].endswith("[0]") else f"&{name}->{found[0]}"
        return f"(u8 *){name} + 0x{offset * step:X}"

    def known_as(self, function):
        return {n for f in self.types.functions for n in [f["name"]]
                if self.join.index.asm_name(f["linkage"] or f["name"]) == function}

    def redeclare(self, function, place):
        """Gives the parameter the new type in a declaration of the same function."""
        def change(m):
            parts = m.group(2).split(",")
            if place < len(parts) and re.match(r"\s*(?:void|u8|s8|char|s32|M2C_UNK)\s*\*+\s*\w*\s*$", parts[place]):
                parts[place] = re.sub(r"(?:void|u8|s8|char|s32|M2C_UNK)\s*\*+", self.header.name + " *", parts[place], count=1)
            return m.group(1) + ",".join(parts) + m.group(3)
        return re.sub(rf"^((?:extern )?[\w *]+\b{function}\()([^(){{}};]*)(\);)", change, self.text, flags=re.M)

    def add_include(self):
        line = f'#include "{self.header.header}"\n'
        if line in self.text:
            return
        if not re.search(r"\bM2C_(?!FIELD\b)|M2C_FIELD", re.sub(r"#include[^\n]*", "", self.text)):
            self.text = self.text.replace('#include "m2c_macros.h"\n', "")
        found = list(re.finditer(r"^#include[^\n]*\n", self.text, re.M))
        comment = re.match(r"\s*(?:/\*(?:(?!\*/).)*\*/\s*?\n|//[^\n]*\n)*", self.text, re.S)
        at = found[-1].end() if found else comment.end()
        self.text = self.text[:at] + line + self.text[at:]


# ------------------------------------------------------------------------------------------ all of it

def attempt(join, header, path):
    """(new text or None, reason) for one source."""
    reasons = []
    for cast, fields in ((False, True), (True, True), (False, False), (True, False)):
        try:
            text = Source(join, header, path, cast, fields).convert()
        except Refused as error:
            reasons.append(str(error))
            continue
        except (ValueError, IndexError, StopIteration, KeyError) as error:
            reasons.append(f"cannot be read ({type(error).__name__}: {error})")
            continue
        if text is None:
            if reasons:
                break
            return None, None
        result = join.checker.check(path, text)
        if check_sources.matches(result):
            return text, None
        version, (_, lines) = list(result.items())[-1]
        bad = [l for l in lines if "OK (matches)" not in l and not l.endswith(":") and "In function" not in l
               and "warning" not in l]
        reasons.append(f"{version}: " + "; ".join(bad[:3] if bad and bad[0] == "compile failed" else bad[:1]))
    return None, reasons[0] if reasons else None


def in_areas(paths, args):
    """The sources that may be changed (--area, --not-area)."""
    if not args.area and not args.not_area:
        return paths
    import readability
    areas, names = readability.Areas(), {}
    for address, known in readability.symbols().items():
        names.update((n, address) for n in known)
    wanted, unwanted = [set((a or "").split(",")) - {""} for a in (args.area, args.not_area)]

    def area(path):
        address = names.get(path.stem)
        if address is None:
            m = re.search(r"\b(?:func|B|C)_([0-9A-F]{8})\b", path.stem + " " + path.read_text(encoding="utf-8"))
            address = int(m.group(1), 16) if m else 0
        return areas.of(address)
    return [p for p in paths if (not wanted or area(p) in wanted) and area(p) not in unwanted]


def run(join, args):
    if args.fields:
        return name_fields(join, args)
    target = join.target
    header_name = (args.write or target.header or "").removeprefix("include/")
    if not header_name:
        sys.exit("where should the header go? --write include/game/<area>/<name>.h")
    paths = in_areas(sorted(join.types), args)
    for retype in (True, False):
        header = Header(join, args.name or target.name, header_name)
        header.retype = retype
        try:
            header.make()
            header.verify()
        except Refused as error:
            sys.exit(str(error))
        join.checker.set_header(header_name, header.text)
        broken = []
        if header.old:
            broken = [p for p, r in join.checker.check_many([(p, None) for p in check_sources.users([header_name])])
                      if not check_sources.matches(r)]
        if not broken:
            break
    if broken:
        sys.exit("these sources include the old header and do not match with the new one:\n" +
                 "\n".join(p.relative_to(ROOT).as_posix() for p in sorted(broken)))
    good, bad, same = {}, {}, 0
    for path, (text, reason) in zip(paths, join.checker.pool.map(lambda p: attempt(join, header, p), paths)):
        if text is not None:
            good[path] = text
        elif reason:
            bad[path] = reason
        else:
            same += 1
    if len(good) < args.at_least:
        print(f"{header.name}: only {len(good)} source(s) would change, nothing was written")
        return
    if not args.dry_run:
        path = ROOT / "include" / header_name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(header.text, encoding="utf-8", newline="\n")
        for path, text in good.items():
            path.write_text(text, encoding="utf-8", newline="\n")
        remember(join, header, args)
    for path, reason in sorted(bad.items()):
        print(f"left as it was: {path.relative_to(ROOT).as_posix()}: {reason}")
    print(f"{header.name}: include/{header_name} with {len(header.items)} fields; {len(good)} source(s) changed, "
          f"{len(bad)} left as they were, {same} do not describe it")


def remember(join, header, args):
    """Puts a struct that cannot be found by its name into config/shared_types.tsv."""
    key = args.functions or (f"&{args.at}" if args.at else join.target.key)
    if key == header.name + "_vtable":
        return
    lines = shared_struct.LIST.read_text(encoding="utf-8").splitlines() if shared_struct.LIST.exists() else \
        ["name\theader\ttable, or functions with the parameter that points to it"]
    lines = [l for l in lines if l.split("\t")[0] != header.name] + [f"{header.name}\t{header.header}\t{key}"]
    shared_struct.LIST.write_text("\n".join(lines[:1] + sorted(lines[1:])) + "\n", encoding="utf-8", newline="\n")


def name_fields(join, args):
    """Gives fields new names in the header and in all sources that include it."""
    target = join.target
    if not target.header:
        sys.exit(f"{target.name} has no shared header yet: use --write HEADER first")
    names = {}
    for line in pathlib.Path(args.fields).read_text(encoding="utf-8").splitlines():
        parts = line.split("\t")
        if len(parts) >= 2 and not line.startswith("#"):
            names[parts[0].strip()] = parts[1].strip()
    path = ROOT / "include" / target.header
    old = path.read_text(encoding="utf-8")
    toks = source_text.tokens(old)
    opening = next((k for k, t in enumerate(toks) if t.text == target.name and toks[k - 1].text == "struct" and
                    any(x.text == "{" for x in toks[k + 1:k + 5]) and not any(x.text == ";" for x in toks[k + 1:k + 3])), None)
    if opening is None:
        sys.exit(f"struct {target.name} is not in {target.header}")
    declared = {}
    depth = 0
    for k in range(opening, len(toks)):
        depth += {"{": 1, "}": -1}.get(toks[k].text, 0)
        if depth and toks[k].kind == "word" and toks[k + 1].text in (";", ",", "[") and toks[k].text in names:
            declared[k] = names[toks[k].text]
        if toks[k].text == target.name and depth <= 0 and k > opening + 4 and toks[k - 1].text == "}":
            break
    missing = set(names) - {toks[k].text for k in declared}
    if missing:
        sys.exit("not in the struct: " + ", ".join(sorted(missing)))
    present = {t.text for t in toks}
    if twice := {n for n in names.values() if n in present and n not in names} | \
            {n for n, c in collections.Counter(names.values()).items() if c > 1}:
        sys.exit("already in the header: " + ", ".join(sorted(twice)))

    def renamed(prefix):
        edit = source_text.Edit(old)
        for k, new in declared.items():
            edit.replace(toks[k].at, toks[k].at + len(toks[k].text), prefix + new)
        return edit.result()

    new_header = renamed("")
    checker = join.checker
    users = check_sources.users([target.header])
    changed, bad = {}, {}

    def one(source):
        text = source.read_text(encoding="utf-8")
        words = source_text.tokens(text)
        places = {k for k, t in enumerate(words) if t.text in names and k and words[k - 1].text in ("->", ".")}
        if not places:
            return source, None, None
        versions = checker.versions if "VERSION_S" in text else checker.versions[:1]

        def errors(trial):
            result = []
            for version in versions:
                messages = checker.messages(source, trial, version)
                result += [(int(m.group(1)), m.group(2)) for m in source_text.NO_MEMBER.finditer(messages)]
            return result
        found = set()
        while True:
            edit, lines = spread_names(text, words, found, places - found, names)
            wrong = [(l, n) for l, n in errors(edit) if n in names]
            new = {lines[l] for l, n in wrong if l in lines and words[lines[l]].text == n}
            if not new:
                if wrong:
                    return source, None, f"a use of {wrong[0][1]} cannot be found"
                break
            found |= new
        if not found:
            return source, None, None
        edit = source_text.Edit(text)
        for k in found:
            edit.replace(words[k].at, words[k].at + len(words[k].text), names[words[k].text])
        return source, edit.result(), None

    checker.set_header(target.header, new_header)
    for source, text, reason in checker.pool.map(one, users):
        if reason:
            bad[source] = reason
        elif text:
            changed[source] = text
    for source, result in checker.check_many([(p, changed.get(p)) for p in users]):
        if not check_sources.matches(result):
            version, (_, lines) = list(result.items())[-1]
            bad[source] = f"{version}: " + "; ".join(lines[:3])
    if bad:
        for source, reason in sorted(bad.items()):
            print(f"{source.relative_to(ROOT).as_posix()}: {reason}")
        sys.exit("nothing was changed")
    if args.write is not None and not args.dry_run:
        path.write_text(new_header, encoding="utf-8", newline="\n")
        for source, text in changed.items():
            source.write_text(text, encoding="utf-8", newline="\n")
    print(f"{target.name}: {len(names)} field(s) get a name, {len(changed)} of {len(users)} source(s) change"
          + ("" if args.write is not None else " (add --write to do it)"))


def spread_names(text, words, found, open_places, names):
    parts, at, line, lines = [], 0, 1, {}
    for k in sorted(found | open_places):
        t = words[k]
        piece = text[at:t.at]
        parts.append(piece)
        line += piece.count("\n")
        if k in found:
            parts.append(names[t.text])
        elif t.kind == "macro":
            parts.append(t.text)
        else:
            parts.append("\n" * 4 + t.text + "\n" * 8)
            for n in range(line + 4, line + 13):      # C++ complains at the token behind it
                lines[n] = k
            line += 12
        at = t.at + len(t.text)
    parts.append(text[at:])
    return "".join(parts), lines
