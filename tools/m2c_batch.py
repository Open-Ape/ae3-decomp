"""Drafts C for many functions with m2c, one file per function, for tools/build.sh to check.

usage: python3 tools/m2c_batch.py <function list> <output dir> [--chunk N] [--no-prototypes] [--m2c-args "OPTS"]

--m2c-args passes extra options to m2c (for example "--no-andor" or "--reg-vars saved"): a different shape of C can
compile to different code, so re-drafting near misses with other options finds more matches.
Use --packed-names to recover the retail four-instruction 128-bit equality test as EQ128 from include/mmi.h.
Referenced switch tables and complete 4/8-byte read-only scalar pools are supplied to m2c. Its typed load
analysis can recover float literals from those pools while preserving integer loads and address uses.

The list holds one func_XXXXXXXX per line. m2c (toolchain/m2c, target mipsee-gcc-c, --valid-syntax) decompiles
them in chunks; each function is written to <output dir>/<name>.c together with the declarations m2c produced for
its chunk. These are drafts: tools/build.sh compiles them and only functions reported OK count as matched.
"""
import os
import pathlib
import re
import subprocess
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
M2C = ROOT / "toolchain" / "m2c" / "m2c.py"
GLABEL = re.compile(r"^glabel (func_[0-9A-F]{8})\s*$")
TABLE_NAME = re.compile(r"\bjtbl_[0-9A-Fa-f]+\b")
SCALAR_NAME = re.compile(r"\bD_[0-9A-Fa-f]{8}\b")
# Any top-level line that opens a body starts a definition; its name is the first func_XXXXXXXX followed by "(" (this
# also covers declarators such as functions returning function pointers).
FUNC_START = re.compile(r"^[A-Za-z_].*?\b(func_[0-9A-F]{8})\(.*\{$")
HEADER = '#include "common.h"\n#include "m2c_macros.h"\n\n'


# The splitter emits the EE's float-to-word conversion as an annotated .word.
CVT_W_S = re.compile(r"(?<=\*/)\s+\.word\s+(0x[0-9A-Fa-f]{8})\s+#\s*cvt\.w\.s\b.*$")


def decode_cvt_w_s(line):
    match = CVT_W_S.search(line)
    if match:
        word = int(match.group(1), 16)
        if word & 0xFFFF003F == 0x46000024:
            fd = (word >> 6) & 31
            fs = (word >> 11) & 31
            return f"{line[:match.start()]}  cvt.w.s    $f{fd}, $f{fs}"
    return line


def asm_bodies(wanted):
    bodies = {}
    for path in sorted((ROOT / "asm").glob("*.s")):
        current, lines = None, []
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = GLABEL.match(line)
            if m:
                current, lines = (m.group(1) if m.group(1) in wanted else None), []
            if current:
                lines.append(decode_cvt_w_s(line) if ".word" in line else line)
                if line.startswith("endlabel"):
                    bodies[current] = "\n".join(lines) + "\n"
                    current = None
    return bodies


def load_jump_tables(wanted):
    """Collect the split's named switch tables for the functions in this batch."""
    tables = {}
    if not wanted:
        return tables
    for path in sorted((ROOT / "asm" / "data").glob("*.rodata.s")):
        name = None
        with path.open(encoding="utf-8", errors="replace") as source:
            for line in source:
                if line.startswith("dlabel "):
                    label = line.split()[1]
                    name = label if label in wanted else None
                    if name:
                        lines = [name + ":\n"]
                elif name and line.startswith("enddlabel "):
                    tables[name] = "".join(lines)
                    name = None
                elif name:
                    # The splitter sometimes names a trailing null word func_0.
                    # m2c would otherwise try to follow it as another case label.
                    lines.append(re.sub(r"(\s00000000 \*/\s*\.word\s+)func_0\b", r"\g<1>0", line))
    return tables


SCALAR_DATA = re.compile(
    r"^\s*/\*\s+[0-9A-Fa-f]+\s+([0-9A-Fa-f]{8})\s+([0-9A-Fa-f]+)\s+\*/"
    r"\s*\.(word|float|double)\s+(.+?)\s*$"
)
SCALAR_NUMBER = re.compile(
    r"[+-]?(?:0[xX][0-9A-Fa-f]+|(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?)"
)


def load_readonly_scalars(wanted):
    """Return only complete, numeric 4/8-byte D_ blocks from the split's read-only section.

    Use the split's byte comments rather than parsing decimal float text again. m2c can interpret these .word
    bytes for a floating-point load. The caller's typed selection and rerun keep mixed integer/address uses
    external. Larger objects, strings, pointers with symbolic relocations, padding and incomplete blocks are
    intentionally omitted. No executable or guessed address range is needed.
    """
    scalars = {}
    if not wanted:
        return scalars
    for path in sorted((ROOT / "asm" / "data").glob("*.rodata.s")):
        name, raw, valid = None, bytearray(), False
        with path.open(encoding="utf-8", errors="replace") as source:
            for line in source:
                if line.startswith("dlabel "):
                    label = line.split()[1]
                    name = label if label in wanted and SCALAR_NAME.fullmatch(label) else None
                    raw, valid = bytearray(), name is not None
                elif name and line.startswith("enddlabel "):
                    if line.split()[1] == name and valid and len(raw) in (4, 8):
                        words = [int.from_bytes(raw[i:i + 4], "little") for i in range(0, len(raw), 4)]
                        scalars[name] = name + ":\n" + "".join(f"    .word 0x{word:08X}\n" for word in words)
                    name = None
                elif name and line.strip():
                    match = SCALAR_DATA.fullmatch(line.rstrip())
                    if match is None or SCALAR_NUMBER.fullmatch(match[4]) is None:
                        valid = False
                        continue
                    address, hex_bytes, directive, _ = match.groups()
                    size = 8 if directive == "double" else 4
                    if (len(hex_bytes) != size * 2 or
                            int(address, 16) != int(name[2:], 16) + len(raw)):
                        valid = False
                        continue
                    raw.extend(bytes.fromhex(hex_bytes))
                    if len(raw) > 8:
                        valid = False
    return scalars


FLOAT_SCALAR_DECL = re.compile(r"^extern\s+f(?:32|64)\s+(D_[0-9A-Fa-f]{8})\s*;")


def scalar_pool_candidates(declarations, functions, pools):
    """Only scalar globals that m2c's load analysis inferred as float are eligible.

    This is selection, not C substitution. A supplied label that still occurs in a function after the next
    m2c run must be withheld: it also has an address/integer/offset use that must remain an external symbol.
    """
    used = set(SCALAR_NAME.findall("\n".join(functions.values())))
    return {match[1] for line in declarations for match in [FLOAT_SCALAR_DECL.match(line)]
            if match and match[1] in used and match[1] in pools}


def split_output(text):
    """(declarations, {name: definition}) from m2c's output for one chunk."""
    decls, funcs, current, buf = [], {}, None, []
    for line in text.splitlines():
        m = FUNC_START.match(line)
        if m and current is None:
            current, buf = m.group(1), [line]
            continue
        if current:
            buf.append(line)
            if line == "}":
                funcs[current] = "\n".join(buf) + "\n"
                current = None
            continue
        if line.strip():
            decls.append(line)
    return decls, funcs


EXTERN_PROTO = re.compile(r"^(?P<ret>[^()]*?\b)(?P<name>func_[0-9A-F]{8})\((?P<params>[^()]*)\);(?P<tail>.*)$")


def unprototype(declaration):
    """`s32 func_X(void *, s32);` -> `s32 func_X();`. m2c derives one prototype per chunk from whichever call it saw
    first, so another function calling func_X with fewer arguments would not compile. Preserve signatures with
    floating-point parameters: dropping those promotes f32 arguments to double and changes the calling convention."""
    m = EXTERN_PROTO.match(declaration)
    if not m or re.search(r"\bf(?:32|64)\b", m.group("params")):
        return declaration
    return f"{m.group('ret')}{m.group('name')}();{m.group('tail')}"


CALL_THROUGH_POINTER = re.compile(r"(?<![\w)\]])(\*+)((?!(?:func_|M2C_))[A-Za-z_]\w*)\(")


def fix_call_precedence(definition):
    """m2c prints a call through a function-pointer variable as `**temp_v0(args)`, which C reads as a call of
    temp_v0 followed by dereferences; the intended `(**temp_v0)(args)` needs the brackets. Names starting with func_
    are real functions, and M2C_ names are macros that may take types as arguments; leave both alone."""
    return CALL_THROUGH_POINTER.sub(lambda m: f"({m.group(1)}{m.group(2)})(", definition)


PARAM_LIST = re.compile(r"^(?P<head>.*?\bfunc_[0-9A-F]{8})\((?P<params>.*)\) \{$")


def fill_parameter_gaps(definition):
    """m2c leaves out parameters a function never reads, so `void f(void **arg2)` would pass arg2 in the first
    argument register. Insert `s32 argN` placeholders for the missing positions so every parameter stays in its
    original register."""
    first, _, rest = definition.partition("\n")
    m = PARAM_LIST.match(first)
    if not m or m.group("params") in ("", "void"):
        return definition
    params = [p.strip() for p in m.group("params").split(",")]
    numbered = {}
    for p in params:
        n = re.search(r"\barg(\d+)\b", p)
        if not n:
            return definition  # unusual declarator: leave it alone
        numbered[int(n.group(1))] = p
    if sorted(numbered) == list(range(len(numbered))):
        return definition
    filled = [numbered.get(i, f"s32 arg{i}") for i in range(max(numbered) + 1)]
    return f"{m.group('head')}({', '.join(filled)}) {{\n{rest}"


def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    names = [l.strip() for l in pathlib.Path(sys.argv[1]).read_text().splitlines() if l.strip()]
    out = pathlib.Path(sys.argv[2])
    chunk = int(sys.argv[sys.argv.index("--chunk") + 1]) if "--chunk" in sys.argv else 100
    out.mkdir(parents=True, exist_ok=True)
    driver = ROOT / "tools" / "ae3_m2c.py" if "--packed-names" in sys.argv else M2C
    bodies = asm_bodies(set(names))
    references = {name: set(TABLE_NAME.findall(body) + SCALAR_NAME.findall(body))
                  for name, body in bodies.items()}
    needed_rodata = {label for labels in references.values() for label in labels}
    tables = load_jump_tables({label for label in needed_rodata if TABLE_NAME.fullmatch(label)})
    scalars = load_readonly_scalars(needed_rodata)
    written = failed = 0
    # one input file per process, so several runs can share an output folder
    asm_file = out / f"_chunk_{os.getpid()}.s"
    extra = sys.argv[sys.argv.index("--m2c-args") + 1].split() if "--m2c-args" in sys.argv else []

    def run_m2c(part):
        source = "\n".join(bodies[n] for n in part)
        needed = sorted({label for n in part for label in references[n] if label in tables})
        if needed:
            source += "\n.section .rodata\n" + "\n".join(tables[label] for label in needed)

        def invoke(pools):
            with_pools = source
            if pools:
                with_pools += "\n.section .rodata\n" + "\n".join(scalars[label] for label in sorted(pools))
            asm_file.write_text(with_pools, encoding="utf-8")
            result = subprocess.run([sys.executable, str(driver), "-t", "mipsee-gcc-c", "--valid-syntax",
                                     "--globals=used", *extra, str(asm_file)], capture_output=True, text=True)
            return split_output(result.stdout)

        # Let m2c infer scalar float loads first. Supplying every short D_ object would also create static
        # copies for address uses, some with unknown initializers. Keep those references external instead.
        baseline = invoke(set())
        candidates = scalar_pool_candidates(*baseline, scalars)
        while candidates:
            decls, funcs = invoke(candidates)
            if funcs.keys() != baseline[1].keys():
                return baseline
            remaining = candidates & set(SCALAR_NAME.findall("\n".join(funcs.values())))
            if not remaining:
                return decls, funcs
            # A mixed-use label can be suppressed by m2c's used_as_literal flag while its address is still
            # needed. Rerun without it; never emit a replacement data object or an undeclared reference.
            candidates -= remaining
        return baseline

    for start in range(0, len(names), chunk):
        part = [n for n in names[start:start + chunk] if n in bodies]
        decls, funcs = run_m2c(part)
        if part and not funcs:
            # m2c gave up on the whole chunk (one function it cannot handle stops the run): retry one by one
            for name in part:
                d, f = run_m2c([name])
                if name in f:
                    funcs[name] = f[name]
                    decls = decls + [x for x in d if x not in decls]
        for name in part:
            if name not in funcs:
                failed += 1
                continue
            # keep the declarations, minus a prototype of the function itself (m2c may guess another signature)
            own = [d for d in decls if not re.search(rf"\b{name}\(", d)]
            if "--no-prototypes" in sys.argv:
                own = [unprototype(d) for d in own]
            header = HEADER + ('#include "mmi.h"\n\n' if "EQ128(" in funcs[name] or "EQ128_ZERO(" in funcs[name] else "")
            (out / f"{name}.c").write_text(header + "\n".join(own) + "\n\n" + fix_call_precedence(fill_parameter_gaps(funcs[name])),
                                          encoding="utf-8", newline="\n")
            written += 1
        print(f"{min(start + chunk, len(names))}/{len(names)}: {written} drafted, {failed} not decompiled", flush=True)
    asm_file.unlink(missing_ok=True)


if __name__ == "__main__":
    main()
