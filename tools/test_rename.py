"""Tests of rename.py on a small made-up tree: python3 tools/test_rename.py"""
import pathlib
import sys
import tempfile
import unittest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import rename  # noqa: E402
import symbols  # noqa: E402

LIST = """func_00100000 = 0x00100000; // type:func size:0x10
known = 0x00100010; // type:func size:0x20 what it does
table = 0x00500000; // a table
"""


class RenameTest(unittest.TestCase):
    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.root = pathlib.Path(folder.name)
        self.put("config/symbol_addrs.txt", LIST)
        self.put("config/cpp_symbols.txt", "_ZN10C_00500010D1Ev = 0x00100010;\n")
        self.put("src/a/func_00100000.c", "/* func_00100000 */\nvoid func_00100000(void) { known(&D_00500020); }\n")
        self.put("src/a/build.skip", "func_00100000.c other.c\n")
        self.put("src/b/user.cpp", 'struct C_00500010 {}; struct C_00500010_State {};\n'
                                   'void func_00100000__two() __asm__("func_00100000");\nint x = D_00100000;\n')
        self.put("docs/game/files.md", "`func_00100000` starts.\n")
        self.save = symbols.function_sizes, symbols.named_addresses
        symbols.function_sizes = lambda: {0x100000: 0x10, 0x100010: 0x20, 0x100030: 0x8}
        symbols.named_addresses = lambda: {"known": 0x100010, "table": 0x500000}

    def tearDown(self):
        symbols.function_sizes, symbols.named_addresses = self.save

    def put(self, name, text):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(text.encode())

    def get(self, name):
        return (self.root / name).read_bytes().decode()

    def errors(self, *jobs):
        before = {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()}
        _, errors = rename.run(self.root, jobs, True)
        self.assertEqual(before, {p: p.read_bytes() for p in self.root.rglob("*") if p.is_file()})
        return " / ".join(errors)

    def test_everywhere(self):
        jobs = [("func_00100000", "Clock_start", "starts the clock"), ("C_00500010", "Clock", "tag in its constructor"),
                ("D_00500020", "Clock_default", "the first one"), ("known", "Clock_stop", "stops it")]
        self.assertEqual(rename.run(self.root, jobs, True), ("4 names, 5 files changed, 1 renamed", []))
        self.assertEqual(self.get("src/a/Clock_start.c"), "/* Clock_start */\nvoid Clock_start(void) { Clock_stop(&Clock_default); }\n")
        self.assertFalse((self.root / "src/a/func_00100000.c").exists())
        self.assertEqual(self.get("src/a/build.skip"), "Clock_start.c other.c\n")
        self.assertEqual(self.get("src/b/user.cpp"), 'struct Clock {}; struct Clock_State {};\n'
                                                     'void Clock_start__two() __asm__("Clock_start");\nint x = Clock_start;\n')
        self.assertEqual(self.get("docs/game/files.md"), "`Clock_start` starts.\n")
        self.assertEqual(self.get("config/cpp_symbols.txt"), "_ZN5ClockD1Ev = 0x00100010;\n")
        self.assertEqual(self.get("config/symbol_addrs.txt"),
                         "Clock_start = 0x00100000; // type:func size:0x10 starts the clock\n"
                         "Clock_stop = 0x00100010; // type:func size:0x20 stops it\n"
                         "table = 0x00500000; // a table\n"
                         "Clock_default = 0x00500020; // the first one\n")

    def test_nothing_is_written_when_a_name_is_taken(self):
        self.assertIn("is the name of 0x00100010", self.errors(("func_00100000", "known", "r")))
        self.assertIn("given twice", self.errors(("func_00100000", "a", "r"), ("known", "a", "r")))
        self.assertIn("x is taken", self.errors(("func_00100000", "x", "r")))
        self.assertIn("not a name", self.errors(("func_00100000", "a b", "r")))
        self.assertIn("is known in config", self.errors(("func_00100010", "a", "r")))

    def test_reasons_that_the_splitter_cannot_read(self):
        self.assertIn("without colon", self.errors(("func_00100000", "a", "r: s")))
        self.assertIn("without colon", self.errors(("func_00100000", "a", "")))
        self.assertIn("not found", self.errors(("C_00500099", "a", "")))

    def test_mangled(self):
        r = rename.Renaming([("func_00100000", "go", "r"), ("C_00500010", "Clock", "")])
        self.assertEqual(r.word("_ZGVZ13func_00100000E6object"), "_ZGVZ2goE6object")
        self.assertEqual(r.word("_ZN3abc10C_00500010C2EPKc"), "_ZN3abc5ClockC2EPKc")
        self.assertEqual(r.word("_ZN3abc10C_00500011C2EPKc"), "_ZN3abc10C_00500011C2EPKc")


if __name__ == "__main__":
    unittest.main()
