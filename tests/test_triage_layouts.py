"""Offline owner-layout regressions. Run python -B tests/test_triage_layouts.py."""
import copy
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import triage_registry as triage


def issue(site, **changes):
    row = dict(severity="error", code="engine.type", type="View", canonical="Engine",
               field="tag", offset=0, location=site, reference="symbols/fields.jsonl:4",
               message="tag at 0x0 type int vs tag type Handle *")
    return {**row, **changes}


def record(path, line=1, **changes):
    field = dict(name="tag", type="int", line=line + 1, size=4, offset=0)
    row = dict(path=path, line=line, kind="class", name="View", size=8, align=4,
               bases=[], fields=[field], methods=[], checks=[])
    return {**row, **changes}


def registry(definitions, *issues):
    types = {}
    for d in definitions:
        entry = types.setdefault(d["name"], dict(definitions=[]))
        entry["definitions"].append(d)
    return dict(version=1, types=types, issues=list(issues))


def analyze(data):
    report = triage.triage(data, layout_variants=True)
    detail, = report["layout_variants"]["groups"]
    return detail


class LayoutTests(unittest.TestCase):
    def test_duplicate_definitions_distinct_sites_and_duplicate_issues(self):
        a = record("dir/a.h")
        b = record("dir/a.h", 10, kind="struct", methods=["method"], checks=["sizeof"])
        c = record("other/a.h", coverage={"db": {"claimed": 1}})
        data = registry([a, b, c], issue("dir/a.h:2"), issue("dir/a.h:2"),
                        issue("dir/a.h:11"), issue("other/a.h:2"))
        detail = analyze(data)
        self.assertEqual(detail["variant_count"], 1)
        variant, = detail["variants"]
        self.assertEqual([(s["location"], s["definition"], s["count"]) for s in variant["sites"]],
                         [("dir/a.h:11", "dir/a.h:10", 1), ("dir/a.h:2", "dir/a.h:1", 2),
                          ("other/a.h:2", "other/a.h:1", 1)])
        self.assertNotIn("line", variant["layout"]["fields"][0])
        b["size"] = 12
        self.assertEqual(analyze(data)["variant_count"], 2)

    def test_exact_scoped_spelling_independent_of_bucket_and_canonical_owner(self):
        a = record("a.h", name="left::View")
        b = record("a.h", name="right::View", size=20)
        c = record("b.h", name="dsf_View")
        data = registry([a, b, c, record("a.h", name="Engine")],
                        issue("a.h:2", type=a["name"]), issue("a.h:2", type=b["name"]),
                        issue("b.h:2", type=c["name"]))
        data["types"]["View"] = data["types"].pop("dsf_View")
        detail = analyze(data)
        self.assertEqual(detail["variant_count"], 2)
        self.assertEqual({v["layout"]["size"]: sorted(s["type"] for s in v["sites"])
                          for v in detail["variants"]}, {8: ["dsf_View", "left::View"], 20: ["right::View"]})

    def test_ambiguous_lines_never_pick_a_definition_even_for_identical_layouts(self):
        a, other = record("a.h"), record("a.h", 2)
        other["fields"][0]["line"] = 2
        data = registry([a, other, record("b.h")], issue("a.h:2"), issue("b.h:2"))
        for size in (8, 12):
            other["size"] = size
            detail = analyze(data)
            self.assertIsNone(detail["variant_count"])
            self.assertEqual(detail["ambiguous"], [dict(type="View", location="a.h:2", count=1,
                                                        matches=2, definitions=["a.h:1", "a.h:2"])])
            self.assertEqual([s["location"] for v in detail["variants"] for s in v["sites"]], ["b.h:2"])
        for change in (dict(offset=4), dict(name="other")):
            other["fields"][0] = {**a["fields"][0], **change}
            self.assertEqual(analyze(data)["variant_count"], 1)

    def test_layout_and_missing_slot_use_record_line_only(self):
        a, b = record("a.h", 2), record("b.h", 2, align=1)
        definitions = [a, b, record("a.h")]
        for code in ("engine.missing", "layout.size", "layout.align", "layout.prefix"):
            with self.subTest(code=code):
                rows = [issue(f"{path}:2", code=code) for path in ("a.h", "b.h")]
                if code.startswith("layout."):
                    for row in rows:
                        del row["field"], row["offset"]
                self.assertEqual(analyze(registry(definitions, *rows))["variant_count"], 2)
                detail = analyze(registry([*definitions, copy.deepcopy(a)], *rows))
                self.assertIsNone(detail["variant_count"])
                self.assertEqual(detail["ambiguous"][0]["location"], "a.h:2")

    def test_no_inference_from_declaration_line_reference_alias_or_basename(self):
        data = registry([record("one/a.h"), record("b.h", 2), record("c.h", name="ns::View"),
                         record("symbols/fields.jsonl", 3), record("d.h", name="Engine")],
                        issue("two/a.h:2"), issue("b.h:2"), issue("c.h:2"), issue("d.h:2"))
        data["aliases"] = [dict(target="View", candidates={"ns::View": ["c.h:2"]})]
        for inventory in (data["types"], {}, None):
            detail = analyze(dict(data, types=inventory))
            self.assertIsNone(detail["variant_count"])
            self.assertEqual(detail["variants"], [])
            self.assertEqual(len(detail["unresolved"]), 4)

    def test_storage_dimensions_and_recursive_members_exclude_line_numbers(self):
        a = record("a.h", bases=["public Base"], base_layout=dict(offsets={"Base": 0}, vbptrs=[]))
        nested = dict(name="flags", type="unsigned", line=4, size=4, offset=0, bit_offset=0, width=2)
        a["fields"].append(dict(name="state", type="(unnamed struct)", line=3, offset=4,
                                size=4, members=[nested]))
        b = copy.deepcopy(a)
        b["path"] = "b.h"
        b["fields"][1]["members"][0]["line"] = 100
        data = registry([a, b], issue("a.h:2"), issue("b.h:2"))
        self.assertEqual(analyze(data)["variant_count"], 1)
        for key, value in (("name", "other"), ("type", "long"), ("size", 2), ("offset", 1),
                           ("width", 1), ("bit_offset", 1)):
            with self.subTest(key=key):
                b["fields"][1]["members"] = [dict(nested, **{key: value})]
                if key == "offset":
                    b["fields"][1]["members"][0]["bit_offset"] = value * 8
                self.assertEqual(analyze(data)["variant_count"], 2)
        b["fields"][1]["members"] = [nested]
        for change in (dict(align=1), dict(size=12), dict(bases=["private Base"]),
                       dict(base_layout=dict(offsets={"Base": 4}, vbptrs=[])),
                       dict(base_layout=dict(offsets={"Base": 0}, vbptrs=[4])),
                       dict(fields=b["fields"][::-1])):
            with self.subTest(change=change):
                changed = registry([a, dict(b, **change)], *data["issues"])
                self.assertEqual(analyze(changed)["variant_count"], 2)

    def test_unknown_storage_does_not_establish_a_layout(self):
        b = record("b.h")
        for change in (dict(size=None), dict(align=False), dict(bases=["public Base"]),
                       dict(fields=[dict(b["fields"][0], size=None)]),
                       dict(fields=[dict(b["fields"][0], bit_offset=None, width=1)]),
                       dict(fields=[dict(b["fields"][0], members=[{}])])):
            with self.subTest(change=change):
                data = registry([record("a.h"), dict(b, **change)], issue("a.h:2"), issue("b.h:2"))
                detail = analyze(data)
                self.assertIsNone(detail["variant_count"])
                self.assertEqual(detail["unresolved"][0]["reason"], "incomplete layout")

    def test_group_identity_spelling_only_unknown_evidence_and_diagnostics_unchanged(self):
        assertions = [dict(code="assert.missing", severity="warning", type="View",
                           location=site, message="no assertion") for site in ("a.h:1", "b.h:1")]
        unknown = issue("a.h:2", code="field.future", layout_variants={"evidence": "original"})
        data = registry([record("a.h"), record("b.h", size=16)], *assertions, unknown, unknown,
                        issue("a.h:2"), issue("b.h:2"), issue("b.h:2", reference="db:1"))
        original = copy.deepcopy(data)
        report = triage.triage(data, layout_variants=True)
        self.assertEqual(data, original)
        detail, = report.pop("layout_variants")["groups"]
        self.assertEqual(report, triage.triage(data))
        self.assertEqual(report["groups"][detail["group_index"]]["code"], "engine.type")
        self.assertEqual(report["groups"][-1]["grouping"], "spelling-only")
        self.assertEqual(report["summary"]["issues"], 7)

    def test_cli_top_only_limits_markdown_and_preserves_unknown_counts(self):
        data = registry([record("a.h"), record("b.h", size=20), record("b.h", size=16), record("c.h")],
                        issue("a.h:2"), issue("b.h:2"), issue("missing.h:2"),
                        issue("a.h:2", message="hidden"), issue("c.h:2", message="hidden"))
        with tempfile.TemporaryDirectory() as folder:
            source, output = Path(folder) / "input.json", Path(folder) / "output"
            text = json.dumps(data)
            source.write_text(text, encoding="utf-8")
            args = [str(source), "--layout-variants", "--top", "1", "--out", str(output)]
            self.assertEqual(triage.main([*args, "--markdown"]), 0)
            markdown = output.read_text(encoding="utf-8")
            self.assertIn("| 3 | 3 | ? |", markdown)
            self.assertIn("1 unresolved", markdown)
            self.assertIn("1 ambiguous", markdown)
            self.assertNotIn("hidden", markdown)
            self.assertEqual(triage.main([*args, "--json"]), 0)
            result = json.loads(output.read_text(encoding="utf-8"))
            self.assertEqual(source.read_text(encoding="utf-8"), text)
            details = result["layout_variants"]
            self.assertEqual([g["variant_count"] for g in details["groups"]], [None, 1])
            self.assertEqual(details["by_severity"]["error"]["incomplete_groups"], 1)
            self.assertEqual(details["by_severity"]["error"]["multi_variant_groups"], 0)

    def test_input_order_is_irrelevant_and_output_is_independent(self):
        a = record("a.h", bases=["public B"], base_layout=dict(offsets={"B": 0}, vbptrs=[]))
        data = registry([a, record("b.h"), record("c.h"), record("c.h", size=12)],
                        issue("b.h:2"), issue("a.h:2"), issue("c.h:2"))
        first = triage.triage(data, layout_variants=True)
        data["issues"].reverse()
        data["types"]["View"]["definitions"].reverse()
        second = triage.triage(data, layout_variants=True)
        self.assertEqual(triage.compact(first), triage.compact(second))
        self.assertEqual(triage.markdown(first), triage.markdown(second))
        before = triage.compact(first)
        a["base_layout"]["offsets"]["B"] = 4
        self.assertEqual(triage.compact(first), before)


if __name__ == "__main__":
    unittest.main()
