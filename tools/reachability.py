"""Which functions the game can reach, and which of those still have no C: the to-do list for a native port.

usage: python3 tools/reachability.py   (after tools/build.sh, so build/matched.txt is current)

A native port compiles the decompiled C for the PC, so every function the game can run needs C. This walks the
code from the ELF entry point: direct calls and jumps (`jal`/`j`), function addresses loaded with %hi/%lo (callbacks,
thread entries), and every function whose address is stored in data (vtables, callback tables), which are reached
from wherever the data is used. Reached functions without a matching source are written nearest first to
build/reach_todo.txt ("<depth> <name> <bytes>"; depth 0 = the entry point, "data" = only known from a pointer in
data). The walk is static: it over-approximates (a pointer in data may be dead) and cannot follow computed jumps.
"""
import pathlib
import re
import struct
import sys
from collections import deque

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import shape_transfer as st  # noqa: E402
from symbols import address_of, function_sizes, original_asm  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parent.parent
TEXT_VRAM, TEXT_OFF, TEXT_END = 0x00100000, 0x1000, 0x00628258
SYM = re.compile(r"(?:%(?:hi|lo)\()?([A-Za-z_]\w*)\)?")


def main():
    funcs = st.parse_asm()
    sizes = function_sizes()
    start_of = {address_of(n): n for n in funcs if address_of(n) is not None}
    matched = {address_of(n) for n in (ROOT / "build" / "matched.txt").read_text().split() if address_of(n)}
    # edges: calls, jumps to other functions, and %hi/%lo loads of function addresses
    edges = {}
    for name, insns in funcs.items():
        out = set()
        for _, op, args in insns:
            if op in ("jal", "j") or "%hi(" in args or "%lo(" in args:
                for s in SYM.findall(args):
                    a = address_of(s)
                    if a in start_of and start_of[a] != name:
                        out.add(start_of[a])
        edges[name] = out
    # functions whose address is stored in data (after .text)
    rom = (ROOT / "baserom" / "SCUS_975.01").read_bytes()
    data_ptrs = set()
    for off in range(TEXT_OFF + (TEXT_END - TEXT_VRAM), len(rom) - 3, 4):
        w = struct.unpack_from("<I", rom, off)[0]
        if w in start_of:
            data_ptrs.add(start_of[w])
    entry = start_of.get(address_of("entry")) or min(funcs, key=lambda n: abs((address_of(n) or 0) - 0x00100134))
    depth = {entry: 0}
    queue = deque([entry])

    def walk():
        while queue:
            n = queue.popleft()
            for m in edges.get(n, ()):
                if m not in depth:
                    depth[m] = depth[n] + 1
                    queue.append(m)
    walk()
    by_call = set(depth)
    for n in sorted(data_ptrs - by_call, key=address_of):  # reached through data: walk on from each
        depth[n] = "data"
        queue.append(n)
    while queue:
        n = queue.popleft()
        for m in edges.get(n, ()):
            if m not in depth:
                depth[m] = "data"
                queue.append(m)
    size = lambda n: sizes.get(address_of(n), 0)
    reached = list(depth)
    asm = original_asm()  # assembly in the original program: nothing to write in C
    todo = [n for n in reached if address_of(n) not in matched and address_of(n) not in asm]
    total = sum(size(n) for n in funcs)
    r_bytes = sum(size(n) for n in reached)
    t_bytes = sum(size(n) for n in todo)
    order = lambda n: (depth[n] if isinstance(depth[n], int) else 10**6, address_of(n))
    with open(ROOT / "build" / "reach_todo.txt", "w") as f:
        for n in sorted(todo, key=order):
            f.write(f"{depth[n]} {n} {size(n)}\n")
    unreached = [n for n in funcs if n not in depth]
    print(f"functions: {len(funcs)}, reached {len(reached)} ({len(by_call)} by calls from the entry point, "
          f"{len(reached) - len(by_call)} only through pointers in data); not reached: {len(unreached)} "
          f"({sum(size(n) for n in unreached)} bytes)")
    print(f"reached code: {r_bytes} of {total} bytes; still without C: {len(todo)} functions, {t_bytes} bytes "
          f"({100 * (r_bytes - t_bytes) / r_bytes:.2f} % of reached code has C)")
    reached_asm = [n for n in reached if address_of(n) in asm and address_of(n) not in matched]
    print(f"original assembly among the reached functions: {len(reached_asm)} "
          f"({sum(size(n) for n in reached_asm)} bytes), not on the to-do list")
    print("to-do list, nearest first: build/reach_todo.txt")


if __name__ == "__main__":
    main()
