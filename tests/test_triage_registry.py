"""Offline triage regressions. Run python -B tests/test_triage_registry.py."""
from collections import Counter
import copy
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest

sys.dont_write_bytecode = True
SCRIPT = Path(__file__).resolve().parents[1] / "tools/triage_registry.py"
sys.path.insert(0, str(SCRIPT.parent))
import triage_registry as triage


def registry(*issues):
    return dict(version=1, target="i686-pc-windows-msvc", issues=list(issues))


def field(location="a.h:1", **changes):
    row = dict(code="engine.type", severity="error", type="Engine", canonical="Engine",
               location=location, field="m_tag", offset=0, reference="symbols/fields.jsonl:4",
               message="m_tag at 0x0 type Tag * vs tag type Handle *")
    return {**row, **changes}


class TriageTests(unittest.TestCase):
    def test_directory_names_are_not_diagnostic_sites(self):
        for site in (".:1", "..:1", "dir/.:2", "dir\\..:2"):
            with self.subTest(site=site), self.assertRaisesRegex(ValueError, "file:line"):
                triage.triage(registry(field(sites=["a.h:1", site])))

    def test_nested_evidence_is_independent_of_mutable_input(self):
        issue = field(code="future.check", differences=["type", "size"])
        result = triage.triage(registry(issue))
        issue["differences"].reverse()
        self.assertEqual(result["groups"][0]["differences"], ["type", "size"])

    def test_explicit_owner_and_distinct_reporting_files(self):
        rows = [field("x/a.h:2"), field("x/a.h:9"), field("x/a.h:9"),
                field("y/a.h:2", type="AudioDirectory")]
        report = triage.triage(registry(*rows))
        group, = report["groups"]
        self.assertEqual((group["owner"], group["count"], group["file_count"]), ("Engine", 4, 2))
        self.assertEqual(group["locations"], {"Engine": ["x/a.h:2", "x/a.h:9", "x/a.h:9"],
                                              "AudioDirectory": ["y/a.h:2"]})
        self.assertEqual(triage.samples(group), "x/a.h:2, y/a.h:2")
        self.assertEqual(report["summary"]["multi_file_issues"], 4)

    def test_every_dimension_separates_candidates(self):
        for change in [dict(canonical="ns::Engine"), dict(canonical="engine"), dict(field="tag"),
                       dict(field="m_Tag"), dict(offset=4), dict(reference="symbols/fields.jsonl:5"),
                       dict(reference="types/include/Engine.h:4"), dict(code="engine.size"),
                       dict(message="m_tag at 0x0 type Tag *volatile vs tag type Handle *"),
                       dict(message="m_tag at 0x0 type Tag * vs tag type Handle **"),
                       dict(bit_offset=1), dict(severity="warning")]:
            with self.subTest(change=change):
                groups = triage.triage(registry(field(), field("b.h:9", **change)))["groups"]
                self.assertEqual([g["file_count"] for g in groups], [1, 1])

    def test_no_inferred_owner_field_or_source(self):
        rows = [field(type=t) for t in ("Engine", "dsf_Engine", "AudioEngine", "ns::Engine")]
        for row in rows:
            del row["canonical"]
        data = registry(*rows)
        data["aliases"] = [dict(target="Engine", candidates={"AudioEngine": ["a.h:1"]})]
        self.assertEqual({g["owner"] for g in triage.triage(data)["groups"]}, {r["type"] for r in rows})
        for key in ("field", "reference", "offset"):
            with self.subTest(missing=key):
                a, b = field(), field("b.h:1")
                del a[key], b[key]
                self.assertEqual(len(triage.triage(registry(a, b))["groups"]), 2)
        unknown = dict(code="parse", type="", severity="error", message="unresolved type")
        rows = [dict(unknown, location=site) for site in ("a.h:4", "b.h:4")]
        self.assertEqual(len(triage.triage(registry(*rows))["groups"]), 2)

    def test_unknown_codes_are_site_local_even_with_known_prefixes_and_evidence(self):
        for code in ("field.future", "engine.future", "layout.future", "odr.future", "symbol.future",
                     "field.missing", "engine.slot", "engine.constant"):
            with self.subTest(code=code):
                row = field(code=code, sites=["b.h:2", "a.h:1"], differences=["size", "fields"])
                report = triage.triage(registry(row, dict(row, location="b.h:2"),
                                               dict(row, type="OtherEngine")))
                self.assertEqual([g["count"] for g in report["groups"]], [1, 1, 1])
                self.assertIn(row["message"], triage.markdown(report))

    def test_known_member_comparisons_can_span_files(self):
        for code in ("field.width", "field.bit_offset", "field.offset", "engine.alias", "engine.missing"):
            with self.subTest(code=code):
                row = field(code=code)
                group, = triage.triage(registry(row, dict(row, location="b.h:2")))["groups"]
                self.assertEqual((group["count"], group["file_count"]), (2, 2))

    def test_unknown_identity_includes_evidence_order_and_explicit_canonical(self):
        row = field(code="odr.future", sites=["b.h:2", "a.h:1"], differences=["size", "fields"])
        implicit = row.copy()
        del implicit["canonical"]
        rows = [row, implicit, dict(row, sites=row["sites"][::-1]),
                dict(row, differences=row["differences"][::-1]), dict(row, detail={"n": 0})]
        groups = triage.triage(registry(*rows))["groups"]
        self.assertEqual(len(groups), len(rows))
        restored = []
        for g in groups:
            self.assertEqual(g["locations"], {"Engine": ["a.h:1"]})
            evidence = {k: v for k, v in g.items() if k not in ("count", "owner", "locations", "file_count")}
            restored.append(dict(evidence, type="Engine", location="a.h:1"))
        self.assertCountEqual(restored, rows)

    def test_assertions_are_spelling_only_even_with_conflicting_layouts(self):
        name = "CutsceneEventChannel"
        row = dict(code="assert.missing", severity="warning", type=name, location="a.h:1",
                   message="no layout assertion in this header")
        data = registry(row, dict(row, location="b.h:2"))
        data["types"] = {name: {"definitions": [dict(path="a.h", line=1, size=28),
                                               dict(path="b.h", line=2, size=48)]}}
        report = triage.triage(data)
        group, = report["groups"]
        self.assertEqual(group["grouping"], "spelling-only")
        self.assertEqual(group["locations"], {name: ["a.h:1", "b.h:2"]})
        self.assertIn(row["message"] + " (spelling-only)", triage.markdown(report))
        a, b = (dict(r, canonical=name) for r in data["issues"])
        self.assertEqual(len(triage.triage(registry(a, dict(b, type="AnotherName")))["groups"]), 2)

    def test_layout_and_odr_dimensions_preserve_one_issue_per_diagnostic(self):
        layout = dict(code="layout.size", type="Blob", canonical="Blob", severity="error",
                      reference="types/Blob.h:5", message="size 0x20 vs 0x10", location="a.h:1")
        odr = dict(code="odr.layout", type="Blob", severity="error", location="a.h:1",
                   message="Blob differs", differences=["size", "fields"],
                   sites=["a.h:1", "a.h:2", "b.h:1", "c.h:1"])
        rows = [layout, dict(layout, location="b.h:1"), dict(layout, message="size 0x30 vs 0x10"),
                dict(layout, reference="types/Blob.h:6"), dict(layout, code="layout.align"),
                odr, dict(odr, differences=["bases"]), dict(odr, sites=["a.h:1", "d.h:1"])]
        report = triage.triage(registry(*rows))
        self.assertEqual(report["summary"]["errors"], 8)
        self.assertEqual(report["summary"]["groups"], 7)
        groups = [g for g in report["groups"] if g["code"] == "odr.layout"]
        self.assertEqual([(g["count"], g["file_count"]) for g in groups], [(1, 3), (1, 3), (1, 2)])
        self.assertEqual(report["summary"]["multi_file_issues"], 5)

    def test_symbol_conflict_lines_are_one_file(self):
        row = dict(code="symbol.conflict", severity="error", type="Thing", field="value",
                   message="value differs in offset", differences=["offset"],
                   location="C:/db/fields.jsonl:1", sites=["C:/db/fields.jsonl:1", "C:/db/fields.jsonl:5"])
        group, = triage.triage(registry(row))["groups"]
        self.assertEqual((group["count"], group["file_count"]), (1, 1))

    def test_rank_by_files_and_keep_severity_totals_and_multiplicity(self):
        repeated = [field(f"a.h:{i}", field="m_other") for i in range(1, 11)]
        rows = repeated + [field(), field("b.h:4"), field(severity="warning")] * 2
        report = triage.triage(registry(*rows))
        self.assertEqual([(g["severity"], g["count"], g["file_count"]) for g in report["groups"]],
                         [("error", 4, 2), ("error", 10, 1), ("warning", 2, 1)])
        self.assertEqual(report["summary"], dict(errors=14, warnings=2, issues=16, groups=3,
                                                 multi_file_groups=1, multi_file_issues=4))
        for severity, count in (("warning", 2), ("error", 14)):
            stats = report["by_severity"][severity]
            self.assertEqual(stats["by_code"]["engine.type"]["issues"], count)
        expected = Counter((i["severity"], i["field"], i["type"], i["location"]) for i in rows)
        actual = Counter((g["severity"], g["field"], name, site) for g in report["groups"]
                         for name, sites in g["locations"].items() for site in sites)
        self.assertEqual(actual, expected)

    def test_input_order_does_not_affect_output_or_mutate_evidence(self):
        odr = dict(code="odr.interface", type="A", severity="error", message="A differs",
                   location="a.h:1", sites=["b.h:1", "a.h:1"], differences=["methods", "kind"])
        data = registry(odr, field("b.h:2"), field("a.h:3"), field(offset=8), field(offset=4))
        original = copy.deepcopy(data)
        first = triage.triage(data)
        self.assertEqual(data, original)
        data["issues"].reverse()
        odr["sites"].reverse()
        odr["differences"].reverse()
        second = triage.triage(data)
        self.assertEqual(triage.compact(first), triage.compact(second))
        self.assertEqual(triage.markdown(first), triage.markdown(second))

    def test_malformed_and_stale_inputs_fail_closed(self):
        for data in [dict(version=1), dict(version=2, issues=[]), dict(version=True, issues=[]),
                     registry(field(severity="info")), registry(field(canonical=1)),
                     registry(field(code=" ")), registry(field(type=" ")), registry(field(type=None)),
                     registry(field(canonical="")), registry(field(offset=-1)),
                     registry(field(message="")), registry(field(field=" ")), registry(field(reference="")),
                     registry(field(offset=False)), registry(field(sites="a.h:1")),
                     registry(field(differences=[1])), registry(field(location="")), registry(None),
                     dict(registry(field()), summary={"errors": 0, "warnings": 1}),
                     dict(registry(field()), summary={"counts": {"engine.name": 1}})]:
            with self.subTest(data=data), self.assertRaises(ValueError):
                triage.triage(data)
        self.assertEqual(triage.triage(registry())["summary"]["issues"], 0)

    def test_invalid_file_and_line_evidence_is_rejected(self):
        for bad in ("a.h", ":1", " :2", "a.h:", "a.h:0", "a.h:-1", "a.h:+1", "a.h:1.0",
                    "a.h:1:2", "a.h:line", "a.h:1\n", "a.h:\u0663", "a\nb.h:2", "C:/dir/:1"):
            for key in ("location", "reference", "sites"):
                value = ["a.h:1", bad] if key == "sites" else bad
                with self.subTest(key=key, bad=bad), self.assertRaisesRegex(ValueError, r"issues\[1\]"):
                    triage.triage(registry(field(), field(**{key: value})))
        for code in ("field.unmapped", "engine.unmapped"):
            row = field(r"C:\project files\a.h:1", code=code, reference="symbols/fields.jsonl")
            group, = triage.triage(registry(row))["groups"]
            self.assertEqual(group["reference"], row["reference"])
            self.assertEqual(triage.samples(group), row["location"])
            with self.assertRaises(ValueError):
                triage.triage(registry(dict(row, reference="symbols/fields.jsonl:0")))

    def test_conflicts_require_participating_location_and_evidence(self):
        for code in ("odr.layout", "odr.interface", "odr.enum", "odr.typedef", "symbol.conflict"):
            row = dict(code=code, severity="error", type="T", message="T differs",
                       location="a.h:1", sites=["a.h:1", "b.h:2"], differences=["size"])
            for change in (dict(location="a.h:2"), dict(location="other.h:1"), dict(sites=[]),
                           dict(sites=["a.h:1", "a.h:1"]), dict(differences=[]), dict(differences=[" "])):
                with self.subTest(code=code, change=change), self.assertRaises(ValueError):
                    triage.triage(registry(dict(row, **change)))
            group, = triage.triage(registry(row, dict(row, location="b.h:2")))["groups"]
            self.assertEqual((group["count"], group["file_count"]), (2, 2))

    def test_group_output_keys_cannot_overwrite_input_evidence(self):
        for key in ("owner", "locations", "file_count", "count", "grouping"):
            for code in ("engine.type", "future"):
                with self.subTest(code=code, key=key), self.assertRaisesRegex(ValueError, key):
                    triage.triage(registry(field(code=code, **{key: "original"})))

    def test_summary_numbers_are_strict_nonnegative_integers(self):
        valid = dict(errors=1, warnings=0, counts={"engine.type": 1})
        self.assertEqual(triage.triage(dict(registry(field()), summary=valid))["summary"]["errors"], 1)
        for key, value in (("errors", True), ("errors", 1.0), ("warnings", False), ("warnings", 0.0),
                           ("counts", {"engine.type": True}), ("counts", {"engine.type": 1.0}),
                           ("counts", []), ("headers", True), ("decomp_headers", -1), ("symbols", 0.0),
                           ("definitions", False), ("types", "1"), ("aliases", None)):
            with self.subTest(key=key, value=value), self.assertRaisesRegex(ValueError, "summary." + key):
                triage.triage(dict(registry(field()), summary={**valid, key: value}))

    def test_cli_complete_json_bounded_markdown_and_read_only_input(self):
        def run(*args, status=0):
            result = subprocess.run([sys.executable, "-B", str(SCRIPT), str(source), *args],
                                    capture_output=True, encoding="utf-8")
            self.assertEqual(result.returncode, status, result.stderr or result.stdout[:500])
            return result.stdout

        with tempfile.TemporaryDirectory() as folder:
            source = Path(folder) / "fixture.json"
            output = Path(folder) / "report.md"
            data = registry(field(message="é | <T>\nnext"), field("b.h:2", message="é | <T>\nnext"),
                            field(message="hidden"), field(severity="warning", message="still visible"))
            source.write_text(json.dumps(data), encoding="utf-8")
            before = source.read_bytes()
            report = json.loads(run("--json", "--top", "1"))
            self.assertEqual(report["summary"]["issues"], 4)
            self.assertEqual(len(report["groups"]), 3)
            text = run("--markdown", "--top", "1")
            self.assertIn("é &#124; &lt;T&gt; next", text)
            self.assertIn("still visible", text)
            self.assertNotIn("hidden", text)
            self.assertIn("symbols/fields.jsonl:4", text)
            self.assertEqual(run("--top", "1", "--out", str(output)), "")
            self.assertEqual(output.read_bytes(), text.encode("utf-8"))
            run("--out", str(source), status=2)
            run("--top", "0", status=2)
            self.assertEqual(source.read_bytes(), before)
            source.write_text(json.dumps(registry(field(), field("b.h:0"))), encoding="utf-8")
            self.assertEqual(run("--json", "--out", str(output), status=2), "")
            self.assertEqual(output.read_bytes(), text.encode("utf-8"))


if __name__ == "__main__":
    unittest.main()
