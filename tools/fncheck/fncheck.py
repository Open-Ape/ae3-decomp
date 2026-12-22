"""Functional-equivalence check of a function against captures recorded by reape3 (PS2X_FNCHECK).

For C that does not match byte for byte this shows whether it does what the game's code does on real inputs: the
captured entry state is run through an R5900 interpreter, every call the code makes is answered with
the recorded callee effects (memory it changed, registers it returned), and the end state is compared.

  retail     mode A: runs the retail bytes of the function on each capture; must reproduce the recorded end state
             exactly (validates the recorder and the interpreter)
  candidate  mode B: compiles a candidate .c (or takes an .o) and runs that instead

usage:
  python3 tools/fncheck/fncheck.py retail --captures DIR [--fn ADDR_OR_NAME ...] [-v]
  python3 tools/fncheck/fncheck.py candidate FILE.c --fn NAME --captures DIR [--cc-dir DIR] [--cflags FLAGS]
                                   [--obj FILE.o] [-v]

--cc-dir is the EE GCC folder as seen from WSL/Linux (default ~/ee-toolchains/x040921), --cflags the compiler flags
(default "-Os -G0"). On Windows the compile runs through `wsl`. Exit code 0 only if every capture passes.

Mode B compares: all RAM outside [entry_sp - 64 KB, entry_sp), the return value (from the function's return type
in the .c: none for void, f0 for float, else v0), and s0-s7, fp, sp, gp, ra, f20-f31. At each call it checks the
target and the argument registers the callee reads (found by scanning the retail callee; for printf-style
functions from the format string). Pointers into the caller's stack frame match when they are stack-relative in
both; the callee's writes into that frame are moved by the same offset (INCONCLUSIVE if that is ambiguous).
String constants of the candidate (placed at a scratch address) match when their bytes equal the retail ones.
"""
import argparse
import hashlib
import os
import pathlib
import re
import struct
import subprocess
import sys
import tempfile

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parent.parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(ROOT / "tools"))

import capture  # noqa: E402
import r5900  # noqa: E402
from r5900 import M32, M64, Unsupported, sx32  # noqa: E402
import symbols  # noqa: E402

RAM = capture.RAM
CODE_BASE = 0x0D000000  # candidate .text (fetch only)
DATA_BASE = 0x0E000000  # candidate .rodata/.data/.bss
STACK_WINDOW = 0x10000
POINTED_BYTES = 16  # bytes compared behind a pointer into the caller's stack frame
ARG_GPRS = [4, 5, 6, 7, 8, 9, 10, 11]
ARG_FPRS = list(range(12, 20))
CALLER_SAVED = [1, 2, 3] + list(range(4, 16)) + [24, 25]
CALLEE_SAVED = list(range(16, 24)) + [28, 29, 30, 31]


class Fail(Exception):
    pass


class Inconclusive(Exception):
    pass


# ----------------------------------------------------------------------------------------------------- retail ELF

class Elf:
    def __init__(self, path):
        data = pathlib.Path(path).read_bytes()
        self.data = data
        phoff, = struct.unpack_from("<I", data, 0x1C)
        phentsize, phnum = struct.unpack_from("<HH", data, 0x2A)
        self.segs = []
        for k in range(phnum):
            p_type, off, vaddr, _, filesz, _, flags, _ = struct.unpack_from("<8I", data, phoff + k * phentsize)
            if p_type == 1 and filesz:
                self.segs.append((vaddr, vaddr + filesz, off))

    def word(self, addr):
        for lo, hi, off in self.segs:
            if lo <= addr < hi:
                return struct.unpack_from("<I", self.data, off + addr - lo)[0]
        raise Unsupported("no retail code at %08X" % addr)


# ------------------------------------------------------------------------------------------------------- memory

class GuestMem:
    def __init__(self, ram, window=None):
        self.ram = ram
        self.scratch = bytearray()
        self.window = window  # (lo, hi): bytes written there are marked in self.mask
        self.mask = bytearray(window[1] - window[0]) if window else None

    def mark(self, phys, n):
        if self.window is not None:
            lo, hi = self.window
            a, b = max(phys, lo), min(phys + n, hi)
            if a < b:
                self.mask[a - lo:b - lo] = b"\1" * (b - a)

    def _where(self, addr, n):
        if DATA_BASE <= addr and addr + n <= DATA_BASE + len(self.scratch):
            return self.scratch, addr - DATA_BASE
        if (addr >> 29) in (0, 1, 4, 5):
            phys = addr & 0x1FFFFFFF
            if phys + n <= RAM:
                return self.ram, phys
        raise Unsupported("access to %08X (not main RAM)" % addr)

    def read(self, addr, n):
        buf, off = self._where(addr, n)
        return bytes(buf[off:off + n])

    def write(self, addr, data):
        buf, off = self._where(addr, len(data))
        buf[off:off + len(data)] = data
        if buf is self.ram:
            self.mark(off, len(data))


# ---------------------------------------------------------------------------------------------- callee arguments

_live_memo = {}
FORMAT_FUNCS = {"printf": 0, "sprintf": 1, "sceSnprintf": 2, "snprintf": 2, "scePrintf": 0}
CONV = re.compile(r"%[-+ #0]*(\*|\d+)?(?:\.(\*|\d+))?(?:hh|h|ll|l|q|L|z|j|t)?([diouxXcspfeEgGn%])")


def names_by_address():
    if not hasattr(names_by_address, "m"):
        names_by_address.m = {a: n for n, a in symbols.named_addresses().items()}
    return names_by_address.m


def live_args(elf, target, depth=0):
    """Argument registers (gpr numbers, fpr numbers) the retail function at target can read before writing them.
    A linear scan of its code (no control flow): an over- or under-estimate only in unusual code."""
    key = target
    if key in _live_memo:
        return _live_memo[key]
    sizes = symbols.function_sizes()
    allg, allf = set(ARG_GPRS), set(ARG_FPRS)
    if target not in sizes or depth > 3:
        return allg, allf
    _live_memo[key] = (allg, allf)  # recursion guard
    written, g, f = set(), set(), set()
    for a in range(target, target + sizes[target], 4):
        try:
            insn = elf.word(a)
        except Unsupported:
            break
        reads, writes = r5900.regs_rw(insn)
        if insn >> 26 == 3:
            ig, i_f = live_args(elf, (insn & 0x3FFFFFF) << 2, depth + 1)
            reads = reads | {"r%d" % x for x in ig} | {"f%d" % x for x in i_f}
        elif insn >> 26 == 0 and insn & 63 == 9:
            reads = reads | {"r%d" % x for x in ARG_GPRS[:4]}
        for r in reads - written:
            n = int(r[1:])
            if r[0] == "r" and n in allg:
                g.add(n)
            if r[0] == "f" and n in allf:
                f.add(n)
        written |= writes
    _live_memo[key] = (g, f)
    return g, f


def format_args(mem, fn_name, regs):
    """Argument registers of a printf-style call, from its format string."""
    k = FORMAT_FUNCS[fn_name]
    fmt_ptr = regs[ARG_GPRS[k]] & M32
    s = bytearray()
    while len(s) < 1024:
        b = mem.read(fmt_ptr + len(s), 1)[0]
        if b == 0:
            break
        s.append(b)
    count = k + 1
    for m in CONV.finditer(s.decode("latin-1")):
        if m.group(3) == "%":
            continue
        count += 1 + (m.group(1) == "*") + (m.group(2) == "*")
    return set(ARG_GPRS[:min(count, 8)])


# --------------------------------------------------------------------------------------------------------- checker

class Run:
    """Hooks for r5900.Machine: matches calls with the recorded events."""

    def __init__(self, cap, mode, elf, is_local, alias=None, candidate_text=None):
        self.cap, self.mode, self.elf = cap, mode, elf
        self.events = cap["events"]
        self.k = 0
        self.ra0, self.sp0 = cap["ra0"], cap["sp0"]
        self.is_local = is_local
        self.alias = alias or {}
        self.notes = []
        self.followed = []
        self.window = (self.sp0 - STACK_WINDOW, self.sp0)
        self.shadow = None    # mode B: retail state at each call (see retail_states)
        self.collect = None   # retail_states: list that receives the state at each call
        self.stop_at = None   # retail_states: stop before replaying this call

    def done(self, m):
        return m.cpu.pc == self.ra0 and (m.cpu.gpr[29] & M32) == self.sp0 and m.steps > 0

    def in_window(self, v):
        return self.window[0] <= v < self.window[1]

    def transfer(self, m, target, kind, pc):
        game_target = self.alias.get(target, target)
        if self.k < len(self.events) and self.events[self.k]["target"] == game_target:
            self.replay(m, self.events[self.k], pc)
            self.k += 1
            return
        if kind == "call":
            self.followed.append(game_target)
        m.cpu.pc = target  # no recorded call here: run the code itself (retail, or the candidate's own)

    def replay(self, m, e, pc):
        c = m.cpu
        at, ret = e["at"], e["ret"]
        if self.mode == "A":
            exp = r5900.Cpu()
            exp.load_ctx(at)
            diffs = compare_cpu(c, exp, full=True)
            if diffs:
                raise Fail("state at call %d (to %08X from %08X) differs: %s" % (self.k, e["target"], pc, diffs[0]))
            if self.collect is not None:
                self.collect.append(state_at_call(m.mem, self.window))
            if self.stop_at == self.k:
                raise StopAt()
            capture.apply_delta(m.mem.ram, e["delta"], lambda a, d: (m.mem.mark(a, len(d)), [(a, d)])[1])
            c.load_ctx(ret)
            c.pc = ret["pc"]
            return
        # mode B: arguments
        regs = [int(h, 16) for h in at["gpr"]]
        name = names_by_address().get(e["target"])
        if name in FORMAT_FUNCS:
            gl, fl = format_args(m.mem, name, regs), set()
        else:
            gl, fl = live_args(self.elf, e["target"])
        offsets = set()
        for r in sorted(gl):
            want, got = regs[r] & M64, c.gpr[r] & M64
            w32, g32 = want & M32, got & M32
            if want == got:
                if self.in_window(w32):
                    offsets.add(0)
                continue
            if self.in_window(w32) and self.in_window(g32):
                offsets.add(g32 - w32)
                continue
            if DATA_BASE <= g32 < DATA_BASE + len(m.mem.scratch) and same_string(m.mem, g32, w32):
                self.notes.append("call %d: %s points to an equal string constant" % (self.k, r5900.GPR_NAMES[r]))
                continue
            raise Fail("call %d to %08X: argument %s differs (retail %X, candidate %X)"
                       % (self.k, e["target"], r5900.GPR_NAMES[r], want, got))
        for r in sorted(fl):
            if at["fpr"][r] != c.fpr[r]:
                raise Fail("call %d to %08X: argument f%d differs (retail %08X, candidate %08X)"
                           % (self.k, e["target"], r, at["fpr"][r], c.fpr[r]))
        if len(offsets) > 1:
            raise Inconclusive("call %d: stack pointer arguments with different frame offsets" % self.k)
        self.compare_state(m, e, regs, gl)
        off = offsets.pop() if offsets else None
        if off:
            self.notes.append("call %d: stack-relative pointer arguments (frame offset %+d)" % (self.k, off))
        sp_call = int(at["gpr"][29], 16) & M32
        lo, hi = self.window

        def translate(addr, data):
            out = []
            a, end = addr, addr + len(data)
            while a < end:
                if a < lo:
                    nxt = min(end, lo)
                    out.append((a, data[a - addr:nxt - addr]))
                elif a < sp_call:  # the callee's own frame, below the caller's sp: dead memory
                    nxt = min(end, sp_call)
                elif a < hi:
                    nxt = min(end, hi)
                    if off is None:
                        raise Inconclusive("call %d: callee wrote into the caller's frame without a stack "
                                           "pointer argument" % self.k)
                    out.append((a + off, data[a - addr:nxt - addr]))
                    m.mem.mark(a + off, nxt - a)
                else:
                    nxt = end
                    out.append((a, data[a - addr:nxt - addr]))
                a = nxt
            return out

        capture.apply_delta(m.mem.ram, e["delta"], translate)
        for r in CALLER_SAVED:
            v = int(ret["gpr"][r], 16)
            if off and r in (2, 3) and self.in_window(v & M32):
                v = (v & ~M32) | ((v + off) & M32)
            c.gpr[r] = v
        c.hi, c.lo = int(ret["hi"], 16), int(ret["lo"], 16)
        c.hi1, c.lo1 = int(ret["hi1"], 16), int(ret["lo1"], 16)
        for r in range(20):
            c.fpr[r] = ret["fpr"][r]
        c.fcr31 = ret["fcr31"]
        c.pc = c.gpr[31] & M32

    def compare_state(self, m, e, regs, gl):
        """Mode B, before a call: RAM outside the stack window must equal the retail RAM at the same call, and data
        that stack pointer arguments point at must match where the retail code had written it."""
        rs = self.shadow[self.k]
        mine = state_at_call(m.mem, self.window)
        if mine["hash"] != rs["hash"]:
            retail_ram = self.shadow_ram(self.k)
            lo, hi = self.window
            d = first_mem_diff(m.mem.ram, retail_ram, [(0, lo), (hi, RAM)])
            raise Fail("before call %d to %08X: memory at %08X is %02X (retail %02X)"
                       % (self.k, e["target"], d, m.mem.ram[d], retail_ram[d]))
        lo = self.window[0]
        for r in sorted(gl):
            w32, g32 = regs[r] & M32, m.cpu.gpr[r] & M32
            if not (self.in_window(w32) and self.in_window(g32)):
                continue
            for i in range(POINTED_BYTES):
                wi, gi = w32 + i - lo, g32 + i - lo
                if wi >= STACK_WINDOW or gi >= STACK_WINDOW:
                    break
                if rs["mask"][wi] and (not mine["mask"][gi] or rs["stack"][wi] != mine["stack"][gi]):
                    raise Fail("call %d to %08X: data at %s+%d differs (retail %02X%s, candidate %02X)"
                               % (self.k, e["target"], r5900.GPR_NAMES[r], i, rs["stack"][wi], "",
                                  mine["stack"][gi]))


class StopAt(Exception):
    pass


def state_at_call(mem, window):
    lo, hi = window
    h = hashlib.blake2b(memoryview(mem.ram)[:lo])
    h.update(memoryview(mem.ram)[hi:])
    return {"hash": h.digest(), "stack": bytes(mem.ram[lo:hi]), "mask": bytes(mem.mask)}


def retail_states(store, cap, elf, stop_at=None):
    """Runs the retail code on a capture (mode A) and returns the state at each call; with stop_at, the RAM at that
    call instead."""
    ram = store.ram(cap["pagelist"])
    run = Run(cap, "A", elf, lambda t: cap["fn"] <= t < cap["end"])
    mem = GuestMem(ram, run.window)
    cpu = r5900.Cpu()
    cpu.load_ctx(cap["entry"])
    run.collect, run.stop_at = [], stop_at
    try:
        r5900.Machine(cpu, mem, elf.word, run.is_local, run).run()
    except StopAt:
        return ram
    except (Fail, Unsupported) as e:
        raise Inconclusive("the retail code does not reproduce this capture (%s)" % e)
    return run.collect


def same_string(mem, a, b):
    for i in range(1024):
        x, y = mem.read(a + i, 1), mem.read(b + i, 1)
        if x != y:
            return False
        if x == b"\0":
            return i > 0
    return True


def compare_cpu(c, exp, full=True, regs=None):
    diffs = []
    rng = range(32) if regs is None else regs
    for r in rng:
        a, b = c.gpr[r], exp.gpr[r]
        if not full:
            a, b = a & M64, b & M64
        if a != b:
            diffs.append("%s %X (expected %X)" % (r5900.GPR_NAMES[r], a, b))
    if full:
        for name in ("hi", "lo", "hi1", "lo1", "fcr31"):
            if getattr(c, name) != getattr(exp, name):
                diffs.append("%s %X (expected %X)" % (name, getattr(c, name), getattr(exp, name)))
        for r in range(32):
            if c.fpr[r] != exp.fpr[r]:
                diffs.append("f%d %08X (expected %08X)" % (r, c.fpr[r], exp.fpr[r]))
    return diffs


def first_mem_diff(a, b, ranges):
    for lo, hi in ranges:
        if a[lo:hi] != b[lo:hi]:
            step = 0x10000
            for s in range(lo, hi, step):
                e = min(hi, s + step)
                if a[s:e] != b[s:e]:
                    for i in range(s, e):
                        if a[i] != b[i]:
                            return i
    return None


def check_capture(store, path, mode, elf, cand=None, verbose=False):
    cap = capture.load(path)
    entry_ram = store.ram(cap["pagelist"])
    ram = bytearray(entry_ram)
    mem = GuestMem(ram, (cap["sp0"] - STACK_WINDOW, cap["sp0"]))
    cpu = r5900.Cpu()
    cpu.load_ctx(cap["entry"])
    start, end = cap["fn"], cap["end"]
    if mode == "A":
        fetch = elf.word
        run = Run(cap, "A", elf, lambda t: start <= t < end)
    else:
        text = cand["text"]
        mem.scratch = bytearray(cand["data"])

        def fetch(a):
            if CODE_BASE <= a < CODE_BASE + len(text):
                return struct.unpack_from("<I", text, a - CODE_BASE)[0]
            return elf.word(a)

        run = Run(cap, "B", elf, lambda t: CODE_BASE <= t < CODE_BASE + len(text), alias=cand["alias"])
        run.shadow_ram = lambda k: retail_states(store, cap, elf, stop_at=k)
        cpu.pc = cand["entry"]
    m = r5900.Machine(cpu, mem, fetch, run.is_local, run)
    try:
        if mode == "B":
            run.shadow = retail_states(store, cap, elf)
        m.run()
        if run.k != len(run.events):
            raise Fail("made %d of the %d recorded calls; next expected: %08X"
                       % (run.k, len(run.events), run.events[run.k]["target"]))
        expected = bytearray(entry_ram)
        capture.apply_delta(expected, cap["final_delta"])
        exp = r5900.Cpu()
        exp.load_ctx(cap["final"])
        if mode == "A":
            diffs = compare_cpu(cpu, exp, full=True)
            if diffs:
                raise Fail("end state: " + diffs[0])
            d = first_mem_diff(ram, expected, [(0, RAM)])
        else:
            diffs = compare_cpu(cpu, exp, full=False, regs=CALLEE_SAVED)
            rk = cand["ret_kind"]
            if rk == "int":
                diffs += compare_cpu(cpu, exp, full=False, regs=[2])
            elif rk == "int128":
                diffs += compare_cpu(cpu, exp, full=True, regs=[2])[:1]
            elif rk == "float" and cpu.fpr[0] != exp.fpr[0]:
                diffs.append("f0 %08X (expected %08X)" % (cpu.fpr[0], exp.fpr[0]))
            for r in range(20, 32):
                if cpu.fpr[r] != exp.fpr[r]:
                    diffs.append("f%d %08X (expected %08X)" % (r, cpu.fpr[r], exp.fpr[r]))
            if diffs:
                raise Fail("end state: " + diffs[0])
            lo, hi = run.window
            d = first_mem_diff(ram, expected, [(0, max(0, lo)), (min(RAM, hi), RAM)])
        if d is not None:
            raise Fail("memory at %08X: %02X (expected %02X)" % (d, ram[d], expected[d]))
        verdict, why = "PASS", ""
    except Fail as e:
        verdict, why = "FAIL", str(e)
    except Inconclusive as e:
        verdict, why = "INCONCLUSIVE", str(e)
    except Unsupported as e:
        verdict, why = "INCONCLUSIVE", "interpreter: " + str(e)
    extra = []
    if run.followed:
        extra.append("ran retail code of " + ",".join("%08X" % t for t in sorted(set(run.followed))))
    extra += run.notes
    line = "%-12s %s  %d calls, %d steps%s%s" % (verdict, pathlib.Path(path).name, len(run.events), m.steps,
                                                 ("  - " + why) if why else "",
                                                 ("  [" + "; ".join(extra) + "]") if (extra and verbose) else "")
    return verdict, line


# --------------------------------------------------------------------------------------------- candidate object

def to_wsl(path):
    p = str(pathlib.Path(path).resolve())
    if re.match(r"^[A-Za-z]:", p):
        return "/mnt/" + p[0].lower() + p[2:].replace("\\", "/")
    return p


def compile_c(src, cc_dir, cflags):
    """Compiles src like tools/check_one.sh (staged in /tmp, include/ on the path) and returns the .o path."""
    out = pathlib.Path(tempfile.mkdtemp(prefix="fncheck_")) / (pathlib.Path(src).stem + ".o")
    srcdir = pathlib.Path(src).resolve().parent
    script = (
        'set -e; S="$(mktemp -d)"; trap \'rm -rf "$S"\' EXIT; CC="{cc}"; CC="${{CC/#\\~/$HOME}}"; '
        'cp -r "{root}/include" "$S/include"; ls "{dir}"/*.h >/dev/null 2>&1 && cp "{dir}"/*.h "$S/"; '
        'cp "{src}" "$S/"; lib="$(ls -d "$CC"/lib/gcc-lib/ee/*/ | head -1)"; cd "$S"; '
        '"$CC/bin/ee-gcc" -B"$lib" -B"$CC/ee/bin/" {flags} -I"$S/include" -I"$S/include/libc" -I. '
        '-c -o "$S/out.o" "$S/{name}"; cp "$S/out.o" "{out}"'
    ).format(cc=cc_dir, root=to_wsl(ROOT) if os.name == "nt" else ROOT, dir=to_wsl(srcdir) if os.name == "nt" else srcdir,
             src=to_wsl(src) if os.name == "nt" else pathlib.Path(src).resolve(), flags=cflags,
             name=pathlib.Path(src).name, out=to_wsl(out) if os.name == "nt" else out)
    cmd = ["wsl", "-e", "bash", "-c", script] if os.name == "nt" else ["bash", "-c", script]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0 or not out.exists():
        sys.exit("compile failed:\n" + r.stdout + r.stderr)
    return out


def load_object(path, fn_name):
    d = pathlib.Path(path).read_bytes()
    shoff, = struct.unpack_from("<I", d, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", d, 0x2E)
    secs = []
    for k in range(shnum):
        secs.append(struct.unpack_from("<10I", d, shoff + k * shentsize))
    shstr = secs[shstrndx]

    def sname(off, strsec):
        base = strsec[4] + off
        return d[base:d.index(b"\0", base)].decode()

    names = [sname(s[0], shstr) for s in secs]
    base = {}
    text = bytearray()
    data = bytearray()
    for k, s in enumerate(secs):
        nm, typ, flags, size, align = names[k], s[1], s[2], s[5], max(1, s[8])
        if not (flags & 2) or size == 0:
            continue
        content = bytes(size) if typ == 8 else d[s[4]:s[4] + size]
        if flags & 4:  # executable
            while len(text) % align:
                text.append(0)
            base[k] = CODE_BASE + len(text)
            text += content
        else:
            while len(data) % max(align, 16):
                data.append(0)
            base[k] = DATA_BASE + len(data)
            data += content
    symtab = next(k for k, s in enumerate(secs) if s[1] == 2)
    st = secs[symtab]
    strsec = secs[st[6]]
    syms = []
    for off in range(st[4], st[4] + st[5], 16):
        nmo, value, size, info, other, shndx = struct.unpack_from("<IIIBBH", d, off)
        syms.append((sname(nmo, strsec) if nmo else "", value, size, info, shndx))
    alias = {}
    resolved = []
    entry = None
    for name, value, size, info, shndx in syms:
        bind, typ = info >> 4, info & 15
        game = symbols.address_of(name) if name and bind != 0 else None
        if shndx == 0:
            addr = game if game is not None else None
        elif shndx == 0xFFF1:
            addr = value
        elif shndx == 0xFFF2:
            if game is None:
                raise SystemExit("common symbol %s has no game address" % name)
            addr = game
        elif shndx in base:
            addr = base[shndx] + value
            if game is not None and secs[shndx][2] & 4:
                alias[addr] = game
            elif game is not None:
                addr = game  # a definition of a game variable: use the game's copy
        else:
            addr = None
        if name == fn_name and shndx in base:
            entry = base[shndx] + value
        resolved.append((name, addr))
    if entry is None:
        raise SystemExit("%s is not defined in %s" % (fn_name, path))
    for k, s in enumerate(secs):
        if s[1] not in (9, 4):
            continue
        target = s[7]
        if target not in base:
            continue
        buf, bufbase = (text, CODE_BASE) if base[target] >= CODE_BASE and base[target] < DATA_BASE else (data, DATA_BASE)
        tbase = base[target] - bufbase
        rels = []
        step = 8 if s[1] == 9 else 12
        for off in range(s[4], s[4] + s[5], step):
            r_off, r_info = struct.unpack_from("<II", d, off)
            addend = struct.unpack_from("<i", d, off + 8)[0] if step == 12 else None
            rels.append((r_off, r_info >> 8, r_info & 0xFF, addend))
        for idx, (r_off, symi, typ, addend) in enumerate(rels):
            name, S = resolved[symi]
            if S is None:
                raise SystemExit("unresolved symbol %r (no address in config/symbol_addrs.txt)" % name)
            pos = tbase + r_off
            word, = struct.unpack_from("<I", buf, pos)
            if typ == 2:  # R_MIPS_32
                new = (S + (word if addend is None else addend)) & M32
            elif typ == 4:  # R_MIPS_26
                a = (word & 0x3FFFFFF) << 2 if addend is None else addend
                new = (word & 0xFC000000) | (((S + a) >> 2) & 0x3FFFFFF)
            elif typ == 5:  # R_MIPS_HI16
                if addend is None:
                    lo = next((r for r in rels[idx + 1:] if r[2] == 6 and r[1] == symi), None)
                    if lo is None:
                        raise SystemExit("HI16 without LO16")
                    low, = struct.unpack_from("<I", buf, tbase + lo[0])
                    a = ((word & 0xFFFF) << 16) + r5900.sx16(low)
                else:
                    a = addend
                new = (word & 0xFFFF0000) | ((((S + a) + 0x8000) >> 16) & 0xFFFF)
            elif typ == 6:  # R_MIPS_LO16
                a = r5900.sx16(word) if addend is None else addend
                new = (word & 0xFFFF0000) | ((S + a) & 0xFFFF)
            else:
                raise SystemExit("relocation type %d not supported" % typ)
            struct.pack_into("<I", buf, pos, new)
    return {"text": bytes(text), "data": data, "entry": entry, "alias": alias}


def return_kind(src, fn_name):
    s = re.sub(r"/\*.*?\*/", " ", pathlib.Path(src).read_text(encoding="utf-8", errors="replace"), flags=re.S)
    s = re.sub(r"//[^\n]*", " ", s)
    m = re.search(r"([A-Za-z_][\w\s\*]*?)\b" + re.escape(fn_name) + r"\s*\([^;{]*\)\s*\{", s)
    if not m:
        return "int"
    words = m.group(1).replace("*", " * ").split()
    words = [w for w in words if w not in ("static", "inline", "extern", "const", "volatile")]
    if "*" in words:
        return "int"
    if words[-1:] == ["void"]:
        return "void"
    if words[-1:] in (["float"], ["double"]):
        return "float"
    if any(w in ("u_long128", "long128", "__int128") for w in words):
        return "int128"
    return "int"


# ------------------------------------------------------------------------------------------------------------ main

def parse_fn(text):
    a = symbols.address_of(text)
    if a is None:
        a = int(text, 16)
    return a


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("mode", choices=["retail", "candidate"])
    ap.add_argument("source", nargs="?")
    ap.add_argument("--captures", required=True)
    ap.add_argument("--fn", action="append", default=[])
    ap.add_argument("--cc-dir", default="~/ee-toolchains/x040921")
    ap.add_argument("--cflags", default="-Os -G0")
    ap.add_argument("--obj")
    ap.add_argument("-v", "--verbose", action="store_true")
    args = ap.parse_args()
    store = capture.Store(args.captures)
    elf = Elf(baserom_path())
    results = []
    if args.mode == "retail":
        fns = [parse_fn(f) for f in args.fn] or [None]
        files = [p for f in fns for p in store.captures(f)]
        for p in files:
            v, line = check_capture(store, p, "A", elf, verbose=args.verbose)
            results.append(v)
            print(line)
    else:
        if not args.fn or (not args.source and not args.obj):
            ap.error("candidate needs FILE.c (or --obj) and --fn NAME")
        name = args.fn[0]
        obj = args.obj or compile_c(args.source, args.cc_dir, args.cflags)
        cand = load_object(obj, name)
        cand["ret_kind"] = return_kind(args.source, name) if args.source else "int"
        addr = symbols.address_of(name)
        files = store.captures(addr)
        if not files:
            sys.exit("no captures of %s (%08X) in %s" % (name, addr, args.captures))
        for p in files:
            v, line = check_capture(store, p, "B", elf, cand, verbose=args.verbose)
            results.append(v)
            print(line)
    n = len(results)
    print("%d captures: %d PASS, %d FAIL, %d INCONCLUSIVE" % (n, results.count("PASS"), results.count("FAIL"),
                                                            results.count("INCONCLUSIVE")))
    sys.exit(0 if n and results.count("PASS") == n else 1)


def baserom_path():
    cfg = (ROOT / "config" / "SCUS_975.01.yaml").read_text(encoding="utf-8")
    m = re.search(r"^\s*target_path:\s*(\S+)", cfg, re.M)
    return ROOT / (m.group(1) if m else "baserom/SCUS_975.01")


if __name__ == "__main__":
    main()
