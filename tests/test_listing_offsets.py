"""Offline VC9 listing checks for physical COFF function entries."""

from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
from test_reloc_listing import EXACT, FILE, SOURCE
from test_verify_relocs import CODE, DIR, FN, audit, dword, image, obj, vr


def proc(label, line, offset=0):
    return (f"{label} PROC\n; Line {line}\n  {offset:05x}\tb8 00 00 00 00\n"
            f"  {offset + 5:05x}\tc3\n{label} ENDP\n")


CALLER = proc("_caller", 2)
HELPER = "_helper PROC\n; Line 3\n  00010\tb8 00 10 40 00\n  00015\tc3\n_helper ENDP\n"
TWO_FUNCTIONS = SOURCE + "// FUNCTION: DRIVER 0x00401010 SIZE 6\nint alias() { return data; }\n"


def map_listing(coff, listing, source=SOURCE, *, progress=None):
    path = vr.ROOT / EXACT["file"]
    with patch.object(Path, "read_text", return_value=source):
        return vr.map_unit(path, coff, FILE + listing, {}, symbols={EXACT["file"]: progress or {}})


class ListingOffsets(unittest.TestCase):
    def test_swapped_coff_offsets_cannot_hide_failed_relocation(self):
        # Both bodies match the synthetic image, but only the first has a relocation.
        code = b"\xb8" + dword(CODE) + b"\xc3"
        section = (".text", (b"\xb8" + bytes(4) + b"\xc3").ljust(16, b"\xcc") + code, [(1, 2, DIR)])
        progress = {CODE: "_caller"}

        def mapped(caller, helper):
            coff = obj([section], [("_caller", caller, 1, 32, 2), ("_helper", helper, 1, 32, 3),
                                   ("_data", 0, 0, 0, 2)])
            return map_listing(coff, CALLER + HELPER, progress=progress)

        result = audit(image(code), mapped(0, 16))
        self.assertEqual([(s.owner, s.va, s.status) for s in result.sites],
                         [("_caller", CODE + 1, "failed")])
        with self.assertRaisesRegex(ValueError, r"_caller.*offset.*0x0.*0x10"):
            mapped(16, 0)

    def test_first_emitted_offset_can_precede_source_line(self):
        coff = obj([(".text", bytes(22), [])], [("_caller", 16, 1, 32, 2)])
        listing = ("_caller PROC\n; 00000 90\n\t00 00\n  00010\tB8 00 00 00 00\n"
                   "; Line 2\n  00015\tc3\n_caller ENDP\n")
        self.assertEqual(map_listing(coff, listing).functions, {coff.symbols[2]: (CODE, 6)})
        with self.assertRaisesRegex(ValueError, r"_caller.*offset.*0xa.*0x10"):
            map_listing(coff, listing.replace("00010", "0000A"))

    def test_no_emitted_byte_does_not_imply_offset_zero(self):
        coff = obj([(".text", bytes(22), [])], [("_caller", 16, 1, 32, 2)])
        listing = "_caller PROC\n; Line 2\n  00000\t$label:\n_caller ENDP\n"
        self.assertEqual(map_listing(coff, listing).functions, {coff.symbols[2]: (CODE, 6)})

    def test_aliases_share_one_annotation_but_not_two(self):
        coff = obj([(".text", bytes(6), [])], [FN, ("_alias", 0, 1, 32, 2)])
        alias = proc("_alias", 2)
        for listing in (alias, alias + CALLER):
            with self.subTest(listing=listing):
                unit = map_listing(coff, listing, progress={CODE: "_caller"})
                self.assertEqual(unit.functions, {coff.symbols[2]: (CODE, 6)})

        for first, second in (("_caller", "_alias"), ("_alias", "_caller")):
            listing = proc(first, 2) + proc(second, 5)
            for progress in ({}, {CODE: "_caller", CODE + 16: "_alias"}):
                with self.subTest(listing=listing, progress=progress), self.assertRaisesRegex(
                    ValueError, "repeated mapping"
                ):
                    map_listing(coff, listing, TWO_FUNCTIONS, progress=progress)

    def test_different_sections_or_offsets_are_distinct(self):
        for section, offset in ((2, 0), (1, 16)):
            with self.subTest(section=section, offset=offset):
                coff = obj([(".text", bytes(22), [])] * section, [FN, ("_alias", offset, section, 32, 2)])
                unit = map_listing(coff, CALLER + proc("_alias", 5, offset), TWO_FUNCTIONS)
                self.assertEqual(unit.functions, {coff.symbols[2]: (CODE, 6), coff.symbols[3]: (CODE + 16, 6)})


if __name__ == "__main__":
    unittest.main()
