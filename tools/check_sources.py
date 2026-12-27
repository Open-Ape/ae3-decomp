"""Compiles source files and compares them with retail in all versions of the game at once.

usage: python3 tools/check_sources.py [--versions V,...] [--jobs N] [--verbose] [--joined] FILE ...      (Linux / WSL)
       git diff --name-only | python3 tools/check_sources.py -              the list on standard input

The same check as tools/check_one.sh, made for many files: the headers are staged once and the executables are read once, so
a file takes a fraction of a second. A header in the list stands for all sources that include it. Prints the files that do
not match, with what differs (--verbose: all files), and one line for each version at the end. Exit code 0 only if every
file matches in every version.

A source is compiled with the options of its folder (build.flags). --joined takes the options with which the game was built
instead, those of all files under src/game/: so one sees whether a small file is ready to become a part of one.

Other tools use the class Checker: it can also check a text that is not in the repository yet.
"""
import argparse
import collections
import concurrent.futures
import json
import os
import pathlib
import re
import shutil
import subprocess
import sys
import tempfile
import threading

ROOT = pathlib.Path(__file__).resolve().parent.parent
VERSIONS = ("SCUS_975.01", "SCES_536.42", "SCPS_150.96")
INCLUDE = re.compile(r'^[ \t]*#[ \t]*include[ \t]*["<]([^">]+)[">]', re.M)
SOURCES = (".c", ".cpp", ".S")
JOINED = ("-Os", "-G0", "-mno-check-zero-division", "-mvu0-use-vf1-vf31", "-fno-exceptions", "-fno-rtti")


def before_parameters(name):
    """_ZN5TimerC1Eif without the types of the parameters: _ZN5TimerC1E. The name itself if it is a template."""
    m = re.match(r"_ZN?K?", name)
    at, parts = m.end(), 0
    while at < len(name) and name[at].isdigit():
        digits = re.match(r"\d+", name[at:]).group()
        at += len(digits) + int(digits)
        parts += 1
    m = re.match(r"(?:[CD]\d)?E", name[at:])
    return name[:at + m.end()] if m and "N" in name[:4] else name[:at] if parts == 1 and name[at:at + 1] != "I" else name


def lost_names(report, known):
    """Functions that are not compared although the game has them: a type in the parameters of a C++ function got another
    name, so its encoded name is another one than in config/cpp_symbols*.txt. The list has to follow."""
    result = []
    for name in report.skipped:
        if re.match(r"_Z\w*func_[0-9A-F]{8}", name) and not re.search(r"[A-Za-z]\w*\d+func_", name[2:]):
            result.append(f"{name}: is not compared, extern \"C\" is missing: DIFFERS (name)")
        for other in known.get(before_parameters(name), set()) - {name} - set(report.matched) if name.startswith("_Z") else ():
            result.append(f"{name}: is not compared, config/ has it as {other}: DIFFERS (name)")
    return result


def compare_worker():
    """Runs in a process of its own for each version (symbols.py reads VERSION once): object paths in, reports out."""
    sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
    import compare_obj
    from symbols import named_addresses
    compare_obj.named_addresses = named_addresses
    retail = compare_obj.Retail(compare_obj.BASEROM)
    known = collections.defaultdict(set)        # what an encoded name says before its parameters: the full names in config/
    for name in compare_obj.named_addresses():
        if name.startswith("_Z"):
            known[before_parameters(name)].add(name)
    for line in sys.stdin:
        try:
            report = compare_obj.compare(pathlib.Path(json.loads(line)), retail)
            lost = lost_names(report, known)
            answer = [report.ok and not lost, report.lines + lost]
        except Exception as error:  # a broken object must not end the worker
            answer = [False, [f"comparison failed: {error!r}"]]
        print(json.dumps(answer), flush=True)


class Checker:
    """Checks sources against retail. Keeps a temporary folder with the headers; use it in a `with` statement."""

    def __init__(self, versions=VERSIONS, jobs=None, root=ROOT, joined=False):
        self.joined = joined
        self.root, self.versions = root, tuple(v for v in versions if (root / "baserom" / v).exists())
        self.jobs = jobs or int(os.environ.get("JOBS") or max(1, (os.cpu_count() or 4) // 3))
        self.toolchain = pathlib.Path(os.environ.get("EE_GCC_DIR") or pathlib.Path.home() / "ee-toolchains" / "x040921")
        if not (self.toolchain / "bin" / "ee-gcc").exists():
            sys.exit(f"compiler not found: {self.toolchain} (set EE_GCC_DIR)")
        self.stage = pathlib.Path(tempfile.mkdtemp(prefix="check_sources_"))
        shutil.copytree(root / "include", self.stage / "include")
        self.workers, self.locks = {}, {v: threading.Lock() for v in self.versions}
        self.pool = concurrent.futures.ThreadPoolExecutor(self.jobs)
        self.count, self.count_lock, self.settings = 0, threading.Lock(), {}

    def __enter__(self):
        return self

    def __exit__(self, *_):
        self.pool.shutdown(cancel_futures=True)
        for worker in self.workers.values():
            worker.stdin.close()
            worker.wait()
        shutil.rmtree(self.stage, ignore_errors=True)

    def set_header(self, relative, text):
        """Uses this text for include/<relative> from now on; None takes the file of the repository again."""
        target = self.stage / "include" / relative
        source = self.root / "include" / relative
        if text is None:
            if source.exists():
                shutil.copyfile(source, target)
            else:
                target.unlink(missing_ok=True)
            return
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(text, encoding="utf-8")

    def folder_settings(self, folder):
        """(compiler, options, folder of the assembler, ...) of a source folder, as in tools/build.sh."""
        with self.count_lock:
            if folder not in self.settings:
                def read(name, default):
                    path = folder / name
                    return path.read_text(encoding="utf-8").strip() if path.is_file() else default
                compiler = self.toolchain.parent / read("build.compiler", self.toolchain.name)
                assembler = self.toolchain.parent / read("build.assembler", compiler.name) / "ee" / "bin"
                library = sorted((compiler / "lib" / "gcc-lib" / "ee").glob("*/"))[0]
                flags = read("build.flags", os.environ.get("CFLAGS", "-Os -G0"))
                flags = flags.replace("{include}", str(self.stage / "include")).split()
                self.settings[folder] = compiler, flags, assembler, library, any(folder.glob("*.h"))
            return self.settings[folder]

    def compile(self, path, text, version, more=()):
        """(object file or None, messages of the compiler). text None: the file as it is; more: more options."""
        path = path if path.is_absolute() else self.root / path
        compiler, flags, assembler, library, whole = self.folder_settings(path.parent)
        if self.joined:
            flags = [f for f in JOINED if path.suffix == ".cpp" or f != "-fno-rtti"]
        with self.count_lock:
            self.count += 1
            work = self.stage / f"w{self.count}"
        work.mkdir()
        if whole:
            for name in path.parent.iterdir():
                if name.suffix in (".h", ".c", ".def"):
                    shutil.copyfile(name, work / name.name)
        source = work / path.name
        if text is None:
            shutil.copyfile(path, source)
        else:
            source.write_text(text, encoding="utf-8", errors="surrogateescape")
        define = [] if version == VERSIONS[0] else ["-DVERSION_" + version.replace(".", "")]
        output = () if "-fsyntax-only" in more else ("-c", "-o", f"{source}.o")
        if path.suffix == ".cpp":
            more = (*more, "-fmessage-length=0")        # each message on one line
        run = subprocess.run([compiler / "bin" / "ee-gcc", f"-B{library}/", f"-B{assembler}/", *flags, *define, *more,
                              f"-I{self.stage}/include", f"-I{self.stage}/include/libc", "-I.", *output,
                              source.name], cwd=work, capture_output=True, text=True, errors="replace")
        if not output:
            shutil.rmtree(work, ignore_errors=True)
        return (pathlib.Path(f"{source}.o") if run.returncode == 0 else None), run.stderr

    def messages(self, path, text, version):
        """Only what the compiler says about a text, without making an object."""
        _, messages = self.compile(path, text, version, ("-fsyntax-only",))
        return messages

    def compare(self, obj, version):
        """(whether everything matches, the lines of tools/compare_obj.py)."""
        with self.locks[version]:
            if version not in self.workers:
                self.workers[version] = subprocess.Popen(
                    [sys.executable, __file__, "--worker"], stdin=subprocess.PIPE, stdout=subprocess.PIPE, text=True,
                    env=dict(os.environ, VERSION=version))
            worker = self.workers[version]
            worker.stdin.write(json.dumps(str(obj)) + "\n")
            worker.stdin.flush()
            return tuple(json.loads(worker.stdout.readline()))

    def check(self, path, text=None, all_versions=False):
        """{version: (matches, lines)} of one source; stops at the first version that fails unless all_versions."""
        result = {}
        for version in self.versions:
            obj, messages = self.compile(pathlib.Path(path), text, version)
            if obj:
                result[version] = self.compare(obj, version)
                shutil.rmtree(obj.parent, ignore_errors=True)
            else:
                result[version] = (False, ["compile failed"] + messages.splitlines())
            if not result[version][0] and not all_versions:
                break
        return result

    def check_many(self, jobs, all_versions=False):
        """Yields (path, result of check) for each (path, text or None), in any order."""
        waiting = {self.pool.submit(self.check, path, text, all_versions): path for path, text in jobs}
        for done in concurrent.futures.as_completed(waiting):
            yield waiting[done], done.result()


def matches(result):
    return all(ok for ok, _ in result.values())


def users(header_names, root=ROOT):
    """All sources that include one of these headers (names as in the #include line), directly or through others."""
    includes = {}
    for base in ("include", "src"):
        for path in (root / base).rglob("*"):
            if path.suffix in SOURCES + (".h", ".inc", ".def"):
                includes[path] = set(INCLUDE.findall(path.read_text(encoding="utf-8", errors="replace")))
    wanted, found = set(header_names), set()
    while True:
        new = {p for p, names in includes.items() if p not in found and names & wanted}
        if not new:
            return sorted(p for p in found if p.suffix in SOURCES)
        found |= new
        for path in new:
            inside = path.is_relative_to(root / "include")
            wanted.add(path.relative_to(root / "include").as_posix() if inside else path.name)


def main():
    if sys.argv[1:] == ["--worker"]:
        return compare_worker()
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("files", nargs="+")
    parser.add_argument("--versions", default=",".join(VERSIONS))
    parser.add_argument("--jobs", type=int)
    parser.add_argument("--verbose", action="store_true")
    parser.add_argument("--joined", action="store_true", help="with the options of src/game/ instead of the folder's")
    args = parser.parse_args()
    names = sys.stdin.read().split() if args.files == ["-"] else args.files
    paths = {pathlib.Path(n).resolve() for n in names}
    headers = {p for p in paths if p.suffix in (".h", ".inc")}
    include = ROOT / "include"
    if headers:
        paths |= set(users({p.relative_to(include).as_posix() if p.is_relative_to(include) else p.name
                            for p in headers}))
    paths = sorted(p for p in paths - headers if p.suffix in SOURCES and p.exists())
    counts, bad = collections.Counter(), 0
    with Checker(args.versions.split(","), args.jobs, joined=args.joined) as checker:
        for path, result in checker.check_many([(p, None) for p in paths], all_versions=True):
            counts.update(v for v, (ok, _) in result.items() if ok)
            bad += not matches(result)
            for version, (ok, lines) in result.items():
                if args.verbose or not ok:
                    shown = path.relative_to(ROOT) if path.is_relative_to(ROOT) else path
                    print(f"{version}  {shown}: {'matches' if ok else 'DIFFERS'}")
                    print("".join(f"    {line}\n" for line in lines if args.verbose or "OK (matches)" not in line), end="")
        for version in checker.versions:
            print(f"{version}: {counts[version]} of {len(paths)} file(s) match")
    sys.exit(1 if bad else 0)


if __name__ == "__main__":
    main()
