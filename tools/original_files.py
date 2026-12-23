"""Finds the source files that the game was made of: where each of them began and ended in the executable.

usage: python3 tools/original_files.py             numbers: files, borders, signs
       python3 tools/original_files.py --write     writes docs/game/files.tsv; names, areas and subjects in it are kept
       python3 tools/original_files.py --compare   how many borders of that list the version named in VERSION shows too
       python3 tools/original_files.py --check     tests: hidden file ends, and libraries whose files are known

Reads the contributor's own executable (baserom/, VERSION selects it) and the functions of the split (asm/). It takes
about a minute. What the columns of the list mean, and how sure the borders are: docs/game/files.md.

How it works. The linker puts the object files one behind the other, and every section keeps that order: functions,
functions that several files can have (inline functions and templates: only the first copy stays), constants, variables,
tables of virtual functions. So a file is one stretch in each section, and the files have the same order in all of them.

1. Same file. A function and the constants it uses come from one file. If a function A in front of B uses a constant
   that lies behind one of B's, both must be from the same file. Links between functions and constants, variables,
   tables and inline functions make groups in this way (class Order).
2. Two files. The initialiser of a file (.ctors) is its last function. A text that is passed on by its address stands
   once in each file, so the same text at two addresses belongs to two files. A function that a header defines as
   static stands at the start of every file, and a text of another header in front of the constants of every file. The
   constants of a file's inline functions come behind those of its normal ones.
3. The smallest number of borders that explains all of this is the list (class Files). Where several places are possible
   for a border, the one that separates the fewest calls and shared variables is taken, and the list says so.
"""
import argparse
import bisect
import collections
import pathlib
import re
import struct
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from symbols import (BASE_VERSION, BASEROM, VERSION, function_sizes, named_addresses, to_version)  # noqa: E402

LIST = ROOT / "docs" / "game" / "files.tsv"
COLUMNS = ("first", "area", "name", "sure", "subject", "why", "functions", "bytes", "last", "inline_first", "inline",
           "inline_bytes", "border", "sign", "place", "inline_place", "versions")
KEPT = ("area", "name", "sure", "subject")  # written by people, kept by --write
VERSION_LETTER = {"SCUS_975.01": "U", "SCES_536.42": "E", "SCPS_150.96": "J"}

# NTSC-U addresses where the parts of the executable begin; to_version() moves them for another version.
GAME = 0x00100380              # .text: the program entry ends, the game's files begin
LIBRARIES = 0x003A6CF0         # .text: the game's files end, the libraries begin
INLINE = 0x00441F40            # .text: functions that several files can have (inline functions, templates)
INLINE_LIBRARIES = 0x00619D70  # .text: the same of the C++ library
TABLES = 0x006A2E50            # .data: tables of virtual functions and other data that several files can have
SHARED_CONSTANTS = 0x0072B960  # .rodata: constants that several files can have
SHARED_VARIABLES = 0x00771700  # .bss: variables that several files can have
OBJECT = 0x0020AE70            # the constructor that every object of the game calls with the name of its class

# Libraries whose files are known: (folder in src/lib or None, first address, end). Sg2 names its files in messages.
KNOWN_LIBRARIES = {
    "zlib 1.2.1": ("zlib-1.2.1", 0x003CF2C8, 0x003D62E8), "expat 1.95.8": ("expat-1.95.8", 0x003D62E8, 0x003E5480),
    "Lua 5.0": ("lua-5.0", 0x003E5480, 0x003F6118), "Sg2": (None, 0x003F6118, 0x00403C10),
    "newlib": ("newlib-2002-04", 0x0041D2F8, 0x004356C0)}
HEADER_TEXT = "top level"  # a text of a header, used by nothing: the first constant of each file that includes it
SIGNS = ("initialiser", "header function", "header text", "text twice", "inline constants",
         "header function at the end", "object class", "unused copy", "subject")  # the surest first
# Borders that no sign shows, found by reading: the first function of the file behind (NTSC-U). The functions on both
# sides have different subjects and share neither variables nor functions of their own.
BY_HAND = (0x001044D0,   # the blue boss, behind the base class of all bosses
           0x00111004,   # the boss Goliac, behind the object `Force`
           0x00383338)   # the object `StationCamera`, behind helpers of other objects
# A class in a C++ signature (`void DbgDraw::initialize()`, `[with T = Scene::Ambient]`) or in a tag (`CTask::AddTask`).
SIGNATURE = re.compile(r"(?:^|[ *&])(?:<unnamed>::)?([A-Za-z_]\w*(?:::[A-Za-z_]\w*)*)::~?[A-Za-z_]\w*(?:\(|$)|"
                       r"\[with T = ([\w:]+)\]", re.A)
NAME = re.compile(r"[A-Za-z][\w/.%-]{3,27}", re.A)
CLASS_NAME = re.compile(r"(?:[A-Z]+[a-z0-9]+){2,}[A-Z]*")  # FortuneToday, MGSCodec

LOADS = {0x1A, 0x1B, 0x1E, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x37}  # these write rt
MEMORY = LOADS | {0x1F, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x31, 0x36, 0x39, 0x3E, 0x3F}
CALLER_SAVED = (*range(1, 16), 24, 25)


class Program:
    """The executable: its sections, its functions, and what each function refers to."""

    def __init__(self, path, sizes):
        self.data = data = path.read_bytes()
        offset, = struct.unpack_from("<I", data, 0x20)
        entry_size, count, names = struct.unpack_from("<HHH", data, 0x2E)
        headers = [struct.unpack_from("<10I", data, offset + i * entry_size) for i in range(count)]
        self.sections = {}  # name: (address, size, file offset or None)
        for h in headers:
            at = headers[names][4] + h[0]
            name = data[at:data.index(b"\0", at)].decode()
            if h[3] and h[5]:
                self.sections[name] = (h[3], h[5], None if h[1] == 8 else h[4])
        self.gp, = struct.unpack_from("<i", data, self.sections[".reginfo"][2] + 20)
        self.ranges = sorted((a, a + size, name) for name, (a, size, _) in self.sections.items() if name != ".reginfo")
        self.sizes = sizes
        self.functions = sorted(sizes)
        self.objects, self.object_base = [], to_version(OBJECT)  # [(constructor, address of the class name)]
        self.refs, self.calls = self.decode()

    def section(self, address):
        i = bisect.bisect_right(self.ranges, (address, 1 << 32, "")) - 1
        return self.ranges[i][2] if i >= 0 and address < self.ranges[i][1] else None

    def bytes(self, address, count):
        name = self.section(address)
        if name is None or self.sections[name][2] is None:
            return b""
        start, size, offset = self.sections[name]
        at = address - start + offset
        return self.data[at:min(at + count, offset + size)]

    def words(self, address, count):
        return struct.unpack(f"<{count}I", self.bytes(address, 4 * count))

    def text(self, address, certain=False):
        """The text at an address, or None. The space behind a text is zero up to a multiple of 4; a table of numbers
        that looks like letters has something else there. Three letters that are an address as a number are not a text
        either, unless it is certain that a text stands there."""
        raw = self.bytes(address, 400)
        end = raw.find(b"\0")
        if end < 2 or (end == 3 and not certain and self.section(struct.unpack_from("<I", raw)[0])):
            return None
        if any(raw[end:end + 1 + -(address + end + 1) % 4]):
            return None
        try:
            text = raw[:end].decode("utf-8")
        except UnicodeDecodeError:
            return None
        return text if text[0] >= " " and all(c >= " " or c in "\n\t\r\x1b" for c in text) else None

    def decode(self):
        """({function: [(address, section, opcode, place)]}, {function: [called address]}). The registers are followed
        through every function; at a label they hold what all ways to it agree on."""
        start, size, _ = self.sections[".text"]
        first, last, section, begins = self.ranges[1][0], self.ranges[-1][1], self.section, set(self.functions)
        refs, calls = {}, {}
        regs, saved, wait, kind, target, before = {}, {}, 0, None, 0, None
        dead, switch, current, found, called = False, None, None, [], []
        for n, w in enumerate(self.words(start, size // 4)):
            at = start + 4 * n
            if at in begins:
                current, regs, saved, wait, dead, switch = at, {}, {}, 0, False, None
                found, called = refs.setdefault(at, []), calls.setdefault(at, [])
            elif at in saved:
                other = saved.pop(at)
                regs = dict(other) if dead else {r: v for r, v in regs.items() if other.get(r) == v}
                dead = False
            elif dead and not wait:
                regs, dead = (dict(switch), False) if switch is not None else ({}, True)
            op, rs, rt, rd = w >> 26, w >> 21 & 31, w >> 16 & 31, w >> 11 & 31
            low = ((w & 0xFFFF) ^ 0x8000) - 0x8000
            if op == 15:
                regs[rt] = ((w & 0xFFFF) << 16, 0)  # value, 0: upper half, 1: plus an index, 2: complete, 3: neither
            elif op in (9, 25) or op in MEMORY:
                value = None
                if rs == 28:
                    value, state = self.gp + low, 0
                elif rs in regs:
                    value, state = (regs[rs][0] + low) & 0xFFFFFFFF, regs[rs][1]
                if value is not None and (state < 2 or (state == 2 and op in MEMORY)):
                    if first <= value < last:
                        name = section(value)
                        if name:
                            found.append((value, name, op, at))
                    elif start <= value < first and state == 0 and op not in MEMORY:
                        found.append((value, ".text", op, at))
                if op not in MEMORY and value is not None:
                    regs[rt] = (value, 2 if state == 0 else 3)
                elif op in LOADS or op not in MEMORY:
                    regs.pop(rt, None)
            elif op == 0:
                f = w & 63
                if f in (0x21, 0x25, 0x2D) and rd:  # addu, or, daddu: copies and indexed addresses
                    a, b = regs.get(rs) if rs else None, regs.get(rt) if rt else None
                    if (a and not rt) or (b and not rs):
                        regs[rd] = a or b
                    elif f != 0x25 and bool(a) != bool(b):
                        regs[rd] = ((a or b)[0], 1 if (a or b)[1] < 2 else 3)
                    else:
                        regs.pop(rd, None)
                elif f == 9:
                    wait, kind = 2, "call"
                    regs.pop(rd, None)
                elif f == 8:
                    wait, kind = 2, "return" if rs == 31 else "switch"
                elif rd:
                    regs.pop(rd, None)
            elif op == 3 or op == 2:
                target = (at & 0xF0000000) | (w & 0x3FFFFFF) << 2
                inside = op == 2 and current is not None and current <= target < current + self.sizes[current]
                if not inside:
                    called.append(target)
                wait, kind = 2, "call" if op == 3 else "jump" if inside else "return"
            elif op in (1, 4, 5, 6, 7, 20, 21, 22, 23) or (op in (16, 17, 18) and rs == 8):
                wait, kind, target = 2, "branch", at + 4 + 4 * low
                if op in (4, 20) and rs == rt:
                    kind = "jump"
                elif op >= 20 or (op == 1 and rt & 2) or (op in (16, 17, 18) and rt & 2):
                    kind, before = "likely", dict(regs)  # the delay slot runs only when the branch is taken
            elif op in (8, 10, 11, 12, 13, 14, 24) or (op in (16, 17, 18) and rs < 4):
                regs.pop(rt, None)
            elif op == 0x1C and rd:
                regs.pop(rd, None)
            if wait:
                wait -= 1
                if not wait:
                    if kind == "call":
                        if called and called[-1] == self.object_base and 5 in regs:
                            self.objects.append((current, regs[5][0]))
                        for r in CALLER_SAVED:
                            regs.pop(r, None)
                    elif kind == "return":
                        dead = True
                    elif kind == "switch":
                        switch, dead = dict(regs), True
                    else:
                        if target > at:
                            other = saved.get(target, regs)
                            saved[target] = {r: v for r, v in other.items() if regs.get(r) == v}
                        dead = kind == "jump"
                        if kind == "likely":
                            regs = before
        return refs, calls


def rising(pairs):
    """The longest part of a sorted list of pairs in which the second members never fall."""
    tails, places, before = [], [], []
    for i, (_, value) in enumerate(pairs):
        k = bisect.bisect_right(tails, value)
        tails[k:k + 1], places[k:k + 1] = [value], [i]
        before.append(places[k - 1] if k else -1)
    result, i = [], places[-1] if places else -1
    while i >= 0:
        result.append(pairs[i])
        i = before[i]
    return result[::-1]


def near(pairs, order, limit):
    """[(first, second, distance)]: the pairs that lie at most `limit` bytes off the common order `order`."""
    left, right = [a for a, _ in order], [b for _, b in order]
    result = []
    for a, b in pairs:
        i, j = bisect.bisect_left(left, a), bisect.bisect_right(left, a)
        low, high = right[i - 1] if i else 0, right[j] if j < len(right) else 1 << 32
        off = max(low - b, b - high, 0)
        if off <= limit:
            result.append((a, b, off))
    return result


def components(count, after):
    """Tarjan's algorithm without recursion: a number for each node; nodes that reach each other get the same one.
    A node that comes later in the order never has a larger number."""
    index, low, number, stack, waiting = [-1] * count, [0] * count, [-1] * count, [], [False] * count
    seen = found = 0
    for root in range(count):
        if index[root] >= 0:
            continue
        work = [(root, 0)]
        while work:
            v, i = work.pop()
            if i == 0:
                index[v] = low[v] = seen
                seen += 1
                stack.append(v)
                waiting[v] = True
            down = False
            for j in range(i, len(after[v])):
                w = after[v][j]
                if index[w] < 0:
                    work += [(v, j + 1), (w, 0)]
                    down = True
                    break
                if waiting[w]:
                    low[v] = min(low[v], index[w])
            if down:
                continue
            if low[v] == index[v]:
                while True:
                    w = stack.pop()
                    waiting[w] = False
                    number[w] = found
                    if w == v:
                        break
                found += 1
            if work:
                low[work[-1][0]] = min(low[work[-1][0]], low[v])
    return number, found


class Order:
    """Things of several sections whose order is the order of the files, and links between things of one file.

    "The file of A is not later than the file of B" holds for neighbours in a section, and in both directions for a
    link. Things that such steps lead to from each other in a circle must come from one file: the components of the
    graph. For every component and section, `last` is the last thing that is certainly not later, `first` the first
    one that is certainly not earlier."""

    def __init__(self, sequences, links, steps=()):
        self.sequences = {name: sorted(items) for name, items in sequences.items()}
        self.node, count = {}, 0
        self.after = after = []
        for name, items in self.sequences.items():
            for i, item in enumerate(items):
                self.node[name, item] = count
                after.append([count + 1] if i + 1 < len(items) else [])
                count += 1
        self.link = {}
        for link in links:
            if link[0] in self.node and link[1] in self.node:
                x, y = self.node[link[0]], self.node[link[1]]
                after[x].append(y)
                after[y].append(x)
                self.link.setdefault((x, y), link)
                self.link.setdefault((y, x), link)
        for x, y in steps:
            if x in self.node and y in self.node:
                after[self.node[x]].append(self.node[y])
        self.number, found = components(count, after)
        self.last = {name: [-1] * found for name in self.sequences}
        self.first = {name: [len(items)] * found for name, items in self.sequences.items()}
        before = [[] for _ in range(found)]
        behind = [[] for _ in range(found)]
        for v in range(count):
            for w in after[v]:
                a, b = self.number[v], self.number[w]
                if a != b:
                    behind[a].append(b)
                    before[b].append(a)
        for name, items in self.sequences.items():
            last, first = self.last[name], self.first[name]
            for i, item in enumerate(items):
                c = self.number[self.node[name, item]]
                last[c], first[c] = max(last[c], i), min(first[c], i)
            for c in range(found - 1, -1, -1):  # from the start of the order to its end
                for p in before[c]:
                    last[c] = max(last[c], last[p])
            for c in range(found):
                for s in behind[c]:
                    first[c] = min(first[c], first[s])

    def of(self, name, item):
        return self.number[self.node[name, item]]

    def chain(self, a, b):
        """The links on a way from a to b that uses as few doubtful links as possible."""
        a, b = self.node[a], self.node[b]
        inside, cost, back = self.number[a], {a: 0}, {}
        queue = collections.deque([a])
        while queue:
            v = queue.popleft()
            if v == b:
                break
            for w in self.after[v]:
                if self.number[w] == inside:
                    link = self.link.get((v, w))
                    step = 1 if link and link[2] else 0
                    if cost[v] + step < cost.get(w, 1 << 30):
                        cost[w], back[w] = cost[v] + step, v
                        (queue.append if step else queue.appendleft)(w)
        links = []
        while b != a:
            links.append(self.link.get((back[b], b)))
            b = back[b]
        return [link for link in links if link and link[2]]

    def same(self, a, b):
        return self.number[self.node[a]] == self.number[self.node[b]]


class Evidence:
    """Everything the executable shows about its files."""

    def __init__(self, program, library=None, hide_ends=False):
        self.p = p = program
        self.library = library
        self.places = {n: to_version(globals()[n]) for n in (
            "GAME", "LIBRARIES", "INLINE", "INLINE_LIBRARIES", "TABLES", "SHARED_CONSTANTS", "SHARED_VARIABLES")}
        place = self.places
        self.normal = [f for f in p.functions if place["GAME"] <= f < place["INLINE"]]
        self.game = [f for f in self.normal if f < place["LIBRARIES"]]
        self.inline = [f for f in p.functions if f >= place["INLINE"]]
        self.game_inline = [f for f in self.inline if f < place["INLINE_LIBRARIES"]]
        if library:  # the same search in libraries whose files are known, to see how good it is
            self.game = [f for f in self.normal if any(a <= f < b for a, b in library)]
            self.game_inline = []
        self.used = {}
        for f in self.normal + self.inline:
            for address, section, op, _ in p.refs[f]:
                self.used.setdefault(self.kind(address, section), collections.defaultdict(set))[address].add(f)
        self.known = self.initialisers()
        self.starts = self.known
        if hide_ends:  # a test: how many of them do the other signs find?
            self.starts, self.ctors, self.dtors = {}, [], []
        self.constants()
        self.tables()

    def kind(self, address, section):
        """The sequence an address belongs to."""
        if section == ".rodata":
            return "constant" if address < self.places["SHARED_CONSTANTS"] else "shared constant"
        if section == ".data":
            return "variable" if address < self.places["TABLES"] else "table"
        if section == ".bss":
            return "zero" if address < self.places["SHARED_VARIABLES"] else "shared zero"
        return section

    def initialisers(self):
        """{first function behind the initialiser (and the clean-up) of a file: that function's predecessor}"""
        p = self.p
        lists = []
        for name in (".ctors", ".dtors"):
            address, size, _ = p.sections[name]
            lists.append([w for w in p.words(address, size // 4) if w in p.sizes])
        self.ctors, self.dtors = lists
        result = {}
        for f in self.ctors + self.dtors:
            i = bisect.bisect_right(p.functions, f)
            if i < len(p.functions) and p.functions[i] not in self.dtors:
                result[p.functions[i]] = f
        return result

    def constants(self):
        """The constants in the order of the section: what code or a table refers to, and texts that nothing uses."""
        p = self.p
        begin, size, _ = p.sections[".rodata"]
        end, used = self.places["SHARED_CONSTANTS"], self.used["constant"]
        self.pointers = {}  # place in .data: text it points to
        first, _, _ = p.sections[".data"]
        first += -first % 4
        for i, w in enumerate(p.words(first, (self.places["TABLES"] - first) // 4)):
            if begin <= w < end and w % 4 == 0:
                self.pointers[first + 4 * i] = w
        known = sorted(set(used) | set(self.pointers.values()))
        code = range(p.functions[0], p.functions[-1])
        self.unused = []
        for a, b in zip(known, known[1:] + [end]):
            text = p.text(a)
            at = a + len(text.encode()) + 1 if text else a + 4
            if not text:
                while at < b and p.words(a, 1)[0] in code and p.words(at, 1)[0] in code:  # the table of a switch
                    at += 4
            at += -at % 8
            while at < b:
                text = p.text(at)
                if text and at + len(text.encode()) < b:
                    self.unused.append(at)
                    at += len(text.encode()) + 1
                    at += -at % 8
                else:
                    at += 8
        self.all_constants = sorted(set(known) | set(self.unused))
        # texts that a table points to: they stand where the table is defined, in front of the functions that use it
        self.in_tables = {w for name in (".data", ".rodata") for w in p.words(*self.aligned(name)) if begin <= w < end}
        copied, self.texts = set(), collections.defaultdict(list)
        for f in self.normal + self.inline:
            for a, s, op, _ in p.refs[f]:
                if s == ".rodata" and op in MEMORY and a < end:  # a text that is loaded: written once for each use
                    item = self.all_constants[bisect.bisect_right(self.all_constants, a) - 1]
                    text = p.text(item)
                    if text and a <= item + len(text.encode()):
                        copied.add(text)
        for a in self.all_constants:
            text = p.text(a)
            if text and text not in copied and (a == begin or p.bytes(a - 1, 1) == b"\0"):
                self.texts[text].append(a)

    def tables(self):
        """{address of a table of virtual functions: the functions in it}"""
        p = self.p
        begin, size, _ = p.sections[".data"]
        known = sorted(self.used["table"])
        self.slots = {}
        for a, b in zip(known, known[1:] + [begin + size]):
            functions = []
            for w in p.words(a, (b - a) // 4) if a % 4 == 0 else ():
                if w in p.sizes:
                    functions.append(w)
                elif functions or w:  # the table ends; the first words of a table can be zero
                    break
            if functions:
                self.slots[a] = functions

    def aligned(self, name):
        """(address of the first word in a section, number of words)"""
        first, size, _ = self.p.sections[name]
        return first + -first % 4, (size - -first % 4) // 4

    def part(self, f):
        return "inline" if f >= self.places["INLINE"] else "normal"

    def links(self):
        """[(thing, thing, doubt, kind)]: things that come from one file; doubt 0 for the links that are certain."""
        p, used, result = self.p, self.used, []

        def by_order(name, kind, functions, distance, everything=False):
            """Links between functions and the things that only one function uses, as far as they fit the order."""
            here = set(functions)
            if self.library and kind != "constant":
                return  # C: other files can use a variable
            pairs = sorted((f, a) for a, fs in used[kind].items() for f in fs if f in here
                           and (not self.library or self.own(a)))
            single = [(f, a) for f, a in pairs if len(used[kind][a]) == 1]
            for f, a, off in near(pairs if everything else single, rising(single), distance):
                doubt = 2 + off if not everything else 0 if len(used[kind][a]) == 1 else 1
                result.append(((self.part(f), f), (kind, a), doubt, name))

        by_order("constant", "constant", self.game, 0x2800, True)
        by_order("constant", "constant", self.game_inline, 0x2800, True)
        pairs = sorted(self.pointers.items())
        result += [(("variable", a), ("constant", b), 0, "pointer") for a, b, _ in near(pairs, rising(pairs), 0x2800)]
        by_order("variable", "variable", self.game, 0x40)
        by_order("variable", "zero", self.game, 0x100)
        by_order("table in code", "table", self.game_inline, 0x100)
        first = {}
        for table, functions in sorted(self.slots.items()):
            for f in functions:
                first.setdefault(f, table)
        for part in (self.game_inline, self.game):
            pairs = sorted((f, first[f]) for f in part if f in first)
            result += [((self.part(f), f), ("table", a), 2 + off, "function in a table")
                       for f, a, off in near(pairs, rising(pairs), 0x100)]
        # An inline function that is not expanded stands in the first file that uses it.
        users = collections.defaultdict(set)
        for f in self.normal + self.inline:
            for t in p.calls[f] + [a for a, s, _, _ in p.refs[f] if s == ".text"]:
                if t in p.sizes and t >= self.places["INLINE"] and t != f:
                    users[t].add((self.part(f), f))
        for table, functions in self.slots.items():
            for f in functions:
                if f >= self.places["INLINE"]:
                    users[f].add(("table", table))
        self.steps, chosen = [], {"normal": [], "inline": [], "table": []}
        for g, us in users.items():
            if g < self.places["INLINE_LIBRARIES"]:
                self.steps += [(("inline", g), u) for u in us if u[0] != "table"]
                if len({kind for kind, _ in us}) == 1:
                    kind, user = min(us)
                    chosen[kind].append((g, user))
        for kind, limit in (("normal", 0x400), ("table", 0x400)):
            pairs = sorted(chosen[kind])
            result += [(("inline", g), (kind, u), 2 + off, "first user")
                       for g, u, off in near(pairs, rising(pairs), limit)]
        result += [(("inline", g), ("inline", u), 2 + abs(g - u) // 16, "first user")
                   for g, u in chosen["inline"] if abs(g - u) <= 0x4000]
        return result

    def own(self, a):
        """True for a constant that no other file can see, also in C, where a table of constants can have users in
        other files: a text that is passed on by its address, or the table of a switch statement."""
        word = self.p.words(a - a % 4, 1)[0]
        return a in self.texts.get(self.p.text(a), ()) or self.p.functions[0] < word < self.p.functions[-1]

    def separate(self):
        """[(thing, thing, sign)]: pairs of neighbours in one section that certainly come from two files."""
        here = set(self.game)
        result = [(("normal", before), ("normal", f), "initialiser") for f, before in self.starts.items()
                  if f in here and before in here]
        if not self.library:
            result += [(("constant", a), ("constant", b), "header text")
                       for a, b in zip(self.all_constants, self.all_constants[1:])
                       if b not in self.used["constant"] and self.p.text(b) == HEADER_TEXT]
        for text, places in self.texts.items():
            result += [(("constant", a), ("constant", b), "text twice") for a, b in zip(places, places[1:])
                       if b - a > 32 or a in self.used["constant"]]  # else a table of names that nothing uses
        return result

    def order(self):
        """The order with the largest set of links that does not contradict what is certain."""
        links, apart = self.links(), self.separate()
        self.found, self.dropped = len(links), 0  # links, and how many contradict what is certain
        while True:
            order = Order(self.sequences(), links, self.steps)
            drop = set()
            for a, b, _ in apart:
                chain = order.chain(b, a) if order.same(a, b) else ()
                if chain:
                    drop.add(max(chain, key=lambda link: link[2:]))
            if not drop:
                return order
            self.dropped += len(drop)
            links = [link for link in links if link not in drop]

    def sequences(self):
        return {"normal": self.game, "inline": self.inline, "constant": self.all_constants,
                "variable": sorted(set(self.used["variable"]) | set(self.pointers)), "zero": sorted(self.used["zero"]),
                "table": sorted(self.used["table"])}


class Border:
    """A place between two files. In every section it lies behind thing number `low` and not behind number `high`."""

    def __init__(self, order, a, b, sign):
        x, y = order.number[order.node[a]], order.number[order.node[b]]
        self.low = {name: last[x] for name, last in order.last.items()}
        self.high = {name: first[y] for name, first in order.first.items()}
        self.signs = [sign]
        self.sure = False
        self.at, self.allowed, self.range = {}, {"normal": [], "inline": []}, (0, 0)

    def meets(self, other):
        return all(max(self.low[n], other.low[n]) < min(self.high[n], other.high[n]) for n in self.low)

    def within(self, other):
        return all(other.low[n] <= self.low[n] and self.high[n] <= other.high[n] for n in self.low)

    def narrow(self, other):
        for n in self.low:
            self.low[n], self.high[n] = max(self.low[n], other.low[n]), min(self.high[n], other.high[n])

    def key(self):
        return (self.high["constant"] + self.low["constant"], self.high["normal"] + self.low["normal"])


class Files:
    """The borders between the files, from all signs together."""

    def __init__(self, evidence):
        self.e = e = evidence
        self.p = e.p
        self.o = e.order()
        self.place = {f: i for i, f in enumerate(e.game)}
        self.header_copies()
        self.borders = []
        self.count = collections.Counter()
        self.search()

    # -- signs ---------------------------------------------------------------------------------------------------

    def code(self, f):
        """What a function does without the places of its own constants: equal for the copies of a header's function."""
        words = tuple(w & 0xFC000000 if w >> 26 in (2, 3) else
                      w & 0xFFFF0000 if w >> 26 == 15 or ((w >> 26 in (9, 13) or w >> 26 >= 32 or w >> 26 in (30, 31))
                                                          and w >> 21 & 31 != 29) else w
                      for w in self.p.words(f, self.p.sizes[f] // 4))
        return words, tuple(self.p.calls[f]), tuple(a for a, s, _, _ in self.p.refs[f] if s in (".data", ".bss"))

    def header_copies(self):
        """Functions that a header defines as static: the same code once in each file that includes or uses it. Without
        `inline` they stand at the start of the file, with it at its end. Both kinds are learnt from the files whose end
        is known."""
        e, game, place = self.e, self.e.game, self.place
        code = {f: self.code(f) for f in game}
        copies = collections.defaultdict(list)
        for f in game:
            copies[code[f]].append(f)
        here = set(game)
        ends = {f for f in e.starts if f in here}
        self.window = set()  # functions between the static initialisation of a file and its initialiser
        for c in e.ctors:
            if c in here and self.p.calls[c] and self.p.calls[c][0] in here:
                self.window |= set(game[place[self.p.calls[c][0]] + 1:place[c]])

        def size(k):
            return 4 * len(k[0])

        def joined(a, b):
            return self.o.same(("normal", a), ("normal", b))

        front = collections.Counter()
        for f in ends:
            i, found = place[f], set()
            while i < len(game) and i - place[f] < 12 and len(copies[code[game[i]]]) > 1 and size(code[game[i]]) >= 32:
                found.add(code[game[i]])  # a pair of equal constructors counts once
                i += 1
            front.update(found)
        front = {k for k, n in front.items() if n > 1}
        while True:
            wrong = {k for k in front for f in copies[k] if place[f] and f not in ends
                     and code[game[place[f] - 1]] not in front and joined(game[place[f] - 1], f)}
            if not wrong:
                break
            front -= wrong
        back = collections.Counter(code[f] for f in self.window)
        self.back = {k for k, n in back.items() if n > 1 and size(k) >= 16 and len(copies[k]) >= n}
        self.front_functions = {f for k in front for f in copies[k]}
        self.back_functions = {f for k in self.back for f in copies[k]} | self.window
        self.front_starts, seen = [], set()
        for f in sorted(self.front_functions):
            i = place[f]
            if f in ends or game[i - 1] not in self.front_functions or code[f] in seen:
                self.front_starts.append(f)
                seen = set()
            seen.add(code[f])

    def evidence(self):
        """[(thing, thing, sign, certain)] in the order in which it is used."""
        e, p, o, game, place = self.e, self.p, self.o, self.e.game, self.place
        result = [(a, b, sign, True) for a, b, sign in e.separate() if sign == "initialiser"]
        result += [(("normal", game[place[f] - 1]), ("normal", f), "header function", True)
                   for f in self.front_starts if place[f]]
        result += [(a, b, sign, True) for a, b, sign in e.separate() if sign == "header text"]
        # from the constants of inline functions back to those of normal ones: a new file
        used = e.used["constant"]
        inline_texts = {p.text(a) for a, fs in used.items() if all(f >= e.places["INLINE"] for f in fs)}
        previous, between, copies, weak = None, False, False, []
        for a in o.sequences["constant"]:
            normal = [f for f in used.get(a, ()) if f in place]
            if normal:
                if (between or copies) and previous is not None and not all(f in self.back_functions for f in normal):
                    if not o.same(("constant", previous), ("constant", a)):
                        pair = ("constant", previous), ("constant", a)
                        if between:
                            result.append((*pair, "inline constants", False))
                        else:
                            weak.append((*pair, "unused copy", False))
                previous, between, copies = a, False, False
            elif a in e.in_tables and p.text(a):
                continue
            elif a in used:
                between = between or all(f >= e.places["INLINE"] for f in used[a])
            elif p.text(a) in inline_texts:
                copies = True
        for f in sorted(self.back_functions - self.window):
            i = place[f]
            if game[i + 1] not in self.back_functions and not o.same(("normal", f), ("normal", game[i + 1])):
                result.append((("normal", f), ("normal", game[i + 1]), "header function at the end", False))
        doubles = [(a, b, sign, True) for a, b, sign in e.separate() if sign == "text twice"
                   and not o.same(a, b)]
        doubles.sort(key=lambda d: (o.first["constant"][o.number[o.node[d[1]]]],
                                    -o.last["constant"][o.number[o.node[d[0]]]]))
        # two classes of objects: usually two files; the names of the classes show their order
        classes, here = [], set(game) | set(e.game_inline)
        named = sorted({(a, p.text(a, certain=True)) for f, a in p.objects if f in here and ("constant", a) in o.node})
        for (a, name), (b, following) in zip(named, named[1:]):
            if name != following and not o.same(("constant", a), ("constant", b)):
                classes.append((("constant", a), ("constant", b), "object class", False))
        read = [(("normal", game[place[f] - 1]), ("normal", f), "subject", False)
                for f in map(to_version, BY_HAND) if place.get(f)]
        return result + doubles + classes + weak + read

    # -- places --------------------------------------------------------------------------------------------------

    def search(self):
        """The smallest set of borders that explains every sign."""
        linked = [link[1][1] for link in self.o.link.values() if link[3] == "constant"]
        first, last = min(linked), max(linked)  # the part of the constants that belongs to these functions
        for a, b, sign, certain in self.evidence():
            if a[0] == "constant" and (a[1] < first or b[1] > last):
                continue
            new = Border(self.o, a, b, sign)
            if any(new.low[n] >= new.high[n] for n in new.low):
                self.count[sign, "impossible"] += 1
                continue
            inside = [x for x in self.borders if x.within(new)]
            if inside:
                self.count[sign, "explained"] += 1
                if len(inside) == 1:  # the only border between the two things
                    inside[0].signs.append(sign)
                    inside[0].sure = inside[0].sure or certain
                continue
            meeting = [x for x in self.borders if x.meets(new)]
            if sign == "header text" and len(meeting) > 1:  # it belongs to one of them; the texts have their order
                free = [x for x in meeting if sign not in x.signs]
                if len(free) == 1 or (free and self.marks_left(a[1], free) == len(free)):
                    meeting = [min(free, key=lambda x: x.high["normal"])]
                else:
                    (free or meeting)[0].signs.append(sign)
                    self.count[sign, "explained"] += 1
                    continue
            if meeting:
                x = max(meeting, key=lambda x: min(x.high["constant"], new.high["constant"])
                        - max(x.low["constant"], new.low["constant"]))
                x.narrow(new)
                x.signs.append(sign)
                x.sure = x.sure or (certain and len(meeting) == 1)
                self.count[sign, "narrows"] += 1
                continue
            new.sure = certain
            self.borders.append(new)
            self.count[sign, "new"] += 1
        self.borders.sort(key=Border.key)
        self.settle()

    def marks_left(self, behind, borders):
        """How many header texts behind a constant could belong to one of these borders."""
        items, top = self.o.sequences["constant"], max(x.high["constant"] for x in borders)
        return sum(self.p.text(a) == HEADER_TEXT and a not in self.e.used["constant"] for a in items[:top + 1]
                   if a > behind)

    def bonds(self):
        """{function: [(function, weight)]}: calls, variables and tables that few functions share."""
        e, p, result = self.e, self.p, collections.defaultdict(collections.Counter)
        for f in e.game + e.game_inline:
            for t in p.calls[f]:
                if t in p.sizes and t != f:
                    result[f][t] += 3
                    result[t][f] += 3
        first = {}
        for table, functions in sorted(e.slots.items()):
            for f in functions:
                first.setdefault(f, table)
        shared = [fs for kind in ("variable", "zero", "table") for fs in e.used[kind].values() if 1 < len(fs) <= 8]
        by_table = collections.defaultdict(set)
        for f, table in first.items():
            by_table[table].add(f)
        shared += [fs for fs in by_table.values() if 1 < len(fs) <= 60]
        for fs in shared:
            for a in fs:
                for b in fs:
                    if a != b:
                        result[a][b] += 2
        return result

    def best(self, name, low, high, floor, ceiling, other=()):
        """(place, all possible places): the place in (low, high] that cuts the fewest bonds between the functions
        floor .. ceiling; the last one of equal places, because inline functions stand at the end of a file. `other`:
        the functions of the file before and of the file behind the border in the other part of the program."""
        items, o = self.o.sequences[name], self.o
        allowed = [i for i in range(low + 1, high + 1)
                   if i <= 0 or i >= len(items) or o.of(name, items[i - 1]) != o.of(name, items[i])]
        if name == "normal":  # the two copies of a constructor or destructor stay together
            allowed = [i for i in allowed if i not in self.twins] or allowed
        if len(allowed) < 2 or name not in ("normal", "inline"):
            return allowed[-1], allowed
        cost = collections.Counter()
        index = {items[i]: i for i in range(max(floor, low - 60), min(ceiling, high + 60, len(items)))}
        for i in range(low + 1, high):
            for t, weight in self.bond[items[i]].items():
                j = index.get(t)
                if j is not None and j != i:
                    weight /= 1 + abs(i - j) / 8
                    if low < j < high:
                        weight /= 2  # seen from both ends
                    for k in range(min(i, j) + 1, max(i, j) + 1):
                        cost[k] += weight
                elif other and t in other[0]:
                    for k in range(low + 1, i + 1):
                        cost[k] += weight
                elif other and t in other[1]:
                    for k in range(i + 1, high + 1):
                        cost[k] += weight
        return min(allowed, key=lambda i: (round(cost[i], 3), -i)), allowed

    def settle(self):
        """Chooses one place in every section for every border."""
        self.bond = self.bonds()
        o, sequences = self.o, self.o.sequences
        game = self.e.game
        code = {f: self.code(f) for f in game}
        self.twins = {i for i in range(1, len(game)) if code[game[i - 1]] == code[game[i]]
                      and game[i] not in self.front_functions}
        limit = {"normal": len(self.e.game), "inline": len(self.e.game_inline)}
        previous, exact_start = {name: 0 for name in sequences}, True
        for border in self.borders:
            border.range = border.low["normal"], border.high["normal"]
        for n, border in enumerate(self.borders):
            following = self.borders[n + 1] if n + 1 < len(self.borders) else None
            for name in ("normal", "constant", "inline", "variable", "zero", "table"):
                low, high = max(border.low[name], previous[name] - 1), border.high[name]
                if high <= low:
                    border.at[name] = previous[name]
                    continue
                ceiling = following.high[name] if following else limit.get(name, high)
                other = ()
                if name in border.allowed:
                    part = "inline" if name == "normal" else "normal"
                    left, right = ((border.low[part] + 1, border.high[part]) if name == "normal" else
                                   (border.at[part], border.at[part]))
                    end = following.low[part] + 1 if following else limit[part]
                    other = set(sequences[part][previous[part]:left]), set(sequences[part][right:end])
                place, allowed = self.best(name, low, high, previous[name], ceiling, other)
                if name == "normal" and len(allowed) > 1 and exact_start:
                    alike = self.alike(previous[name], allowed)
                    if len(alike) == 1:
                        place, allowed = alike[0], alike
                border.at[name] = place
                if name in border.allowed:
                    border.allowed[name] = allowed
                items = sequences[name]
                if 0 < place < len(items):
                    exact = Border(o, (name, items[place - 1]), (name, items[place]), "")
                    if border.meets(exact):
                        border.narrow(exact)
            exact_start = len(border.allowed["normal"]) == 1
            previous = dict(border.at)

    def alike(self, start, places):
        """Those of the places where a file would begin like the file before: with a function of the same shape that
        uses other things. Files that were made from one pattern do, such as the classes for the tables of the game.
        (The same function again would be the second copy of a constructor.)"""
        game, sizes = self.e.game, self.p.sizes
        if sizes[game[start]] < 64:
            return []
        first, result = self.code(game[start]), []
        for i in places:
            if start < i < len(game) and sizes[game[i]] == sizes[game[start]]:
                code = self.code(game[i])
                if code[0] == first[0] and code != first:
                    result.append(i)
        return result

    # -- the list ------------------------------------------------------------------------------------------------

    def files(self):
        """[(border in front of it or None, normal functions, inline functions)]"""
        result, start, border = [], {"normal": 0, "inline": 0}, None
        ends = [(b, b.at) for b in self.borders]
        ends.append((None, {"normal": len(self.e.game), "inline": len(self.e.game_inline)}))
        for following, at in ends:
            normal = self.e.game[start["normal"]:at["normal"]]
            inline = self.e.game_inline[start["inline"]:at["inline"]]
            if normal or inline:
                result.append((border, normal, inline))
                border = following
            elif border and following:  # two borders at one place
                following.signs += border.signs
                following.sure = following.sure or border.sure
                border = following
            else:
                border = following or border
            start = at
        return result

    def reasons(self, functions):
        """What the executable says about the subject of a file: classes, names in the style of classes, and names that
        no other file has."""
        p, here = self.p, set(functions)
        classes = [p.text(name, certain=True) for f, name in p.objects if f in here]
        like_classes, names = [], []
        for f in functions:
            for a, section, _, _ in p.refs[f]:
                text = p.text(a) if section == ".rodata" else None
                if not text:
                    continue
                for found in SIGNATURE.findall(text):
                    name = found[0] or found[1]
                    if not name.startswith(("basic_", "std")):
                        classes.append(name)
                places = self.e.texts.get(text, ())
                if CLASS_NAME.fullmatch(text) and len(places) <= 3:
                    like_classes.append((len(places), text))
                elif NAME.fullmatch(text) and places == [a]:
                    names.append(text)
        names.sort(key=lambda n: (not n.endswith((".exdb", ".cc")), "_" not in n and "/" not in n))
        classes = list(dict.fromkeys(classes))[:5]
        found = [f"class {name}" for name in classes]
        others = [n for _, n in sorted(dict.fromkeys(like_classes), key=lambda x: x[0]) if n not in classes][:3]
        return "; ".join(found + others + list(dict.fromkeys(names))[:max(1, 4 - len(found) - len(others))])

    def rows(self):
        """The list as dictionaries with the names of COLUMNS, without what people write."""
        p = self.p
        for border, normal, inline in self.files():
            row = dict.fromkeys(COLUMNS, "")
            functions = normal + inline
            row.update(first=f"{functions[0]:08X}", why=self.reasons(functions), functions=len(normal),
                       bytes=sum(p.sizes[f] for f in normal), last=f"{normal[-1]:08X}" if normal else "",
                       inline_first=f"{inline[0]:08X}" if inline else "", inline=len(inline),
                       inline_bytes=sum(p.sizes[f] for f in inline), border="start", place="exact",
                       inline_place="exact", versions="U")
            if border:
                row["border"] = "certain" if border.sure else "likely"
                row["sign"] = ", ".join(sorted(set(border.signs), key=SIGNS.index))
                for column, part, functions in (("place", "normal", self.e.game),
                                                ("inline_place", "inline", self.e.game_inline)):
                    places = border.allowed[part]
                    if len(places) > 1:
                        first, last = (functions[min(i, len(functions) - 1)] for i in (places[0], places[-1]))
                        row[column] = f"{len(places)} places, {first:08X} to {last:08X}"
            yield row


def read_list():
    if not LIST.exists():
        return []
    lines = [line for line in LIST.read_text(encoding="utf-8").splitlines() if line and not line.startswith("#")]
    return [dict(zip(lines[0].split("\t"), line.split("\t"))) for line in lines[1:]]


def write_list(rows):
    lines = ["\t".join(COLUMNS)] + ["\t".join(str(row[c]) for c in COLUMNS) for row in rows]
    LIST.parent.mkdir(parents=True, exist_ok=True)
    LIST.write_text("\n".join(lines) + "\n", encoding="utf-8", newline="\n")


def write(files):
    """docs/game/files.tsv. A file keeps its name as long as its first function stays the same."""
    old = {row["first"]: row for row in read_list()}
    rows = list(files.rows())
    for row in rows:
        row.update({c: old.get(row["first"], {}).get(c, "") for c in KEPT})
        if old.get(row["first"], {}).get("place") == row["place"]:
            row["versions"] = old[row["first"]]["versions"]
    write_list(rows)
    lost = sorted(set(old) - {row["first"] for row in rows})
    print(f"{LIST.relative_to(ROOT).as_posix()}: {len(rows)} files, "
          f"{sum(not row['name'] for row in rows)} of them without a name")
    if lost:
        print("no longer the start of a file, names dropped:", ", ".join(f"{f} {old[f]['name']}" for f in lost))


def summary(files):
    p, listed = files.p, files.files()
    borders = [b for b, _, _ in listed if b]
    print(f"{VERSION}: {len(listed)} files with {len(files.e.game):,} normal and {len(files.e.game_inline):,} inline "
          f"functions; {sum(b.sure for b in borders)} borders certain, {sum(not b.sure for b in borders)} likely")
    for part in ("normal", "inline"):
        places = [b.allowed[part] or [0] for b in borders]
        print(f"{part} functions: {sum(len(x) == 1 for x in places)} borders at an exact place; "
              f"{sum(x[-1] - x[0] for x in places):,} functions can belong to the file before or behind a border")
    print(f"{files.e.found:,} links between things of one file, {files.e.dropped} left out: they contradict a certain "
          "border")
    print("sign                         borders   first to show one")
    for sign in SIGNS:
        print(f"{sign:27} {sum(sign in b.signs for b in borders):8} {files.count[sign, 'new']:12}")
    sizes = sorted(sum(p.sizes[f] for f in n + i) for _, n, i in listed)
    print(f"bytes per file: median {sizes[len(sizes) // 2]:,}, largest {sizes[-1]:,}")


def compare(files):
    """Marks the borders of the list that this version shows too."""
    rows, letter = read_list(), VERSION_LETTER[VERSION]
    index = {f: i for i, f in enumerate(files.e.game)}
    at = {b.at["normal"] for b in files.borders}
    same = near_by = missing = unknown = joined = 0
    for before, row in zip(rows, rows[1:]):
        row["versions"] = row["versions"].replace(letter, "")
        f = to_version(int(row["first"], 16))
        last = to_version(int(before["last"], 16)) if before["last"] else None
        joined += f in index and last in index and files.o.same(("normal", last), ("normal", f))
        if f not in index:
            unknown += 1  # the function differs, or the file has inline functions only
        elif index[f] in at or any(b.range[0] < index[f] <= b.range[1] for b in files.borders):
            same += index[f] in at
            near_by += index[f] not in at
            row["versions"] += letter
        else:
            missing += 1
    write_list(rows)
    print(f"{VERSION}: of {len(rows) - 1} borders {same} at the same function, {near_by} in the range of a border, "
          f"{missing} not shown, {unknown} not comparable; {joined} contradicted")


# -- tests -------------------------------------------------------------------------------------------------------

def known_files(folder, functions, program):
    """{function: source file} for a library: from its sources in src/lib, or from the messages in its code."""
    names, places = collections.defaultdict(list), {}
    for name, address in named_addresses().items():
        names[address].append(name)
    for path in sorted((ROOT / "src" / "lib" / folder).rglob("*.c")) if folder else ():
        text = re.sub(r"/\*.*?\*/", "", path.read_text(encoding="utf-8", errors="replace"), flags=re.S)
        for name in re.findall(r"^(?!\s|#|typedef|extern)[^;{}=\n]*?\b(\w+)\s*(?:\(|_PARAMS)", text, re.M):
            places.setdefault(name, set()).add(path.name)
        for name in re.findall(r"_DEFUN\s*\(\s*(\w+)", text):
            places.setdefault(name, set()).add(path.name)
    result = {}
    for f in functions:
        if not folder:
            files = {t for a, s, _, _ in program.refs[f] if s == ".rodata"
                     for t in [program.text(a)] if t and re.fullmatch(r"\w+\.c", t)}
        else:
            files = set()
            for name in names[f]:
                plain = re.sub(r"^(normal|little2|big2|ascii|latin1|utf8|utf16|unknown)_", "", name)  # expat's prefixes
                static = re.sub(r"_[0-9A-F]{8}$", "", name)
                files |= places.get(name) or places.get(static) or places.get(plain) or set()
        if len(files) == 1:
            result[f] = files.pop()
    return result


def check(program):
    """How good the search is, where the answer is known."""
    hidden = Files(Evidence(program, hide_ends=True))
    index = {f: i for i, f in enumerate(hidden.e.game)}
    ends = [index[f] for f, before in hidden.e.known.items() if f in index and before in index]
    at = {b.at["normal"] for b in hidden.borders}
    exact = sum(i in at for i in ends)
    ranged = sum(i not in at and any(b.range[0] < i <= b.range[1] for b in hidden.borders) for i in ends)
    joined = sum(hidden.o.same(("normal", hidden.e.game[i - 1]), ("normal", hidden.e.game[i])) for i in ends)
    print(f"file ends known from .ctors, hidden: {len(ends)}; found at the place {exact}, in the range of a border "
          f"{ranged}, not found {len(ends) - exact - ranged}; functions of two files joined at {joined}")
    # from the static initialisation of a file to its initialiser everything is one file: a border there is wrong
    address, size, _ = program.sections[".ctors"]
    inside = set()
    for c in program.words(address, size // 4):
        if c in index and program.calls[c] and program.calls[c][0] in index:
            inside |= set(range(index[program.calls[c][0]] + 1, index[c] + 1))
    wrong = sum(set(range(b.range[0] + 1, b.range[1] + 1)) <= inside for b in hidden.borders)
    print(f"places that are certainly inside a file: {len(inside)}; borders set there {wrong}, "
          f"in the whole game {len(hidden.borders)} at {len(index)} places")
    for name, (folder, first, last) in KNOWN_LIBRARIES.items():
        found = Files(Evidence(program, library=[(first, last)]))
        game = found.e.game
        files = known_files(folder, game, program)
        known = [i for i, f in enumerate(game) if f in files]
        spans = [(a, b) for a, b in zip(known, known[1:]) if files[game[a]] != files[game[b]]]
        places = {i for a, b in spans for i in range(a + 1, b + 1)}
        inside = set(range(known[0] + 1, known[-1] + 1)) - places
        exact = sum(b.at["normal"] in places for b in found.borders)
        wrong = sum(set(range(b.range[0] + 1, b.range[1] + 1)) <= inside for b in found.borders)
        joined = sum(all(found.o.same(("normal", game[i - 1]), ("normal", game[i])) for i in range(x + 1, y + 1))
                     for x, y in spans)
        near_by = len(found.borders) - exact - wrong
        print(f"{name}: {len(set(files.values()))} files, {len(spans)} borders known; {len(found.borders)} set: "
              f"{exact} at the right place, {near_by} near it (the range says so), {wrong} wrong; "
              f"functions of two files joined at {joined}")


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--write", action="store_true", help="write docs/game/files.tsv (NTSC-U only)")
    group.add_argument("--compare", action="store_true", help="mark the borders that VERSION shows too")
    group.add_argument("--check", action="store_true", help="test the search where the answer is known (NTSC-U only)")
    args = parser.parse_args()
    if VERSION != BASE_VERSION and (args.write or args.check):
        parser.error("the list and the tests are for NTSC-U: do not set VERSION")
    if not BASEROM.exists():
        sys.exit(f"missing: {BASEROM.relative_to(ROOT).as_posix()} (the executable from your own disc)")
    sizes = function_sizes()
    if not sizes:
        sys.exit("the functions come from the split: run splat first (docs/build/building.md)")
    program = Program(BASEROM, sizes)
    if args.check:
        check(program)
        return
    files = Files(Evidence(program))
    if args.write:
        write(files)
    elif args.compare:
        compare(files)
    summary(files)


if __name__ == "__main__":
    main()
