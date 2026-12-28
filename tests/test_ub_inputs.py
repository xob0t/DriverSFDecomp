"""Synthetic input checks for the UB audit. Never open a PE or start a scan."""
import contextlib
import io
import json
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import audit_ub_false_positives as audit


VA = "0x004010AB"
SHA = "ab" * 32
INDEX = dict(va=VA, rva="0x0010AB", size=1)
MATCH = dict(va=VA, file="decomp/src/a.cpp", symbol="_f", orig_size=1,
             compiled_size=1, exact=True, byte_diffs=0)
FIELD = dict(struct_name="Foo", name="x", offset="0x0", size=4)


class InputTests(unittest.TestCase):
    def setUp(self):
        self.root = Path(self.enterContext(tempfile.TemporaryDirectory()))
        self.manifest = self.root / "builds/pc-1.04.json"
        self.aot = self.root / "index.json"
        self.progress = self.root / "progress/matches.json"
        self.fields = self.root / "symbols/fields.jsonl"
        self.header = self.root / "types/include/portable.h"
        self.exe = self.root / "unused"
        self.write(self.manifest, dict(sha256=SHA, pe=dict(image_base="0x400000")))
        self.write(self.aot, dict(functions={VA: INDEX}))
        self.write(self.progress, dict(functions={VA: MATCH}))
        self.write(self.fields, FIELD)
        self.write(self.header, "struct Foo { int x; };")
        self.image = self.enterContext(patch.object(audit, "Image"))
        self.checker = self.enterContext(patch.object(audit, "Audit"))
        self.result = dict(coverage={".cpp": 1, ".h": 1, "annotations": 1})
        self.checker.return_value.run.return_value = self.result

    def write(self, path, value):
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(value if isinstance(value, str) else json.dumps(value), encoding="utf-8")

    def check(self):
        return audit.run(self.root, self.exe, self.aot)

    def reject(self, path, value, message="."):
        original = path.read_text(encoding="utf-8")
        self.write(path, value)
        try:
            with self.assertRaisesRegex(ValueError, message):
                self.check()
            self.image.assert_not_called()
            self.checker.assert_not_called()
        finally:
            self.write(path, original)

    def test_normalization_sparse_index_and_nonexact_evidence(self):
        self.write(self.manifest, "\ufeff" + json.dumps(dict(sha256=SHA)))
        self.write(self.aot, dict(functions={"0X4010ab": INDEX, "0x4010b0": dict(size=7, ok=False)}))
        partial = MATCH | dict(rva="0X10ab", exact=False, compiled_size=2, byte_diffs=1)
        unindexed = {k: v for k, v in MATCH.items() if k != "va"}
        self.write(self.progress, dict(functions={"0x4010ab": partial, "0x4010c0": unindexed}))
        rows = [dict(build="other"), FIELD | dict(va=None, rva=None),
                FIELD | dict(va=VA, rva="0x10ab"), FIELD | dict(va=VA, name="y", offset=4)]
        self.write(self.fields, "\n".join(map(json.dumps, rows)))
        self.assertIs(self.check(), self.result)
        self.image.assert_called_once_with(self.exe, SHA)
        self.checker.assert_called_once_with(self.root, self.image.return_value, {0x4010AB: 1, 0x4010B0: 7},
                                             {0x4010AB: partial, 0x4010C0: unindexed})

    def test_partial_landing_missing_coff_still_reaches_checker(self):
        missing = MATCH | dict(exact=False, symbol=None, compiled_size=0, byte_diffs=None)
        self.write(self.progress, dict(functions={VA: missing}))
        self.check()
        record = self.checker.call_args.args[3][int(VA, 16)]
        self.assertEqual(record, missing)

    def test_duplicate_json_keys_including_nested_fields(self):
        for path, raw in ((self.manifest, '{"sha256":null,"sha256":"' + SHA + '"}'),
                          (self.aot, '{"functions":{"0x4010ab":{"size":4,"size":1}}}'),
                          (self.progress, '{"functions":{},"functions":{}}'),
                          (self.fields, json.dumps(FIELD) + '\n{"a":{"name":"x","name":"y"}}')):
            with self.subTest(path=path):
                self.reject(path, raw, "duplicate JSON key")

    def test_function_maps_and_normalized_collisions(self):
        for path, row in ((self.aot, INDEX), (self.progress, MATCH)):
            with self.subTest(path=path):
                self.reject(path, dict(functions={VA: row, "0X4010ab": row}), "duplicate .* VA")
                for doc in (None, [], {}, dict(functions=[]), dict(functions={})):
                    self.reject(path, doc, "function map")
                for bad in (None, [], True, "row", {}):
                    self.reject(path, dict(functions={VA: row, "0x401100": bad}))

    def test_address_syntax_and_agreement(self):
        for path, row in ((self.aot, INDEX), (self.progress, MATCH)):
            for key in ("4010ab", " 0x4010ab", "0x0040_10ab", "0x0004010ab", "-0x10", "0x0"):
                with self.subTest(path=path, key=key):
                    self.reject(path, dict(functions={key: row}), "VA")
            for field in ("va", "rva"):
                for bad in (None, True, 1, "0x", "0x1_0", "0x100000000", "0x4010AC"):
                    with self.subTest(path=path, field=field, bad=bad):
                        self.reject(path, dict(functions={VA: row | {field: bad}}), "VA")

    def test_function_sizes_are_positive_bounded_integers(self):
        for path, row, key in ((self.aot, INDEX, "size"), (self.progress, MATCH, "orig_size"),
                               (self.progress, MATCH, "compiled_size")):
            for bad in (None, True, False, 1.0, "1", -1, 0, 0xffffffff):
                with self.subTest(key=key, bad=bad):
                    self.reject(path, dict(functions={VA: row | {key: bad}}), key)

    def test_progress_types_and_required_fields(self):
        for key, values in (("symbol", (None, [], "", "  ")), ("file", (42, None, "", "\t")),
                            ("exact", (1, 0, "true", None)), ("byte_diffs", (None, False, 0.0, "0", -1, 2))):
            with self.subTest(key=key):
                self.reject(self.progress, dict(functions={VA: {k: v for k, v in MATCH.items() if k != key}}))
                for bad in values:
                    self.reject(self.progress, dict(functions={VA: MATCH | {key: bad}}))

    def test_manifest_shape_and_hash(self):
        for doc in ([], {}, dict(sha256=1), dict(sha256="z" * 64), dict(sha256=SHA, pe=None),
                    dict(sha256=SHA, pe=dict(image_base=False))):
            with self.subTest(doc=doc):
                self.reject(self.manifest, doc)

    def test_layout_evidence_is_present_and_usable(self):
        self.reject(self.header, "  \n", "layout")
        self.reject(self.header, "\ufeff// no declarations\n/* empty */", "layout")
        self.reject(self.fields, "\n\t", "field evidence")
        self.reject(self.fields, FIELD | dict(build="other"), "field evidence")
        for row in (None, [], {}, FIELD | dict(offset=True), FIELD | dict(offset="0xzz"),
                    FIELD | dict(size=False), FIELD | dict(size=-1), FIELD | dict(va="oops"),
                    FIELD | dict(va=VA, rva="0x10ac")):
            with self.subTest(row=row):
                self.reject(self.fields, json.dumps(FIELD) + "\n" + json.dumps(row), "fields.jsonl:2")

    def test_empty_scan_coverage(self):
        for key in (".cpp", ".h", "annotations"):
            with self.subTest(key=key):
                self.result["coverage"][key] = 0
                with self.assertRaises(ValueError):
                    self.check()
                self.result["coverage"][key] = 1

    def test_cli_invalid_input_is_usage_error(self):
        self.write(self.aot, dict(functions={VA: INDEX | dict(size=True)}))
        with patch.object(audit, "ROOT", self.root), contextlib.redirect_stderr(io.StringIO()) as err:
            with self.assertRaises(SystemExit) as cm:
                audit.main(["--exe", str(self.exe), "--aot", str(self.aot)])
        self.assertEqual(cm.exception.code, 2)
        self.assertIn("invalid size", err.getvalue())
        self.image.assert_not_called()


if __name__ == "__main__":
    unittest.main()
