"""Shows one function of a compiled object next to the retail code, instruction by instruction.

usage: python3 tools/diff_func.py <object.o> <function>     (Linux / WSL: needs mips-linux-gnu-objdump)

Left: retail (SCUS_975.01, or the version named in VERSION); right: the object. Lines that differ are marked with '|'; '<' / '>' mark instructions
only one side has. Relocated fields in the object are shown with their relocation (the linker fills them in), so a
call or %hi/%lo that only differs by its target value is not a real difference; tools/compare_obj.py decides that.
"""
import difflib
import pathlib
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from symbols import BASEROM, address_of, function_sizes  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parent.parent
TEXT_VRAM, TEXT_OFFSET = 0x00100000, 0x1000
OBJDUMP = "mips-linux-gnu-objdump"
INSN = re.compile(r"^\s*([0-9a-f]+):\s+([0-9a-f]{8})\s+(.*)$")
RELOC = re.compile(r"^\s*([0-9a-f]+):\s+(R_MIPS_\w+)\s+(\S+)")


def parse(text):
    """Returns [(instruction text, relocation or '')] from objdump output."""
    out = []
    for line in text.splitlines():
        m = INSN.match(line)
        if m:
            asm = re.sub(r"\s+", " ", m.group(3).split("<")[0]).strip()
            out.append([asm, ""])
            continue
        r = RELOC.match(line)
        if r and out:
            out[-1][1] = f"{r.group(2)[7:]} {r.group(3)}"
    return out


def canon(entry):
    """Text used for comparing: relocated operands are replaced by the relocation."""
    asm, reloc = entry
    if not reloc:
        return asm
    if reloc.startswith("26 "):
        return asm.split(" ")[0] + " " + reloc
    return re.sub(r"(-?0x[0-9a-f]+|-?\d+)(?=\(|$)", "@" + reloc.replace(" ", ":"), asm, count=1)


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    obj, name = sys.argv[1], sys.argv[2]
    address = address_of(name)
    size = function_sizes().get(address) if address is not None else None
    if address is None or size is None:
        sys.exit(f"{name}: unknown function")
    rom = BASEROM.read_bytes()
    start = address - TEXT_VRAM + TEXT_OFFSET
    with tempfile.NamedTemporaryFile(suffix=".bin", delete=False) as t:
        t.write(rom[start:start + size])
    retail = subprocess.run([OBJDUMP, "-D", "-b", "binary", "-m", "mips:5900", "-EL", f"--adjust-vma={address:#x}",
                             t.name], capture_output=True, text=True).stdout
    pathlib.Path(t.name).unlink()
    ours = subprocess.run([OBJDUMP, "-d", "-r", f"--disassemble={name}", obj], capture_output=True, text=True).stdout
    left, right = parse(retail), parse(ours)
    # The object's branch targets are offsets in its own .text; rewrite them as retail addresses, and show calls the
    # linker fills in (func_XXXXXXXX) as their address, so equal code reads equal.
    first = re.search(r"^\s*([0-9a-f]+):\s+[0-9a-f]{8}", ours, re.M)
    base = int(first.group(1), 16) if first else 0
    for e in right:
        op = e[0].split(" ")[0]
        if not e[1] and (op.startswith("b") or op in ("j", "jal")) and op not in ("break",):
            # objdump prints object targets such as "7c" and "1c0" without a prefix.
            e[0] = re.sub(r"(?<=[,\s])(?:0x)?[0-9a-f]+$", lambda m: hex(int(m[0], 16) - base + address), e[0])
        elif e[1].startswith("26 "):
            target = address_of(e[1][3:])  # the address in the version being compared
            if target is not None:
                e[0], e[1] = f"{op} {hex(target)}", ""
    # retail operands that the object leaves to the linker: compare those by opcode only
    lc = [e[0] for e in left]
    rc = [canon(e) for e in right]
    lkey = [x.split(" ")[0] for x in lc]
    rkey = [x.split(" ")[0] for x in rc]
    width = 44
    print(f"{'retail ' + name:<{width}}   object ({len(right) * 4} bytes, retail {size})")
    for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, lkey, rkey, autojunk=False).get_opcodes():
        if tag == "equal":
            for a, b, e in zip(lc[i1:i2], rc[j1:j2], right[j1:j2]):
                same = a == b or (e[1] and a.split(" ")[0] == b.split(" ")[0]
                                  and re.sub(r"(-?0x[0-9a-f]+|-?\d+)", "N", a) == re.sub(r"@\S+|-?0x[0-9a-f]+|-?\d+", "N", b))
                print(f"{a:<{width}} {' ' if same else '|'} {b}")
        else:
            for k in range(max(i2 - i1, j2 - j1)):
                a = lc[i1 + k] if i1 + k < i2 else ""
                b = rc[j1 + k] if j1 + k < j2 else ""
                mark = "|" if a and b else ("<" if a else ">")
                print(f"{a:<{width}} {mark} {b}")


if __name__ == "__main__":
    main()
