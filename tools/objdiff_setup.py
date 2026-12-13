"""Prepares objdiff (github.com/encounter/objdiff) for this project: per-unit target objects and objdiff.json.

usage (Linux / WSL, after tools/build.sh): python3 tools/objdiff_setup.py

objdiff compares a "target" object (the retail code) with a "base" object (our compiled source), function by function,
and its reports feed progress trackers such as ByteMatch and decomp.dev. For every C/C++ file under src/ this writes:
  build/objdiff/target/<unit>.s and .o   the retail assembly (from asm/) of the functions the file defines
  base: build/obj/<file>.o               the object tools/build.sh compiled
Functions that have no source yet are grouped per asm/ file into target-only units ("nonmatching/<file>"), so a
report covers the whole executable. Needs mips-linux-gnu-as; run tools/build.sh first so the base objects exist.
The assembler runs on every CPU core, and a target file whose text has not changed since the last run keeps its
object, so after the first run only the files touched by new matches are assembled again.
"""
import concurrent.futures
import hashlib
import json
import os
import pathlib
import re
import subprocess
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from symbols import ASM_DIR, BUILD_DIR, address_of  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parent.parent
OUT = BUILD_DIR / "objdiff"
GLABEL = re.compile(r"^glabel ([A-Za-z_]\w*)\s*$")
HEADER = '.include "include/macro.inc"\n.set noat\n.set noreorder\n.section .text\n'


def asm_functions():
    """{name: (asm file stem, body)} for every glabel function in asm/*.s."""
    funcs = {}
    for path in sorted(ASM_DIR.glob("*.s")):
        current, lines = None, []
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = GLABEL.match(line)
            if m:
                current, lines = m.group(1), []
            if current:
                lines.append(line)
                if line.startswith("endlabel"):
                    funcs[current] = (path.stem, "\n".join(lines) + "\n")
                    current = None
    return funcs


AS_FLAGS = ["-march=r5900", "-mabi=o64", "-EL", "-G0", "-no-pad-sections"]


def assemble(src, obj):
    obj.parent.mkdir(parents=True, exist_ok=True)
    ok = subprocess.run(["mips-linux-gnu-as", *AS_FLAGS, "-I", str(ROOT),
                         "-o", str(obj), str(src)], capture_output=True, text=True).returncode == 0
    if not ok and obj.exists():
        obj.unlink()  # never keep a partial object: the next run would take it as current
    return ok


def defined_functions(obj):
    """Names of the functions an object file defines (its .text symbols), in address order."""
    out = subprocess.run(["mips-linux-gnu-nm", "--defined-only", "-n", str(obj)], capture_output=True, text=True).stdout
    return [l.split()[2] for l in out.splitlines() if len(l.split()) == 3 and l.split()[1] in "Tt"]


def parallel(fn, items):
    """fn over items on every CPU core (the work is in child processes, so threads are enough)."""
    with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as pool:
        return list(pool.map(fn, items))


def stamp(path):
    st = path.stat()
    return [st.st_mtime_ns, st.st_size]


def cached_defined_functions(bases):
    """defined_functions() of every base object, from build/objdiff/nm_cache.json for objects that have not changed."""
    cache_file = OUT / "nm_cache.json"
    try:
        cache = json.loads(cache_file.read_text(encoding="utf-8"))
    except (OSError, ValueError):
        cache = {}
    stamps = {str(b): stamp(b) for b in bases}
    stale = [b for b in bases if cache.get(str(b), {}).get("stamp") != stamps[str(b)]]
    for b, names in zip(stale, parallel(defined_functions, stale)):
        cache[str(b)] = {"stamp": stamps[str(b)], "names": names}
    OUT.mkdir(parents=True, exist_ok=True)
    cache_file.write_text(json.dumps({k: v for k, v in cache.items() if k in stamps}), encoding="utf-8")
    return {b: cache[str(b)]["names"] for b in bases}


def write_and_assemble(jobs):
    """Writes each target .s and assembles it. A file whose text and assembler are unchanged since the last run keeps
    its object (the .s is only rewritten when its text changes, so its time stamp tells whether the .o is current).
    Returns {path of the .s: assembled OK}."""
    key = hashlib.sha256((ROOT / "include" / "macro.inc").read_bytes() + " ".join(AS_FLAGS).encode()).hexdigest()
    key_file = OUT / "target" / ".assembler"
    same_assembler = key_file.exists() and key_file.read_text().strip() == key
    todo = []
    for s, text in jobs:
        s.parent.mkdir(parents=True, exist_ok=True)
        o = s.with_suffix(".o")
        unchanged = s.exists() and s.read_text(encoding="utf-8") == text
        if not unchanged:
            s.write_text(text, encoding="utf-8", newline="\n")
        if not (same_assembler and unchanged and o.exists() and o.stat().st_mtime_ns >= s.stat().st_mtime_ns):
            if o.exists():
                o.unlink()
            todo.append(s)
    results = dict(zip(todo, parallel(lambda s: assemble(s, s.with_suffix(".o")), todo)))
    key_file.parent.mkdir(parents=True, exist_ok=True)
    key_file.write_text(key + "\n")
    print(f"{len(todo)} of {len(jobs)} target files assembled, the rest unchanged since the last run")
    return {s: results.get(s, True) for s, _ in jobs}


def main():
    funcs = asm_functions()
    matched_file = BUILD_DIR / "matched.txt"
    matched = {address_of(n) for n in matched_file.read_text().split()} if matched_file.exists() else set()
    by_addr = {address_of(n): n for n in funcs if address_of(n) is not None}
    # only files git tracks, so a report describes the commit and not uncommitted work in the folder
    tracked = subprocess.run(["git", "ls-files", "src"], cwd=ROOT, capture_output=True, text=True, check=True).stdout
    sources = [(src, BUILD_DIR / "obj" / f"{src.stem}.o")
               for src in sorted(ROOT / f for f in tracked.splitlines() if f.endswith((".c", ".cpp")))]
    sources = [(src, base) for src, base in sources if base.exists()]
    defined = cached_defined_functions([base for _, base in sources])

    # A retail function goes to the first source file (in sorted order) that defines it and whose target assembles.
    # Plan with every target assembling, then plan again without any that failed, until nothing new fails.
    bad = set()
    while True:
        plan, covered, renamed = [], set(), {}
        for src, base in sources:
            if src in bad:
                continue
            names = []
            for name in defined[base]:
                a = address_of(name)
                asm_name = by_addr.get(a) if a is not None else None
                if asm_name and asm_name not in covered and asm_name not in names:
                    names.append(asm_name)
                    renamed[asm_name] = name  # objdiff pairs functions by name: give the retail copy ours (C++ names)
            if not names:
                continue
            covered.update(names)
            rel = src.relative_to(ROOT / "src").with_suffix("")
            s = OUT / "target" / f"{rel.as_posix()}.s"
            text = HEADER + "".join(re.sub(rf"\b{n}\b", renamed[n], funcs[n][1]) for n in names)
            plan.append((src, base, rel, s, text, names))
        ok = write_and_assemble([(s, text) for _, _, _, s, text, _ in plan])
        newly_bad = {src for src, _, _, s, _, _ in plan if not ok[s]}
        if not newly_bad:
            break
        bad |= newly_bad
    failed = len(bad)
    units = [{"name": rel.as_posix(), "target_path": s.with_suffix(".o").relative_to(ROOT).as_posix(),
              "base_path": base.relative_to(ROOT).as_posix(),
              "metadata": {"complete": all(address_of(n) in matched for n in names),
                           "source_path": src.relative_to(ROOT).as_posix()}}
             for src, base, rel, s, _, names in plan]
    rest = {}
    for name, (stem, body) in funcs.items():
        if name not in covered:
            rest.setdefault(stem, []).append(body)
    jobs = [(OUT / "target" / "nonmatching" / f"{stem}.s", HEADER + "".join(bodies)) for stem, bodies in sorted(rest.items())]
    ok = write_and_assemble(jobs)
    for (s, _), stem in zip(jobs, sorted(rest)):
        if ok[s]:
            units.append({"name": f"nonmatching/{stem}", "target_path": s.with_suffix(".o").relative_to(ROOT).as_posix(),
                          "metadata": {"complete": False}})
        else:
            failed += 1
    config = {"$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json",
              "build_target": False, "build_base": False, "watch_patterns": ["*.c", "*.cpp", "*.h"], "units": units}
    (ROOT / "objdiff.json").write_text(json.dumps(config, indent=1) + "\n", encoding="utf-8", newline="\n")
    print(f"{len(units)} units ({sum(1 for u in units if 'base_path' in u)} with source), "
          f"{len(covered)} functions with source, {failed} target files failed to assemble; wrote objdiff.json")


if __name__ == "__main__":
    main()
