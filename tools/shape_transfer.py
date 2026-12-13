"""Drafts unmatched functions from matched functions with the same instruction shape.

usage: python3 tools/shape_transfer.py [output dir]   (default build/shape_out; run tools/build.sh first)

Use --context to append symbol-only drafts to complete copies of their C templates in build/shape_context.
Check the target line in tools/check_one.sh output. Only port the new function and any necessary declarations
back to its original source file. The scratch copy also defines already matched functions.

Many functions are copies of one pattern that differ only in the symbols they use and a few constants: table getters,
vtable thunks, small wrappers. For every unmatched function this looks for a matched function whose instructions are
the same once symbols, call targets and immediates are set aside (same mnemonics, same registers, same branch layout).
It then copies the matched function's C, renames it, swaps each symbol for the one the unmatched function uses
(adding a declaration for it) and replaces constants that differ. The drafts go to <output dir>/<flags>/<name>.c,
with the template folder's build.flags, so check them with tools/check_one.sh before keeping any: nothing here
proves a match.
"""
import argparse
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from symbols import address_of  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parent.parent
GLABEL = re.compile(r"^(?:glabel|jlabel) (?!jtbl_label_)([A-Za-z_]\w*)\s*$")
INSN = re.compile(r"^\s*/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/\s+(\S+)\s*(.*)$")
RELOC = re.compile(r"%(?:hi|lo|gp_rel)\(([A-Za-z_]\w*)\)")
LABEL = re.compile(r"\.L([0-9A-F]{8})")
NUMBER = re.compile(r"(?<![\w$])-?(?:0x[0-9A-Fa-f]+|\d+)(?![\w])")
CALL = {"jal", "j"}


def parse_asm():
    """{name: (start address, [instruction (mnemonic, operands)])} from asm/*.s."""
    funcs = {}
    for path in sorted((ROOT / "asm").glob("*.s")):
        name, insns = None, []
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = GLABEL.match(line)
            if m:
                name, insns = m.group(1), []
                funcs[name] = insns
                continue
            if line.startswith("endlabel"):
                name = None
                continue
            m = INSN.match(line)
            if m and name:
                insns.append((int(m.group(1), 16), m.group(2), m.group(3)))
    return {n: v for n, v in funcs.items() if v}


def shape(insns):
    """(key, symbols, immediates): the instruction sequence with symbols, call targets and numbers taken out."""
    start = insns[0][0]
    key, syms, imms = [], [], []
    for _, op, args in insns:
        a = LABEL.sub(lambda m: f"L{(int(m.group(1), 16) - start) // 4}", args)
        for s in RELOC.findall(a):
            syms.append(s)
        a = RELOC.sub("SYM", a)
        if op in CALL and re.fullmatch(r"[A-Za-z_]\w*", a.strip()):
            syms.append(a.strip())
            a = "SYM"
        for n in NUMBER.findall(a):
            imms.append(int(n, 0))
        a = NUMBER.sub("N", a)
        key.append(f"{op} {a}")
    return tuple(key), syms, imms


def top_level_functions(text):
    """[(name, start, end)] of the function definitions in a C file (top-level `...) {...}` blocks)."""
    out, depth, i, block_start = [], 0, 0, None
    clean = re.sub(r"//[^\n]*|/\*.*?\*/", lambda m: " " * len(m.group(0)), text, flags=re.S)
    clean = re.sub(r'"(?:\\.|[^"\\])*"', lambda m: " " * len(m.group(0)), clean)
    for i, c in enumerate(clean):
        if c == "{":
            if depth == 0:
                block_start = i
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0 and block_start is not None:
                before = clean[:block_start].rstrip()
                if before.endswith(")"):
                    sig_start = max(clean.rfind(";", 0, block_start), clean.rfind("}", 0, block_start),
                                    clean.rfind("#", 0, block_start))
                    sig_start = clean.find("\n", sig_start) + 1 if clean[sig_start:sig_start + 1] == "#" else sig_start + 1
                    m = re.search(r"([A-Za-z_]\w*)\s*\([^()]*(?:\([^()]*\)[^()]*)*\)\s*$", before)
                    if m:
                        out.append((m.group(1), sig_start, i + 1))
    return out


def source_index():
    """{function name: (file, flags folder)} for every function defined under src/."""
    index = {}
    for src in sorted((ROOT / "src").rglob("*.c")) + sorted((ROOT / "src").rglob("*.cpp")):
        d = src.parent
        flags = (d / "build.flags").read_text().strip() if (d / "build.flags").exists() else "-Os -G0"
        text = src.read_text(encoding="utf-8", errors="replace")
        for name, _, _ in top_level_functions(text):
            index.setdefault(name, (src, flags))
    return index


def replace_words(text, mapping):
    if not mapping:
        return text
    tokens = {old: f"\x00{i}\x00" for i, old in enumerate(mapping)}
    for old, tok in tokens.items():
        text = re.sub(rf"\b{re.escape(old)}\b", tok, text)
    for old, tok in tokens.items():
        text = text.replace(tok, mapping[old])
    return text


def substitutions(original, candidate):
    """Reject ambiguous replacements, including both changed and unchanged uses."""
    if len(original) != len(candidate):
        return None
    mapping = {}
    for old, new in zip(original, candidate):
        if mapping.setdefault(old, new) != new:
            return None
    return {a: b for a, b in mapping.items() if a != b}


def draft(template_name, src, new_name, sym_map, imm_map, context=False):
    text = src.read_text(encoding="utf-8", errors="replace")
    funcs = top_level_functions(text)
    target = next((f for f in funcs if f[0] == template_name), None)
    if target is None:
        return None
    if context:
        # Compile a scratch copy of the complete C file so all its helpers and
        # declarations stay available. Only the appended function is a candidate.
        if src.suffix != ".c" or imm_map or any(name == new_name for name, _, _ in funcs):
            return None
        body = text[target[1]:target[2]].strip()
        decls = []
        for line in text.splitlines():
            if not line.startswith("extern ") or not line.endswith(";"):
                continue
            if any(re.search(rf"\b{re.escape(old)}\b", line) for old in sym_map):
                decls.append(replace_words(line, sym_map))
        body = replace_words(body, {template_name: new_name, **sym_map})
        return "\n\n".join(filter(None, (text.rstrip(), "\n".join(decls), body))) + "\n"
    if src.suffix == ".cpp":
        # C++ files keep their classes and helper templates: only the target function is renamed and rewritten
        body = text[target[1]:target[2]]
        new_body = replace_words(body, {template_name: new_name, **sym_map})
        for old, new in imm_map.items():
            new_body = re.sub(rf"(?<![\w.]){re.escape(str(old))}(?![\w.])", str(new), new_body)
        outside = (text[:target[1]] + text[target[2]:]).splitlines()
        decls = [replace_words(l, {o: n}) for o, n in sym_map.items() for l in outside
                 if re.search(r"\b" + re.escape(o) + r"\b", l) and l.rstrip().endswith(";") and "{" not in l
                 and not l[:1].isspace()]
        return text[:target[1]] + "\n" + "\n".join(decls) + "\n" + new_body + text[target[2]:]
    # Inline helpers are part of the template's code generation too. Keep them so calls do not silently turn
    # into undeclared external calls after transfer.
    parts, pos = [], 0
    for name, s, e in funcs:
        signature = text[s:text.find("{", s, e)]
        is_inline_helper = re.search(r"\bstatic\s+(?:inline|__inline__)\b", signature)
        if name != template_name and not is_inline_helper:
            parts.append(text[pos:s])
            pos = e
    parts.append(text[pos:])
    rest = "".join(parts)
    body = text[target[1]:target[2]]
    header = rest.replace(body, "")
    # declarations for new symbols: copy the old symbol's declaration lines
    decls = []
    for old, new in sym_map.items():
        for line in header.splitlines():
            if re.search(rf"\b{re.escape(old)}\b", line) and line.rstrip().endswith(";") and "(" not in line.split(old)[0][-1:]:
                decls.append(replace_words(line, {old: new}))
                break
    # drop declarations the template file already had for the new symbols (another function there may have declared
    # them with other parameters); the copied declarations above replace them
    new_names = set(sym_map.values())
    header = "\n".join(l for l in header.splitlines()
                       if not (l.rstrip().endswith(";") and "{" not in l and not l.startswith((" ", "\t"))
                               and any(re.search(rf"\b{re.escape(n)}\b", l) for n in new_names)))
    body = replace_words(body, {template_name: new_name, **sym_map})
    for old, new in imm_map.items():
        forms = {str(old), hex(old), hex(old).upper().replace("0X", "0x")}
        for f in sorted(forms, key=len, reverse=True):
            body = re.sub(rf"(?<![\w.]){re.escape(f)}(?![\w.])", str(new) if old < 10 or f == str(old) else hex(new), body)
    header = re.sub(rf"\b{re.escape(template_name)}\b", new_name, header)
    return header.rstrip() + "\n" + "\n".join(decls) + "\n\n" + body + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("out", type=pathlib.Path, nargs="?")
    parser.add_argument("--context", action="store_true",
                        help="append symbol-only candidates to scratch copies of complete C sources")
    args = parser.parse_args()
    out = args.out or ROOT / "build" / ("shape_context" if args.context else "shape_out")
    funcs = parse_asm()
    matched = set((ROOT / "build" / "matched.txt").read_text().split())
    done = {address_of(n) for n in matched}
    shapes = {n: shape(v) for n, v in funcs.items() if len(v) <= 400}
    by_key = {}
    for n, (key, _, _) in shapes.items():
        if address_of(n) in done:
            by_key.setdefault(key, []).append(n)
    index = source_index()
    written, no_source = 0, 0
    for n, (key, syms, imms) in sorted(shapes.items()):
        if address_of(n) in done or key not in by_key:
            continue
        for t in by_key[key][:3]:
            if t not in index:
                no_source += 1
                continue
            _, tsyms, timms = shapes[t]
            sym_map = substitutions(tsyms, syms)
            imm_map = substitutions(timms, imms)
            if sym_map is None or imm_map is None:
                continue
            src, flags = index[t]
            text = draft(t, src, n, sym_map, imm_map, args.context)
            if text is None:
                continue
            plain = not (src.parent / "build.compiler").exists()
            if plain and flags == "-Os -G0":
                d = out / "os" / t
            elif plain and flags == "-O2 -G0":
                d = out / "o2" / t
            else:
                # any other module flag set (VU0, Sg2 -G8, no-divide-check, library compiler): keep the template's
                # build.flags / build.compiler and remember its folder so the placer uses the same kind of folder
                d = out / "other" / t
            d.mkdir(parents=True, exist_ok=True)
            for extra in ("build.flags", "build.compiler"):
                if (src.parent / extra).exists():
                    (d / extra).write_text((src.parent / extra).read_text())
            (d / "origin.txt").write_text(src.parent.relative_to(ROOT).as_posix() + "\n")
            (d / f"{n}{src.suffix}").write_text(text, encoding="utf-8", newline="\n")
            written += 1
    print(f"{written} drafts written to {out} ({no_source} templates had no source file found)")


if __name__ == "__main__":
    main()
