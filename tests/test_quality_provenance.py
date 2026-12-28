"""A review digest cannot clear a previous decision or certify an unseen operation."""
from copy import deepcopy
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_decomp_quality as quality


class VerdictTests(unittest.TestCase):
    def setUp(self):
        self.operations = quality.read_json(quality.ROOT / quality.VERDICT_BASELINE)["operations"]
        self.issues = []

    def verify(self, root=quality.ROOT):
        quality.check_verdicts(root, self.operations, lambda *args: self.issues.append(args))

    def test_shifted_lines_still_match_and_each_debt_identifies_a_missing_claim(self):
        for entry in self.operations:
            entry["line"] += 10
            self.assertTrue((quality.ROOT / entry["review"]).is_file())
        self.verify()
        self.assertFalse(self.issues)
        self.assertEqual(len({s["missing"] for s in self.operations if s["verdict"] == "debt"}), 4)

    def test_rehashing_changed_decisions_cannot_substitute_for_evidence(self):
        # Keep total debt constant and give each changed row a valid new review digest.
        debt, layout = (next(s for s in self.operations if s["verdict"] == verdict)
                        for verdict in ("debt", "layout"))
        for site, new in ((debt, "layout"), (layout, "debt")):
            site.update(column=1, source_digest="d" * 64)
            signature = quality.pointer_review_id([site], new, "second review")
            row = f"| {site['file']} | {site['line']} | {new} | {signature} | second review |"
            quality.check_reviews("## Pointer review\n" + row, [site], lambda *args: self.fail(args))
            self.assertEqual(site["verdict"], new)
        self.verify()
        self.assertEqual([i[0] for i in self.issues], ["provenance"] * 2)
        for site in (debt, layout):
            self.assertNotIn("verdict", site)
            self.assertNotIn("review_line", site)

    def test_missing_or_replaced_operation_cannot_cancel_another(self):
        self.operations[0]["text"] = "other operation"
        self.verify()
        self.assertEqual(len(self.issues), 1)
        self.assertIn("missing", self.issues[0][3])

    def test_duplicate_operation_is_ambiguous(self):
        self.operations.append(deepcopy(self.operations[0]))
        self.verify()
        self.assertEqual(len(self.issues), 2)
        self.assertNotIn("verdict", self.operations[-1])

    def test_changed_baseline_cannot_authorize_itself(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            path = root / quality.VERDICT_BASELINE
            path.parent.mkdir()
            path.write_text('{"operations":[]}')
            with self.assertRaisesRegex(ValueError, "baseline"):
                self.verify(root)


if __name__ == "__main__":
    unittest.main()
