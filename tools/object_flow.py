"""Which object every parameter of every function points to, read from the machine code.

usage: python3 tools/object_flow.py FUNCTION ...     what the tool knows about these functions
       python3 tools/object_flow.py --classes        all classes with a table of virtual functions

tools/shared_struct.py uses it: a local struct in a source says what somebody thought, the machine code says what is there.
Needs the split in asm/ (NTSC-U). The first run reads it once, about a minute, and keeps the result in build/.

For each function the script follows the parameters through registers and the stack and writes down every load and store
through them (`lw 0x1C(object)`), every call that gets such a pointer, and what is returned. Then the types travel through the
program: the functions in a table of virtual functions get an object of that class, a function that is called with it gets it
as well, a field that such a pointer is stored in holds it, and a function that hands its parameter on to a method of a class
has an object of that class. A function that gets objects of several classes belongs to the class they are all derived from,
or to none (a list, memcpy).

A value is a pair (root, offset). Roots: ("p", 0) the first parameter, ("f", root, offset) what is stored there, ("r", name,
place) the result of a call, ("g", symbol) an address, ("s",) the stack, ("c",) a number.
"""
import collections
import pathlib
import pickle
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import symbols  # noqa: E402

ROOT = symbols.ROOT
CACHE = ROOT / "build" / "object_flow.pickle"
LINE = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*?)\s*$")
MEMORY = re.compile(r"^(-?0x[0-9A-F]+|-?\d+|%lo\((\w+)(?: \+ (0x[0-9A-F]+))?\))\((\$\w+)\)$")
SYMBOL = re.compile(r"^%(hi|lo)\((\w+)(?: \+ (0x[0-9A-F]+))?\)$")
SIZES = {"lb": 1, "lbu": 1, "sb": 1, "lh": 2, "lhu": 2, "sh": 2, "lw": 4, "lwu": 4, "sw": 4, "lwc1": 4, "swc1": 4,
         "ld": 8, "sd": 8, "lq": 16, "sq": 16, "lqc2": 16, "sqc2": 16,
         "ldl": 8, "ldr": 8, "sdl": 8, "sdr": 8, "lwl": 4, "lwr": 4, "swl": 4, "swr": 4}
ARGUMENTS = ("$a0", "$a1", "$a2", "$a3", "$t0", "$t1", "$t2", "$t3")
CLOBBERED = ("$v0", "$v1", "$at", *ARGUMENTS, "$t4", "$t5", "$t6", "$t7", "$t8", "$t9", "$ra")
MOVES = ("daddu", "addu", "or", "por", "dadd", "add")
DEPTH = 4
GAME_LIBRARY = (0x003A6CF0, 0x00441F40)  # functions of libraries: they get objects of all kinds


def number(text):
    return int(text, 0)


def arguments(passed):
    return [(k, v) for k, v in passed.items() if k != "place"]


def deep(root):
    return 1 + deep(root[1]) if root[0] == "f" else 0


class Function:
    """One function: its loads and stores, calls, stored pointers and results, as values."""

    def __init__(self, name):
        self.name = name
        self.accesses = collections.Counter()   # (root, offset, instruction, indexed): how often
        self.calls = []                         # (name or ("v", object, table offset, slot), {argument: value})
        self.stores = []                        # (root, offset, value): a pointer that is stored
        self.returns = set()


def read_split():
    """{name: [(address, mnemonic, operands) or label]} of all functions, and {table: [functions]} from the data."""
    functions, current = {}, None
    for path in sorted((ROOT / "asm").glob("*.s")):
        for line in path.open(encoding="utf-8", errors="replace"):
            m = LINE.match(line)
            if m:
                if current is not None:
                    current.append((int(m.group(1), 16), m.group(2), m.group(3).split(", ") if m.group(3) else []))
                continue
            m = re.match(r"\s*(glabel|jlabel|endlabel|dlabel)?\s*([.\w]+):?\s*$", line)
            if not m:
                continue
            if m.group(1) == "glabel":
                current = functions.setdefault(m.group(2), [])
            elif m.group(1) == "endlabel":
                current = None
            elif current is not None and m.group(2).startswith(".L"):
                current.append((m.group(1) or "label", m.group(2)))
    tables, name = {}, None
    for path in sorted((ROOT / "asm" / "data").glob("*.s")):
        for line in path.open(encoding="utf-8", errors="replace"):
            if line.startswith("dlabel "):
                name = line.split()[1]
                tables[name] = []
            elif line.startswith("enddlabel"):
                name = None
            elif name:
                m = re.match(r"\s*/\*[^*]*\*/\s+\.word\s+([A-Za-z_]\w*)\s*$", line)
                if m and m.group(1) in functions:
                    tables[name].append(m.group(1))
                else:
                    if m or ".word 0x00000000" not in line:
                        name = None if tables[name] else name
                    if not tables.get(name or ""):
                        name = None
    return functions, {n: t for n, t in tables.items() if t}


def blocks_of(code):
    """[(instructions, [next blocks], falls into a label)]: each instruction list ends behind the delay slot."""
    starts, labels, tabled = {0}, {}, []
    for i, item in enumerate(code):
        if len(item) == 2:
            labels[item[1]] = i
            starts.add(i)
            if item[0] == "jlabel":
                tabled.append(item[1])
        elif item[1][0] in "bj" and item[1] not in ("break", "jal", "jalr"):
            starts.add(i + 2)
    order = sorted(s for s in starts if s < len(code))
    index = {s: n for n, s in enumerate(order)}
    result = []
    for n, start in enumerate(order):
        end = order[n + 1] if n + 1 < len(order) else len(code)
        items = [c for c in code[start:end] if len(c) == 3]
        jump = next((c for c in items[-2:] if c[1][0] in "bj" and c[1] not in ("break", "jal", "jalr")), None)
        following = [n + 1] if n + 1 < len(order) else []
        likely = False
        if jump:
            target = jump[2][-1] if jump[2] else ""
            if jump[1] == "jr":
                following = [] if target == "$ra" else [index[labels[t]] for t in tabled]
            elif jump[1] in ("j", "b"):
                following = [index[labels[target]]] if target in labels else []
            elif target in labels:
                likely = jump[1].endswith("l") and jump[1] not in ("bal",)
                following = [index[labels[target]]] + following
        result.append((items, following, likely))
    return result


def analyse(name, code):
    function = Function(name)
    blocks = blocks_of(code)
    if not blocks:
        return function
    entry = {r: (("p", i), 0, False) for i, r in enumerate(ARGUMENTS)}
    entry["$sp"] = (("s",), 0, False)
    entry["$zero"] = (("c",), 0, False)
    states, waiting, rounds = {0: entry}, [0], collections.Counter()

    def run(n, state, record):
        items, following, likely = blocks[n]
        skipped = None
        i = 0
        while i < len(items):
            address, op, args = items[i]
            is_call = op in ("jal", "jalr") or op == "j" and args[0] not in LABELS(args[0])
            if op[0] in "bj" and op != "break":
                before = dict(state) if likely else None
                target = None
                if op in ("jalr", "jr") and args[-1] != "$ra":
                    target = state.get(args[-1] if op == "jr" else args[-1])
                if i + 1 < len(items):
                    step(items[i + 1], state, record)
                if is_call or (op == "jr" and args[-1] != "$ra" and target and target[0][0] == "f"):
                    passed = {k: state[r] for k, r in enumerate(ARGUMENTS) if state.get(r)}
                    callee = args[0] if op in ("jal", "j") else None
                    if callee is None and target and target[1] == 0 and target[0][0] == "f":
                        inner, slot = target[0][1], target[0][2]
                        if inner[0] == "f":
                            callee = ("v", inner[1], inner[2], slot)
                    if record:
                        passed["place"] = address
                        function.calls.append((callee, passed))
                    result = (("r", callee if isinstance(callee, str) else None, address), 0, False)
                    if op in ("j", "jr"):
                        if record:
                            function.returns.add(result)
                    for r in CLOBBERED:
                        state.pop(r, None)
                    state["$v0"] = result
                elif op == "jr" and args[-1] == "$ra" and record and state.get("$v0"):
                    function.returns.add(state["$v0"])
                if likely:
                    skipped = before
                i += 2
                continue
            step(items[i], state, record)
            i += 1
        return state, skipped

    def LABELS(target):
        return (target,) if target.startswith(".L") else ()

    def step(item, state, record):
        _, op, args = item
        if op in SIZES:
            m = MEMORY.match(args[-1])
            if not m:
                return
            base = state.get(m.group(4))
            store = op[0] == "s"
            if m.group(2):  # %lo(symbol)(register)
                value = (("g", m.group(2)), number(m.group(3) or "0"), bool(base and base[2]))
            elif base:
                value = (base[0], base[1] + number(m.group(1)), base[2])
            else:
                value = None
            if value and value[0][0] == "c":
                value = None
            if value and value[0][0] == "s":
                key = ("stack", value[1])
                if value[2]:
                    pass
                elif store:
                    kept = state.get(args[0]) if "$f" not in args[0] and op not in ("sb", "sh") else None
                    state.pop(key, None)
                    if kept:
                        state[key] = kept
                    if record and kept and kept[0][0] != "s":
                        function.stores.append((value[0], value[1], kept))
                    return
                else:
                    state.pop(args[0], None)
                    if state.get(key) and op in ("lw", "ld", "lq"):
                        state[args[0]] = state[key]
                    return
            if value and record:
                function.accesses[(value[0], value[1], op, value[2])] += 1
                if store and op == "sw" and state.get(args[0]):
                    function.stores.append((value[0], value[1], state[args[0]]))
            if not store:
                state.pop(args[0], None)
                if op == "lw" and value and deep(value[0]) < DEPTH and not (value[2] and value[0][0] == "s"):
                    state[args[0]] = (("f", value[0], value[1]), 0, False)
            return
        if not args or not args[0].startswith("$") or args[0].startswith("$f") or args[0] == "$zero" or \
                op.startswith(("c.", "t", "qmtc2", "ctc", "mtc", "mth", "mtl", "mtsa")):       # these write no register
            return
        target, value = args[0], None
        if op in ("addiu", "daddiu") and len(args) == 3:
            base, m = state.get(args[1]), SYMBOL.match(args[2])
            if m:
                value = (("g", m.group(2)), number(m.group(3) or "0"), False)
            elif base and re.match(r"-?(0x)?[0-9A-F]+$", args[2]):
                value = (base[0], base[1] + number(args[2]), base[2])
        elif op in MOVES and len(args) == 3:
            a, b = state.get(args[1]), state.get(args[2])
            if args[2] == "$zero":
                value = a
            elif args[1] == "$zero":
                value = b
            elif op in ("addu", "daddu"):
                pointers = [v for v in (a, b) if v and v[0][0] != "c"]
                if len(pointers) == 1:
                    other = b if pointers[0] is a else a
                    value = (pointers[0][0], pointers[0][1] + (other[1] if other else 0), pointers[0][2] or not other)
        elif op == "sll" and args[2] in ("0", "0x0"):
            value = state.get(args[1])
        elif op in ("movn", "movz"):
            value = state.get(args[1]) if state.get(args[1]) == state.get(target) else None
        state.pop(target, None)
        if value:
            state[target] = value

    def merge(old, new):
        if old is None:
            return dict(new)
        return {k: v for k, v in old.items() if new.get(k) == v}

    while waiting:
        n = waiting.pop()
        rounds[n] += 1
        if rounds[n] > 40:
            continue
        after, skipped = run(n, dict(states[n]), False)
        for k, target in enumerate(blocks[n][1]):
            state = skipped if skipped is not None and k == 1 else after
            merged = merge(states.get(target), state)
            if merged != states.get(target):
                states[target] = merged
                if target not in waiting:
                    waiting.append(target)
    for n in sorted(states):
        run(n, dict(states[n]), True)
    return function


class Program:
    """All functions and the types that travel through them. A type is the name of a table of virtual functions, of a symbol
    (an object with a fixed address: "&D_00123456") or a name that the user gave to a set of functions."""

    def __init__(self, functions, tables):
        self.functions, self.tables = functions, tables
        self.address = {n: symbols.base_address_of(n) for n in functions}
        self.callers = collections.defaultdict(list)
        for f in functions.values():
            for callee, passed in f.calls:
                if isinstance(callee, str):
                    self.callers[callee].append((f, passed))
        self.taken = {n for table in tables.values() for n in table}
        self.find_classes()

    def typed(self):
        """{type: [(offset, function, instruction, indexed, count)]} of all loads and stores, and {type: [(offset, function
        and parameter)]} of the places whose address is handed on. Made once."""
        if self._typed is None:
            accesses, passed_on = collections.defaultdict(list), collections.defaultdict(set)
            for f in self.functions.values():
                if not self.address.get(f.name):
                    continue
                for (root, offset, op, indexed), count in f.accesses.items():
                    one = self.resolve(self.types(f, (root, offset, False))) if root[0] in "pfr" else None
                    if one:
                        accesses[one[0]].append((one[1], f.name, op, indexed, count))
                for callee, passed in f.calls:
                    if isinstance(callee, str):
                        for place, value in arguments(passed):
                            if value[1] > 0 and not value[2] and value[0][0] in "pfr":
                                one = self.resolve(self.types(f, value))
                                if one:
                                    passed_on[one[0]].add((one[1], f"{callee}:{place}"))
            self._typed = accesses, passed_on
        return self._typed

    _typed = None

    def below(self, table):
        """This class and all that are derived from it."""
        return [t for t in self.classes if table in self.ancestors(t)] if table in self.classes else [table]

    def is_library(self, name):
        address = self.address.get(name)
        return address is None or GAME_LIBRARY[0] <= address < GAME_LIBRARY[1] or address >= 0x00619D70

    def find_classes(self):
        """The classes with a table: which functions store its address into an object, in which order, which class is the
        base of which, and how large the object is."""
        self.stored = collections.defaultdict(list)     # (function, root): the tables at offset 0, in the order of the code
        self.inside = collections.defaultdict(set)      # table: {(offset, table of a member)}
        self.classes = {}
        for f in self.functions.values():
            for root, offset, value in f.stores:
                if value[0][0] == "g" and value[1] == 0 and value[0][1] in self.tables and root[0] in "pr":
                    if offset == 0:
                        self.stored[(f.name, root)].append(value[0][1])
                        self.classes.setdefault(value[0][1], {"above": collections.Counter(), "sizes": set()})
        self.maker = {name: list(dict.fromkeys(found)) for (name, root), found in self.stored.items() if root == ("p", 0)}
        # A destructor sets its own table first and then that of the base, a constructor the other way round. A destructor in
        # the table itself shows which of two classes is the base; the others follow.
        chains, above = {}, set()
        for (name, root), found in self.stored.items():
            chain = list(dict.fromkeys(found))
            inner = [t for c, passed in self.functions[name].calls if isinstance(c, str) and c in self.maker
                     and passed.get(0) == (root, 0, False) for t in self.maker[c]]
            chains[(name, root)] = chain, inner
            own = next((t for t in chain if name in self.tables[t]), None)
            if own:
                above |= {(own, t) for t in chain + inner if t != own}
        self.own = {}
        for key, (chain, inner) in chains.items():
            own = next((t for t in chain if key[0] in self.tables[t]), None)
            if own is None:
                below = [t for t in chain if not any((other, t) in above for other in chain + inner)] or chain
                longest = max(len(self.tables[t]) for t in below)
                own = [t for t in below if len(self.tables[t]) == longest][-1]
            self.own[key] = own
            for t in chain + inner:
                if t != own and len(self.tables[t]) <= len(self.tables[own]) and (t, own) not in above:
                    self.classes[own]["above"][t] += 1
        for (name, root), own in self.own.items():
            for owner, offset, value in self.functions[name].stores:
                if owner == root and offset and value[0][0] == "g" and value[1] == 0 and value[0][1] in self.tables:
                    self.inside[own].add((offset, value[0][1]))
        for table, data in self.classes.items():
            data["base"] = self.pick_base(table, data)
        for f in self.functions.values():               # new(size), and then the table or the constructor
            for callee, passed in f.calls:
                if callee != "operator_new" or not passed.get(0) or passed[0][0] != ("c",):
                    continue
                root = ("r", "operator_new", passed["place"])
                own = self.own.get((f.name, root)) or next(
                    (self.own[(c, ("p", 0))] for c, given in f.calls if isinstance(c, str)
                     and given.get(0) == (root, 0, False) and (c, ("p", 0)) in self.own), None)
                if own:
                    self.classes[own]["sizes"].add(passed[0][1])

    def pick_base(self, table, data):
        """The nearest class above: the longest table that is not longer than this one and shares functions with it."""
        own = self.tables[table]
        best = None
        for other, _ in data["above"].most_common():
            theirs = self.tables[other]
            if other == table or len(theirs) > len(own):
                continue
            shared = sum(a == b for a, b in zip(own, theirs))
            rank = (len(theirs), shared)
            if best is None or rank > best[0]:
                best = (rank, other)
        return best[1] if best else None

    def size(self, table):
        sizes = self.classes.get(table, {}).get("sizes") or ()
        return min(sizes) if sizes else None

    def ancestors(self, table):
        result = [table]
        if table not in self.classes:
            return result
        while True:
            base = self.classes.get(result[-1], {}).get("base")
            if base is None or base in result:
                return result
            result.append(base)

    def common(self, types):
        """The class that all of these are or are derived from, or None."""
        types = list(types)
        lines = [self.ancestors(t) for t in types]
        for candidate in lines[0]:
            if all(candidate in line for line in lines):
                return candidate
        return None

    def solve(self, seeds=None):
        """Fills self.param[(function, number)], self.field[(type, offset)], self.result[function], each {(type, offset)}."""
        self.param = collections.defaultdict(set)
        self.field = collections.defaultdict(set)
        self.result = collections.defaultdict(set)
        self.fixed, self.by_store = {}, set()
        for table in self.classes:
            for name in self.tables[table]:
                self.param[(name, 0)].add((table, 0))
        self.made = {}
        for (name, root), own in self.own.items():
            if root == ("p", 0):
                self.fixed[(name, 0)] = {(own, 0)}
            elif root[0] == "r":
                self.made[(name, root)] = {(own, 0)}
        for name, places in (seeds or {}).items():
            for place in places:
                self.fixed[place] = {(name, 0)}
        for key, types in self.fixed.items():
            self.param[key] = set(types)
        # What a function says itself about its parameter: it stands in a table, stores one, or hands the parameter on to such
        # a function. Only this is passed back to the callers. What a caller hands over says nothing about other callers.
        self.sure = {key: self.resolve(self.param[key])[0] for key in
                     [(n, 0) for table in self.classes for n in self.tables[table]] + list(self.fixed)
                     if self.resolve(self.param[key])}
        for _ in range(12):
            if not self.forward() | self.backward():
                break
        return self

    def limited(self, target, key, new):
        if key in self.fixed or not new or None in target[key]:
            return False
        merged = target[key] | new
        if len(merged) > 24:
            merged = {None}                             # gets everything: a list, a helper
        if merged != target[key]:
            target[key] = merged
            return True
        return False

    def types(self, f, value):
        """{(type, offset)} of a value inside a function."""
        if value is None or value[2]:
            return set()
        root, offset = value[0], value[1]
        if root[0] == "p":
            found = self.param.get((f.name, root[1]), ())
        elif root[0] == "f":
            found = set()
            for held in self.types(f, (root[1], root[2], False)):
                found |= self.field.get(held, set())
        elif root[0] == "r":
            found = self.made.get((f.name, root))
            if not found:
                found = set(self.result.get(root[1], ()) if root[1] else ()) | set(self.local.get((f.name, root), ()))
        elif root[0] == "g":
            found = {("&" + root[1], 0)}
        else:
            found = ()
        return {(t[0], t[1] + offset) for t in found if t}

    def resolve(self, found):
        """One (type, offset) for a set, or None: several classes become the one they are derived from."""
        found = {t for t in found if t}
        if len(found) == 1:
            return next(iter(found))
        if not found or len({o for _, o in found}) != 1 or any(t.startswith("&") for t, _ in found):
            return None
        base = self.common(t for t, _ in found)
        return (base, next(iter(found))[1]) if base else None

    local = {}

    def forward(self):
        changed = False
        for f in self.functions.values():
            for callee, passed in f.calls:
                if not isinstance(callee, str) or callee not in self.functions or self.is_library(callee):
                    continue
                for k, value in arguments(passed):
                    if value[0][0] in "pfrg":
                        found = {t for t in self.types(f, value) if not t[0].startswith("&")}
                        changed |= self.limited(self.param, (callee, k), found)
            for root, offset, value in f.stores:
                if value[0][0] == "g" and value[0][1] in self.functions and root[0] == "p":
                    # a pointer to a method, kept in the object: the step or state that runs next
                    owner = self.resolve(self.types(f, (root, offset, False)))
                    name = value[0][1]
                    if owner and owner[0] in self.classes and (name, 0) not in self.by_store and self.param.get((name, 0)):
                        pass
                    elif owner and owner[0] in self.classes:
                        self.by_store.add((name, 0))
                        self.sure.setdefault((name, 0), owner[0])
                        changed |= self.limited(self.param, (name, 0), {(owner[0], 0)})
                found = {t for t in self.types(f, value) if t[1] == 0 and not t[0].startswith("&")}
                if found and root[0] != "s":
                    for held in self.types(f, (root, offset, False)):
                        changed |= self.limited(self.field, held, found)
            if not self.is_library(f.name):
                found = set()
                for value in f.returns:
                    found |= {t for t in self.types(f, value) if not t[0].startswith("&")}
                changed |= self.limited(self.result, f.name, found)
        return changed

    def backward(self):
        """A value that is handed to a method of a class is an object of that class (or of one derived from it)."""
        changed = False
        local = collections.defaultdict(set)
        for f in self.functions.values():
            if self.is_library(f.name):
                continue
            for callee, passed in f.calls:
                if not isinstance(callee, str) or callee not in self.functions:
                    continue
                for k, value in arguments(passed):
                    root, offset, indexed = value
                    wanted = self.sure.get((callee, k))
                    if indexed or offset or root[0] not in "pfr" or not wanted:
                        continue
                    new = {(wanted, 0)}
                    if root[0] == "p":
                        key = (f.name, root[1])
                        known = self.sure.get(key)
                        if known is None or known != wanted and known in self.ancestors(wanted) and key not in self.fixed:
                            self.sure[key], changed = wanted, True
                        if not self.param.get(key):
                            changed |= self.limited(self.param, key, new)
                    elif root[0] == "r":
                        local[(f.name, root)] |= new
                        if root[1] and not self.result.get(root[1]) and not self.is_library(root[1]):
                            changed |= self.limited(self.result, root[1], new)
                    else:
                        for held in self.types(f, (root[1], root[2], False)):
                            if not self.field.get(held):
                                changed |= self.limited(self.field, held, new)
        if dict(local) != self.local:
            self.local, changed = dict(local), True
        return changed

    def is_for(self, name, k):
        """Whether the parameter always is what self.param says: the function shows it itself, or two of three calls do."""
        if (name, k) in self.sure:
            return True
        given = [self.types(f, passed[k]) for f, passed in self.callers[name] if k in passed]
        return bool(given) and sum(map(bool, given)) * 3 >= 2 * len(given)

    def accesses(self, name, k):
        return [a for a in self.functions[name].accesses if a[0] == ("p", k)]


_program = None


def program():
    """The Program, from build/ if the split and this script have not changed."""
    global _program
    if _program is None:
        sources = sorted((ROOT / "asm").glob("*.s")) + sorted((ROOT / "asm" / "data").glob("*.s")) + [pathlib.Path(__file__)]
        stamp = [(p.name, p.stat().st_size, p.stat().st_mtime_ns) for p in sources]
        if CACHE.exists():
            with CACHE.open("rb") as file:
                try:
                    if pickle.load(file) == stamp:
                        functions, tables = pickle.load(file)
                        _program = Program({n: rebuild(n, d) for n, d in functions.items()}, tables)
                        return _program
                except (EOFError, pickle.UnpicklingError, AttributeError, ValueError):
                    pass
        code, tables = read_split()
        functions = {name: analyse(name, body) for name, body in code.items()}
        CACHE.parent.mkdir(exist_ok=True)
        part = CACHE.with_suffix(".tmp")
        with part.open("wb") as file:
            pickle.dump(stamp, file)
            pickle.dump(({n: (f.accesses, f.calls, f.stores, f.returns) for n, f in functions.items()}, tables), file)
        part.replace(CACHE)
        _program = Program(functions, tables)
    return _program


def rebuild(name, data):
    function = Function(name)
    function.accesses, function.calls, function.stores, function.returns = data
    return function


def class_name(table):
    return table[:-len("_vtable")] if table.endswith("_vtable") else table


def main():
    if len(sys.argv) < 2 or sys.argv[1] in ("-h", "--help"):
        sys.exit(__doc__)
    p = program().solve()
    if sys.argv[1] == "--classes":
        for table, data in sorted(p.classes.items(), key=lambda c: symbols.base_address_of(c[0]) or 0):
            print(table, f"{len(p.tables[table])} functions", "size " + "/".join(f"0x{s:X}" for s in sorted(data["sizes"])),
                  "base " + data["base"] if data["base"] else "", sep="\t")
        return
    for name in sys.argv[1:]:
        f = p.functions[name]
        print(name)
        for k in range(8):
            if p.param.get((name, k)) or p.accesses(name, k):
                found = p.param.get((name, k), set())
                print(f"  parameter {k}: {p.resolve(found)}  of {sorted(map(str, found))[:6]}")
                for (root, offset, op, indexed), n in sorted(f.accesses.items(), key=str):
                    if root == ("p", k):
                        print(f"    {op} 0x{offset:X}{' + index' if indexed else ''}  x{n}")
        for callee, passed in f.calls:
            print("  calls", callee, passed)
        print("  returns", f.returns, p.result.get(name))


if __name__ == "__main__":
    main()
