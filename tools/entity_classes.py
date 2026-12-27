"""The classes of the game objects, read from the executable: name, size, constructors, tables of virtual functions.

usage: python3 tools/entity_classes.py [--json FILE]      (needs baserom/SCUS_975.01 and the split in asm/)

Writes docs/game/classes.md. Every object of the game world is built by the constructor of Entity (0x0020AE70), which gets
the tag of the class, its size, the name of the object and a kind. Classes below boss::bossBase, boss::Manager and Vehicle
call the constructor of that class instead; those of bossBase pass the name of the object as a constant. For each such call
the script takes the texts and numbers in the argument registers and the table of virtual functions that is stored next at
offset 0 of the object. NAMES below holds what the executable does not say by itself, with the reason.
--json writes the same data for other scripts.
"""
import bisect
import collections
import json
import pathlib
import re
import struct
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import symbols  # noqa: E402

ROOT = symbols.ROOT
ENTITY = 0x0020AE70
ENTITY_TABLE = 0x006A2E98
ENEMY_TABLE = 0x006A7BA8
STATE_TABLE = 0x006B5648
NAME_FROM_TEXT = 0x0035AB88
OPERATOR_NEW = 0x0041B800
# constructors of classes that have classes below them: class, register of the tag, of the size, of the object's name, of
# the kind, and the table of virtual functions of that class
BASES = {
    ENTITY: ("Entity", 5, 6, 7, 8, ENTITY_TABLE),
    0x0020AEEC: ("Entity", 5, 6, 7, 8, ENTITY_TABLE),
    0x00103AB0: ("boss::bossBase", None, None, 5, 6, 0x006A2E50),
    0x00103BCC: ("boss::bossBase", None, None, 5, 6, 0x006A2E50),
    0x00111B14: ("boss::Manager", None, None, None, None, 0x006A43F0),
    0x00111B8C: ("boss::Manager", None, None, None, None, 0x006A43F0),
    0x003A5AD0: ("VehicleEntity", None, 6, None, None, 0x006B7428),
    0x003A5B7C: ("VehicleEntity", None, 6, None, None, 0x006B7428),
    0x0035724C: ("BulletEntity", None, None, 5, None, 0x006B3CE0),
    0x00357424: ("BulletEntity", None, None, 5, None, 0x006B3CE0),
    0x00378100: ("EntityState", None, None, 5, None, STATE_TABLE),
    0x00378148: ("EntityState", None, None, 5, None, STATE_TABLE),
}
# table of virtual functions: (class name, reason). Everything else is named by the rules in class_name().
FACTORY = "tag `Enemy`; type name in the factory of the enemies"
CONSTANT = "name of the object, a constant in the constructor"
NAMES = {
    ENTITY_TABLE: ("Entity", "signature `enemy::zak_srb_nrm::BaseProcess::initialize(Entity*, ...)`"),
    STATE_TABLE: ("EntityState", "our name: the states of an entity (`VIdleState`, `AimingState`, ...) start from it"),
    ENEMY_TABLE: ("EnemyEntity", "tag `Enemy`; the constructors of other enemies set this table first"),
    0x006A7A70: ("EnemyEntity_test", FACTORY),
    0x006A7AA8: ("EnemyEntity_manager", FACTORY),
    0x006A7F20: ("EnemyEntity_zak_gen_nrm", FACTORY),
    0x006A7E78: ("EnemyEntity_zak_gen_sky", FACTORY),
    0x006A7E18: ("EnemyEntity_zak_zou_nrm", FACTORY + ", also `zak_zou_man`"),
    0x006A7DB0: ("EnemyEntity_zak_pow_nrm", FACTORY),
    0x006A7D08: ("EnemyEntity_zak_shi_nrm", FACTORY),
    0x006A7CB0: ("EnemyEntity_zak_btk_nrm", FACTORY + ", also `zak_btk_hlm` and `zak_btk_bak`"),
    0x006A7C58: ("EnemyEntity_zak_dro_yel", FACTORY + ", also `zak_dro_gre` and `zak_dro_red`"),
    0x006A7C20: ("EnemyEntity_zak_kiz_cam", FACTORY + ", also `zak_kiz_lgt`"),
    0x006A7B70: ("EnemyEntity_zak_srb_nrm", FACTORY),
    0x006A7B38: ("EnemyEntity_zak_ape_ufo", FACTORY),
    0x006A7AE0: ("EnemyEntity_base", FACTORY),
    0x006A7FC8: ("EnemyEntity_default", "tag `Enemy`; the factory of the enemies builds it for every other type name"),
    0x006A2E50: ("boss::bossBase", "tag"),
    0x006A43F0: ("boss::Manager", "tag"),
    0x006A3D70: ("boss::Drag", "tag; it passes 4 as its size, the callers allocate 0x90"),
    0x006B42B0: ("Liq", "tag; the constructor passes its own name `Liq::Liq` to the allocator"),
    0x006B6EC8: ("Stone", "tag; the constructor passes its own name `Stone::Stone`"),
    0x006B5890: ("SaruCar2Entity", "tag `サルカー２` (\"saru car 2\")"),
    0x006B58C8: ("ControlTowerEntity", "tag `管制塔` (\"control tower\")"),
    0x006B7250: ("VehicleEntity_boat", "its effects are called `fx_vcl_boa_...` and `TP_boat_...`"),
    0x006B72A0: ("VehicleEntity_car", "its effects are called `fx_vcl_car_...`"),
    0x006B73C0: ("VehicleEntity_tank", "its effects are called `fx_vcl_tnk_...`"),
    0x006A32C0: ("boss::Dinamite", "name of the object, `Dinamite%05d`"),
    0x006A4FF0: ("boss::FakeSpecter", "name of the object, `FakeSpecter%d`"),
    0x006A4900: ("boss::ThrowObjectPink", "name of the object, `ThrowObject%02d`; two classes have it"),
    0x006A5110: ("boss::ThrowObjectSpecter", CONSTANT + "; two classes have it"),
    0x006A53C0: ("boss::Dragon", "name of the object, given by the manager that creates it"),
    0x006B6AD8: ("Rope_VIdleState", "name of the state, `_VIdleState`"),
    0x006A3F68: ("boss::Weak", "names of the two objects, `WeakL` and `WeakR`"),
}
# table of virtual functions: name of the class, from config/symbol_addrs.txt (known() fills it)
TABLES = {}
# texts of the program that show the name of a class in full
MESSAGES = {
    "ChipItemManagerEntity": "<unnamed>::ChipItemManagerEntity::ChipItemManagerEntity()",
    "AttrVolSwitchEntity": "AttrVolSwitchEntity:[%s]", "ForceEntity": "ForceEntity:name[%s]",
    "ButtonEntity": "ButtonEntity:name:[%s]", "CollidableEntity": "CollidableEntity:",
    "ControllerEntity": "inControllerEntity", "ReviveEntity": "iReviveEntity",
    "InfraredRaysEntity": "InfraredRaysEntity", "DraggableEntity": "DraggableEntity:sts[%s]",
    "PlatformEntity": "PlatformEntity:[%s]", "TieEntity": "TieEntity:name:[%s]",
}
# what each place in the table of virtual functions does; include/game/entity.h gives the reasons
SLOTS = {0x00: "destruct", 0x04: "delete", 0x08: "query", 0x0C: "getMatrix", 0x10: "onKill", 0x14: "onTouch",
         0x18: "onHit", 0x1C: "preDraw", 0x20: "draw", 0x24: "interact", 0x28: "update"}
STATE_SLOTS = {0x00: "destruct", 0x04: "delete", 0x08: "onPreDraw", 0x0C: "onFirstPreDraw", 0x10: "onUpdate",
               0x14: "onFirstUpdate", 0x18: "onDraw", 0x20: "onInteract", 0x24: "onTouch"}
MORE_SLOTS = {
    "EnemyEntity": {0x2C: "doQuery", 0x30: "doPreDraw", 0x34: "doInteract", 0x38: "doUpdate", 0x3C: "doOnHit",
                    0x40: "doOnTouch", 0x44: "doGetMatrix", 0x48: "doOnKill"},
    "boss::bossBase": {0x2C: "getWorldMatrix", 0x34: "doUpdate", 0x38: "doPreDraw", 0x3C: "getStateName"},
    "boss::Manager": {0x2C: "onDebugPad200", 0x30: "onDebugPad80", 0x34: "onDebugPad100", 0x38: "onDebugPad40"},
}


class Program:
    def __init__(self):
        data = (ROOT / "baserom" / symbols.BASE_VERSION).read_bytes()
        offset, = struct.unpack_from("<I", data, 28)
        size, count = struct.unpack_from("<HH", data, 42)
        self.segments = []
        for n in range(count):
            kind, start, address, _, length = struct.unpack_from("<5I", data, offset + n * size)
            if kind == 1 and length:
                self.segments.append((address, data[start:start + length]))
        self.sizes = symbols.function_sizes()
        self.starts = sorted(self.sizes)

    def word(self, address):
        for start, data in self.segments:
            if start <= address <= start + len(data) - 4:
                return struct.unpack_from("<I", data, address - start)[0]
        return None

    def words(self, function):
        return [self.word(a) for a in range(function, function + self.sizes[function], 4)]

    def text(self, address):
        if address is None or address < self.starts[-1] + self.sizes[self.starts[-1]]:
            return None
        for start, data in self.segments:
            if start <= address < start + len(data):
                raw = data[address - start:data.find(b"\0", address - start)]
                try:
                    text = raw.decode("utf-8")
                except UnicodeDecodeError:
                    return None
                return text if 0 < len(text) <= 80 and text.isprintable() else None
        return None

    def table(self, address):
        """The functions of the table of virtual functions at this address."""
        out = []
        while (f := self.word(address + 4 * len(out))) in self.sizes and len(out) < 64:
            out.append(f)
        return out


def derived(program, address, parents):
    """True if a table of virtual functions shares a place with Entity or with a class below it."""
    functions = program.table(address)
    return len(functions) >= 11 and any(a == b for p in parents for a, b in zip(functions[2:11], p[2:11]))


def walk(program):
    """Follows the constants in the registers through each function in address order. Yields calls and stores of tables."""
    parents = [program.table(b[5]) for b in BASES.values()] + [program.table(ENEMY_TABLE)]
    known = {}
    for start in program.starts:
        reg, at, end, late = {}, start, start + program.sizes[start], None
        while at < end:
            word = program.word(at)
            op, rs, rt, rd = word >> 26, word >> 21 & 31, word >> 16 & 31, word >> 11 & 31
            imm = ((word & 0xFFFF) ^ 0x8000) - 0x8000
            event = None
            if op == 3:
                late = ("call", start, at, (word & 0x3FFFFFF) << 2)
            elif op == 0x0F:
                reg[rt] = (word & 0xFFFF) << 16
            elif op == 9 and (rs == 0 or rs in reg):
                reg[rt] = ((reg[rs] if rs else 0) + imm) & 0xFFFFFFFF
            elif op == 0 and word & 63 in (0x21, 0x2D) and rt == 0 and rs in reg:
                reg[rd] = reg[rs]
            elif op == 0x2B and imm == 0 and rt in reg:
                table = reg[rt]
                if table not in known:
                    known[table] = 0x6A0000 <= table < 0x6C0000 and derived(program, table, parents)
                if known[table]:
                    event = ("table", start, at, table)
            elif op == 0 and rd and word & 63 not in (8, 9):
                reg.pop(rd, None)
            elif op in (9, 10, 11, 12, 13, 14, 0x1A, 0x1B, 0x1E, 0x37) or 0x20 <= op <= 0x27:
                reg.pop(rt, None)
            if event:
                yield event
            if late and late[2] == at - 4:  # the delay slot is done: now the call
                yield late + ({r: reg[r] for r in range(4, 12) if r in reg},)
                for r in [1, 2, 3, *range(4, 16), 24, 25]:
                    reg.pop(r, None)
                late = None
            at += 4


def collect(program):
    """(calls of the constructors in BASES, all calls, {table: functions that store it at offset 0},
    {function: sizes that were allocated before calls of it})"""
    rows, calls, stores = [], collections.defaultdict(list), collections.defaultdict(set)
    sizes, fresh = collections.defaultdict(set), {}
    open_call, last_name, last_new = {}, {}, {}
    for event in walk(program):
        kind, function = event[:2]
        if kind == "table":
            stores[event[3]].add(function)
            if function in open_call:
                open_call[function]["table"] = event[3]
            continue
        target, args = event[3], event[4]
        calls[target].append((function, args))
        if target == OPERATOR_NEW:
            fresh[function] = args.get(4)
        elif function in fresh:
            sizes[target].add(fresh[function])
        if target == NAME_FROM_TEXT:
            last_name[function] = program.text(args.get(5))
        elif target == OPERATOR_NEW:
            last_new[function] = args.get(4)
        elif target in BASES:
            base, tag, size, name, level, _ = BASES[target]
            row = {"function": function, "base": base, "table": None, "new": last_new.pop(function, None),
                   "tag": program.text(args.get(tag)) if tag else None, "size": args.get(size) if size else None,
                   "kind": args.get(level) if level else None,
                   "name": (program.text(args.get(name)) or last_name.get(function)) if name else None}
            row["size"] = row["size"] or row["new"]
            last_name.pop(function, None)
            open_call[function] = row
            rows.append(row)
    return rows, calls, stores, sizes


def known(table, otherwise):
    """The name of the class whose table of virtual functions has a name in config/symbol_addrs.txt."""
    if not TABLES:
        TABLES.update((a, n.removesuffix("_vtable")) for n, a in symbols.named_addresses().items() if n.endswith("_vtable"))
    name = TABLES.get(table, otherwise)
    return "boss::" + name.removeprefix("boss_") if name.startswith("boss_") else name


def class_name(row, tags, names):
    """(name, reason) of a class. Of classes with the same tag or name, or without one, config/symbol_addrs.txt says what the
    table is called (`BulletEntity_Cannon_vtable`)."""
    table = row["table"]
    if table in NAMES:
        return NAMES[table]
    if row["tag"]:
        tag, reason = row["tag"], "tag"
        if "::" not in tag and not tag.endswith("Entity"):
            tag += "Entity"
            reason = f"tag, and the text `{MESSAGES[tag]}`" if tag in MESSAGES else f"tag `{row['tag']}`"
        if tags[row["tag"]] > 1:
            return known(table, f"{tag}_{table:08X}"), reason + "; several classes have it"
        return tag, reason
    if row["base"] == "boss::bossBase" and row["name"]:
        if names[row["base"], row["name"]] > 1:
            return known(table, f"boss::{row['name']}_{table:08X}"), CONSTANT + "; several classes have it"
        return "boss::" + row["name"], CONSTANT
    if row["base"].startswith("BulletEntity") and row["name"]:
        return "BulletEntity_" + row["name"], CONSTANT
    if row["base"] == "EntityState" and row["name"]:
        name = row["name"] if re.match(r"[A-Z][A-Za-z]*[a-z]", row["name"]) else "State_" + row["name"]
        if names[row["base"], row["name"]] > 1:
            return known(table, f"{name}_{table:08X}"), "name of the state; several classes have it"
        return name, "name of the state"
    return known(table, f"{row['base']}_{table:08X}"), f"own name unknown; a class below `{row['base']}`"


def identifier(name):
    """The name as the sources write it: `::` becomes `_`."""
    return name.replace("::", "_")


def build(program):
    """A list of the classes, each with its functions and their names."""
    rows, calls, stores, sizes = collect(program)
    rows = [r for r in rows if r["table"]]
    tags = collections.Counter(tag for tag, _ in {(r["tag"], r["table"]) for r in rows})
    names = collections.Counter(n[:2] for n in {(r["base"], r["name"], r["table"]) for r in rows})
    classes = {}
    for table, base, tag, size in ((ENTITY_TABLE, None, None, 0x60), (ENEMY_TABLE, "Entity", "Enemy", None),
                                   (STATE_TABLE, None, None, 0x40)):
        name, reason = NAMES[table]
        classes[table] = {"name": name, "reason": reason, "base": base, "table": table, "tag": tag, "size": size,
                          "kind": None, "rows": []}
    for r in rows:
        if r["table"] not in classes:
            name, reason = class_name(r, tags, names)
            classes[r["table"]] = {"name": name, "reason": reason, "base": r["base"], "table": r["table"], "tag": r["tag"],
                                   "size": r["size"], "kind": r["kind"], "rows": []}
        classes[r["table"]]["rows"].append(r)
    by_name = {c["name"]: c for c in classes.values()}
    in_row = collections.Counter(r["function"] for r in rows)
    # constructors often build the first states of the object: they count as one row
    entities = collections.Counter(r["function"] for r in rows if r["base"] != "EntityState")
    enemy = program.table(ENEMY_TABLE)
    virtual = {f for table in classes for f in program.table(table)}
    for c in classes.values():
        table = program.table(c["table"])
        if c["tag"] == "Enemy" and c["table"] != ENEMY_TABLE and sum(a == b for a, b in zip(table[2:11], enemy[2:11])) > 4:
            c["base"] = "EnemyEntity"
        own, inherited, line, parent = {}, set(), [c], by_name.get(c["base"])
        while parent:
            line.append(parent)
            inherited.update(program.table(parent["table"]))
            parent = by_name.get(parent["base"])
        state = line[-1]["table"] == STATE_TABLE
        count = in_row if state else entities
        places = dict(STATE_SLOTS if state else SLOTS)
        for p in reversed(line):
            places.update(MORE_SLOTS.get(p["name"], {}))
        for n, function in enumerate(table):
            if function not in inherited and function not in own:
                own[function] = places.get(4 * n, f"virtual_{4 * n:02X}")
        # Constructors. GCC 3 makes one copy for objects of a derived class (C2) and then one for complete objects (C1).
        plain = []
        for r in c["rows"]:
            alone = count[r["function"]] == 1 or r is next(x for x in rows if x["function"] == r["function"])
            if r["new"] is None and alone:
                plain.append(r["function"])
            elif count[r["function"]] == 1 and r["function"] not in virtual and not (state and entities[r["function"]]):
                own[r["function"]] = "create"
        if c["table"] == ENTITY_TABLE:
            plain = [0x0020AE70, 0x0020AEEC]
        if c["table"] == STATE_TABLE:
            plain = [0x00378100, 0x00378148]
        if plain:
            own[plain[-1]] = "construct"
            if c["size"] is None and len(sizes[plain[-1]]) == 1:
                c["size"] = min(sizes[plain[-1]], key=lambda x: x or 0)
        if len(plain) == 2:
            own[plain[0]] = "construct_base"
        # a function that only allocates the object and calls the constructor
        if plain:
            users = {f for f, _ in calls[plain[-1]]}
            makers = [f for f in users - in_row.keys() if program.sizes[f] <= 0xC0 and sum(g == f for g, _ in calls[OPERATOR_NEW]) == 1]
            if len(makers) == 1 and len(users) == 1:
                own[makers[0]] = "create"
        # the destructor for objects of a derived class (D2) stands right before the complete one (D1)
        before = program.starts[program.starts.index(table[0]) - 1]
        if before in stores[c["table"]] - virtual - in_row.keys() and c["table"] not in (ENTITY_TABLE, STATE_TABLE):
            own[before] = "destruct_base"
        c["functions"] = own
        c["other"] = sorted(f for f in stores[c["table"]] if f not in own and f not in in_row)
    # a function that several classes have, without one of them being the base of the others, gets no name
    holders = collections.Counter(f for c in classes.values() for f in c["functions"])
    for c in classes.values():
        c["shared"] = sorted(f for f in c["functions"] if holders[f] > 1)
        for f in c["shared"]:
            del c["functions"][f]
        if len(made := [f for f, n in c["functions"].items() if n == "create"]) > 1:
            for f in made:  # several functions build it: neither is the one that creates it
                del c["functions"][f]
    return sorted(classes.values(), key=lambda c: c["name"].lower())


def packed_names(program, function):
    """The 16-byte names that a function loads (lq): what it compares its argument with."""
    out, reg = [], {}
    for word in program.words(function):
        op, rs, rt = word >> 26, word >> 21 & 31, word >> 16 & 31
        imm = ((word & 0xFFFF) ^ 0x8000) - 0x8000
        if op == 0x0F:
            reg[rt] = (word & 0xFFFF) << 16
        elif op == 9 and rs in reg:
            reg[rt] = reg[rs] + imm
        elif op == 0x1E:
            raw = b"".join(struct.pack("<I", program.word(reg[rs] + imm + n) or 0) for n in range(0, 16, 4)) if rs in reg else b""
            text = raw.rstrip(b"\0")
            if len(text) > 1 and all(32 <= c < 127 for c in text) and text.decode() not in out:
                out.append(text.decode())
            reg.pop(rt, None)
    return out


def sources():
    """{function name: source file} by the definitions in src/."""
    found = {}
    definition = re.compile(r"\b(\w+)\s*\((?:[^;{}()]|\([^;{}()]*\))*\)\s*(?:throw\s*\(\)\s*)?(?::[^{};]*)?\{")
    for path in sorted((ROOT / "src").rglob("*")):
        if path.suffix in (".c", ".cpp"):
            text = re.sub(r"/\*[\s\S]*?\*/|//[^\n]*", "", path.read_text(encoding="utf-8"))
            for name in set(definition.findall(text)):
                found.setdefault(name, path.relative_to(ROOT).as_posix())
            for name in set(re.findall(r"\b(\w+)::~?\1\s*\(", text)):
                found.setdefault("class " + name, path.relative_to(ROOT).as_posix())
    return found


INTRO = """# The classes of the game objects

Made by `tools/entity_classes.py` from the executable. Do not edit it by hand: correct the lists in the script.

Every object of the game world is built by the constructor of `Entity` (`0x0020AE70`), which gets the tag of the class, its
size, the name of the object and its kind. [include/game/entity.h](../../include/game/entity.h) declares `Entity` and says
what its virtual functions do. {entities} classes are below `Entity`, {bosses} of them below `boss::bossBase` and
{managers} below `boss::Manager`. {states} more are states: an entity with several ways to behave has a state machine that
passes the calls on to one state object (`EntityState`, our name).

## Where the names come from

- **Tag.** The classes pass {tags} different tags. A tag is the name of the class, mostly without `Entity`: texts of the
  program write {proved} of these names in full with `Entity` behind the tag, and {whole} tags contain it. Two texts show a
  class without it (`Liq::Liq`, `Stone::Stone`). Where the last column of the table shows only a tag, `Entity` is added by
  analogy.
- **Name of the object.** The classes below `boss::bossBase` share the tag `boss::bossBase`. Their constructors give each
  object a constant name (`Goliac2`, `JanetWeapon`), and the class is called after it. These names are likely, not proved.
- **Type in the factory.** The enemies share the tag `Enemy`. They are called after the type name for which the factory
  (`0x00180F28`) builds them.
- **Name of the state.** States get their name in the constructor. Names such as `VWaitingForEscape` look like class names,
  others (`omen`, `none`) do not and are written `State_omen`.
- If several classes have the same name, a word of ours says which of them it is: `BulletEntity_Cannon`, `Seesaw_State_in`.
- In the sources `::` becomes `_` (`boss_bossBase`). The names of the methods are ours, one name for each place in the table.

## Virtual functions

| Place | Entity | EntityState |
|---|---|---|
{places}

Behind these a class can have more. `EnemyEntity` calls them from the first ones (`preDraw` calls `doPreDraw`, `0x30`),
`boss::bossBase` as well (`getWorldMatrix` `0x2C`, `doUpdate` `0x34`, `doPreDraw` `0x38`, `getStateName` `0x3C`). A place
that the script has no name for is called by its number (`virtual_40`); the function itself mostly has a real name in
`config/symbol_addrs.txt`.

## Parts of an object

`query` gives other code a part of the object by a 16-byte name. A message of the program calls such a part an interface
(`SeEntityHolderInterface`, name `SeEntHolder`). The names are original:

{interfaces}

`getMatrix` knows these points:

{points}
"""


def render(program, classes):
    where = sources()
    base = {c["name"]: c["base"] for c in classes}

    def root(name):
        while base.get(name):
            name = base[name]
        return name

    entities = [c for c in classes if root(c["name"]) == "Entity"]
    states = [c for c in classes if root(c["name"]) == "EntityState"]
    interfaces, points = collections.defaultdict(list), collections.defaultdict(list)
    for c in entities:
        for f, role in c["functions"].items():
            found = {"query": interfaces, "doQuery": interfaces, "getMatrix": points, "doGetMatrix": points}.get(role)
            for name in packed_names(program, f) if found is not None else []:
                found[name].append(c["name"])

    def names_table(found):
        lines = ["| Name | Classes |", "|---|---|"]
        for name, users in sorted(found.items(), key=lambda x: (-len(x[1]), x[0].lower())):
            lines.append(f"| `{name}` | {len(users)}: {', '.join(users[:4])}{', ...' if len(users) > 4 else ''} |")
        return "\n".join(lines)

    tags = {c["tag"] for c in entities if c["tag"]}
    places = "\n".join(f"| `0x{n:02X}` | `{SLOTS[n]}` | `{STATE_SLOTS.get(n, f'virtual_{n:02X}')}` |" for n in SLOTS)
    out = [INTRO.format(entities=len(entities) - 1, bosses=sum(c["base"] == "boss::bossBase" for c in classes),
                        managers=sum(c["base"] == "boss::Manager" for c in classes), states=len(states) - 1, tags=len(tags),
                        proved=sum(t + "Entity" in MESSAGES for t in tags), whole=sum(t.endswith("Entity") for t in tags),
                        places=places, interfaces=names_table(interfaces), points=names_table(points))]
    for title, part in ("Classes below Entity", entities), ("States", states):
        out.append(f"## {title}\n\n| Class | Base | Size | Kind | Table | Name from |\n|---|---|---:|---:|---|---|")
        for c in part:
            size = f"0x{c['size']:X}" if c["size"] else ""
            out.append(f"| `{c['name']}` | {'`' + c['base'] + '`' if c['base'] else ''} | {size} | {c['kind'] or ''} | "
                       f"`0x{c['table']:08X}` | {c['reason']} |")
        out.append("")
    out.append("## Functions of each class\n\n`construct_base`, `destruct_base`: the copies that GCC 3 makes for derived classes"
               " (C2, D2). `delete`: the\ndestructor that also frees the object (D0). `create`: allocates the object and calls"
               " its constructor. A source is given\nwhere the file is not called after the function and the script finds it; it does not find functions in headers.\n")
    order = {n: i for i, n in enumerate(["create", "construct_base", "construct", "destruct_base", "destruct", "delete"])}
    for c in classes:
        name = identifier(c["name"])
        table = program.table(c["table"])
        parts = []
        for f, role in sorted(c["functions"].items(),
                              key=lambda x: (order.get(x[1], 9), table.index(x[0]) if x[0] in table else 0)):
            source = where.get(f"{name}_{role}") or where.get("class " + name)
            other = f" ({source})" if source and pathlib.PurePosixPath(source).stem != f"{name}_{role}" else ""
            parts.append(f"`{role}` 0x{f:08X}{other}")
        out.append(f"- **{c['name']}**: " + ", ".join(parts))
    return "\n".join(out) + "\n"


def main():
    program = Program()
    classes = build(program)
    if "--json" in sys.argv:
        rows = [{k: v for k, v in c.items() if k != "rows"} | {"virtual": program.table(c["table"])} for c in classes]
        pathlib.Path(sys.argv[sys.argv.index("--json") + 1]).write_text(json.dumps(rows, indent=1), encoding="utf-8")
    path = ROOT / "docs" / "game" / "classes.md"
    path.write_text(render(program, classes), encoding="utf-8", newline="\n")
    print(f"{path.relative_to(ROOT)}: {len(classes)} classes, {sum(len(c['functions']) for c in classes)} functions")


if __name__ == "__main__":
    main()
