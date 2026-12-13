"""Run with python tools/test_rank_blocks.py."""
import struct
import unittest

from rank_blocks import TEXT_OFFSET, TEXT_VRAM, rank, spans, token


def scan(groups, matched=(), cap=12):
    image = bytearray(TEXT_OFFSET)
    sizes = {}
    for group in groups:
        address = TEXT_VRAM + len(image) - TEXT_OFFSET
        sizes[address] = len(group) * 4
        image.extend(struct.pack(f"<{len(group)}I", *group))
    return rank(memoryview(image), sizes, set(matched), 12, 2, cap)


class WindowTests(unittest.TestCase):
    def test_preserve_calls_and_registers(self):
        self.assertNotEqual(token(0x0c000001), token(0x0c000002))
        self.assertNotEqual(token(0x24020001), token(0x24030001))
        self.assertEqual(token(0x24020001), token(0x24020002))

    def test_align_longest_repeated_example(self):
        a = TEXT_VRAM
        b = a + 24
        image = bytes(TEXT_OFFSET) + struct.pack("<9I", 1, 2, 9, 1, 2, 3, 1, 2, 3)
        self.assertEqual(list(spans(image, {a: 24, b: 12}, b, a, 2)), [(b, a + 12, 12)])

    def test_union_and_example(self):
        rows = scan([[1, 2], [1, 2, 3, 4], [1, 2, 3, 5]], [TEXT_VRAM])
        self.assertEqual(len(rows), 2)
        for row in rows:
            self.assertEqual(row[0], 12)
            self.assertEqual(row[5:], (TEXT_VRAM, 8))

    def test_repetition_and_cap(self):
        self.assertFalse(scan([[1, 1, 1, 1]]))
        self.assertEqual(len(scan([[1]*4]*2, cap=2)), 2)
        self.assertFalse(scan([[1]*4]*3, cap=2))

    def test_disjoint_and_no_boundary_crossing(self):
        rows = scan([[1, 2, 9, 3, 4], [1, 2, 8, 3, 4], [4, 1, 7]])
        self.assertEqual([r[0] for r in rows], [16, 16])


if __name__ == "__main__":
    unittest.main()
