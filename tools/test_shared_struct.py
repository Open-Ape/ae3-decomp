"""Tests of shared_struct.py and what it is made of (object_flow.py, source_types.py, source_text.py), on small made-up examples:
python3 tools/test_shared_struct.py

CompilerTest needs the compiler and is skipped without it. Nothing here needs the game or the split in asm/.
"""
import os
import pathlib
import re
import sys
import tempfile
import types
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import check_sources  # noqa: E402
import object_flow  # noqa: E402
import shared_struct  # noqa: E402
import shared_struct_write  # noqa: E402
import source_text  # noqa: E402
import source_types  # noqa: E402

TOOLCHAIN = pathlib.Path(os.environ.get("EE_GCC_DIR") or pathlib.Path.home() / "ee-toolchains" / "x040921")
HAS_COMPILER = (TOOLCHAIN / "bin" / "ee-gcc").exists()
P0, P1, STACK = ("p", 0), ("p", 1), ("s",)


def code(text):
    """Instructions as object_flow.read_split() gives them: one on each line, `.L1:` is a label."""
    result = []
    for line in filter(None, map(str.strip, text.splitlines())):
        if line.endswith(":"):
            result.append(("label", line[:-1]))
        else:
            op, _, operands = line.partition(" ")
            result.append((0x100000 + 4 * len(result), op, operands.strip().split(", ") if operands else []))
    return result


def flow(text, name="func_00100000"):
    return object_flow.analyse(name, code(text))


def program(tables=(), **functions):
    """A solved Program; func_00100010="..." is the code of a function."""
    return object_flow.Program({n: flow(text, n) for n, text in functions.items()}, dict(tables)).solve()


class FlowTest(unittest.TestCase):
    """object_flow.analyse: what one function does with its parameters."""

    def accesses(self, text):
        return {(root, offset, op) for root, offset, op, _ in flow(text).accesses}

    def test_parameter_in_a_saved_register(self):
        f = flow("""daddu $s0, $a0, $zero
                    jal func_00100010
                    nop
                    lw $v0, 0x1C($s0)
                    lwc1 $f0, 0x8($v0)
                    lw $v1, 0x4($a0)
                    jr $ra
                    nop""")
        self.assertEqual(dict(f.accesses), {(P0, 0x1C, "lw", False): 1, (("f", P0, 0x1C), 8, "lwc1", False): 1})
        self.assertEqual(f.returns, {(("f", P0, 0x1C), 0, False)})

    def test_delay_slot_runs_before_the_call_and_on_both_ways(self):
        f = flow("""beq $a1, $zero, .L1
                    addiu $a0, $a0, 0x10
                    jal func_00100010
                    addiu $a0, $a0, 0x4
                    jr $ra
                    nop
                    .L1:
                    lw $v0, 0x0($a0)
                    jr $ra
                    nop""")
        self.assertEqual([(callee, passed[0]) for callee, passed in f.calls], [("func_00100010", (P0, 0x14, False))])
        self.assertIn((P0, 0x10, "lw", False), f.accesses)

    def test_delay_slot_of_a_likely_branch_runs_only_when_it_is_taken(self):
        self.assertEqual(self.accesses("""beqzl $a1, .L1
                                          addiu $a0, $a0, 0x10
                                          lw $v0, 0x4($a0)
                                          jr $ra
                                          nop
                                          .L1:
                                          lh $v0, 0x4($a0)
                                          jr $ra
                                          nop"""), {(P0, 0x4, "lw"), (P0, 0x14, "lh")})

    def test_spill_to_the_stack(self):
        f = flow("""addiu $sp, $sp, -0x20
                    sw $a0, 0x10($sp)
                    jal func_00100010
                    nop
                    lw $v1, 0x10($sp)
                    lbu $v0, 0x50($v1)
                    jr $ra
                    addiu $sp, $sp, 0x20""")
        self.assertEqual(dict(f.accesses), {(P0, 0x50, "lbu", False): 1})
        self.assertEqual(f.stores, [(STACK, -0x10, (P0, 0, False))])

    def test_table_address_is_stored(self):
        f = flow("""lui $v0, %hi(Clock_vtable)
                    addiu $v0, $v0, %lo(Clock_vtable)
                    jr $ra
                    sw $v0, 0x0($a0)""")
        self.assertEqual(f.stores, [(P0, 0, (("g", "Clock_vtable"), 0, False))])

    def test_two_ways_meet(self):
        text = """beq $a2, $zero, .L1
                  daddu $v1, $a0, $zero
                  daddu $v1, {}, $zero
                  .L1:
                  lw $v0, 0x8($v1)
                  jr $ra
                  nop"""
        self.assertEqual(self.accesses(text.format("$a0")), {(P0, 8, "lw")})
        self.assertEqual(self.accesses(text.format("$a1")), set())

    def test_index_and_fixed_address(self):
        f = flow("""sll $a1, $a1, 2
                    addu $v1, $a0, $a1
                    lw $v0, 0x20($v1)
                    lui $a2, %hi(D_00500000)
                    lw $a3, %lo(D_00500000 + 0x8)($a2)
                    jr $ra
                    nop""")
        self.assertEqual(set(f.accesses), {(P0, 0x20, "lw", True), (("g", "D_00500000"), 8, "lw", False)})

    def test_virtual_call(self):
        f = flow("""lw $v0, 0x0($a0)
                    lw $v0, 0x14($v0)
                    jalr $v0
                    nop
                    jr $ra
                    nop""")
        self.assertEqual([callee for callee, _ in f.calls], [("v", P0, 0, 0x14)])


def constructor(table, base=None):
    return f"""daddu $s0, $a0, $zero
               {f'jal {base}' if base else 'nop'}
               nop
               lui $v0, %hi({table})
               addiu $v0, $v0, %lo({table})
               jr $ra
               sw $v0, 0x0($s0)"""


CALL_FIRST = """jal {}
                nop
                jr $ra
                nop"""


class ProgramTest(unittest.TestCase):
    """object_flow.Program: how the types travel."""

    TABLES = {"Base_vtable": ["func_00100100", "func_00100110"],
              "Left_vtable": ["func_00100200", "func_00100110", "func_00100210"],
              "Right_vtable": ["func_00100300", "func_00100110", "func_00100310"]}

    def family(self, **more):
        methods = {n: "lw $v0, 0x4($a0)\njr $ra\nnop" for table in self.TABLES.values() for n in table}
        return program(self.TABLES, **{
            "func_00100010": constructor("Base_vtable"), "func_00100020": constructor("Left_vtable", "func_00100010"),
            "func_00100030": constructor("Right_vtable", "func_00100010"), **methods, **more})

    def test_classes_and_bases(self):
        p = self.family()
        self.assertEqual({t: c["base"] for t, c in p.classes.items()},
                         {"Base_vtable": None, "Left_vtable": "Base_vtable", "Right_vtable": "Base_vtable"})
        self.assertEqual(p.ancestors("Left_vtable"), ["Left_vtable", "Base_vtable"])
        self.assertEqual(p.common(["Left_vtable", "Right_vtable"]), "Base_vtable")
        self.assertEqual(p.common(["Left_vtable"]), "Left_vtable")
        self.assertEqual(p.param[("func_00100020", 0)], {("Left_vtable", 0)})
        self.assertEqual(p.param[("func_00100210", 0)], {("Left_vtable", 0)})

    def test_unrelated_classes_have_nothing_in_common(self):
        p = program({"A_vtable": ["func_00100100"], "B_vtable": ["func_00100110"]},
                    func_00100010=constructor("A_vtable"), func_00100020=constructor("B_vtable"),
                    func_00100100="jr $ra\nnop", func_00100110="jr $ra\nnop")
        self.assertIsNone(p.common(["A_vtable", "B_vtable"]))
        self.assertIsNone(p.resolve({("A_vtable", 0), ("B_vtable", 0)}))

    def test_size_from_new(self):
        p = self.family(func_00100400="""addiu $a0, $zero, 0x60
                                         jal operator_new
                                         nop
                                         jal func_00100020
                                         daddu $a0, $v0, $zero
                                         jr $ra
                                         nop""")
        self.assertEqual(p.size("Left_vtable"), 0x60)
        self.assertIsNone(p.size("Right_vtable"))

    def test_type_goes_through_calls(self):
        p = self.family(func_00100200="""daddu $s0, $a0, $zero
                                         jal func_00100500
                                         daddu $a1, $a0, $zero
                                         jal func_00100510
                                         addiu $a0, $s0, 0x20
                                         jr $ra
                                         nop""",
                        func_00100500="lw $v0, 0x4($a1)\njr $ra\nnop", func_00100510="lw $v0, 0x4($a0)\njr $ra\nnop")
        self.assertEqual(p.resolve(p.param[("func_00100500", 1)]), ("Left_vtable", 0))
        self.assertEqual(p.resolve(p.param[("func_00100510", 0)]), ("Left_vtable", 0x20))

    def test_function_that_gets_two_classes_belongs_to_the_common_base(self):
        shared = CALL_FIRST.format("func_00100500")
        p = self.family(func_00100200=shared, func_00100300=shared, func_00100500="lw $v0, 0x4($a0)\njr $ra\nnop")
        self.assertEqual(p.param[("func_00100500", 0)], {("Left_vtable", 0), ("Right_vtable", 0)})
        self.assertEqual(p.resolve(p.param[("func_00100500", 0)]), ("Base_vtable", 0))

    def test_field_and_caller(self):
        p = self.family(func_00100300="sw $a1, 0x30($a0)\njr $ra\nnop",
                        func_00100500=CALL_FIRST.format("func_00100210"),
                        func_00100600="""lw $a0, 0x30($a0)
                                         jal func_00100210
                                         nop
                                         jr $ra
                                         nop""",
                        func_00100310=CALL_FIRST.format("func_00100600"))
        self.assertEqual(p.param[("func_00100500", 0)], {("Left_vtable", 0)})           # it calls a method of Left
        self.assertEqual(p.field[("Right_vtable", 0x30)], {("Left_vtable", 0)})

    def test_seed(self):
        functions = {"func_00100010": flow(CALL_FIRST.format("func_00100020"), "func_00100010"),
                     "func_00100020": flow("lw $v0, 0x4($a0)\njr $ra\nnop", "func_00100020")}
        p = object_flow.Program(functions, {}).solve({"Settings": [("func_00100010", 0)]})
        self.assertEqual(p.param[("func_00100020", 0)], {("Settings", 0)})


TWO = """typedef struct Left {
    s32 pad0;
    struct Left *next;
    f32 speed;
} Left;
typedef struct Right {
    struct Right *next;
} Right;
#define SPEED(p) ((p)->speed)
void f(Left *left, Right *right) {
    left->next = 0; right->next = 0;
    left->next->next = left; /* left->next */
    left->speed = 1.0f;
}
"""


def compiler(variables):
    """Stands for the compiler: knows `variable->member` and `variable->next->member`, and reports what is not in the struct."""
    def errors_of(text):
        toks = source_text.tokens(text)
        members = {d.names[0]: set(source_text.member_names(toks, d).values()) for d in source_text.definitions(toks)}
        messages = []
        for k, t in enumerate(toks):
            if toks[k - 1].text == "->" and t.kind == "word":
                owner = variables.get(toks[source_text.expression_start(toks, k - 1)].text)
                if owner and t.text not in members[owner]:
                    messages.append(f"a.c:{text.count(chr(10), 0, t.at) + 1}: error: structure has no member named `{t.text}'")
        return ["\n".join(messages)]
    return errors_of


class TextTest(unittest.TestCase):
    """source_text: tokens, definitions, uses."""

    def definitions(self, text):
        return source_text.definitions(source_text.tokens(text))

    def members(self, body):
        toks = source_text.tokens(f"struct S {{ {body} }};")
        return list(source_text.member_names(toks, source_text.definitions(toks)[0]).values())

    def test_tokens(self):
        toks = source_text.tokens('a->b /* c */ += 0x1F; // d\n"x->y \\" z" \'"\' 1.5e-3f')
        self.assertEqual([t.text for t in toks], ["a", "->", "b", "+=", "0x1F", ";", '"x->y \\" z"', "'\"'", "1.5e-3f"])
        self.assertEqual([t.kind for t in toks[:5]], ["word", "mark", "word", "mark", "number"])

    def test_macro_lines(self):
        toks = source_text.tokens("#define A(x) \\\n    x->y\nint b;\n  #if C\nd #e")
        self.assertEqual([t.text for t in toks if t.kind == "macro"], list("#") + ["define"] + list("A(x)x") + ["->", "y", "#", "if", "C"])

    def test_places(self):
        text = "/* a */ x = y;"
        self.assertTrue(all(text[t.at:].startswith(t.text) for t in source_text.tokens(text)))

    def test_definitions(self):
        found = self.definitions("""typedef struct A { s32 x; } A;
            struct B { s32 x; };
            typedef struct { s32 x; } C;
            namespace n { struct D { s32 x; }; }
            namespace { struct E { s32 x; }; }
            extern "C" { union F { s32 x; f32 y; }; }
            struct G : B { s32 y; };
            struct H { s32 x; } h;
            typedef struct I { s32 x; } J, *K;
            struct A *get(struct A *a) { struct Local { s32 x; } b; return a; }
            struct Later;""")
        self.assertEqual([(d.names, d.plain) for d in found],
                         [(["A"], True), (["B"], True), (["C"], True), (["D"], True), (["E"], True), (["F"], True),
                          (["G"], True), (["H"], False), (["I", "J"], False)])

    def test_whole_statement(self):
        text = "int a; typedef struct A { s32 x; } __attribute__((aligned(16))) A; int b;"
        toks = source_text.tokens(text)
        d, = source_text.definitions(toks)
        self.assertEqual((toks[d.first].text, toks[d.last + 1].text), ("typedef", "int"))
        self.assertEqual((toks[d.body[0]].text, toks[d.body[1]].text), ("{", "}"))

    def test_member_names(self):
        self.assertEqual(self.members("s32 a; f32 b, *c; u8 pad4[0x10 - 0x4], d[2][3]; u32 e : 3;"),
                         ["a", "b", "c", "pad4", "d", "e"])
        self.assertEqual(self.members("void (*step)(struct S *self, s32 n); struct S *next;"), ["step", "next"])
        self.assertEqual(self.members("struct { s32 x; } inner; union { s32 y; }; s32 last;"), ["inner", "last"])

    def used(self, text, name, variables):
        toks = source_text.tokens(text)
        definition = next(d for d in source_text.definitions(toks) if name in d.names)
        return [(text.count("\n", 0, toks[u.index].at) + 1, u.name)
                for u in source_text.uses(text, toks, definition, compiler(variables))]

    def test_uses_of_two_structs_with_the_same_member(self):
        variables = {"left": "Left", "right": "Right"}
        self.assertEqual(self.used(TWO, "Left", variables), [(11, "next"), (12, "next"), (12, "next"), (13, "speed")])
        self.assertEqual(self.used(TWO, "Right", variables), [(11, "next")])

    def test_source_that_does_not_compile(self):
        with self.assertRaisesRegex(ValueError, "does not compile"):
            self.used(TWO.replace("left->speed =", "left->height ="), "Left", {"left": "Left", "right": "Right"})

    def test_spread(self):
        toks = source_text.tokens("a->x = b->x;")
        text, lines = source_text.spread("a->x = b->x;", toks, {2}, {6}, "zz_")
        self.assertEqual("".join(text.split()), "a->zz_x=b->x;")
        self.assertEqual({lines.get(n) for n, line in enumerate(text.split("\n"), 1) if line == "x"}, {6})

    def start(self, text):
        """The expression in front of the last arrow or point."""
        toks = source_text.tokens(text)
        k = max(k for k, t in enumerate(toks) if t.text in ("->", "."))
        return text[toks[source_text.expression_start(toks, k)].at:toks[k].at]

    def test_expression_start(self):
        for text, wanted in (("y = a->x;", "a"), ("y = *a->b.x;", "a->b"), ("y = ((T *)a)->x;", "((T *)a)"),
                             ("y = (T *)a->x;", "a"), ("y = b + c[i + 1]->x;", "c[i + 1]"), ("y = c[1][2].x;", "c[1][2]"),
                             ("y = p->get(a, b)->x;", "p->get(a, b)"), ("return (a)->x;", "(a)"), ("!this->x;", "this")):
            self.assertEqual(self.start(text), wanted, text)

    def test_context(self):
        for text, wanted in (("y = a->x;", "value"), ("f(&a->x);", "address"), ("y = b & a->x;", "value"),
                             ("; a->x = 1;", "store"), ("; a->x == 1;", "value"), ("; a->x += 1;", "change"),
                             ("; a->x++;", "change"), ("; --a->x;", "change"), ("; a->x <<= 1;", "change"),
                             ("y = a->x.z;", "part"), ("y = a->x[1];", "part"), ("y = a->x->z;", "value")):
            toks = source_text.tokens(text)
            end = next(k for k, t in enumerate(toks) if t.text == "x")
            self.assertEqual(source_text.context(toks, source_text.expression_start(toks, end - 1), end), wanted, text)

    def test_edit(self):
        edit = source_text.Edit("a->old = 1;")
        edit.replace(3, 6, "new")
        edit.insert(0, "2", order=2)
        edit.insert(0, "1", order=1)
        edit.insert(3, "|")
        self.assertEqual(edit.result(), "12a->|new = 1;")
        edit.replace(5, 8, "")
        with self.assertRaisesRegex(ValueError, "overlap"):
            edit.result()


class JoinTest(unittest.TestCase):
    """The parts of shared_struct that only read text."""

    def test_casts(self):
        text = """x = M2C_FIELD(self, f32 *, 0x1C); M2C_FIELD(other, s32 *, 4) = 1; M2C_FIELD(self, void **, 8) = 0;
                  y = *(s16 *)((u8 *)self + 0x20); z = *(struct Node **)(self + 36); w = *(s32 *)(other + 4);
                  v = M2C_FIELD(self, s32 *, index);"""
        self.assertEqual(shared_struct.casts(text, {"self": 1}),
                         [("self", "f32", 0x1C), ("self", "void *", 8), ("self", "s16", 0x20), ("self", "struct Node *", 36)])

    def test_written(self):
        for kind, wanted in (("s32", ("s32", 4)), ("volatile u8", ("u8", 1)), ("M2C_UNK16", ("s16", 2)), ("bool", ("b8", 1)),
                             ("u128", ("SimdVector", 16)), ("Node *", ("void *", 4)), ("const char *", ("const char *", 4)),
                             ("char *", ("char *", 4)), ("Node", ("Node", 0))):
            self.assertEqual(shared_struct.Join.written(kind), wanted, kind)

    def test_placeholder(self):
        for name in ("unk1C", "unk_1C", "field_0x10", "pad4", "_pad", "unknown_120", "f8", "x", "data", "unused2", "m1C"):
            self.assertTrue(shared_struct.PLACEHOLDER.match(name), name)
        for name in ("speed", "position", "next", "flags", "unknown", "hitRadius", "x_speed", "timer2"):
            self.assertFalse(shared_struct.PLACEHOLDER.match(name), name)

    def test_functions(self):
        self.assertEqual(shared_struct.parse_functions("a:0,b:2, c"), [("a", 0), ("b", 2), ("c", 0)])

    def test_member_text(self):
        declare = shared_struct_write.declare
        self.assertEqual([declare("f32", "a"), declare("void *", "b"), declare("u8[3][4]", "c")],
                         ["f32 a", "void *b", "u8 c[3][4]"])


@unittest.skipUnless(HAS_COMPILER, "no compiler")
class CompilerTest(unittest.TestCase):
    """What needs the compiler: the types of a source, and one whole conversion."""

    @classmethod
    def setUpClass(cls):
        cls.checker = check_sources.Checker(jobs=2)
        cls.checker.versions = check_sources.VERSIONS[:1]           # also without the game
        cls.addClassCleanup(cls.checker.__exit__)
        folder = tempfile.TemporaryDirectory()
        cls.addClassCleanup(folder.cleanup)
        cls.folder = pathlib.Path(folder.name)

    def compile(self, path, text, *more):
        obj, messages = self.checker.compile(path, text, self.checker.versions[0], more)
        self.assertIsNotNone(obj, messages)
        return obj.read_bytes()

    def types(self, name, text):
        path = self.folder / name
        path.write_text(text)
        return path, source_types.Types(path, self.compile(path, None, "-gdwarf-2"))

    def struct(self, found, name):
        return next(s for s in found.structs.values() if s.get("name") == name)

    def members(self, found, name):
        return [(at, found.text(kind, member)) for at, member, kind in found.members(self.struct(found, name))]

    def test_types_of_c(self):
        path, found = self.types("a.c", """
            typedef int s32;
            typedef struct { float x, y; } Pair;
            typedef struct Node { struct Node *next; const char *text; Pair at[2]; void (*step)(struct Node *, s32); s32 last; } Node;
            s32 count(Node *node, float f, s32 n) { Pair *pair = node->at; return pair->x + f + n; }""")
        self.assertEqual(self.members(found, "Node"), [(0, "Node *next"), (4, "const char *text"), (8, "Pair at[2]"),
                                                       (0x18, "void (*step)(Node *, s32)"), (0x1C, "s32 last")])
        node = self.struct(found, "Node")
        self.assertEqual((node["size"], node["path"], found.has_code(node)), (0x20, "a.c", False))
        function, = found.functions
        self.assertEqual((function["name"], [n for n, _ in function["parameters"]]), ("count", ["node", "f", "n"]))
        self.assertIs(found.pointee(function["parameters"][0][1]), node)
        self.assertIsNone(found.pointee(function["parameters"][2][1]))
        self.assertIn("pair", [n for n, _ in function["locals"]])

    def test_types_of_cplusplus(self):
        _, found = self.types("b.cpp", """
            struct Base { int first; };
            struct Clock : Base { float time; void advance(float by); };
            struct Plain { bool on; };
            void Clock::advance(float by) { time += by; }
            extern "C" bool isOn(Plain &plain) { return plain.on; }""")
        self.assertEqual(self.members(found, "Clock"), [(0, "int first"), (4, "float time")])
        self.assertTrue(found.has_code(self.struct(found, "Clock")))
        self.assertFalse(found.has_code(self.struct(found, "Plain")))
        functions = {f["name"]: f for f in found.functions}
        self.assertEqual(functions["advance"]["linkage"], "_ZN5Clock7advanceEf")
        self.assertEqual(functions["advance"]["parameters"][0][0], "this")
        self.assertIs(found.pointee(functions["isOn"]["parameters"][0][1]), self.struct(found, "Plain"))

    SOURCE = """#include "common.h"
#include "m2c_macros.h"

/* What the clock looks like from here. */
typedef struct Local {
    s32 pad0;
    s32 unk4;
    f32 speed;
    u8 padC[4];
    s32 unk10;
} Local;

typedef struct Other {
    s32 unk4;
} Other;

s32 func_00100010(Local *arg0, Other *other) {
    arg0->speed = 1.0f;
    arg0->unk4 = other->unk4;
    return arg0->unk10;
}

f32 func_00100020(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x10) = 3;
    return M2C_FIELD(arg0, f32 *, 8);
}
"""
    CODE = {"func_00100010": """lui $v0, 0x3F80
                                sw $v0, 0x8($a0)
                                lw $v1, 0x0($a1)
                                sw $v1, 0x4($a0)
                                lw $v0, 0x10($a0)
                                jr $ra
                                nop""",
            "func_00100020": """addiu $v0, $zero, 0x3
                                sw $v0, 0x10($a0)
                                lwc1 $f0, 0x8($a0)
                                jr $ra
                                nop"""}

    def join(self, name, text, functions, target="Clock"):
        """A Join of one source text, whose functions all get the object as the first parameter."""
        path, found = self.types(name, text)
        p = object_flow.Program({n: flow(body, n) for n, body in functions.items()}, {})
        p.solve({target: [(n, 0) for n in functions]})
        index = types.SimpleNamespace(path={n: path for n in functions}, asm_name=lambda n: n)
        join = shared_struct.Join(shared_struct.Target(target, target), p, index, self.checker, {})
        join.read_code()
        join.types[path] = found
        join.ties[path] = join.tie(path, found)
        for struct, keys in join.ties[path].items():
            if keys == {target}:
                join.add_struct(found, found.structs[struct])
        join.add_casts(path, found)
        return path, join

    def test_conversion(self):
        path, join = self.join("clock.c", self.SOURCE, self.CODE)
        self.assertEqual([(o, s, k, n) for o, s, k, n, _ in join.layout()],
                         [(4, 4, "s32", "unknown_4"), (8, 4, "f32", "speed"), (0x10, 4, "s32", "unknown_10")])
        self.assertEqual((len(join.fields[0x10].readers), len(join.fields[0x10].writers)), (1, 1))

        header = shared_struct_write.Header(join, "Clock", "game/test_clock.h")
        text = header.make()
        header.verify()                                             # every member is where it should be
        self.assertRegex(text, r"typedef struct Clock \{\n    u8 pad0\[0x4\];\n")
        self.assertRegex(text, r"    f32 speed; +/\* 0x08 \*/\n    u8 pad0C\[0x10 - 0xC\];\n    s32 unknown_10; ")
        self.checker.set_header("game/test_clock.h", text)

        new = shared_struct_write.Source(join, header, path).convert()
        self.assertIn('#include "game/test_clock.h"\n', new)
        self.assertFalse(re.search(r"\bLocal\b|M2C_FIELD|looks like from here", new), new)
        self.assertIn("arg0->unknown_4 = other->unk4;", new)        # the other struct has an unk4 as well
        self.assertIn("return arg0->unknown_10;", new)
        self.assertIn("self->unknown_10 = 3;\n    return self->speed;", new)
        before, after = (source_types.sections(self.compile(path, t)) for t in (self.SOURCE, new))
        self.assertEqual(before[".text"], after[".text"])

    def test_what_is_left_as_it_was(self):
        path, join = self.join("clock.c", self.SOURCE, self.CODE)
        header = shared_struct_write.Header(join, "Clock", "game/test_clock.h")
        self.checker.set_header("game/test_clock.h", header.make())
        header.items = [i for i in header.items if i[0] != 8]
        with self.assertRaisesRegex(shared_struct_write.Refused, "offset 0x8 is not in the shared struct"):
            shared_struct_write.Source(join, header, path).convert()
        path, join = self.join("taken.c", self.SOURCE.replace("Other", "Clock"), self.CODE)
        with self.assertRaisesRegex(shared_struct_write.Refused, "already uses the name Clock"):
            shared_struct_write.Source(join, header, path).convert()


if __name__ == "__main__":
    if not HAS_COMPILER:
        print(f"no compiler in {TOOLCHAIN} (EE_GCC_DIR): the tests that need it are skipped", flush=True)
    unittest.main()
