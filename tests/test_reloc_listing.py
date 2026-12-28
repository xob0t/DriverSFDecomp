"""Synthetic /FAsc and COFF fixtures for relocation source mapping."""

import json
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))
from test_verify_relocs import CODE, DIR, FN, audit, dword, image, obj, vr


SOURCE = """// FUNCTION: DRIVER 0x00401000 SIZE 6
int caller() { return data; }
int helper() { return 0x401000; }
"""
FILE = "; File z:\\temp\\src_dir\\FIXTURE.cpp\n"
CALLER = "_caller PROC\n; Line 2\n_caller ENDP\n"
HELPER = "_helper PROC\n; 3   : int helper() { return 0x401000; }\n_helper ENDP\n"
EXACT = dict(file="decomp/src/fixture.cpp", va=vr.hx(CODE), exact=True, symbol="_caller")


class Listing(unittest.TestCase):
    def setUp(self):
        # Same bytes at both entry points after relocation, but just the
        # caller has a data reference that incorrectly points into .text.
        code = b"\xb8" + dword(CODE) + b"\xc3"
        self.pe = image(code)
        self.coff = obj(
            [(".text", b"\xb8" + bytes(4) + b"\xc3", [(1, 2, DIR)]), (".text", code, [])],
            [FN, ("_helper", 0, 2, 32, 3), ("_data", 0, 0, 0, 2)],
        )

    def map(self, listing, record=None):
        # Some cases add symbols after constructing the synthetic object.
        self.coff.function_symbols = [s for s in self.coff.symbols.values()
                                      if s.function and s.section > 0 and s.storage in (2, 3)]
        root = Path(__file__).resolve().parent
        path = root / EXACT["file"]
        files = {path: SOURCE}
        if record:
            files[root / "progress/matches.json"] = json.dumps({"functions": {record["va"]: record}})
        with (patch.object(vr, "ROOT", root),
              patch.object(Path, "exists", lambda p: p in files),
              patch.object(Path, "read_text", lambda p, **kw: files[p])):
            return vr.map_unit(path, self.coff, FILE + listing, {})

    def test_later_helper_does_not_hide_failed_relocation(self):
        for listing in (CALLER + HELPER, HELPER + CALLER):
            with self.subTest(listing=listing):
                result = audit(self.pe, self.map(listing))
                self.assertEqual([(s.owner, s.va, s.status) for s in result.sites],
                                 [("_caller", CODE + 1, "failed")])
        for listing in (HELPER, CALLER.replace("; Line 2\n", "") + HELPER):
            with self.subTest(listing=listing), self.assertRaisesRegex(ValueError, "missing PROC.*_caller"):
                self.map(listing)

    def test_tied_first_lines_fail_in_both_orders(self):
        tied = HELPER.replace("; 3", "; 2")
        for listing in (CALLER + tied, tied + CALLER):
            with self.subTest(listing=listing), self.assertRaisesRegex(ValueError, "ambiguous PROC"):
                self.map(listing)

    def test_ties_between_later_helpers_leave_first_line_unique(self):
        self.coff.sections[3] = vr.Section(".text", b"\xc3", [])
        self.coff.symbols[5] = vr.Symbol("_other", 0, 3, 32, 3)
        listing = HELPER + HELPER.replace("_helper", "_other") + CALLER
        self.assertEqual(self.map(listing).functions, {self.coff.symbols[2]: (CODE, 6)})

    def test_one_proc_name_cannot_select_between_two_coff_entries(self):
        self.coff.symbols[5] = vr.Symbol("_caller", 0, 2, 32, 2)
        with self.assertRaisesRegex(ValueError, "ambiguous COFF function.*_caller"):
            self.map(CALLER + HELPER, EXACT)

    def test_malformed_proc_boundaries(self):
        opened = "_caller PROC\n; Line 2\n"
        for listing, error in (
            (HELPER + opened, "unterminated PROC"),
            (opened + HELPER, "unterminated PROC"),
            (opened + "_helper ENDP\n" + HELPER, "mismatched ENDP"),
            (CALLER + CALLER + HELPER, "duplicate PROC"),
        ):
            with self.subTest(listing=listing), self.assertRaisesRegex(ValueError, error):
                self.map(listing)

    def test_progress_checks_symbol_even_when_both_procs_are_present(self):
        swapped = CALLER.replace("Line 2", "Line 3") + HELPER.replace("; 3", "; 2")
        for listing in (HELPER, swapped, CALLER.replace("; Line 2\n", "") + HELPER):
            with self.subTest(listing=listing), self.assertRaisesRegex(ValueError, "progress.*_caller"):
                self.map(listing, EXACT)

    def test_only_exact_progress_for_this_path_and_va_constrains_mapping(self):
        other = dict(EXACT, symbol="_helper")
        for record in (dict(other, exact=False), dict(other, va=vr.hx(CODE + 6)),
                       dict(other, file="other/fixture.cpp")):
            with self.subTest(record=record):
                self.assertEqual(self.map(CALLER + HELPER, record).functions,
                                 {self.coff.symbols[2]: (CODE, 6)})

    def test_aliases_at_one_entry_share_a_proc(self):
        self.coff.symbols[5] = vr.Symbol("_alias", 0, 1, 32, 2)
        alias = CALLER.replace("_caller", "_alias")
        for listing, record in ((CALLER, None), (alias, EXACT), (alias + CALLER, EXACT)):
            with self.subTest(listing=listing):
                unit = self.map(listing + HELPER, record)
                self.assertEqual(unit.functions, {self.coff.symbols[2]: (CODE, 6)})

    def test_header_markers_and_unmarked_generated_procs_do_not_compete(self):
        header = "; File util.h\n" + HELPER.replace("; 3", "; 2")
        generated = "??0Foo@@QAE@XZ PROC\n??0Foo@@QAE@XZ ENDP\n"
        self.coff.sections[3] = vr.Section(".text", b"\xc3", [])
        self.coff.symbols[5] = vr.Symbol("??0Foo@@QAE@XZ", 0, 3, 32, 2)
        unit = self.map(header + FILE + generated + CALLER, EXACT)
        self.assertEqual(unit.functions, {self.coff.symbols[2]: (CODE, 6)})


if __name__ == "__main__":
    unittest.main()
