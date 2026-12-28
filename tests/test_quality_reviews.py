"""Pointer reviews must describe the current code and have one decision per site."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_decomp_quality as quality


FILE = "decomp/src/ui/a.cpp"
SOURCE = """#include "a.h"
// FUNCTION: DRIVER 0x00401000
void f(char *p) {
    if (p) {
        int *word = (int*)((char*)p +
            8);
    }
}
"""
NOTE = "Reads a word after an eight-byte prefix."


def candidates(source):
    return [s for s in quality.scan(FILE, source)["events"] if s["group"] == "pointer"]


def review(sites, verdict="debt", note=NOTE):
    lines = " ".join(str(s["line"]) for s in sites)
    fingerprint = quality.pointer_review_id(sites, verdict, note)
    return f"| {FILE} | {lines} | {verdict} | {fingerprint} | {note} |"


def check(source, *rows):
    sites = candidates(source)
    errors = []
    quality.check_log("\n".join(["## Pointer review", *rows]), [], sites, {},
                      lambda kind, path, line, message: errors.append(kind))
    return [s.get("verdict") for s in sites], errors


class ReviewTests(unittest.TestCase):
    def test_review_includes_context_decision_and_reason(self):
        sites = candidates(SOURCE)
        self.assertEqual(len(sites), 1)
        self.assertEqual(sites[0]["va"], "0x00401000")
        row = review(sites)
        self.assertEqual(check(SOURCE, row), (["debt"], []))
        for source, stale in ((SOURCE.replace("8);", "12);"), row),
                              (SOURCE.replace("if (p)", "if (!p)"), row),
                              (SOURCE.replace("void f", "void g"), row),
                              (SOURCE, row.replace("debt", "layout")),
                              (SOURCE, row.replace(NOTE, "Aligned array"))):
            with self.subTest(source=source, row=stale):
                verdicts, errors = check(source, stale)
                self.assertEqual(verdicts, [None])
                self.assertCountEqual(errors, ["offset", "review"])

    def test_legacy_line_digest_does_not_grant_review(self):
        signature = quality.site_id(candidates(SOURCE))
        row = f"| {FILE} | 5 | layout | {signature} | {NOTE} |"
        self.assertEqual(check(SOURCE, row)[0], [None])

    def test_rechecking_the_same_records_cannot_inherit_old_credit(self):
        sites, issues = candidates(SOURCE), []
        quality.check_reviews("## Pointer review\n" + review(sites), sites, lambda *i: issues.append(i))
        self.assertEqual(sites[0]["verdict"], "debt")
        quality.check_reviews("", sites, lambda *i: issues.append(i))
        self.assertNotIn("verdict", sites[0])
        self.assertNotIn("review_line", sites[0])
        self.assertEqual([i[0] for i in issues], ["offset"])

    def test_duplicate_or_overlapping_claims_revoke_whole_rows(self):
        source = SOURCE + "int *other = (int*)((char*)p + 4);\n"
        sites = candidates(source)
        one, both = review(sites[:1]), review(sites)
        for rows in ((both, both), (one, both), (both, one),
                     (both, one.replace("debt", "layout"))):
            with self.subTest(rows=rows):
                verdicts, errors = check(source, *rows)
                self.assertEqual(verdicts, [None, None])
                self.assertIn("review", errors)

    def test_unannotated_helper_after_body_has_no_owner(self):
        source = SOURCE + "int *helper(char *q) { return (int*)((char*)q + 8); }\n"
        sites = candidates(source)
        self.assertEqual([s.get("va") for s in sites], ["0x00401000", None])

    def test_hardcoded_address_cannot_receive_layout_credit(self):
        source = "int *p = (int*)0x00401000;\n"
        verdicts, errors = check(source, review(candidates(source), "layout"))
        self.assertEqual(verdicts, [None])
        self.assertIn("address", errors)

    def test_malformed_review_is_reported_even_without_candidates(self):
        for bad in ("| File missing |", "  | ---bogus |", "| |", "||"):
            with self.subTest(bad=bad):
                self.assertIn("review", check("", bad)[1])


if __name__ == "__main__":
    unittest.main()
