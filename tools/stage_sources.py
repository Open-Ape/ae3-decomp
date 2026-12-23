"""Lists the source files of a build and stages the headers beside them. Called by tools/build.sh.

usage: python3 tools/stage_sources.py <source folder> <staging folder>

Writes <staging>/list, one source file per line in sorted order. Files named in a folder's build.skip are left out: other
files include them (expat's xmltok_impl.c). Fails if two sources would have the same object. A folder with its own headers is
staged as a whole in <staging>/d/<key>, with its .c and .def files, so that #include "local.h" and #include of a source
work; the key is the MD5 of the folder's name. The folders of src/game/ get such a place from tools/build.sh. Also writes <staging>/versioned: the included files with a version switch,
and those that include such a file. A source that includes one is compiled again for every version, like a source that has
a switch itself.
"""
import collections
import hashlib
import os
import pathlib
import shutil
import sys

from symbols import ROOT, object_name


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    source, staging = pathlib.Path(sys.argv[1]), pathlib.Path(sys.argv[2])
    files, headers = [], [p for p in (ROOT / "include").rglob("*") if p.is_file()]
    for folder, _, names in os.walk(source):
        folder = pathlib.Path(folder)
        skipped = set((folder / "build.skip").read_text(encoding="utf-8").split()) if "build.skip" in names else set()
        files += [folder / n for n in names if n.endswith((".c", ".cpp", ".S")) and n not in skipped]
        headers += [folder / n for n in names if n.endswith((".h", ".def", ".inc")) or n in skipped]
        if any(n.endswith(".h") for n in names):
            target = staging / "d" / hashlib.md5(str(folder).encode()).hexdigest()[:12]
            target.mkdir(parents=True)
            for name in names:
                if name.endswith((".h", ".c", ".def")):
                    shutil.copyfile(folder / name, target / name)
    objects = collections.Counter(object_name(f) for f in files)
    if twice := sorted(str(f) for f in files if objects[object_name(f)] > 1):
        sys.exit("two sources with the same name, their objects would overwrite each other:\n" + "\n".join(twice))
    (staging / "list").write_text("".join(f"{f}\n" for f in sorted(files)), encoding="utf-8")
    texts = collections.defaultdict(str)
    for h in headers:
        texts[h.name] += h.read_text(encoding="utf-8", errors="replace")
    versioned = {name for name, text in texts.items() if "VERSION_S" in text}
    while more := {name for name in texts.keys() - versioned if any(v in texts[name] for v in versioned)}:
        versioned |= more
    (staging / "versioned").write_text("".join(f"{n}\n" for n in sorted(versioned)), encoding="utf-8")


if __name__ == "__main__":
    main()
