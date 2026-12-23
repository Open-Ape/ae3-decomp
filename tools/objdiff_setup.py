"""Prepares objdiff (github.com/encounter/objdiff) for this project: per-unit target objects and objdiff.json.

usage (Linux / WSL, after tools/build.sh): python3 tools/objdiff_setup.py [--report]

--report writes a version-specific project for upload. Only functions verified by the build have a base in
this project. The interactive project still compares partial matches, including unresolved relocations.
--check-report FILE checks the generated report against the build before upload.

objdiff compares a "target" object (the retail code) with a "base" object (our compiled source), function by function,
and its reports feed progress trackers such as ByteMatch and decomp.dev. For every source file under src/ this writes:
  build/objdiff/target/<unit>.s and .o   the retail assembly (from asm/) of the functions the file defines
  base: build/obj/<file>.o               the object tools/build.sh compiled
Functions without a matching source are grouped per asm/ file into target-only units ("nonmatching/<file>"), so a
report covers the whole executable. Needs mips-linux-gnu-as; run tools/build.sh first so the base objects exist.
The assembler runs on every CPU core, and a target file whose text has not changed since the last run keeps its
object, so after the first run only the files touched by new matches are assembled again.
"""
import argparse
import concurrent.futures
import hashlib
import json
import os
import pathlib
import re
import subprocess
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import progress  # noqa: E402
from check_repo import is_skipped  # noqa: E402
from symbols import ASM_DIR, BASEROM, BUILD_DIR, GLABEL, INSN, VERSION, address_of, object_name  # noqa: E402
from version_map import sections  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parent.parent
OUT = BUILD_DIR / "objdiff"
HEADER = '.include "include/macro.inc"\n.set noat\n.set noreorder\n.section .text\n'
LOCAL_BRANCH = re.compile(r"\.L(?:[A-Z]+_)?([0-9A-F]{8})\s*$")  # .L00103820, or .LJP_00103820
DATA_REF = re.compile(r"%(?:hi|lo)\(D_(?:[A-Z]+_)?([0-9A-F]+)\)")


def asm_functions():
    """Use the same boundaries as the checker, including switch blocks after an early endlabel."""
    sizes = progress.functions()
    image = sections(BASEROM.read_bytes())
    first = image[".text"][3]
    limit = image[".bss"][3] + image[".bss"][5]
    funcs = {}
    for path in sorted(ASM_DIR.glob("*.s")):
        current = None
        for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
            m = GLABEL.match(line)
            if m:
                current = m.group(1)
                start = address_of(current)
                if start not in sizes:
                    sys.exit(f"{current}: no function size for {VERSION}, check the split")
                end = start + sizes[start]
                lines = [f"glabel {current}"]
                continue
            if not current or line.startswith(("endlabel", "nonmatching ", ".align ")):
                continue
            insn = INSN.match(line)
            if insn:
                # A branch to a local label outside this function keeps its original displacement. Likewise
                # constants outside the executable (masks, hardware addresses) are not linker references.
                branch = LOCAL_BRANCH.search(line)
                data = DATA_REF.search(line)
                if ((branch and not start <= int(branch[1], 16) < end) or
                        (data and not first <= int(data[1], 16) < limit)):
                    word = int.from_bytes(bytes.fromhex(line.split()[3]), "little")
                    line = f"    .word 0x{word:08X}"
            lines.append(line)
            if insn and int(insn[1], 16) + 4 == end:
                lines.append(f"endlabel {current}")
                funcs[current] = (path.stem, "\n".join(lines) + "\n")
                current = None
    if not funcs or len(funcs) != len(sizes):
        sys.exit(f"{VERSION}: incomplete split ({len(funcs)} functions, expected {len(sizes)}), rerun splat")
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
    """Keep weak functions and their section names. objdiff pairs symbols within matching sections."""
    out = subprocess.run(["mips-linux-gnu-objdump", "-t", str(obj)], capture_output=True, text=True, check=True).stdout
    functions = []
    for line in out.splitlines():
        fields = line.split()
        if len(fields) == 6 and fields[2] == "F":
            offset, _, _, section, _, name = fields
            if section == ".text" or section.startswith((".text.", ".gnu.linkonce.t.")):
                functions.append((section, int(offset, 16), name))
    return [(name, section) for section, _, name in sorted(functions)]


def parallel(fn, items):
    """fn over items on every CPU core (the work is in child processes, so threads are enough)."""
    with concurrent.futures.ThreadPoolExecutor(max_workers=os.cpu_count() or 4) as pool:
        return list(pool.map(fn, items))


def stamp(path):
    st = path.stat()
    return [st.st_mtime_ns, st.st_size]


def cached_defined_functions(bases):
    """Reuse the symbol and section lists for objects that have not changed."""
    cache_file = OUT / "symbols_cache.json"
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


def write_and_assemble(jobs, target):
    """Writes each target .s and assembles it. A file whose text and assembler are unchanged since the last run keeps
    its object (the .s is only rewritten when its text changes, so its time stamp tells whether the .o is current).
    Returns {path of the .s: assembled OK}."""
    key = hashlib.sha256((ROOT / "include" / "macro.inc").read_bytes() + " ".join(AS_FLAGS).encode()).hexdigest()
    key_file = target / ".assembler"
    same_assembler = key_file.exists() and key_file.read_text().strip() == key
    for directory in {s.parent for s, _ in jobs}:
        directory.mkdir(parents=True, exist_ok=True)

    def prepare(job):
        s, text = job
        o = s.with_suffix(".o")
        unchanged = s.exists() and s.read_text(encoding="utf-8") == text
        if not unchanged:
            s.write_text(text, encoding="utf-8", newline="\n")
        if same_assembler and unchanged and o.exists() and o.stat().st_mtime_ns >= s.stat().st_mtime_ns:
            return None
        o.unlink(missing_ok=True)
        return assemble(s, o)

    results = parallel(prepare, jobs)
    key_file.parent.mkdir(parents=True, exist_ok=True)
    key_file.write_text(key + "\n")
    count = len(jobs) - results.count(None)
    print(f"{count} of {len(jobs)} target files assembled, the rest unchanged since the last run")
    return {s: ok is not False for (s, _), ok in zip(jobs, results)}


def check_report(path):
    """Require an exact match by address and size, not just the same headline percentages."""
    sizes = progress.functions()
    expected = progress.matched()
    report = json.loads(path.read_text(encoding="utf-8"))
    actual, done = {}, set()
    for unit in report.get("units", []):
        for func in unit.get("functions", []):
            addr = address_of(func["name"])
            if addr is None or addr in actual:
                sys.exit(f"{VERSION}: unknown or duplicate function {func['name']}")
            actual[addr] = int(func["size"])
            if func.get("fuzzy_match_percent") == 100:
                done.add(addr)
    if not expected or not sizes or actual != sizes or done != expected:
        wrong = [a for a in sizes.keys() | actual.keys() if sizes.get(a) != actual.get(a)]
        examples = ", ".join(f"0x{a:08X}" for a in sorted(set(wrong) | (done ^ expected))[:8])
        sys.exit(f"{VERSION}: invalid report, {len(wrong)} missing, extra or mis-sized functions, "
                 f"{len(expected - done)} missing matches, {len(done - expected)} unexpected matches ({examples})")
    totals = {"total_functions": len(sizes), "matched_functions": len(expected),
              "total_code": sum(sizes.values()), "matched_code": sum(sizes[a] for a in expected)}
    for key, value in totals.items():
        if int(report["measures"].get(key, 0)) != value:
            sys.exit(f"{VERSION}: report {key} disagrees with build ({value})")
    for kind in ("functions", "code"):
        percent = 100 * totals[f"matched_{kind}"] / totals[f"total_{kind}"]
        if not abs(report["measures"].get(f"matched_{kind}_percent", -1) - percent) < 0.0001:
            sys.exit(f"{VERSION}: wrong matched {kind} percentage, expected {percent:.2f}%")
    print(f"{VERSION}: verified {len(done)}/{len(sizes)} functions, "
          f"{totals['matched_code']}/{totals['total_code']} code bytes")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--report", action="store_true")
    mode.add_argument("--check-report", type=pathlib.Path)
    args = parser.parse_args()
    if args.check_report:
        return check_report(args.check_report)
    project = OUT if args.report else ROOT
    target = OUT / ("report-target" if args.report else "target")
    funcs = asm_functions()
    matched_file = BUILD_DIR / "matched.txt"
    verified = set(matched_file.read_text().split()) if matched_file.exists() else set()
    if args.report and not verified:
        sys.exit(f"{VERSION}: no verified functions, run tools/build.sh first")
    if args.report and any(p.stat().st_mtime_ns > matched_file.stat().st_mtime_ns for p in ASM_DIR.glob("*.s")):
        sys.exit(f"{VERSION}: split changed since the build, rerun tools/build.sh")
    matched = {address_of(n) for n in verified}
    by_addr = {address_of(n): n for n in funcs if address_of(n) is not None}
    if args.report and not matched <= by_addr.keys():
        sys.exit(f"{VERSION}: the split is missing verified functions, rerun splat and tools/build.sh")
    # only files git tracks, so a report describes the commit and not uncommitted work in the folder
    tracked = subprocess.run(["git", "ls-files", "src"], cwd=ROOT, capture_output=True, text=True, check=True).stdout
    sources = [(src, BUILD_DIR / "obj" / f"{object_name(src)}.o")
               for src in sorted(ROOT / f for f in tracked.splitlines()
                                 if f.endswith((".c", ".cpp", ".S")) and not is_skipped(f))]
    sources = [(src, base) for src, base in sources if base.exists()]
    defined = cached_defined_functions([base for _, base in sources])

    # A retail function goes to the first source file (in sorted order) that defines it and whose target assembles.
    # Plan with every target assembling, then plan again without any that failed, until nothing new fails.
    bad = set()
    while True:
        plan, covered = [], set()
        for src, base in sources:
            if src in bad:
                continue
            names, bodies = [], []
            for name, section in defined[base]:
                if args.report and name not in verified:
                    continue
                a = address_of(name)
                asm_name = by_addr.get(a) if a is not None else None
                if asm_name and asm_name not in covered and asm_name not in names:
                    names.append(asm_name)
                    body = re.sub(rf"\b{asm_name}\b", name, funcs[asm_name][1])
                    bodies.append(f'.section {section},"ax"\n' + body)
            if not names:
                continue
            covered.update(names)
            rel = src.relative_to(ROOT / "src").with_suffix("")
            s = target / f"{rel.as_posix()}.s"
            text = HEADER + "".join(bodies)
            plan.append((src, base, rel, s, text, names))
        ok = write_and_assemble([(s, text) for _, _, _, s, text, _ in plan], target)
        newly_bad = {src for src, _, _, s, _, _ in plan if not ok[s]}
        if not newly_bad:
            break
        bad |= newly_bad
    failed = len(bad)
    units = [{"name": rel.as_posix(), "target_path": s.with_suffix(".o").relative_to(project).as_posix(),
              "base_path": os.path.relpath(base, project),
              "metadata": {"complete": all(address_of(n) in matched or address_of(n) not in by_addr
                                           for n, _ in defined[base]),
                           "source_path": src.relative_to(ROOT).as_posix()}}
             for src, base, rel, s, _, names in plan]
    rest = {}
    for name, (stem, body) in funcs.items():
        if name not in covered:
            rest.setdefault(stem, []).append(body)
    jobs = [(target / "nonmatching" / f"{stem}.s", HEADER + "".join(bodies)) for stem, bodies in sorted(rest.items())]
    ok = write_and_assemble(jobs, target)
    for (s, _), stem in zip(jobs, sorted(rest)):
        if ok[s]:
            units.append({"name": f"nonmatching/{stem}", "target_path": s.with_suffix(".o").relative_to(project).as_posix(),
                          "metadata": {"complete": False}})
        else:
            failed += 1
    if args.report and (failed or not covered):
        sys.exit(f"{VERSION}: {failed} failed targets, {len(covered)} functions with source, refusing report")
    # Use one register naming convention for the o64 assembler and EABI compiler (e.g. t3 vs a7).
    config = {"$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json",
              "options": {"mips.abi": "o32"},
              "build_target": False, "build_base": False, "watch_patterns": ["*.c", "*.cpp", "*.S", "*.h"], "units": units}
    (project / "objdiff.json").write_text(json.dumps(config, indent=1) + "\n", encoding="utf-8", newline="\n")
    print(f"{len(units)} units ({sum(1 for u in units if 'base_path' in u)} with source), "
          f"{len(covered)} functions with source, {failed} target files failed to assemble; "
          f"wrote {(project / 'objdiff.json').relative_to(ROOT)}")


if __name__ == "__main__":
    main()
