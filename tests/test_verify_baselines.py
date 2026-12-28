"""Replay the raw pair without touching either saved compact report."""
import json
import unittest
from unittest.mock import patch

if __package__:
    from . import test_dashboard as fixtures
else:
    import test_dashboard as fixtures

dashboard = fixtures.dashboard


class VerifyPairTests(unittest.TestCase):
    def setUp(self):
        self.f = fixtures.DashboardTests()
        self.addCleanup(self.f.doCleanups)
        self.f.setUp()
        self.f.add_baselines()
        self.folder = self.f.capture_pair(self.f.raw_ci)
        self.audit = self.f.root / "audit.json"
        self.ci = self.f.root / "raw-ci.json"
        self.args = ("--verify-baselines", str(self.audit), str(self.ci))

    def check(self, *extra, error=None):
        def inventory():
            return {p: p.read_bytes() for p in self.f.root.rglob("*") if p.is_file()}

        before = inventory()
        with patch.object(dashboard.subprocess, "check_output", side_effect=AssertionError("needs no Git")):
            self.f.run_cli(*self.args, *extra, error=error)
        self.assertEqual(before, inventory())

    def test_rebuild_accepts_different_whitespace_and_preserves_inputs(self):
        path = self.folder / "ci-baseline.json"
        path.write_text(json.dumps(dashboard.load(path), sort_keys=True), encoding="utf-8")
        self.check()
        self.check("--out-dir", str(self.f.out), error="standalone read-only")

    def test_raw_bytes_are_bound_even_if_report_contents_agree(self):
        self.ci.write_bytes(self.ci.read_bytes() + b"\n")
        self.check(error="ci_report_sha256")

    def test_an_equal_total_cannot_conceal_a_swapped_referrer(self):
        path = self.folder / "ci-baseline.json"
        before = dashboard.load(path)
        ref = before["unresolved"]["import"]["_h"]
        ref[0] = 1 - ref[0]
        path.write_text(json.dumps(before))
        self.check(error="ci baseline differs at unresolved")

    def test_dropped_or_retyped_fields_are_not_equal(self):
        path = self.folder / "reloc-baseline.json"
        saved = dashboard.load(path)
        for key in ("no_relocations", "field_count"):
            changed = dict(saved)
            changed[key] = float(saved[key])
            path.write_text(json.dumps(changed))
            self.check(error="reloc baseline differs at " + key)
        del saved["named_tables"]
        path.write_text(json.dumps(saved))
        self.check(error="reloc baseline keys differ")

    def test_pair_must_have_one_capture_identity(self):
        path = self.folder / "ci-baseline.json"
        altered = dict(dashboard.load(path), snapshot_commit="b" * 40)
        path.write_text(json.dumps(altered))
        self.check(error="unpaired compact baselines")


if __name__ == "__main__":
    unittest.main()
