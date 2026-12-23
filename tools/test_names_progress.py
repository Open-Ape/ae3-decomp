"""Tests of names_progress.py with made-up numbers: python3 tools/test_names_progress.py"""
import json
import pathlib
import sys
import unittest
import xml.etree.ElementTree as xml

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
import names_progress as progress  # noqa: E402

FILES = "first\tarea\tinline_first\n00100380\tsystem\t00441F40\n00110000\tmgs\t\n00120000\tgadgets\t00500000\n"


class NamesProgressTest(unittest.TestCase):
    def test_groups(self):
        functions = [0x100000, 0x100380, 0x110000, 0x110010, 0x11FFF0, 0x120000, 0x3A6CF0, 0x441F40, 0x500000, 0x619D70]
        rows = progress.count(functions, {0x100000, 0x110010, 0x500000}, progress.areas(FILES))
        self.assertEqual(rows, [(None, 3, 10), ("The game's own code", 2, 7), ("Libraries", 1, 3),
                                ("Mesal Gear Solid", 1, 3), ("Gadgets", 1, 2), ("System", 0, 2)])
        self.assertEqual(len(progress.count(functions, set())), 3)

    def test_percent(self):
        self.assertEqual([progress.percent(*x) for x in [(0, 9), (1, 9999), (1, 8), (9998, 9999), (9, 9)]],
                         ["0.0 %", "0.1 %", "12.5 %", "99.9 %", "100.0 %"])

    def test_pictures_and_badge(self):
        rows = [(None, 5, 40), ("The game's own code", 0, 30), ("Libraries", 5, 10), ("A <strange> name", 3, 3)]
        for mode in progress.COLOURS:
            root = xml.fromstring(progress.picture(rows, mode))
            texts = [t.text for t in root.iter("{http://www.w3.org/2000/svg}text")]
            for wanted in ("12.5 %", "5 of 40", "Libraries", "0.0 %", "100.0 %", "A <strange> name"):
                self.assertIn(wanted, texts)
        self.assertEqual(json.loads(progress.badge(rows))["message"], "12.5 %")


if __name__ == "__main__":
    unittest.main()
