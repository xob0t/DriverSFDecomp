"""Offline registry review fixtures with no compiler dependency."""
from collections import Counter
from contextlib import redirect_stderr, redirect_stdout
from copy import deepcopy
from io import StringIO
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import reconcile_registry as review


def view(path, spelling="Engine", **attrs):
    field = dict(name="item", type="Callback", offset=0, size=4, line=5)
    return dict(dict(name=spelling, path=path, line=2, kind="struct", fields=[field],
                     methods=[], bases=[], size=4, align=4), **attrs)


def finding(path="a.h", **attrs):
    return dict(dict(code="engine.type", severity="error", location=path + ":5",
                     type="Engine", canonical="Engine", field="item", offset=0,
                     reference="symbols/fields.jsonl:1", message="item vs handle"), **attrs)


def registry(views, issues):
    symbols = [dict(owner="Engine", name="handle", type="Handle", offset=0, size=4, line=1)]
    return dict(version=1, target="i686-pc-windows-msvc",
                types=dict(Engine=dict(definitions=views, symbols=symbols)),
                summary=dict(errors=sum(r["severity"] == "error" for r in issues),
                             warnings=sum(r["severity"] == "warning" for r in issues),
                             counts=dict(Counter(r["code"] for r in issues)), definitions=len(views)),
                issues=issues)


def odr(a, b, **attrs):
    row = dict(type="Engine", location="a.h:2", sites=["a.h:2", "b.h:2"], code="odr.layout",
               severity="error", differences=["fields"], message="different definitions")
    row.update(attrs)
    return review.reconcile(registry([a, b], [row]))["rows"][0]


class ReconciliationTests(unittest.TestCase):
    def test_every_occurrence_has_one_role_and_original_provenance(self):
        rows = [finding(), finding(), finding("b.h"), finding(code="engine.size", message="4 vs 8")]
        r = registry([view("a.h"), view("b.h")], rows)
        before = deepcopy(r)
        result = review.reconcile(r)
        self.assertEqual(r, before)
        self.assertEqual(result["summary"]["groups"], 2)
        self.assertEqual(result["summary"]["causes"], 1)
        self.assertEqual(result["by_owner"]["Engine"]["rows"], 4)
        self.assertEqual(result["by_owner"]["Engine"]["cause_severity"], {"error": 1})
        self.assertEqual(next(iter(result["causes"].values()))["rows"], [0, 1, 2, 3])
        self.assertEqual([row["issue"] for row in result["rows"]], rows)
        self.assertEqual([row["role"] for row in result["rows"]],
                         ["first", "repeat", "repeat", "additional-diagnostic"])

    def test_structural_variants_keep_distinct_causes(self):
        for change in (dict(methods=["static run void ()"]), dict(kind="class"), dict(size=8),
                       dict(integer_typedefs={"item": "unsigned int"})):
            with self.subTest(change=change):
                r = registry([view("a.h"), view("b.h", **change)], [finding(), finding("b.h")])
                self.assertEqual(review.reconcile(r)["summary"]["causes"], 2)
        for change in (dict(type="OtherCallback"), dict(bit_offset=2, width=4),
                       dict(type_shape=["POINTER", "FUNCTIONPROTO"]),
                       dict(members=[dict(name="other", offset=0, size=4, type="int", line=6)])):
            with self.subTest(change=change):
                b = view("b.h")
                b["fields"][0].update(change)
                r = registry([view("a.h"), b], [finding(), finding("b.h")])
                self.assertEqual(review.reconcile(r)["summary"]["causes"], 2)

    def test_spelling_reference_and_member_identity_survive_grouping(self):
        r = registry([view("a.h"), view("b.h", "EngineDirectory")],
                     [finding(), finding("b.h", type="EngineDirectory"),
                      finding(reference="symbols/fields.jsonl:2"), finding(field="neighbour")])
        r["types"]["Engine"]["symbols"].append(dict(r["types"]["Engine"]["symbols"][0], line=2))
        result = review.reconcile(r)
        self.assertEqual(result["summary"]["causes"], 4)
        self.assertEqual(result["rows"][-1]["evidence"]["reason"], "missing declaration")

    def test_incomplete_and_ambiguous_owners_are_site_local(self):
        for views in ([view("a.h", size=None), view("b.h", size=None)],
                      [view("a.h"), view("a.h"), view("b.h")]):
            result = review.reconcile(registry(views, [finding(), finding("b.h")]))
            self.assertEqual(result["summary"]["causes"], 2)
            self.assertIn("reason", result["rows"][0]["evidence"])

    def test_same_line_multiple_reference_operands_are_not_merged(self):
        r = registry([view("a.h"), view("b.h")], [finding(), finding("b.h")])
        r["types"]["Engine"]["symbols"].append(dict(r["types"]["Engine"]["symbols"][0], name="alias"))
        index = review.reconcile(r)
        self.assertEqual(index["summary"]["causes"], 2)
        self.assertEqual(index["summary"]["site_local"], {"ambiguous or missing reference": 2})

    def test_odr_distinguishes_storage_from_opaque_and_typedef_views(self):
        a, b = view("a.h"), view("b.h")
        b["fields"][0]["offset"] = 8
        result = odr(a, b)
        self.assertEqual(result["evidence"]["differing_members"], {"item": {"offset": [0, 8]}})
        self.assertEqual(result["disposition"], "shared-member-storage-disagreement")
        b["fields"][0]["name"] = "other"
        self.assertEqual(odr(a, b)["disposition"], "other-layout-disagreement")
        b["fields"].clear()
        self.assertEqual(odr(a, b)["disposition"], "opaque-view-present")
        b = dict(name="Engine", kind="typedef", target="Owner<Engine>", path="b.h", line=2)
        self.assertEqual(odr(a, b)["disposition"], "mixed-typedef-and-record")

    def test_same_line_record_and_member_resolve_by_operand_kind(self):
        ref = view("types/include/E.h", "dsf_Engine", line=5)
        findings = [finding(reference="types/include/E.h:5"),
                    finding(code="layout.size", location="a.h:2", reference="types/include/E.h:5")]
        r = registry([view("a.h"), ref], findings)
        original = review.reconcile(r)
        self.assertEqual(original["summary"]["site_local"], {})
        ref["integer_typedefs"] = {"item": "unsigned int"}
        delta = review.compare(original, review.reconcile(r))
        self.assertEqual(delta["trace"]["statuses"], {"cause-changed": 2})

    def test_padding_ranges_remain_in_layout_without_a_named_storage_claim(self):
        a, b = view("a.h"), view("b.h")
        for d, n in ((a, 12), (b, 32)):
            d["fields"].append(dict(name="m_padC0", offset=192, size=n, line=6, type=f"char[{n}]"))
        self.assertEqual(odr(a, b)["disposition"], "other-layout-disagreement")
        issues = [finding(), finding("b.h")]
        self.assertEqual(review.reconcile(registry([a, b], issues))["summary"]["causes"], 2)

    def test_trace_conserves_duplicate_rows_across_reordering_and_replacement(self):
        a = registry([view("a.h")], [finding(), finding(), finding(message="original")])
        b = registry([view("a.h")], [finding(message="replacement"), finding(), finding()])
        delta = review.compare(review.reconcile(a), review.reconcile(b))
        self.assertEqual([r["after"] for r in delta["trace"]["before"]], [1, 2, None])
        self.assertEqual(delta["trace"]["introduced"], [0])
        self.assertEqual(delta["trace"]["statuses"], {"retained": 2, "retired": 1})
        self.assertEqual(len(delta["changed"]), 1)
        b["types"]["Engine"]["symbols"][0]["size"] = 8
        trace = review.compare(review.reconcile(a), review.reconcile(b))["trace"]
        self.assertEqual(trace["statuses"], {"retired": 3})
        self.assertEqual(trace["introduced"], [0, 1, 2])

    def test_mixed_severity_comparison_keeps_each_dimension(self):
        r = registry([view("a.h")], [finding(code="engine.name", severity="warning"), finding()])
        report = review.reconcile(r)
        self.assertEqual(report["summary"]["row_severity"], {"error": 1, "warning": 1})
        self.assertEqual(report["summary"]["cause_severity"], {"error": 1})
        r["issues"].reverse()
        self.assertEqual(review.compare(report, review.reconcile(r))["changed"], [])

    def test_same_counts_hide_replaced_evidence_and_changed_multiplicity(self):
        r = registry([view("a.h")], [finding()])
        original = review.reconcile(r)
        r["types"]["Engine"]["symbols"][0]["type"] = "Other"
        delta = review.compare(original, review.reconcile(r))
        self.assertEqual((len(delta["added"]), len(delta["removed"])), (1, 1))
        more = review.reconcile(registry([view("a.h")], [finding(), finding()]))
        self.assertEqual(len(review.compare(original, more)["changed"]), 1)
        more["target"] = "another ABI"
        with self.assertRaisesRegex(ValueError, "targets"):
            review.compare(original, more)

    def test_reject_stale_inventory_or_row_totals(self):
        for change in (dict(errors=True), dict(definitions=0), dict(symbols=2), dict(counts={})):
            r = registry([view("a.h")], [finding()])
            r["summary"].update(change)
            with self.subTest(change=change), self.assertRaises(ValueError):
                review.reconcile(r)

    def test_readback_rejects_dropped_or_reassigned_occurrences(self):
        with tempfile.TemporaryDirectory() as tmp, redirect_stdout(StringIO()), redirect_stderr(StringIO()):
            raw, index = Path(tmp)/"raw.json", Path(tmp)/"review.json"
            raw.write_text(json.dumps(registry([view("a.h")], [finding(), finding()])))
            self.assertEqual(review.main([str(raw), "--out", str(index)]), 0)
            args = [str(raw), "--verify", str(index)]
            self.assertEqual(review.main(args), 0)
            original = index.read_bytes()
            for mutate in (lambda x: x["rows"].pop(), lambda x: x["rows"][0].update(index=False),
                           lambda x: x["rows"][1].update(role="first"),
                           lambda x: next(iter(x["causes"].values()))["rows"].reverse()):
                data = json.loads(original)
                mutate(data)
                index.write_text(json.dumps(data))
                with self.assertRaises(SystemExit):
                    review.main(args)
            with self.assertRaises(SystemExit):
                review.main([str(raw), "--out", str(raw)])


if __name__ == "__main__":
    unittest.main()
