"""In-memory checks for matching notes and steering registry credit."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_decomp_quality as quality


A = "decomp/src/ui/a.cpp"
B = "decomp/src/ui/b.cpp"
VA = "0x00401000"
OTHER = "0x00402000"


def note(va=VA, path=A, reason="Keep volatile loads ordered"):
    return f"| `{va}` | Tick | `{path}` | {reason} |"


def row(path, count=1):
    return f"| `{path}` | `volatile={count}` | `-` | `0123456789ab` |"


def check(*notes, second=None, rows=None):
    owners = {VA: A}
    if second:
        owners[OTHER] = second
    annotations = {va: dict(file=path, size=None) for va, path in owners.items()}
    units = [dict(file=path, sites=1, counts={"volatile": 1}, sizes={},
                  signature="0123456789ab", documented=False) for path in owners.values()]
    if rows is None:
        rows = [row(path) for path in owners.values()]
    log = "\n".join(["## Matching notes", *notes, "## Steering registry", *rows])
    issues = []
    quality.check_log(log, units, [], annotations,
                      lambda kind, path, line, message: issues.append(kind))
    return {u["file"] for u in units if u["documented"]}, issues


class HistoryCreditTests(unittest.TestCase):
    def test_valid_notes_can_refer_to_the_second_owner_in_a_range_or_prose(self):
        paths = f"{A}`, `b.cpp"
        for valid in (note(f"{VA}..{OTHER}", paths), note(VA, paths, f"Also applies at {OTHER}")):
            with self.subTest(note=valid):
                self.assertEqual(check(valid, second=B), ({A, B}, []))

    def test_independent_valid_note_still_explains_the_file(self):
        credited, issues = check(note(), note(va=OTHER))
        self.assertIn("history", issues)
        self.assertEqual(credited, {A})

    def test_invalid_note_cannot_explain_a_current_registry_row(self):
        for bad in (note(path="decomp/src/old/a.cpp"), note(path="a.cpp.bak"), note(va=OTHER),
                    note(reason="Use __forceinline"), note(reason=f"Also applies at {OTHER}")):
            with self.subTest(note=bad):
                credited, issues = check(bad)
                self.assertIn("history", issues)
                self.assertEqual(credited, set())

    def test_malformed_va_cannot_skip_owner_validation(self):
        for va in (VA + "0", VA + "..0x0040200G"):
            with self.subTest(va=va):
                credited, issues = check(note(va))
                self.assertIn("history", issues)
                self.assertEqual(credited, set())

    def test_ambiguous_basename_cannot_explain_both_files(self):
        credited, issues = check(note(path="a.cpp"), second="decomp/src/audio/a.cpp")
        self.assertIn("history", issues)
        self.assertEqual(credited, set())

    def test_full_path_disambiguates_the_owner(self):
        credited, issues = check(note(), second="decomp/src/audio/a.cpp")
        self.assertEqual(credited, {A})
        self.assertNotIn("history", issues)
        self.assertIn("undocumented", issues)

    def test_listing_a_second_file_without_an_affected_va_cannot_credit_it(self):
        credited, issues = check(note(path=f"{A}`, `{B}"), second=B)
        self.assertNotIn(B, credited)
        self.assertTrue(issues)

    def test_conflicting_registry_rows_in_either_order_only_disqualify_their_owner(self):
        current, stale = row(A), row(A, count=2)
        for pair in ((current, stale), (stale, current), (current, current)):
            with self.subTest(rows=pair):
                credited, issues = check(note(), note(OTHER, B), second=B, rows=[*pair, row(B)])
                self.assertIn("registry", issues)
                self.assertEqual(credited, {B})


if __name__ == "__main__":
    unittest.main()
