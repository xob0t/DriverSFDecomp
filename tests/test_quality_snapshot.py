"""Keep the checked-in PC scorecard and the published coverage accounting reproducible."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_decomp_quality as quality


class QualitySnapshotTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.report = quality.audit()

    def test_current_scorecard_and_reviews(self):
        self.assertFalse(self.report["issues"], list(quality.diagnostics(self.report))[:10])
        text = (quality.ROOT / "docs/QUALITY_AUDIT.md").read_text(encoding="utf-8")
        heading = "## Audit results\n"
        self.assertEqual(text.count(heading), 1)
        saved = heading + text.split(heading)[1]
        if self.report["evidence"] == "snapshot":
            # A checkout without the optional local index can reproduce the
            # measured rows, but cannot confirm the additional AOT check.
            saved = saved.replace("verified (snapshot + AOT)", "verified (snapshot)", 1)
        self.assertEqual(saved, "\n".join(quality.markdown(self.report)) + "\n",
                         "Review changes and refresh the generated QUALITY_AUDIT.md tables")

    def test_size_components_agree_with_published_coverage(self):
        dashboard = quality.read_json(quality.ROOT / "progress/dashboard.json")
        accounting = dashboard["accounting"]
        b = self.report["boundary_totals"]
        self.assertEqual(accounting["size_overrides"], self.report["totals"]["verified"])
        self.assertEqual(b["span_bytes"], b["reachable_bytes"] + b["gap_bytes"]
                         + b["table_bytes"] + b["alignment_bytes"])
        self.assertEqual(b["span_bytes"] - b["indexed_bytes"], accounting["byte_delta"])
        for component, label in (("gap_bytes", "gap_bytes"), ("alignment_bytes", "switch_alignment_bytes"),
                                 ("table_bytes", "switch_table_bytes"), ("target_bytes", "tail_exclusion_bytes"),
                                 ("unindexed_bytes", "unindexed_bytes")):
            with self.subTest(component=component):
                self.assertEqual(b[component], accounting[label])
        self.assertEqual(self.report["totals"]["overrides"] - b["indexed"], accounting["unindexed_funcs"])
        self.assertEqual(accounting["indexed_match_bytes"] + accounting["byte_delta"],
                         dashboard["summary"]["matched_span_bytes"])


if __name__ == "__main__":
    unittest.main()
