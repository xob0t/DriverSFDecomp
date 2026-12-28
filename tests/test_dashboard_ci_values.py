"""Synthetic compact CI observations, independent of the compiler and capture path."""
from pathlib import Path
import sys
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import generate_dashboard as dashboard


HEADER = "decomp/include/first.h"
FIRST, SECOND = "decomp/src/first.cpp", "decomp/src/second.cpp"
CAPTURE = dict(snapshot_commit="a" * 40, audit_sha256="b" * 64, ci_report_sha256="c" * 64)


def baseline():
    unresolved = {k: {} for k in dashboard.BUCKETS}
    unresolved["import"] = {"_x": [0, 1], "_y": [1]}
    return dict(
        CAPTURE, headers={HEADER: dict(compiled=True, warning_count=1)},
        tus={FIRST: dict(compiled=True, warning_count=0, lnk2005_count=1, unresolved_total=1,
                         readiness="collision"),
             SECOND: dict(compiled=True, warning_count=2, lnk2005_count=1, unresolved_total=2,
                          readiness="collision")},
        headers_compiled=1, headers_failed=0, tus_compiled=2, tus_failed=0, warning_count=3,
        collisions={"_f": dict(kind="strong", files=[FIRST, SECOND])}, lnk2005_count=1,
        strong_duplicates=1, comdat_mismatches=0, unresolved=unresolved, unresolved_total=2,
        unresolved_references=3, unresolved_by_category={k: len(v) for k, v in unresolved.items()},
        link_status="failed", link_lnk2005_count=1, link_unresolved_total=2, gate_findings=[])


def readback(ci):
    root = Path("synthetic")
    files = {FIRST: {}, SECOND: {}}
    snapshot = ci, set(files), dict(CAPTURE, status="measured")
    with patch.object(Path, "rglob", return_value=[root / HEADER]):
        return dashboard.ci_report(root, snapshot, files, dict(CAPTURE, status="measured"))


class CompactCIValues(unittest.TestCase):
    def test_header_and_tu_warnings_are_counted_even_on_failure(self):
        ci = baseline()
        ci["headers"][HEADER]["compiled"] = False
        ci.update(headers_compiled=0, headers_failed=1, gate_findings=[HEADER + " failed w3"])
        result = readback(ci)
        self.assertEqual((result["header_warnings"], result["warning_count"]), (1, 3))
        self.assertEqual(result["gate_findings"], ci["gate_findings"])

    def test_observations_need_boolean_flags_and_nonnegative_integer_counts(self):
        for group, path in (("headers", HEADER), ("tus", SECOND)):
            for field, values in (("compiled", (0, 1, 1.0, "true", None, "missing")),
                                  ("warning_count", (True, -1, 1.0, "1", None, "missing"))):
                for value in values:
                    ci = baseline()
                    row = ci[group][path]
                    if value == "missing":
                        del row[field]
                    else:
                        row[field] = value
                    with self.subTest(group=group, field=field, value=value):
                        with self.assertRaisesRegex(ValueError, "CI observation"):
                            readback(ci)

    def test_dropped_and_mistyped_warning_totals(self):
        for group, path in (("headers", HEADER), ("tus", SECOND)):
            ci = baseline()
            ci[group][path]["warning_count"] = 0
            with self.subTest(group=group), self.assertRaisesRegex(ValueError, "warning_count"):
                readback(ci)
        for change in (dict(warning_count=3.0), dict(header_warnings=0), dict(header_warnings=True)):
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, "warning"):
                readback(dict(baseline(), **change))

    def test_omitted_tu_cannot_drop_its_warnings_even_with_recomputed_totals(self):
        ci = baseline()
        del ci["tus"][SECOND]
        ci.update(collisions={}, link_lnk2005_count=0, link_unresolved_total=1)
        ci["unresolved"]["import"] = {"_x": [0]}
        counts, details = dashboard.ci_rollup(ci)
        ci.update(counts)
        ci["tus"][FIRST].update(details[FIRST])
        self.assertEqual(ci["warning_count"], 1)
        with self.assertRaisesRegex(ValueError, "CI TU inventory"):
            readback(ci)

    def test_collision_requires_distinct_compiled_members(self):
        for members in ([FIRST, FIRST], [FIRST, SECOND, FIRST], [FIRST, HEADER], [FIRST, []],
                        {FIRST: 1, SECOND: 1}, FIRST, None):
            ci = baseline()
            ci["collisions"]["_f"]["files"] = members
            with self.subTest(members=members), self.assertRaisesRegex(ValueError, "collision"):
                dashboard.ci_rollup(ci)
        ci = baseline()
        ci["tus"][FIRST].update(compiled=False, readiness="compile_failed")
        ci.update(tus_compiled=1, tus_failed=1)
        with self.assertRaisesRegex(ValueError, "unresolved reference"):
            dashboard.ci_rollup(dict(ci, collisions={}, link_lnk2005_count=0))
        ci["unresolved"]["import"]["_x"] = [1]
        ci["tus"][FIRST]["unresolved_total"] = 0
        ci["unresolved_references"] = 2
        with self.assertRaisesRegex(ValueError, "collision"):
            readback(ci)

    def test_legacy_comdat_and_link_only_names(self):
        ci = baseline()
        ci["collisions"]["_f"]["kind"] = "comdat_mismatch"
        ci.update(strong_duplicates=0, comdat_mismatches=1,
                  gate_findings=["COFF/link disagreement on unresolved (2): _extra, _x"])
        result = readback(ci)
        self.assertEqual((result["comdat_mismatches"], result["link_unresolved_total"]), (1, 2))

    def test_gate_findings_must_be_a_list_of_messages_even_without_objects(self):
        failed = baseline()
        failed.update(link_status="unknown", link_lnk2005_count="unknown", link_unresolved_total="unknown",
                      collisions={}, unresolved={k: {} for k in dashboard.BUCKETS},
                      gate_findings=["no objects available to link", FIRST + " failed compile"])
        for unit in failed["tus"].values():
            unit["compiled"] = False
        dashboard.ci_rollup(failed)
        for ci in (baseline(), failed):
            for findings in ("bad", {}, None, [1], [""], ["   "], ["one\ntwo"]):
                with self.subTest(link=ci["link_status"], findings=findings):
                    with self.assertRaisesRegex(ValueError, "gate_findings"):
                        dashboard.ci_rollup(dict(ci, gate_findings=findings))

    def test_only_a_complete_disagreement_can_explain_the_link_total(self):
        ci = baseline()
        prefix = "COFF/link disagreement on unresolved "
        ci.update(link_unresolved_total=1, gate_findings=[prefix + "(1): _y"])
        self.assertEqual(readback(ci)["link_unresolved_total"], 1)
        ci["gate_findings"].insert(0, "LINK missing unresolved pairs (1): " + SECOND + " _y")
        self.assertEqual(readback(ci)["gate_findings"], ci["gate_findings"])
        for finding in ("(1)junk", "(1): ", "(1): _x, _y", "(1): _not_in_coff"):
            with self.subTest(finding=finding), self.assertRaises(ValueError):
                readback(dict(ci, gate_findings=[prefix + finding]))
        ci.update(link_unresolved_total=0, gate_findings=[prefix + "(1): _x"] * 2)
        with self.assertRaises(ValueError):
            readback(ci)


if __name__ == "__main__":
    unittest.main()
