"""Small, in-memory UB audit reports. No scanner dependencies or checkout data."""
from collections import Counter
from contextlib import redirect_stderr, redirect_stdout
from copy import deepcopy
import io
import json
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import compare_ub_audits as compare


VA = "0x00401000"
CAST = "int -> float in reinterpret_cast<float *>(p)"
USE = CAST + " dereferenced at line 17"


def finding(rule="cast-view", evidence=CAST, severity="MEDIUM", line=10, va=VA, file="a.cpp"):
    return dict(rule=rule, evidence=evidence, severity=severity, line=line, va=va, file=file)


def boundary(start=0x401000, line=2):
    return dict(va=f"0x{start:08X}", file="a.cpp", line=line, size=12, aot=4,
                end=f"0x{start + 12:08X}", next=f"0x{start + 16:08X}", delta=16, padding=4,
                tail="40 00 01 10 40 00", after="cc cc cc cc",
                table=dict(offset=4, targets=2, alignment=0, map_bytes=0, unknown=0))


def audit(*rows, boundaries=()):
    levels = Counter(row["severity"] for row in rows)
    coverage = {".cpp": 1, ".h": 1, "annotations": 2, "overrides": len(boundaries)}
    return dict(sha256="a" * 64, coverage=coverage, symbols={"full": 2}, parse_errors={},
                severity={s: levels[s] for s in ("CRITICAL", "HIGH", "MEDIUM", "LOW")},
                findings=list(rows), boundaries=list(boundaries))


def cli(*inputs, args=()):
    out, err = io.StringIO(), io.StringIO()
    with patch.object(Path, "read_bytes", side_effect=inputs), redirect_stdout(out), redirect_stderr(err):
        status = compare.main(["before.json", "after.json", *args])
    return status, out.getvalue(), err.getvalue()


class ComparisonTests(unittest.TestCase):
    def test_input_identity_requires_two_matching_digests(self):
        old = audit()
        current = dict(old, input_digest="c" * 64)
        self.assertFalse(compare.compare_audits(old, current)["source_identity_verified"])
        self.assertFalse(compare.compare_audits(current, old)["source_identity_verified"])
        same = compare.compare_audits(current, current)
        self.assertTrue(same["source_identity_verified"])
        self.assertEqual(same["input_digest"], current["input_digest"])
        for invalid in (None, 1, "", "Z" * 64, "d" * 64):
            with self.subTest(invalid=invalid), self.assertRaises(ValueError):
                compare.compare_audits(current, dict(old, input_digest=invalid))

    def test_receiver_evidence_does_not_claim_a_read(self):
        old = audit(finding())
        new = audit(finding("alias", CAST + " used as receiver at line 17"))
        promotion, = compare.compare_audits(old, new)["promotions"]
        self.assertEqual(promotion["action"], "used as receiver")

    def test_finding_order_and_boundary_order_do_not_matter(self):
        rows = [finding(), finding(va=None), finding("union", "inactive", "HIGH")]
        bounds = [boundary(), boundary(0x401010, 20)]
        left = audit(*rows, boundaries=bounds)
        right = audit(*reversed(rows), boundaries=bounds[::-1])
        right["sha256"] = right["sha256"].upper()
        original = deepcopy((left, right))
        result = compare.compare_audits(left, right)
        self.assertEqual((left, right), original)
        self.assertEqual(result["summary"]["unchanged"], 3)
        for key in ("changes", "promotions", "removed", "added"):
            self.assertEqual(result[key], [])
        self.assertFalse(result["source_identity_verified"])
        self.assertEqual(result, json.loads(json.dumps(result)))

    def test_cancel_exact_copies_first_then_preserve_every_same_line_residual(self):
        keep, gone = finding(), finding("alias", "old")
        new = finding("alias", "new")
        lower = finding("alias", "old", "LOW")
        left = audit(keep, gone, gone, gone, finding(va=None))
        right = audit(gone, new, keep, lower, new, finding(va="0x00401010"))
        result = compare.compare_audits(left, right)
        self.assertEqual(result["summary"], dict(unchanged=2, raw_added=4, raw_removed=3,
                                                promotions=0, changed_locations=1, changed_before=2,
                                                changed_after=3, added=1, removed=1))
        change, = result["changes"]
        self.assertEqual((change["file"], change["line"], change["va"]), ("a.cpp", 10, VA))
        self.assertEqual(change["before"], [dict(rule="alias", evidence="old", severity="MEDIUM")] * 2)
        self.assertEqual([d["severity"] for d in change["after"]], ["LOW", "MEDIUM", "MEDIUM"])
        self.assertEqual([d["evidence"] for d in change["after"]], ["old", "new", "new"])
        self.assertEqual(result["added"], [finding(va="0x00401010")])
        self.assertEqual(result["removed"], [finding(va=None)])
        left["findings"].reverse()
        right["findings"].reverse()
        self.assertEqual(result, compare.compare_audits(left, right))

    def test_promotions_require_matching_cast_and_identified_use_even_on_crowded_lines(self):
        other = CAST.replace("(p)", "(q)")
        indexed = finding("alias", other + " indexed at line 12", "HIGH")
        alias = finding("alias", USE)
        extra = finding("alias", "unrelated")
        left = audit(finding(evidence=other), finding(), finding())
        right = audit(extra, alias, indexed, alias)
        result = compare.compare_audits(left, right)
        self.assertEqual(result["added"], [extra])
        self.assertEqual(result["changes"], [])
        self.assertEqual(result["removed"], [])
        self.assertEqual(result["summary"]["promotions"], 3)
        first, second, third = result["promotions"]
        self.assertEqual(first, second)
        self.assertEqual(first, dict(file="a.cpp", line=10, va=VA, action="dereferenced", use_line=17,
                                     before=dict(rule="cast-view", severity="MEDIUM", evidence=CAST),
                                     after=dict(rule="alias", severity="MEDIUM", evidence=USE)))
        self.assertEqual((third["action"], third["use_line"], third["after"]["severity"]), ("indexed", 12, "HIGH"))

    def test_no_promotion_from_proximity_ambiguous_uses_or_reversed_direction(self):
        alias = finding("alias", USE)
        for other in (finding("alias", CAST), finding("alias", USE + " extra"),
                      finding("alias", USE.replace("(p)", "(pp)")), finding("union", USE),
                      finding("alias", USE, va=None), finding("alias", USE, file="b.cpp"),
                      finding("alias", USE, line=11)):
            with self.subTest(other=other):
                result = compare.compare_audits(audit(finding()), audit(other))
                self.assertEqual(result["promotions"], [])
                self.assertEqual(result["summary"]["raw_added"], 1)
        ambiguous = audit(alias, finding("alias", CAST + " indexed at line 11"))
        result = compare.compare_audits(audit(finding()), ambiguous)
        self.assertEqual(result["promotions"], [])
        self.assertEqual(len(result["changes"][0]["after"]), 2)
        reverse = compare.compare_audits(audit(alias), audit(finding()))
        self.assertEqual(reverse["promotions"], [])
        self.assertEqual(reverse["summary"]["changed_locations"], 1)

    def test_existing_alias_or_cast_severity_change_is_not_a_promotion(self):
        view, alias = finding(), finding("alias", USE)
        for left, right in ((audit(view, alias), audit(dict(alias, severity="HIGH"))),
                            (audit(view), audit(dict(view, severity="LOW"), alias))):
            with self.subTest(left=left):
                result = compare.compare_audits(left, right)
                self.assertEqual(result["promotions"], [])
                self.assertEqual(result["summary"]["changed_locations"], 1)


class ValidationTests(unittest.TestCase):
    def test_even_two_identical_partial_reports_are_rejected(self):
        raw = audit(finding())
        for field in raw:
            with self.subTest(missing=field), self.assertRaises(ValueError):
                partial = raw.copy()
                del partial[field]
                compare.compare_audits(partial, partial)
        for field, value in (
            ("sha256", "g" * 64), ("sha256", ""), ("parse_errors", {"a.cpp": 1}), ("parse_errors", []),
            ("coverage", {}), ("coverage", dict(raw["coverage"], annotations=0)),
            ("coverage", dict(raw["coverage"], **{".cpp": True})),
            ("coverage", dict(raw["coverage"], **{".h": 0})),
            ("coverage", dict(raw["coverage"], overrides=-1)),
            ("symbols", {"full": 1}), ("symbols", {"full": 3, "qualified": -1}),
            ("symbols", {"full": True, "qualified": 1}), ("symbols", {"unknown": 2}),
            ("symbols", {"missing": 2}), ("symbols", {"different": 2}),
            ("severity", {"MEDIUM": 1}), ("severity", dict(raw["severity"], MEDIUM=True)),
            ("severity", dict(raw["severity"], HIGH=1, MEDIUM=0)), ("severity", dict(raw["severity"], LOW=0.0)),
            ("findings", {}), ("findings", []), ("findings", [finding(line=True)]),
            ("findings", [finding(line=0)]), ("findings", [finding(va="junk")]),
            ("findings", [finding(file=" ")]), ("findings", [finding(severity="UNKNOWN")]),
            ("findings", [finding(rule="")]), ("findings", [finding(evidence=None)]),
        ):
            with self.subTest(field=field, value=value), self.assertRaises(ValueError):
                invalid = dict(raw, **{field: value})
                compare.compare_audits(invalid, invalid)

    def test_incompatible_but_individually_valid_reports_are_rejected(self):
        raw = audit(boundaries=[boundary()])
        for field, value in (
            ("sha256", "b" * 64), ("coverage", dict(raw["coverage"], **{".cpp": 2})),
            ("symbols", {"qualified": 2}), ("boundaries", [boundary(line=3)]),
            ("boundaries", [dict(boundary(), tail="aa bb cc dd ee ff")]),
        ):
            with self.subTest(field=field), self.assertRaisesRegex(ValueError, "different"):
                compare.compare_audits(raw, dict(raw, **{field: value}))

    def test_override_coverage_and_structure(self):
        for rows in ([boundary(), boundary()], [boundary(), boundary(0x401010)], [{}], [dict(boundary(), size=True)],
                     [dict(boundary(), delta=1)], [dict(boundary(), after="")],
                     [dict(boundary(), table={})], [dict(boundary(), table=dict(boundary()["table"], targets=3))]):
            with self.subTest(rows=rows), self.assertRaises(ValueError):
                invalid = audit(boundaries=rows)
                compare.compare_audits(invalid, invalid)
        partial = audit(boundaries=[boundary()])
        partial["boundaries"].clear()
        with self.assertRaisesRegex(ValueError, "boundaries"):
            compare.compare_audits(partial, partial)

    def test_reported_symbol_failures_need_corresponding_diagnostics(self):
        raw = audit(finding("coff-drift", "wrong name", "CRITICAL"),
                    finding("missing-coff", "no recorded symbol", "HIGH", line=12))
        raw["symbols"] = dict(different=1, missing=1)
        self.assertEqual(compare.compare_audits(raw, raw)["summary"]["unchanged"], 2)
        raw["symbols"] = dict(full=2)
        with self.assertRaisesRegex(ValueError, "COFF"):
            compare.compare_audits(raw, raw)


class CommandTests(unittest.TestCase):
    def test_counts_and_deterministic_json(self):
        before = audit(finding())
        after = audit(finding("union", "inactive", "HIGH", line=14), finding("alias", USE))
        old = json.dumps(before).encode("utf-16")
        new = json.dumps(after).encode()
        status, text, err = cli(old, new)
        self.assertEqual((status, err), (0, ""))
        for label in ("source identity unverified", "HIGH 0 -> 1", "union 0 -> 1",
                      "1 cast-view -> alias", "0 removed, 1 added", "added 1 HIGH union"):
            self.assertIn(label, text)
        status, output, err = cli(old, new, args=["--json"])
        self.assertEqual((status, err), (0, ""))
        self.assertEqual(json.loads(output), compare.compare_audits(before, after))
        after["findings"].reverse()
        self.assertEqual(output, cli(old, json.dumps(after, sort_keys=True).encode(), args=["--json"])[1])

    def test_invalid_input_never_emits_a_partial_comparison(self):
        good = json.dumps(audit()).encode()
        duplicate = good.replace(b'"HIGH": 0', b'"HIGH": 10, "HIGH": 0')
        for bad in (b"[]", b"{", duplicate, b"\xff", FileNotFoundError("missing report"),
                    json.dumps(dict(audit(), parse_errors={"a.cpp": 1})).encode()):
            with self.subTest(bad=bad):
                status, text, err = cli(good, bad, args=["--json"])
                self.assertEqual((status, text), (2, ""))
                self.assertIn("compare_ub_audits", err)
                self.assertNotIn("Traceback", err)


if __name__ == "__main__":
    unittest.main()
