"""Offline fixtures. Run python -B tests/test_compare_registry_issues.py."""
from copy import deepcopy
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

sys.dont_write_bytecode = True
SCRIPT = Path(__file__).resolve().parents[1] / "tools/compare_registry_issues.py"
sys.path.insert(0, str(SCRIPT.parent))
import compare_registry_issues as comparison


def registry(*issues):
    definition = dict(name="Widget", kind="struct", path="a.h", line=1, size=8, align=4,
                      fields=[dict(name="item", line=2, offset=0, size=4, type="Handle")])
    symbol = dict(name="object", owner="dsf_Widget", line=5, offset=0, size=4, type="int")
    return dict(version=1, target="i686-pc-windows-msvc", issues=list(issues),
                types={"Widget": dict(definitions=[definition], declarations=[], symbols=[symbol])})


def member(**changes):
    row = dict(code="field.type", severity="error", type="Widget", canonical="Widget", field="item",
               offset=0, location="a.h:2", reference="symbols/fields.jsonl:5", message="Handle vs int")
    return {**row, **changes}


def conflict(**changes):
    row = dict(code="odr.layout", severity="error", type="Widget", location="a.h:1",
               sites=["a.h:1", "b.h:3"], differences=["size", "align", "fields"], message="Widget differs")
    return {**row, **changes}


class ComparisonTests(unittest.TestCase):
    def test_track_only_the_relevant_typedef_for_a_member(self):
        before = registry(member())
        after = deepcopy(before)
        decl = after["types"]["Widget"]["definitions"][0]
        decl["integer_typedefs"] = {"sibling": "int"}
        self.assertEqual(comparison.compare(before, after)["summary"]["unchanged"], 1)
        decl["integer_typedefs"]["item"] = "unsigned int"
        result = comparison.compare(before, after)
        self.assertEqual(result["summary"]["evidence_only"], 1)
        self.assertIn("Changes affecting evidence only  1", comparison.summary_text(result))
        row, = result["changed"][0]["evidence"]["after"]["declarations"]["a.h:2"]
        self.assertEqual(row["integer_typedef"], "unsigned int")
        decl["integer_typedefs"] = {"item": True}
        with self.assertRaisesRegex(ValueError, "typedef evidence"):
            comparison.compare(before, after)

    def test_removed_type_error_and_retained_odr_findings(self):
        alias = conflict(type="Ptr", code="odr.typedef", differences=["size", "align"],
                         location="c.h:2", sites=["c.h:2", "d.h:5"])
        warning = dict(alias, code="odr.incomplete", severity="warning", message="incomplete layout")
        before = registry(member(), conflict(), alias)
        after = registry(warning, conflict(differences=["fields"]))
        report = comparison.compare(before, after)
        s = report["summary"]
        self.assertEqual((s["before"]["errors"], s["after"]["errors"], s["after"]["warnings"]), (3, 1, 1))
        self.assertEqual((s["removed"], s["added"], s["changed"], s["unchanged"]), (1, 0, 2, 0))
        self.assertEqual((s["severity_changes"], s["code_changes"], s["odr_fewer_dimensions"]), (1, 1, 1))
        changes = {r["after"]["code"]: r for r in report["changed"]}
        self.assertEqual(changes["odr.incomplete"]["before"]["code"], "odr.typedef")
        self.assertEqual(changes["odr.incomplete"]["after"]["sites"], alias["sites"])
        self.assertEqual(changes["odr.layout"]["removed_dimensions"], ["align", "size"])
        self.assertEqual(changes["odr.layout"]["after"]["differences"], ["fields"])
        row, = report["removed"]
        self.assertEqual(row["issue"], member())
        for side in row["evidence"].values():
            declaration, = side["declarations"]["a.h:2"]
            reference, = side["references"]["symbols/fields.jsonl:5"]
            self.assertEqual((declaration["field"]["type"], reference["symbol"]["type"]), ("Handle", "int"))
        text = comparison.summary_text(report)
        self.assertIn("odr.typedef error -> odr.incomplete warning", text)
        self.assertIn("field.type", text)
        self.assertIn("align, size", text)

    def test_equal_counts_do_not_hide_replacements(self):
        for change in (dict(location="a.h:3"), dict(location="other/a.h:2"), dict(field="other"),
                       dict(type="dsf_Widget"), dict(canonical="widget"), dict(reference="types/a.h:5"),
                       dict(reference="symbols/fields.jsonl:6"), dict(code="field.size")):
            with self.subTest(change=change):
                report = comparison.compare(registry(member()), registry(member(**change)))
                self.assertEqual(report["summary"]["before"], report["summary"]["after"])
                self.assertEqual(report["removed"][0]["issue"], member())
                self.assertEqual(report["added"][0]["issue"], member(**change))
                self.assertEqual(report["changed"], [])
        report = comparison.compare(registry(conflict()), registry(conflict(sites=["a.h:1", "z.h:3"])))
        self.assertEqual((len(report["removed"]), len(report["added"])), (1, 1))

    def test_severity_measurements_and_extra_keys_preserve_both_values(self):
        old = member(detail={"measured": False})
        new = member(offset=4, severity="warning", message="different", detail={"measured": 0})
        report = comparison.compare(registry(old), registry(new))
        row, = report["changed"]
        self.assertEqual(row["changed_keys"], ["detail", "message", "offset", "severity"])
        self.assertEqual((row["before"], row["after"]), (old, new))
        self.assertEqual(report["summary"]["severity_changes"], 1)
        self.assertEqual(report["summary"]["code_changes"], 0)

    def test_evidence_can_change_even_when_issue_text_does_not(self):
        before = registry(conflict(), member())
        before["types"]["Widget"]["definitions"].append(
            dict(name="Widget", kind="struct", path="b.h", line=3, size=None, align=None))
        after = deepcopy(before)
        entry = after["types"]["Widget"]
        entry["definitions"][1]["size"] = 0
        entry["symbols"][0]["size"] = 8
        report = comparison.compare(before, after)
        self.assertEqual(report["summary"]["changed"], 2)
        for row in report["changed"]:
            self.assertEqual(row["changed_keys"], [])
            self.assertTrue(row["evidence_changed"])
        odr = next(r for r in report["changed"] if r["after"]["code"] == "odr.layout")
        values = [odr["evidence"][key]["declarations"]["b.h:3"][0]["definition"]["size"]
                  for key in ("before", "after")]
        self.assertEqual(values, [None, 0])

    def test_odr_measurements_and_reporting_site_with_same_participants(self):
        issue = conflict(differences=["fields"])
        before = registry(issue)
        after = deepcopy(before)
        after["issues"][0]["sites"].reverse()
        self.assertEqual(comparison.compare(before, after)["summary"]["unchanged"], 1)
        after["types"]["Widget"]["definitions"][0]["fields"][0]["offset"] = 4
        change, = comparison.compare(before, after)["changed"]
        self.assertTrue(change["evidence_changed"])
        self.assertEqual(change["changed_keys"], [])
        after["issues"][0]["location"] = "b.h:3"
        change, = comparison.compare(before, after)["changed"]
        self.assertEqual(change["changed_keys"], ["location"])
        self.assertEqual((change["before"]["location"], change["after"]["location"]), ("a.h:1", "b.h:3"))

    def test_multiset_cancellation_and_ambiguous_residuals(self):
        before = registry(member(), member(), member(message="A"))
        after = registry(member(), member(message="B"), member(message="C"))
        report = comparison.compare(before, after)
        s = report["summary"]
        self.assertEqual((s["unchanged"], s["changed"], s["removed"], s["added"]), (1, 0, 2, 2))
        self.assertEqual((s["ambiguous_removed"], s["ambiguous_added"]), (2, 2))
        self.assertTrue(all(r["ambiguous"] for r in report["added"] + report["removed"]))
        self.assertIn("ambiguous", comparison.summary_text(report))
        self.assertEqual(comparison.compare(before, before)["summary"]["unchanged"], 3)
        duplicate = comparison.compare(registry(member(), member()), registry(member()))
        self.assertEqual((duplicate["summary"]["unchanged"], duplicate["summary"]["removed"]), (1, 1))

    def test_repeated_sites_are_not_paired_by_inventory_order(self):
        first = registry(member(reference="types/w.h:9"))
        entry = first["types"]["Widget"]
        entry["definitions"].append(dict(name="dsf_Widget", path="types/w.h", kind="struct", line=4,
                                         fields=[dict(name=n, line=9, offset=0, type="int", size=4)
                                                 for n in ("x", "y")]))
        second = deepcopy(first)
        second["issues"][0]["message"] = "changed"
        second["types"]["Widget"]["definitions"][-1]["fields"].reverse()
        report = comparison.compare(first, second)
        self.assertFalse(report["changed"])
        self.assertEqual(report["summary"]["ambiguous_added"], 1)
        evidence = report["removed"][0]["evidence"]
        self.assertEqual(evidence["before"], evidence["after"])
        self.assertEqual(len(evidence["before"]["references"]["types/w.h:9"]), 2)

    def test_deterministic_order_and_no_mutation(self):
        before = registry(member(), conflict(), member(message="A"), member(message="A"))
        after = registry(conflict(differences=["methods", "size"]), member(message="B"))
        original = deepcopy((before, after))
        report = comparison.compare(before, after)
        self.assertEqual((before, after), original)
        for data in (before, after):
            data["issues"].reverse()
            for issue in data["issues"]:
                issue.get("sites", []).reverse()
                issue.get("differences", []).reverse()
        self.assertEqual(report, comparison.compare(before, after))
        report["removed"][0]["evidence"]["before"]["declarations"]["a.h:2"][0]["field"]["size"] = 99
        self.assertEqual(before["types"], original[0]["types"])
        self.assertEqual(report["changed"][0]["added_dimensions"], ["methods"])
        self.assertEqual(report["summary"]["odr_fewer_dimensions"], 0)

    def test_reuses_triage_validation_and_rejects_incompatible_snapshots(self):
        good = registry(member())
        for invalid in (dict(good, version=True), dict(good, target="another"), dict(good, types=[]),
                        dict(good, summary={"counts": {}}), dict(good, summary={"errors": 0}),
                        registry(member(reference="a.h:0")), registry(conflict(sites=["a.h:1"]))):
            with self.subTest(invalid=invalid), self.assertRaises(ValueError):
                comparison.compare(good, invalid)
        with self.assertRaisesRegex(ValueError, r"before: issues\[0\]"):
            comparison.compare(registry(member(offset=False)), good)

    def test_cli_read_only_and_utf8(self):
        def run(*args, status=0):
            result = subprocess.run([sys.executable, "-B", str(SCRIPT), str(a), str(b), *args],
                                    capture_output=True, encoding="utf-8", timeout=10)
            self.assertEqual(result.returncode, status, result.stderr)
            return result.stdout

        with tempfile.TemporaryDirectory() as folder:
            a, b, out = (Path(folder) / name for name in ("one.json", "two.json", "output.json"))
            a.write_text(json.dumps(registry(member(message="café"))), encoding="utf-8-sig")
            b.write_text(json.dumps(registry()), encoding="utf-8")
            saved = a.read_bytes(), b.read_bytes()
            self.assertIn("field.type", run())
            self.assertEqual(run("--json", "--out", str(out)), "")
            data = out.read_bytes()
            self.assertEqual(json.loads(data)["removed"][0]["issue"]["message"], "café")
            for path in (a, b):
                self.assertEqual(run("--out", str(path), status=2), "")
            self.assertEqual((a.read_bytes(), b.read_bytes()), saved)
            for malformed in ('{"types":{},"types":{}}', '{"x":NaN}', '{"x":Infinity}'):
                b.write_text(malformed, encoding="utf-8")
                self.assertEqual(run("--json", "--out", str(out), status=2), "")
                self.assertEqual(out.read_bytes(), data)
            b.write_text(json.dumps(registry(member(location="a.h:0"))), encoding="utf-8")
            self.assertEqual(run("--json", "--out", str(out), status=2), "")
            self.assertEqual(out.read_bytes(), data)


if __name__ == "__main__":
    unittest.main()
