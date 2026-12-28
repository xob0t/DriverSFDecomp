"""Dashboard deltas that aggregate counters alone cannot distinguish."""
from copy import deepcopy
import json
import unittest

if __package__:
    from . import test_dashboard as fixtures
else:
    import test_dashboard as fixtures

dashboard = fixtures.dashboard


class RegressionTests(unittest.TestCase):
    def setUp(self):
        fixture = fixtures.DashboardTests()
        self.addCleanup(fixture.doCleanups)
        fixture.setUp()
        fixture.add_baselines()
        self.path = fixture.root / "before.json"
        self.now = fixture.report()
        self.old = deepcopy(self.now)

    def compare(self):
        self.path.write_text(json.dumps(self.old), encoding="utf-8")
        return dashboard.regressions(self.now, self.path)

    def metrics(self):
        return {row["metric"] for row in self.compare()["changes"]}

    def test_unproven_field_inside_already_failing_function(self):
        # The table slot already fails in this fixture.
        for key in ("fields", "code_fields"):
            fields = self.now["relocations"][key]
            fields["verified"] -= 1
            fields["unproven"] += 1
        self.assertEqual(self.metrics(), {"verified_fields", "unproven_fields"})

    def test_new_gate_evidence_preserves_duplicate_counts(self):
        self.old["ci"]["gate_findings"] = ["known", "resolved"]
        self.now["ci"]["gate_findings"] = ["known", "known"]
        self.assertEqual(self.compare()["changes"], [
            dict(metric="CI gate known", previous=1, current=2)])
        del self.old["ci"]["gate_findings"]
        result = self.compare()
        self.assertEqual(result["status"], "partial")
        self.assertIn("gate_findings", result["unknown"])

    def test_tu_swaps_survive_equal_totals(self):
        first, second = self.now["subsystems"][0]["tus"]
        old_first, old_second = self.old["subsystems"][0]["tus"]
        for key in ("warning_count", "unresolved_total"):
            first["ci"][key], second["ci"][key] = 2, 1
            old_first["ci"][key], old_second["ci"][key] = 1, 2
        first["ci"]["compiled"] = old_second["ci"]["compiled"] = False
        path = first["file"]
        self.assertEqual(self.metrics(), {"Compile " + path, "warning_count in " + path,
                                         "unresolved_total in " + path})

    def test_collision_member_swap_and_escalation(self):
        before = self.old["ci"]["collisions"]["_f"]
        before["files"][0] = "decomp/src/core/prior.cpp"
        before["kind"] = "comdat_mismatch"
        path = self.now["ci"]["collisions"]["_f"]["files"][0]
        self.assertEqual(self.metrics(), {"LNK2005 _f", "LNK2005 _f in " + path})

    def test_dropped_tu_and_duplicate_identity(self):
        rows = self.old["subsystems"][0]["tus"]
        rows.append(deepcopy(rows[0]))
        with self.assertRaisesRegex(ValueError, "duplicate dashboard TU"):
            self.compare()
        rows[-1]["file"] = "decomp/src/core/previous.cpp"
        self.assertEqual(self.metrics(), {"Missing TU decomp/src/core/previous.cpp"})

    def test_invalid_prior_evidence_cannot_look_clean(self):
        for key, bad in (("warning_count", True), ("headers_failed", -1),
                         ("gate_findings", "ignored"), ("gate_findings", [None])):
            with self.subTest(key=key), self.assertRaises(ValueError):
                self.old = deepcopy(self.now)
                self.old["ci"][key] = bad
                self.compare()
        for bad in (float("nan"), float("inf"), 101.5, -1, True):
            with self.subTest(value=bad), self.assertRaises(ValueError):
                self.old = deepcopy(self.now)
                self.old["summary"]["fuzzy_match_pct_bytes"] = bad
                self.compare()


if __name__ == "__main__":
    unittest.main()
