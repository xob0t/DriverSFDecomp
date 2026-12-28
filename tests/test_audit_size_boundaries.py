"""SIZE accounting on synthetic source, progress and metadata. No PE or decoder."""
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_decomp_quality as quality


START = "0x004010A0"
NEXT = "0x004010B0"
BODY = dict(code=16, aot=16, pad=0)


class BoundaryTests(unittest.TestCase):
    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name)
        self.index = self.root / "index.json"
        self.progress = self.root / "progress/matches.json"
        self.snapshot = self.root / quality.PROOF
        for folder in ("decomp/src", "decomp/include", "builds", "tools", "progress", "docs"):
            (self.root / folder).mkdir(parents=True)
        (self.root / quality.REMOTE).write_text("synthetic probe", encoding="utf-8")
        (self.root / "builds/pc-1.04.json").write_text('{"sha256":"fixture"}')
        (self.root / "decomp/include/demo.h").write_text("#pragma once\n")
        self.markers((START, 16))
        self.proof({START: BODY})

    def markers(self, *entries):
        path = "decomp/src/demo.cpp"
        lines = ['#include "demo.h"']
        records = {}
        for i, (va, size) in enumerate(entries):
            suffix = "" if size is None else f" SIZE {size}"
            lines.extend([f"// FUNCTION: DRIVER {va}{suffix}", f"void demo{i}() {{}}"])
            key = quality.address(int(va, 16))
            length = 16 if size is None else size
            records[key] = dict(va=key, file=path, exact=True, byte_diffs=0,
                                orig_size=length, compiled_size=length)
        (self.root / path).write_text("\n".join(lines) + "\n")
        self.progress.write_text(json.dumps(dict(functions=records)))

    def proof(self, rows, index=None):
        proof = dict(sha256="fixture", probe=quality.digest("synthetic probe"), functions=rows)
        if index is not None:
            self.index.write_text(json.dumps(dict(functions={k: dict(size=v) for k, v in index.items()})))
            proof["index"] = quality.digest(json.dumps(index, sort_keys=True))
        self.snapshot.write_text(json.dumps(proof))

    def audit(self):
        # Only the temporary root and explicit synthetic index can be consulted.
        return quality.audit(self.root, self.index)

    def test_conflicting_markers_cannot_hide_an_override_or_select_a_winner(self):
        for first, last in ((16, None), (None, 16), (12, 16), (16, 12)):
            with self.subTest(first=first, last=last):
                self.markers((START.lower(), first), (START, last))
                report = self.audit()
                self.assertEqual(report["totals"]["overrides"], 1)
                self.assertEqual(report["totals"]["verified"], 0)
                self.assertTrue(any(i["kind"] == "boundary" and "conflict" in i["message"].lower()
                                    for i in report["issues"]))

    def test_duplicate_owners_never_double_count_a_span(self):
        self.markers((START, 16), (START.lower(), 16))
        report = self.audit()
        self.assertIn("duplicate", {i["kind"] for i in report["issues"]})
        self.assertEqual(report["counts"]["size"], 2)
        self.assertEqual(report["totals"]["overrides"], 1)
        self.assertEqual(report["totals"]["verified"], 0)

    def test_unindexed_entries_and_exact_end(self):
        for size in (16, 17):
            with self.subTest(size=size):
                self.markers((NEXT, None), (START, size))
                self.proof({START: dict(code=size, pad=(-size) % 16, aot=None)})
                report = self.audit()
                self.assertEqual(report["totals"]["verified"], int(size == 16))
                self.assertEqual([i["message"].split()[-1] for i in report["issues"]
                                  if i["kind"] == "boundary"], [] if size == 16 else [NEXT])

    def test_adjacent_switch_and_caller_ignore_tail_and_padding(self):
        self.markers((START, 16), (NEXT, 10))
        self.proof({START: dict(code=11, gap=1, table=4, aot=10, pad=0),
                    NEXT: dict(code=10, gap=2, tail="0x00403000", target_bytes=20, aot=28, pad=6)},
                   {START: 10, NEXT: 28, "0x004010BA": 1})
        note = f"## Matching notes\n| {START} {NEXT} | demo | demo.cpp | Switch and external tail |\n"
        (self.root / quality.LOG).write_text(note + "\n".join(quality.registry(self.audit())) + "\n")
        report = self.audit()
        self.assertFalse(report["issues"])
        self.assertEqual(report["totals"]["verified"], 2)

    def test_ordinary_spans_also_stop_at_next_marker(self):
        self.snapshot.unlink()
        self.markers((START, None), (NEXT, None))
        self.assertFalse(self.audit()["issues"])
        self.markers((START, None), ("0x004010AF", None))
        issue, = self.audit()["issues"]
        self.assertEqual(issue["kind"], "boundary")
        self.assertIn("0x004010AF", issue["message"])

    def test_match_record_required_even_when_probe_and_marker_agree(self):
        record = json.loads(self.progress.read_text())["functions"][START]
        for rows in ({}, {START: None}, {START: dict(record, compiled_size=15)},
                     {START: dict(record, orig_size=17, compiled_size=17)}):
            with self.subTest(rows=rows):
                self.progress.write_text(json.dumps(dict(functions=rows)))
                report = self.audit()
                self.assertEqual(report["totals"]["verified"], 0)
                self.assertIn("progress", {i["kind"] for i in report["issues"]})

    def test_progress_only_start_and_conflicting_key_aliases(self):
        record = json.loads(self.progress.read_text())["functions"][START]
        rows = {START: record, "0x004010AF": dict(record, va="0x004010AF")}
        self.progress.write_text(json.dumps(dict(functions=rows)))
        self.assertEqual(self.audit()["totals"]["verified"], 0)
        rows[START.lower()] = record
        self.progress.write_text(json.dumps(dict(functions=rows)))
        with self.assertRaisesRegex(ValueError, "duplicate progress VA"):
            self.audit()

    def test_index_only_overlap_and_exact_end(self):
        for entry in ("0x004010AF", NEXT):
            with self.subTest(entry=entry):
                self.proof({START: BODY}, {START: 16, entry: 4})
                self.assertEqual(self.audit()["totals"]["verified"], int(entry == NEXT))

    def test_missing_snapshot_row_and_explicit_aot_absence(self):
        self.snapshot.unlink()
        report = self.audit()
        self.assertEqual(report["evidence"], "missing")
        self.assertEqual(report["totals"]["verified"], 0)
        for rows in ({}, {START: dict(code=16, pad=0)}, {START: None}, {START: [1]}):
            with self.subTest(rows=rows):
                self.proof(rows)
                self.assertEqual(self.audit()["totals"]["verified"], 0)
        self.proof({START: dict(BODY, aot=None)}, {})
        self.assertEqual(self.audit()["totals"]["verified"], 1)

    def test_proof_cannot_replace_source_fields(self):
        self.proof({START: dict(BODY, size=1, va=NEXT, file="wrong", line=93, verified=True)})
        row, = self.audit()["boundaries"]
        self.assertEqual((row["va"], row["size"], row["file"], row["line"]),
                         (START, 16, "decomp/src/demo.cpp", 2))
        self.assertFalse(row["verified"])

    def test_va_aliases_and_duplicate_json_keys(self):
        self.proof({START.lower(): BODY})
        row, = self.audit()["boundaries"]
        self.assertEqual(row["va"], START)
        self.assertTrue(row["verified"])
        self.proof({START: BODY, START.lower(): dict(BODY, code=12)})
        with self.assertRaisesRegex(ValueError, "duplicate"):
            self.audit()
        self.proof({START: BODY})
        self.snapshot.write_text(self.snapshot.read_text().replace('"code": 16', '"code": 1, "code": 16'))
        with self.assertRaisesRegex(ValueError, "duplicate"):
            self.audit()

    def test_index_rejects_ambiguous_invalid_or_untyped_evidence(self):
        for rows in ({START: {"size": 1}, "0x4010a0": {"size": 16}},
                     {START: {"size": 16, "va": NEXT}}, {"-1": {"size": 16}},
                     {"0x100000000": {"size": 1}}, {START: None}, {START: {}},
                     *({START: {"size": size}} for size in (True, 1.0, "1", None, -1, 0))):
            with self.subTest(rows=rows):
                self.index.write_text(json.dumps(dict(functions=rows)))
                with self.assertRaises(ValueError):
                    quality.aot_sizes(self.index)

    def test_stale_index_fingerprint_cannot_verify_unchanged_row(self):
        self.proof({START: BODY}, {START: 16})
        self.index.write_text(json.dumps(dict(functions={START: dict(size=16), NEXT: dict(size=16)})))
        report = self.audit()
        self.assertIn("aot", {item["kind"] for item in report["issues"]})
        self.assertEqual(report["totals"]["verified"], 0)

    def test_reject_malformed_envelopes(self):
        for value in (None, [], {}, {"functions": []}, {"functions": {"0x100000000": BODY}}):
            with self.subTest(value=value):
                self.snapshot.write_text(json.dumps(value))
                with self.assertRaises(ValueError):
                    self.audit()

    def test_unaligned_padding_and_address_space_end(self):
        self.assertFalse(quality.boundary_error(5, dict(code=5, aot=5, pad=10), 0x004010A1))
        self.assertTrue(quality.boundary_error(5, dict(code=5, aot=5, pad=11), 0x004010A1))
        self.assertFalse(quality.boundary_error(16, BODY, 0xFFFFFFF0))
        self.assertTrue(quality.boundary_error(17, dict(code=17, aot=17, pad=15), 0xFFFFFFF0))

    def test_stale_rows_reported_in_order_without_adding_coverage(self):
        self.proof({"0x004010D0": BODY, START: BODY, NEXT: BODY})
        report = self.audit()
        self.assertEqual(report["totals"]["verified"], 1)
        errors = [i["message"] for i in report["issues"] if i["kind"] == "boundary"]
        self.assertEqual(errors, [f"Stale boundary {NEXT}", "Stale boundary 0x004010D0"])

    def test_invalid_gaps_and_tail_accounting(self):
        for changes in (dict(gap=1), dict(gap=1, aot=17, tail=NEXT, target_bytes=1),
                        dict(aot=17, tail=START, target_bytes=1),
                        dict(aot=17, tail="0x004010B1", target_bytes=1),
                        dict(tail=NEXT, target_bytes=1), dict(aot=None, tail=NEXT, target_bytes=1),
                        dict(aot=17, tail=NEXT, target_bytes=True)):
            with self.subTest(changes=changes):
                self.proof({START: BODY | changes})
                self.assertEqual(self.audit()["totals"]["verified"], 0)
        self.assertTrue(quality.boundary_error(16, dict(code=12, table=4, aot=16, pad=0)))


if __name__ == "__main__":
    unittest.main()
