"""Checks that nothing which must stay out of the public repository is tracked or staged.

usage: python3 tools/check_repo.py

Fails on: game files (the executable, disc images), generated disassembly or extracted data, compiler binaries,
binary files in general (images in docs/images/ excepted), files over 1 MB (the list of names: 4 MB), local paths or personal addresses in text
files, two sources whose objects would have the same name, assembly outside src/asm/ or with bytes written as data, and a
list of names that splat cannot read: two names for one address, or an encoded C++ name (those are in
config/cpp_symbols*.txt). Run it before every push (tools/prepush.sh does, together with the build).
"""
import pathlib
import re
import subprocess
import sys

from symbols import ENTRY, ROOT, object_name

FORBIDDEN_PATH = re.compile(r"^(asm/|assets/|build/|linker/|baserom/(?!README\.md$)|toolchain/(?!README\.md$))|"
                            r"(^|/)S[CL][UEP][SM]_\d{3}\.\d{2}$|\.(iso|bin|elf|o|a|exe|dll|s|S)$", re.I)
# Assembly sources: only here, and written in instructions (which functions may have one: tools/compare_all.py).
ASM_SOURCE = re.compile(r"^src/asm/\w+\.S$")
ASM_DATA = re.compile(r"\.(byte|[248]byte|word|long|int|dword|quad|octa|incbin|ascii|asciz|string)\b")
LOCAL_TEXT = re.compile(r"[A-Za-z]:[\\/](Users|Recomps)|/mnt/[a-z]/|/home/[a-z]+/|@(gmail|icloud|outlook|hotmail)\.",
                        re.I)
MAX_SIZE = 1 << 20
LIST_OF_NAMES = "config/symbol_addrs.txt"  # one line for each of the 27,163 functions: up to 4 MB


def is_skipped(rel):
    """True for a source its folder's build.skip lists (never compiled)."""
    skip = ROOT / pathlib.PurePosixPath(rel).parent / "build.skip"
    return skip.is_file() and pathlib.PurePosixPath(rel).name in skip.read_text(encoding="utf-8").split()


def main():
    files = subprocess.run(["git", "ls-files", "--cached"], cwd=ROOT, capture_output=True, text=True,
                           check=True).stdout.splitlines()
    problems = []
    for rel in files:
        path = ROOT / rel
        if FORBIDDEN_PATH.search(rel) and not ASM_SOURCE.match(rel):
            problems.append(f"{rel}: must not be committed (game file, generated output or binary)")
            continue
        if not path.exists():
            continue
        data = path.read_bytes()
        if len(data) > (4 * MAX_SIZE if rel == LIST_OF_NAMES else MAX_SIZE):
            problems.append(f"{rel}: larger than {4 if rel == LIST_OF_NAMES else 1} MB")
        if re.match(r"^docs/images/[\w.-]+\.(png|jpg|jpeg|gif|svg|webp)$", rel, re.I):
            continue  # the project's own images (logo): allowed, still subject to the size limit above
        if b"\0" in data[:8192]:
            problems.append(f"{rel}: binary file")
            continue
        for number, line in enumerate(data.decode("utf-8", "replace").splitlines(), 1):
            if LOCAL_TEXT.search(line):
                problems.append(f"{rel}:{number}: local path or personal address")
                break
            if ASM_SOURCE.match(rel) and ASM_DATA.search(line):
                problems.append(f"{rel}:{number}: data in an assembly source")
                break
    # tools/build.sh names an object after its source, so two sources with one name would share an object.
    seen = {}
    for rel in files:
        if rel.startswith("src/") and rel.endswith((".c", ".cpp", ".S")):
            name = object_name(rel)
            if name in seen and not is_skipped(rel) and not is_skipped(seen[name]):
                problems.append(f"{rel}: same file name as {seen[name]} (their objects would overwrite each other)")
            seen.setdefault(name, rel)
    names = {}
    for m in filter(None, map(ENTRY.match, (ROOT / LIST_OF_NAMES).read_text(encoding="utf-8").splitlines())):
        name, address = m[1], int(m[2], 16)
        if name.startswith("_Z"):
            problems.append(f"{LIST_OF_NAMES}: {name} belongs in config/cpp_symbols.txt, a plain name here")
        if names.setdefault(address, name) != name:
            problems.append(f"{LIST_OF_NAMES}: 0x{address:08X} is {names[address]} and {name}")
    for problem in problems:
        print(problem)
    print(f"{len(files)} tracked files checked: {'OK' if not problems else str(len(problems)) + ' problem(s)'}")
    sys.exit(1 if problems else 0)


if __name__ == "__main__":
    main()
