"""Offline SIZE reports whose individual rows balance but contradict the probe."""
import json
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_decomp_quality as quality


CALLER = "0x00401000"
OTHER = "0x00401100"
TARGET = "0x00402AB0"


def caller(count, tail=TARGET):
    return 10, dict(code=10, gap=2, pad=6, tail=tail, target_bytes=count, aot=8 + count)


class BoundaryIntegrityTests(unittest.TestCase):
    def check_report(self, entries, rejected=()):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            for folder in ("decomp/src", "builds", "tools", "progress", "docs"):
                (root / folder).mkdir(parents=True)
            source = "decomp/src/demo.cpp"
            lines = ['#include "demo.h"']
            records, rows, sizes = {}, {}, {}
            for i, (va, (size, row)) in enumerate(entries.items()):
                lines.extend([f"// FUNCTION: DRIVER {va} SIZE {size}", f"void f{i}() {{}}"])
                records[va] = dict(va=va, file=source, exact=True, byte_diffs=0,
                                   orig_size=size, compiled_size=size)
                rows[va] = row
                sizes[va] = row["aot"]
            (root / source).write_text("\n".join(lines) + "\n")
            (root / "decomp/src/demo.h").write_text("#pragma once\n")
            (root / "progress/matches.json").write_text(json.dumps(dict(functions=records)))
            index = root / "index.json"
            index.write_text(json.dumps(dict(functions={k: dict(size=v) for k, v in sizes.items()})))
            (root / quality.REMOTE).write_text("synthetic probe")
            manifest = dict(sha256=quality.digest("fixture"))
            (root / "builds/pc-1.04.json").write_text(json.dumps(manifest))
            proof = dict(**manifest, functions=rows, probe=quality.digest("synthetic probe"),
                         index=quality.digest(json.dumps(sizes, sort_keys=True)))
            (root / quality.PROOF).write_text(json.dumps(proof))
            note = f"## Matching notes\n| {' '.join(entries)} | f | demo.cpp | Measured extents |\n"
            registry = "\n".join(quality.registry(quality.audit(root, index)))
            (root / quality.LOG).write_text(note + registry + "\n")
            report = quality.audit(root, index)

        expected = {va: va not in rejected for va in entries}
        self.assertEqual({r["va"]: r["verified"] for r in report["boundaries"]}, expected)
        self.assertEqual(report["totals"]["verified"], sum(expected.values()))
        self.assertEqual(report["boundary_totals"]["span_bytes"],
                         sum(entries[va][0] for va in entries if expected[va]))
        self.assertEqual({i["kind"] for i in report["issues"]}, {"boundary"} if rejected else set())

    def test_local_bytes_exclude_external_targets_and_padding(self):
        rows = [dict(file="a", verified=True, size=16, code=11, gap=2, table=4, pad=0, aot=9),
                dict(file="a", verified=True, size=10, **caller(14)[1]),
                dict(file="b", verified=True, size=6, code=6, aot=None, pad=10),
                dict(file="c", verified=False, size=20)]
        self.assertEqual(quality.boundary_totals(rows), dict(
            files=2, indexed=2, indexed_bytes=31, unindexed_bytes=6, span_bytes=32,
            reachable_bytes=23, gap_bytes=4, alignment_bytes=1, table_bytes=4,
            pad_bytes=16, target_bytes=14))

    def test_tail_counts_reachable_target_bytes_only(self):
        # The target spans 16 bytes, 14 reachable, of which only 12 are indexed.
        target = (16, dict(code=16, gap=2, pad=0, aot=12))
        self.check_report({CALLER: caller(14), TARGET: target})
        for count in (12, 16):
            with self.subTest(count=count):
                self.check_report({CALLER: caller(count), TARGET: target}, {CALLER})

    def test_tail_cannot_itself_have_a_switch_or_external_tail(self):
        switch = (16, dict(code=12, table=4, pad=0, aot=12))
        for count, target in ((12, switch), (8, caller(14, "0x00405000"))):
            with self.subTest(target=target):
                self.check_report({CALLER: caller(count), TARGET: target}, {CALLER})

    def test_shared_tail_without_direct_measurement_requires_consensus(self):
        self.check_report({CALLER: caller(14), OTHER: caller(14, TARGET.lower())})
        self.check_report({CALLER: caller(14), OTHER: caller(16, TARGET.lower())}, {CALLER, OTHER})

    def test_each_probe_window_must_fit_code_data_and_padding(self):
        self.check_report({CALLER: (4096, dict(code=4096, aot=4095, pad=0))})
        self.check_report({CALLER: caller(4096)})  # Separate window, combined AOT exceeds 4 KiB.
        for va, entry in (
            (CALLER, (4097, dict(code=4097, aot=4095, pad=15))),
            (CALLER, (4100, dict(code=4095, table=4, aot=4095, pad=12))),
            ("0x00401001", (4096, dict(code=4096, aot=4095, pad=15))),
            (CALLER, caller(4097)),
        ):
            with self.subTest(va=va, entry=entry):
                self.check_report({va: entry}, {va})


if __name__ == "__main__":
    unittest.main()
