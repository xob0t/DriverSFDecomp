"""Synthetic /FAsc procedure ownership and exact progress path checks."""

from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
from test_reloc_listing import CALLER, EXACT, FILE, HELPER, SOURCE
from test_verify_relocs import CODE, FN, obj, vr


HEADER = "; File util.h\n"
SWAPPED = CALLER.replace("Line 2", "Line 3") + HELPER.replace("; 3", "; 2")


class ListingOwners(unittest.TestCase):
    def setUp(self):
        self.coff = obj([(".text", bytes(6), []), (".text", bytes(6), [])],
                        [FN, ("_helper", 0, 2, 32, 3)])

    def map(self, listing, *records, source=EXACT["file"]):
        root = Path(__file__).resolve().parent
        with (patch.object(vr, "ROOT", root),
              patch.object(vr, "progress_records", return_value=records),
              patch.object(Path, "read_text", return_value=SOURCE)):
            return vr.map_unit(root / source, self.coff, listing, {})

    def test_source_file_inside_proc_requires_source_line_even_after_header(self):
        caller = HEADER + "_caller PROC\n; File fixture.cpp\n; Line 2\n_caller ENDP\n"
        self.assertEqual(self.map(caller + HELPER).functions, {self.coff.symbols[2]: (CODE, 6)})
        with self.assertRaisesRegex(ValueError, "missing PROC or source marker.*_caller"):
            self.map(caller.replace("; Line 2\n", "") + HELPER)

    def test_switching_back_to_header_does_not_restore_exemption(self):
        caller = HEADER + "_caller PROC\n; Line 2\n" + FILE + HEADER + "; Line 3\n_caller ENDP\n"
        with self.assertRaisesRegex(ValueError, "missing PROC or source marker.*_caller"):
            self.map(caller + FILE + HELPER)

    def test_header_only_proc_does_not_need_progress_or_compete_for_source_line(self):
        header = HEADER + HELPER.replace("; 3", "; 2")
        for listing in (header + FILE + CALLER, FILE + CALLER + header):
            with self.subTest(listing=listing):
                self.assertEqual(self.map(listing).functions, {self.coff.symbols[2]: (CODE, 6)})

    def test_equivalent_progress_paths_enforce_exact_symbol(self):
        for file in (EXACT["file"], r"decomp\src\fixture.cpp", "decomp/src/FIXTURE.cpp",
                     "./decomp/src/fixture.cpp", r"DECOMP\src\sub\..\fixture.cpp"):
            with self.subTest(file=file), self.assertRaisesRegex(ValueError, "progress symbol _caller"):
                self.map(FILE + SWAPPED, dict(EXACT, file=file))

    def test_lookup_normalizes_source_without_changing_reported_path(self):
        source = "decomp/Src/Fixture.cpp"
        with self.assertRaisesRegex(ValueError, "progress symbol _caller"):
            self.map(FILE + SWAPPED, EXACT, source=source)
        self.assertEqual(self.map(FILE + CALLER + HELPER, EXACT, source=source).path, source)

    def test_progress_conflicts_are_scoped_to_normalized_path_and_va(self):
        other = dict(EXACT, file=r".\DECOMP\src\Fixture.cpp", symbol="_helper")
        for records in ((EXACT, other), (other, EXACT)):
            with self.subTest(records=records), self.assertRaisesRegex(ValueError, "conflicting progress symbols"):
                vr.recorded_symbols(records)
        unit = self.map(FILE + CALLER + HELPER, EXACT, dict(other, va=vr.hx(CODE + 6)),
                        dict(other, file="other/fixture.cpp"))
        self.assertEqual(unit.functions, {self.coff.symbols[2]: (CODE, 6)})


if __name__ == "__main__":
    unittest.main()
