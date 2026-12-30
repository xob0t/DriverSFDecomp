#!/usr/bin/env python3
"""Check the current v4 snapshot and retain exact counts for the reviewed 93-unit build.

The baselines identify the source snapshot that preceded the capture commit.
Review flags and individual COFF observations exist only in the raw reports.
"""
from collections import Counter, defaultdict
import json
from pathlib import Path
import re
import unittest


PROGRESS = Path(__file__).resolve().parents[1] / "progress"
INPUT_DIGEST = "a2df12fbeb4823086f234a6ef16e37b3a37a2be5a28bac9e183611ea4d54e2e6"
STATES = ("verified", "unproven", "failed")

# Shared PE base -> callers that inherit another name's failure -> span bytes.
EXTRA_FAILURES = {
    "0x00DD64C0": {"0x00586140": 84, "0x00729B10": 43, "0x0084BE40": 7},
    "0x00DE45EC": {"0x00591990": 226, "0x007C6BB0": 275},
    "0x00EA5C30": {
        "0x00417220": 89, "0x00660CB0": 68, "0x00681CF0": 68, "0x0074B720": 60,
        "0x007A1650": 147, "0x007A20B0": 91, "0x007A2D30": 153, "0x007A38A0": 96,
        "0x007A3940": 96, "0x007C5D10": 7, "0x00849FF0": 149, "0x00BACCC0": 162,
    },
}


def read_json(path):
    return json.loads((PROGRESS / path).read_text(encoding="utf-8"))


def sum_fields(vectors):
    return tuple(map(sum, zip(*vectors, strict=True)))


def verdict(*vectors):
    if any(v[2] for v in vectors):
        return "failed"
    return "unproven" if any(v[1] for v in vectors) else "verified"


class V4SnapshotTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.reloc = read_json("baselines/reloc-baseline.json")
        cls.ci = read_json("baselines/ci-baseline.json")
        cls.reviewed = INPUT_DIGEST == cls.reloc["input_digest"]
        cls.rows = {va: row for tu in cls.reloc["tus"].values() for va, row in tu["functions"].items()}

    def span(self, callers):
        return len(callers), sum(self.rows[va][0] for va in callers)

    def test_inventory_and_field_totals(self):
        r = self.reloc
        self.assertEqual(r["verifier_version"], 4)
        self.assertEqual(r["snapshot_commit"], self.ci["snapshot_commit"])
        for key in ("pe_sha256", "context_sha256", "tu_sha256", "ci_report_sha256", "audit_sha256"):
            self.assertEqual(r[key], self.ci[key], key)
        paths = set(r["tu_sha256"])
        self.assertEqual(len(paths), r["tu_count"])
        self.assertEqual(paths, set(r["tus"]))
        self.assertEqual(paths, set(self.ci["tus"]))
        self.assertEqual(sum(len(tu["functions"]) for tu in r["tus"].values()), len(self.rows))
        self.assertEqual((r["masked_exact_functions"], r["masked_exact_bytes"]), self.span(self.rows))
        self.assertEqual(r["function_columns"], [
            "bytes", "code_verified", "code_unproven", "code_failed",
            "table_verified", "table_unproven", "table_failed", "vtable_deps",
        ])
        code = sum_fields(row[1:4] for row in self.rows.values())
        # Data initializers are observed per caller. Only vtable providers
        # are counted once across the tree, even when several TUs use one.
        local = sum_fields(row[4:7] for row in self.rows.values())
        self.assertEqual(local[1:], (0, 0), "unproven or failed data initializer")
        slots = sum_fields(r["vtables"].values())
        extra = sum_fields([local, slots])
        for key, totals in (("code_fields", code), ("extra_fields", extra), ("fields", sum_fields([code, extra]))):
            self.assertEqual(r[key], dict(zip(STATES, totals)))
        self.assertEqual(r["field_count"], sum(code) + sum(extra))
        for kind in ("physical", "pe"):
            histogram = r[kind + "_multiplicity"]
            self.assertEqual(sum(count for _, count in histogram), r[kind + "_field_count"])
            self.assertEqual(sum(n * count for n, count in histogram), r["field_count"])
            repeats = Counter(row[-1] for row in r[kind + "_repeats"])
            self.assertEqual(sorted(repeats.items()), [(n, count) for n, count in histogram if n > 1])
        empty = {va for va, row in self.rows.items() if not any(row[1:])}
        self.assertEqual(r["no_relocations"], len(empty))

        if self.reviewed:
            self.assertEqual((len(paths), r["tu_count"]), (93, 93))
            self.assertEqual(self.span(self.rows), (3485, 299951))
            self.assertEqual(code, (8009, 4112, 289))
            self.assertEqual(local, (0, 0, 0))
            self.assertEqual(slots, (137, 790, 619))
            self.assertEqual(r["field_count"], 13956)
            self.assertEqual(r["physical_field_count"], 13926)
            self.assertEqual(r["physical_multiplicity"], [[1, 13901], [2, 20], [3, 5]])
            self.assertEqual(len(r["physical_repeats"]), 25)
            self.assertEqual(r["pe_field_count"], 13714)
            self.assertEqual(self.span(empty), (813, 39900))
            self.assertEqual((r["contradictory_symbols"], r["contradictory_code_symbols"]), (140, 38))

    def test_named_and_address_caller_impact(self):
        r = self.reloc
        tables = r["named_tables"]
        self.assertEqual(set(tables), set(r["vtables"]))
        # A caller may reference several names at one address. Keep every name.
        uses = defaultdict(list)
        for base, names in tables.items():
            self.assertEqual(sum_fields(t["counts"] for t in names.values()), tuple(r["vtables"][base]), base)
            for table in names.values():
                self.assertTrue(table["callers"])
                self.assertEqual(table["callers"], sorted(set(table["callers"])))
                for va in table["callers"]:
                    uses[va].append((base, table["counts"]))
        self.assertLessEqual(set(uses), self.rows.keys())
        code, named, address = {}, {}, {}
        failed_slots = set()
        inherited = defaultdict(dict)
        for va, row in self.rows.items():
            refs = uses.get(va, [])
            self.assertEqual(sorted({base for base, _ in refs}), row[7], va)
            direct = row[1:4]
            code[va] = verdict(direct)
            named[va] = verdict(direct, row[4:7], *(counts for _, counts in refs))
            address[va] = verdict(direct, row[4:7], *(r["vtables"][base] for base in row[7]))
            if any(counts[2] for _, counts in refs):
                failed_slots.add(va)
            if named[va] != address[va]:
                self.assertEqual((named[va], address[va]), ("unproven", "failed"), va)
                for base in row[7]:
                    if r["vtables"][base][2]:
                        inherited[base][va] = row[0]
        changed = {va: named[va] for va in named if named[va] != address[va]}
        self.assertEqual(changed, r["verifier_differences"])
        for key, verdicts, expected in (
            ("code_coverage", code, [(1914, 133159), (1335, 146629), (236, 20163)]),
            ("verifier_coverage", named, [(1849, 129536), (1249, 139285), (387, 31130)]),
            ("coverage", address, [(1849, 129536), (1232, 137464), (404, 32951)]),
        ):
            for state, totals in zip(STATES + ("unknown",), expected + [(0, 0)]):
                actual = self.span({va for va, result in verdicts.items() if result == state})
                if self.reviewed:
                    self.assertEqual(actual, totals, (key, state))
                self.assertEqual(r[key][state], dict(funcs=actual[0], bytes=actual[1]))

        if self.reviewed:
            self.assertEqual((len(tables), sum(map(len, tables.values()))), (280, 326))
            self.assertEqual(self.span(uses), (390, 30813))
            self.assertEqual(sum(map(len, uses.values())), 624)
            self.assertEqual(inherited, EXTRA_FAILURES)
            self.assertEqual(self.span(changed), (17, 1821))
            self.assertEqual(sum(bool(changed.keys() & tu["functions"].keys()) for tu in r["tus"].values()), 14)
            self.assertEqual(self.span(failed_slots), (209, 16108))
            self.assertEqual(self.span({va for va in failed_slots if code[va] == "failed"}), (58, 5141))
            self.assertEqual(self.span({va for va in failed_slots if code[va] != "failed"}), (151, 10967))

    def test_ci_names_and_referrers(self):
        ci = self.ci
        paths = sorted(ci["tus"])
        for group in ("headers", "tus"):
            compiled = sum(u["compiled"] for u in ci[group].values())
            self.assertEqual(compiled, ci[group + "_compiled"])
            self.assertEqual(len(ci[group]) - compiled, ci[group + "_failed"])
        warnings = sum(u["warning_count"] for group in ("headers", "tus") for u in ci[group].values())
        self.assertEqual(ci["warning_count"], warnings)
        counts = {key: len(names) for key, names in ci["unresolved"].items()}
        self.assertEqual(counts, ci["unresolved_by_category"])
        names, refs = set(), Counter()
        for bucket in ci["unresolved"].values():
            self.assertTrue(names.isdisjoint(bucket))
            names.update(bucket)
            for name, indices in bucket.items():
                self.assertEqual(indices, sorted(set(indices)), name)
                self.assertTrue(indices and 0 <= indices[0] <= indices[-1] < len(paths), name)
                refs.update(indices)
        self.assertEqual((ci["unresolved_total"], ci["unresolved_references"]), (len(names), sum(refs.values())))
        self.assertEqual(ci["link_unresolved_total"], len(names))
        for i, path in enumerate(paths):
            self.assertEqual(ci["tus"][path]["unresolved_total"], refs[i], path)

        if self.reviewed:
            self.assertEqual((ci["tus_compiled"], ci["headers_compiled"]), (93, 110))
            self.assertEqual((ci["tus_failed"], ci["headers_failed"]), (0, 0))
            self.assertEqual(len(ci["headers"]), 110)
            for group, warnings in (("headers", 13), ("tus", 32)):
                self.assertTrue(all(u["compiled"] for u in ci[group].values()))
                self.assertEqual(sum(u["warning_count"] for u in ci[group].values()), warnings)
            self.assertEqual(ci["warning_count"], 45)
            self.assertEqual(ci["link_status"], "failed")
            self.assertEqual((ci["link_lnk2005_count"], ci["collisions"], ci["gate_findings"]), (0, {}, []))
            self.assertEqual((ci["lnk2005_count"], ci["strong_duplicates"], ci["comdat_mismatches"]), (0, 0, 0))
            self.assertEqual(counts, {"matched_va_mismatch": 279, "unmatched_native": 2165,
                                      "import": 284, "synthetic": 135})
            self.assertEqual((len(names), sum(refs.values())), (2863, 3724))

    def test_dashboard_displays_compact_results(self):
        report = read_json("dashboard.json")
        reloc, ci = report["relocations"], report["ci"]
        for part in (reloc, ci):
            self.assertEqual(part["snapshot_commit"], self.reloc["snapshot_commit"])
            self.assertEqual(part["status"], "measured")
            for key in ("audit_sha256", "ci_report_sha256"):
                self.assertEqual(part[key], self.reloc[key])
        html = (PROGRESS / "dashboard.html").read_text(encoding="utf-8")
        embedded = re.search(r'<script id="report" type="application/json">(.*?)</script>', html, re.S)
        self.assertIsNotNone(embedded)
        self.assertEqual(json.loads(embedded[1]), report)
        summary = report["summary"]
        self.assertEqual(summary["landed_tus"], len(self.reloc["tus"]))
        self.assertEqual(reloc["covered_tus"], len(self.reloc["tus"]))
        self.assertEqual(ci["header_warnings"], sum(u["warning_count"] for u in self.ci["headers"].values()))
        self.assertEqual((summary["exact_match_funcs"], summary["matched_span_bytes"]), self.span(self.rows))
        if self.reviewed:
            self.assertEqual((summary["landed_tus"], reloc["covered_tus"]), (93, 93))
            self.assertEqual((reloc["verified_pct_funcs"], reloc["verified_pct_bytes"]), (10.136, 3.1462))
            self.assertEqual((ci["compile_pct"], ci["header_warnings"]), (100.0, 13))
        for key in ("coverage", "verifier_coverage", "code_coverage", "verifier_differences",
                    "fields", "code_fields", "extra_fields", "field_count", "no_relocations",
                    "physical_field_count", "pe_field_count",
                    "contradictory_symbols", "contradictory_code_symbols", "input_digest", "verifier_version"):
            self.assertEqual(reloc[key], self.reloc[key], key)
        for key in ("headers_compiled", "tus_compiled", "headers_failed", "tus_failed", "warning_count",
                    "link_status", "link_unresolved_total", "link_lnk2005_count", "unresolved_total",
                    "unresolved_references", "unresolved_by_category", "lnk2005_count", "strong_duplicates",
                    "comdat_mismatches", "gate_findings"):
            self.assertEqual(ci[key], self.ci[key], key)
        self.assertEqual(ci["unresolved"], {k: sorted(v) for k, v in self.ci["unresolved"].items()})
        files = {tu["file"]: tu for group in report["subsystems"] for tu in group["tus"]}
        self.assertEqual(len(files), sum(len(group["tus"]) for group in report["subsystems"]))
        self.assertEqual(set(files), set(self.reloc["tus"]))
        for path, tu in files.items():
            self.assertEqual(tu["ci"], self.ci["tus"][path], path)
            self.assertEqual(tu["relocations"], self.reloc["tus"][path]["coverage"], path)
            rows = self.reloc["tus"][path]["functions"]
            self.assertEqual((tu["matched_funcs"], tu["matched_bytes"]), self.span(rows), path)
            failed = sorted(va for va, row in rows.items()
                            if row[3] or row[6] or any(self.reloc["vtables"][base][2] for base in row[7]))
            self.assertEqual(tu["failed_vas"], failed, path)


if __name__ == "__main__":
    unittest.main()
