"""Writes C for the simplest function shapes (two or three instructions) found in the split assembly.

usage: python3 tools/gen_trivial.py <output dir>

src/auto/ began as the output of this script. Its files have been edited since, so write to another folder.

Recognised shapes: empty functions, returning 0 or a constant, reading or writing one field through the first
argument, reading a global or its address, and reading a field through a pointer field. Each recognised function
gets a one-line C definition with a generic signature (types and names are placeholders to be improved by hand).
Nothing here is trusted: tools/build.sh compiles the output and compares every function with retail, and only
functions reported OK count as matched.
"""
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
GLABEL = re.compile(r"^glabel (func_[0-9A-F]{8})\s*$")
ENDLABEL = re.compile(r"^endlabel (func_[0-9A-F]{8})\s*$")
INSN = re.compile(r"^\s*/\* [0-9A-F]+ [0-9A-F]{8} [0-9A-F]{8} \*/\s+(\S+)\s*(.*)$")

LOAD_TYPES = {"lw": "int", "lbu": "unsigned char", "lb": "signed char", "lhu": "unsigned short", "lh": "short"}
STORE_TYPES = {"sw": "int", "sb": "char", "sh": "short"}


def num(text):
    value = int(text, 16) if text.lower().startswith(("0x", "-0x")) else int(text)
    return value


def parse_functions():
    for path in sorted((ROOT / "asm").glob("*.s")):
        name, insns = None, []
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = GLABEL.match(line)
            if m:
                name, insns = m.group(1), []
                continue
            m = INSN.match(line)
            if name and m:
                insns.append((m.group(1), [op.strip() for op in m.group(2).split(",")] if m.group(2) else []))
                continue
            if name and ENDLABEL.match(line):
                yield name, insns
                name = None


MEM = re.compile(r"^(-?0x[0-9A-Fa-f]+|-?\d+)\((\$\w+)\)$")
LO = re.compile(r"^%lo\((D_[0-9A-F]{8})\)\((\$\w+)\)$")


def mem(operand):
    m = MEM.match(operand)
    return (num(m.group(1)), m.group(2)) if m else None


def generate(name, insns):
    """C text for one function, or None if the shape is not recognised."""
    ops = [(op, args) for op, args in insns]
    if len(ops) == 2 and ops[0] == ("jr", ["$ra"]):
        op, args = ops[1]
        if op == "nop":
            return f"void {name}(void) {{\n}}\n"
        if op == "daddu" and args == ["$v0", "$zero", "$zero"]:
            return f"int {name}(void) {{\n    return 0;\n}}\n"
        if op == "addiu" and args[:2] == ["$v0", "$zero"]:
            return f"int {name}(void) {{\n    return {num(args[2])};\n}}\n"
        if op in LOAD_TYPES and args[0] == "$v0":
            m = mem(args[1])
            if m and m[1] == "$a0":
                return f"{LOAD_TYPES[op]} {name}(char *p) {{\n    return *({LOAD_TYPES[op]} *)(p + {m[0]});\n}}\n"
        if op in STORE_TYPES and args[0] in ("$a1", "$zero"):
            m = mem(args[1])
            if m and m[1] == "$a0":
                t = STORE_TYPES[op]
                if args[0] == "$zero":
                    return f"void {name}(char *p) {{\n    *({t} *)(p + {m[0]}) = 0;\n}}\n"
                # the value is passed as int: a char / short parameter would make the compiler narrow it first
                return f"void {name}(char *p, int v) {{\n    *({t} *)(p + {m[0]}) = v;\n}}\n"
    # wrapper that only tail-calls another function (GCC 3.2 -Os keeps an empty frame around the jump):
    # addiu $sp, $sp, -0x10; sd $ra, 0x0($sp); ld $ra, 0x0($sp); j func_X; addiu $sp, $sp, 0x10
    if (len(ops) == 5 and ops[0] == ("addiu", ["$sp", "$sp", "-0x10"]) and ops[1] == ("sd", ["$ra", "0x0($sp)"])
            and ops[2] == ("ld", ["$ra", "0x0($sp)"]) and ops[3][0] == "j" and ops[4] == ("addiu", ["$sp", "$sp", "0x10"])
            and re.match(r"^[A-Za-z_]\w*$", ops[3][1][0])):  # func_XXXXXXXX or a real name (SDK functions)
        target = ops[3][1][0]
        # declared without a prototype, so any arguments are passed on unchanged in their registers
        return ("wrapper", f"void {target}();\nvoid {name}() {{\n    {target}();\n}}\n")
    # clear several fields: sw $zero, A($a0); ...; jr $ra; sw $zero, Z($a0) (stores in the same order)
    if len(ops) >= 3 and ops[-2] == ("jr", ["$ra"]):
        stores = ops[:-2] + ops[-1:]
        if all(op == "sw" and args[0] == "$zero" and mem(args[1]) and mem(args[1])[1] == "$a0" for op, args in stores):
            # EE GCC 3.2 -Os emits source stores s1..sn as sn, s1..s(n-2), jr, s(n-1): undo that rotation
            source_order = stores[1:] + stores[:1]
            body = "".join(f"    *(int *)(p + {mem(args[1])[0]}) = 0;\n" for _, args in source_order)
            return f"void {name}(char *p) {{\n{body}}}\n"
    if len(ops) == 4 and ops[2] == ("jr", ["$ra"]):
        (op0, a0), (op1, a1), (op3, a3) = ops[0], ops[1], ops[3]
        # store a global's address in a field (typically a vtable pointer): lui/addiu $t7; jr; sw $t7, N($a0)
        if (op0 == "lui" and a0[0] == "$t7" and op1 == "addiu" and a1[:2] == ["$t7", "$t7"] and op3 == "sw"
                and a3[0] == "$t7"):
            m = re.match(r"^%lo\((D_[0-9A-F]{8})\)$", a1[2])
            target = mem(a3[1])
            if m and a0[1] == f"%hi({m.group(1)})" and target and target[1] == "$a0":
                return (f"extern char {m.group(1)}[];\nvoid {name}(char *p) {{\n"
                        f"    *(void **)(p + {target[0]}) = {m.group(1)};\n}}\n")
        # p->a->b != 0: lw $t7, N($a0); lw $v0, M($t7); jr; sltu $v0, $zero, $v0
        if (op0 == "lw" and a0[0] == "$t7" and op1 == "lw" and a1[0] == "$v0" and op3 == "sltu"
                and a3 == ["$v0", "$zero", "$v0"]):
            m0, m1 = mem(a0[1]), mem(a1[1])
            if m0 and m1 and m0[1] == "$a0" and m1[1] == "$t7":
                return (f"int {name}(char *p) {{\n"
                        f"    return *(int *)(*(char **)(p + {m0[0]}) + {m1[0]}) != 0;\n}}\n")
    if len(ops) == 3 and ops[1] == ("jr", ["$ra"]):
        (op0, a0), (op2, a2) = ops[0], ops[2]
        # pointer field plus offset: lw $v0, N($a0); jr; addiu $v0, $v0, M
        if op0 == "lw" and a0[0] == "$v0" and op2 == "addiu" and a2[:2] == ["$v0", "$v0"]:
            m0 = mem(a0[1])
            if m0 and m0[1] == "$a0":
                return f"char *{name}(char *p) {{\n    return *(char **)(p + {m0[0]}) + {num(a2[2])};\n}}\n"
    if len(ops) == 3 and ops[1] == ("jr", ["$ra"]):
        (op0, a0), (op2, a2) = ops[0], ops[2]
        # read a global: lui $t7, %hi(D); jr $ra; lw $v0, %lo(D)($t7)
        if op0 == "lui" and a0[0] == "$t7" and op2 in LOAD_TYPES and a2[0] == "$v0":
            m = LO.match(a2[1])
            if m and m.group(2) == "$t7" and a0[1] == f"%hi({m.group(1)})":
                t = LOAD_TYPES[op2]
                return f"extern {t} {m.group(1)};\n{t} {name}(void) {{\n    return {m.group(1)};\n}}\n"
        # address of a global: lui $v0, %hi(D); jr $ra; addiu $v0, $v0, %lo(D)
        if op0 == "lui" and a0[0] == "$v0" and op2 == "addiu" and a2[:2] == ["$v0", "$v0"]:
            m = re.match(r"^%lo\((D_[0-9A-F]{8})\)$", a2[2])
            if m and a0[1] == f"%hi({m.group(1)})":
                return f"extern char {m.group(1)}[];\nvoid *{name}(void) {{\n    return {m.group(1)};\n}}\n"
        # field through a pointer field: lw $t7, N($a0); jr $ra; lw $v0, M($t7)
        if op0 == "lw" and a0[0] == "$t7" and op2 in LOAD_TYPES and a2[0] == "$v0":
            m0, m2 = mem(a0[1]), mem(a2[1])
            if m0 and m2 and m0[1] == "$a0" and m2[1] == "$t7":
                t = LOAD_TYPES[op2]
                return (f"{t} {name}(char *p) {{\n    return *({t} *)(*(char **)(p + {m0[0]}) + {m2[0]});\n}}\n")
    return None


def main():
    if len(sys.argv) != 2 or pathlib.Path(sys.argv[1]).resolve() == ROOT / "src" / "auto":
        sys.exit(__doc__)
    out = pathlib.Path(sys.argv[1])
    out.mkdir(parents=True, exist_ok=True)
    groups = {}
    total = 0
    # Functions that come from real library source (src/lib, e.g. zlib) are not generated a second time.
    library = set()
    for path in (ROOT / "src" / "lib").rglob("*.c"):
        library |= set(re.findall(r"^[A-Za-z][^\n;]*?\b([A-Za-z_]\w*)\([^\n;]*\)\s*\{?\s*$",
                                  path.read_text(encoding="utf-8", errors="replace"), re.M))
    for name, insns in parse_functions():
        if name in library:
            continue
        code = generate(name, insns)
        if code:
            # one file per 0x10000 bytes of address space keeps files small and in address order; wrappers get
            # their own files so the declarations of their targets cannot clash with definitions
            kind = ""
            if isinstance(code, tuple):
                kind, code = code
            groups.setdefault(name[5:9] + ("_" + kind if kind else ""), []).append(code)
            total += 1
    for block, codes in sorted(groups.items()):
        (out / f"auto_{block}.c").write_text(
            "/* Generated by tools/gen_trivial.py: placeholder names and types, checked by tools/build.sh. */\n\n"
            + "\n".join(codes), encoding="utf-8", newline="\n")
    print(f"{total} functions written to {len(groups)} files in {out}")


if __name__ == "__main__":
    main()
