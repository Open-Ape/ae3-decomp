"""Compares every object of a build with the retail executable and writes the list of matched functions.

usage: python3 tools/compare_all.py <list of source files, one per line> <folder with the compiler output>

Called by tools/build.sh after compiling (VERSION selects the game version). Reads build/obj/<name>.o (another version:
build/<version>/obj; the name: object_name in tools/symbols.py), prints one report per source file in the order of the list, and writes the names of the functions
that match completely, with no unresolved field, to build/matched.txt (build/<version>/matched.txt). A file whose
compilation failed has a <name>.fail beside its compiler output <name>.log.

Fails if a file did not compile, if a function or a named table differs, if two source files define a func_XXXXXXXX of the
same name, or if an assembly source (.S) defines a function that is not in config/original_asm.txt. The rules of the
comparison are in tools/compare_obj.py.
"""
import multiprocessing
import os
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import compare_obj  # noqa: E402
from symbols import (BASEROM, BUILD_DIR, ROOT, address_of, function_sizes, located_only, object_name,  # noqa: E402
                     original_asm)

RETAIL = None


def prepare():
    global RETAIL
    RETAIL = compare_obj.Retail(BASEROM)


def one(name):
    path = BUILD_DIR / "obj" / f"{name}.o"
    if not path.exists():
        return None
    report = compare_obj.compare(path, RETAIL)
    return report.lines, report.matched, len(report.skipped), report.compared, report.ok


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    sources = [pathlib.Path(line) for line in pathlib.Path(sys.argv[1]).read_text(encoding="utf-8").splitlines() if line]
    logs = pathlib.Path(sys.argv[2])
    function_sizes()  # read the split once; the processes started below share it
    located_only()
    failed = {name for name in map(object_name, sources) if (logs / f"{name}.fail").exists()}
    names = [name for name in map(object_name, sources) if name not in failed]
    with multiprocessing.Pool(int(os.environ.get("JOBS") or os.cpu_count() or 4), prepare) as pool:
        reports = dict(zip(names, pool.imap(one, names, chunksize=50)))
    ok, matched, twice, places, skipped, empty = not failed, [], {}, {}, 0, 0
    for source in sources:
        log = logs / f"{object_name(source)}.log"
        if log.exists():
            print(log.read_text(encoding="utf-8", errors="replace"), end="")
        shown = source.relative_to(ROOT) if source.is_relative_to(ROOT) else source
        report = reports.get(object_name(source))
        if report is None:
            print(f"compile failed: {shown}")
            ok = False
            continue
        lines, names_ok, not_compared, compared, good = report
        print("\n".join(lines))
        ok &= good
        skipped += not_compared
        empty += not compared
        for name in names_ok:
            matched.append(name)
            twice.setdefault(name, set()).add(str(shown))
            places.setdefault(address_of(name), set()).add(str(shown))
    # An assembly source (.S) is only for functions that were assembly in the original (config/original_asm.txt).
    assembly = original_asm()
    for source in sources:
        if source.suffix == ".S":
            shown = source.relative_to(ROOT) if source.is_relative_to(ROOT) else source
            for name in reports.get(object_name(source), ([], []))[1]:
                if address_of(name) not in assembly:
                    print(f"{name} in {shown} is not in config/original_asm.txt: compiled code needs a C or C++ source")
                    ok = False
    for name, files in sorted(twice.items()):
        if len(files) > 1 and name.startswith("func_"):
            print(f"{name} is defined by more than one source file: {', '.join(sorted(files))}")
            ok = False
    (BUILD_DIR / "matched.txt").write_text("".join(f"{name}\n" for name in matched), encoding="utf-8", newline="\n")
    print(f"{len(names)} file(s) compiled; {'all functions match' if ok else 'some functions differ or failed'}")
    if skipped or empty:
        print(f"not compared: {skipped} function(s) without a known address; {empty} file(s) with nothing to compare")
    second = sum(len(files) > 1 for files in places.values())
    if second:
        print(f"{second} function(s) also have a second source under another name or in a library template")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
