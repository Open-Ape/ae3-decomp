"""Finds and changes the uses of a struct in the text of a C or C++ source. tools/shared_struct.py uses it.

The compiler decides which `->name` belongs to which struct: the members of the struct get other names in a copy of the
source, each use stands on a line of its own, and the compiler complains about every line that still has the old name. So
two structs of one source that both have a `next` are kept apart without a parser for C++.
"""
import collections
import re

TOKEN = re.compile(r"""(?P<space>\s+|\\\n)|(?P<comment>/\*.*?\*/|//[^\n]*)|(?P<string>"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')|
                   (?P<word>[A-Za-z_]\w*)|(?P<number>\.?\d(?:[\w.]|(?<=[eE])[+-])*)|(?P<mark>->|\+\+|--|<<=|>>=|::|<<|>>|&&|\|\||
                   [-+*/%&|^=!<>]=|\#\#|.)""", re.X | re.S)
NO_MEMBER = re.compile(r"^[^:\n]*:(\d+): .*no member named [`']([\w$]+)'", re.M)
UNKNOWN = 0

Token = collections.namedtuple("Token", "kind text at line_start")
Use = collections.namedtuple("Use", "index name")       # index of the name in the list of tokens


def tokens(text):
    """All tokens except space and comments; `kind` is 'macro' for those in a line that begins with #."""
    result, at, directive = [], 0, False
    for m in TOKEN.finditer(text):
        kind = m.lastgroup
        if kind == "space":
            if directive and "\n" in m.group() and not m.group().startswith("\\"):
                directive = False
            continue
        if kind == "comment":
            continue
        if m.group() == "#" and text[text.rfind("\n", 0, m.start()) + 1:m.start()].strip() == "":
            directive = True
        result.append(Token("macro" if directive else kind, m.group(), m.start(), 0))
    return result


def closing(toks, i):
    """Index of the bracket that closes the one at i."""
    depth = 0
    for k in range(i, len(toks)):
        if toks[k].text in ("(", "[", "{"):
            depth += 1
        elif toks[k].text in (")", "]", "}"):
            depth -= 1
            if depth == 0:
                return k
    raise ValueError("bracket without an end")


def opening(toks, i):
    depth = 0
    for k in range(i, -1, -1):
        if toks[k].text in (")", "]", "}"):
            depth += 1
        elif toks[k].text in ("(", "[", "{"):
            depth -= 1
            if depth == 0:
                return k
    raise ValueError("bracket without a beginning")


class Definition:
    """Where a struct is defined: the whole statement, its body, and the names it has."""

    def __init__(self, first, last, body, names, plain):
        self.first, self.last, self.body = first, last, body    # token indexes; body: the two braces
        self.names, self.plain = names, plain                   # plain: one name, no variable or second typedef


def definitions(toks):
    """All structs and unions that are defined at the outermost level (also inside extern "C" { })."""
    result, i = [], 0
    while i < len(toks):
        t = toks[i]
        if t.kind == "macro":
            i += 1
            continue
        if t.text == "{" and i >= 2 and toks[i - 1].kind == "string" and toks[i - 2].text == "extern":
            i += 1
            continue
        if t.text == "namespace":
            i += 2 if toks[i + 1].text == "{" else 3
            continue
        if t.text == "{" or t.text == "(":
            i = closing(toks, i) + 1
            continue
        if t.text in ("struct", "union", "class"):
            k = i + 1
            tag = None
            while k < len(toks) and toks[k].kind == "word":
                if toks[k].text == "__attribute__":
                    k = closing(toks, k + 1)
                else:
                    tag = toks[k].text
                k += 1
            if k < len(toks) and toks[k].text == ":" and tag:
                while toks[k].text not in "{;":
                    k += 1
            if k < len(toks) and toks[k].text == "{":
                end = closing(toks, k)
                stop = end + 1
                while toks[stop].text != ";":
                    stop = closing(toks, stop) + 1 if toks[stop].text in "([{" else stop + 1
                typedef = i > 0 and toks[i - 1].text == "typedef"
                between = [x for x in toks[end + 1:stop]]
                names = [tag] if tag else []
                rest = [x.text for x in between]
                if "__attribute__" in rest:
                    rest = rest[:rest.index("__attribute__")]
                plain = not rest if not typedef else len(rest) == 1
                if typedef and len(rest) >= 1 and re.match(r"\w+$", rest[0]) and rest[0] not in names:
                    names.append(rest[0])
                result.append(Definition(i - 1 if typedef else i, stop, (k, end), names,
                                         plain and len(rest) == len(between)))
                i = stop
        i += 1
    return result


def member_names(toks, definition):
    """{token index: name} of the members in the body, at the first level."""
    first, last = definition.body
    result, k, start = {}, first + 1, first + 1
    while k < last:
        if toks[k].text == "{":
            k = closing(toks, k) + 1
            continue
        if toks[k].text == "(":
            end = closing(toks, k)
            # void (*name)(...): the name is inside
            if toks[k + 1].text == "*" or [t.text for t in toks[k + 2:k + 4]] == ["::", "*"]:       # (*name), (Class::*name)
                for j in range(k + 1, end):
                    if toks[j].kind == "word" and toks[j + 1].text in (")", "["):
                        result[j] = toks[j].text
            k = end + 1
            if k < last and toks[k].text == "(":
                k = closing(toks, k) + 1
            continue
        if toks[k].text in ("public", "private", "protected") and toks[k + 1].text == ":":
            k, start = k + 2, k + 2
            continue
        if toks[k].text in (";", ",", "[", ":") and toks[k - 1].kind == "word" and k - 1 >= start:
            result[k - 1] = toks[k - 1].text
            if toks[k].text == "[":
                k = closing(toks, k)
            elif toks[k].text == ":":
                while toks[k].text not in ",;":
                    k += 1
        if toks[k].text == ";":
            start = k + 1
        k += 1
    return result


def spread(text, toks, renamed, candidates, prefix):
    """The text with the renamed tokens, and each candidate on lines of its own. Returns it with {line: token index}."""
    parts, at, line, lines = [], 0, 1, {}
    marks = candidates - {k for k in candidates if toks[k].kind == "macro"}
    for k in sorted(set(renamed) | marks):
        t = toks[k]
        piece = text[at:t.at]
        parts.append(piece)
        line += piece.count("\n")
        word = prefix + t.text if k in renamed else t.text
        if k in marks and t.kind != "macro":
            parts.append("\n" * 4 + word + "\n" * 8)
            for n in range(line + 4, line + 13):      # C++ complains at the token behind it
                lines[n] = k
            line += 12
        else:
            parts.append(word)
        at = t.at + len(t.text)
    parts.append(text[at:])
    return "".join(parts), lines


def uses(text, toks, definition, errors_of):
    """All places where a member of the struct is used: [Use]. errors_of(text) returns the messages of the compiler for each
    version. Raises ValueError where the compiler cannot tell."""
    prefix = "zz_"
    members = member_names(toks, definition)
    names = set(members.values())
    inside = range(definition.first, definition.last + 1)
    candidates = {k for k, t in enumerate(toks) if t.text in names and k not in inside and k and
                  toks[k - 1].text in ("->", ".")}
    base = {(m.group(1), m.group(2)) for messages in errors_of(text) for m in NO_MEMBER.finditer(messages)}
    if base:
        raise ValueError("does not compile")
    found = set()

    def count(trial):
        return sum(len(NO_MEMBER.findall(messages)) for messages in errors_of(trial))

    while True:
        renamed = set(members) | found
        trial, lines = spread(text, toks, renamed, candidates - found, prefix)
        errors = [(int(m.group(1)), m.group(2)) for messages in errors_of(trial) for m in NO_MEMBER.finditer(messages)]
        errors = [(line, name) for line, name in errors if not name.startswith(prefix) and name in names]
        new = {lines[line] for line, name in errors if line in lines and toks[lines[line]].text == name}
        if not new:
            if not errors:
                break
            open_names = {name for _, name in errors}
            plain, _ = spread(text, toks, renamed, set(), prefix)
            before = count(plain)
            for k in sorted(candidates - found):        # inside a macro the lines are lost: try the uses one by one
                if toks[k].text in open_names:
                    trial, _ = spread(text, toks, renamed | {k}, set(), prefix)
                    if count(trial) < before:
                        new.add(k)
                        break
            if not new:
                raise ValueError(f"a use of {errors[0][1]} cannot be found")
        found |= new
    return [Use(k, toks[k].text) for k in sorted(found)]


def expression_start(toks, k):
    """Index of the first token of the expression that ends before the `->` or `.` at k."""
    k -= 1
    while True:
        t = toks[k]
        if t.text in (")", "]"):
            k = opening(toks, k)
            before = toks[k - 1]
            if t.text == ")" and before.text == ")" and toks[opening(toks, k - 1) + 1].text == "*":     # (*function)(a)
                k -= 1
                continue
            if t.text == ")" and before.text == ">":            # static_cast<T *>(a)
                while toks[k - 1].text != "<":
                    k -= 1
                k -= 2
                continue
            if before.kind == "word" and before.text not in ("return", "case", "else", "sizeof", "do") or \
                    before.text in (")", "]") and t.text == "]":
                k -= 1
                continue
            return k
        if t.kind in ("word", "string", "macro", "number"):
            if toks[k - 1].text == "::" and toks[k - 2].kind != "word":
                return k - 1
            if toks[k - 1].text in ("->", ".", "::"):
                k -= 2
                continue
            return k
        raise ValueError(f"cannot read the expression before {toks[k + 1].text}")


def takes_address(toks, k):
    """Whether the & at k is the operator with one operand."""
    if toks[k].text != "&":
        return False
    before = toks[k - 1]
    if before.text == ")":                                      # a cast: (u8 *)&x
        first = opening(toks, k - 1)
        return toks[k - 2].text == "*" and toks[first - 1].text not in ("]", ")") and toks[first - 1].kind != "word" or \
            toks[first - 1].text == "return"
    return before.text != "]" and before.kind not in ("word", "number", "string") or before.text in ("return", "case")


def context(toks, start, end):
    """How an expression from start to end is used: 'address' (&x), 'store' (x = ...), 'change' (x += ..., x++),
    'part' (x.y, x->y, x[i]) or 'value'."""
    after, before = toks[end + 1].text, toks[start - 1].text
    if after in ("->", ".", "[", "("):
        return "part" if after != "->" else "value"
    if takes_address(toks, start - 1):
        return "address"
    if after == "=":
        return "store"
    if after in ("++", "--") or re.match(r"[-+*/%&|^]=$|<<=|>>=", after) or before in ("++", "--"):
        return "change"
    return "value"


class Edit:
    """Changes to a text, given by places in it; insertions at one place keep their order."""

    def __init__(self, text):
        self.text, self.changes = text, []

    def replace(self, start, end, new, order=0):
        self.changes.append((start, end, order, new))

    def insert(self, at, new, order=0):
        self.changes.append((at, at, order, new))

    def result(self):
        parts, at = [], 0
        for start, end, _, new in sorted(self.changes, key=lambda c: (c[0], c[1] != c[0], c[2])):
            if start < at:
                raise ValueError("changes overlap")
            parts += [self.text[at:start], new]
            at = end
        return "".join(parts) + self.text[at:]
